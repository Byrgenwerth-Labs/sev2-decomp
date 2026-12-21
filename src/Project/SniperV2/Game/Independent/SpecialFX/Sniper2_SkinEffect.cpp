#include "SpecialFX/Sniper2_SkinEffect.h"
#include "SpecialFX/Sniper2_Platform_SkinEffect.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Templates.h"
#include "SpecialFX/Pfx/Asura_PFX_Template_Storage.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Animation/Asura_Animation.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Timers.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_SortedRender.h"

// data: 0x01E6708C
Asura_Mempool *Sniper2_SkinEffect::g_pxItemPool = NULL;
// data: 0x01E67090
Sniper2_SkinEffect_SortedItem *Sniper2_SkinEffect::g_pxFirstItem = NULL;
// data: 0x01E67094
Sniper2_SkinEffect_SortedItem *Sniper2_SkinEffect::g_pxLastItem = NULL;
// data: 0x01E67098
bool Sniper2_SkinEffect::s_bIsFinalPass = false;
// data: 0x01E67099
static bool dvs_bAnimateTransitionValue = false;
// data: 0x01E6709A
static bool dvs_bOverrideTransitionValue = false;
// data: 0x01E6709B
static bool dvs_bPopTest = false;
// data: 0x01E6709C
static float dvs_fTransitionValue = 0.0f;
// data: 0x01E670A0
static bool dvs_bPopToggle = false;
// data: 0x01A38724
static bool dvs_bPFXEnabled = true;

// data: 0x019FFE9C
const float fSNIPER2_SKIN_EFFECT_ALPHA = 0.9999f;
// data: 0x019FFEA4
const float fSMALL_VALUE = 0.0001f;


























