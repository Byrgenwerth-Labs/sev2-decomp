



















#include "Light/Asura_Lighting_Solution.h"
#include "Rendering/Asura_Colour.h"

// pdbx: 0x1C41F, 80 bytes
class Asura_PFX_Lighting {
public:
    Asura_PFX_Lighting();
    void UpdateLighting(const float fDesaturation, const Asura_Vector_3 &xPos);
    const Asura_RGBA &GetLighting() const;
private:
    /* 0x0000 */ Asura_RGBA m_xLightingValues;
    /* 0x0010 */ Asura_Lighting_Solution m_xLightingSolution;
};

#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Templates.h"
#include "SpecialFX/Pfx/Asura_PFX_Source.h"
#include "SpecialFX/Pfx/Asura_PFX_Trail.h"
#include "SpecialFX/Pfx/Asura_PFX_Group.h"
#include "SpecialFX/Pfx/Asura_PFX_Classes.h"
#include "SpecialFX/Asura_PerlinNoise_System.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_MultiThread.h"
#include "Core/Asura_Spline.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_LogFile.h"
#include "Light/Asura_Photon.h"
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Visibility/Asura_Visibility_System.h"
#include "Animation/Asura_Hierarchy.h"

// data: 0x01BEE674
unsigned int Asura_PFX_Effect::s_uNumParticlesRendered = 0;

// match: 0x011EC700
// Asura_PFX_Lighting::Asura_PFX_Lighting
Asura_PFX_Lighting::Asura_PFX_Lighting()
    : m_xLightingValues(1.0f, 1.0f, 1.0f, 1.0f)
{
}
// match: 0x011F18C0
// Asura_PFX_Lighting::GetLighting
const Asura_RGBA &Asura_PFX_Lighting::GetLighting() const
{ return m_xLightingValues; }




// match: 0x011EAC80
// Asura_PFX_Lighting::UpdateLighting
void Asura_PFX_Lighting::UpdateLighting(const float fDesaturation, const Asura_Vector_3 &xPos)
{
    Asura_SphericalHarmonics_Order2_RGB xSH;
    m_xLightingSolution.SetPosition(xPos);
    m_xLightingSolution.RecalculateLighting(xSH, true, true);
    xSH.Desaturate(fDesaturation);
    m_xLightingValues.m_fR = Asura_Maths::Abs(xSH.m_afRedCoefficients[0]) + Asura_Maths::Abs(xSH.m_afRedCoefficients[1]) + Asura_Maths::Abs(xSH.m_afRedCoefficients[2]) + Asura_Maths::Abs(xSH.m_afRedCoefficients[3]);
    m_xLightingValues.m_fG = Asura_Maths::Abs(xSH.m_afGreenCoefficients[0]) + Asura_Maths::Abs(xSH.m_afGreenCoefficients[1]) + Asura_Maths::Abs(xSH.m_afGreenCoefficients[2]) + Asura_Maths::Abs(xSH.m_afGreenCoefficients[3]);
    m_xLightingValues.m_fB = Asura_Maths::Abs(xSH.m_afBlueCoefficients[0]) + Asura_Maths::Abs(xSH.m_afBlueCoefficients[1]) + Asura_Maths::Abs(xSH.m_afBlueCoefficients[2]) + Asura_Maths::Abs(xSH.m_afBlueCoefficients[3]);
    m_xLightingValues.m_fA = 1.0f;
    m_xLightingValues.m_fR = m_xLightingValues.m_fR * 2.0f;
    m_xLightingValues.m_fG = m_xLightingValues.m_fG * 2.0f;
    m_xLightingValues.m_fB = m_xLightingValues.m_fB * 2.0f;
    m_xLightingValues.ClampLuminance(Asura_PFX_System::GetMaxLightingLuminance());
}
// data: 0x01BEE69C
Asura_Callback_Wrapper_1Arg<bool,Asura_PFX_Effect const *> Asura_PFX_Effect::s_xProjectRenderCallback; // dynamic initializer 0x018CA750






















































// match: 0x011EB420
// Asura_PFX_Effect::Create
unsigned int Asura_PFX_Effect::Create(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplate, const Asura_PFX_Volume *pxVolumeOverride, unsigned short usPFXFlags, unsigned int uCreatorGuid, Asura_PFX_Effect_PostCreateFunctor *pxPostCreateFunctor)
{
    ASURA_ASSERTF(uTemplate!=ASURA_HASH_ID_UNSET, "Asura_PFX_Effect::Create called with unset template hash. Creator Guid %u", uCreatorGuid);
    if (uTemplate != 0u) {
        if (Asura_PFX_System::CanCreateEffect()) {

            Asura_PFX_Effect *pxEffect = new Asura_PFX_Effect(usPFXFlags);
            pxEffect->InitialiseFromTemplate(xPosition, xDirection, uTemplate, pxVolumeOverride, usPFXFlags, uCreatorGuid);
            if (pxEffect != NULL) {
                if (pxEffect->GetState() != ASURA_PFX_EFFECT_DESTROYED) {
                    if (pxPostCreateFunctor != NULL) {
                        pxPostCreateFunctor->PostCreate(pxEffect);
                    }
                    return pxEffect->GetID();
                }
            }
        }
    }
    return 0u;
}



// pdbx: overlap: the first line entry of Asura_PFX_Effect::Create is line 175, but line 178 is the first free one
// match: 0x011EB660
// Asura_PFX_Effect::Create
unsigned int Asura_PFX_Effect::Create(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, unsigned int uTemplate, const Asura_PFX_Volume *pxVolumeOverride, unsigned short usPFXFlags, unsigned int uCreatorGuid, Asura_PFX_Effect_PostCreateFunctor *pxPostCreateFunctor)
{
    Asura_Matrix_3x3 xOri;
    Asura_Maths::OrientationFromDirection(xOri, xDirection);
    return Asura_PFX_Effect::Create(xPosition, xOri, uTemplate, pxVolumeOverride, usPFXFlags, uCreatorGuid, pxPostCreateFunctor);
} // pdbx: the closing brace's line entry is line 179



























// match: 0x011EB720
// Asura_PFX_Effect::Asura_PFX_Effect
Asura_PFX_Effect::Asura_PFX_Effect(unsigned short usPFXFlags)
    : m_pxTemplate(NULL), m_xSources(), m_uEffectID(0u), m_eState(ASURA_PFX_EFFECT_RUNNING), m_xDelta(Asura_Maths::ZeroVector3), m_xPosition(Asura_Maths::ZeroVector3), m_xDirection(Asura_Maths::IdentityMatrix3x3), m_xCollisionPosition(Asura_Maths::ZeroVector3), m_xCollisionDirection(Asura_Maths::ZeroVector3), m_xPhotons(), m_iSoundEventHandle(-1), m_pxSpline(NULL), m_fAge(0.0f), m_uCreatorGuid(999u), m_fMaxParticleLifespan(0.0f), m_fSpeedScale(1.0f), m_fSizeScale(1.0f), m_fReleaseRateScale(1.0f), m_uDynamicFlags(0u), m_usPFXFlags(usPFXFlags), m_ucCameraFlags(255), m_fMovementBBTimer(0.0f), m_fBoundingRadius(0.0f), m_pxLighting(NULL)
{
    m_uEffectID = Asura_PFX_System::RegisterEffect(this);
    m_bNeedToPregenerate = true;
    m_eRenderType = ASURA_PFX_RENDER_NORMAL;
    m_xBB.Zero();
    m_xRelativeStaticBB.Zero();
    m_xMovementBB.SetToPoint(m_xPosition);
    m_xPrevMovementBB.SetToPoint(m_xPosition);
    m_xThreadSafeBB.Zero();
}









// pdbx: overlap: the first line entry of Asura_PFX_Effect::CreateParticleSource is line 234, but line 232 is the first free one
// match: 0x011EBA70
// Asura_PFX_Effect::CreateParticleSource
Asura_PFX_Particle_Source *Asura_PFX_Effect::CreateParticleSource(Asura_PFX_Effect *pxEffect, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplateNameHash, const Asura_PFX_Volume &xVolume)
{
    return new Asura_PFX_Particle_Source(pxEffect, xPosition, xDirection, uTemplateNameHash, xVolume);
} // pdbx: the closing brace's line entry is line 236




