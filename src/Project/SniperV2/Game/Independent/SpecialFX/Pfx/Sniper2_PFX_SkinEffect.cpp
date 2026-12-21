#include "SpecialFX/Pfx/Sniper2_PFX_SkinEffect.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Hierarchy.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Rendering/Asura_Render.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "SpecialFX/Pfx/Asura_PFX_Source.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Templates.h"
#include "SpecialFX/Pfx/Asura_PFX_Template_Storage.h"

typedef Asura_PFX_TemplateStorage<Asura_PFX_Source_Template, 10> Asura_PFX_SourceTemplateStorage;

// data: 0x01E670D4
static bool dbg_bDebugRender = false;




























// match: 0x016992C0
// Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect
Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect()
    : Asura_PFX_Effect(15), m_uNumberOfSources(0u), m_xGravityPosition(Asura_Maths::ZeroVector3), m_pxPhotonTemplate(NULL), m_bDieOut(false), m_bShouldTriggerSoundEvent(false)
{
    m_usPFXFlags = static_cast<unsigned short>(m_usPFXFlags | 128);


    Asura_PFX_System::AddEffectToMainUpdate(this);

}


// match: 0x01699450
// Sniper2_PFX_SkinEffect::~Sniper2_PFX_SkinEffect
Sniper2_PFX_SkinEffect::~Sniper2_PFX_SkinEffect()
{
    unsigned int u;
    StopSoundEvents(true);

    for (u = 0u; u < m_xSourceInfo.GetSize(); u = u + 1) {

        delete m_xSourceInfo[u].m_pxSource;
    }
}

// match: 0x016995A0
// Sniper2_PFX_SkinEffect::Update
void Sniper2_PFX_SkinEffect::Update()
{
    const bool bVisible = GetCameraFlags() != 0;


    for (unsigned int u = 0; u < m_xSourceInfo.GetSize(); u = u + 1) {

        Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SourceInfo &xSourceInfo = m_xSourceInfo[u];
        Asura_PFX_Particle_Source *pxSource = xSourceInfo.m_pxSource;

        if (pxSource == NULL) {

            continue;
        }





        const Asura_Vector_3 &xPosition = pxSource->GetPosition();
        m_xDelta = xPosition - xSourceInfo.m_xOldPosition;


        m_xGravityPosition = xPosition;
        pxSource->Update(bVisible, NULL);
        if (bVisible) {

            Asura_PFX_System::AddSourceToRenderQueue(m_eRenderType, pxSource, u);
        }

        if (pxSource->GetAge() > 1.0f && !m_bDieOut) {

            pxSource->SetAge(0.0f);
        }
    }



    if (m_eState == ASURA_PFX_EFFECT_STOPPING) {

        bool bFinish = true;
        if (m_iSoundEventHandle != -1) {

            bFinish = false;
        }

        if (bFinish) {

            for (unsigned int u = 0; u < m_xSourceInfo.GetSize(); u = u + 1) {

                Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SourceInfo &xSourceInfo = m_xSourceInfo[u];
                Asura_PFX_Particle_Source *pxSource = xSourceInfo.m_pxSource;

                if (pxSource != NULL && pxSource->IsRunning()) {

                    bFinish = false;
                }
            }
        }
        if (bFinish) {


            StopSound(false);
            StopSoundEvents(false);
            OnFinish();
        }
    }
}

// match: 0x01699840
// Sniper2_PFX_SkinEffect::Render
void Sniper2_PFX_SkinEffect::Render()
{
    if (m_eState == ASURA_PFX_EFFECT_STANDBY) {

        return;
    }

    ASURA_ASSERT(m_eState != ASURA_PFX_EFFECT_DESTROYED, "Trying to render a destroyed PFX effect!");


    for (unsigned int u = 0; u < m_xSourceInfo.GetSize(); u = u + 1) {

        Asura_PFX_Particle_Source *pxSource = m_xSourceInfo[u].m_pxSource;
        if (pxSource != NULL) {

            pxSource->Render();


            if (dbg_bDebugRender) {


                const Asura_PFX_Volume &xVolume = pxSource->GetVolume();
                Asura_Render::RenderBB(xVolume.m_xCuboidDesc.m_xBB, pxSource->GetPosition(), pxSource->GetOrientation(), 0xFFFF0000);


                Asura_Render::RenderBB(GetBoundingBox(), Asura_Maths::ZeroVector3, Asura_Maths::IdentityMatrix3x3, 0xFF00FF00);





                Asura_PFX_System::Platform_BeginRender();
            }
        }
    }
}

