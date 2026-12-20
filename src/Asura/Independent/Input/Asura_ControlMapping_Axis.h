#pragma once

#include "Input/Asura_ControlMapping.h"


























































// vtable: 0x01973368
class Asura_ControlMapping_Axis : public Asura_ControlMapping {
public:
    Asura_ControlMapping_Axis(const Asura_ControlMappingSetup &);
    Asura_ControlMapping_Axis(const unsigned int, const unsigned int, const float, const float *const, const float *const, const float *const, const bool, const float *const);
private:
    Asura_ControlMapping_Axis();
    Asura_ControlMapping_Axis(const Asura_ControlMapping_Axis &);
public:
    virtual void ResetValue();
    virtual void UpdateValue(const bool, float &);
    void GetKeyIds(unsigned int &, unsigned int &) const;
    void SetKeyId(unsigned int &, bool);
    // match: 0x00FF9FF0
    virtual ASURA_CONTROL_MAPPING_TYPES GetType() const { return ASURA_CONTROL_MAPPING_AXIS; }
protected:
    unsigned int m_uPositiveID;
    unsigned int m_uNegativeID;
    bool m_bUseRelatedAxis;
    float m_fReportedMagnitude;
    Asura_Vector_2 m_xReportedVector;
    const float m_fRotateTime;
    const float *const m_pfRotateTime;
    float m_fActivateThreshold;
    float m_fThreshold;
    float m_fAccelerationThreshold;
    float m_fAccelerationDuration;
    unsigned int m_uAccelerationGraph;
    float m_fCurrentAccelerationTime;
    float m_fValueToReport;
    const float m_fResponseTime;
    const float m_fDecayTime;
    const float m_fExponent;
    const float *const m_pfResponseTime;
    const float *const m_pfDecayTime;
    const float *const m_pfExponent;
private:
    Asura_ControlMapping_Axis &operator=(const Asura_ControlMapping_Axis &);
};
