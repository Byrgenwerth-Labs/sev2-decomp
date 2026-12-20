#pragma once

#include "Collections/Deprecated/Asura_LinkList.h"
#include "Entity/Locations/OrientedNode/Asura_ServerNode_OrientedNode.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_String;
class Axon_BehaviourParams;
class Axon_BehaviourTree;

// pdbx: 0x7F12, 108 bytes, vtable 0x0194CCE0
class Asura_ServerNode_GS2Node : public Asura_ServerNode_OrientedNode {
public:
    enum {
        MESSAGE_BLOCK_NODE_ARRIVAL = 0,
        MESSAGE_BLOCK_NODE_DEPARTURE = 1,
        NUM_MESSAGE_BLOCKS = 2,
    };
    typedef Asura_ServerNode_OrientedNode PARENT;
    Asura_ServerNode_GS2Node(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerNode_GS2Node();
    virtual bool IsAvailable() const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    void IncPendingCount();
    void DecPendingCount();
    bool HasPendingActors() const;
    void EnterNode(const unsigned int uActorGuid);
    void ExitNode(const unsigned int uActorGuid);
    Axon_BehaviourTree *GetBT() const;
    Axon_BehaviourParams *GetBespokeBTParams() const;
    bool ShouldTestForCollisions() const;
    bool ShouldIgnoreCollisions() const;
    bool ShouldFollowSurface(const bool bIgnoreToolsOptimisation) const;
    bool ShouldUseLinkWeights() const;
    float GetLinkWeight(const unsigned int uLink) const;
    unsigned short GetWaypointID() const;
    void SetWaypointID(const unsigned short usID);
    virtual void RenderDebugInfo();
    static void DoRenderDebugInfo();
    static Asura_Entity *Create(const unsigned int uGuid);
    static Asura_Hashed_List<Asura_ServerNode_GS2Node> *GetList();
    static Asura_ServerNode_GS2Node *FindEntity(const unsigned int uGuid);
protected:
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    const Asura_LinkList<unsigned int> &GetOccupierList() const;
private:
    void GetDefaultBTName(Asura_String &xName);
    union {
        /* 0x0050 */ unsigned int m_uFlags;
        struct {
            /* 0x0050:0 */ unsigned int m_bTestForCollisions : 1;
            /* 0x0050:1 */ unsigned int m_bFollowSurface : 1;
            /* 0x0050:2 */ unsigned int m_bFollowSurfaceTools : 1;
            /* 0x0050:3 */ unsigned int m_bUseLinkWeights : 1;
            /* 0x0050:4 */ unsigned int m_uPendingCount : 8;
            /* 0x0050:12 */ unsigned int m_bIgnoreCollisions : 1;
            /* 0x0050:13 */ unsigned int m_bUsingBespokeBT : 1;
        };
    };
public:
private:
    /* 0x0054 */ float *m_pfLinkWeights;
    /* 0x0058 */ Asura_LinkList<unsigned int> m_xOccupierGuids;
    /* 0x0064 */ unsigned int m_uBTHashID;
    /* 0x0068 */ unsigned short m_usWaypointID;
    static const unsigned int uCURRENT_CHUNK_VERSION;
    static Asura_Hashed_List<Asura_ServerNode_GS2Node> s_xList;
};

// match: 0x01805500
inline bool Asura_ServerNode_GS2Node::ShouldFollowSurface(const bool bIgnoreToolsOptimisation) const
{
    return (bIgnoreToolsOptimisation && m_bFollowSurfaceTools) || (!bIgnoreToolsOptimisation && m_bFollowSurface);
}
