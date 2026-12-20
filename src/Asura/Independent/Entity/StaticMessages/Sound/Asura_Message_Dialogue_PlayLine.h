#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23E6B, 8 bytes
class Asura_Message_Dialogue_PlayLine : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetLineID(unsigned int);
    unsigned int GetLineID() const;
    void SetHandlerID(unsigned int);
    unsigned int GetHandlerID() const;
private:
    /* 0x0000 */ unsigned int m_uLineID;
    /* 0x0004 */ unsigned int m_uHandlerID;
public:
};







































// match: 0x0119BE10
inline unsigned int Asura_Message_Dialogue_PlayLine::GetLineID() const { return m_uLineID; }
