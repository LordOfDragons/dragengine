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

#include "deXSystemInput.h"
#include "dexsiDevice.h"
#include "dexsiDeviceAxis.h"
#include "dexsiDeviceButton.h"
#include "dexsiDeviceFeedback.h"
#include "dexsiDeviceCoreMouse.h"
#include "dexsiDeviceCoreKeyboard.h"
#ifdef OS_UNIX_WAYLAND
	#include "dexsiWaylandInput.h"
	#include "dexsiDeviceWaylandKeyboard.h"
#endif

#include "parameters/dexsiPRawMouseInput.h"
#include "parameters/dexsiPRawMouseInputSensivity.h"
#include "parameters/dexsiPLogLevel.h"

#include <dragengine/deEngine.h>
#include <dragengine/app/deOSUnix.h>
#include <dragengine/common/exceptions.h>
#include <dragengine/input/deInputDevice.h>
#include <dragengine/input/deInputEvent.h>
#include <dragengine/input/deInputEventQueue.h>
#include <dragengine/resources/rendering/deRenderWindow.h>
#include <dragengine/systems/deInputSystem.h>
#include <dragengine/systems/deGraphicSystem.h>



#ifndef WITH_INTERNAL_MODULE
#ifdef __cplusplus
extern "C" {
#endif
MOD_ENTRY_POINT_ATTR deBaseModule *XSysInpCreateModule(deLoadableModule *loadableModule);
#ifdef  __cplusplus
}
#endif
#endif


// Entry point
////////////////

deBaseModule *XSysInpCreateModule(deLoadableModule *loadableModule){
	try{
		return new deXSystemInput(*loadableModule);
		
	}catch(const deException &){
		return nullptr;
	}
}



// Class deXSystemInput
/////////////////////////

// Constructor, destructor
////////////////////////////

deXSystemInput::deXSystemInput(deLoadableModule &loadableModule) :
deBaseInputModule(loadableModule),

pOSUnix(nullptr),

pLastMouseX(0),
pLastMouseY(0),

pIsListening(false),

pSystemAutoRepeatEnabled(false),
pAutoRepeatEnabled(false),

pLogLevel(LogLevel::info),
pEnableRawMouseInput(false),
pRawMouseInputActive(false),
pAccumRawMouseInputX(0.0),
pAccumRawMouseInputY(0.0),
pRawMouseInputSensitivity(1.0)
{
	pCreateParameters();
}

deXSystemInput::~deXSystemInput() = default;


// Management
///////////////

void deXSystemInput::SetEnableRawMouseInput(bool enable){
	pEnableRawMouseInput = enable;
}

void deXSystemInput::SetRawMouseInputSensitivity(double sensitivity){
	pRawMouseInputSensitivity = decMath::max(sensitivity, 0.01);
	LogInfoFormat("Mouse sensitivity set to %.2f", pRawMouseInputSensitivity);
}

bool deXSystemInput::Init(){
	pOSUnix = GetOS()->CastToOSUnix();
	
	// scan for devices
	try{
		pKeyStates.AddRange(256, false);
		
		pDevices = dexsiDeviceManager::Ref::New(*this);
		pDevices->UpdateDeviceList();
		pDevices->LogDevices();
		
	}catch(const deException &){
		CleanUp();
		return false;
	}
	
	// finish initialization
	pIsListening = true;
	
	bool hasWayland = false;
#ifdef OS_UNIX_WAYLAND
	hasWayland = pDevices->GetWaylandInput().IsNotNull();
#endif
	
	if(!hasWayland){
		pOSUnix->SetEventMask(StructureNotifyMask | ExposureMask
			| EnterWindowMask | LeaveWindowMask | FocusChangeMask
			| ButtonPressMask | ButtonReleaseMask
			| KeyPressMask | KeyReleaseMask
			/* | ButtonMotionMask | MotionNotify | PointerMotionMask | PointerMotionHintMask */
		);
		
		// determine if keyboard auto-repeat is enabled
		pSystemAutoRepeatEnabled = true; // figure this out using X11
		pAutoRepeatEnabled = pSystemAutoRepeatEnabled;
		
		AppActivationChanged();
	}
	
	return true;
}

void deXSystemInput::CleanUp(){
	bool hasWayland = false;
#ifdef OS_UNIX_WAYLAND
	hasWayland = pDevices && pDevices->GetWaylandInput().IsNotNull();
#endif
	
	if(!hasWayland){
		pSetAutoRepeatEnabled(pSystemAutoRepeatEnabled);
	}
	
	pDevices = nullptr;
	pOSUnix = nullptr;
}



// Devices
////////////

