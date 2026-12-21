#pragma once

#include "Core/Asura_Spline.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Locations/Asura_ServerEntity_Node.h"
class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_Quat;
class Asura_Vector_3;
// vtable: 0x0194DEDC
// vtable: 0x0194DF08
// pdbx: 0x7F53, 168 bytes
class Asura_ServerNode_Spline : public Asura_ServerEntity_Node, public Asura_Oriented_Spline {
public:
    enum {
        CURRENT_CHUNK_VERSION = 7,
    };
    struct DistanceAndMessageBlock {
        /* 0x0000 */ float m_fDistance;
        /* 0x0004 */ Asura_Entity_StaticMessageBlock m_xMessageBlock;
        union {
            /* 0x0008 */ unsigned int m_uFlags;
            /* 0x0008:0 */ unsigned int m_bTriggerWhenReversed : 1;
        };
        DistanceAndMessageBlock();
    };
    typedef Asura_ServerEntity_Node PARENT_NODE;
    typedef Asura_Oriented_Spline PARENT_SPLINE;
    Asura_ServerNode_Spline(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerNode_Spline();
    unsigned int GetSourceGuid() const;
    unsigned int GetTargetGuid() const;
    static Asura_Entity *Create(unsigned int uGuid);
    float GetPositionFromDistance(const float fDistanceRequest, Asura_Vector_3 &xOutput, Asura_Quat *pxOutputOrientation) const;
    virtual void GetPositionFromProportion(float fProportionIntoTrack, Asura_Vector_3 &xOutput, Asura_Quat *pxOutputOrientation) const; // vtable +0x84
    void GetTangentFromProportion(float fProportionIntoTrack, Asura_Vector_3 &xOutput) const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    unsigned int GetNumSplineEvents() const;
    float GetSplineEventDistance(const unsigned int uIndex) const;
    bool GetSplineEventFlag_TriggerWhenReversed(const unsigned int uIndex) const;
    void SendMessagesForSplineEvent(const unsigned int uIndex) const;
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    /* 0x0098 */ unsigned int m_uSourceNode;
    /* 0x009C */ unsigned int m_uTargetNode;
public:
private:
    /* 0x00A0 */ Asura_ServerNode_Spline::DistanceAndMessageBlock *m_pxSplineEvents;
    /* 0x00A4 */ unsigned int m_uNumSplineEvents;
public:
};
























// match: 0x00DF4A50
inline unsigned int Asura_ServerNode_Spline::GetSourceGuid() const { return m_uSourceNode; }
// match: 0x00DD5C60
inline unsigned int Asura_ServerNode_Spline::GetTargetGuid() const { return m_uTargetNode; }










// match: 0x00E2DEB0
inline unsigned int Asura_ServerNode_Spline::GetNumSplineEvents() const { return m_uNumSplineEvents; }