// match: 0x01696060
// Sniper2_SkinEffect_SortedItem::Initialise
void Sniper2_SkinEffect_SortedItem::Initialise(Sniper2_SkinEffect_SortedItem *&pxHead, Sniper2_SkinEffect_SortedItem *&pxTail, const Sniper2_SkinEffect *pxSkinEffect, const Asura_Animation &xAnimation)
{
    m_pxNext = NULL;
    m_pxPrev = pxTail;

    if (pxTail != NULL) {

        pxTail->m_pxNext = this;

    } else {

        pxHead = this;
    }

    pxTail = this;

    m_pxSkinEffect = pxSkinEffect;
    m_pxAnimation = &xAnimation;
}
// match: 0x01696100
// stop: incomplete: the commented Sniper2_PFX_SkinEffect::Create() call needs SpecialFX/Pfx/Sniper2_PFX_SkinEffect.h, which src/ lacks (with it the body matches)
Sniper2_SkinEffect::Sniper2_SkinEffect(Asura_Animation *const pxAnim, const unsigned int uBPHashID, const Sniper2_SkinEffect_Parameters &xParameters) : m_uBlueprintID(uBPHashID),
    m_eState(SNIPER2_SKIN_EFFECT_STATE_DISABLED),
    m_fTransitionTime(0.0f),
    m_fTransitionValue(0.0f),
    m_uSeed(Asura_Random::GetInt(0, 7)),
    m_iNoiseTextureID(ASURA_TEXTURE_NONE),
    m_iSecondaryTextureID(ASURA_TEXTURE_NONE),
    m_uPFXEffectID(ASURA_PFX_INVALID_EFFECT_ID),
    m_bRequestedByServer(false),
    m_pxAnimation(pxAnim),
    m_xParameters(xParameters)
{

    // m_uPFXEffectID = Sniper2_PFX_SkinEffect::Create();
    ASURA_ASSERT(m_uPFXEffectID != ASURA_PFX_INVALID_EFFECT_ID, "Failed to initialise PFX for skin effect");


    if (xParameters.m_uNoiseTextureHash != 0u) {

        m_iNoiseTextureID = Asura_Texture_Management::GetIndexFromHashID(xParameters.m_uNoiseTextureHash);








        ASURA_ASSERTF(m_iNoiseTextureID != ASURA_TEXTURE_NONE, "Failed to initialise texture with hash 0x%X for skin effect", xParameters.m_uNoiseTextureHash);
    }

    pxAnim->SetAlpha(fSNIPER2_SKIN_EFFECT_ALPHA, false);
}
// match: 0x01696480
Sniper2_SkinEffect::~Sniper2_SkinEffect()
{
    Reset(true);

    if (m_uPFXEffectID != ASURA_PFX_INVALID_EFFECT_ID) {

        Asura_PFX_System::DestroyEffect(m_uPFXEffectID);
    }
}
// match: 0x016964F0
// Sniper2_SkinEffect::CreateFromBlueprint
Sniper2_SkinEffect *Sniper2_SkinEffect::CreateFromBlueprint(const Asura_Blueprint &xBlueprint, Asura_Animation *const pxAnim) {
    if (pxAnim == NULL) {

        ASURA_ASSERT(pxAnim, "Trying to create skin effect from null animation!");
        return NULL;
    }

    Sniper2_SkinEffect_Parameters xParameters;
    xParameters.m_uPFXHash = xBlueprint.GetParameterAsHash(0x1B142, 0u);
    xParameters.m_fMinVolume = xBlueprint.GetParameterAsFloat(0x6197E240, 0.001f);

    const float fStartMin = xBlueprint.GetParameterAsFloat(0x9B852D1A, xParameters.m_fPFXStart);
    const float fStartMax = xBlueprint.GetParameterAsFloat(0x9B852C2C, xParameters.m_fPFXStart);
    xParameters.m_fPFXStart = Asura_Random::GetFloat(fStartMin, fStartMax);

    const float fEndMin = xBlueprint.GetParameterAsFloat(0x43FD9213, xParameters.m_fPFXEnd);
    const float fEndMax = xBlueprint.GetParameterAsFloat(0x43FD9125, xParameters.m_fPFXEnd);
    xParameters.m_fPFXEnd = Asura_Random::GetFloat(fEndMin, fEndMax);

    xParameters.m_uNoiseTextureHash = xBlueprint.GetParameterAsHash(0xAB7DD51B, 0u);
    xParameters.m_fTextureScale = xBlueprint.GetParameterAsFloat(0xD2544AB7, xParameters.m_fTextureScale);

    xParameters.m_xPlane.SetX(xBlueprint.GetParameterAsFloat(0xB5742483, xParameters.m_xPlane.GetX()));
    xParameters.m_xPlane.SetY(xBlueprint.GetParameterAsFloat(0xB5742484, xParameters.m_xPlane.GetY()));
    xParameters.m_xPlane.SetZ(xBlueprint.GetParameterAsFloat(0xB5742485, xParameters.m_xPlane.GetZ()));
    xParameters.m_xPlane.SetW(xBlueprint.GetParameterAsFloat(0xB3DC1065, xParameters.m_xPlane.GetW()));

    xParameters.m_xTransitionColour.m_fR = xBlueprint.GetParameterAsFloat(0x294C13A8, xParameters.m_xTransitionColour.m_fR);
    xParameters.m_xTransitionColour.m_fG = xBlueprint.GetParameterAsFloat(0x600C05A, xParameters.m_xTransitionColour.m_fG);
    xParameters.m_xTransitionColour.m_fB = xBlueprint.GetParameterAsFloat(0x2F3823, xParameters.m_xTransitionColour.m_fB);
    xParameters.m_fTransitionScale = xBlueprint.GetParameterAsFloat(0x6DA94F71, xParameters.m_fTransitionScale);
    xParameters.m_fTransitionLength = xBlueprint.GetParameterAsFloat(0x87AB2BC6, xParameters.m_fTransitionLength);
    xParameters.m_bUseSecondaryTexture = !xBlueprint.GetParameterAsBool(0x1B654CD7, !xParameters.m_bUseSecondaryTexture);
    xParameters.m_bUseSkeleton = xBlueprint.GetParameterAsBool(0xC16046D4, xParameters.m_bUseSkeleton);

    xParameters.m_fVariationSpeed = xBlueprint.GetParameterAsFloat(0x64FA74AC, xParameters.m_fVariationSpeed);

    xParameters.m_eTransitionType = static_cast<SNIPER2_SKIN_EFFECT_TRANSITION>(xBlueprint.GetParameterAsInt(0x87AB6833, 0));
    xParameters.m_eDistortionType = static_cast<SNIPER2_SKIN_EFFECT_DISTORTION>(xBlueprint.GetParameterAsInt(0x2F8B31EB, 0));

    Sniper2_SkinEffect *pxSkinEffect = new Sniper2_SkinEffect(pxAnim, xBlueprint.GetHashID(), xParameters);


    if (0.0f > xParameters.m_fTransitionScale) {

        xParameters.m_fTransitionScale = 0.0f;
    }

    if (0.0f > xParameters.m_fTransitionLength) {

        xParameters.m_fTransitionLength = 0.0f;
    }

    if (0.0f > xParameters.m_fTextureScale) {

        xParameters.m_fTextureScale = 0.0f;
    }

    ASURA_ASSERTF(fStartMin <= fStartMax, "PFX.Start.Min is greater than PFX.Start.Max on skin effect %s, is below zero, this will have unpredictable results!", xBlueprint.GetIdentifierString());
    ASURA_ASSERTF(fEndMin <= fEndMax, "PFX.End.Min is greater than PFX.End.Max on skin effect %s, is below zero, this will have unpredictable results!", xBlueprint.GetIdentifierString());

    if (pxSkinEffect != NULL) {

        pxSkinEffect->SetupPFXEffect();
    }

    return pxSkinEffect;
}
// match: 0x01696CA0
float Sniper2_SkinEffect::GetTransitionValue(const bool bForSkeleton) const
{

    return (1.0f + m_xParameters.m_fTransitionScale + fSMALL_VALUE) * (bForSkeleton ? Asura_Maths::ClampToRange<float>(2.0f * m_fTransitionValue - 1.0f, -1.0f, 1.0f) : Asura_Maths::ClampToRange<float>(2.0f * m_fTransitionValue + 1.0f, -1.0f, 1.0f));
}
// match: 0x01696EF0
Sniper2_PFX_SkinEffect *Sniper2_SkinEffect::GetPFXEffect() const
{
    return (Sniper2_PFX_SkinEffect *)Asura_PFX_System::GetEffectFromMainUpdate(m_uPFXEffectID); // RULE-EXCEPTION: R19, Sniper2_PFX_SkinEffect is incomplete until SpecialFX/Pfx/Sniper2_PFX_SkinEffect.h lands (the original's cast is a static_cast; the class sits at offset 0 of its only base)
}