// match: 0x01699A70
// Sniper2_PFX_SkinEffect::AddPFXEffectTemplate
void Sniper2_PFX_SkinEffect::AddPFXEffectTemplate(Asura_PFX_Effect_Template *pxEffectTemplate, const float fMinVolume)
{
    if (pxEffectTemplate == NULL) {

        AddSourceTemplate(0u, fMinVolume, 0u);
        return;
    }

    const unsigned int uSEHash = pxEffectTemplate->m_uSoundEvent;
    if (uSEHash != 0u) {

        AddSoundEvent(uSEHash);
    }

    for (unsigned int u = 0; u < pxEffectTemplate->GetNumOfSources(); u = u + 1) {

        const unsigned int uHash = pxEffectTemplate->GetSourceHash(u);

        ASURA_ASSERTF(Asura_PFX_SourceTemplateStorage::DoesHashExist(uHash), "Unable to add source template with hash %X", uHash);

        AddSourceTemplate(uHash, fMinVolume, u);
    }

    if (pxEffectTemplate->m_bHasPhoton) {

        m_pxPhotonTemplate = pxEffectTemplate;
    }
}

// match: 0x01699CE0
// Sniper2_PFX_SkinEffect::UpdatePosition
void Sniper2_PFX_SkinEffect::UpdatePosition(const Asura_Animation *const pxAnim)
{
    ASURA_ASSERT(pxAnim, "Null animation pointer in skin effect");
    if (pxAnim == NULL) {

        return;
    }


    if (!pxAnim->GetBoneLocation(0, &m_xPosition, NULL, true)) {

        m_xPosition = pxAnim->GetPosition();
    }

    const Asura_Hierarchy_Skin *const pxSkin = pxAnim->GetSkin(0u);
    ASURA_ASSERT(pxSkin, "Unable to find skin for skin effect");

    if (pxSkin == NULL) {

        return;
    }


    if (m_bShouldTriggerSoundEvent) {

        for (unsigned int u = 0; u < m_xSoundEvents.GetSize(); u = u + 1) {

            Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SoundEvent &xSoundEvent = m_xSoundEvents[u];
            if (!Asura_Sound_Event_System::IsPlaying(xSoundEvent.m_iHandle)) {

                if (xSoundEvent.m_iHandle != -1) {

                    Asura_Sound_Event_System::FinishedWithHandle(xSoundEvent.m_iHandle);
                }
                const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(xSoundEvent.m_uEvent);

                if (pxEvent != NULL) {

                    xSoundEvent.m_iHandle = -1;
                    Asura_Vector_3 xPosition(pxAnim->GetPosition());
                    Asura_Sound_Event_System::PlayEvent(pxEvent, &xSoundEvent.m_iHandle, &xPosition, 1.0f, 999u, 1.0f);
                }
            }
        }
        m_bShouldTriggerSoundEvent = false;
    }



    const unsigned int uRequiredSources = GetNumberOfSourcesRequired(pxAnim);
    if (uRequiredSources == 0u) return;

    if (m_uNumberOfSources != uRequiredSources) {


        CreateSources(pxAnim);
    }

    Asura_Bounding_Box xCullingBB;
    xCullingBB.Reset();


    for (unsigned int uSource = 0; uSource < m_xSourceInfo.GetSize(); uSource = uSource + 1) {

        Asura_Bounding_Box xSourceBB;
        Asura_Vector_3 xSourcePos;
        Asura_Matrix_3x3 xSourceOri;

        Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SourceInfo &xSourceInfo = m_xSourceInfo[uSource];
        const int iBoneID = xSourceInfo.m_iBoneID;
        Asura_PFX_Particle_Source *pxSource = xSourceInfo.m_pxSource;

        if (pxSource == NULL) {

            continue;
        }


        if (iBoneID >= 0 && iBoneID < pxSkin->NumberOfBones) {

            xSourceBB.Zero();
            if (pxAnim->GetBoneBB(iBoneID)) {

                xSourceBB = *pxAnim->GetBoneBB(iBoneID);
            }

            pxAnim->GetBoneLocation(iBoneID, &xSourcePos, &xSourceOri, true);
        }


        if (!IsRunning()) {



            xSourceInfo.m_xOldPosition = xSourcePos;
            pxSource->SetPosAndOri(xSourcePos, &xSourceOri, true);

        } else {

            xSourceInfo.m_xOldPosition = pxSource->GetPosition();
            pxSource->SetPosAndOri(xSourcePos, &xSourceOri, false);
        }

        Asura_PFX_Volume xVolume(xSourceBB);
        xVolume.m_uFlags = xVolume.m_uFlags | 2;
        pxSource->SetVolume(xVolume);

        Asura_Bounding_Box xSourceCullingBB;

        xSourceCullingBB.FromOBB(xSourceBB, pxSource->GetOrientation(), false);
        xSourceCullingBB.Displace(xSourcePos);

        xCullingBB.Set(xSourceCullingBB.GetMax());
        xCullingBB.Set(xSourceCullingBB.GetMin());
    }


    xCullingBB.Grow(0.100000001f);

    SetBoundingBox(xCullingBB);

    for (unsigned int u = 0; u < m_xSoundEvents.GetSize(); u = u + 1) {

        Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SoundEvent &xSoundEvent = m_xSoundEvents[u];
        if (xSoundEvent.m_iHandle != -1) {

            if (Asura_Sound_Event_System::IsPlaying(xSoundEvent.m_iHandle)) {

                Asura_Sound_Event_System::UpdatePosition(xSoundEvent.m_iHandle, pxAnim->GetPosition());
            }
        }
    }
}

