#ifndef _DEAINPDEVICECOMPONENT_H_
#define _DEAINPDEVICECOMPONENT_H_

#include <dragengine/common/string/decString.h>
#include <dragengine/input/deInputDeviceComponent.h>

class deInputDeviceComponent;



/**
 * \brief Android input device component.
 */
class deainpDeviceComponent{
private:
	decString pID;
	decString pName;
	deInputDeviceComponent::eComponentTypes pType;
	
	
	
public:
	/** \name Constructors and Destructors */
	/*@{*/
	/** \brief Create device component. */
	deainpDeviceComponent();
	
	/** \brief Clean up device component. */
	~deainpDeviceComponent();
	/*@}*/
	
	
	
	/** \name Management */
	/*@{*/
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
	
	/** \brief Update engine input device component information. */
	void GetInfo(deInputDeviceComponent &info) const;
	/*@}*/
};

#endif