// match: 0x011EBB40
// Asura_PFX_Effect::InitialiseFromTemplate
void Asura_PFX_Effect::InitialiseFromTemplate(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, const unsigned int uTemplate, const Asura_PFX_Volume *pxVolumeOverride, unsigned short usPFXFlags, unsigned int uCreatorGuid)
{
    m_xPosition = xPosition;
    m_xDirection = xDirection;
    m_bSourceVolumeOverridden = (pxVolumeOverride != NULL);
    m_uCreatorGuid = uCreatorGuid;
    m_pxTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Effect_Template,9>::GetTemplateByHash(uTemplate, true);






    ASURA_ASSERTF(m_pxTemplate, "No template found for effect (0x%08x) (%s) (%f, %f, %f). Creator guid(%d)", uTemplate, Asura_HashedFilename_System::GetFilename(uTemplate, false), Asura_Maths::FtoD(m_xPosition.GetX()), Asura_Maths::FtoD(m_xPosition.GetY()), Asura_Maths::FtoD(m_xPosition.GetZ()), uCreatorGuid);
    if (m_pxTemplate == NULL) {
        m_eState = ASURA_PFX_EFFECT_DESTROYED;
        return;
    }
    m_pxTemplate->IncrementNumInstances();
    m_xSources.Reserve(m_pxTemplate->m_uNumSources);
    bool bValidSource = false;
    bool bSourceUsingLighting = false;
    const Asura_PFX_Effect_SourceProperties *pxSourceProp = m_pxTemplate->m_pxSources;
    for (unsigned int uSource = 0u; uSource < m_pxTemplate->m_uNumSources; ++uSource, ++pxSourceProp) {
        Asura_PFX_Source *pxNewSource;
        if (pxSourceProp->m_bTrail) {












            pxNewSource = new Asura_PFX_Trail_Source(this, xPosition, xDirection, pxSourceProp->m_uTemplate);
            const Asura_PFX_Trail_Template *pxSourceTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Trail_Template,6>::GetTemplateByHash(pxSourceProp->m_uTemplate, true);
            if (pxSourceTemplate != NULL) {
                bValidSource = true;
                m_fMaxParticleLifespan = Asura_Maths::Max<float>(m_fMaxParticleLifespan, pxSourceTemplate->m_fElementDuration);
            }
        } else {
            if (pxVolumeOverride != NULL) {
                pxNewSource = CreateParticleSource(this, xPosition, xDirection, pxSourceProp->m_uTemplate, *pxVolumeOverride);
            } else {
                pxNewSource = CreateParticleSource(this, pxSourceProp->m_xOffset * xDirection + xPosition, xDirection * pxSourceProp->m_xOrient, pxSourceProp->m_uTemplate, pxSourceProp->m_xVolume);
            }
            const Asura_PFX_Source_Template *pxSourceTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Source_Template,10>::GetTemplateByHash(pxSourceProp->m_uTemplate, true);
            const Asura_PFX_Particle_Template *pxParticleTemplate = pxSourceTemplate ? Asura_PFX_TemplateStorage<Asura_PFX_Particle_Template,10>::GetTemplateByHash(pxSourceTemplate->m_uParticleTemplateHash, true) : NULL;
            if (pxSourceTemplate != NULL && pxParticleTemplate != NULL) {
                m_fMaxParticleLifespan = Asura_Maths::Max<float>(m_fMaxParticleLifespan, pxParticleTemplate->GetMaxLifetime());
                if (pxParticleTemplate->m_bUseLighting) {
                    bSourceUsingLighting = true;
                }
                bValidSource = true;
            }
        }
        m_xSources.PushBack(pxNewSource);
    }
    for (unsigned int uSource = 0u; uSource < m_pxTemplate->m_uNumSources; ++uSource) {
        const Asura_PFX_Effect_SourceProperties &xSourceProperties = m_pxTemplate->m_pxSources[uSource];
        const char cTrailSource = xSourceProperties.m_cTargetTrailSource;
        if (!xSourceProperties.m_bTrail && cTrailSource >= 0 && m_pxTemplate->m_pxSources[cTrailSource].m_bTrail) {
            Asura_PFX_Particle_Source *pxParticleSource = static_cast<Asura_PFX_Particle_Source *>(m_xSources[uSource]);
            Asura_PFX_Trail_Source *pxTrailSource = static_cast<Asura_PFX_Trail_Source *>(m_xSources[cTrailSource]);
            pxParticleSource->SetTrailSource(pxTrailSource);
        }
    }
    if (bValidSource) {
        if (bSourceUsingLighting) {
            Asura_PFX_System::AddEffectToLightingUpdate(this, true);
        }
        if (usPFXFlags & 0x0100) {
            m_eState = ASURA_PFX_EFFECT_STANDBY;
        } else {
            OnStart();
        }
        CalculateBoundingBox();
    } else {
        m_eState = ASURA_PFX_EFFECT_DESTROYED;
    }
    if (m_pxTemplate->m_bAlwaysOnTop) {
        m_usPFXFlags |= 0x0200;
    }
    if (m_pxTemplate->m_bHudEffect || (m_usPFXFlags & 0x0200)) {
        m_eRenderType = ASURA_PFX_RENDER_HUD;
    }
    if (m_pxTemplate->m_bProjectEffect) {
        m_eRenderType = ASURA_PFX_RENDER_PROJECT;
    }
    if (m_pxTemplate->m_bForceRenderOnMainThread) {
        m_usPFXFlags |= 0x0400;
    }
    Asura_PFX_Group *pxPFXGroup = m_pxTemplate->GetPFXGroup();
    if (pxPFXGroup != NULL) {
        pxPFXGroup->Add(m_uEffectID);
    }
    if (bSourceUsingLighting) {

















































        m_pxLighting = new Asura_PFX_Lighting;
    }
    if (m_usPFXFlags & 0x0400) {
        Asura_PFX_System::AddEffectToMainUpdate(this);
    } else {
        Asura_PFX_System::AddEffectToThreadedUpdate(this);
    }
    if (m_pxTemplate->m_uSoundEvent != 0u) {
        Asura_PFX_System::AddEffectToSoundUpdate(this, true);
    }
    if (m_pxTemplate->m_bHasPhoton) {
        Asura_PFX_System::AddEffectToPhotonUpdate(this, true);
    }
    if (m_usPFXFlags & 0x0800) {
        Asura_PFX_System::AddEffectToBBUpdate(this, true);
    }
}

















// match: 0x011EC780
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_PFX_Effect::~Asura_PFX_Effect
Asura_PFX_Effect::~Asura_PFX_Effect()
{
    delete m_pxLighting;
    if (m_pxTemplate != NULL) {


        ASURA_ASSERTF(m_pxTemplate->GetNumInstances(), "this PFX template says it has no instances but we're destroying one. Creator Guid %u", m_uCreatorGuid);
        m_pxTemplate->DecrementNumInstances();
        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > xIterator = m_xSources.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {
            Asura_PFX_Source *pxSource = xIterator.GetData();
            delete pxSource;
        }
        m_xSources.Clear();
        Asura_PFX_Group *pxPFXGroup = m_pxTemplate->GetPFXGroup();
        if (pxPFXGroup != NULL) {
            pxPFXGroup->Remove(m_uEffectID);
        }
    }
    if (m_bOwnsSpline) {
        delete m_pxSpline;
    }
    ShutdownPhotons();
    StopSound(false);
}









// match: 0x011ECC00
// stop: bytes and referents identical (data CRC 0xCD0420F9); reloc CRC 0x88229DC5 vs 0x6D483569 (internal label numbering)
void Asura_PFX_Effect::Update()
{
    if (m_xSources.IsEmpty()) {
        return;
    }
    const float fTimeSlice = Asura_Timers::GetGameTimeSlice();
    if (m_bUsingMovementBBs) {
        m_fMovementBBTimer = m_fMovementBBTimer + fTimeSlice;
        if (m_fMovementBBTimer >= m_fMaxParticleLifespan) {
            m_fMovementBBTimer = 0.0f;
            m_xPrevMovementBB = m_xMovementBB;
            m_xMovementBB.SetToPoint(m_xPosition);
            m_bUsingMovementBBs = (m_xMovementBB != m_xPrevMovementBB);
            Asura_Bounding_Box xBB = m_xPrevMovementBB;
            xBB.MinX = xBB.MinX + m_xRelativeStaticBB.MinX;
            xBB.MinY = xBB.MinY + m_xRelativeStaticBB.MinY;
            xBB.MinZ = xBB.MinZ + m_xRelativeStaticBB.MinZ;
            xBB.MaxX = xBB.MaxX + m_xRelativeStaticBB.MaxX;
            xBB.MaxY = xBB.MaxY + m_xRelativeStaticBB.MaxY;
            xBB.MaxZ = xBB.MaxZ + m_xRelativeStaticBB.MaxZ;
            SetBoundingBox(xBB);
        }
    }
    const bool bVisible = (UpdateCameraFlags() != 0);
    if (bVisible && !m_bWasVisible && m_pxTemplate->m_bPregenerate && m_pxTemplate->m_bLooping) {
        Pregenerate();
    }
    m_bWasVisible = bVisible;
    const float fAgeIncrement = (m_pxTemplate->m_fLifeTime > 0.0f) ? (fTimeSlice / m_pxTemplate->m_fLifeTime) : 0.0f;
    m_fAge = m_fAge + fAgeIncrement;
    if (m_fAge > 1.0f) {
        if (m_pxTemplate->m_bLooping && m_eState == ASURA_PFX_EFFECT_RUNNING) {
            OnStart();
            m_fAge = fAgeIncrement;
        } else {
            m_eState = ASURA_PFX_EFFECT_STOPPING;
        }
    }
    UpdateLighting();
    bool bSetToProjectRender = false;
    if (m_eRenderType == ASURA_PFX_RENDER_NORMAL) {
        if (Asura_PFX_Effect::s_xProjectRenderCallback.IsValid()) {
            if (Asura_PFX_Effect::s_xProjectRenderCallback.Execute(this)) {
                m_eRenderType = ASURA_PFX_RENDER_PROJECT;
                bSetToProjectRender = true;
            }
        }
    }
    const float fSeconds = m_fAge * m_pxTemplate->m_fLifeTime;
    const Asura_PFX_Effect_SourceProperties *pxSourceProp = m_pxTemplate->m_pxSources;
    unsigned int uSource = 0u;
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > xIterator = m_xSources.GetBegin(); xIterator.IsIterating(); xIterator.Next(), ++uSource, ++pxSourceProp) {
        if (fSeconds > pxSourceProp->m_fTimeOffset) {
            Asura_PFX_Source *pxSource = xIterator.GetData();
            pxSource->Update(bVisible, m_pxSpline);
            bool bRender = bVisible && !m_bInvisibleByAttachment;
            if (bRender) {
                Asura_PFX_System::AddSourceToRenderQueue(m_eRenderType, pxSource, uSource);
            }
        }
    }
    if (bSetToProjectRender) {
        m_eRenderType = ASURA_PFX_RENDER_NORMAL;
    }
    if (m_eState == ASURA_PFX_EFFECT_STOPPING) {
        bool bFinish = true;
        if (m_iSoundEventHandle != -1) {
            bFinish = false;
        }
        if (bFinish) {
            for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > xIterator(m_xSources.GetBegin()); xIterator.IsIterating(); xIterator.Next()) {
                const Asura_PFX_Source *pxSource = xIterator.GetData();
                if (pxSource->IsRunning()) {
                    bFinish = false;
                }
            }
        }
        if (bFinish) {
            OnFinish();
        }
    }
}




















































































