// match: 0x0169A560
// Sniper2_PFX_SkinEffect::UpdatePhotons
bool Sniper2_PFX_SkinEffect::UpdatePhotons()
{



    m_pxTemplate = m_pxPhotonTemplate;

    const bool bReturn = Asura_PFX_Effect::UpdatePhotons();

    m_pxTemplate = NULL;

    return bReturn;
}

// match: 0x0169A5E0
// Sniper2_PFX_SkinEffect::Create
unsigned int Sniper2_PFX_SkinEffect::Create()
{
    if (Asura_PFX_System::CanCreateEffect()) {
        Sniper2_PFX_SkinEffect *pxEffect;
        pxEffect = new Sniper2_PFX_SkinEffect;
        if (pxEffect != NULL) {

            return pxEffect->GetID();
        }
    }

    return 0u;
}

// match: 0x0169A6B0
// Sniper2_PFX_SkinEffect::AddSourceTemplate
void Sniper2_PFX_SkinEffect::AddSourceTemplate(const unsigned int uSrcTmp, const float fMinVolume, const unsigned int uIndex)
{
    Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SourceTemplateAndVolume xNewTemplate;

    if (m_xSourceTemplates.IsFull()) {

        const unsigned int uCapacity = m_xSourceTemplates.GetCapacity();


        m_xSourceTemplates.Reserve(uCapacity + 4);
    }

    xNewTemplate.m_uSourceTemplate = uSrcTmp;
    xNewTemplate.m_fMinVolume = fMinVolume;
    xNewTemplate.m_uIndex = uIndex;

    m_xSourceTemplates.PushBack(xNewTemplate);
}

