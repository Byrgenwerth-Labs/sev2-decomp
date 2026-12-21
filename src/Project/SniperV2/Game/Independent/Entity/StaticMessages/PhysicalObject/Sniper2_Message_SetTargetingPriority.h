#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;

class Sniper2_Message_SetTargetingPriority : public Asura_StaticMessage_Base {
    typedef Asura_StaticMessage_Base PARENT;
public:
    enum SNIPER2_TARGETING_PRIORITIES {
        SNIPER2_TARGETING_PRIORITISE = 0,
        SNIPER2_TARGETING_IGNORE = 1,
        SNIPER2_MAX_NUM_TARGETING_PRIORITIES = 2
    };

    enum SNIPER2_TARGET_TYPES {
        SNIPER2_TARGET_TYPE_FACTION = 0,
        SNIPER2_TARGET_TYPE_SPECIFICGUID = 1,
        SNIPER2_TARGET_TYPE_VEHICLE = 2,
        SNIPER2_TARGET_TYPE_NONE = 3,
        SNIPER2_TARGET_TYPE_ALL_BUT_PLAYERS = 4,
        SNIPER2_TARGET_TYPE_SNIPERS = 5,
        SNIPER2_TARGET_TYPE_SPOTTERS = 6,
        SNIPER2_MAX_NUM_TARGET_TYPES = 7
    };

public:
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;


















    // match: 0x015159E0
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }

    // match: 0x0144D190
    int GetTargetingPriority() const { return m_iTargetingPriority; }
    // match: 0x0144D1D0
    int GetTargetType() const { return m_iTargetType; }
    // match: 0x014BE890
    unsigned int GetAllegiance() const { return m_uFaction; }
    // match: 0x0144D210
    unsigned int GetSpecificGuid() const { return m_uSpecificGuid; }

private:
    int m_iTargetingPriority;
    int m_iTargetType;
    unsigned int m_uFaction;
    unsigned int m_uSpecificGuid;

    enum {
        CURRENT_VERSION = 0
    };
};
