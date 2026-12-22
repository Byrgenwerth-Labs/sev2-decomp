#pragma once

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Knowledge/Axon_Knowledge_System.h"

class Asura_String;

const float fSNIPER2_KNOWLEDGE_INVALID_TIMER = LargeFloat;
const float fMAX_VISION_TIMER = 100.0f; // guess: its header (a constant of the 5 objects that use it, each of which reads this header; so do 169 others)
// pdbx: 0xD7B3, 100 bytes
class Sniper2_Knowledge {
public:
    enum StateInfo {
        STATE_INFO_NOT_SET = 0,
        STATE_INFO_CURRENT = 1,
        STATE_INFO_HISTORICAL = 2,
        STATE_INFO_DONT_CARE = 3,
        MAX_STATE_INFOS = 4,
    };
    struct ValueAndName {
        /* 0x0000 */ unsigned int m_uValue;
        /* 0x0004 */ Asura_String m_xName;
    };
    /* 0x0000 */ unsigned int m_uKnowledgeID;
    /* 0x0004 */ unsigned int m_uSourceGuid;
    /* 0x0008 */ unsigned int m_uSourceClassification;
    /* 0x000C */ int m_iSenseID;
    /* 0x0010 */ unsigned int m_uTypeInformation;
    /* 0x0014 */ float m_fAge;
    /* 0x0018 */ float m_fAgeSinceCurrent;
    /* 0x001C */ float m_fAgeForOwnKnowledge;
    /* 0x0020 */ float m_fThreatValue;
    /* 0x0024 */ Asura_Vector_3 m_xPosition;
    /* 0x0030 */ Asura_Vector_3 m_xFootPosition;
    /* 0x003C */ Asura_Vector_3 m_xDirection;
    /* 0x0048 */ float m_fDistance;
    /* 0x004C */ float m_fTimer;
    /* 0x0050 */ unsigned int m_uStateInformation;
    /* 0x0054 */ bool m_bPriorityTarget;
    /* 0x0058 */ unsigned int m_uPropagatedFrom;
    /* 0x005C */ unsigned int m_uSourceUniqueID;
    /* 0x0060 */ unsigned int m_uActualSource;
    Sniper2_Knowledge();
    void Reset();
    bool Equals(const Sniper2_Knowledge &, const bool) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetGuid() const;
    bool IsDestroyed() const;
    static const Asura_String &GetStateString(unsigned int uState);
private:
    static Sniper2_Knowledge::ValueAndName s_xKnowledgeStates[];
    static const unsigned int uCURRENT_CHUNK_VERSION;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION;
};

// guess: its header (that of the states it names)
const unsigned int s_uSNIPER2_AI_KNOWLEDGE_STATE_ENUM_HASH = 0x022DF815;











































// match: 0x014625D0
inline Sniper2_Knowledge::Sniper2_Knowledge() : m_uKnowledgeID(0u), m_uSourceGuid(ASURA_GUID_UNREGISTERED), m_uSourceClassification(0u), m_iSenseID(-1), m_uTypeInformation(0u), m_fAge(0.0f), m_fAgeSinceCurrent(0.0f), m_fAgeForOwnKnowledge(0.0f), m_fThreatValue(0.0f), m_xPosition(Asura_Maths::ZeroVector3), m_xFootPosition(Asura_Maths::ZeroVector3), m_xDirection(Asura_Maths::ZeroVector3), m_fDistance(0.0f), m_fTimer(fSNIPER2_KNOWLEDGE_INVALID_TIMER), m_uStateInformation(0u), m_bPriorityTarget(false), m_uPropagatedFrom(ASURA_GUID_UNREGISTERED), m_uSourceUniqueID(0u), m_uActualSource(ASURA_GUID_UNREGISTERED) {
}