// match: 0x01696F50
void Sniper2_SkinEffect::Initialise() {


    Asura_CommandConsole::AddVar(L"SkinEffect.OverrideTransitionValue", &dvs_bOverrideTransitionValue);
    Asura_CommandConsole::AddVar(L"SkinEffect.TransitionValue", &dvs_fTransitionValue, 0.0f, 2.0f);
    Asura_CommandConsole::AddVar(L"SkinEffect.ConstantlyTransition", &dvs_bAnimateTransitionValue);

    Asura_CommandConsole::AddVar(L"SkinEffect.PFX.Enable", &dvs_bPFXEnabled);

    Asura_CommandConsole::AddVar(L"SkinEffect.PopTest.Enable", &dvs_bPopTest);
    Asura_CommandConsole::AddVar(L"SkinEffect.PopTest.Toggle", &dvs_bPopToggle);


    Platform_Initialise();

    if (g_pxItemPool != NULL) {



        return;
    }
    g_pxItemPool = new Asura_Mempool(sizeof(Sniper2_SkinEffect_SortedItem), uSNIPER2_MAX_SKIN_EFFECTS, NULL);

}
// match: 0x016970B0
void Sniper2_SkinEffect::Shutdown()
{
    Platform_Shutdown();

    delete g_pxItemPool;
    g_pxItemPool = NULL;
}
// match: 0x01697150
bool Sniper2_SkinEffect::Trigger()
{
    switch (m_eState) {
    case SNIPER2_SKIN_EFFECT_STATE_DISABLED:


        m_uSeed = Asura_Random::GetInt(0, 7);


    case SNIPER2_SKIN_EFFECT_STATE_DISABLING:

        SetState(SNIPER2_SKIN_EFFECT_STATE_ENABLING);


        UpdateTransition();


        return true;

    case SNIPER2_SKIN_EFFECT_STATE_ENABLED:
    case SNIPER2_SKIN_EFFECT_STATE_ENABLING:

        SetState(SNIPER2_SKIN_EFFECT_STATE_DISABLING);

        m_fTransitionTime = 1.0f;

        UpdateTransition();


        return true;
    default:



        return false;
    }

}