// pdbx: overlap: the first line entry of Asura_PFX_Effect::Render is line 667, but line 665 is the first free one
// match: 0x011ED370
// Asura_PFX_Effect::Render
void Asura_PFX_Effect::Render()
{
    if (!m_xSources.IsEmpty() && !m_bInvisibleByAttachment) {
        for (int iSource = m_pxTemplate->m_uNumSources - 1; iSource >= 0; --iSource) {
            m_xSources[iSource]->Render();
        }
    }
}

























// pdbx: overlap: the first line entry of Asura_PFX_Effect::Start is line 703, but line 701 is the first free one
// match: 0x011ED450
// Asura_PFX_Effect::Start
void Asura_PFX_Effect::Start()
{
    if (m_eState != ASURA_PFX_EFFECT_RUNNING) {
        OnStart();
    }
} // pdbx: the closing brace's line entry is line 708
// pdbx: overlap: the first line entry of Asura_PFX_Effect::Stop is line 711, but line 710 is the first free one
// match: 0x011ED4B0
// Asura_PFX_Effect::Stop
void Asura_PFX_Effect::Stop(bool bImmediate)
{
    if (bImmediate) {
        StopSound(true);
        OnFinish();
    } else {
        m_eState = ASURA_PFX_EFFECT_STOPPING;
    }
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > xIterator = m_xSources.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {
        Asura_PFX_Source *pxSource = xIterator.GetData();
        pxSource->Stop(bImmediate);
    }
}



// pdbx: overlap: the first line entry of Asura_PFX_Effect::Destroy is line 731, but line 729 is the first free one
// match: 0x011ED5D0
// Asura_PFX_Effect::Destroy
void Asura_PFX_Effect::Destroy()
{
    m_eState = ASURA_PFX_EFFECT_DESTROYED;
} // pdbx: the closing brace's line entry is line 733
// pdbx: overlap: the first line entry of Asura_PFX_Effect::SetPosition is line 736, but line 736 is the first free one
// match: 0x011ED620
// Asura_PFX_Effect::SetPosition
void Asura_PFX_Effect::SetPosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, bool bTeleport)
{
    SetPosAndOri(xPosition, &xDirection, bTeleport);
} // pdbx: the closing brace's line entry is line 738
// pdbx: overlap: the first line entry of Asura_PFX_Effect::SetPosition is line 741, but line 743 is the first free one
// match: 0x011ED690
// Asura_PFX_Effect::SetPosition
void Asura_PFX_Effect::SetPosition(const Asura_Vector_3 &xPosition, bool bTeleport)
{
    SetPosAndOri(xPosition, NULL, bTeleport);
} // pdbx: the closing brace's line entry is line 743
// pdbx: overlap: the first line entry of Asura_PFX_Effect::ProcessSetPosAndOriCommand is line 746, but line 750 is the first free one
// match: 0x011ED6F0
// Asura_PFX_Effect::ProcessSetPosAndOriCommand
void Asura_PFX_Effect::ProcessSetPosAndOriCommand(const Asura_PFX_SetPosAndOri_Command &xCommand)
{
    SetPosAndOri(xCommand.m_xPos, xCommand.m_bSetOri ? &xCommand.m_xOri : NULL, xCommand.m_bTeleport);
}
// match: 0x011ED790
// Asura_PFX_Effect::SetPosAndOri
void Asura_PFX_Effect::SetPosAndOri(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 *pxOri, bool bTeleport)
{
    if (m_pxTemplate == NULL) {
        return;
    }
    if (m_xPosition != xPosition) {
        if (m_usPFXFlags & 0x0040) {
            Asura_Bounding_Box xBB = m_xRelativeStaticBB;
            xBB.Displace(xPosition);
            SetBoundingBox(xBB);
        } else {
            if (!m_bUsingMovementBBs) {
                m_bUsingMovementBBs = true;
                m_xMovementBB.SetToPoint(m_xPosition);
                m_xPrevMovementBB.SetToPoint(m_xPosition);
                m_fMovementBBTimer = 0.0f;
            }
            m_xMovementBB.Set(xPosition);
            Asura_Bounding_Box xBB = m_xMovementBB;
            xBB.Set(m_xPrevMovementBB);
            xBB.MinX = xBB.MinX + m_xRelativeStaticBB.MinX;
            xBB.MinY = xBB.MinY + m_xRelativeStaticBB.MinY;
            xBB.MinZ = xBB.MinZ + m_xRelativeStaticBB.MinZ;
            xBB.MaxX = xBB.MaxX + m_xRelativeStaticBB.MaxX;
            xBB.MaxY = xBB.MaxY + m_xRelativeStaticBB.MaxY;
            xBB.MaxZ = xBB.MaxZ + m_xRelativeStaticBB.MaxZ;
            SetBoundingBox(xBB);
        }
    }
    const Asura_PFX_Effect_SourceProperties *pxSourceProp = m_pxTemplate->m_pxSources;
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > xIterator = m_xSources.GetBegin(); xIterator.IsIterating(); xIterator.Next(), ++pxSourceProp) {
        Asura_PFX_Source *pxSource = xIterator.GetData();
        const bool bForceMoveParticles = bTeleport || (m_usPFXFlags & 0x0040) || m_pxTemplate->m_bMoveWithEffect;
        if (m_bSourceVolumeOverridden) {
            pxSource->SetPosAndOri(xPosition, pxOri, bForceMoveParticles);
        } else {
            if (pxOri != NULL) {
                Asura_Matrix_3x3 xOri = (*pxOri) * pxSourceProp->m_xOrient;
                pxSource->SetPosAndOri(pxSourceProp->m_xOffset * (*pxOri) + xPosition, &xOri, bForceMoveParticles);
            } else {
                pxSource->SetPosAndOri(pxSourceProp->m_xOffset * m_xDirection + xPosition, NULL, bForceMoveParticles);
            }
        }
    }
    if (bTeleport || m_fAge == 0.0f) {
        m_xDelta.Zero();
    } else if (!(m_usPFXFlags & 0x0040) && !m_pxTemplate->m_bMoveWithEffect) {
        m_xDelta = xPosition - m_xPosition;
    }
    m_xPosition = xPosition;
    if (pxOri != NULL) {
        m_xDirection = *pxOri;
    }
}






























// match: 0x011EDD10
// Asura_PFX_Effect::SetAge
void Asura_PFX_Effect::SetAge(float fAge)
{
    m_fAge = fAge;
    const float fAgeInSeconds = m_fAge * m_pxTemplate->m_fLifeTime;
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > xIterator = m_xSources.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {
        Asura_PFX_Source *pxSource = xIterator.GetData();
        pxSource->SetAge(fAgeInSeconds);
    }
}

