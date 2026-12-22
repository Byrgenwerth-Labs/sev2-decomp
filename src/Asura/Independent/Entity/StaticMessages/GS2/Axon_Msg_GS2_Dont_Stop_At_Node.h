#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x234E3, 8 bytes
class Axon_Msg_GS2_Dont_Stop_At_Node : public Asura_StaticMessage_Base {
public:
    enum {
        NEXT_NODE = 0,
        ALL_NODES = 1,
        SPECIFIC_NODE = 2,
        CLEAR_SETTINGS = 3,
    };
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetNodeType(int);

    void SetNodeGuid(unsigned int);



























    // match: 0x017FBB60
    int GetNodeType() const { return m_iNodeType; }
    // match: 0x017FBBA0
    unsigned int GetNodeGuid() const { return m_uNodeGuid; }
private:
    /* 0x0000 */ int m_iNodeType;
    /* 0x0004 */ unsigned int m_uNodeGuid;
public:
private:
    static Axon_Msg_GS2_Dont_Stop_At_Node *s_pxThis;
    static bool s_bRequestRefreshMessageOverlay;
};
