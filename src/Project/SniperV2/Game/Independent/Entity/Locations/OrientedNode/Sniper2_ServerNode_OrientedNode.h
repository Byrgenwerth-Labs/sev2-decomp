#pragma once

#include "Entity/Locations/OrientedNode/Asura_ServerNode_OrientedNode.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;

// vtable: 0x019EC850
// pdbx: 0x155CD, 104 bytes, vtable 0x019EC850
class Sniper2_ServerNode_OrientedNode : public Asura_ServerNode_OrientedNode {
public:
    enum NodeType {
        GUARD_NODE = 0,
        FORMATION_NODE = 1,
        LOOKAT_NODE = 2,
        MAX_NODE_TYPES = 3,
    };
    typedef Asura_ServerNode_OrientedNode PARENT;
    Sniper2_ServerNode_OrientedNode(unsigned int uGuid);
    virtual ~Sniper2_ServerNode_OrientedNode();
    static void CreateFromChunkStream(unsigned int uGUID, Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    static Asura_Entity *Create(unsigned int uGuid);
    static Sniper2_ServerNode_OrientedNode *FindEntity(unsigned int uGuid);
    static const Asura_Hashed_List<Sniper2_ServerNode_OrientedNode> *GetList();
    unsigned int GetPatrolOrder() const;
    unsigned int GetRandomWeighting() const;
    float GetWaitTime() const;
    bool GetRandomOffsetBool() const;
    float GetWaitTimeRandomOffset() const;
    void SetPatrolOrder(unsigned int);
    unsigned int GetNodeType();
    void SetNodeType(unsigned int);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
    static Asura_Hashed_List<Sniper2_ServerNode_OrientedNode> s_xList;
    /* 0x0050 */ unsigned int m_uRandomWeighting;
    /* 0x0054 */ unsigned int m_uPatrolOrder;
    /* 0x0058 */ float m_fWaitTime;
    /* 0x005C */ float m_fWaitTimeRandomOffset;
    /* 0x0060 */ unsigned int m_eNodeType;
    union {
        /* 0x0064 */ unsigned int m_uFlags;
        /* 0x0064:0 */ unsigned int m_bWaitTimeRandomOffset : 1;
    };
};
