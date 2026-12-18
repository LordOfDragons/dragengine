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

#include "debiDeviceComponent.h"
#include "deBeOSInput.h"

#include <dragengine/deEngine.h>
#include <dragengine/resources/image/deImage.h>
#include <dragengine/resources/image/deImageManager.h>



// Class debiDeviceComponent
//////////////////////////////

// Constructor, destructor
////////////////////////////

debiDeviceComponent::debiDeviceComponent(deBeOSInput &module) :
pModule(module),
pType(deInputDeviceComponent::ectGeneric){
}

debiDeviceComponent::~debiDeviceComponent(){
}



// Management
///////////////

void debiDeviceComponent::SetID(const char *id){
	pID = id;
}

void debiDeviceComponent::SetName(const char *name){
	pName = name;
}

void debiDeviceComponent::SetType(deInputDeviceComponent::eComponentTypes type){
	pType = type;
}

void debiDeviceComponent::SetDisplayImages(const char *name){
	pDisplayImage = NULL;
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

void debiDeviceComponent::SetDisplayText(const char *text){
	pDisplayText = text;
}



void debiDeviceComponent::GetInfo(deInputDeviceComponent &info) const{
	info.SetID(pID);
	info.SetName(pName);
	info.SetType(pType);
	
	info.SetDisplayImage(pDisplayImage);
	
	const int countIcons = pDisplayIcons.GetCount();
	int i;
	for(i=0; i<countIcons; i++){
		info.AddDisplayIcon((deImage*)pDisplayIcons.GetAt(i));
	}
	info.SetDisplayText(pDisplayText);
}
