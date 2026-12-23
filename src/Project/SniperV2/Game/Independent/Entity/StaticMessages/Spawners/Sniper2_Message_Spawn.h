#pragma once

#include "Core/Sniper2_CollisionAvoidance_Controller.h"
#include "Entity/StaticMessages/Spawners/Asura_Message_Spawn.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x2390D, 28 bytes
class Sniper2_Message_Spawn : public Asura_Message_Spawn {
public:
    enum {
        CURRENT_VERSION = 1004,
    };
    typedef Asura_Message_Spawn PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;

























    // match: 0x01516150
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }

    // match: 0x01620110
    SNIPER2_AI_ALERT_STATE GetAlertState() const { return m_eAlertState; }
    // match: 0x01620150
    bool IsPlayerKnowledge() const { return m_bPlayerKnowledge; }
    void SetAlertState(SNIPER2_AI_ALERT_STATE);
    void SetIsPlayerKnowledge(bool);
private:
    /* 0x0014 */ SNIPER2_AI_ALERT_STATE m_eAlertState;
    /* 0x0018 */ bool m_bPlayerKnowledge;
public:
};
