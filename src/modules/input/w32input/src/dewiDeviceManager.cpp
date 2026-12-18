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

#include "dewiDevice.h"
#include "dewiDeviceAxis.h"
#include "dewiDeviceButton.h"
#include "dewiDeviceComponent.h"
#include "dewiDeviceFeedback.h"
#include "dewiDeviceManager.h"
#include "dewiDeviceMouse.h"
#include "dewiDeviceKeyboard.h"
#include "deWindowsInput.h"
#include "dewiDeviceWinRTController.h"

#include <dragengine/deEngine.h>
#include <dragengine/app/deOSWindows.h>
#include <dragengine/common/exceptions.h>
#include <dragengine/common/collection/decTDictionary.h>
#include <dragengine/input/deInputEvent.h>
#include <dragengine/input/deInputEventQueue.h>
#include <dragengine/systems/deInputSystem.h>
#include <dragengine/threading/deMutexGuard.h>

#include <winrt/Windows.Foundation.Collections.h>


// Class dewiDeviceManager
/////////////////////////////

// Constructor, destructor
////////////////////////////

dewiDeviceManager::dewiDeviceManager(deWindowsInput &module) :
pModule(module)
{
	try{
		pCreateDevices();
		pCreateControllers();

	}catch(const deException &){
		pCleanUp();
		throw;
	}
}

dewiDeviceManager::~dewiDeviceManager(){
	pCleanUp();
}



// Management
///////////////

void dewiDeviceManager::UpdateDeviceList(){
}



dewiDevice *dewiDeviceManager::GetWithID(const char *id) const{
	pDevices.FindOrDefault([&](const dewiDevice &device){
		return device.GetID() == id;
	});
}

int dewiDeviceManager::IndexOfWithID(const char *id) const{
	return pDevices.IndexOfMatching([&](const dewiDevice &device){
		return device.GetID() == id;
	});
}

dewiDeviceWinRTController *dewiDeviceManager::GetWithController(wrgi::RawGameController const &controller) const{
	const int count = pDevices.GetCount();
	int i;

	for(i=0; i<count; i++){
		dewiDevice * const device = pDevices.GetAt(i);
		if(device->GetSource() != dewiDevice::esWinRTController){
			continue;
		}

		dewiDeviceWinRTController * const wcd = (dewiDeviceWinRTController*)device;
		if(wcd->GetController() == controller){
			return wcd;
		}
	}

	return nullptr;
}


void dewiDeviceManager::LogDevices() const{
	pModule.LogInfo("Input Devices:");
	pDevices.Visit([&](const dewiDevice &d){
		LogDevice(d);
	});
}

