#pragma once

#include "Entity/Locations/Asura_ServerEntity_Node.h"

class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_OrientedVolume;
class Asura_ServerNode_OrientedNode;

// guess: Asura_ServerNode_GuardZone: out-of-line functions in Asura_ServerNode_GuardZone.cpp (8)
// pdbx: 0x836C, 100 bytes, vtable 0x0194C548
class Asura_ServerNode_GuardZone : public Asura_ServerEntity_Node {
public:
    enum {
        CURRENT_CHUNK_VERSION = 2,
    };
    typedef Asura_ServerEntity_Node PARENT;
    Asura_ServerNode_GuardZone(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerNode_GuardZone();
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    float GetRadius() const;
    Asura_ServerNode_OrientedNode *GetRandomUnoccupiedGuardPoint() const;
    int GetNumGuardPoints() const;
    unsigned int GetGuardPointGuid(const int) const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
protected:
    /* 0x004C */ int m_iNumGuardPoints;
    /* 0x0050 */ unsigned int *m_puGuardPointGuids;
    /* 0x0054 */ float m_fRadius;
    /* 0x0058 */ bool m_bUseAdvancedVolumes;
    /* 0x005C */ int m_iNumVolumes;
    /* 0x0060 */ Asura_OrientedVolume *m_pxVolumes;
public:
};