int deXSystemInput::GetDeviceCount(){
	return pDevices->GetDevices().GetCount();
}

deInputDevice::Ref deXSystemInput::GetDeviceAt(int index){
	auto device = deInputDevice::Ref::New();
	pDevices->GetDevices().GetAt(index)->GetInfo(device);
	return device;
}

int deXSystemInput::IndexOfDeviceWithID(const char *id){
	return pDevices->IndexOfWithID(id);
}

int deXSystemInput::IndexOfComponentWithID(int device, const char *id){
	return pDevices->GetDevices().GetAt(device)->IndexOfComponentWithID(id);
}

int deXSystemInput::IndexOfButtonWithID(int device, const char *id){
	return pDevices->GetDevices().GetAt(device)->IndexOfButtonWithID(id);
}

int deXSystemInput::IndexOfAxisWithID(int device, const char *id){
	return pDevices->GetDevices().GetAt(device)->IndexOfAxisWithID(id);
}

int deXSystemInput::IndexOfFeedbackWithID(int device, const char *id){
	return pDevices->GetDevices().GetAt(device)->IndexOfFeedbackWithID(id);
}

bool deXSystemInput::GetButtonPressed(int device, int button){
	return pDevices->GetDevices().GetAt(device)->GetButtons().GetAt(button)->GetPressed();
}

float deXSystemInput::GetAxisValue(int device, int axis){
	return pDevices->GetDevices().GetAt(device)->GetAxes().GetAt(axis)->GetValue();
}

float deXSystemInput::GetFeedbackValue(int device, int feedback){
	return pDevices->GetDevices().GetAt(device)->GetFeedbacks().GetAt(feedback)->GetValue();
}

void deXSystemInput::SetFeedbackValue(int device, int feedback, float value){
	pDevices->GetDevices().GetAt(device)->GetFeedbacks().GetAt(feedback)->SetValue(value);
}

int deXSystemInput::ButtonMatchingKeyCode(int device, deInputEvent::eKeyCodes keyCode){
	if(!pDevices->GetPrimaryKeyboard() || device != pDevices->GetPrimaryKeyboard()->GetIndex()){
		return -1;
	}
	
	const dexsiDevice &rdevice = pDevices->GetPrimaryKeyboard();
	int bestPriority = 10;
	int bestButton = -1;
	
	rdevice.GetButtons().VisitIndexed([&](int i, const dexsiDeviceButton &button){
		if(button.GetKeyCode() == keyCode && button.GetMatchPriority() < bestPriority){
			bestButton = i;
			bestPriority = button.GetMatchPriority();
		}
	});
	
	return bestButton;
}

int deXSystemInput::ButtonMatchingKeyChar(int device, int character){
	if(!pDevices->GetPrimaryKeyboard() || device != pDevices->GetPrimaryKeyboard()->GetIndex()){
		return -1;
	}
	
#ifdef OS_UNIX_WAYLAND
	if(pDevices->GetWaylandInput()){
		return pDevices->GetWaylandInput()->GetWaylandKeyboard()->
			ButtonMatchingKeyChar((uint32_t)character);
	}
#endif
	return pDevices->GetX11CoreKeyboard()->ButtonMatchingKeyChar(character);
}

int deXSystemInput::ButtonMatchingKeyCode(int device, deInputEvent::eKeyCodes keyCode,
deInputEvent::eKeyLocation location){
	if(!pDevices->GetPrimaryKeyboard() || device != pDevices->GetPrimaryKeyboard()->GetIndex()){
		return -1;
	}
	
	const dexsiDevice &rdevice = pDevices->GetPrimaryKeyboard();
	return rdevice.GetButtons().IndexOfMatching([&](const dexsiDeviceButton &button){
		return button.GetKeyCode() == keyCode && button.GetKeyLocation() == location;
	});
}

int deXSystemInput::ButtonMatchingKeyChar(int device, int character,
deInputEvent::eKeyLocation location){
	if(!pDevices->GetPrimaryKeyboard() || device != pDevices->GetPrimaryKeyboard()->GetIndex()){
		return -1;
	}
	if(character < 0x20 || character > 0xff){
		return -1;
	}
	
#ifdef OS_UNIX_WAYLAND
	if(pDevices->GetWaylandInput()){
		// search by unicode character matching and key location
		const dexsiDeviceWaylandKeyboard &rdevice = pDevices->GetWaylandInput()->GetWaylandKeyboard();
		return rdevice.GetButtons().IndexOfMatching([&](const dexsiDeviceButton &button){
			const xkb_keysym_t keysym = (xkb_keysym_t)button.GetX11Code();
			const uint32_t ucs = xkb_keysym_to_utf32(keysym);
			return ucs > 0 && (uint32_t)character == ucs && button.GetKeyLocation() == location;
		});
	}
#endif
	
	Display * const display = GetOSUnix()->GetDisplay();
	const KeyCode x11code = XKeysymToKeycode(display, (KeySym)character);
	if(x11code == 0){
		return -1;
	}
	
	const dexsiDeviceCoreKeyboard &rdevice = pDevices->GetX11CoreKeyboard();
	return rdevice.GetButtons().IndexOfMatching([&](const dexsiDeviceButton &button){
		return button.GetX11Code() == x11code && button.GetKeyLocation() == location;
	});
}



