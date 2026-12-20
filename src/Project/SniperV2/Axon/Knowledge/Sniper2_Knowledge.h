#pragma once

class Asura_Chunk_Stream;
class Asura_String;

const float fSNIPER2_KNOWLEDGE_INVALID_TIMER = LargeFloat;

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