void dewiDeviceManager::LogDevice(const dewiDevice &device) const{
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
		device.GetComponents().Visit([&](const dewiDeviceComponent &component){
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
		device.GetAxes().Visit([&](const dewiDeviceAxis &axis){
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
			device.GetButtons().VisitIndexed([&](int i, const dewiDeviceButton &button){
				pModule.LogInfoFormat("    - '%s' (%s)[%s] %d => %d",
					button.GetName().GetString(), button.GetID().GetString(),
					buttonTypes.GetAtOrDefault(button.GetType(), "?"),
					button.GetWICode(), i);
			});
		}
	}
}



void dewiDeviceManager::Update(){
	pProcessAddRemoveDevices();
	pDevices.Visit([&](dewiDevice &device){
		device.Update();
	});
}



decString dewiDeviceManager::NormalizeID(const char *id){
	DEASSERT_NOTNULL(id)
	
	const int len = (int)strlen(id);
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

dewiDeviceManager::sEventHandlerController::sEventHandlerController(dewiDeviceManager *manager) :
pManager(manager)
{
	wrgi::RawGameController::RawGameControllerAdded(
		{get_strong(), &sEventHandlerController::pOnControllerAdded});
	wrgi::RawGameController::RawGameControllerRemoved(
		{get_strong(), &sEventHandlerController::pOnControllerRemoved});
}

void dewiDeviceManager::sEventHandlerController::DropManager(){
	const deMutexGuard guard(pMutex);
	pManager = nullptr;
}

void dewiDeviceManager::sEventHandlerController::pOnControllerAdded(
wrf::IInspectable const &sender, wrgi::RawGameController const &controller){
	const deMutexGuard guard(pMutex);
	if(pManager){
		pManager->pOnControllerAdded(controller);
	}
}

void dewiDeviceManager::sEventHandlerController::pOnControllerRemoved(
wrf::IInspectable const &sender, wrgi::RawGameController const &controller){
	const deMutexGuard guard(pMutex);
	if(pManager){
		pManager->pOnControllerRemoved(controller);
	}
}



void dewiDeviceManager::pCleanUp(){
	if(pEventHandlerController){
		pEventHandlerController->DropManager();
		pEventHandlerController = nullptr;
	}
}

void dewiDeviceManager::pCreateDevices(){
	pMouse = dewiDeviceMouse::Ref::New(pModule);
	pMouse->SetIndex(pDevices.GetCount());
	pDevices.Add(pMouse);
	
	pKeyboard = dewiDeviceKeyboard::Ref::New(pModule);
	pKeyboard->SetIndex(pDevices.GetCount());
	pDevices.Add(pKeyboard);
}

void dewiDeviceManager::pCreateControllers(){
	winrt::init_apartment();
	
	const deMutexGuard guard(pMutex);
	for(wrgi::RawGameController const& controller : wrgi::RawGameController::RawGameControllers()){
		if(GetWithController(controller)){
			continue;
		}
		
		const dewiDeviceWinRTController::Ref device(
			dewiDeviceWinRTController::Ref::New(pModule, controller));

		if(device->GetType() != deInputDevice::edtGeneric){
			device->SetIndex(pDevices.GetCount());
			pDevices.Add(device);
		}
	}

	pEventHandlerController = winrt::make_self<sEventHandlerController>(this);
}

void dewiDeviceManager::pProcessAddRemoveDevices(){
	const deMutexGuard guard(pMutex);
	bool changed = false;

	std::vector<wrgi::RawGameController>::const_iterator iter;
	for(iter=pRemoveControllers.cbegin(); iter!=pRemoveControllers.cend(); iter++){
		wrgi::RawGameController const &controller = *iter;

		dewiDevice * const device = GetWithController(controller);
		if(!device){
			continue;
		}

		pModule.LogInfoFormat("Controller removed: %s", device->GetName().GetString());

		pDevices.Remove(device);
		changed = true;
	}
	pRemoveControllers.clear();

	for(iter=pAddControllers.cbegin(); iter!=pAddControllers.cend(); iter++){
		wrgi::RawGameController const &controller = *iter;

		if(GetWithController(controller)){
			continue;
		}

		const dewiDeviceWinRTController::Ref device(
			dewiDeviceWinRTController::Ref::New(pModule, controller));

		if(device->GetType() == deInputDevice::edtGeneric){
			continue;
		}

		device->SetIndex(pDevices.GetCount());

		pModule.LogInfoFormat("Controller added: %s", device->GetName().GetString());
		LogDevice(device);

		pDevices.Add(device);
		changed = true;
	}
	pAddControllers.clear();
	
	if(changed){
		pUpdateDeviceIndices();
		pModule.AddDevicesAttachedDetached(timeGetTime());
	}
}

void dewiDeviceManager::pUpdateDeviceIndices(){
	const int count = pDevices.GetCount();
	int i;
	for(i=0; i<count; i++){
		pDevices.GetAt(i)->SetIndex(i);
	}
}

void dewiDeviceManager::pOnControllerAdded(wrgi::RawGameController const &controller){
	const deMutexGuard guard(pMutex);
	pAddControllers.push_back(controller);
}

void dewiDeviceManager::pOnControllerRemoved(wrgi::RawGameController const &controller){
	const deMutexGuard guard(pMutex);
	pRemoveControllers.push_back(controller);
}