// match: 0x011EDE40
// Asura_PFX_Effect::SetInvisibleByAttachment
void Asura_PFX_Effect::SetInvisibleByAttachment(bool bInvisible)
{
    m_bInvisibleByAttachment = bInvisible;
}
// match: 0x011EDEA0
// Asura_PFX_Effect::CalculateBoundingBox
void Asura_PFX_Effect::CalculateBoundingBox()
{
    if (m_xSources.IsEmpty()) {
        return;
    }
    Asura_Bounding_Box xBB;
    xBB.Reset();
    if (m_pxSpline != NULL) {
        float fMaxSize = 0.0f;
        const Asura_PFX_Effect_SourceProperties *pxSourceProp = m_pxTemplate->m_pxSources;
        for (unsigned int uSource = 0u; uSource < m_pxTemplate->m_uNumSources; ++uSource, ++pxSourceProp) {
            if (pxSourceProp->m_bTrail) {
                const Asura_PFX_Trail_Template *pxTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Trail_Template,6>::GetTemplateByHash(pxSourceProp->m_uTemplate, true);
                if (pxTemplate == NULL) {
                    continue;
                }
                float fMaxOffset = 0.0f;
                if (pxTemplate->m_bUseTurbulence) {
                    fMaxOffset += pxTemplate->m_xTurbulenceStrength.GetMaxDiscreteValue(1.0f);
                }
                if (pxTemplate->m_bUseGravity) {
                    fMaxOffset += pxTemplate->m_xGravityStrength.GetMaxDiscreteValue(1.0f);
                }
                if (pxTemplate->m_bUseInitialOffset) {
                    const Asura_Graph<Asura_Vector_3> &xGraph = pxTemplate->m_xInitialOffsetGraph;
                    float fMaxDist = 0.0f;
                    for (unsigned int u = 0u; u < xGraph.GetNumDiscreteSamples(); ++u) {
                        fMaxDist = Asura_Maths::Max<float>(fMaxDist, xGraph.GetDiscreteSample(u).Magnitude());
                    }
                    fMaxOffset += fMaxDist;
                }
                fMaxOffset += pxTemplate->m_xWidth.GetMaxDiscreteValue(1.0f);
                fMaxSize = Asura_Maths::Max<float>(fMaxSize, fMaxOffset);
            } else {
                const Asura_PFX_Source_Template *pxTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Source_Template,10>::GetTemplateByHash(pxSourceProp->m_uTemplate, true);
                const Asura_PFX_Particle_Template *pxParticleTemplate = pxTemplate ? Asura_PFX_TemplateStorage<Asura_PFX_Particle_Template,10>::GetTemplateByHash(pxTemplate->m_uParticleTemplateHash, true) : NULL;
                if (pxParticleTemplate == NULL) {
                    continue;
                }
                const float fSourceMaxSize = pxParticleTemplate->m_xSize.GetMaxDiscreteValue(1.0f);
                fMaxSize = Asura_Maths::Max<float>(fMaxSize, fSourceMaxSize);
            }
        }
        const unsigned int uNumSplinePoints = m_pxSpline->GetNumberOfPoints();
        for (unsigned int uPoint = 1u; uPoint < uNumSplinePoints - 1; ++uPoint) {
            xBB.Set(m_pxSpline->GetPointPosition(uPoint));
        }
        xBB.Grow(fMaxSize);
    } else {
        const float fEffectLifetime = m_pxTemplate->m_fLifeTime;
        for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > xIterator(m_xSources.GetBegin()); xIterator.IsIterating(); xIterator.Next()) {
            const Asura_PFX_Source *pxSource = xIterator.GetData();
            pxSource->ExpandBoundingBox(xBB, fEffectLifetime);
        }
    }
    m_xRelativeStaticBB = xBB;
    m_xRelativeStaticBB.Displace(-m_xPosition);
    SetBoundingBox(xBB);
}











































// match: 0x011EE500
// Asura_PFX_Effect::OnStart
void Asura_PFX_Effect::OnStart()
{
    m_fAge = 0.0f;
    const Asura_PFX_Effect_SourceProperties *pxSourceProp = m_pxTemplate->m_pxSources;
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > xIterator = m_xSources.GetBegin(); xIterator.IsIterating(); xIterator.Next(), ++pxSourceProp) {
        Asura_PFX_Source *pxSource = xIterator.GetData();
        pxSource->Restart();
        if (m_bSourceVolumeOverridden) {
            pxSource->SetPosAndOri(m_xPosition, &m_xDirection, false);
        } else {
            Asura_Vector_3 xPos = pxSourceProp->m_xOffset * m_xDirection + m_xPosition;
            Asura_Matrix_3x3 xOri = m_xDirection * pxSourceProp->m_xOrient;
            pxSource->SetPosAndOri(xPos, &xOri, false);
        }
    }
    m_eState = ASURA_PFX_EFFECT_RUNNING;
    if (m_pxTemplate->m_uSoundEvent != 0u) {
        m_bNeedToStartSound = true;
    }
    if (m_pxTemplate->m_bPregenerate && m_bNeedToPregenerate && m_pxTemplate->m_bLooping) {
        Pregenerate();
        m_bNeedToPregenerate = false;
    }
}











// match: 0x011EE7A0
// stop: bytes and referents identical (data CRC 0x6D7F74CB); reloc CRC 0x1144BC19 vs 0x53404DEC (ucIgnore scope numbering)
void Asura_PFX_Effect::Pregenerate()
{
    if (m_xSources.IsEmpty()) {

        ASURA_ASSERTF(false, "Asura_PFX_Effect::Pregenerate. No sources. Creator Guid %u", m_uCreatorGuid);
        return;
    }
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > xIterator = m_xSources.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {
        Asura_PFX_Source *pxSource = xIterator.GetData();
        pxSource->Pregenerate(m_pxTemplate->m_fLifeTime);
    }
}




// match: 0x011EE930
// Asura_PFX_Effect::OnFinish
void Asura_PFX_Effect::OnFinish()
{
    if (m_usPFXFlags & 0x0080) {
        m_eState = ASURA_PFX_EFFECT_STANDBY;
    } else {
        m_eState = ASURA_PFX_EFFECT_DESTROYED;
    }
    m_bNeedToPregenerate = true;
}












// match: 0x011EE9B0
const Asura_PFX_Source *Asura_PFX_Effect::GetSource(unsigned int uSourceNum) const
{
    if (m_xSources.IsIndexValid(uSourceNum)) {
        return m_xSources[uSourceNum];
    } else {



        ASURA_ASSERTF(false, "Source out of range. Creator Guid %u", m_uCreatorGuid);
        return NULL; }
}

// match: 0x011EEAC0
Asura_PFX_Source *Asura_PFX_Effect::GetSource(unsigned int uSourceNum)
{
    if (m_xSources.IsIndexValid(uSourceNum)) {
        return m_xSources[uSourceNum];
    } else {



        ASURA_ASSERTF(false, "Source out of range. Creator Guid %u", m_uCreatorGuid);
        return NULL; }
}

// match: 0x011EEBD0
void Asura_PFX_Effect::InitialisePhotons()
{
    ASURA_ASSERT(Asura_Thread_System::IsMainThread(), "Photons should only be updated from main thread.");
    if (!m_xPhotons.GetCapacity()) {
        unsigned int uPhotonArraySize;
        unsigned int uMaxTotalParticles = 0u;
        for (unsigned int uSource = 0u; uSource < m_pxTemplate->m_uNumSources; ++uSource) {
            if (m_pxTemplate->m_iPhotonPerParticleSource == -1 || m_pxTemplate->m_iPhotonPerParticleSource == static_cast<int>(uSource)) {
                Asura_PFX_Source_Template *pxTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Source_Template, 10>::GetTemplateByHash(m_pxTemplate->m_pxSources[uSource].m_uTemplate, true);
                if (pxTemplate != NULL) {
                    uMaxTotalParticles += pxTemplate->m_uMaxParticles;
                }
            }
        }
        if (m_pxTemplate->m_bParticlePhotons) {
            uPhotonArraySize = uMaxTotalParticles;
        } else {
            uPhotonArraySize = 1u;
        }
        m_xPhotons.Reserve(uPhotonArraySize);
    }
    if (!m_pxTemplate->m_bParticlePhotons) {
        if (m_xPhotons.IsEmpty()) {
            Asura_Photon *pxNewPhoton = Asura_Photon_System::CreatePhoton();
            if (pxNewPhoton == NULL) {




















                ASURA_ASSERTF(NULL, "Failed to create photon. Creator Guid %u", m_uCreatorGuid);
            } else {
                m_xPhotons.PushBack(pxNewPhoton);
            }
        } else {
            while (m_xPhotons.GetSize() > 1u) {
                Asura_Photon **ppxPhoton = m_xPhotons.GetBack();
                Asura_Photon *pxPhoton = (ppxPhoton == NULL) ? NULL : *ppxPhoton;
                Asura_Photon_System::DestroyPhoton(pxPhoton);
                m_xPhotons.PopBack();
            }
        }
    }
    m_bDonePhotonKillCheck = false;
}





