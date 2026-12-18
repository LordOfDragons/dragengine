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

#ifndef _DEXSIDEVICECOMPONENT_H_
#define _DEXSIDEVICECOMPONENT_H_

#include <dragengine/deObject.h>
#include <dragengine/common/string/decString.h>
#include <dragengine/input/deInputDeviceComponent.h>
#include <dragengine/resources/image/deImage.h>

class dexsiDevice;
class deInputDeviceComponent;
class deXSystemInput;


/**
 * \brief X-System input device component.
 */
class dexsiDeviceComponent : public deObject{
public:
	using Ref = deTObjectReference<dexsiDeviceComponent>;
	
	
private:
	deXSystemInput &pModule;
	
	decString pID;
	decString pName;
	deInputDeviceComponent::eComponentTypes pType;
	
	deImage::Ref pDisplayImage;
	decTObjectOrderedSet<deImage> pDisplayIcons;
	decString pDisplayText;
	
	
public:
	/** \name Constructors and Destructors */
	/*@{*/
	/** \brief Create device component. */
	explicit dexsiDeviceComponent(deXSystemInput &module);
	
protected:
	/** \brief Clean up device component. */
	~dexsiDeviceComponent() override;
	/*@}*/
	
	
public:
	/** \name Module Management */
	/*@{*/
	/** \brief X-System input module. */
	inline deXSystemInput &GetModule() const{ return pModule; }
	
	/** \brief Identifier. */
	inline const decString &GetID() const{ return pID; }
	
	/** \brief Set identifier. */
	void SetID(const char *id);
	
	/** \brief Name. */
	inline const decString &GetName() const{ return pName; }
	
	/** \brief Set name. */
	void SetName(const char *name);
	
	/** \brief Type. */
	inline deInputDeviceComponent::eComponentTypes GetType() const{ return pType; }
	
	/** \brief Set type. */
	void SetType(deInputDeviceComponent::eComponentTypes type);
	
	
	
	/** \brief Display image. */
	inline const deImage::Ref &GetDisplayImage() const{ return pDisplayImage; }
	
	/** \brief Display icons (deImage*). */
	inline const decTObjectOrderedSet<deImage> &GetDisplayIcons() const{ return pDisplayIcons; }
	
	/** \brief Set display image and icons. */
	void SetDisplayImages(const char *name);
	
	/** \brief Display text. */
	inline const decString &GetDisplayText() const{ return pDisplayText; }
	
	/** \brief Set display text. */
	void SetDisplayText(const char *text);
	
	
	/** \brief Update engine input device information axis. */
	void GetInfo(deInputDeviceComponent &info) const;
	/*@}*/
};

#endif
