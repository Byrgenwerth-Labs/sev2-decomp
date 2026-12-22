#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
class Asura_String;













class Sniper2_Message_ShootAtTarget : public Asura_StaticMessage_Base {
    typedef Asura_StaticMessage_Base PARENT;

public:
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;


    // match: 0x01518890
    int GetDataSize(Asura_StaticMessage *pxStaticMessage) const { return sizeof(*this); }
    // match: 0x014640C0
    unsigned int GetShootAtGuid() const { return m_uShootAtGuid; }
    // match: 0x01464100
    bool GetIsTurret() const { return m_bIsTurret; }
    static void UpdateShootAtEntityText(const Asura_StaticMessage &xMsg, Asura_String &xText);

private:
    unsigned int m_uShootAtGuid;
    bool m_bIsTurret;
    static Sniper2_Message_ShootAtTarget *s_pxCurrentMsgData;

    enum {
        CURRENT_VERSION = 2
    };
};