// match: 0x01697240
// stop: incomplete: the commented pxPFXEffect statements need SpecialFX/Pfx/Sniper2_PFX_SkinEffect.h, which src/ lacks (with it the body matches)
void Sniper2_SkinEffect::SetState(Sniper2_SkinEffect::SNIPER2_SKIN_EFFECT_STATE eNewState) {
    switch (eNewState) {

    case SNIPER2_SKIN_EFFECT_STATE_ENABLING: {

        // if (m_eState == SNIPER2_SKIN_EFFECT_STATE_DISABLED || m_eState == SNIPER2_SKIN_EFFECT_STATE_DISABLING) {

        //     if (m_xParameters.m_eTransitionType == SNIPER2_SKIN_EFFECT_TRANSITION_PFXONLY) {

        //         Sniper2_PFX_SkinEffect *pxPFXEffect = GetPFXEffect();
        //         if (pxPFXEffect != NULL) {

        //             pxPFXEffect->SetState(ASURA_PFX_EFFECT_RUNNING);
        //         }
        //     }
        // }
        break;
    }

    case SNIPER2_SKIN_EFFECT_STATE_DISABLING: {

        // if (m_eState == SNIPER2_SKIN_EFFECT_STATE_ENABLED || m_eState == SNIPER2_SKIN_EFFECT_STATE_ENABLING) {

        //     if (m_xParameters.m_eTransitionType == SNIPER2_SKIN_EFFECT_TRANSITION_PFXONLY) {

        //         Sniper2_PFX_SkinEffect *pxPFXEffect = GetPFXEffect();
        //         if (pxPFXEffect != NULL) {

        //             pxPFXEffect->SetState(ASURA_PFX_EFFECT_STOPPING);
        //         }
        //     }
        // }
        break;
    }

    case SNIPER2_SKIN_EFFECT_STATE_ENABLED:
    case SNIPER2_SKIN_EFFECT_STATE_DISABLED: {

        // Sniper2_PFX_SkinEffect *pxPFXEffect = GetPFXEffect();
        // if (pxPFXEffect != NULL) {

        //     pxPFXEffect->SetState(ASURA_PFX_EFFECT_STANDBY);
        // }
        break;
    }

    default: {

        ASURA_ASSERTF(false, "Invalid state %d", eNewState);
    }
    }


    m_eState = eNewState;
}


// match: 0x01697410
bool Sniper2_SkinEffect::Reset(bool bInstant)
{
    switch (m_eState) {
    case SNIPER2_SKIN_EFFECT_STATE_ENABLED:
    case SNIPER2_SKIN_EFFECT_STATE_ENABLING:


        SetState(bInstant ? SNIPER2_SKIN_EFFECT_STATE_DISABLED : SNIPER2_SKIN_EFFECT_STATE_DISABLING);
        return true;
    }



    return false;


}


