#pragma once

#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F5C, 12 bytes
class Asura_Msg_Attachment_Create : public Asura_Msg_Attachment {
public:
    enum {
        MARKER_NAME_MAX_LENGTH = 32,
    };
    typedef Asura_Msg_Attachment PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetMarkerID(unsigned int uMarkerID);
    unsigned int GetMarkerID() const;
    void SetBlueprintID(unsigned int uBlueprintID);
    unsigned int GetBlueprintID() const;
private:
    /* 0x0004 */ unsigned int m_uMarkerID;
    /* 0x0008 */ unsigned int m_uBlueprintID;
};













































// match: 0x00E21980
inline unsigned int Asura_Msg_Attachment_Create::GetMarkerID() const { return m_uMarkerID; }

// match: 0x00E219C0
inline unsigned int Asura_Msg_Attachment_Create::GetBlueprintID() const { return m_uBlueprintID; }
