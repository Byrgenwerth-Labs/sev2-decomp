#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F31, 28 bytes
class Asura_Message_DynamicLight_Fade : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);




















































    // match: 0x00DBB9F0
    void SetTargetRedValue(float fRedValue) { m_fTargetR = fRedValue; }
    // match: 0x00DBACE0
    float GetTargetRedValue() const { return m_fTargetR; }
    // match: 0x00DBBA40
    void SetTargetGreenValue(float fGreenValue) { m_fTargetG = fGreenValue; }
    // match: 0x00DBAD20
    float GetTargetGreenValue() const { return m_fTargetG; }
    // match: 0x00DBBA90
    void SetTargetBlueValue(float fBlueValue) { m_fTargetB = fBlueValue; }
    // match: 0x00DBAD60
    float GetTargetBlueValue() const { return m_fTargetB; }
    // match: 0x00DBBAE0
    void SetTargetRangeValue(float fTargetRange) { m_fTargetRange = fTargetRange; }
    // match: 0x00DBADA0
    float GetTargetRangeValue() const { return m_fTargetRange; }
    // match: 0x00DBBB30
    void SetTargetIntensityValue(float fTargetIntensity) { m_fTargetIntensity = fTargetIntensity; }
    // match: 0x00DBADE0
    float GetTargetIntensityValue() const { return m_fTargetIntensity; }
    // match: 0x00DBBB80
    void SetDuration(float fDuration) { m_fDuration = fDuration; }
    // match: 0x00DBAE20
    float GetDuration() const { return m_fDuration; }
    // match: 0x00DBBBD0
    void SetFlags(unsigned int uFlags) { m_uFlags = uFlags; }
    // match: 0x00DBAE60
    unsigned int GetFlags() const { return m_uFlags; }
private:
    /* 0x0000 */ float m_fTargetR;
    /* 0x0004 */ float m_fTargetG;
    /* 0x0008 */ float m_fTargetB;
    /* 0x000C */ float m_fTargetRange;
    /* 0x0010 */ float m_fTargetIntensity;
    /* 0x0014 */ float m_fDuration;
    /* 0x0018 */ unsigned int m_uFlags;
public:
};
