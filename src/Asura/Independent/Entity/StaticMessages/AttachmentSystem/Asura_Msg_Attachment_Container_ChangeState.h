#pragma once

#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;




















































// pdbx: 0x23F5F, 8 bytes
class Asura_Msg_Attachment_Container_ChangeState : public Asura_Msg_Attachment {
public:
    enum {
        STATE_NAME_MAX_LENGTH = 32,
    };
    typedef Asura_Msg_Attachment PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x00E3A440
    void SetStateID(unsigned int uStateID) { m_uStateID = uStateID; }
    // match: 0x00E21940
    unsigned int GetStateID() const { return m_uStateID; }
private:
    /* 0x0004 */ unsigned int m_uStateID;
};