// match: 0x011EEEE0
// Asura_PFX_Effect::ShutdownPhotons
void Asura_PFX_Effect::ShutdownPhotons()
{
    ASURA_ASSERT(Asura_Thread_System::IsMainThread(), "Photons should only be updated from main thread.");
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> > xIterator = m_xPhotons.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {
        Asura_Photon *pxPhoton = xIterator.GetData();
        Asura_Photon_System::DestroyPhoton(pxPhoton);
    }
    m_xPhotons.Clear();
}

// match: 0x011EF030
// Asura_PFX_Effect::UpdatePhotons
bool Asura_PFX_Effect::UpdatePhotons()
{
    ASURA_ASSERT(Asura_Thread_System::IsMainThread(), "Photons should only be updated from main thread.");
    if (m_pxTemplate == NULL) {
        return false;
    }
    if (m_eState == ASURA_PFX_EFFECT_STANDBY) {
        ShutdownPhotons();
        return false;
    }
    const bool bNeedsPhoton = m_pxTemplate->m_bHasPhoton && !(m_usPFXFlags & 0x0020);
    if (bNeedsPhoton) {
        InitialisePhotons();
    }
    if (bNeedsPhoton) {
        if (m_pxTemplate->m_bParticlePhotons) {
            if (m_xPhotons.GetCapacity() > 0) {
                unsigned int uPhoton = 0u;
                for (unsigned int uSource = 0u; uSource < m_pxTemplate->m_uNumSources; ++uSource) {
                    if (m_pxTemplate->m_iPhotonPerParticleSource == -1 || m_pxTemplate->m_iPhotonPerParticleSource == static_cast<int>(uSource)) {
                        m_xSources[uSource]->UpdatePhotons(m_xPhotons, uPhoton);
                    }
                }
                while (m_xPhotons.GetSize() > uPhoton) {
                    Asura_Photon **ppxPhoton = m_xPhotons.GetBack();
                    Asura_Photon_System::DestroyPhoton(*ppxPhoton);
                    m_xPhotons.PopBack();
                }
            }
        } else {
            if (!m_xPhotons.IsEmpty()) {



























                ASURA_ASSERTF(m_xPhotons[0], "No photon. Creator Guid %u", m_uCreatorGuid);
                if (m_xPhotons[0u] == NULL) {
                    return false;
                }
                const float fRange = m_pxTemplate->m_xPhotonRadius.GetValueAtTime_Discrete(m_fAge);
                bool bKillPhoton = false;
                if (!m_pxTemplate->m_bLooping) {
                    if (fRange <= 0.0f && !m_bDonePhotonKillCheck) {
                        bKillPhoton = true;
                        Asura_Graph<float> &xGraph = m_pxTemplate->m_xPhotonRadius;
                        const unsigned int uNumSamples = xGraph.GetNumDiscreteSamples();
                        const unsigned int uNextSample = Asura_Maths::FloatToInt_Chop((uNumSamples - 1) * m_fAge) + 1;
                        for (unsigned int u = uNextSample; u < uNumSamples; ++u) {
                            if (xGraph.GetDiscreteSample(u) > 0.0f) {
                                bKillPhoton = false;
                            }
                        }
                        m_bDonePhotonKillCheck = true;
                    } else if (fRange > 0.0f && m_bDonePhotonKillCheck) {
                        m_bDonePhotonKillCheck = false;
                    }
                }
                if (bKillPhoton) {
                    ShutdownPhotons();
                    return false;
                } else {
                    Asura_RGBA xPhotonColour = m_pxTemplate->m_xPhotonColour.GetValueAtTime_Discrete(m_fAge);
                    m_xPhotons[0u]->SetColours(xPhotonColour.m_fR, xPhotonColour.m_fG, xPhotonColour.m_fB);
                    m_xPhotons[0u]->SetRange(0.0f, fRange);
                    m_xPhotons[0u]->SetPosition(m_xPosition);
                    m_xPhotons[0u]->SetFalloffPower(m_pxTemplate->m_fPhotonFalloffPower);
                    m_xPhotons[0u]->SetFalloffScale(1.0f / (1.0f - m_pxTemplate->m_fPhotonFalloffInnerRatio));
                    m_xPhotons[0u]->SetDistanceFade(static_cast<bool>(m_pxTemplate->m_bUsePhotonDistanceFade), m_pxTemplate->m_fPhotonFadeoutStart, m_pxTemplate->m_fPhotonFadeoutDist);
                }
            }
        }
    }
    return true;
}












// match: 0x011EF760
// Asura_PFX_Effect::StartSound
void Asura_PFX_Effect::StartSound()
{
    ASURA_ASSERT(Asura_Thread_System::IsMainThread(), "Sound events should only be updated from main thread.");
    if (m_iSoundEventHandle != -1) {
        if (!Asura_Sound_Event_System::IsLooping(m_iSoundEventHandle)) {
            Asura_Sound_Event_System::Stop(m_iSoundEventHandle, -1.0f, true);
        }
    }
    if (m_iSoundEventHandle == -1) {
        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(m_pxTemplate->m_uSoundEvent);
        if (pxEvent != NULL) {
            bool bPreCap = false;
            if (pxEvent->GetCappingBehaviour() == ASURA_SOUND_CAPPING_NEWEST) {
                unsigned int uMaxAllowedInstances = pxEvent->GetMaxInstances();
                if (uMaxAllowedInstances == 0u) {
                    uMaxAllowedInstances = Asura_Sound_Event_System::GetDefaultMaxInstances();
                }
                if (uMaxAllowedInstances != 0u) {
                    if (Asura_Sound_Event_System::GetNumActiveInstances(pxEvent->GetInstanceGroupID()) >= uMaxAllowedInstances) {
                        bPreCap = true;
                    }
                }
            }
            if (!Asura_Sound_Event_System::IsSphereInRange(m_xPosition, pxEvent->GetOuterRadius())) {
                bPreCap = true;
            }
            if (!bPreCap) {
                Asura_Sound_Event_System::PlayEvent(pxEvent, &m_iSoundEventHandle, &m_xPosition, 1.0f, m_uCreatorGuid, 1.0f);
                m_bNeedToStartSound = false;
            }
        }
    }
}























// match: 0x011EF990
// Asura_PFX_Effect::UpdateSound
void Asura_PFX_Effect::UpdateSound()
{
    ASURA_ASSERT(Asura_Thread_System::IsMainThread(), "Sound events should only be updated from main thread.");
    if (m_iSoundEventHandle != -1) {
        if (m_eState == ASURA_PFX_EFFECT_STOPPING) {
            if (Asura_Sound_Event_System::IsLooping(m_iSoundEventHandle)) {
                Asura_Sound_Event_System::Stop(m_iSoundEventHandle, -1.0f, true);
            }
        }
        if (Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle)) {
            Asura_Sound_Event_System::UpdatePosition(m_iSoundEventHandle, m_xPosition);
            const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(m_pxTemplate->m_uSoundEvent);
            if (pxEvent != NULL) {
                if (!Asura_Sound_Event_System::IsSphereInRange(m_xPosition, pxEvent->GetOuterRadius())) {
                    Asura_Sound_Event_System::Stop(m_iSoundEventHandle, -1.0f, true);
                    m_bNeedToStartSound = true;
                }
            }
        } else {
            Asura_Sound_Event_System::Stop(m_iSoundEventHandle, -1.0f, true);
        }
        return;
    }
    if (m_bNeedToStartSound) {
        StartSound();
    }
}









// match: 0x011EFBC0
// Asura_PFX_Effect::StopSound
void Asura_PFX_Effect::StopSound(bool bImmediate)
{
    ASURA_ASSERT(Asura_Thread_System::IsMainThread(), "Sound events should only be updated from main thread.");
    if (m_iSoundEventHandle != -1) {
        Asura_Sound_Event_System::Stop(m_iSoundEventHandle, -1.0f, !bImmediate);
    }
}
// match: 0x011EFCB0
// Asura_PFX_Effect::UpdateLighting
void Asura_PFX_Effect::UpdateLighting()
{
    if (m_pxTemplate == NULL || m_xSources.IsEmpty()) {
        return;
    }
    if (!GetCameraFlags()) {
        return;
    }
    if (m_pxLighting != NULL) {
        m_pxLighting->UpdateLighting(m_pxTemplate->m_fDesaturateLighting, m_xPosition);
    }
}