// Events
///////////

void deXSystemInput::ProcessEvents(){
#ifdef OS_UNIX_WAYLAND
	if(pDevices && pDevices->GetWaylandInput()){
		pDevices->GetWaylandInput()->DispatchEvents();
		pDevices->Update();
		return;
	}
#endif
	
	pUpdateRawMouseInput();
	pQueryMousePosition(true);
	pDevices->Update();
}

void deXSystemInput::ClearEvents(){
#ifdef OS_UNIX_WAYLAND
	if(pDevices && pDevices->GetWaylandInput()){
		return;
	}
#endif
	
	pQueryMousePosition(false);
}

void deXSystemInput::EventLoop(XEvent &event){
#ifdef OS_UNIX_WAYLAND
	if(pDevices && pDevices->GetWaylandInput()){
		return;
	}
#endif
	
	switch(event.type){
	case ConfigureNotify:
		//pWindowWidth = event.xconfigure.width;
		//pWindowHeight = event.xconfigure.height;
		break;
		
	case FocusIn:
		pIsListening = true;
		AppActivationChanged();
		break;
		
	case FocusOut:
		pIsListening = false;
		AppActivationChanged();
		break;
		
	case KeyPress:{
		const int keyCode = event.xkey.keycode;
		if(keyCode > 255){
			break; // should never happen
		}
		if(pKeyStates[keyCode]){
			break;
		}
		pKeyStates[keyCode] = true;
		
		sKey key;
		if(!pLookUpKey(event.xkey, key)){
			break;
		}
		
		timeval eventTime;
		eventTime.tv_sec = (time_t)(event.xkey.time / 1000);
		eventTime.tv_usec = (suseconds_t)((event.xkey.time % 1000) * 1000);
		
		dexsiDeviceButton &deviceButton = pDevices->GetPrimaryKeyboard()->GetButtons().GetAt(key.button);
		deviceButton.SetPressed(true);
		
		pAddKeyPress(pDevices->GetPrimaryKeyboard()->GetIndex(), key.button, key.character,
			deviceButton.GetKeyCode(), pModifiersFromXState(event.xkey.state), eventTime);
		}break;
		
	case KeyRelease:{
		const int keyCode = event.xkey.keycode;
		if(keyCode > 255){
			break; // should never happen
		}
		if(!pKeyStates[keyCode]){
			break;
		}
		pKeyStates[keyCode] = false;
		
		sKey key;
		if(!pLookUpKey(event.xkey, key)){
			break;
		}
		
		timeval eventTime;
		eventTime.tv_sec = (time_t)(event.xkey.time / 1000);
		eventTime.tv_usec = (suseconds_t)((event.xkey.time % 1000) * 1000);
		
		dexsiDeviceButton &deviceButton = pDevices->GetPrimaryKeyboard()->GetButtons().GetAt(key.button);
		deviceButton.SetPressed(false);
		
		pAddKeyRelease(pDevices->GetPrimaryKeyboard()->GetIndex(), key.button, key.character,
			deviceButton.GetKeyCode(), pModifiersFromXState(event.xkey.state), eventTime);
		}break;
		
	case ButtonPress:{
		timeval eventTime;
		eventTime.tv_sec = (time_t)(event.xbutton.time / 1000);
		eventTime.tv_usec = (suseconds_t)((event.xbutton.time % 1000) * 1000);
		const int device = pDevices->GetPrimaryMouse()->GetIndex();
		const int modifiers = pModifiersFromXState(event.xbutton.state);
		
		switch(event.xbutton.button){
		case 1:  // left mouse button
			pDevices->GetPrimaryMouse()->GetButtons().GetAt(deInputEvent::embcLeft)->SetPressed(true);
			pAddMousePress(device, deInputEvent::embcLeft, modifiers, eventTime);
			break;
			
		case 2:  // middle mouse button
			pDevices->GetPrimaryMouse()->GetButtons().GetAt(deInputEvent::embcMiddle)->SetPressed(true);
			pAddMousePress(device, deInputEvent::embcMiddle, modifiers, eventTime);
			break;
			
		case 3:  // right mouse button
			pDevices->GetPrimaryMouse()->GetButtons().GetAt(deInputEvent::embcRight)->SetPressed(true);
			pAddMousePress(device, deInputEvent::embcRight, modifiers, eventTime);
			break;
			
		case 4:  // wheel up. X11 sends one event for each raster turn
			pDevices->GetPrimaryMouse()->GetAxes().GetAt(2)->IncrementWheelChange(1, modifiers, eventTime);
			pDevices->GetPrimaryMouse()->SetDirtyAxesValues(true);
			break;
			
		case 5:  // wheel down. X11 sends one event for each raster turn
			pDevices->GetPrimaryMouse()->GetAxes().GetAt(2)->IncrementWheelChange(-1, modifiers, eventTime);
			pDevices->GetPrimaryMouse()->SetDirtyAxesValues(true);
			break;
			
		case 6:  // wheel right. X11 sends one event for each raster turn
			pDevices->GetPrimaryMouse()->GetAxes().GetAt(3)->IncrementWheelChange(1, modifiers, eventTime);
			pDevices->GetPrimaryMouse()->SetDirtyAxesValues(true);
			break;
			
		case 7:  // wheel left. X11 sends one event for each raster turn
			pDevices->GetPrimaryMouse()->GetAxes().GetAt(3)->IncrementWheelChange(-1, modifiers, eventTime);
			pDevices->GetPrimaryMouse()->SetDirtyAxesValues(true);
			break;
			
		case 8:  // browse backward
		case 9:  // browse forward
			pDevices->GetPrimaryMouse()->GetButtons().GetAt(event.xbutton.button - 5)->SetPressed(true);
			pAddMousePress(device, event.xbutton.button - 5, modifiers, eventTime);
			break;
		}
		}break;
		
	case ButtonRelease:{
		timeval eventTime;
		eventTime.tv_sec = (time_t)(event.xbutton.time / 1000);
		eventTime.tv_usec = (suseconds_t)((event.xbutton.time % 1000) * 1000);
		const int device = pDevices->GetPrimaryMouse()->GetIndex();
		const int modifiers = pModifiersFromXState(event.xbutton.state);
		
		switch(event.xbutton.button){
		case 1:  // left mouse button
			pDevices->GetPrimaryMouse()->GetButtons().GetAt(deInputEvent::embcLeft)->SetPressed(false);
			pAddMouseRelease(device, deInputEvent::embcLeft, modifiers, eventTime);
			break;
			
		case 2:  // middle mouse button
			pDevices->GetPrimaryMouse()->GetButtons().GetAt(deInputEvent::embcMiddle)->SetPressed(false);
			pAddMouseRelease(device, deInputEvent::embcMiddle, modifiers, eventTime);
			break;
			
		case 3:  // right mouse button
			pDevices->GetPrimaryMouse()->GetButtons().GetAt(deInputEvent::embcRight)->SetPressed(false);
			pAddMouseRelease(device, deInputEvent::embcRight, modifiers, eventTime);
			break;
			
		case 4:  // wheel up. X11 sends one event for each raster turn
		case 5:  // wheel down. X11 sends one event for each raster turn
		case 6:  // wheel right. X11 sends one event for each raster turn
		case 7:  // wheel left. X11 sends one event for each raster turn
			break;
			
		case 8:  // browse backward
		case 9:  // browse forward
			pDevices->GetPrimaryMouse()->GetButtons().GetAt(event.xbutton.button - 5)->SetPressed(false);
			pAddMouseRelease(device, event.xbutton.button - 5, modifiers, eventTime);
			break;
		}
		}break;
		
	case GenericEvent:
		if(pRawMouseInputActive){
			Display * const display = pOSUnix->GetDisplay();
			XGetEventData(display, &event.xcookie);
			if(event.xcookie.evtype == XI_RawMotion){
				const XIRawEvent &re = *((XIRawEvent*)event.xcookie.data);
				if(re.valuators.mask_len == 0){
					XFreeEventData(display, &event.xcookie);
					break;
				}
				
				if(XIMaskIsSet(re.valuators.mask, 0) != 0){
					pAccumRawMouseInputX += re.raw_values[0] * pRawMouseInputSensitivity;
				}
				if(XIMaskIsSet(re.valuators.mask, 1) != 0){
					pAccumRawMouseInputY += re.raw_values[1] * pRawMouseInputSensitivity;
				}
				XFreeEventData(display, &event.xcookie);
				
				const int movedX = (int)pAccumRawMouseInputX;
				const int movedY = (int)pAccumRawMouseInputY;
				if(movedX == 0 && movedY == 0){
					break;
				}
				
				int state = 0;
				const deRenderWindow * const renderWindow =
					GetGameEngine()->GetGraphicSystem()->GetRenderWindow();
				if(renderWindow){
					int rx, ry, cx, cy;
					unsigned int s;
					Window dr, dc;
					if(XQueryPointer(display, renderWindow->GetWindow(), &dr, &dc, &rx, &ry, &cx, &cy, &s)){
						state = pModifiersFromXState(s);
					}
				}
				
				timeval eventTime{};
				gettimeofday(&eventTime, nullptr);
				pAddMouseMove(pDevices->GetPrimaryMouse()->GetIndex(), state, movedX, movedY, eventTime);
				pCenterPointer();
				pAccumRawMouseInputX -= (double)movedX;
				pAccumRawMouseInputY -= (double)movedY;
			}
			break;
		}
		break;
	}
}

