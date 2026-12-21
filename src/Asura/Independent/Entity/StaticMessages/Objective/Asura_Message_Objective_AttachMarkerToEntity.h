#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
class Asura_Dialog;
struct Asura_StaticMessage;

// pdbx: 0x23EC8, 4 bytes
class Asura_Message_Objective_AttachMarkerToEntity : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    unsigned int GetEntityToAttachTo() const;
private:
    static Asura_Message_Objective_AttachMarkerToEntity *s_pxData;
    static Asura_Dialog *s_pxEventMarkerDialog;
    /* 0x0000 */ unsigned int m_uEntity;
public:
};


























// match: 0x00E06110
inline unsigned int Asura_Message_Objective_AttachMarkerToEntity::GetEntityToAttachTo() const { return m_uEntity; }
