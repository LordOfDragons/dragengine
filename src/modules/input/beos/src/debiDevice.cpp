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

#include "debiDevice.h"
#include "debiDeviceAxis.h"
#include "debiDeviceButton.h"
#include "debiDeviceComponent.h"
#include "deBeOSInput.h"

#include <dragengine/deEngine.h>
#include <dragengine/app/deOSUnix.h>
#include <dragengine/common/exceptions.h>
#include <dragengine/input/deInputDevice.h>
#include <dragengine/input/deInputDeviceButton.h>
#include <dragengine/input/deInputDeviceAxis.h>
#include <dragengine/input/deInputEvent.h>
#include <dragengine/input/deInputEventQueue.h>
#include <dragengine/resources/image/deImage.h>
#include <dragengine/resources/image/deImageManager.h>
#include <dragengine/systems/deInputSystem.h>



// Class debiDevice
/////////////////////

// Constructor, destructor
////////////////////////////

debiDevice::debiDevice(deBeOSInput &module) :
pModule(module),
pIndex(-1),
pSource(esBeOS),
pType(deInputDevice::edtMouse),
pDirtyAxesValues(false){
}

debiDevice::~debiDevice(){
}



// Management
///////////////

void debiDevice::SetIndex(int index){
	pIndex = index;
}

void debiDevice::SetType(deInputDevice::eDeviceTypes type){
	pType = type;
}

void debiDevice::SetID(const char *id){
	pID = id;
}

void debiDevice::SetName(const char *name){
	pName = name;
}

void debiDevice::SetDisplayImages(const char *name){
	pDisplayImage = NULL;
	pDisplayIcons.RemoveAll();
	
	if(!name){
		return;
	}
	
	deImageManager &imageManager = *pModule.GetGameEngine()->GetImageManager();
	deVirtualFileSystem * const vfs = &pModule.GetVFS();
	const char * const basePath = "/share/image/device";
	decString filename;
	
	filename.Format("%s/%s/image.png", basePath, name);
	pDisplayImage = imageManager.LoadImage(vfs, filename, "/");
	
	const int sizes[4] = {128, 64, 32, 16};
	int i;
	
	for(i=0; i<4; i++){
		filename.Format("%s/%s/icon%d.png", basePath, name, sizes[i]);
		pDisplayIcons.Add(imageManager.LoadImage(vfs, filename, "/"));
	}
}

void debiDevice::SetDisplayText(const char *text){
	pDisplayText = text;
}



debiDeviceButton *debiDevice::GetButtonWithID(const char *id) const{
	return pButtons.FindOrDefault([&](const debiDeviceButton &button){
		return button.GetID() == id;
	});
}

int debiDevice::IndexOfButtonWithID(const char *id) const{
	return pButtons.IndexOfMatching([&](const debiDeviceButton &button){
		return button.GetID() == id;
	});
}

int debiDevice::IndexOfButtonWithBICode(int code) const{
	return pButtons.IndexOfMatching([&](const debiDeviceButton &button){
		return button.GetBICode() == code;
	});
}

void debiDevice::AddButton(debiDeviceButton *button){
	if(!button){
		DETHROW(deeNullPointer);
	}
	pButtons.Add(button);
}



debiDeviceComponent *debiDevice::GetComponentWithID(const char *id) const{
	return pComponents.FindOrDefault([&](const debiDeviceComponent &component){
		return component.GetID() == id;
	});
}

int debiDevice::IndexOfComponentWithID(const char *id) const{
	return pComponents.IndexOfMatching([&](const debiDeviceComponent &component){
		return component.GetID() == id;
	});
}

void debiDevice::AddComponent(debiDeviceComponent *component){
	if(!component){
		DETHROW(deeNullPointer);
	}
	pComponents.Add(component);
}



debiDeviceAxis *debiDevice::GetAxisWithID(const char *id) const{
	return pAxes.FindOrDefault([&](const debiDeviceAxis &axis){
		return axis.GetID() == id;
	});
}

int debiDevice::IndexOfAxisWithID(const char *id) const{
	return pAxes.IndexOfMatching([&](const debiDeviceAxis &axis){
		return axis.GetID() == id;
	});
}

int debiDevice::IndexOfAxisWithBICode(int code) const{
	return pAxes.IndexOfMatching([&](const debiDeviceAxis &axis){
		return axis.GetBICode() == code;
	});
}

void debiDevice::AddAxis(debiDeviceAxis *axis){
	if(!axis){
		DETHROW(deeNullPointer);
	}
	pAxes.Add(axis);
}



void debiDevice::SetDirtyAxesValues(bool dirty){
	pDirtyAxesValues = dirty;
}



void debiDevice::GetInfo(deInputDevice &info) const{
	info.SetID(pID);
	info.SetName(pName);
	info.SetType(pType);
	info.SetDisplayImage(pDisplayImage);
	pDisplayIcons.Visit([&](deImage *icon){
		info.AddDisplayIcon(icon);
	});
	info.SetDisplayText(pDisplayText);
	
	info.SetDisplayModel(NULL);
	info.SetDisplaySkin(NULL);
	
	info.SetButtonCount(pButtons.GetCount());
	pButtons.VisitIndexed([&](int i, const debiDeviceButton &button){
		button.GetInfo(info.GetButtons()[i]);
	});
	
	info.SetComponentCount(pComponents.GetCount());
	pComponents.VisitIndexed([&](int i, const debiDeviceComponent &component){
		component.GetInfo(info.GetComponents().GetAt(i));
	});
	
	info.SetAxisCount(pAxes.GetCount());
	pAxes.VisitIndexed([&](int i, const debiDeviceAxis &axis){
		axis.GetInfo(info.GetAxes()[i]);
	});
}

void debiDevice::Update(){
}

void debiDevice::SendDirtyAxisEvents(){
	if(!pDirtyAxesValues){
		return;
	}
	
	pDirtyAxesValues = false;
	
	pAxes.Visit([&](debiDeviceAxis &axis){
		axis.SendEvents(*this);
	});
}