// match: 0x011EFDC0
// Asura_PFX_Effect::DumpStats
void Asura_PFX_Effect::DumpStats()
{
    const char *szState;
    switch (GetState()) {
    case ASURA_PFX_EFFECT_RUNNING:
        szState = "running";
        break;
    case ASURA_PFX_EFFECT_STOPPING:
        szState = "stopping";
        break;
    case ASURA_PFX_EFFECT_STANDBY:
        szState = "standby";
        break;
    case ASURA_PFX_EFFECT_DESTROYED:
        szState = "destroyed";
        break;
    default:
        szState = "INVALID";
        break;
    }
    const char *szVisible;
    if (GetCameraFlags()) {
        szVisible = "Visible";
    } else {
        szVisible = "Not visible";
    }
    unsigned int uTotal = 0u;
    unsigned int uTotalMax = 0u;
    if (m_pxTemplate != NULL) {
        for (unsigned int uSource = 0u; uSource < m_pxTemplate->m_uNumSources; ++uSource) {
            const unsigned int uSourceTemplateHash = m_pxTemplate->m_pxSources[uSource].m_uTemplate;
            __Asura_LogfileOutput(szPFX_SOURCE_STATS_LOGFILE, "%u\t%u\t", GetID(), m_uCreatorGuid);
            if (m_pxTemplate->m_pxSources[uSource].m_bTrail) {
                const Asura_PFX_Trail_Template *pxTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Trail_Template,6>::GetTemplateByHash(uSourceTemplateHash, true);
                const char *szTemplateName = pxTemplate ? pxTemplate->m_xName.GetString() : "NO TEMPLATE";
                __Asura_LogfileOutput(szPFX_SOURCE_STATS_LOGFILE, "%s\t", szTemplateName);
                __Asura_LogfileOutput(szPFX_SOURCE_STATS_LOGFILE, "-\t-\t");
            } else {
                const Asura_PFX_Particle_Source *pxSource = static_cast<const Asura_PFX_Particle_Source *>(m_xSources[uSource]);
                const Asura_PFX_Source_Template *pxTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Source_Template,10>::GetTemplateByHash(uSourceTemplateHash, true);
                const char *szTemplateName = pxTemplate ? pxTemplate->m_xName.GetString() : "NO TEMPLATE";
                __Asura_LogfileOutput(szPFX_SOURCE_STATS_LOGFILE, "%s\t", szTemplateName);
                __Asura_LogfileOutput(szPFX_SOURCE_STATS_LOGFILE, "%u\t%u\t", pxSource->GetNumParticles(), pxTemplate->m_uMaxParticles);
                uTotal += pxSource->GetNumParticles();
                uTotalMax += pxTemplate->m_uMaxParticles;
            }
            __Asura_LogfileOutput(szPFX_SOURCE_STATS_LOGFILE, "%s\t%s\n", szState, szVisible);
        }
    }
    __Asura_LogfileOutput(szPFX_EFFECT_STATS_LOGFILE, "%u\t%u\t", GetID(), m_uCreatorGuid);
    if (m_pxTemplate != NULL) {
        __Asura_LogfileOutput(szPFX_EFFECT_STATS_LOGFILE, "%s\t", m_pxTemplate->m_xName.GetString());
    } else {
        __Asura_LogfileOutput(szPFX_EFFECT_STATS_LOGFILE, "No Template\t");
    }
    __Asura_LogfileOutput(szPFX_EFFECT_STATS_LOGFILE, "%u\t%u\t%s\t%s\n", uTotal, uTotalMax, szState, szVisible);
}







































// match: 0x011F01E0
// Asura_PFX_Effect::RenderParticles
void Asura_PFX_Effect::RenderParticles(const Asura_PFX_Particle *const pxParticles, unsigned int uNumParticles, const Asura_PFX_Particle_Template *pxTemplate, const Asura_RGBA &xLightColour, void *pPlatformRenderData)
{
    if (GetCameraFlags()) {





        if (pxTemplate->m_xTextureInfo.m_iTextureHandle == -1) {



            return;
        }






        Platform_RenderParticles(pxParticles, uNumParticles, pxTemplate, xLightColour, pPlatformRenderData);
    }
}
// pdbx: overlap: the first line entry of Asura_PFX_Effect::RenderTrail is line 1503, but line 1500 is the first free one
// match: 0x011F0270
// Asura_PFX_Effect::RenderTrail
void Asura_PFX_Effect::RenderTrail(const Asura_PFX_Trail *pxTrail)
{
    if (GetCameraFlags()) {



        Platform_RenderTrail(pxTrail);
    }
}





// match: 0x011F02E0
// Asura_PFX_Effect::UpdateParticles
void Asura_PFX_Effect::UpdateParticles(Asura_PFX_Particle *pxParticles, unsigned int uNumParticles, const Asura_PFX_Source_Template *pxSourceTemplate, const Asura_PFX_Particle_Template *pxParticleTemplate, const Asura_Vector_3 &xAffectorVelocity, const Asura_Spline<Asura_Vector_3> *pxSpline) const
{
    if (uNumParticles == 0u) {
        return;
    }
    Asura_Vector_3 xGravityPosition;
    const bool bUseCollisionPlane = (pxSourceTemplate->m_bUseParticleDynamics && m_bHasCollisionPlane);
    const bool bUsePointGravity = (pxSourceTemplate->m_bPointGravity && GetGravityPosition(&xGravityPosition));
    UpdateParticles(pxParticles, uNumParticles, pxSourceTemplate, bUseCollisionPlane, m_xCollisionPosition, m_xCollisionDirection, bUsePointGravity, xGravityPosition, xAffectorVelocity, GetSizeScale(), Asura_Timers::GetGameTimeSlice(), Asura_Timers::GetLocalScaledTime(), pxParticleTemplate, pxSpline);
}
















// match: 0x011F04E0
// Asura_PFX_Effect::SetBoundingBox
void Asura_PFX_Effect::SetBoundingBox(const Asura_Bounding_Box &xBB)
{
    if (xBB != m_xBB || !m_bBoundingBoxValid) {
        const char *pszTemplateName = "<Unknown>";
        if (m_pxTemplate != NULL) {
            pszTemplateName = m_pxTemplate->m_xName.GetString();
        }





        ASURA_ASSERTF((xBB.GetSurfaceArea() < 1.0e9f), "Bounding-box is invalid - something's wrong with PFX %d of type %s", GetID(), pszTemplateName);
        m_xBB = xBB;
        m_fBoundingRadius = m_xBB.CalculateExtents().Magnitude() * 0.5f;
        m_bBoundingBoxValid = true;
    }
}


// match: 0x011F06B0
// Asura_PFX_Effect::UpdateThreadSafeBB
void Asura_PFX_Effect::UpdateThreadSafeBB()
{
    m_xThreadSafeBB = m_xBB;
}
// match: 0x011F0730
// Asura_PFX_Effect::UpdateCameraFlags
unsigned int Asura_PFX_Effect::UpdateCameraFlags()
{
    m_ucCameraFlags = 0;
    for (int i = 0; i < Asura_Camera::GetNumberOfCameras(); ++i) {
        const unsigned int uFlag = 1 << i;
        if (Asura_Camera::IsCameraActive(i) && (m_usPFXFlags & uFlag)) {
            if (m_eRenderType == ASURA_PFX_RENDER_SKYBOX) {
                Asura_Bounding_Box xBB = m_xBB;
                xBB.Displace(Asura_Camera::GetCameraData(i).m_xPosition);
                if (Asura_Camera::IsAABBInFrustumForCameraIndex(xBB, i)) {
                    m_ucCameraFlags = static_cast<unsigned char>(m_ucCameraFlags | uFlag);
                }
            } else {
                if (m_xVisibilityQuery.IsAABBVisibleFromCameraIndex(m_xBB, i)) {
                    m_ucCameraFlags = static_cast<unsigned char>(m_ucCameraFlags | uFlag);
                }
            }
        }
    }
    return m_ucCameraFlags;
}
























// match: 0x011F0B20
// Asura_PFX_Effect::SetDesiredCameraFlags
void Asura_PFX_Effect::SetDesiredCameraFlags(unsigned char ucFlags)
{
    ASURA_ASSERT(!m_bAddedToThreadedUpdate, "This function should not be called for PFX effects in threaded update");
    m_usPFXFlags = static_cast<unsigned short>(m_usPFXFlags & 0xFFFFFFF0);
    m_usPFXFlags |= ucFlags;
}


// match: 0x011F0C10
// Asura_PFX_Effect::SetForceRenderOnMainThread
void Asura_PFX_Effect::SetForceRenderOnMainThread(bool bSet)
{
    ASURA_ASSERT(!m_bAddedToThreadedUpdate, "This function should not be called for PFX effects in threaded update");
    if (bSet) {
        m_usPFXFlags = static_cast<unsigned short>(m_usPFXFlags | 1024);
        return;
    }
    m_usPFXFlags = static_cast<unsigned short>(m_usPFXFlags & 0xFFFFFBFF);
}



// match: 0x011F0D10
void Asura_PFX_Effect::SetReleaseRateScale(float fScale)
{
    ASURA_ASSERT(fScale>=0.0f && fScale <=1.0f, "Invalid scale value for release rate");
    m_fReleaseRateScale = Asura_Maths::ClampToRange<float>(fScale, 0.0f, 1.0f);
}
// match: 0x011F0E30
void Asura_PFX_Effect::SetCollisionPlane(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection)
{
    ASURA_ASSERT(!m_bAddedToThreadedUpdate, "This function should not be called for PFX effects in threaded update");
    m_xCollisionPosition = xPosition;
    m_xCollisionDirection = xDirection;
    m_bHasCollisionPlane = true;
}
// match: 0x011F0F30
bool Asura_PFX_Effect::GetCollisionPlane(Asura_Vector_3 &xPosition, Asura_Vector_3 &xDirection) const
{
    if (m_bHasCollisionPlane) { xPosition = m_xCollisionPosition; xDirection = m_xCollisionDirection; return true; }
    return false;
}





