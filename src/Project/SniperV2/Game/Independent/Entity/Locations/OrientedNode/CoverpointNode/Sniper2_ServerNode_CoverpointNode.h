#pragma once

#include "Entity/Locations/OrientedNode/CoverpointNode/Asura_ServerNode_Coverpoint.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
class Asura_Vector_3;

// pdbx: 0x15594, 264 bytes, vtable 0x019ECA00
class Sniper2_ServerNode_Coverpoint : public Asura_ServerNode_Coverpoint {
public:
    enum {
        uCURRENT_CHUNK_VERSION = 0,
    };
    typedef Asura_ServerNode_Coverpoint PARENT;
    Sniper2_ServerNode_Coverpoint(unsigned short usClassification, unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool ProvidesCoverFrom(const Asura_Vector_3 &xPosition) const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    static void SetCharacterHeightHighCover(float fChestHeight);
    static void SetCharacterHeightLowCover(float fChestHeight);
    static void SetEmergeCharacterHeightLowCover(float fChestHeight);
    static Asura_Entity *Create(unsigned int uGuid);
};

// match: 0x0143B470
inline void Sniper2_ServerNode_Coverpoint::SetCharacterHeightHighCover(float fChestHeight) { Asura_ServerNode_Coverpoint::s_fCharacterHeightForHighCover = fChestHeight; }

// match: 0x0143B4B0
inline void Sniper2_ServerNode_Coverpoint::SetCharacterHeightLowCover(float fChestHeight) { Asura_ServerNode_Coverpoint::s_fCharacterHeightForLowCover = fChestHeight; }

// match: 0x0143B4F0
inline void Sniper2_ServerNode_Coverpoint::SetEmergeCharacterHeightLowCover(float fChestHeight) { Asura_ServerNode_Coverpoint::s_fCharacterEmergeHeightForLowCover = fChestHeight; }
