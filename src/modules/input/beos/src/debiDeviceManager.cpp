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
#include <stdlib.h>

#include <device/Joystick.h>

#include "debiDevice.h"
#include "debiDeviceMouse.h"
#include "debiDeviceKeyboard.h"
#include "debiDeviceAxis.h"
#include "debiDeviceButton.h"
#include "debiDeviceComponent.h"
#include "debiDeviceJoystick.h"
#include "debiDeviceManager.h"
#include "deBeOSInput.h"

#include <dragengine/deEngine.h>
#include <dragengine/app/deOSUnix.h>
#include <dragengine/common/exceptions.h>
#include <dragengine/common/collection/decTDictionary.h>
#include <dragengine/input/deInputEvent.h>
#include <dragengine/input/deInputEventQueue.h>
#include <dragengine/systems/deInputSystem.h>



// Class debiDeviceManager
////////////////////////////

// Constructor, destructor
////////////////////////////

debiDeviceManager::debiDeviceManager(deBeOSInput &module) :
pModule(module)
{
	try{
		pCreateDevices();
		
	}catch(const deException &){
		pCleanUp();
		throw;
	}
}

debiDeviceManager::~debiDeviceManager(){
	pCleanUp();
}



// Management
///////////////

void debiDeviceManager::UpdateDeviceList(){
}



debiDevice *debiDeviceManager::GetWithID(const char *id){
	return pDevices.FindOrDefault([&](const debiDevice &device){
		return device.GetID() == id;
	});
}

int debiDeviceManager::IndexOfWithID(const char *id){
	return pDevices.IndexOfMatching([&](const debiDevice &device){
		return device.GetID() == id;
	});
}



void debiDeviceManager::LogDevices(){
	pModule.LogInfo("Input Devices:");
	
	pDevices.Visit([&](const debiDevice &device){
		pModule.LogInfoFormat("- %s (%s) [%d]", device.GetName().GetString(),
			device.GetID().GetString(), device.GetType());
		
		if(device.GetComponents().IsNotEmpty()){
			typedef decTDictionary<deInputDeviceComponent::eComponentTypes, const char *> T;
			static const T componentTypes(
				T::Entry{deInputDeviceComponent::ectGeneric, "generic"},
				T::Entry{deInputDeviceComponent::ectButton, "button"},
				T::Entry{deInputDeviceComponent::ectTrigger, "trigger"},
				T::Entry{deInputDeviceComponent::ectJoystick, "joystick"},
				T::Entry{deInputDeviceComponent::ectTouchPad, "touch pad"},
				T::Entry{deInputDeviceComponent::ectGesture, "gesture"},
				T::Entry{deInputDeviceComponent::ectThumbrest, "thumbrest"},
				T::Entry{deInputDeviceComponent::ectMouse, "mouse"},
				T::Entry{deInputDeviceComponent::ectMouseWheel, "mouse wheel"},
				T::Entry{deInputDeviceComponent::ectHat, "hat"},
				T::Entry{deInputDeviceComponent::ectTilt, "tilt"});
			
			pModule.LogInfo("  Components:");
			device.GetComponents().Visit([&](const debiDeviceComponent &component){
				pModule.LogInfoFormat("    - '%s' (%s)[%s]",
					component.GetName().GetString(), component.GetID().GetString(),
					componentTypes.GetAtOrDefault(component.GetType(), "?"));
			});
		}
		
		if(device.GetAxes().IsNotEmpty()){
			typedef decTDictionary<deInputDeviceAxis::eAxisTypes, const char *> T1;
			static const T1 axisTypes(
				T1::Entry{deInputDeviceAxis::eatMouse, "mouse"},
				T1::Entry{deInputDeviceAxis::eatMouseWheel, "mouse wheel"},
				T1::Entry{deInputDeviceAxis::eatStick, "stick"},
				T1::Entry{deInputDeviceAxis::eatHat, "hat"},
				T1::Entry{deInputDeviceAxis::eatThrottle, "throttle"},
				T1::Entry{deInputDeviceAxis::eatSteeringWheel, "steering wheel"},
				T1::Entry{deInputDeviceAxis::eatTouchPad, "touch pad"},
				T1::Entry{deInputDeviceAxis::eatGeneric, "generic"},
				T1::Entry{deInputDeviceAxis::eatTrigger, "trigger"},
				T1::Entry{deInputDeviceAxis::eatGripGrab, "grip grab"},
				T1::Entry{deInputDeviceAxis::eatGripSqueeze, "grip squeeze"},
				T1::Entry{deInputDeviceAxis::eatGripPinch, "grip pinch"},
				T1::Entry{deInputDeviceAxis::eatFingerBend, "finger bend"},
				T1::Entry{deInputDeviceAxis::eatFingerSpread, "finger spread"},
				T1::Entry{deInputDeviceAxis::eatBatteryLevel, "battery level"},
				T1::Entry{deInputDeviceAxis::eatGesture, "gesture"},
				T1::Entry{deInputDeviceAxis::eatTriggerForce, "trigger force"},
				T1::Entry{deInputDeviceAxis::eatTriggerCurl, "trigger curl"},
				T1::Entry{deInputDeviceAxis::eatTriggerSlide, "trigger slide"},
				T1::Entry{deInputDeviceAxis::eatThumbrestPress, "thumbrest press"},
				T1::Entry{deInputDeviceAxis::eatTwoFingerTrigger, "two finger trigger"},
				T1::Entry{deInputDeviceAxis::eatTilt, "tilt"});
			
			typedef decTDictionary<deInputDeviceAxis::eAxisDirections, const char *> T2;
			static const T2 axisDirections(
				T2::Entry{deInputDeviceAxis::eadUnknown, "unknown"},
				T2::Entry{deInputDeviceAxis::eadX, "x"},
				T2::Entry{deInputDeviceAxis::eadY, "y"},
				T2::Entry{deInputDeviceAxis::eadZ, "z"});
			
			pModule.LogInfo("  Axes:");
			device.GetAxes().Visit([&](const debiDeviceAxis &axis){
				pModule.LogInfoFormat("    - '%s' (%s)[%s]{%s:%s} %d .. %d [%d %d]",
					axis.GetName().GetString(), axis.GetID().GetString(),
					axisTypes.GetAtOrDefault(axis.GetType(), "?"),
					axis.GetComponentID().GetString(),
					axisDirections.GetAtOrDefault(axis.GetDirection(), "?"),
					axis.GetMinimum(), axis.GetMaximum(), 0, 0);
			});
		}
		
		if(device.GetButtons().IsNotEmpty()){
			if(device.GetType() == deInputDevice::edtKeyboard){
				pModule.LogInfoFormat("  Keys: %d", device.GetButtons().GetCount());
				
			}else{
				typedef decTDictionary<deInputDeviceButton::eButtonTypes, const char *> T;
				static const T buttonTypes(
					T::Entry{deInputDeviceButton::ebtGeneric, "generic"},
					T::Entry{deInputDeviceButton::ebtAction, "action"},
					T::Entry{deInputDeviceButton::ebtHome, "home"},
					T::Entry{deInputDeviceButton::ebtSelect, "select"},
					T::Entry{deInputDeviceButton::ebtShoulderLeft, "shoulder left"},
					T::Entry{deInputDeviceButton::ebtShoulderRight, "shoulder right"},
					T::Entry{deInputDeviceButton::ebtTrigger, "trigger"},
					T::Entry{deInputDeviceButton::ebtStick, "stick"},
					T::Entry{deInputDeviceButton::ebtTouchPad, "touch pad"},
					T::Entry{deInputDeviceButton::ebtBatteryCharging, "battery charging"},
					T::Entry{deInputDeviceButton::ebtTwoFingerTrigger, "two finger trigger"},
					T::Entry{deInputDeviceButton::ebtThumbrest, "thumbrest"});
				
				pModule.LogInfo("  Buttons:");
				device.GetButtons().VisitIndexed([&](int i, const debiDeviceButton &button){
					pModule.LogInfoFormat("    - '%s' (%s)[%s] %d => %d",
						button.GetName().GetString(), button.GetID().GetString(),
						buttonTypes.GetAtOrDefault(button.GetType(), "?"),
						button.GetBICode(), i);
				});
			}
		}
	});
}