// match: 0x011F0FC0
bool Asura_PFX_Effect::GetGravityPosition(Asura_Vector_3 *pxPosition) const
{
    ASURA_ASSERT(pxPosition, "Null pointer given to GetGravityPosition");
    if (pxPosition != NULL) { *pxPosition = m_xPosition; return true; }
    return false;
}




// match: 0x011F1090
void Asura_PFX_Effect::ProcessDeferredCommand(ASURA_PFX_DEFERRED_COMMAND_ID eCommand)
{
    switch (eCommand) {
    case ASURA_PFX_DEFERRED_INVALID:
    case ASURA_PFX_DEFERRED_CREATE: {


        ASURA_ASSERT(false, "Invalid PFX command id");
        break; }
    case ASURA_PFX_DEFERRED_START: {
        Start();
        break; }
    case ASURA_PFX_DEFERRED_STOP:
    case ASURA_PFX_DEFERRED_STOP_IMMEDIATE: {
        Stop(eCommand == ASURA_PFX_DEFERRED_STOP_IMMEDIATE);
        break; }
    case ASURA_PFX_DEFERRED_DESTROY: {
        Destroy();
        break; }
    case ASURA_PFX_DEFERRED_INVISIBLE_BY_ATTACHMENT:
    case ASURA_PFX_DEFERRED_VISIBLE_BY_ATTACHMENT: {
        SetInvisibleByAttachment(eCommand == ASURA_PFX_DEFERRED_INVISIBLE_BY_ATTACHMENT);
        break; }
    }
}








// match: 0x011F11F0
// Asura_PFX_Effect::SetTrailRay
void Asura_PFX_Effect::SetTrailRay(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xPath)
{
    unsigned int uNumTrails = 0u;
    const Asura_PFX_Effect_SourceProperties *pxSourceProp = m_pxTemplate->m_pxSources;
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > xIterator = m_xSources.GetBegin(); xIterator.IsIterating(); xIterator.Next(), ++pxSourceProp) {
        if (pxSourceProp->m_bTrail) {
            Asura_PFX_Trail_Source *pxTrailSource = static_cast<Asura_PFX_Trail_Source *>(xIterator.GetData());
            pxTrailSource->SetRay(xStart, xPath);
            ++uNumTrails;
        }
    }
    Asura_Bounding_Box xBB;
    xBB.Reset();
    xBB.Set(xStart);
    xBB.Set(xStart + xPath);







    ASURA_ASSERT(uNumTrails, "Asura_PFX_Effect::SetTrailRay was called on effect with no trail sources");
    SetBoundingBox(xBB);
}
// match: 0x011F13D0
void Asura_PFX_Effect::SetTrailPath(const Asura_Vector_3 *pxPositions, const unsigned int uNumPositions, const Asura_Vector_3 *pxDirections)
{
    ASURA_ASSERT(pxPositions, "Missing positions");
    if (pxPositions == NULL) {
        return;
    }
    unsigned int uNumTrails = 0u;
    const Asura_PFX_Effect_SourceProperties *pxSourceProp = m_pxTemplate->m_pxSources;
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > xIterator = m_xSources.GetBegin(); xIterator.IsIterating(); xIterator.Next(), ++pxSourceProp) {
        if (pxSourceProp->m_bTrail) {
            Asura_PFX_Trail_Source *pxTrailSource = static_cast<Asura_PFX_Trail_Source *>(xIterator.GetData());
            pxTrailSource->SetPath(pxPositions, uNumPositions, pxDirections);
            ++uNumTrails;
        }
    }
    Asura_Bounding_Box xBB;
    xBB.Reset();
    for (unsigned int u = 0u; u < uNumPositions; ++u) {
        xBB.Set(pxPositions[u]);
    }
    SetBoundingBox(xBB);










    ASURA_ASSERT(uNumTrails, "Asura_PFX_Effect::SetTrailPath was called on effect with no trail sources"); }

// match: 0x011F1620
void Asura_PFX_Effect::SetTrailAlpha(const float fAlpha)
{
    unsigned int uNumTrails = 0u;
    const Asura_PFX_Effect_SourceProperties *pxSourceProp = m_pxTemplate->m_pxSources;
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > xIterator = m_xSources.GetBegin(); xIterator.IsIterating(); xIterator.Next(), ++pxSourceProp) {
        if (pxSourceProp->m_bTrail) {
            Asura_PFX_Trail_Source *pxTrailSource = static_cast<Asura_PFX_Trail_Source *>(xIterator.GetData());
            pxTrailSource->SetAlpha(fAlpha);
            ++uNumTrails;
        }
    }







    ASURA_ASSERT(uNumTrails, "Asura_PFX_Effect::SetTrailPath was called on effect with no trail sources");
}
// match: 0x011F17A0
// Asura_PFX_Effect::GetThreadSafeBB
const Asura_Bounding_Box *Asura_PFX_Effect::GetThreadSafeBB() const
{
    if (m_usPFXFlags & 0x0800) {
        return &m_xThreadSafeBB;
    }
    return NULL;
}


// match: 0x011F1800
// stop: bytes and referents identical (data CRC 0x86F0944F); reloc CRC 0xAA154C7A vs 0xB8841A41 ($S1 vs $S4 local static guard)
const Asura_RGBA &Asura_PFX_Effect::GetLightingColour() const
{
    if (m_pxLighting != NULL) {
        return m_pxLighting->GetLighting();
    } else {
        static Asura_RGBA xWhite(1.0f, 1.0f, 1.0f, 1.0f);
        return xWhite;
    }
}


// match: 0x011F1900
// Asura_PFX_Effect::SetSpline
void Asura_PFX_Effect::SetSpline(Asura_Spline<Asura_Vector_3> *pxSpline, bool bTakeOwnership)
{
    m_pxSpline = pxSpline;
    m_bOwnsSpline = bTakeOwnership;
    CalculateBoundingBox();
}
// pdbx: overlap: the first line entry of Asura_PFX_Effect_PostCreateFunctor_Scale::PostCreate is line 1831, but line 1851 is the first free one
// match: 0x011F1990
// Asura_PFX_Effect_PostCreateFunctor_Scale::PostCreate
void Asura_PFX_Effect_PostCreateFunctor_Scale::PostCreate(Asura_PFX_Effect *pxEffect)
{
    pxEffect->SetSizeScale(m_fScale);
} // pdbx: the closing brace's line entry is line 1833
// pdbx: overlap: the first line entry of Asura_PFX_Effect_PostCreateFunctor_SetRay::PostCreate is line 1839, but line 1858 is the first free one
// match: 0x011F1A40
// Asura_PFX_Effect_PostCreateFunctor_SetRay::PostCreate
void Asura_PFX_Effect_PostCreateFunctor_SetRay::PostCreate(Asura_PFX_Effect *pxEffect)
{
    pxEffect->SetTrailRay(m_xStart, m_xPath);
} // pdbx: the closing brace's line entry is line 1841

// pdbx: globals the PDB places in Asura_PFX_Effect.obj (their lines are not recorded):
//   0x019A1C20  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x019A1C24  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x019A1C28  const float LargeFloat;
//   0x019A1C2C  const float Pi;
//   0x019A1C30  const float fSQRT_2;
//   0x01A305B4  const char *szPFX_EFFECT_STATS_LOGFILE;
//   0x01A305B8  const char *szPFX_SOURCE_STATS_LOGFILE;
//   0x01BEE670  unsigned int $S4;
//   0x01BEE674  unsigned int Asura_PFX_Effect::s_uNumParticlesRendered;
//   0x01BEE691  unsigned char ucIgnore;
//   0x01BEE692  unsigned char ucIgnore;
//   0x01BEE694  const float fASURA_PFX_PHYSICS_TIMESLICE;
//   0x01BEE698  const float fONE_OVER_SQRT_2;