// match: 0x016974B0
void Sniper2_SkinEffect::RenderTransparentPasses()
{
    if (g_pxFirstItem != NULL) {
        Sniper2_Platform_SkinEffect_CustomMeshRenderer xSkinEffectRender;
        SetIsFinalPass(true);



        for (Sniper2_SkinEffect_SortedItem *pxItem = g_pxFirstItem; pxItem != NULL; pxItem = g_pxFirstItem) {

            g_pxFirstItem = pxItem->GetNext();

            if (xSkinEffectRender.SetSkinEffect(pxItem->GetSkinEffect())) {

                xSkinEffectRender.Render(pxItem->GetAnimation(), true, false);
            }

            g_pxItemPool->Deallocate(pxItem);
        }

        g_pxLastItem = NULL;
        SetIsFinalPass(false);
    }
}
// match: 0x01697770
// stop: incomplete: the commented template lookup and pxPFXEffect calls need SpecialFX/Pfx/Sniper2_PFX_SkinEffect.h, which src/ lacks (with it the body matches)
// Sniper2_SkinEffect::SetupPFXEffect
void Sniper2_SkinEffect::SetupPFXEffect()
{

    Sniper2_PFX_SkinEffect *pxPFXEffect = GetPFXEffect();
    if (pxPFXEffect == NULL) {

        return;
    }


    // Asura_PFX_Effect_Template *pxEffectTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Effect_Template,9>::GetTemplateByHash(m_xParameters.m_uPFXHash, true);
    // pxPFXEffect->AddPFXEffectTemplate(pxEffectTemplate, m_xParameters.m_fMinVolume);


    // pxPFXEffect->UpdatePosition(m_pxAnimation);


    // pxPFXEffect->SetState(ASURA_PFX_EFFECT_STANDBY);
}
// match: 0x01697820
bool Sniper2_SkinEffect::Update()
{
    const bool bIsEffected = IsTransitionAnimated() ? UpdateAnimated() : UpdateStatic();
    return bIsEffected;
}


// match: 0x016978B0
bool Sniper2_SkinEffect::IsTransitionAnimated() const
{
    switch (m_xParameters.m_eTransitionType) {
    case SNIPER2_SKIN_EFFECT_TRANSITION_PLANE:
    case SNIPER2_SKIN_EFFECT_TRANSITION_PFXONLY:

        return false;
    }
    return true;

}