void deXSystemInput::CaptureInputDevicesChanged(){
	if(!pOSUnix){
		return; // not inited yet
	}
	
#ifdef OS_UNIX_WAYLAND
	if(pDevices && pDevices->GetWaylandInput()){
		pDevices->GetWaylandInput()->UpdateCapture();
		return;
	}
#endif
	
	pUpdateAutoRepeat();
	pQueryMousePosition(false);
}

void deXSystemInput::AppActivationChanged(){
	if(!pOSUnix){
		return; // not inited yet
	}
	
#ifdef OS_UNIX_WAYLAND
	if(pDevices && pDevices->GetWaylandInput()){
		pDevices->GetWaylandInput()->UpdateCapture();
		return;
	}
#endif
	
	pUpdateAutoRepeat();
	pQueryMousePosition(false);
}



void deXSystemInput::AddAxisChanged(int device, int axis, float value, const timeval &eventTime){
	deInputEventQueue &queue = GetGameEngine()->GetInputSystem()->GetEventQueue();
	deInputEvent event;
	
	event.SetType(deInputEvent::eeAxisMove);
	event.SetDevice(device);
	event.SetCode(axis);
	event.SetValue(value);
	event.SetTime(eventTime);
	queue.AddEvent(event);
}

void deXSystemInput::AddButtonPressed(int device, int button, const timeval &eventTime){
	deInputEventQueue &queue = GetGameEngine()->GetInputSystem()->GetEventQueue();
	deInputEvent event;
	
	event.SetType(deInputEvent::eeButtonPress);
	event.SetDevice(device);
	event.SetCode(button);
	event.SetTime(eventTime);
	queue.AddEvent(event);
}