// match: 0x0169A830
// Sniper2_PFX_SkinEffect::AddSoundEvent
void Sniper2_PFX_SkinEffect::AddSoundEvent(const unsigned int uSEHash)
{
    Sniper2_PFX_SkinEffect::Sniper2_PFX_SkinEffect_SoundEvent xNewEvent;

    if (m_xSoundEvents.IsFull()) {

        const unsigned int uCapacity = m_xSoundEvents.GetCapacity();


        m_xSoundEvents.Reserve(uCapacity + 4);
    }

    xNewEvent.m_uEvent = uSEHash;


    m_xSoundEvents.PushBack(xNewEvent);
}

// match: 0x0169A980
// Sniper2_PFX_SkinEffect::GetSourceTemplateForVolume
unsigned int Sniper2_PFX_SkinEffect::GetSourceTemplateForVolume(const float fVolume, const unsigned int uIndex) const
{
    unsigned int uTemplateID = 0u;
    float fLargestMinVolumeSoFar = -1.0f;

    for (unsigned int u = 0; u < m_xSourceTemplates.GetSize(); u = u + 1) {



        if (m_xSourceTemplates[u].m_uIndex == uIndex && fVolume > m_xSourceTemplates[u].m_fMinVolume && m_xSourceTemplates[u].m_fMinVolume >= fLargestMinVolumeSoFar) {

            fLargestMinVolumeSoFar = m_xSourceTemplates[u].m_fMinVolume;
            uTemplateID = m_xSourceTemplates[u].m_uSourceTemplate;
        }
    }

    return uTemplateID;
}
// match: 0x0169AAD0
// Sniper2_PFX_SkinEffect::GetNumberOfSourcesRequired
unsigned int Sniper2_PFX_SkinEffect::GetNumberOfSourcesRequired(const Asura_Animation *const pxAnim) const
{


    unsigned int uNumberOfSources = 1u;

    if (pxAnim != NULL && pxAnim->GetSkin(0u)) {

        const Asura_Hierarchy_Skin *pxSkin = pxAnim->GetSkin(0u);










        const Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(pxAnim->GetParentEntityGUID());

        uNumberOfSources = 0u;


        for (int iBone = 0; iBone < pxSkin->NumberOfBones; iBone = iBone + 1) {

            const Asura_Bounding_Box *const pxBoneBB = pxAnim->GetBoneBB(iBone);
            if (pxBoneBB != NULL) {

                if (GetSourceTemplateForVolume(pxBoneBB->GetVolume(), 0u) != 0u && pxActor == NULL) {

                    uNumberOfSources = uNumberOfSources + 1;
                }
            }
        }
    }

    return uNumberOfSources;
}
// match: 0x0169ABF0
void Sniper2_PFX_SkinEffect::CreateSources(const Asura_Animation *const pxAnim)
{
    ASURA_ASSERT(m_xSourceTemplates.GetSize(), "PFX for skin effect has no source templates set!");
    if (!m_xSourceTemplates.GetSize()) {

        return;
    }


    if (!m_xSourceInfo.IsEmpty()) {

        for (unsigned int u = 0; u < m_xSourceTemplates.GetSize() * m_uNumberOfSources; u = u + 1) {

            delete m_xSourceInfo[u].m_pxSource;
        }

        m_xSourceInfo.Clear();
    }

    ASURA_ASSERT(pxAnim, "Null animation pointer in skin effect");
    if (pxAnim == NULL) {

        return;
    }

    const Asura_Hierarchy_Skin *const pxSkin = pxAnim->GetSkin(0u);
    ASURA_ASSERT(pxSkin, "Unable to find skin for skin effect");

    if (pxSkin == NULL) {

        return;
    }

    m_uNumberOfSources = GetNumberOfSourcesRequired(pxAnim);

    if (m_uNumberOfSources == 0u) {

        return;
    }

    Asura_PFX_Volume xTempVolume(GetBoundingBox());


    m_xSourceInfo.Reserve(m_xSourceTemplates.GetSize() * m_uNumberOfSources);
    m_xSourceInfo.Assign(m_xSourceTemplates.GetSize() * m_uNumberOfSources, Sniper2_PFX_SkinEffect_SourceInfo());

    int iNextBoneID = 0;
    for (unsigned int uSource = 0; uSource < m_uNumberOfSources; uSource = uSource + 1) {

        const unsigned int uCurrentSourceStart = m_xSourceTemplates.GetSize() * uSource;

        float fVolume = -1.0f;

        for (int iBone = iNextBoneID; iBone < pxSkin->NumberOfBones; iBone = iBone + 1) {

            const Asura_Bounding_Box *const pxBoneBB = pxAnim->GetBoneBB(iBone);
            if (pxBoneBB == NULL) {

                continue;
            }

            fVolume = pxBoneBB->GetVolume();
            const unsigned int uSourceTemplate = GetSourceTemplateForVolume(fVolume, 0u);
            if (uSourceTemplate == 0u) {

                continue;
            }


            for (unsigned int u = 0; u < m_xSourceTemplates.GetSize(); u = u + 1) {

                m_xSourceInfo[uCurrentSourceStart + u].m_iBoneID = iBone;
            }

            iNextBoneID = iBone + 1;

            break;
        }

        for (unsigned int uTemplate = 0; uTemplate < m_xSourceTemplates.GetSize(); uTemplate = uTemplate + 1) {

            const unsigned int uSourceTemplate = GetSourceTemplateForVolume(fVolume, uTemplate);

            ASURA_ASSERTF(( m_xSourceInfo[ uCurrentSourceStart + uTemplate ].m_iBoneID != ASURA_INVALID_HANDLE ), "Failed to find a bone for source %d.", uSource);


            if (uSourceTemplate == 0u) {


                m_xSourceInfo[uCurrentSourceStart + uTemplate].m_pxSource = NULL;
                continue;
            }

            Asura_Matrix_3x3 xOrientation;
            pxAnim->GetOrientQuat().ToMatrix(xOrientation);

            m_xSourceInfo[uCurrentSourceStart + uTemplate].m_pxSource = new Asura_PFX_Particle_Source(
                this,
                pxAnim->GetPosition(),
                xOrientation,
                uSourceTemplate,
                xTempVolume
            );
        }
    }
}
// match: 0x0169B3D0
// Sniper2_PFX_SkinEffect::GetOrientation
const Asura_Matrix_3x3 *Sniper2_PFX_SkinEffect::GetOrientation() const
{
    return &Asura_Maths::IdentityMatrix3x3;
}
// match: 0x0169B410
void Sniper2_PFX_SkinEffect::SetState(ASURA_PFX_EFFECT_STATE eNewState)
{
    switch (eNewState) {
    case ASURA_PFX_EFFECT_RUNNING: {


        if (m_eState != eNewState) {

            m_bShouldTriggerSoundEvent = true;
            if (m_pxPhotonTemplate != NULL) {

                Asura_PFX_System::AddEffectToPhotonUpdate(this, false);
            }
        } }
    case ASURA_PFX_EFFECT_STOPPING:
    case ASURA_PFX_EFFECT_STANDBY:
    case ASURA_PFX_EFFECT_DESTROYED: {



        m_eState = eNewState;

        if (eNewState == ASURA_PFX_EFFECT_STANDBY) {

            UpdatePhotons();
        }

        break; }
    default: {



        ASURA_ASSERTF(false, "Tried putting Sniper2_PFX_SkinEffect into bad state: %d", eNewState);
        break; }
    }

}
// match: 0x0169B570
bool Sniper2_PFX_SkinEffect::GetGravityPosition(Asura_Vector_3 *pxPosition) const
{
    if (pxPosition == NULL) {

        return false;
    }

    pxPosition->operator=(m_xGravityPosition);

    return true;
}
// match: 0x0169B5E0
// Sniper2_PFX_SkinEffect::StopSoundEvents
void Sniper2_PFX_SkinEffect::StopSoundEvents(bool bImmediate)
{
    for (unsigned int u = 0; u < m_xSoundEvents.GetSize(); u = u + 1) {

        int &iSoundHandle = m_xSoundEvents[u].m_iHandle;
        if (iSoundHandle != -1) {

            Asura_Sound_Event_System::Stop(iSoundHandle, -1.0f, !bImmediate);
        }
    }
}