// match: 0x01697920
// stop: incomplete: the commented pxPFXEffect statements need SpecialFX/Pfx/Sniper2_PFX_SkinEffect.h, which src/ lacks (with it the body matches)
bool Sniper2_SkinEffect::UpdateAnimated()
{

    if (m_pxAnimation == NULL) {

        return false;
    }

    const float fTimeStep = Asura_Timers::GetGameTimeSlice();

    // Sniper2_PFX_SkinEffect *pxPFXEffect = GetPFXEffect();

    if (dvs_bOverrideTransitionValue) {

        m_fTransitionTime = dvs_fTransitionValue;

        SetState(SNIPER2_SKIN_EFFECT_STATE_ENABLING);



        // if (pxPFXEffect != NULL && (m_xParameters.m_fPFXStart > m_fTransitionTime || m_fTransitionTime > m_xParameters.m_fPFXEnd)) {


        //     pxPFXEffect->SetState(ASURA_PFX_EFFECT_STOPPING);
        // }
    }
    else if (dvs_bAnimateTransitionValue) {


        m_fTransitionTime = Asura_Timers::GetLocalScaledTime() * (0.5f / m_xParameters.m_fTransitionLength);
        m_fTransitionTime = Asura_Maths::FloatMod(m_fTransitionTime, 2.1f);
        SetState(SNIPER2_SKIN_EFFECT_STATE_ENABLING);

        if (m_fTransitionTime > 1.0f) {

            SetState(SNIPER2_SKIN_EFFECT_STATE_DISABLING);
            m_fTransitionTime = 2.0f - m_fTransitionTime;
        }
    }


    if (dvs_bPopTest) {

        if (dvs_bPopToggle) {

            m_fTransitionTime = 0.0f;
            SetState(SNIPER2_SKIN_EFFECT_STATE_DISABLED);

        } else {

            m_fTransitionTime = 0.01f;
            SetState(SNIPER2_SKIN_EFFECT_STATE_ENABLING);
        }
    }

    switch (m_eState) {

    case SNIPER2_SKIN_EFFECT_STATE_DISABLED: {

        m_fTransitionTime = 0.0f;
        break;
    }


    case SNIPER2_SKIN_EFFECT_STATE_ENABLING: {

        if (1.0f > m_fTransitionTime) {


            m_fTransitionTime += 0.5f / m_xParameters.m_fTransitionLength * fTimeStep;

            // if (pxPFXEffect != NULL) {

            //     if (m_fTransitionTime > m_xParameters.m_fPFXEnd) {


            //         if (dvs_bPFXEnabled) {

            //             pxPFXEffect->SetState(ASURA_PFX_EFFECT_STOPPING);
            //         }
            //     }
            //     else if (m_fTransitionTime > m_xParameters.m_fPFXStart) {

            //         if (dvs_bPFXEnabled) {

            //             pxPFXEffect->SetState(ASURA_PFX_EFFECT_RUNNING);
            //         }
            //     }
            // }
        }



        if (m_fTransitionTime >= 1.0f) {

            SetState(SNIPER2_SKIN_EFFECT_STATE_ENABLED);
            m_fTransitionTime = 1.0f;
        }
        break;
    }


    case SNIPER2_SKIN_EFFECT_STATE_ENABLED: {
        m_fTransitionTime = 1.0f;
        break;
    }


    case SNIPER2_SKIN_EFFECT_STATE_DISABLING: {

        if (m_fTransitionTime > 0.0f) {


            m_fTransitionTime -= 0.5f / m_xParameters.m_fTransitionLength * fTimeStep;

            // if (pxPFXEffect != NULL) {

            //     if (m_xParameters.m_fPFXStart > m_fTransitionTime) {


            //         if (dvs_bPFXEnabled) {

            //             pxPFXEffect->SetState(ASURA_PFX_EFFECT_STOPPING);
            //         }
            //     }
            //     else if (m_xParameters.m_fPFXEnd > m_fTransitionTime) {

            //         if (dvs_bPFXEnabled) {

            //             pxPFXEffect->SetState(ASURA_PFX_EFFECT_RUNNING);
            //         }
            //     }
            // }
        }

        if (0.0f >= m_fTransitionTime) {

            SetState(SNIPER2_SKIN_EFFECT_STATE_DISABLED);
            m_fTransitionTime = 0.0f;
        }
        break;
    }


    default: {
        ASURA_ASSERTF(false, "Unexpected state for death effect: %d", m_eState);
    }
    }


    if (IsActive()) {

        UpdateTransition();
    }

    return IsEffected();
}


// match: 0x01697F40
// stop: incomplete: the commented pxPFXEffect statements need SpecialFX/Pfx/Sniper2_PFX_SkinEffect.h, which src/ lacks (with it the body matches)
bool Sniper2_SkinEffect::UpdateStatic() {

    if (m_xParameters.m_eTransitionType == SNIPER2_SKIN_EFFECT_TRANSITION_PLANE) {

        SetState(SNIPER2_SKIN_EFFECT_STATE_ENABLING);

        if (!IsEffected()) {

            SetState(SNIPER2_SKIN_EFFECT_STATE_DISABLED);
        }
        else if (IsCompletelyEffected()) {

            SetState(SNIPER2_SKIN_EFFECT_STATE_ENABLED);
        }
    }

    // Sniper2_PFX_SkinEffect *pxPFXEffect = GetPFXEffect();
    // if (pxPFXEffect != NULL) {


    //     if (m_xParameters.m_eTransitionType == SNIPER2_SKIN_EFFECT_TRANSITION_PFXONLY) {


    //         if (!pxPFXEffect->IsRunning() && !pxPFXEffect->IsStopping()) {

    //             SetState(SNIPER2_SKIN_EFFECT_STATE_DISABLED);
    //         }
    //     }
    // }

    return IsEffected();
}

