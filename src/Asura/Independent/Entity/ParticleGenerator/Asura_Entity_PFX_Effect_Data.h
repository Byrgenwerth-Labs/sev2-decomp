#pragma once

#include "SpecialFX/Pfx/Asura_PFX_Volume.h"

class Asura_Chunk_Stream;
class Asura_Matrix_3x3;
template <typename T> class Asura_Spline;
class Asura_Vector_3;

// guess: Asura_Entity_PFX_Effect_Data: out-of-line functions in Asura_Entity_PFX_Effect_Data.cpp (5)
// pdbx: 0xE33D, 80 bytes, vtable 0x019506C4
class Asura_Entity_PFX_Effect_Data {
public:
    Asura_Entity_PFX_Effect_Data();
    virtual ~Asura_Entity_PFX_Effect_Data(); // vtable +0x00
    Asura_Entity_PFX_Effect_Data &operator=(const Asura_Entity_PFX_Effect_Data &xOriginal);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xOri); // vtable +0x04
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri) const; // vtable +0x08
    /* 0x0004 */ unsigned int m_uEffectTemplateHash;
    /* 0x0008 */ Asura_Vector_3 m_xCollisionPosition;
    /* 0x0014 */ Asura_Vector_3 m_xCollisionDirection;
    /* 0x0020 */ Asura_PFX_Volume m_xSourceVolume;
    /* 0x0040 */ float m_fMinRetriggerTime;
    /* 0x0044 */ float m_fMaxRetriggerTime;
    /* 0x0048 */ Asura_Spline<Asura_Vector_3> *m_pxSpline;
    union {
        /* 0x004C */ unsigned int m_uFlags;
        struct {
            /* 0x004C:0 */ unsigned int m_bOldActiveFlag : 1;
            /* 0x004C:1 */ unsigned int m_bUnused1 : 1;
            /* 0x004C:2 */ unsigned int m_bSkyboxEffect : 1;
            /* 0x004C:3 */ unsigned int m_bWaterDistorterEffect : 1;
            /* 0x004C:4 */ unsigned int m_bUsesSpline : 1;
        };
    };
};
