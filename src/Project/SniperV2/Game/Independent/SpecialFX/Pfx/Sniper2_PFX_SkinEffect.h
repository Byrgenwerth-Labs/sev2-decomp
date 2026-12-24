#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Handle.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_Source.h"
class Asura_Animation;
class Asura_PFX_Effect_Template;
class Asura_PFX_Particle_Source;











































// vtable: 0x01A005B4
class Sniper2_PFX_SkinEffect : public Asura_PFX_Effect {
    typedef Asura_PFX_Effect PARENT;
public:
    virtual ~Sniper2_PFX_SkinEffect();
    virtual void Render();
    virtual void Update();
    void AddPFXEffectTemplate(Asura_PFX_Effect_Template *pxEffectTemplate, const float fMinVolume);
    void UpdatePosition(const Asura_Animation *const pxAnim);
    virtual bool GetGravityPosition(Asura_Vector_3 *pxPosition) const;
    const Asura_Matrix_3x3 *GetOrientation() const;
    void SetDieOut(bool);
    void SetState(const ASURA_PFX_EFFECT_STATE eNewState);
    static unsigned int Create();
protected:
    Sniper2_PFX_SkinEffect();

    struct Sniper2_PFX_SkinEffect_SourceInfo {
        /* 0x0000 */ Asura_PFX_Particle_Source *m_pxSource;
        /* 0x0004 */ int m_iBoneID;
        /* 0x0008 */ Asura_Vector_3 m_xOldPosition;

        // match: 0x0169B340
        Sniper2_PFX_SkinEffect_SourceInfo() : m_pxSource(NULL), m_iBoneID(ASURA_INVALID_HANDLE), m_xOldPosition(0.0f, 0.0f, 0.0f) { }
    };






    struct Sniper2_PFX_SkinEffect_SourceTemplateAndVolume {
        /* 0x0000 */ unsigned int m_uSourceTemplate;
        /* 0x0004 */ float m_fMinVolume;
        /* 0x0008 */ unsigned int m_uIndex;

        // match: 0x0169A7C0
        Sniper2_PFX_SkinEffect_SourceTemplateAndVolume() : m_uSourceTemplate(0), m_fMinVolume(0.0f), m_uIndex(0) { }
    };





    struct Sniper2_PFX_SkinEffect_SoundEvent {
        /* 0x0000 */ unsigned int m_uEvent;
        /* 0x0004 */ int m_iHandle;

        // match: 0x0169A930
        Sniper2_PFX_SkinEffect_SoundEvent() : m_uEvent(0), m_iHandle(ASURA_INVALID_HANDLE) { }
    };

    void AddSourceTemplate(const unsigned int uSrcTmp, const float fMinVolume, const unsigned int uIndex);
    void AddSoundEvent(const unsigned int uSEHash);
    void StopSoundEvents(bool bImmediate);
    void CreateSources(const Asura_Animation *pxAnim);
    virtual bool UpdatePhotons();
    unsigned int GetSourceTemplateForVolume(const float fVolume, const unsigned int uIndex) const;
    unsigned int GetNumberOfSourcesRequired(const Asura_Animation *const pxAnim) const;

    typedef Asura_Collection_Vector<Sniper2_PFX_SkinEffect_SourceInfo> SourceInfoCollection;
    typedef Asura_Collection_Vector<Sniper2_PFX_SkinEffect_SourceTemplateAndVolume> SourceTemplateAndVolumeCollection;
    typedef Asura_Collection_Vector<Sniper2_PFX_SkinEffect_SoundEvent> SoundEventCollection;
    /* 0x0134 */ SourceInfoCollection m_xSourceInfo;
    /* 0x0144 */ SourceTemplateAndVolumeCollection m_xSourceTemplates;
    /* 0x0154 */ SoundEventCollection m_xSoundEvents;
    /* 0x0164 */ unsigned int m_uNumberOfSources;
    /* 0x0168 */ Asura_Vector_3 m_xGravityPosition;
    /* 0x0174 */ Asura_PFX_Effect_Template *m_pxPhotonTemplate;
    /* 0x0178 */ bool m_bDieOut;
    /* 0x0179 */ bool m_bShouldTriggerSoundEvent;
};