// match: 0x01698100
// Sniper2_SkinEffect::IsEffected
bool Sniper2_SkinEffect::IsEffected() const
{
    if (m_xParameters.m_eTransitionType == SNIPER2_SKIN_EFFECT_TRANSITION_PFXONLY) {

        return false;
    }

    if (m_xParameters.m_eTransitionType != SNIPER2_SKIN_EFFECT_TRANSITION_PLANE) {

        return IsActive();
    }


    Asura_Bounding_Box xBB;
    m_pxAnimation->GetCoarseBoundingBox(xBB);


    for (unsigned int u = 0; u < 8u; ++u) {







        Asura_AVector4 xTestPoint(xBB.m_fElement[(u > 3) ? 0 : 1], xBB.m_fElement[((u & 3) > 1) ? 2 : 3], xBB.m_fElement[(u & 1) ? 4 : 5], 0.0f);

        if (m_xParameters.m_xPlane.DotProduct3(xTestPoint) < m_xParameters.m_xPlane.GetW()) {


            return true;
        }
    }

    return false;
}

// match: 0x016982B0
// Sniper2_SkinEffect::IsCompletelyEffected
bool Sniper2_SkinEffect::IsCompletelyEffected() const
{
    if (m_xParameters.m_eTransitionType != SNIPER2_SKIN_EFFECT_TRANSITION_PLANE) {

        return m_eState == SNIPER2_SKIN_EFFECT_STATE_ENABLED;
    }

    Asura_Bounding_Box xBB;

    m_pxAnimation->GetCoarseBoundingBox(xBB);


    for (unsigned int u = 0; u < 8u; ++u) {







        Asura_AVector4 xTestPoint(xBB.m_fElement[(u > 3) ? 0 : 1], xBB.m_fElement[((u & 3) > 1) ? 2 : 3], xBB.m_fElement[(u & 1) ? 4 : 5], 0.0f);

        if (m_xParameters.m_xPlane.DotProduct3(xTestPoint) >= m_xParameters.m_xPlane.GetW()) {


            return false;
        }
    }

    return true;
}
// match: 0x01698450
void Sniper2_SkinEffect::UpdateTransition()
{

    m_fTransitionValue = Asura_Maths::Lerp(-1.0f, 1.0f, m_fTransitionTime) * (1.0f + m_xParameters.m_fTransitionScale + fSMALL_VALUE);
}













// match: 0x01698680
// Sniper2_SkinEffect::Render
void Sniper2_SkinEffect::Render(const Asura_Animation &xAnimation, const unsigned int uCamVisFlags, const unsigned int uRenderFlags) const {

    if (!Asura_SortedRender::IsTransparentPass()) {

        const float fBSRadius = xAnimation.GetCachedCoarseBoundingSphereRadius();
        Asura_Vector_3 xBSCentre(xAnimation.GetCachedBoundingSphereCentre());



        if ((xBSCentre - *Asura_Camera::GetPosition()).MagnitudeSquared() <= (fBSRadius + m_xParameters.m_fMaxVisibilityDistance) * (fBSRadius + m_xParameters.m_fMaxVisibilityDistance)) {

            Sniper2_SkinEffect_SortedItem *pxItem = static_cast<Sniper2_SkinEffect_SortedItem *>(g_pxItemPool->Allocate());
            ASURA_ASSERTF(pxItem, "Increase uSNIPER2_MAX_SKIN_EFFECTS in /Independent/SpecialFX/Sniper2_SkinEffect.h, trying to render too many effected items at once, ( currently limited to %d )", uSNIPER2_MAX_SKIN_EFFECTS);
            if (pxItem != NULL) {

                pxItem->Initialise(g_pxFirstItem, g_pxLastItem, this, xAnimation);
            }
        }

    }
    if (!IsCompletelyEffected()) {

        Sniper2_Platform_SkinEffect_CustomMeshRenderer xSkinEffectRender;

        if (xSkinEffectRender.SetSkinEffect(this)) { xSkinEffectRender.Render(xAnimation, true, false); }
    }




}
