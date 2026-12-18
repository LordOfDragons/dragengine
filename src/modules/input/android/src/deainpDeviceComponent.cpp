#include "deainpDeviceComponent.h"

#include <dragengine/input/deInputDeviceComponent.h>



// Class deainpDeviceComponent
////////////////////////////////

// Constructor, destructor
////////////////////////////

deainpDeviceComponent::deainpDeviceComponent() :
pType(deInputDeviceComponent::ectGeneric){
}

deainpDeviceComponent::~deainpDeviceComponent() = default;



// Management
///////////////

void deainpDeviceComponent::SetID(const char *id){
	pID = id;
}

void deainpDeviceComponent::SetName(const char *name){
	pName = name;
}

void deainpDeviceComponent::SetType(deInputDeviceComponent::eComponentTypes type){
	pType = type;
}

void deainpDeviceComponent::GetInfo(deInputDeviceComponent &info) const{
	info.SetID(pID);
	info.SetName(pName);
	info.SetType(pType);
}
