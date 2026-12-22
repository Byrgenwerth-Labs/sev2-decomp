#pragma once

#include "Entity/Asura_Entity.h"
#include "Entity/ParticleGenerator/Asura_Entity_PFX_Effect_Data.h"


class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_PFX_Volume;
class Asura_Vector_3;


























// vtable: 0x01950418
// vtable: 0x01950488
class Asura_ClientEntity_PFX_Effect : public Asura_Entity_Client {
public:
    typedef Asura_Entity_Client PARENT;
    friend class Asura_PFX_Effect_PostCreateFunctor_ClientEntity;
    Asura_ClientEntity_PFX_Effect(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ClientEntity_PFX_Effect();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    virtual void PostCreateInitialise();
    void SetPositionAndOrientation(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, bool bTeleport);
    void Activate(bool bActive);
    // match: 0x00E0B9D0
    virtual const Asura_Vector_3 &GetCurrentPosition() const { return m_xCurrentPosition; } // vtable +0x04
    // match: 0x00E0BA10
    virtual const Asura_Matrix_3x3 &GetCurrentOrientation() const { return m_xCurrentOrientation; } // vtable +0x08
    int GetEffectID() const;
    void StopEffect(bool bImmediate);






















    // match: 0x00E0BFD0
    bool IsRandomRetrigger() const { return m_xPFXEffectData.m_fMaxRetriggerTime != 0.0f; }
    float GetAge() const;
    // match: 0x00D36F70
    static Asura_ClientEntity_PFX_Effect *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); }
    static const Asura_Hashed_List<Asura_ClientEntity_PFX_Effect> *GetList();
protected:
    virtual void ReadFromClientCreateStream(Asura_Chunk_Stream &xStream); // vtable +0x0C
    virtual unsigned int CreateEffect(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplate, const Asura_PFX_Volume *pxVolumeOverride); // vtable +0x10
private:
    void StartEffect();
    void RestartEffect();
    /* 0x000C */ unsigned int m_uEffectID;
    /* 0x0010 */ Asura_Entity_PFX_Effect_Data m_xPFXEffectData;
    /* 0x0060 */ float m_fInitialAge;
    /* 0x0064 */ float m_fTriggerTimer;
    /* 0x0068 */ Asura_Vector_3 m_xCurrentPosition;
    /* 0x0074 */ Asura_Matrix_3x3 m_xCurrentOrientation;
    static Asura_Hashed_List<Asura_ClientEntity_PFX_Effect> s_xList;
};

// guess: Asura_Entity_PFX_Effect_ChunkData: read by 1 modules; narrowest common header (7 readers)
// pdbx: 0x1F8D8, 60 bytes
struct Asura_Entity_PFX_Effect_ChunkData {
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Comp_Quat_Fast m_xOrientation;
    /* 0x0010 */ unsigned int m_uEffectTemplateHash;
    /* 0x0014 */ Asura_Vector_3 m_xCollisionPosition;
    /* 0x0020 */ Asura_Vector_3 m_xCollisionDirection;
    /* 0x002C */ float m_fAge;
    /* 0x0030 */ float m_fMinRetriggerTime;
    /* 0x0034 */ float m_fMaxRetriggerTime;
    union {
        /* 0x0038 */ unsigned int m_uFlags;
        struct {
            /* 0x0038:0 */ unsigned int m_bOldActiveFlag : 1;
            /* 0x0038:1 */ unsigned int m_bIgnoreModuleLinking : 1;
            /* 0x0038:2 */ unsigned int m_bSkyboxEffect : 1;
            /* 0x0038:3 */ unsigned int m_bWaterDistorterEffect : 1;
        };
    };
};

// Asura_PFX_Effect_PostCreateFunctor_ClientEntity (pdbx 0x1F8E8) is defined in Asura_ClientEntity_PFX_Effect.cpp (L37): this header does not read asura_pfx_effect.h.
