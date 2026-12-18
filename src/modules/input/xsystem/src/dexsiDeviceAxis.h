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

#ifndef _DEXSIDEVICEAXIS_H_
#define _DEXSIDEVICEAXIS_H_

#include "dexsiXInclude.h"

#include <dragengine/deObject.h>
#include <dragengine/common/string/decString.h>
#include <dragengine/input/deInputDeviceAxis.h>
#include <dragengine/resources/image/deImage.h>

class dexsiDevice;
class deInputDeviceAxis;
class deXSystemInput;



/**
 * X-System input device axis.
 */
class dexsiDeviceAxis : public deObject{
public:
	using Ref = deTObjectReference<dexsiDeviceAxis>;
	
	
private:
	deXSystemInput &pModule;
	
	int pIndex;
	decString pID, pName, pComponentId;
	deInputDeviceAxis::eAxisTypes pType;
	deInputDeviceAxis::eAxisDirections pDirection;
	
	deImage::Ref pDisplayImage;
	decTObjectOrderedSet<deImage> pDisplayIcons;
	decString pDisplayText;
	
	int pMinimum;
	int pMaximum;
	int pDeadZoneLower;
	int pDeadZoneUpper;
	int pFuzz;
	int pFlat;
	bool pAbsolute;
	bool pWheelOtherAxis;
	int pWheelChange;
	
	float pValue;
	float pChangedValue;
	int pLastModifiers;
	timeval pLastEventTime;
	
	int pX11Code;
	int pEvdevCode;
	
	
	
public:
	/** \name Constructors and Destructors */
	/*@{*/
	/** Create device axis. */
	dexsiDeviceAxis(deXSystemInput &module);
	
protected:
	/** Clean up device axis. */
	~dexsiDeviceAxis() override;
	/*@}*/
	
	
	
public:
	/** \name Module Management */
	/*@{*/
	/** X-System input module. */
	inline deXSystemInput &GetModule() const{ return pModule; }
	
	/** Index. */
	inline int GetIndex() const{ return pIndex; }
	
	/** Set index. */
	void SetIndex(int index);
	
	/** Identifier. */
	inline const decString &GetID() const{ return pID; }
	
	/** Set identifier. */
	void SetID(const char *id);
	
	/** Name. */
	inline const decString &GetName() const{ return pName; }
	
	/** Set name. */
	void SetName(const char *name);
	
	/** Type. */
	inline deInputDeviceAxis::eAxisTypes GetType() const{ return pType; }
	
	/** Set type. */
	void SetType(deInputDeviceAxis::eAxisTypes type);
	
	/** Component identifier. */
	inline const decString &GetComponentID() const{ return pComponentId; }
	
	/** Set component identifier. */
	void SetComponentID(const char *id);
	
	/** Axis direction. */
	inline deInputDeviceAxis::eAxisDirections GetDirection() const{ return pDirection; }
	
	/** Set axis direction. */
	void SetDirection(deInputDeviceAxis::eAxisDirections direction);
	
	
	/** Display image. */
	inline const deImage::Ref &GetDisplayImage() const{ return pDisplayImage; }
	
	/** Display icons (deImage*). */
	inline const decTObjectOrderedSet<deImage> &GetDisplayIcons() const{ return pDisplayIcons; }
	
	/** Set display image and icons. */
	void SetDisplayImages(const char *name);
	
	/** Display text. */
	inline const decString &GetDisplayText() const{ return pDisplayText; }
	
	/** Set display text. */
	void SetDisplayText(const char *text);
	
	
	
	/** Minimum value. */
	inline int GetMinimum() const{ return pMinimum; }
	
	/** Set minimum value. */
	void SetMinimum(int minimum);
	
	/** Maximum value. */
	inline int GetMaximum() const{ return pMaximum; }
	
	/** Set maximum value. */
	void SetMaximum(int maximum);
	
	/** Fuzz. */
	inline int GetFuzz() const{ return pFuzz; }
	
	/** Set fuzz. */
	void SetFuzz(int fuzz);
	
	/** Flat. */
	inline int GetFlat() const{ return pFlat; }
	
	/** Set flat. */
	void SetFlat(int flat);
	
	/** Limit flat to minimum percentage of value range. */
	void LimitFlat(float percentage);
	
	/** Axis is absolute. */
	inline bool GetAbsolute() const{ return pAbsolute; }
	
	/** Set if axis is absolute. */
	void SetAbsolute(bool absolute);
	
	/** Wheel around other axis. */
	inline bool GetWheelOtherAxis() const{ return pWheelOtherAxis; }
	
	/** Set to wheel around other axis. */
	void SetWheelOtherAxis(bool otherAxis);
	
	/** Wheel changed value. */
	inline int GetWheelChange() const{ return pWheelChange; }
	
	/** Set wheel change value. */
	void SetWheelChange(int change, int modifiers, const timeval &eventTime);
	
	/** Increment wheel change value. */
	void IncrementWheelChange(int amount, int modifiers, const timeval &eventTime);
	
	/** Value. */
	inline float GetValue() const{ return pValue; }
	
	/** Set value. */
	void SetValue(float value);
	
	
	
	/** X11 specific code. */
	inline int GetX11Code() const{ return pX11Code; }
	
	/** Set X11 specific code. */
	void SetX11Code(int code);
	
	/** Libevdev specific event code. */
	inline int GetEvdevCode() const{ return pEvdevCode; }
	
	/** Set libevdev specific event code. */
	void SetEvdevCode(int code);
	
	
	
	/** Update engine input device information axis. */
	void GetInfo(deInputDeviceAxis &info) const;
	
	/** Process event collecting changes. */
	void EvdevProcessEvent(dexsiDevice &device, const input_event &event);
	
	/** Send events if present. */
	void SendEvents(dexsiDevice &device);
	/*@}*/
	
	
	
private:
	void pUpdateDeadZone();
};

#endif