decString debiDeviceManager::NormalizeID(const char *id){
	if(!id){
		DETHROW(deeInvalidParam);
	}
	
	const int len = strlen(id);
	if(len == 0){
		return decString();
	}
	
	decString nid;
	nid.Set(' ', len);
	
	int i;
	for(i=0; i<len; i++){
		if((id[i]  >= 'A' && id[i] <= 'Z')
		|| (id[i] >= 'a' && id[i] <= 'z')
		|| (id[i] >= '0' && id[i] <= '9')
		|| id[i] == '_'){
			nid[i] = id[i];
			
		}else{
			nid[i] = '_';
		}
	}
	
	return nid;
}



// Private functions
//////////////////////

void debiDeviceManager::pCleanUp(){
	pDevices.RemoveAll();
}



void debiDeviceManager::pCreateDevices(){
	pMouse = debiDeviceMouse::Ref::New(pModule);
	pMouse->SetIndex(pDevices.GetCount());
	pDevices.Add(pMouse);
	
	pKeyboard = debiDeviceKeyboard::Ref::New(pModule);
	pKeyboard->SetIndex(pDevices.GetCount());
	pDevices.Add(pKeyboard);
	
	pCreateJoystickDevices();
}

void debiDeviceManager::pCreateJoystickDevices(){
	BJoystick joysticks;
	
	const int count = joysticks.CountDevices();
	int i;
	
	char name[B_OS_NAME_LENGTH];
	for(i=0; i<count; i++){
		if(joysticks.GetDeviceName(i, name, sizeof(name)) != B_OK){
			DETHROW(deeInvalidParam);
		}
		
		auto joystick = debiDeviceJoystick::Ref::New(pModule, name);
		joystick->SetIndex(pDevices.GetCount());
		pDevices.Add(joystick);
	}
}
