#pragma once

#include "Input/Asura_ControlMapping.h"

class Asura_ControlMappingSetup;

// vtable: 0x01973170
class Asura_ControlMapping_DeviceShake : public Asura_ControlMapping {
public:
    // match: 0x00FF7360
    virtual ASURA_CONTROL_MAPPING_TYPES GetType() const { return ASURA_CONTROL_MAPPING_DEVICE_SHAKE; }
protected:
    // match: 0x00FF73A0
    Asura_ControlMapping_DeviceShake(const Asura_ControlMappingSetup &xMappingSetup)
        : Asura_ControlMapping(xMappingSetup)
    {
    }
};

// vtable: 0x01973140
class Asura_ControlMapping_DeviceShake_DefaultImpl : public Asura_ControlMapping_DeviceShake {
    friend class Asura_ControlMap;
public:
    // match: 0x00FF7640
    virtual void ResetValue() {}
    // match: 0x00FF7680
    virtual void UpdateValue(const bool bActive, float &fValue)
    {
        m_bActive = bActive;
        fValue = 0.0f;
    }
protected:
    // match: 0x00FF71E0
    Asura_ControlMapping_DeviceShake_DefaultImpl(const Asura_ControlMappingSetup &xMappingSetup)
        : Asura_ControlMapping_DeviceShake(xMappingSetup)
    {
    }
};
