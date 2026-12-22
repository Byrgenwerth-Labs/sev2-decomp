#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x234E5, 4 bytes
class Axon_Msg_GS2_Pathfind_To_Node : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetDestinationNodeGuid(unsigned int);


































    // match: 0x017FBCA0
    unsigned int GetDestinationNodeGuid() const { return m_uDestNodeGuid; }
private:
    /* 0x0000 */ unsigned int m_uDestNodeGuid;
    static Axon_Msg_GS2_Pathfind_To_Node *s_pxGS2PathfindToNodeMessage;
public:
};
