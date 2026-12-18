/*
 * MIT License
 *
 * Copyright (C) 2024, DragonDreams GmbH (info@dragondreams.ch)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <View.h>
#include <String.h>

#include "debiDeviceJoystick.h"
#include "debiDeviceAxis.h"
#include "debiDeviceButton.h"
#include "debiDeviceComponent.h"
#include "debiDeviceManager.h"
#include "deBeOSInput.h"

#include <dragengine/deEngine.h>
#include <dragengine/app/deOSUnix.h>
#include <dragengine/common/exceptions.h>
#include <dragengine/input/deInputDevice.h>
#include <dragengine/input/deInputEvent.h>
#include <dragengine/input/deInputEventQueue.h>
#include <dragengine/systems/deInputSystem.h>



// Definitions
////////////////

enum eHatStates{
	ehsCenter,
	ehsUp,
	ehsUpRight,
	ehsRight,
	ehsDownRight,
	ehsDown,
	ehsDownLeft,
	ehsLeft,
	ehsUpLeft
};



// Class debiDeviceJoystick
/////////////////////////////

// Constructor, destructor
////////////////////////////

debiDeviceJoystick::debiDeviceJoystick(deBeOSInput &module, const char *name) :
debiDevice(module),
pDevName(name),
pJoystick(NULL),
pStateAxisCount(0),
pStateAxis(NULL),
pStateHatCount(0),
pStateHat(NULL)
{
	decString string;
	BString bname;
	
	const decString normName(debiDeviceManager::NormalizeID(name));
	string.Format("%s%d%s", BEINP_DEVID_PREFIX, debiDevice::esBJoystick, normName.GetString());
 	SetID(string);
	SetType(deInputDevice::edtGamepad);
	
	try{
		pJoystick = new BJoystick();
		if(pJoystick->Open(name) == B_ERROR){
			DETHROW(deeInvalidParam);
		}
		if(!pJoystick->EnterEnhancedMode()){
			DETHROW(deeInvalidParam);
		}
		
		if(pJoystick->GetControllerName(&bname) != B_OK){
			DETHROW(deeInvalidParam);
		}
		if(bname.Length() == 0){
			module.LogWarnFormat("Bug!GetControllerName() returned empty string for device '%s'", name);
			bname << "BJoy@" << name;
		}
		SetName(bname.String());
		
		// add axes
		const int countAxes = pJoystick->CountAxes();
		const int countHats = pJoystick->CountHats();
		int indexAxis = 0;
		
		int i;
		for(i=0; i<countAxes; i++){
			const debiDeviceAxis::Ref axis(debiDeviceAxis::Ref::New(module));
			AddAxis(axis);
			
			axis->SetIndex(indexAxis);
			axis->SetAbsolute(true);
			string.Format("axis%d", i);
			axis->SetID(string);
			if(pJoystick->GetAxisNameAt(i, &bname) != B_OK){
				DETHROW(deeInvalidParam);
			}
			axis->SetName(bname.String());
			axis->SetType(deInputDeviceAxis::eatStick);
			axis->SetBICode(i);
			
			string.Format("%d", indexAxis + 1);
			axis->SetDisplayText(string);
			
			const int stickComponentIndex = i / 2;
			string.Format("stick%d", stickComponentIndex);
			axis->SetComponentID(string);
			
			if(IndexOfComponentWithID(string) == -1){
				const auto component = debiDeviceComponent::Ref::New(module);
				AddComponent(component);
				component->SetID(string);
				component->SetType(deInputDeviceComponent::ectJoystick);
				component->SetDisplayImages("stick");
				
				if(countAxes > 2){
					if(stickComponentIndex == 0){
						component->SetDisplayText("L");
						
					}else if(stickComponentIndex == 1){
						component->SetDisplayText("R");
						
					}else{
						string.Format("%d", stickComponentIndex + 1);
						component->SetDisplayText(string);
					}
				}
			}
			
			if(i % 2 == 0){
				axis->SetDirection(deInputDeviceAxis::eadX);
				
			}else{
				axis->SetDirection(deInputDeviceAxis::eadY);
			}
			
			indexAxis++;
		}
		if(countAxes > 0){
			pStateAxis = new int16[countAxes];
			pStateAxisCount = countAxes;
		}
		
		for(i=0; i<countHats; i++){
			string.Format("hat%d", i);
			
			auto component = debiDeviceComponent::Ref::New(module);
			AddComponent(component);
			component->SetID(string);
			component->SetName(string);
			component->SetType(deInputDeviceComponent::ectHat);
			component->SetDisplayImages("stick");
			
			const auto hatX = debiDeviceAxis::Ref::New(module);
			AddAxis(hatX);
			
			const auto hatY = debiDeviceAxis::Ref::New(module);
			AddAxis(hatY);
			
			if(pJoystick->GetHatNameAt(i, &bname) != B_OK){
				DETHROW(deeInvalidParam);
			}
			
			hatX->SetIndex(indexAxis);
			hatX->SetAbsolute(true);
			string.Format("hat%dX", i);
			hatX->SetID(string);
			string.Format("%s X", bname.String());
			hatX->SetName(string);
			hatX->SetType(deInputDeviceAxis::eatHat);
			hatX->SetBICode(i * 2);
			
			string.Format("%d", indexAxis + 1);
			hatX->SetDisplayText(string);
			hatX->SetDisplayImages("stickX");
			hatX->SetComponentID(component->GetID());
			hatX->SetDirection(deInputDeviceAxis::eadX);
			indexAxis++;
			
			hatY->SetIndex(countAxes + i * 2 + 1);
			hatY->SetAbsolute(true);
			string.Format("hat%dY", i);
			hatY->SetID(string);
			string.Format("%s Y", bname.String());
			hatY->SetName(string);
			hatY->SetType(deInputDeviceAxis::eatHat);
			hatY->SetBICode(i * 2 + 1);
			
			string.Format("%d", indexAxis + 1);
			hatY->SetDisplayText(string);
			hatY->SetDisplayImages("stickX");
			hatY->SetComponentID(component->GetID());
			hatY->SetDirection(deInputDeviceAxis::eadY);
			indexAxis++;
		}
		if(countHats > 0){
			pStateHat = new uint8[countHats];
			pStateHatCount = countHats;
		}
		
		// add buttons
		const int countButtons = pJoystick->CountButtons();
		
		for(i=0; i<countButtons; i++){
			const auto button = debiDeviceButton::Ref::New(module);
			AddButton(button);
			
			string.Format("button%d", i);
			button->SetID(string);
			if(pJoystick->GetButtonNameAt(i, &bname) != B_OK){
				DETHROW(deeInvalidParam);
			}
			button->SetName(bname.String());
			button->SetBICode(i);
			button->SetType(deInputDeviceButton::ebtAction);
			
			string.Format("%d", i + 1);
			button->SetDisplayText(string);
			button->SetDisplayImages("button");
		}
		
	}catch(const deException &){
		pCleanUp();
		throw;
	}
}

debiDeviceJoystick::~debiDeviceJoystick(){
	pCleanUp();
}



// Management
///////////////

void debiDeviceJoystick::Update(){
	deBeOSInput &module = GetModule();
	const int deviceIndex = GetIndex();
	
	timeval eventTime;
	gettimeofday(&eventTime, NULL);
	
	// query all values
	if(pJoystick->Update() != B_OK){
		DETHROW(deeInvalidParam);
	}
	
	const uint32 buttonValues = pJoystick->ButtonValues();
	if(pStateAxisCount > 0){
		if(pJoystick->GetAxisValues(pStateAxis) != B_OK){
			DETHROW(deeInvalidParam);
		}
	}
	if(pStateHatCount > 0){
		if(pJoystick->GetHatValues(pStateHat) != B_OK){
			DETHROW(deeInvalidParam);
		}
	}
	
	// update axes
	const int countAxis = GetAxes().GetCount();
	int i;
	
	for(i=0; i<countAxis; i++){
		debiDeviceAxis &axis = GetAxes()[i];
		float value = axis.GetValue();
		
		switch(axis.GetType()){
		case deInputDeviceAxis::eatStick:
			value = (float)pStateAxis[axis.GetBICode()] / 32767.0f;
			break;
			
		case deInputDeviceAxis::eatHat:
			if((axis.GetBICode() % 2) == 0){ // X axis
				switch(pStateHat[axis.GetBICode() / 2]){
				case ehsCenter:
				case ehsUp:
				case ehsDown:
					value = 0.0f;
					break;
					
				case ehsUpLeft:
				case ehsLeft:
				case ehsDownLeft:
					value = -1.0f;
					break;
					
				case ehsUpRight:
				case ehsRight:
				case ehsDownRight:
					value = 1.0f;
					break;
					
				default:
					break;
				}
				
			}else{ // Y axis
				switch(pStateHat[axis.GetBICode() / 2]){
				case ehsCenter:
				case ehsLeft:
				case ehsRight:
					value = 0.0f;
					break;
					
				case ehsDownLeft:
				case ehsDown:
				case ehsDownRight:
					value = -1.0f;
					break;
					
				case ehsUpLeft:
				case ehsUp:
				case ehsUpRight:
					value = 1.0f;
					break;
					
				default:
					break;
				}
			}
			break;
			
		default:
			break;
		}
		
		axis.ProcessNewValue(*this, value, eventTime);
	}
	
	// update buttons
	const int countButtons = GetButtons().GetCount();
	
	for(i=0; i<countButtons; i++){
		debiDeviceButton &button = GetButtons()[i];
		
		if((buttonValues & (1 << button.GetBICode())) == 0){
			if(!button.GetPressed()){
				continue;
			}
			
			button.SetPressed(false);
			module.AddButtonReleased(deviceIndex, i, eventTime);
			
		}else{
			if(button.GetPressed()){
				continue;
			}
			
			button.SetPressed(true);
			module.AddButtonPressed(deviceIndex, i, eventTime);
		}
	}
	
	// send dirty axis events
	SendDirtyAxisEvents();
}



// Private Functions
//////////////////////

void debiDeviceJoystick::pCleanUp(){
	if(pStateAxis){
		delete [] pStateAxis;
	}
	if(pStateHat){
		delete pStateHat;
	}
	
	if(pJoystick){
		pJoystick->Close();
		delete pJoystick;
	}
}