void deXSystemInput::AddButtonReleased(int device, int button, const timeval &eventTime){
	deInputEventQueue &queue = GetGameEngine()->GetInputSystem()->GetEventQueue();
	deInputEvent event;
	
	event.SetType(deInputEvent::eeButtonRelease);
	event.SetDevice(device);
	event.SetCode(button);
	event.SetTime(eventTime);
	queue.AddEvent(event);
}

void deXSystemInput::AddMouseWheelChanged(int device, int axis, int x, int y, int state,
const timeval& eventTime){
	deInputEventQueue &queue = GetGameEngine()->GetInputSystem()->GetEventQueue();
	deInputEvent event;
	
	event.SetType(deInputEvent::eeMouseWheel);
	event.SetDevice(device);
	event.SetCode(axis);
	event.SetState(state);
	event.SetX(x);
	event.SetY(y);
	event.SetValue((float)(x + y));
	event.SetTime(eventTime);
	queue.AddEvent(event);
}

void deXSystemInput::AddDeviceAttachedDetached(const timeval &eventTime){
	deInputEventQueue &queue = GetGameEngine()->GetInputSystem()->GetEventQueue();
	deInputEvent event;
	
	event.SetType(deInputEvent::eeDevicesAttachedDetached);
	event.SetTime(eventTime);
	queue.AddEvent(event);
}



// Parameters
///////////////

int deXSystemInput::GetParameterCount() const{
	return pParameters.GetCount();
}

void deXSystemInput::GetParameterInfo(int index, deModuleParameter &info) const{
	info = pParameters.GetAt(index)->GetParameter();
}

int deXSystemInput::IndexOfParameterNamed(const char *name) const{
	return pParameters.IndexOfNamed(name);
}

decString deXSystemInput::GetParameterValue(const char *name) const{
	return pParameters.GetNamed(name).GetParameterValue();
}

void deXSystemInput::SetParameterValue(const char *name, const char *value){
	pParameters.GetNamed(name).SetParameterValue(value);
}



// Private functions
//////////////////////

