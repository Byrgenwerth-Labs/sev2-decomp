#pragma once

#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_Volume.h"
#include "SpecialFX/Pfx/Asura_PFX_Templates.h"
#include "SpecialFX/Pfx/Asura_PFX_Template_Storage.h"
#include "Collections/Asura_Collection_Vector.h"

class Asura_Animation;
class Asura_Bounding_Box;
class Asura_Hierarchy_Skin;
class Asura_Matrix_3x3;
class Asura_PFX_Particle_Source;
class Asura_Sound_Event;
class Asura_Vector_3;
































































// vtable: 0x01A005B4
class Sniper2_PFX_SkinEffect : public Asura_PFX_Effect {
protected:
    // 0x959C: 20 bytes, unique name USniper2_PFX_SkinEffect_SourceInfo@Sniper2_PFX_SkinEffect@@, property 0x022E
    struct Sniper2_PFX_SkinEffect_SourceInfo {
        /* 0x0000 */ Asura_PFX_Particle_Source *m_pxSource;
        /* 0x0004 */ int m_iBoneID;
        /* 0x0008 */ Asura_Vector_3 m_xOldPosition;
        // match: 0x0169B340
        // Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SourceInfo::Sniper2_PFX_SkinEffect_SourceInfo
        Sniper2_PFX_SkinEffect_SourceInfo() : m_pxSource(NULL), m_iBoneID(-1), m_xOldPosition(0.0f, 0.0f, 0.0f) { }
    };





    // 0x95A0: 12 bytes, unique name USniper2_PFX_SkinEffect_SourceTemplateAndVolume@Sniper2_PFX_SkinEffect@@, property 0x020A
    struct Sniper2_PFX_SkinEffect_SourceTemplateAndVolume {
        /* 0x0000 */ unsigned int m_uSourceTemplate;
        /* 0x0004 */ float m_fMinVolume;
        /* 0x0008 */ unsigned int m_uIndex;
        // match: 0x0169A7C0
        // Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SourceTemplateAndVolume::Sniper2_PFX_SkinEffect_SourceTemplateAndVolume
        Sniper2_PFX_SkinEffect_SourceTemplateAndVolume() : m_uSourceTemplate(0), m_fMinVolume(0.0f), m_uIndex(0) { }
    };




    // 0x95A4: 8 bytes, unique name USniper2_PFX_SkinEffect_SoundEvent@Sniper2_PFX_SkinEffect@@, property 0x020A
    struct Sniper2_PFX_SkinEffect_SoundEvent {
        /* 0x0000 */ unsigned int m_uEvent;
        /* 0x0004 */ int m_iHandle;
        // match: 0x0169A930
        // Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SoundEvent::Sniper2_PFX_SkinEffect_SoundEvent
        Sniper2_PFX_SkinEffect_SoundEvent() : m_uEvent(0), m_iHandle(-1) { }
    };

    Sniper2_PFX_SkinEffect(); void AddSourceTemplate(const unsigned int, const float, const unsigned int);
    void AddSoundEvent(const unsigned int);
    void StopSoundEvents(bool);
    void CreateSources(const Asura_Animation *);
    virtual bool UpdatePhotons();
    unsigned int GetSourceTemplateForVolume(const float, const unsigned int) const;
    unsigned int GetNumberOfSourcesRequired(const Asura_Animation *const) const;
    typedef Asura_Collection_Vector<Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SourceInfo> SourceInfoCollection;
    typedef Asura_Collection_Vector<Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SourceTemplateAndVolume> SourceTemplateAndVolumeCollection;
    typedef Asura_Collection_Vector<Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SoundEvent> SoundEventCollection;
    /* 0x0134 */ Asura_Collection_Vector<Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SourceInfo> m_xSourceInfo;
    /* 0x0144 */ Asura_Collection_Vector<Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SourceTemplateAndVolume> m_xSourceTemplates;
    /* 0x0154 */ Asura_Collection_Vector<Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SoundEvent> m_xSoundEvents;
    /* 0x0164 */ unsigned int m_uNumberOfSources;
    /* 0x0168 */ Asura_Vector_3 m_xGravityPosition;
    /* 0x0174 */ Asura_PFX_Effect_Template *m_pxPhotonTemplate;
    /* 0x0178 */ bool m_bDieOut;
    /* 0x0179 */ bool m_bShouldTriggerSoundEvent;
public:
    typedef Asura_PFX_Effect PARENT;

    virtual ~Sniper2_PFX_SkinEffect();
    virtual void Render();
    virtual void Update();
    void AddPFXEffectTemplate(Asura_PFX_Effect_Template *, const float);
    void UpdatePosition(const Asura_Animation *const);
    virtual bool GetGravityPosition(Asura_Vector_3 *) const;
    const Asura_Matrix_3x3 *GetOrientation() const;
    void SetDieOut(bool);
    void SetState(const ASURA_PFX_EFFECT_STATE);
    static unsigned int Create();
};
