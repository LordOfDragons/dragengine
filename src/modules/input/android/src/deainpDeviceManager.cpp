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

#include "deAndroidInput.h"
#include "deainpDevice.h"
#include "deainpDeviceAxis.h"
#include "deainpDeviceButton.h"
#include "deainpDeviceComponent.h"
#include "deainpDeviceFeedback.h"
#include "deainpDeviceManager.h"
#include "deainpDeviceMouse.h"
#include "deainpDeviceKeyboard.h"

#include <dragengine/deEngine.h>
#include <dragengine/app/deOSAndroid.h>
#include <dragengine/common/collection/decTDictionary.h>
#include <dragengine/common/exceptions.h>
#include <dragengine/input/deInputEvent.h>
#include <dragengine/input/deInputEventQueue.h>
#include <dragengine/systems/deInputSystem.h>



// Class deainpDeviceManager
/////////////////////////////

// Constructor, destructor
////////////////////////////

deainpDeviceManager::deainpDeviceManager(deAndroidInput &module) :
pModule(module)
{
	try{
		pCreateDevices();
		
	}catch(const deException &){
		pCleanUp();
		throw;
	}
}

deainpDeviceManager::~deainpDeviceManager(){
	pCleanUp();
}



// Management
///////////////

void deainpDeviceManager::UpdateDeviceList(){
}



deainpDevice *deainpDeviceManager::GetWithID(const char *id) const{
	const int count = pDevices.GetCount();
	int i;
	
	for(i=0; i<count; i++){
		deainpDevice * const device = (deainpDevice*)pDevices.GetAt(i);
		if(device->GetID() == id){
			return device;
		}
	}
	
	return NULL;
}

int deainpDeviceManager::IndexOfWithID(const char *id) const{
	const int count = pDevices.GetCount();
	int i;
	
	for(i=0; i<count; i++){
		deainpDevice * const device = (deainpDevice*)pDevices.GetAt(i);
		if(device->GetID() == id){
			return i;
		}
	}
	
	return -1;
}



void deainpDeviceManager::LogDevices(){
	const int count = pDevices.GetCount();
	int i, j;
	
	pModule.LogInfo("Input Devices:");
	
	for(i=0; i<count; i++){
		const deainpDevice &device = *((deainpDevice*)pDevices.GetAt(i));
		pModule.LogInfoFormat("- '%s' (%s) [%d]", device.GetName().GetString(),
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
			device.GetComponents().Visit([&](const deainpDeviceComponent &component){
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
			device.GetAxes().Visit([&](const deainpDeviceAxis &axis){
				pModule.LogInfoFormat("    - '%s' (%s)[%s]{%s:%s} %d .. %d [%d %d]",
					axis.GetName().GetString(), axis.GetID().GetString(),
					axisTypes.GetAtOrDefault(axis.GetType(), "?"),
					axis.GetComponentID().GetString(),
					axisDirections.GetAtOrDefault(axis.GetDirection(), "?"),
					axis.GetMinimum(), axis.GetMaximum(), axis.GetFuzz(), axis.GetFlat());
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
				device.GetButtons().VisitIndexed([&](int i, const deainpDeviceButton &button){
					pModule.LogInfoFormat("    - '%s' (%s)[%s] %d => %d",
						button.GetName().GetString(), button.GetID().GetString(),
						"?" /*buttonTypes.GetAtOrDefault(button.GetType(), "?")*/,
						button.GetAICode(), i);
				});
			}
		}
	}
}



// Private functions
//////////////////////

void deainpDeviceManager::pCleanUp(){
	pDevices.RemoveAll();
}

void deainpDeviceManager::pCreateDevices(){
	pMouse = deainpDeviceMouse::Ref::New(pModule);
	pMouse->SetIndex(pDevices.GetCount());
	pDevices.Add(pMouse);
	
	pKeyboard = deainpDeviceKeyboard::Ref::New(pModule);
	pKeyboard->SetIndex(pDevices.GetCount());
	pDevices.Add(pKeyboard);
}
