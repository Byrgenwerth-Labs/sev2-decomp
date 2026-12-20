#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// guess: Asura_Message_GUIMenu_Activate: out-of-line functions in Asura_Message_GUIMenu_Activate.cpp (2)
// pdbx: 0x23F40, 4 bytes
class Asura_Message_GUIMenu_Activate : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetHashMenuPageID(unsigned int);
    unsigned int GetHashMenuPageID() const;
private:
    /* 0x0000 */ unsigned int m_uHashMenuPageID;
    static int s_iSelectedMenuIndex;
    static Asura_Message_GUIMenu_Activate *s_pxSelectedMenuMsgData;
public:
};