// match: 0x014C4020
inline void Sniper2_Knowledge::Reset()
{
    m_uKnowledgeID = 0u;
    m_uSourceGuid = 999u;
    m_uSourceClassification = 0u;
    m_iSenseID = -1;
    m_uTypeInformation = 0u;
    m_fAge = 0.0f;
    m_fAgeSinceCurrent = 0.0f;
    m_fAgeForOwnKnowledge = 0.0f;
    m_fThreatValue = 0.0f;
    m_xPosition = Asura_Maths::ZeroVector3;
    m_xFootPosition = Asura_Maths::ZeroVector3;
    m_xDirection = Asura_Maths::ZeroVector3;
    m_fDistance = 0.0f;
    m_fTimer = fSNIPER2_KNOWLEDGE_INVALID_TIMER;
    m_uStateInformation = 0u;
    m_bPriorityTarget = false;
    m_uPropagatedFrom = 999u;
    m_uSourceUniqueID = 0u;
    m_uActualSource = 999u;




}






















// match: 0x014C0250
inline void Sniper2_Knowledge::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(9u, ~0u)) {
        return;
    }


    xHelper.Read<unsigned int>(0u, m_uKnowledgeID);
    xHelper.Read<unsigned int>(0u, m_uSourceGuid);
    xHelper.Read<unsigned int>(0u, m_uSourceClassification);
    xHelper.Read<int>(0u, m_iSenseID);
    xHelper.Read<unsigned int>(0u, m_uTypeInformation);
    xHelper.Read<float>(0u, m_fAge);
    xHelper.Read<float>(0u, m_fThreatValue);
    xHelper.Read<Asura_Vector_3>(0u, m_xPosition);
    xHelper.Read<Asura_Vector_3>(0u, m_xDirection);
    xHelper.Read<float>(0u, m_fDistance);


    unsigned int uDummyProjectData;
    xHelper.ReadOld<unsigned int>(0u, 1u, uDummyProjectData);



    xHelper.Read<float>(1u, m_fTimer);




    xHelper.Read<unsigned int>(2u, m_uStateInformation, m_uTypeInformation);

    xHelper.Read<bool>(3u, m_bPriorityTarget, false);
    xHelper.Read<float>(4u, m_fAgeSinceCurrent, 0.0f);
    xHelper.Read<unsigned int>(5u, m_uPropagatedFrom, 999u);
    xHelper.Read<Asura_Vector_3>(6u, m_xFootPosition, m_xPosition);
    xHelper.Read<unsigned int>(7u, m_uSourceUniqueID, 0u);
    xHelper.Read<unsigned int>(8u, m_uActualSource, m_uSourceGuid);
    xHelper.Read<float>(9u, m_fAgeForOwnKnowledge, 0.0f);
    Axon_Knowledge_System<Sniper2_Knowledge>::RegisterKnowledgeID(m_uKnowledgeID);
}
// match: 0x014C08F0
inline void Sniper2_Knowledge::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 9u;

    xStream << m_uKnowledgeID;
    xStream << m_uSourceGuid;
    xStream << m_uSourceClassification;
    xStream << m_iSenseID;
    xStream << m_uTypeInformation;
    xStream << m_fAge;
    xStream << m_fThreatValue;
    xStream << m_xPosition;
    xStream << m_xDirection;
    xStream << m_fDistance;
    xStream << m_fTimer;
    xStream << m_uStateInformation;
    xStream << m_bPriorityTarget;
    xStream << m_fAgeSinceCurrent;
    xStream << m_uPropagatedFrom;
    xStream << m_xFootPosition;
    xStream << m_uSourceUniqueID;
    xStream << m_uActualSource;
    xStream << m_fAgeForOwnKnowledge;
}
// match: 0x01453E90
inline unsigned int Sniper2_Knowledge::GetGuid() const { return m_uSourceGuid; }
// match: 0x01460F90
inline bool Sniper2_Knowledge::IsDestroyed() const { return false; }
// match: 0x014EDA50
inline const Asura_String &Sniper2_Knowledge::GetStateString(unsigned int uState)
{
    for (unsigned int u = 0; u <= MAX_STATE_INFOS; u++)
    {
        if (s_xKnowledgeStates[u].m_uValue == uState)
        {
            return s_xKnowledgeStates[u].m_xName;
        }
    }

    return s_xKnowledgeStates[0].m_xName;
}
