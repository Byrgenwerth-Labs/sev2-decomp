#pragma once

#include "Collections/Deprecated/Asura_LinkList.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Locations/OrientedNode/Asura_ServerNode_OrientedNode.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
class Asura_Message;
class Asura_String;
class Axon_BehaviourParams;
class Axon_BehaviourTree;

// vtable: 0x0194CCE0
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
    // match: 0x00DE1820
    virtual bool IsAvailable() const { return PARENT::IsAvailable() && !HasPendingActors(); }
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;


    // match: 0x00DE18B0
    bool HasPendingActors() const { return m_uPendingCount > 0; }
    void EnterNode(const unsigned int uActorGuid);
    void ExitNode(const unsigned int uActorGuid);
    Axon_BehaviourTree *GetBT() const;
    Axon_BehaviourParams *GetBespokeBTParams() const;
    // match: 0x018070F0
    bool ShouldTestForCollisions() const { return static_cast<bool>(m_bTestForCollisions); }
    bool ShouldIgnoreCollisions() const;
    bool ShouldFollowSurface(const bool bIgnoreToolsOptimisation) const;


















    // match: 0x017FE5C0
    void IncPendingCount() { ++m_uPendingCount; }
    // match: 0x017FE870
    void DecPendingCount() { ASURA_ASSERT(m_uPendingCount > 0, "Asura_ServerNode_GS2Node::DecPendingCount - pending count going negative"); --m_uPendingCount; }













    unsigned short GetWaypointID() const;
    // match: 0x014784D0
    bool ShouldUseLinkWeights() const { return m_bUseLinkWeights; }
    // match: 0x01478520
    float GetLinkWeight(const unsigned int uLink) const {
        ASURA_ASSERT(uLink < GetNumberLinks(), "Asura_ServerNode_GS2Node::GetLinkWeight - bad link index");
        return m_pfLinkWeights[uLink];
    }
    // match: 0x00B402B0
    void SetWaypointID(const unsigned short usID) { m_usWaypointID = usID; }
    virtual void RenderDebugInfo();
    static void DoRenderDebugInfo();
    static Asura_Entity *Create(const unsigned int uGuid);
    // match: 0x00B40300
    static Asura_Hashed_List<Asura_ServerNode_GS2Node> *GetList() { return &s_xList; }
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
    static const unsigned int uCURRENT_CHUNK_VERSION = 9;
    static Asura_Hashed_List<Asura_ServerNode_GS2Node> s_xList;
};

// match: 0x01805500
inline bool Asura_ServerNode_GS2Node::ShouldFollowSurface(const bool bIgnoreToolsOptimisation) const
{
    return (bIgnoreToolsOptimisation && m_bFollowSurfaceTools) || (!bIgnoreToolsOptimisation && m_bFollowSurface);
}

// match: 0x00DED550
inline Asura_ServerNode_GS2Node *Asura_ServerNode_GS2Node::FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid); }
