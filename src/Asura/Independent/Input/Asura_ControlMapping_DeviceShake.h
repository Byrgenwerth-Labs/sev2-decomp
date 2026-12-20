#pragma once

#include "Input/Asura_ControlMapping.h"

class Asura_ControlMappingSetup;

// pdbx: 0x23EAC, 20 bytes, vtable 0x01973170
class Asura_ControlMapping_DeviceShake : public Asura_ControlMapping {
public:
    virtual ASURA_CONTROL_MAPPING_TYPES GetType() const;
protected:
    Asura_ControlMapping_DeviceShake(const Asura_ControlMappingSetup &xMappingSetup);
};

// pdbx: 0x23EBB, 20 bytes, vtable 0x01973140
class Asura_ControlMapping_DeviceShake_DefaultImpl : private Asura_ControlMapping_DeviceShake {
public:
    virtual void ResetValue();
    virtual void UpdateValue(const bool bActive, float &fValue);
protected:
    Asura_ControlMapping_DeviceShake_DefaultImpl(const Asura_ControlMappingSetup &xMappingSetup);
};