// pdbx: functions the PDB places in Asura_PFX_Effect.obj whose lines are in other files (or that have none):
//   0x011F0920  Asura_Camera::IsAABBInFrustumForCameraIndex  c:\sourcecode\asura_root\asura\independent\camera\asura_camera.h:679
//   0x011F1CD0  Asura_Collection_Vector<Asura_Photon *>::GetBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:158
//   0x011F1AB0  Asura_Collection_Vector<Asura_PFX_Source *>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:166
//   0x011F1D50  Asura_Collection_Vector<Asura_Photon *>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:166
//   0x011F1B70  Asura_Collection_Vector<Asura_PFX_Source *>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:167
//   0x011F1C30  Asura_Collection_Vector<Asura_PFX_Source *>::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:182
//   0x011F2480  Asura_Collection_Vector<Asura_Photon *>::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:182
//   0x011F1E10  Asura_Collection_Vector<Asura_Photon *>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:188
//   0x011F2440  Asura_Collection_Vector<Asura_PFX_Source *>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:188
//   0x011F1E50  Asura_Collection_Vector<Asura_Photon *>::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:189
//   0x011F4270  Asura_Collection_Vector<Asura_PFX_Source *>::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:189
//   0x011F1C80  Asura_Collection_Vector<Asura_PFX_Source *>::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:190
//   0x011F1E90  Asura_Collection_Vector<Asura_Photon *>::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:190
//   0x011F2FB0  Asura_Collection_Vector<Asura_PFX_Source *>::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x011F3000  Asura_Collection_Vector<Asura_Photon *>::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x011F2590  Asura_Collection_Vector<Asura_PFX_Source *>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:237
//   0x011F25D0  Asura_Collection_Vector<Asura_Photon *>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:237
//   0x011F42B0  Asura_Collection_Vector<Asura_PFX_Source *>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:240
//   0x011F42F0  Asura_Collection_Vector<Asura_Photon *>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:240
//   0x011F2610  Asura_Collection_Vector<Asura_PFX_Source *>::Asura_Collection_Vector<Asura_PFX_Source *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:262
//   0x011F2A20  Asura_Collection_Vector<Asura_Photon *>::Asura_Collection_Vector<Asura_Photon *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:262
//   0x011F2690  Asura_Collection_Vector<Asura_PFX_Source *>::~Asura_Collection_Vector<Asura_PFX_Source *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x011F2AA0  Asura_Collection_Vector<Asura_Photon *>::~Asura_Collection_Vector<Asura_Photon *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x011F26F0  Asura_Collection_Vector<Asura_PFX_Source *>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x011F2B00  Asura_Collection_Vector<Asura_Photon *>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x011F3050  Asura_Collection_Vector<Asura_PFX_Source *>::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x011F33D0  Asura_Collection_Vector<Asura_Photon *>::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x011F29B0  Asura_Collection_Vector<Asura_PFX_Source *>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:423
//   0x011F2E40  Asura_Collection_Vector<Asura_Photon *>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:423
//   0x011F2810  Asura_Collection_Vector<Asura_PFX_Source *>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x011F2C20  Asura_Collection_Vector<Asura_Photon *>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x011F3440  Asura_Collection_Vector<Asura_Photon *>::EraseIndex  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:609
//   0x011F2DC0  Asura_Collection_Vector<Asura_Photon *>::PopBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:674
//   0x011F2920  Asura_Collection_Vector<Asura_PFX_Source *>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x011F2D30  Asura_Collection_Vector<Asura_Photon *>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x011F30C0  Asura_Collection_Vector<Asura_PFX_Source *>::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x011F34F0  Asura_Collection_Vector<Asura_Photon *>::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x011F31B0  Asura_Collection_Vector<Asura_PFX_Source *>::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x011F35E0  Asura_Collection_Vector<Asura_Photon *>::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x011F3250  Asura_Collection_Vector<Asura_PFX_Source *>::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x011F3680  Asura_Collection_Vector<Asura_Photon *>::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x011F3300  Asura_Collection_Vector<Asura_PFX_Source *>::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x011F3730  Asura_Collection_Vector<Asura_Photon *>::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x011F3A70  Asura_CollectionHelper_Algorithms::Shift<Asura_Photon * *,Asura_Photon *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:620
//   0x011F3980  Asura_CollectionHelper_Allocation::AllocateArray<Asura_PFX_Source *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x011F3CA0  Asura_CollectionHelper_Allocation::AllocateArray<Asura_Photon *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x011F39F0  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_PFX_Source *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x011F3D10  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_Photon *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x011F3350  Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> > >::Create<Asura_Collection_Vector<Asura_PFX_Source *>,Asura_PFX_Source *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x011F3780  Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> > >::Create<Asura_Collection_Vector<Asura_Photon *>,Asura_Photon *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x011F2210  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:87
//   0x011F2380  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:87
//   0x011F2270  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:94
//   0x011F22D0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:96
//   0x011F23E0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:96
//   0x011F24D0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:183
//   0x011F2530  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:183
//   0x011F21C0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:184
//   0x011F2330  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:184
//   0x011F3800  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:191
//   0x011F38C0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:191
//   0x011F3860  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:192
//   0x011F3920  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:192
//   0x011F3FE0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:216
//   0x011F41E0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:216
//   0x011F3D90  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:224
//   0x011F4070  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:224
//   0x011F2EB0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:241
//   0x011F2F10  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Source *> >::Increment  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:311
//   0x011F2F60  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Photon *> >::Increment  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:311
//   0x011F4330  Asura_Callback_Wrapper_1Arg<bool,Asura_PFX_Effect const *>::Asura_Callback_Wrapper_1Arg<bool,Asura_PFX_Effect const *>  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:762
//   0x011F4380  Asura_Callback_Wrapper_1Arg<bool,Asura_PFX_Effect const *>::~Asura_Callback_Wrapper_1Arg<bool,Asura_PFX_Effect const *>  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:792
//   0x011F1EE0  Asura_Callback_Wrapper_1Arg<bool,Asura_PFX_Effect const *>::IsValid  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:817
//   0x011F1F80  Asura_Callback_Wrapper_1Arg<bool,Asura_PFX_Effect const *>::Execute  c:\sourcecode\asura_root\asura\independent\core\asura_callback.h:830
//   0x011F20B0  Asura_Graph<Asura_Vector_3>::GetNumDiscreteSamples  c:\sourcecode\asura_root\asura\independent\core\asura_graph.h:798
//   0x011F20F0  Asura_Graph<Asura_Vector_3>::GetDiscreteSample  c:\sourcecode\asura_root\asura\independent\core\asura_graph.h:818
//   0x011EB120  Asura_SphericalHarmonics_Order2_RGB::Desaturate  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:2406
//   0x011F1FF0  Asura_Spline<Asura_Vector_3>::GetPointPosition  c:\sourcecode\asura_root\asura\independent\core\asura_spline.h:337
//   0x011EB0B0  Asura_RGBA::GetLuminance  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:100
//   0x011EAF90  Asura_RGBA::ClampLuminance  c:\sourcecode\asura_root\asura\independent\rendering\asura_colour.h:105
//   0x011EB5E0  Asura_PFX_Effect::GetID  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_effect.h:177
//   0x011EB620  Asura_PFX_Effect::GetState  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_effect.h:178
//   0x011F04A0  Asura_PFX_Effect::GetSizeScale  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_effect.h:182
//   0x011F19F0  Asura_PFX_Effect::SetSizeScale  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_effect.h:183
//   0x011EFD70  Asura_PFX_Effect::GetCameraFlags  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_effect.h:199
//   0x018CA700  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x011F01A0  Asura_PFX_Particle_Source::GetNumParticles  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_source.h:134
//   0x011EC520  Asura_PFX_System::AddEffectToMainUpdate  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_system.h:139
//   0x011EC580  Asura_PFX_System::AddEffectToSoundUpdate  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_system.h:141
//   0x011EC5E0  Asura_PFX_System::AddEffectToPhotonUpdate  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_system.h:142
//   0x011EC640  Asura_PFX_System::AddEffectToLightingUpdate  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_system.h:143
//   0x011EC6A0  Asura_PFX_System::AddEffectToBBUpdate  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_system.h:144
//   0x011EB3E0  Asura_PFX_System::GetMaxLightingLuminance  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_system.h:194
//   0x011EC400  Asura_PFX_Particle_Template::GetMaxLifetime  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_templates.h:314
//   0x011ECAA0  Asura_PFX_Effect_Template::GetNumInstances  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_templates.h:562
//   0x011EC490  Asura_PFX_Effect_Template::IncrementNumInstances  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_templates.h:563
//   0x011ECAE0  Asura_PFX_Effect_Template::DecrementNumInstances  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_templates.h:564
//   0x011EC4E0  Asura_PFX_Effect_Template::GetPFXGroup  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_templates.h:581
//   0x011F0AC0  Asura_Visibility_Query::IsAABBVisibleFromCameraIndex  c:\sourcecode\asura_root\asura\independent\visibility\asura_visibility_system.h:129
//   0x011EB300  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x011F3F00  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x011EB370  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x011F3F70  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x011EAF30  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x011EE460  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x011EF6E0  Asura_Maths::FloatToInt_Chop  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:291
//   0x011EC3C0  Asura_Maths::FtoD  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:305
//   0x018CA6B0  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x011EBA00  Asura_PFX_Effect::`scalar deleting destructor'  (no line entries)
//   0x011ECB30  Asura_PFX_Lighting::`scalar deleting destructor'  (no line entries)
//   0x011ECBA0  Asura_PFX_Lighting::~Asura_PFX_Lighting  (no line entries)
//   0x01901700  `dynamic atexit destructor for 'Asura_PFX_Effect::s_xProjectRenderCallback''  (no line entries)
