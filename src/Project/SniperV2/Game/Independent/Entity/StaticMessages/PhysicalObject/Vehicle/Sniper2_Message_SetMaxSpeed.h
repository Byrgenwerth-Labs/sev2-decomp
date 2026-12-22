#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;

class Sniper2_Message_SetMaxSpeed : public Asura_StaticMessage_Base {
    typedef Asura_StaticMessage_Base PARENT;

public:
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    // match: 0x01519A40
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }
    // match: 0x014796F0
    float GetMaxSpeed() const { return m_fMaxSpeed; }
    // match: 0x01479730
    bool GetIsInstant() const { return m_bInstant; }

    enum {
        CURRENT_VERSION = 2
    };

private:
    float m_fMaxSpeed;
    bool m_bInstant;
    static Sniper2_Message_SetMaxSpeed *s_pxCurrentMsgData;
};
