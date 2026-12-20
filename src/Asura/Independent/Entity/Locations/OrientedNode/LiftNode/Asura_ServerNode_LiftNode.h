#pragma once

#include "Entity/Locations/OrientedNode/Asura_ServerNode_OrientedNode.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;

// pdbx: 0x1F75B, 84 bytes, vtable 0x0194D428
class Asura_ServerNode_LiftNode : public Asura_ServerNode_OrientedNode {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    typedef Asura_ServerNode_OrientedNode PARENT;
    Asura_ServerNode_LiftNode(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerNode_LiftNode();
    void SendOnArrivalMessages(const bool bStoppingHere);
    void SendOnDepartureMessages();
    // match: 0x00E2E3E0
    bool GetStopHere() const { return m_bStopHere; }
    // match: 0x00E2D7E0
    bool GetBlockWhenOccupied() const { return m_bBlockWhenOccupied; }
    // match: 0x00DE99C0
    void SetStopHere(bool bStopHere) { m_bStopHere = bStopHere; }
    void SetBlockWhenOccupied(bool);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    static Asura_Hashed_List<Asura_ServerNode_LiftNode> *GetList();
    static Asura_ServerNode_LiftNode *FindEntity(const unsigned int uGuid);
private:
    union {
        /* 0x0050 */ unsigned int m_uLiftNodeFlags;
        struct {
            /* 0x0050:0 */ unsigned int m_bStopHere : 1;
            /* 0x0050:1 */ unsigned int m_bBlockWhenOccupied : 1;
            /* 0x0050:2 */ unsigned int m_bBlockWhenUnoccupied : 1;
            /* 0x0050:3 */ unsigned int SpareBits_LiftNode : 29;
        };
    };
public:
private:
    static Asura_Hashed_List<Asura_ServerNode_LiftNode> s_xNodeList;
};



















// match: 0x00E2DEF0
inline Asura_ServerNode_LiftNode *Asura_ServerNode_LiftNode::FindEntity(const unsigned int uGuid) { return Asura_ServerNode_LiftNode::s_xNodeList.FindEntity(uGuid, true); }
