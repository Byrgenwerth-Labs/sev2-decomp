#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F17, 8 bytes
class Asura_Message_Dialogue_ToggleLine : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 1,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetDefaults();
    void SetLineID(unsigned int);
    // match: 0x00E62430
    unsigned int GetLineID() const { return m_uLineID; }
    void SetEnabled(bool);
    // match: 0x00E62470
    bool GetEnabled() const { return m_bEnable; }
private:
    /* 0x0000 */ unsigned int m_uLineID;
    /* 0x0004 */ bool m_bEnable;
public:
};
