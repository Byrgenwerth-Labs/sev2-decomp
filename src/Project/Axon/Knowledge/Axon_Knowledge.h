#pragma once

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Knowledge/Axon_Knowledge_System.h"

// pdbx: 0x3886, 64 bytes
struct Axon_Knowledge {
    /* 0x0000 */ unsigned int m_uKnowledgeID;
    /* 0x0004 */ unsigned int m_uSourceGuid;
    /* 0x0008 */ unsigned int m_uSourceClassification;
    /* 0x000C */ int m_iSenseID;
    /* 0x0010 */ unsigned int m_uTypeInformation;
    /* 0x0014 */ float m_fAge;
    /* 0x0018 */ float m_fThreatValue;
    /* 0x001C */ Asura_Vector_3 m_xPosition;
    /* 0x0028 */ Asura_Vector_3 m_xDirection;
    /* 0x0034 */ float m_fDistance;
    /* 0x0038 */ unsigned int m_uProjectData;
    /* 0x003C */ float m_fIndividualLifeTime;
    bool Equals(const Axon_Knowledge &, const bool) const;
    bool HasAnIndividualLifeTime() const;











































    // match: 0x0188EB00
    Axon_Knowledge()
        : m_uKnowledgeID(0u), m_uSourceGuid(999u), m_uSourceClassification(0u), m_iSenseID(-1), m_uTypeInformation(0u), m_fAge(0.0f), m_fThreatValue(0.0f), m_xPosition(Asura_Maths::ZeroVector3), m_xDirection(Asura_Maths::ZeroVector3), m_fDistance(0.0f), m_uProjectData(0u), m_fIndividualLifeTime(0.0f)
    {
    }
    // match: 0x0188F730
    void Reset()
    {
        m_uKnowledgeID = 0;
        m_uSourceGuid = 999;
        m_uSourceClassification = 0;
        m_iSenseID = -1;
        m_uTypeInformation = 0;
        m_fAge = 0.0f;
        m_fThreatValue = 0.0f;
        m_xPosition = Asura_Maths::ZeroVector3;
        m_xDirection = Asura_Maths::ZeroVector3;
        m_fDistance = 0.0f;
        m_uProjectData = 0;
        m_fIndividualLifeTime = 0.0f;
    }
















    // match: 0x0188D2B0
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream)
    {
        Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
        xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION);

        if (xReadHelper.GetVersion() > uCURRENT_CHUNK_VERSION) {


            ASURA_ASSERTF(false, "Axon_Knowledge::ReadFromChunkStream\nUnhandled chunk version (%u)", xReadHelper.GetVersion());
        }

        xReadHelper.Read(0, m_uKnowledgeID);
        xReadHelper.Read(0, m_uSourceGuid);
        xReadHelper.Read(0, m_uSourceClassification);
        xReadHelper.Read(0, m_iSenseID);
        xReadHelper.Read(0, m_uTypeInformation);
        xReadHelper.Read(0, m_fAge);
        xReadHelper.Read(0, m_fThreatValue);
        xReadHelper.Read(0, m_xPosition);
        xReadHelper.Read(0, m_xDirection);
        xReadHelper.Read(0, m_fDistance);
        xReadHelper.Read(0, m_uProjectData);
        xReadHelper.Read(1, m_fIndividualLifeTime);
        Axon_Knowledge_System<Axon_Knowledge>::RegisterKnowledgeID(m_uKnowledgeID);
    }
    // match: 0x0188D620
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const
    {
        xStream << uCURRENT_CHUNK_VERSION;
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
        xStream << m_uProjectData;
        xStream << m_fIndividualLifeTime;
    }

    // match: 0x0188FE00
    unsigned int GetGuid() const { return m_uSourceGuid; }
    // match: 0x0188FF30
    bool IsDestroyed() const { return false; }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
