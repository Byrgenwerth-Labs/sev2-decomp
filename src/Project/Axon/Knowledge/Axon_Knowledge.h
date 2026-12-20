#pragma once

class Asura_Chunk_Stream;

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
    Axon_Knowledge();
    void Reset();
    bool Equals(const Axon_Knowledge &, const bool) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetGuid() const;
    bool IsDestroyed() const;
    bool HasAnIndividualLifeTime() const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