void deXSystemInput::pCenterPointer(){
	const deRenderWindow * const renderWindow = GetGameEngine()->GetGraphicSystem()->GetRenderWindow();
	if(!renderWindow){
		return;
	}
	
	// NOTE XWarpPointer is a multi-tool. The signature is this:
	//      XWarpPointer(display, src_w, dest_w, src_x, src_y, src_width, src_height, dest_x, dest_y)
	//      The following cases are supported
	//      dest_w == None
	//        Move cursor by (dest_x,dest_y) relative to the current cursor position
	//      dest_w != None, src_w == None
	//        Set cursor to (dest_x,dest_y) relative to window dest_w
	//      dest_w != None, src_w != None
	//        Set cursor to (dest_x,dest_y) relative to window dest_w but only if all is true:
	//        - cursor is inside window src_w
	//        - cursor is inside box (src_x,src_y)-(src_width,src_height)
	Display * const display = pOSUnix->GetDisplay();
	const int x = renderWindow->GetWidth() / 2;
	const int y = renderWindow->GetHeight() / 2;
	
	XWarpPointer(display, None, renderWindow->GetWindow(), 0, 0, 0, 0, x, y);
	XFlush(display); // required or mouse movement is missed the next time XQueryPointer is called
}

void deXSystemInput::pQueryMousePosition(bool sendEvents){
	const bool capture = GetGameEngine()->GetInputSystem()->GetCaptureInputDevices();
	if(capture && (!pIsListening || pEnableRawMouseInput)){
		return;
	}
	
	const deRenderWindow * const renderWindow = GetGameEngine()->GetGraphicSystem()->GetRenderWindow();
	if(!renderWindow){
		return;
	}
	
	Display * const display = pOSUnix->GetDisplay();
	Window window = renderWindow->GetWindow();
	int rootX, rootY, childX, childY;
	Window dummyRoot, dummyChild;
	unsigned int state;
	
	if(!XQueryPointer(display, window, &dummyRoot, &dummyChild, &rootX, &rootY,
	&childX, &childY, &state)){
		return;
	}
	
	if(capture){
		if(!sendEvents){
			return;
		}
		
		const int midX = renderWindow->GetWidth() / 2;
		const int midY = renderWindow->GetHeight() / 2;
		if(childX == midX && childY == midY){
			return;
		}
		
		timeval eventTime;
		gettimeofday(&eventTime, nullptr);
		pAddMouseMove(pDevices->GetPrimaryMouse()->GetIndex(),
			pModifiersFromXState(state), childX - midX, childY - midY, eventTime);
		pCenterPointer();
		
	}else{
		/*
		if(childX < 0 || childX >= renderWindow->GetWidth()){
			return;
		}
		if(childY < 0 || childY >= renderWindow->GetHeight()){
			return;
		}
		*/
		
		const int diffX = childX - pLastMouseX;
		const int diffY = childY - pLastMouseY;
		
		pLastMouseX = childX;
		pLastMouseY = childY;
		
		if(!sendEvents){
			return;
		}
		if(diffX == 0 && diffY == 0){
			return;
		}
		
		timeval eventTime;
		gettimeofday(&eventTime, nullptr);
		pAddMouseMove(pDevices->GetPrimaryMouse()->GetIndex(),
			pModifiersFromXState(state), pLastMouseX, pLastMouseY, eventTime);
	}
}

void deXSystemInput::pAddKeyPress(int device, int button, int keyChar,
deInputEvent::eKeyCodes keyCode, int state, const timeval &eventTime){
	deInputEventQueue &queue = GetGameEngine()->GetInputSystem()->GetEventQueue();
	deInputEvent event;
	
	event.SetType(deInputEvent::eeKeyPress);
	event.SetDevice(device);
	event.SetCode(button);
	event.SetKeyCode(keyCode);
	event.SetKeyChar(keyChar);
	event.SetState(state);
	event.SetTime(eventTime);
	queue.AddEvent(event);
}

void deXSystemInput::pAddKeyRelease(int device, int button, int keyChar,
deInputEvent::eKeyCodes keyCode, int state, const timeval &eventTime){
	deInputEventQueue &queue = GetGameEngine()->GetInputSystem()->GetEventQueue();
	deInputEvent event;
	
	event.SetType(deInputEvent::eeKeyRelease);
	event.SetDevice(device);
	event.SetCode(button);
	event.SetKeyCode(keyCode);
	event.SetKeyChar(keyChar);
	event.SetState(state);
	event.SetTime(eventTime);
	queue.AddEvent(event);
}

