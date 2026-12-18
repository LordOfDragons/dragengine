/*
 * MIT License
 *
 * Copyright (C) 2026, DragonDreams GmbH (info@dragondreams.ch)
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

#include "dexsiDevice.h"
#include "dexsiDeviceComponent.h"
#include "deXSystemInput.h"

#include <dragengine/deEngine.h>
#include <dragengine/common/exceptions.h>
#include <dragengine/resources/image/deImage.h>
#include <dragengine/resources/image/deImageManager.h>


// Class dexsiDeviceAxis
//////////////////////////

// Constructor, destructor
////////////////////////////

dexsiDeviceComponent::dexsiDeviceComponent(deXSystemInput &module) :
pModule(module),
pType(deInputDeviceComponent::ectGeneric){
}

dexsiDeviceComponent::~dexsiDeviceComponent() = default;


// Management
///////////////

void dexsiDeviceComponent::SetID(const char *id){
	pID = id;
}

void dexsiDeviceComponent::SetName(const char *name){
	pName = name;
}

void dexsiDeviceComponent::SetType(deInputDeviceComponent::eComponentTypes type){
	pType = type;
}

void dexsiDeviceComponent::SetDisplayImages(const char *name){
	pDisplayImage = nullptr;
	pDisplayIcons.RemoveAll();
	
	if(!name){
		return;
	}
	
	deImageManager &imageManager = *pModule.GetGameEngine()->GetImageManager();
	deVirtualFileSystem * const vfs = &pModule.GetVFS();
	const char * const basePath = "/share/image/axis";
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

void dexsiDeviceComponent::SetDisplayText(const char *text){
	pDisplayText = text;
}


void dexsiDeviceComponent::GetInfo(deInputDeviceComponent &info) const{
	info.SetID(pID);
	info.SetName(pName);
	info.SetType(pType);
	
	info.SetDisplayImage(pDisplayImage);
	for(int i=0; i<pDisplayIcons.GetCount(); i++){
		info.AddDisplayIcon(pDisplayIcons.GetAt(i));
	}
	info.SetDisplayText(pDisplayText);
}
