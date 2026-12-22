#pragma once

#include "Core/Sniper2_CollisionAvoidance_Controller.h"
#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x2392C, 8 bytes
class Sniper2_Message_SetAlertState : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 2,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    // match: 0x0144D110
    SNIPER2_AI_ALERT_STATE GetAlertState() const { return m_eAlertState; }
    // match: 0x0144D150
    bool IsPlayerKnowledge() const { return m_bPlayerKnowledge; }








    // match: 0x01515C70
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }
private:
    /* 0x0000 */ SNIPER2_AI_ALERT_STATE m_eAlertState;
    /* 0x0004 */ bool m_bPlayerKnowledge;
public:
};