void deXSystemInput::pAddMousePress(int device, int button, int state,
const timeval &eventTime){
	deInputEventQueue &queue = GetGameEngine()->GetInputSystem()->GetEventQueue();
	
	deInputEvent event;
	event.SetType(deInputEvent::eeMousePress);
	event.SetDevice(device);
	event.SetCode(button);
	event.SetState(state);
	event.SetX(0);
	event.SetY(0);
	event.SetTime(eventTime);
	queue.AddEvent(event);
}

void deXSystemInput::pAddMouseRelease(int device, int button, int state,
const timeval &eventTime){
	deInputEventQueue &queue = GetGameEngine()->GetInputSystem()->GetEventQueue();
	
	deInputEvent event;
	event.SetType(deInputEvent::eeMouseRelease);
	event.SetDevice(device);
	event.SetCode(button);
	event.SetState(state);
	event.SetX(0);
	event.SetY(0);
	event.SetTime(eventTime);
	queue.AddEvent(event);
}

void deXSystemInput::pAddMouseMove(int device, int state, int x, int y,
const timeval &eventTime){
	deInputEventQueue &queue = GetGameEngine()->GetInputSystem()->GetEventQueue();
	
	// if a mouse move event matching device is present update it instead of adding a new event.
	// this ensures the game does not receive multiple mouse move events per frame update
	const int count = queue.GetEventCount();
	for(int i=0; i<count; i++){
		deInputEvent &event = queue.GetEventAt(i);
		if(event.GetType() == deInputEvent::eeMouseMove && event.GetDevice() == device){
			if(GetGameEngine()->GetInputSystem()->GetCaptureInputDevices()){
				event.SetX(event.GetX() + x);
				event.SetY(event.GetY() + y);
				
			}else{
				event.SetX(x);
				event.SetY(y);
			}
			event.SetState(state);
			return;
		}
	}
	
	deInputEvent event;
	event.SetType(deInputEvent::eeMouseMove);
	event.SetDevice(device);
	event.SetCode(0); // code of x axis. y axis has to be code + 1
	event.SetState(state);
	event.SetX(x);
	event.SetY(y);
	event.SetTime(eventTime);
	queue.AddEvent(event);
}

int deXSystemInput::pModifiersFromXState(int xstate) const{
	int modifiers = deInputEvent::esmNone;
	
	if((xstate & ShiftMask) == ShiftMask){
		modifiers |= deInputEvent::esmShift;
	}
	if((xstate & ControlMask) == ControlMask){
		modifiers |= deInputEvent::esmControl;
	}
	if((xstate & LockMask) == LockMask){
		modifiers |= deInputEvent::esmAlt;
	}
	
	/*
	// these seem to be used with button groups. not important for us.
	if((xstate & Mod1Mask) == Mod1Mask){
		modifiers |= deInputEvent::esmMeta;
	}
	if((xstate & Mod2Mask) == Mod2Mask){
		modifiers |= deInputEvent::esmSuper;
	}
	if((xstate & Mod3Mask) == Mod3Mask){
		modifiers |= deInputEvent::esmHyper;
	}
	*/
	
	return modifiers;
}

bool deXSystemInput::pLookUpKey(XKeyEvent &event, deXSystemInput::sKey &key){
	key.button = pDevices->GetPrimaryKeyboard()->LookupX11KeyCode(event.keycode);
	if(key.button == -1){
		return false;
	}
	
	key.virtualKeyCode = XLookupKeysym(&event, 0);
	if(key.virtualKeyCode == NoSymbol){
		return false;
	}
	
	key.keySym = 0;
	key.character = 0;
	
	char utf8[4];
	const int count = XLookupString(&event, reinterpret_cast<char*>(&utf8), 4, &key.keySym, nullptr);
// 	LogInfoFormat("lookUpKey: %d %d %d %d %d\n", count, utf8[0], utf8[1], utf8[2], utf8[3]);
	
	switch(count){
	case 1:
		// this is a huge hack here. on some systems XLookupString returns for characters
		// larger than 127 a UTF-8 character composed of 2 bytes. on other systems
		// XLookupString returns an ASCII-8 character composed of 1 byte. for the UTF-8
		// case we would have to do "utf8[ 0 ] & 0x7f" to get a correctly encoded character.
		// for other systems returning a single ASCII-8 this would break. if we do not
		// apply the mask and simply use the byte as-is we can get both systems working.
		// the conversation to unsigned char is required or it breaks.
		// 
		// the reason for this problem is that XLookupString uses the user locale to
		// return the character. modern systems should use an utf8 based locale in which
		// case the handling is easy. in the case an older system is used without utf8
		// the returned value should be latin-1 but you can not bet on it. the correct
		// solution would be using Xutf8LookupString but this requires using XI which
		// causes various changes to this input module. something for a rainy day.
// 		key.character = utf8[ 0 ] & 0x7f;
		key.character = (unsigned char)utf8[0];
		break;
		
	case 2:
		key.character = ((utf8[0] & 0x1f) << 6) + (utf8[1] & 0x3f);
		break;
		
	case 3:
		key.character = ((utf8[0] & 0xf) << 12) + ((utf8[1] & 0x3f) << 6)
			+ (utf8[2] & 0x3f);
		break;
		
	case 4:
		key.character = ((utf8[0] & 0x7) << 18) + ((utf8[1] & 0x3f) << 12)
			+ ((utf8[2] & 0x3f) << 6) + (utf8[3] & 0x3f);
		break;
		
	default:
		key.character = 0;
	}
	
	return true;
}

