#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;


















































// pdbx: 0x23F59, 4 bytes
class Asura_Msg_Attachment : public Asura_StaticMessage_Base {
public:
    enum {
        ATTACH_NAME_MAX_LENGTH = 32,
    };
    enum {
        CURRENT_VERSION = 1,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x00E3A3F0
    void SetAttachID(unsigned int uAttachID) { m_uAttachID = uAttachID; }
    // match: 0x00E21900
    unsigned int GetAttachID() const { return m_uAttachID; }
private:
    /* 0x0000 */ unsigned int m_uAttachID;
public:
};
