#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
class Asura_Dialog;
struct Asura_StaticMessage;

// pdbx: 0x23F1E, 4 bytes
class Asura_Message_TeleportEntity : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetGuidToTeleport(unsigned int);
    // match: 0x00DD18B0
    unsigned int GetGuidToTeleport() const { return m_uGuidToTeleport; }
    static Asura_Dialog *GetTeleportEntityDialog();
    static void SetTeleportEntityDialog(Asura_Dialog *);
private:
    /* 0x0000 */ unsigned int m_uGuidToTeleport;
    static Asura_StaticMessage *s_pxSelectedStaticMessage;
    static Asura_Dialog *s_pxTeleportEntityDialog;
public:
};