void deXSystemInput::pUpdateAutoRepeat(){
	if(GetGameEngine()->GetInputSystem()->GetCaptureInputDevices()
	&& pOSUnix->GetAppActive() && pIsListening){
		pSetAutoRepeatEnabled(false);
		return;
	}
	
	pSetAutoRepeatEnabled(pSystemAutoRepeatEnabled);
}

void deXSystemInput::pSetAutoRepeatEnabled(bool enabled){
	if(enabled == pAutoRepeatEnabled){
		return;
	}
	
	pAutoRepeatEnabled = enabled;
	
	Display * const display = pOSUnix->GetDisplay();
	if(!display){
		return;
	}
	
	if(enabled){
		XAutoRepeatOn(display);
		
	}else{
		XAutoRepeatOff(display);
	}
	
	//XSync( display, False ); // to make sure it is applied
}

void deXSystemInput::pUpdateRawMouseInput(){
	Display * const display = pOSUnix->GetDisplay();
	if(!display){
		return;
	}
	
	const deRenderWindow * const renderWindow = GetGameEngine()->GetGraphicSystem()->GetRenderWindow();
	if(!renderWindow){
		return;
	}
	
	const bool enable = GetGameEngine()->GetInputSystem()->GetCaptureInputDevices()
		&& pOSUnix->GetAppActive() && pIsListening && pEnableRawMouseInput;
	if(enable == pRawMouseInputActive){
		return;
	}
	
	LogInfoFormat("RawMouseInput: %s\n", enable ? "enable" : "disable");
	
	unsigned char mask[XIMaskLen(XI_RawMotion)] = {0};
	
	if(enable){
		XISetMask(mask, XI_RawMotion);
	}
	
	XIEventMask em{};
	em.deviceid = XIAllMasterDevices;
	em.mask_len = sizeof(mask);
	em.mask = mask;
	
	XISelectEvents(display, XDefaultRootWindow(display), &em, 1);
	
	if(enable){
		XGrabPointer(display, renderWindow->GetWindow(), True, PointerMotionMask,
			GrabModeAsync, GrabModeAsync, None, None, CurrentTime);
		
	}else{
		XUngrabPointer(display, CurrentTime);
	}
	pCenterPointer();
	
	pRawMouseInputActive = enable;
	pAccumRawMouseInputX = pAccumRawMouseInputY = 0.0;
}

void deXSystemInput::pCreateParameters(){
	pParameters.Add(deTUniqueReference<dexsiPRawMouseInput>::New(*this));
	pParameters.Add(deTUniqueReference<dexsiPRawMouseInputSensivity>::New(*this));
	pParameters.Add(deTUniqueReference<dexsiPLogLevel>::New(*this));
}


#ifdef WITH_INTERNAL_MODULE
#include <dragengine/systems/modules/deInternalModule.h>

class dexsiModuleInternal : public deInternalModule{
public:
	using Ref = deTObjectReference<dexsiModuleInternal>;
	
	dexsiModuleInternal(deModuleSystem *system) : deInternalModule(system){
		SetName("XSystemInput");
		SetDescription(
			"Processes input using the X-Server of linux Operating systems. "
			"Supports mouse, keyboard and gamepad type input devices.");
		SetAuthor("DragonDreams GmbH (info@dragondreams.ch)");
		SetVersion(MODULE_VERSION);
		SetType(deModuleSystem::emtInput);
		SetDirectoryName("xsystem");
		SetPriority(1);
		SetDefaultLoggingName();
	}
	
	void CreateModule() override{
		SetModule(XSysInpCreateModule(this));
		if(!GetModule()){
			SetErrorCode(eecCreateModuleFailed);
		}
	}
};

deTObjectReference<deInternalModule> dexsiRegisterInternalModule(deModuleSystem *system){
	return dexsiModuleInternal::Ref::New(system);
}
#endif
