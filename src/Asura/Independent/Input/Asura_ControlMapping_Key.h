#pragma once

#include "Input/Asura_ControlMapping.h"



































// vtable: 0x019738B8
class Asura_ControlMapping_Key : public Asura_ControlMapping {
public:
    Asura_ControlMapping_Key(const Asura_ControlMappingSetup &);
private:
    Asura_ControlMapping_Key();
    Asura_ControlMapping_Key(const Asura_ControlMapping_Key &);
public:
    Asura_ControlMapping::KeyHoldType GetHoldType() const;
    virtual void ResetValue();
    virtual void UpdateValue(const bool, float &);
    // match: 0x00FFD570
    virtual int GetControlID() const { return m_iKeyID; }
    // match: 0x00FFD5B0
    virtual void SetControlID(int iKeyID) { m_iKeyID = iKeyID; }
    // match: 0x00FFD600
    virtual ASURA_CONTROL_MAPPING_TYPES GetType() const { return ASURA_CONTROL_MAPPING_KEY; }
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
protected:
    int m_iKeyID;
    Asura_ControlMapping::KeyHoldType m_eKeyHoldType;
    float m_fMinActivateThreshold;
    float m_fMinThreshold;
    float m_fMaxThreshold;
    float m_fRawOldValue;
    float m_fRawNewValue;
    float m_fLastValue;
    float CalculateValue(const Asura_ControlMapping::KeyHoldType, const float, const float);
    typedef Asura_ControlMapping PARENT;
private:
    Asura_ControlMapping_Key &operator=(const Asura_ControlMapping_Key &);
};
