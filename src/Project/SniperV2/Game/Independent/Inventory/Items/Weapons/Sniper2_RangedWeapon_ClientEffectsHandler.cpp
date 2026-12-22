#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Sniper2_GlintPFX_Effect.h"
#include "Collections/Deprecated/Asura_HashTable.h"
#include "Core/Asura_Spline.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Handle.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Physics/Asura_Physics_Object.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Shakes/Asura_Shake_System.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"
#include "Core/Sniper2_Game_Core.h"
#include "Network/Sniper2_Player.h"
#include "Camera/Sniper2_Bullet_Camera.h"
#include "Camera/Sniper2_Actor_Camera.h"
// vtable: 0x01A03A74
// pdbx: 0x124E8, 8 bytes
class Sniper2_PFX_Effect_PostCreateFunctor_SetSpline : public Asura_PFX_Effect_PostCreateFunctor {
public:
    Sniper2_PFX_Effect_PostCreateFunctor_SetSpline(Asura_Spline<Asura_Vector_3> *pxSpline);
    virtual void PostCreate(Asura_PFX_Effect *pxEffect);
private:
    /* 0x0004 */ Asura_Spline<Asura_Vector_3> *m_pxSpline;
};
// data: 0x01E67790
Asura_Spline<Asura_Vector_3> *Sniper2_BulletTrail_Manager::s_axBulletTracerSplines[100];
// data: 0x01E67600
unsigned int Sniper2_BulletTrail_Manager::s_auBulletPFXID[100];
// data: 0x01E67470
float Sniper2_BulletTrail_Manager::s_afPFXAge[100];
// data: 0x01E67938
Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData> Sniper2_RangedWeapon_ClientEffectsHandler::s_xClientDataTree(32u, false); // dynamic initializer 0x018F1810









// match: 0x016DBAF0
// Sniper2_BulletTrail_Manager::Initialise
void Sniper2_BulletTrail_Manager::Initialise()
{

    for (unsigned int u = 0u; u < 100u; u = u + 1) {
        Sniper2_BulletTrail_Manager::s_axBulletTracerSplines[u] = new Asura_Spline<Asura_Vector_3>;
        Sniper2_BulletTrail_Manager::s_auBulletPFXID[u] = 0u;
        Sniper2_BulletTrail_Manager::s_afPFXAge[u] = 0.0f;
    }
}
// match: 0x016DBBF0
// Sniper2_BulletTrail_Manager::Shutdown
void Sniper2_BulletTrail_Manager::Shutdown()
{
    for (unsigned int u = 0u; u < 100u; u = u + 1) {
        delete Sniper2_BulletTrail_Manager::s_axBulletTracerSplines[u];
        Sniper2_BulletTrail_Manager::s_axBulletTracerSplines[u] = NULL;
    }
}

// match: 0x016DBCD0
// Sniper2_BulletTrail_Manager::GetNewSplineIndex
unsigned int Sniper2_BulletTrail_Manager::GetNewSplineIndex()
{
    for (unsigned int i = 0u; i < 100u; i = i + 1) {
        if (Sniper2_BulletTrail_Manager::s_auBulletPFXID[i] == 0u) {
            return i;
        }
    }
    float fMaxAge = -1.0f;
    unsigned int uIndex = 100u;
    for (unsigned int i = 0u; i < 100u; i = i + 1) {
        if (Sniper2_BulletTrail_Manager::s_afPFXAge[i] > fMaxAge) {
            uIndex = i;
            fMaxAge = Sniper2_BulletTrail_Manager::s_afPFXAge[i];
        }
    }
    Asura_PFX_System::DestroyEffect(Sniper2_BulletTrail_Manager::s_auBulletPFXID[uIndex]);
    Sniper2_BulletTrail_Manager::s_auBulletPFXID[uIndex] = 0u;
    Sniper2_BulletTrail_Manager::s_afPFXAge[uIndex] = 0.0f;
    return uIndex;
}












// match: 0x016DBE00
// Sniper2_BulletTrail_Manager::ConvertNodesToPositions
unsigned int Sniper2_BulletTrail_Manager::ConvertNodesToPositions(const Sniper2_BulletPathNode *pxPath, unsigned int uPoints, Asura_Vector_3 *pxPositions)
{
    unsigned int uRicochetPoint = uPoints;
    for (unsigned int u = 0u; u < uPoints; u = u + 1) {
        pxPositions[u] = pxPath[u].m_xPos;
        if (pxPath[u].m_eType == 4) {
            uRicochetPoint = u;
        }
    }
    return uRicochetPoint;
}







// match: 0x016DBEB0
// Sniper2_BulletTrail_Manager::AddNewTrail
void Sniper2_BulletTrail_Manager::AddNewTrail(const Asura_Vector_3 &xDirection, const Asura_Vector_3 *pxPositions, unsigned int uPoints, unsigned int uRicochetPoint, unsigned int uPFXHash, unsigned int uRicochetPFXHash)
{
    Sniper2_BulletTrail_Manager::CleanUnusedPFX(false);
    unsigned int uSplinePoints = uRicochetPoint;
    unsigned int uIndex = Sniper2_BulletTrail_Manager::GetNewSplineIndex();
    if (Sniper2_BulletTrail_Manager::s_axBulletTracerSplines[uIndex] == NULL) {
        return;
    }
    Sniper2_BulletTrail_Manager::s_axBulletTracerSplines[uIndex]->SetPointPositions(uSplinePoints, pxPositions);
    Sniper2_PFX_Effect_PostCreateFunctor_SetSpline xSetSpline(Sniper2_BulletTrail_Manager::s_axBulletTracerSplines[uIndex]);
    Sniper2_BulletTrail_Manager::s_auBulletPFXID[uIndex] = Asura_PFX_Effect::Create(pxPositions[0], xDirection, uPFXHash, NULL, 15, 999u, &xSetSpline);
    Sniper2_BulletTrail_Manager::s_afPFXAge[uIndex] = 0.0f;
    if (uRicochetPoint < uPoints) {
        uSplinePoints = uPoints - uRicochetPoint;
        uIndex = Sniper2_BulletTrail_Manager::GetNewSplineIndex();
        Sniper2_BulletTrail_Manager::s_axBulletTracerSplines[uIndex]->SetPointPositions(uSplinePoints, &pxPositions[uRicochetPoint]);

        Sniper2_PFX_Effect_PostCreateFunctor_SetSpline xSetRicochetSpline(Sniper2_BulletTrail_Manager::s_axBulletTracerSplines[uIndex]);
        if (uRicochetPFXHash == 0u) {

            uRicochetPFXHash = uPFXHash;
        }
        Sniper2_BulletTrail_Manager::s_auBulletPFXID[uIndex] = Asura_PFX_Effect::Create(pxPositions[uRicochetPoint], xDirection, uRicochetPFXHash, NULL, 15, 999u, &xSetRicochetSpline);
        Sniper2_BulletTrail_Manager::s_afPFXAge[uIndex] = 0.0f;
    }
}







// match: 0x016DC170
// Sniper2_BulletTrail_Manager::Update
void Sniper2_BulletTrail_Manager::Update()
{
    unsigned int i;
    Sniper2_BulletTrail_Manager::CleanUnusedPFX(false);
    i = 0u;
    for (; i < 100u; i = i + 1) {
        if (Asura_PFX_System::DoesEffectExist(Sniper2_BulletTrail_Manager::s_auBulletPFXID[i])) {
            Sniper2_BulletTrail_Manager::s_afPFXAge[i] = Asura_Timers::GetGameTimeScale() + Sniper2_BulletTrail_Manager::s_afPFXAge[i];
        }
    }
} // pdbx: the closing brace's line entry is line 181
// match: 0x016DC220
// Sniper2_BulletTrail_Manager::CleanUnusedPFX
void Sniper2_BulletTrail_Manager::CleanUnusedPFX(bool bClearAll)
{
    unsigned int i;
    i = 0u;
    for (; i < 100u; i = i + 1) {
        if (!Asura_PFX_System::DoesEffectExist(Sniper2_BulletTrail_Manager::s_auBulletPFXID[i])) {
            Sniper2_BulletTrail_Manager::s_auBulletPFXID[i] = 0u;
            Sniper2_BulletTrail_Manager::s_auBulletPFXID[i] = 0u;
            Sniper2_BulletTrail_Manager::s_afPFXAge[i] = 0.0f;
        }
    }
} // pdbx: the closing brace's line entry is line 194
// match: 0x016DC2E0
// Sniper2_PFX_Effect_PostCreateFunctor_SetSpline::Sniper2_PFX_Effect_PostCreateFunctor_SetSpline
Sniper2_PFX_Effect_PostCreateFunctor_SetSpline::Sniper2_PFX_Effect_PostCreateFunctor_SetSpline(Asura_Spline<Asura_Vector_3> *pxSpline)
{
    m_pxSpline = pxSpline;
} // pdbx: the closing brace's line entry is line 199
// match: 0x016DC3C0
// Sniper2_PFX_Effect_PostCreateFunctor_SetSpline::PostCreate
void Sniper2_PFX_Effect_PostCreateFunctor_SetSpline::PostCreate(Asura_PFX_Effect *pxEffect)
{
    pxEffect->SetSpline(m_pxSpline, false);
}
// match: 0x016DC420
// Sniper2_RangedWeapon_ClientEffectsHandler::AddConsoleCmdsAndVars
void Sniper2_RangedWeapon_ClientEffectsHandler::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddVar(L"Sniper2.ScopeGlint.InnerConeRadius", &Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintConeInnerRadius, 1.0f, 30.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.ScopeGlint.OuterConeRadius", &Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintConeOuterRadius, 2.0f, 90.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.ScopeGlint.InnerMinBrightness", &Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintInnerMinBrightness, 0.100000001f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.ScopeGlint.OuterMinBrightness", &Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintOuterMinBrightness, 0.100000001f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.ScopeGlint.AboutFireBrightness", &Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintAboutFireBrightness, 0.100000001f, 1.0f);
} // pdbx: the closing brace's line entry is line 213
// match: 0x016DC540
// Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData::Sniper2_RangedWeapon_ClientData
Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData::Sniper2_RangedWeapon_ClientData(const Asura_Blueprint *pxBlueprint)
{
    unsigned int u;
    u = 0u;
    for (; u < 19u; u = u + 1) {
        m_auSoundEventHash[u] = 0u;
        m_auSoundEventHashDirect[u] = 0u;
        m_auAnimHash[u] = 0u;
    }
    if (pxBlueprint != NULL) {
        m_uBlueprintHash = pxBlueprint->GetHashID();
        m_auSoundEventHash[7] = pxBlueprint->GetParameterAsHash(0xBBAAEC04, 0u);
        m_auSoundEventHash[9] = pxBlueprint->GetParameterAsHash(0x4826103F, 0u);
        m_auSoundEventHash[10] = pxBlueprint->GetParameterAsHash(0xAA486B55, 0u);
        m_auSoundEventHash[8] = pxBlueprint->GetParameterAsHash(0x4822FBE9, 0u);
        m_auSoundEventHash[12] = pxBlueprint->GetParameterAsHash(0xC04316F6, 0u);

        m_auSoundEventHash[15] = pxBlueprint->GetParameterAsHash(0x26BB6196, 0u);


        m_auSoundEventHash[16] = pxBlueprint->GetParameterAsHash(0x8DA2F1DD, 0u);


        m_auSoundEventHash[17] = pxBlueprint->GetParameterAsHash(0xF26E4FA3, 0u);



        m_auSoundEventHashDirect[7] = pxBlueprint->GetParameterAsHash(0x17F88913, 0u);


        m_auSoundEventHashDirect[9] = pxBlueprint->GetParameterAsHash(0x36523C78, 0u);


        m_auSoundEventHashDirect[10] = pxBlueprint->GetParameterAsHash(0x823D5CA2, 0u);


        m_auSoundEventHashDirect[8] = pxBlueprint->GetParameterAsHash(0x328EBD8E, 0u);


        m_auSoundEventHashDirect[12] = pxBlueprint->GetParameterAsHash(0x5C9989E1, 0u);


        m_auSoundEventHashDirect[15] = pxBlueprint->GetParameterAsHash(0x42D60B41, 0u);


        m_auSoundEventHashDirect[16] = pxBlueprint->GetParameterAsHash(0x12BFED1A, 0u);


        m_auSoundEventHashDirect[17] = pxBlueprint->GetParameterAsHash(0xE90AA494, 0u);



        m_auAnimHash[9] = pxBlueprint->GetParameterAsHash(0x43A364AE, 0u);


        m_auAnimHash[10] = pxBlueprint->GetParameterAsHash(0x4517F044, 0u);


        m_auAnimHash[11] = pxBlueprint->GetParameterAsHash(0x9932D46D, 0u);


        m_auAnimHash[3] = pxBlueprint->GetParameterAsHash(0x359907FF, 0u);


        m_auAnimHash[4] = pxBlueprint->GetParameterAsHash(0x367F40E4, 0u);


        m_auAnimHash[6] = pxBlueprint->GetParameterAsHash(0xC1DC32E9, 0u);


        m_auAnimHash[5] = pxBlueprint->GetParameterAsHash(0xD96DF5B1, 0u);


        m_auAnimHash[0] = pxBlueprint->GetParameterAsHash(0xD09D9165, 0u);


        m_auAnimHash[1] = pxBlueprint->GetParameterAsHash(0x2A510B08, 0u);


        m_auAnimHash[2] = pxBlueprint->GetParameterAsHash(0x3816680D, 0u);


        m_auAnimHash[18] = pxBlueprint->GetParameterAsHash(0x34895373, 0u);



        m_auSoundEventHashDirect[13] = pxBlueprint->GetParameterAsHash(0xB50B0A07, 0u);


        m_auSoundEventHashDirect[14] = pxBlueprint->GetParameterAsHash(0xEC564EAC, 0u);

        m_uBulletBySoundHash = pxBlueprint->GetParameterAsHash(0x41633360, 0u);
        m_uMuzzleMarkerHash = pxBlueprint->GetParameterAsHash(0x9D24F895, 0u);
        m_uMuzzleFlashPFXHash = pxBlueprint->GetParameterAsHash(0xBBD6D0B3, 0u);
        m_uScopeGlintMarkerHash = pxBlueprint->GetParameterAsHash(0x918FF0C0, 0u);
        m_uScopeGlintPFXHash = pxBlueprint->GetParameterAsHash(0xE305166C, 0u);
        m_uCameraShakeHash = pxBlueprint->GetParameterAsHash(0x27B6127F, 0u);
        m_uCameraShakeOnlyHash = pxBlueprint->GetParameterAsHash(0x618EDAAB, 0u);
    }
}
// data: 0x01A38F7C
static float dbg_fWeaponAnimTweenInTime = 0.0500000007f;
// data: 0x01A38F80
static float dbg_fWeaponAnimTweenOutTime = 0.100000001f;
// data: 0x01A38F84
static float dbg_fReloadTweenTime = 0.200000003f;
// match: 0x016DCA10
// Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData::GetMuzzleMarker
unsigned int Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData::GetMuzzleMarker() const
{
    if (m_uMuzzleMarkerHash != 0u) {
        return m_uMuzzleMarkerHash;
    }
    return 0x1A7D2;
} // pdbx: the closing brace's line entry is line 334
// match: 0x016DCA70
// Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientEffectsHandler
Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientEffectsHandler(Sniper2_InventoryWeapon_RangedWeapon &xParentWeapon, const unsigned int uHash, Asura_AnimationAttachment *pxWeaponAnimAttachment)
    : m_uOwnerGuid(xParentWeapon.GetParentSystem().GetOwnerGuid())
    , m_xParentWeapon(xParentWeapon)
    , m_pxWeaponAnimAttachment(pxWeaponAnimAttachment)
    , m_uActorAnimControllerHash(0u)
    , m_uActorDeltaAnimControllerHash(0u)
    , m_uWeaponAnimControllerHash(0u)
    , m_uCurrentActorAnimHash(0u)
    , m_uCurrentWeaponAnimHash(0u)
    , m_iShakeHandle(-1)
    , m_eEffectForLastActorAnim(NUM_EFFECT_TYPES)
{
    m_pxClientData = Sniper2_RangedWeapon_ClientEffectsHandler::s_xClientDataTree.FindObjectByHashID(uHash);
    if (m_pxClientData == NULL) {

        m_pxClientData = new Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData(xParentWeapon.GetBlueprint());
        Sniper2_RangedWeapon_ClientEffectsHandler::s_xClientDataTree.AddObject(m_pxClientData);
    }

    for (unsigned int uEffectItr = 0u; uEffectItr < 19u; uEffectItr = uEffectItr + 1) {
        Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffectItr = static_cast<Sniper2_RangedWeapon_ClientEffectsHandler::EffectType>(uEffectItr);
        m_aiSoundHandles[eEffectItr] = -1;
    }
}



// match: 0x016DCCC0
Sniper2_RangedWeapon_ClientEffectsHandler::~Sniper2_RangedWeapon_ClientEffectsHandler() { StopSound(EFFECT_ANY); }


// match: 0x016DCD20
void Sniper2_RangedWeapon_ClientEffectsHandler::PlaySound(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect, float fVolumeScale)
{
    if (eEffect == EFFECT_FIRE_SHOT_LAST) {
        eEffect = EFFECT_FIRE_SHOT;
    }
    const Asura_Sound_Event *pxSoundEvent = NULL;
    bool bLooped = false;
    switch (eEffect) {
    case EFFECT_IDLE:
    case EFFECT_IDLE_EMPTY:
    case EFFECT_IDLE_STOWED:
    case EFFECT_RELOAD_BEGIN:
    case EFFECT_RELOAD_ROUND:
    case EFFECT_RELOAD_END:
    case EFFECT_RELOAD_ROUND_EMPTY:
    {
        break;
    }
    case EFFECT_FIRE_LOOP:
    {
        bLooped = true;
    }
    case EFFECT_FIRE_BEGIN:
    case EFFECT_FIRE_SHOT:
    case EFFECT_FIRE_SHOT_LAST:
    case EFFECT_FIRE_CHAMBER:
    case EFFECT_FIRE_END:
    case EFFECT_ZOOM_IN:
    case EFFECT_ZOOM_OUT:
    case EFFECT_RELOAD_CLIPOUT:
    case EFFECT_RELOAD_CLIPIN:
    case EFFECT_RELOAD_RECHAMBER:
    case EFFECT_UNSTOW:
    {
        if (m_xParentWeapon.IsOwnerLocalPlayer()) {
            pxSoundEvent = Asura_Sound_Event_Storage::FindEvent(m_pxClientData->m_auSoundEventHashDirect[eEffect]);
        }
        if (pxSoundEvent == NULL) {
            pxSoundEvent = Asura_Sound_Event_Storage::FindEvent(m_pxClientData->m_auSoundEventHash[eEffect]);
        }
        if (pxSoundEvent == NULL && eEffect == EFFECT_FIRE_SHOT_LAST) {
            PlaySound(EFFECT_FIRE_SHOT, fVolumeScale);
            return;
        }
        break;
    }
    default:
    {













        ASURA_ASSERT(false, "Unhandled case");
        break;
    }
    }

    const bool bInvalidSoundHandle = (m_aiSoundHandles[eEffect] == -1);
    const bool bValidSoundNotPlaying = bInvalidSoundHandle ? false : !Asura_Sound_Event_System::IsPlaying(m_aiSoundHandles[eEffect]);
    if (pxSoundEvent != NULL) {
        if (!bLooped || bInvalidSoundHandle || bValidSoundNotPlaying) {
            Asura_Sound_Event_System::Stop(m_aiSoundHandles[eEffect], -1.0f, true);
            m_aiSoundHandles[eEffect] = -1;
            Asura_Vector_3 xPosition;
            Asura_Matrix_3x3 xOrientation;
            if (GetMuzzleLocation(&xPosition, &xOrientation)) {
                Asura_Sound_Event_System::PlayEvent(pxSoundEvent, &m_aiSoundHandles[eEffect], &xPosition, fVolumeScale, m_uOwnerGuid, 1.0f);
            }
        }
    }
}





// match: 0x016DD070
// Sniper2_RangedWeapon_ClientEffectsHandler::StopSound
void Sniper2_RangedWeapon_ClientEffectsHandler::StopSound(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect)
{
    if (eEffect == EFFECT_ANY) {
        for (unsigned int uItr = 0u; uItr < 19u; uItr = uItr + 1) {
            if (m_aiSoundHandles[uItr] != -1) {
                Asura_Sound_Event_System::Stop(m_aiSoundHandles[uItr], -1.0f, true);
                m_aiSoundHandles[uItr] = -1;
            }
        }
        return;
    }
    Asura_Sound_Event_System::Stop(m_aiSoundHandles[eEffect], -1.0f, true);
    m_aiSoundHandles[eEffect] = -1;
}





// match: 0x016DD170
// Sniper2_RangedWeapon_ClientEffectsHandler::IsSoundPlaying
bool Sniper2_RangedWeapon_ClientEffectsHandler::IsSoundPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect) const
{
    unsigned int uItr;
    if (eEffect == EFFECT_ANY) {
        uItr = 0u;
        for (; uItr < 19u; uItr = uItr + 1) {
            if (m_aiSoundHandles[uItr] != -1) {
                if (Asura_Sound_Event_System::IsPlaying(m_aiSoundHandles[uItr])) {
                    return true;
                }
            }
        }
        return false;
    }
    return (m_aiSoundHandles[eEffect] != -1) && Asura_Sound_Event_System::IsPlaying(m_aiSoundHandles[eEffect]);
} // pdbx: the closing brace's line entry is line 491

// match: 0x016DD270
// Sniper2_RangedWeapon_ClientEffectsHandler::UpdateSound
void Sniper2_RangedWeapon_ClientEffectsHandler::UpdateSound(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect)
{
    if (eEffect != EFFECT_FIRE_LOOP || !IsSoundPlaying(eEffect)) {
        return;
    }
    Asura_Vector_3 xPosition;
    Asura_Matrix_3x3 xOrientation;
    if (!GetMuzzleLocation(&xPosition, &xOrientation)) {
        return;
    }
    Asura_Sound_Event_System::UpdatePosition(m_aiSoundHandles[eEffect], xPosition);
}


// match: 0x016DD390
// Sniper2_RangedWeapon_ClientEffectsHandler::PlayActorAnim
void Sniper2_RangedWeapon_ClientEffectsHandler::PlayActorAnim(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect, float fTimer)
{
    float fTweenInTime = dbg_fWeaponAnimTweenInTime;
    float fTweenOutTime = dbg_fWeaponAnimTweenOutTime;
    bool bLeaveAtEnd = true;
    bool bAnimatedTween = false;
    unsigned int uDeltaAnimHash = 0u;
    unsigned int uHash = GetActorAnimForEffectType(eEffect, &fTweenInTime, &fTweenOutTime, &bAnimatedTween, &uDeltaAnimHash);
    Sniper2_ClientEntity_PhysicalObject *pxOwner = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uOwnerGuid, true);
    Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = (pxOwner != NULL) ? pxOwner->GetAnimationHandler() : NULL;
    if (pxAnimHandler == NULL) {
        Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_uOwnerGuid);
        Sniper2_ClientEntity_Actor *pxOwnerActor = (pxTurret != NULL) ? Sniper2_ClientEntity_Actor::FindEntity(pxTurret->GetOccupierGuid()) : NULL;
        pxAnimHandler = (pxOwnerActor != NULL) ? pxOwnerActor->GetAnimationHandler() : NULL;
    }
    if (pxAnimHandler != NULL && eEffect == EFFECT_FIRE_BEGIN) {
        pxAnimHandler->StopAllFlinches(true);
    }
    if (pxOwner != NULL && uHash != 0u && (eEffect != EFFECT_FIRE_LOOP || !IsActorAnimPlaying(EFFECT_ANY) || m_uCurrentActorAnimHash != uHash)) {
        m_uCurrentActorAnimHash = uHash;














        ASURA_ASSERT(pxAnimHandler, "No anim handler");
        if (pxAnimHandler != NULL) {
            unsigned int uFlags = 5u;
            if (bLeaveAtEnd) {
                uFlags = uFlags | 8;
            } else {
                uFlags = uFlags | 2;
            }
            const bool bPlayInFiringFroup = (eEffect == EFFECT_FIRE_SHOT || eEffect == EFFECT_FIRE_SHOT_LAST);
            bool bForceSeparateActionGroup = (m_eEffectForLastActorAnim != eEffect) && IsActorAnimPlaying(m_eEffectForLastActorAnim);
            if (bForceSeparateActionGroup) {
                pxAnimHandler->FinishCurrentWeaponAction();
            }
            m_eEffectForLastActorAnim = eEffect;
            m_uActorAnimControllerHash = pxAnimHandler->PlayWeaponAnimation(uHash, uDeltaAnimHash, fTweenInTime, fTweenOutTime, bPlayInFiringFroup, bForceSeparateActionGroup, bAnimatedTween, bAnimatedTween, m_uActorDeltaAnimControllerHash, uFlags, fTimer);
        }
    }
}









// match: 0x016DD800
// Sniper2_RangedWeapon_ClientEffectsHandler::StopActorAnim
void Sniper2_RangedWeapon_ClientEffectsHandler::StopActorAnim(const bool bInstant)
{
    Sniper2_ClientEntity_Actor *pxOwner = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
    if (pxOwner == NULL) {
        Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_uOwnerGuid);
        pxOwner = (pxTurret != NULL) ? Sniper2_ClientEntity_Actor::FindEntity(pxTurret->GetOccupierGuid()) : NULL;
    }
    if (pxOwner != NULL) {
        Sniper2_Vertebrate_AnimationHandler *pxAnimHandler = pxOwner->GetAnimationHandler();



        ASURA_ASSERT(pxAnimHandler, "Unable to cast to vertebrate anim handler");
        if (pxAnimHandler != NULL) {
            pxAnimHandler->StopWeaponAnimation(m_uActorAnimControllerHash, bInstant);
            if (m_uActorDeltaAnimControllerHash != 0u) {
                pxAnimHandler->StopWeaponAnimation(m_uActorDeltaAnimControllerHash, bInstant);
            }
        }
    }
    m_uActorAnimControllerHash = 0u;
    m_uActorDeltaAnimControllerHash = 0u;
}


// match: 0x016DD9A0
// Sniper2_RangedWeapon_ClientEffectsHandler::IsActorAnimPlaying
bool Sniper2_RangedWeapon_ClientEffectsHandler::IsActorAnimPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect) const
{
    bool bPlaying = false;
    Sniper2_ClientEntity_PhysicalObject *pxOwner = m_xParentWeapon.GetParentSystem().GetParentClient();
    Sniper2_ClientEntity_Turret *pxTurretOwner = Sniper2_ClientEntity_Turret::FindEntity(m_uOwnerGuid);
    if (pxTurretOwner != NULL) {
        pxOwner = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxTurretOwner->GetOccupierGuid(), true);
    }
    if (pxOwner != NULL) {
        const Asura_Animation *pxAnim = pxOwner->GetAnimation();
        if (pxAnim != NULL) {
            unsigned int uActorAnim = 0u;
            if (eEffect != EFFECT_ANY) {
                uActorAnim = GetActorAnimForEffectType(eEffect, NULL, NULL, NULL, NULL);
            }
            if (m_uActorAnimControllerHash != 0u) {
                const Asura_AnimationController_Animation *pxAACA = pxAnim->GetControllerAnimationFromHash(m_uActorAnimControllerHash);
                if (pxAACA != NULL) {
                    if (eEffect == EFFECT_ANY || uActorAnim == pxAACA->GetAnimationHash()) {
                        bPlaying = !pxAACA->IsFinished();
                    }
                }
            }
        }
    }
    return bPlaying;
}








// match: 0x016DDB30
// Sniper2_RangedWeapon_ClientEffectsHandler::GetActorAnimFlagsForLastFrame
unsigned int Sniper2_RangedWeapon_ClientEffectsHandler::GetActorAnimFlagsForLastFrame() const
{
    unsigned int uRet = 0u;
    Sniper2_ClientEntity_PhysicalObject *pxOwner = m_xParentWeapon.GetParentSystem().GetParentClient();
    Sniper2_ClientEntity_Turret *pxTurretOwner = Sniper2_ClientEntity_Turret::FindEntity(m_uOwnerGuid);
    if (pxTurretOwner != NULL) {
        pxOwner = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxTurretOwner->GetOccupierGuid(), true);
    }
    if (pxOwner != NULL && m_uActorAnimControllerHash != 0u) {
        const Sniper2_Actor_AnimationHandler *pxAnimHandler = pxOwner->GetAnimationHandler();
        const Asura_AnimationController_Animation *pxAACA = (pxAnimHandler != NULL) ? pxAnimHandler->GetAnimation()->GetControllerAnimationFromHash(m_uActorAnimControllerHash) : NULL;
        if (pxAACA != NULL) {
            uRet = pxAACA->GetFlagsForLastFrame();
        }
    }
    return uRet;
}



// match: 0x016DDC80
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_RangedWeapon_ClientEffectsHandler::PlayWeaponAnim
void Sniper2_RangedWeapon_ClientEffectsHandler::PlayWeaponAnim(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect)
{
    Asura_Animation *const pxWeaponAnim = (m_pxWeaponAnimAttachment != NULL) ? m_pxWeaponAnimAttachment->GetAttachedAnimation() : NULL;
    if (pxWeaponAnim == NULL) {
        return;
    }
    unsigned int uHash = GetWeaponAnimForEffectType(eEffect);
    if (uHash != 0u) {
        m_uCurrentWeaponAnimHash = uHash;
        unsigned int uFlags = 13u;
        Asura_AnimationBlend_Tween *pxBlend = NULL;
        unsigned int uPriority = 0u;
        bool bAnimatedTween = true;
        if (eEffect <= EFFECT_IDLE_STOWED) {
            bAnimatedTween = false;
            uPriority = 10u;










            pxBlend = new Asura_AnimationBlend_Tween(0.100000001f, false);
            if (pxBlend != NULL) {
                pxBlend->SetPlayOnStateIn(true);
            }
        } else {
            float fTweenInTime = 0.0f;
            float fTweenOutTime = 0.0f;
            GetActorAnimForEffectType(eEffect, &fTweenInTime, &fTweenOutTime, &bAnimatedTween, NULL);
            if (!bAnimatedTween) {






                pxBlend = new Asura_AnimationBlend_Tween(fTweenInTime, fTweenOutTime, false);
                if (pxBlend != NULL) {
                    pxBlend->SetPlayOnStateIn(true);
                }
                uFlags = uFlags | 0x80002;
            } else {



                pxBlend = new Asura_AnimationBlend_Secondary(1.0f, fTweenInTime, fTweenOutTime);
            }
        }
        Asura_AnimationController_Animation *pxAACA = pxWeaponAnim->CreateControllerAnimation(uFlags, uPriority, uHash, pxBlend, NULL);
        if (pxAACA != NULL) {
            if (bAnimatedTween || !pxAACA->GetBlendToPreviousController()) {
                pxAACA->Play();
            }
            if (eEffect > EFFECT_IDLE_STOWED) {
                m_uWeaponAnimControllerHash = pxAACA->GetControllerHash();
            }
        }
    }
}



// match: 0x016DE060
// Sniper2_RangedWeapon_ClientEffectsHandler::StopWeaponAnim
void Sniper2_RangedWeapon_ClientEffectsHandler::StopWeaponAnim(bool bInstant)
{
    Asura_Animation *const pxWeaponAnim = (m_pxWeaponAnimAttachment != NULL) ? m_pxWeaponAnimAttachment->GetAttachedAnimation() : NULL;
    if (pxWeaponAnim != NULL) {
        Asura_AnimationController_Animation *pxAACA = pxWeaponAnim->GetControllerAnimationFromHash(m_uWeaponAnimControllerHash);
        if (pxAACA != NULL) {
            if (bInstant) {
                pxWeaponAnim->DestroyController(m_uWeaponAnimControllerHash);
            } else {
                unsigned int uControllerFlags = pxAACA->GetControllerFlags();
                uControllerFlags = uControllerFlags & 0xFFFEFFFF;
                pxAACA->SetControllerFlags(uControllerFlags);
            }
        }
    }
    m_uWeaponAnimControllerHash = 0u;
}






// match: 0x016DE180
// Sniper2_RangedWeapon_ClientEffectsHandler::RemoveWeaponAnims
void Sniper2_RangedWeapon_ClientEffectsHandler::RemoveWeaponAnims()
{
    Asura_Animation *const pxWeaponAnim = (m_pxWeaponAnimAttachment != NULL) ? m_pxWeaponAnimAttachment->GetAttachedAnimation() : NULL;
    if (pxWeaponAnim != NULL) {
        pxWeaponAnim->GetRootControllerGroup().DestroyAllChildControllers();
    }
    m_uWeaponAnimControllerHash = 0u;
}


// match: 0x016DE240
// Sniper2_RangedWeapon_ClientEffectsHandler::IsWeaponAnimPlaying
bool Sniper2_RangedWeapon_ClientEffectsHandler::IsWeaponAnimPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect) const
{
    bool bPlaying = false;
    const Asura_Animation *const pxWeaponAnim = (m_pxWeaponAnimAttachment != NULL) ? m_pxWeaponAnimAttachment->GetAttachedAnimation() : NULL;
    if (pxWeaponAnim != NULL) {
        unsigned int uWeaponAnim = 0u;
        if (eEffect != EFFECT_ANY) {
            uWeaponAnim = GetWeaponAnimForEffectType(eEffect);
        }
        if (m_uWeaponAnimControllerHash != 0u) {
            const Asura_AnimationController_Animation *pxAACA = pxWeaponAnim->GetControllerAnimationFromHash(m_uWeaponAnimControllerHash);
            if (pxAACA != NULL) {
                if (eEffect == EFFECT_ANY || uWeaponAnim == pxAACA->GetAnimationHash()) {
                    bPlaying = !pxAACA->IsFinished();
                }
            }
        }
    }
    return bPlaying;
}





// match: 0x016DE380
// Sniper2_RangedWeapon_ClientEffectsHandler::GetWeaponAnimFlagsForLastFrame
unsigned int Sniper2_RangedWeapon_ClientEffectsHandler::GetWeaponAnimFlagsForLastFrame() const
{
    if (m_pxWeaponAnimAttachment != NULL) {
        const Asura_Animation *const pxWeaponAnim = m_pxWeaponAnimAttachment->GetAttachedAnimation();
        if (pxWeaponAnim != NULL) {
            return pxWeaponAnim->GetFlagsForAllAnimsLastFrame();
        }
    }
    return 0u;
}


// match: 0x016DE410
// Sniper2_RangedWeapon_ClientEffectsHandler::GetWeaponAnimDuration
float Sniper2_RangedWeapon_ClientEffectsHandler::GetWeaponAnimDuration(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect) const
{
    unsigned int uHash;
    const Asura_Hierarchy_Anim *pxAnim;
    uHash = GetWeaponAnimForEffectType(eEffect);
    if (uHash != 0u) {
        pxAnim = Asura_Animation_System::GetAnimByHash(uHash);
        if (pxAnim != NULL) {
            return pxAnim->GetDuration();
        }
    }
    return 0.0f;
} // pdbx: the closing brace's line entry is line 820
// match: 0x016DE4A0
// Sniper2_RangedWeapon_ClientEffectsHandler::PlayEffect
void Sniper2_RangedWeapon_ClientEffectsHandler::PlayEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect)
{
    float fVolumeScale;
    Sniper2_Player *pxPlayer;
    if (eEffect != EFFECT_ZOOM_IN && eEffect != EFFECT_ZOOM_OUT) {
        PlayActorAnim(eEffect, 0.0f);
        PlayWeaponAnim(eEffect);
    }
    fVolumeScale = 1.0f;
    if (m_xParentWeapon.GetParentSystem().GetParentClient()) {
        if (m_xParentWeapon.GetParentSystem().GetParentClient()->IsLocalPlayer()) {
            pxPlayer = Sniper2_Game_Core::GetPlayer();
            if (pxPlayer != NULL) {
                if (pxPlayer->IsBulletCamActive()) {
                    fVolumeScale = 0.0f;
                }
            }
        }
    }
    PlaySound(eEffect, fVolumeScale);
} // pdbx: the closing brace's line entry is line 843
// match: 0x016DE5E0
// Sniper2_RangedWeapon_ClientEffectsHandler::StopEffect
void Sniper2_RangedWeapon_ClientEffectsHandler::StopEffect(const bool bInstant)
{
    if (IsEffectPlaying(EFFECT_FIRE_LOOP)) {
        if (IsSoundPlaying(EFFECT_FIRE_LOOP)) {
            StopSound(EFFECT_FIRE_LOOP);
        }
    }
    StopActorAnim(bInstant);
    StopWeaponAnim(bInstant);
    StopCameraShake();
} // pdbx: the closing brace's line entry is line 855
// match: 0x016DE690
// Sniper2_RangedWeapon_ClientEffectsHandler::UpdateEffect
void Sniper2_RangedWeapon_ClientEffectsHandler::UpdateEffect(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect)
{
    UpdateSound(eEffect);
} // pdbx: the closing brace's line entry is line 860
// match: 0x016DE6F0
// Sniper2_RangedWeapon_ClientEffectsHandler::IsEffectPlaying
bool Sniper2_RangedWeapon_ClientEffectsHandler::IsEffectPlaying(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect) const
{
    if (eEffect == EFFECT_RELOAD_ROUND) {
        if (IsActorAnimPlaying(EFFECT_RELOAD_ROUND_EMPTY) || IsWeaponAnimPlaying(EFFECT_RELOAD_ROUND_EMPTY)) {
            return true;
        }
    }
    return IsActorAnimPlaying(eEffect) || IsWeaponAnimPlaying(eEffect) || (eEffect == EFFECT_FIRE_LOOP && IsSoundPlaying(eEffect));
} // pdbx: the closing brace's line entry is line 873
// match: 0x016DE7E0
// Sniper2_RangedWeapon_ClientEffectsHandler::DoRecoilCameraShake
void Sniper2_RangedWeapon_ClientEffectsHandler::DoRecoilCameraShake(unsigned int uPlayerGuid)
{
    const unsigned int uCameraShakeHash = m_pxClientData->m_uCameraShakeHash;
    const Sniper2_ClientEntity_Actor *pxOwner = Sniper2_ClientEntity_Actor::FindEntity(uPlayerGuid);
    if (pxOwner == NULL) {
        const Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(uPlayerGuid);
        if (pxTurret != NULL) {
            uPlayerGuid = pxTurret->GetOccupierGuid();
        }
    }
    if (uCameraShakeHash != 0u) {
        if (!m_xParentWeapon.IsFullAuto()) {
            Asura_Shake_System::StartShake(uCameraShakeHash, uPlayerGuid);
            return;
        }
        if (m_iShakeHandle == -1) {
            m_iShakeHandle = Asura_Shake_System::StartShake(uCameraShakeHash, uPlayerGuid);
        }
        const unsigned int uCameraShakeOnlyHash = m_pxClientData->m_uCameraShakeOnlyHash;
        if (uCameraShakeOnlyHash != 0u) {
            Asura_Shake_System::StartShake(uCameraShakeOnlyHash, uPlayerGuid);
        }
    }
}










// match: 0x016DE910
// Sniper2_RangedWeapon_ClientEffectsHandler::GetMuzzleLocation
bool Sniper2_RangedWeapon_ClientEffectsHandler::GetMuzzleLocation(Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputMatrix)
{
    if (m_pxWeaponAnimAttachment != NULL) {
        const Asura_Animation *pxWeaponAnim = m_pxWeaponAnimAttachment->GetAttachedAnimation();
        if (pxWeaponAnim != NULL) {
            return pxWeaponAnim->GetMarkerLocationFromHash(m_pxClientData->GetMuzzleMarker(), pxOutputPosition, pxOutputMatrix, true, -1);
        }
    }
    Sniper2_ClientEntity_PhysicalObject *pxOwner = m_xParentWeapon.GetParentSystem().GetParentClient();
    if (pxOwner != NULL) {
        return pxOwner->GetMarkerLocationFromHash(m_pxClientData->GetMuzzleMarker(), pxOutputPosition, pxOutputMatrix, true, -1, false);
    }
    return false;
}





// match: 0x016DEA20
// Sniper2_RangedWeapon_ClientEffectsHandler::PlayPFXOnMarker
void Sniper2_RangedWeapon_ClientEffectsHandler::PlayPFXOnMarker(unsigned int uPFXHash, unsigned int uMarkerHash, float fStart, float fEnd)
{
    Asura_Animation *const pxWeaponAnim = (m_pxWeaponAnimAttachment != NULL) ? m_pxWeaponAnimAttachment->GetAttachedAnimation() : NULL;
    Asura_Vector_3 xPosition;
    Asura_Matrix_3x3 xOrientation;
    if (pxWeaponAnim != NULL) {
        if (!pxWeaponAnim->GetMarkerLocationFromHash(uMarkerHash, &xPosition, &xOrientation, true, -1)) {
            return;
        }
        unsigned short uPFXFlags = 15;
        if (m_xParentWeapon.GetParentSystem().GetParentClient()) {
            if (m_xParentWeapon.GetParentSystem().GetParentClient()->IsLocalPlayer()) {
                uPFXFlags = static_cast<unsigned short>(uPFXFlags | 1024);
            }
        }
        unsigned int uPFXEffectID = 0u;
        if (fStart == 0.0f && fEnd == 1.0f) {
            uPFXEffectID = Asura_PFX_Effect::Create(xPosition, xOrientation, uPFXHash, NULL, uPFXFlags, m_uOwnerGuid, NULL);
        } else {
            uPFXEffectID = Sniper2_GlintPFX_Effect::Create(xPosition, xOrientation, uPFXHash, fStart, fEnd, uPFXFlags, m_uOwnerGuid);
        }
        if (uPFXEffectID != 0u) {












            Asura_AnimationAttachment *pxAttachment = new Asura_AnimationAttachment_PFX(uPFXEffectID, true);
            pxAttachment->LinkAttachment(pxWeaponAnim, uMarkerHash, true);
        }
        return;
    }
    Sniper2_ClientEntity_PhysicalObject *pxClientOwner = m_xParentWeapon.GetParentSystem().GetParentClient();
    if (pxClientOwner != NULL && !pxClientOwner->GetMarkerLocationFromHash(uMarkerHash, &xPosition, &xOrientation, true, -1, false)) {
        return;
    }
    unsigned short uPFXFlags = 15;
    if (m_xParentWeapon.GetParentSystem().GetParentClient()) {
        if (m_xParentWeapon.GetParentSystem().GetParentClient()->IsLocalPlayer()) {
            uPFXFlags = static_cast<unsigned short>(uPFXFlags | 1024);
        }
    }
    Asura_PFX_Effect::Create(xPosition, xOrientation, uPFXHash, NULL, uPFXFlags, m_uOwnerGuid, NULL);
}








// match: 0x016DEE60
// Sniper2_RangedWeapon_ClientEffectsHandler::DoMuzzleFlash
void Sniper2_RangedWeapon_ClientEffectsHandler::DoMuzzleFlash(unsigned int uEffectOverride)
{
    if (m_pxClientData == NULL) {
        return;
    }
    const unsigned int uEffectHash = (uEffectOverride == 0u) ? m_pxClientData->m_uMuzzleFlashPFXHash : uEffectOverride;
    const unsigned int uMarkerHash = m_pxClientData->GetMuzzleMarker();
    if (uEffectHash == 0u || uMarkerHash == 0u) {
        return;
    }
    PlayPFXOnMarker(uEffectHash, uMarkerHash, 0.0f, 1.0f);
}
// data: 0x01A38F9C
static float dbg_fMaxBrightStartAge = 0.829999983f;
// data: 0x01A38FA0
static float dbg_fAgeStep = 0.170000002f;





// match: 0x016DEF40
// Sniper2_RangedWeapon_ClientEffectsHandler::DoScopeGlint
void Sniper2_RangedWeapon_ClientEffectsHandler::DoScopeGlint()
{
    if (m_pxClientData == NULL) {
        return;
    }
    const unsigned int uEffectHash = m_pxClientData->m_uScopeGlintPFXHash;
    const unsigned int uMarkerHash = m_pxClientData->GetScopeGlintMarker();
    if (uEffectHash == 0u || uMarkerHash == 0u) {
        return;
    }
    Sniper2_ClientEntity_Actor *pxLocalPlayer = Sniper2_Game_Core::GetPlayerActor();
    Sniper2_ClientEntity_Actor *pxShooter = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
    if (pxLocalPlayer != NULL && pxShooter != NULL) {
        Asura_AVector3 xShooterToPlayer(pxLocalPlayer->GetCurrentPosition() - pxShooter->GetCurrentPosition());
        Asura_AVector3 xAim(0.0f, 0.0f, 0.0f);
        pxShooter->GetAimDirection(xAim);
        xShooterToPlayer.Normalise();
        xAim.Normalise();
        float fAngle = Asura_Maths::Abs(Asura_Maths::ArcCosine(xAim * xShooterToPlayer));
        float fOuterRadiusRad = Asura_Maths::DegToRad(Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintConeOuterRadius);
        float fInnerRadiusRad = Asura_Maths::DegToRad(Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintConeInnerRadius);
        if (fOuterRadiusRad >= fAngle) {
            float fStartAge;
            if (fInnerRadiusRad >= fAngle) {
                float fLerpWeight = (fInnerRadiusRad - fAngle) / fInnerRadiusRad;
                fStartAge = Asura_Maths::Lerp(Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintInnerMinBrightness, 1.0f, fLerpWeight);
                if (fStartAge > dbg_fMaxBrightStartAge) {
                    fStartAge = dbg_fMaxBrightStartAge;
                }
            } else {


















                ASURA_ASSERT(s_fGlintInnerMinBrightness > s_fGlintOuterMinBrightness, "Outer cone min brightness is bigger than the inner cone one");
                float fLerpWeight = (fOuterRadiusRad - fAngle) / (fOuterRadiusRad - fInnerRadiusRad);
                fStartAge = Asura_Maths::Lerp(Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintOuterMinBrightness, Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintInnerMinBrightness, fLerpWeight);
            }
            PlayPFXOnMarker(uEffectHash, uMarkerHash, fStartAge, fStartAge + dbg_fAgeStep);
        }
    }
}



// match: 0x016DF870
// Sniper2_RangedWeapon_ClientEffectsHandler::ClearActiveWeaponData
void Sniper2_RangedWeapon_ClientEffectsHandler::ClearActiveWeaponData()
{
    m_uActorAnimControllerHash = 0u;
    m_uActorDeltaAnimControllerHash = 0u;
    m_uWeaponAnimControllerHash = 0u;
    m_uCurrentActorAnimHash = 0u;
    m_uCurrentWeaponAnimHash = 0u;
    StopSound(EFFECT_ANY);
} // pdbx: the closing brace's line entry is line 1086
// match: 0x016DF900
// Sniper2_RangedWeapon_ClientEffectsHandler::ResetStorage
void Sniper2_RangedWeapon_ClientEffectsHandler::ResetStorage()
{
    Asura_HashTable_It<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData> xIt(&Sniper2_RangedWeapon_ClientEffectsHandler::s_xClientDataTree);
    for (; !xIt.Done(); xIt.Next()) {
        delete xIt.GetCurrent();
    }
    Sniper2_RangedWeapon_ClientEffectsHandler::s_xClientDataTree.Clear();
} // pdbx: the closing brace's line entry is line 1097




// match: 0x016DF9E0
// Sniper2_RangedWeapon_ClientEffectsHandler::GetActorAnimForEffectType
unsigned int Sniper2_RangedWeapon_ClientEffectsHandler::GetActorAnimForEffectType(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect, float *pfTweenInTime, float *pfTweenOutTime, bool *pbAnimatedTween, unsigned int *puExtraDelta) const
{
    unsigned int uParameterHash = 0u;
    if (pfTweenInTime != NULL) {
        *pfTweenInTime = dbg_fReloadTweenTime;
    }
    if (pfTweenOutTime != NULL) {
        *pfTweenOutTime = dbg_fReloadTweenTime;
    }
    if (pbAnimatedTween != NULL) {
        *pbAnimatedTween = false;
    }
    switch (eEffect) {
    case EFFECT_FIRE_CHAMBER:
        uParameterHash = 0xD99918C4;
        if (pbAnimatedTween != NULL) {
            *pbAnimatedTween = true;
        }
        break;
    case EFFECT_RELOAD_BEGIN:
        uParameterHash = 0x5BA71648;
        if (pfTweenOutTime != NULL) {
            *pfTweenOutTime = 0.0f;
        }
        break;
    case EFFECT_RELOAD_ROUND:
    case EFFECT_RELOAD_ROUND_EMPTY:
        if (eEffect == EFFECT_RELOAD_ROUND_EMPTY) {
            uParameterHash = 0x94F8AA40;
        } else {
            uParameterHash = 0x5C8D4F2D;
        }
        if (pfTweenInTime != NULL) {
            if (GetActorAnimForEffectType(EFFECT_RELOAD_BEGIN, NULL, NULL, NULL, NULL)) {
                *pfTweenInTime = 0.0f;
            }
        }
        if (pfTweenOutTime != NULL) {
            if (GetActorAnimForEffectType(EFFECT_RELOAD_END, NULL, NULL, NULL, NULL)) {
                *pfTweenOutTime = 0.0f;
            }
        }
        if (pbAnimatedTween != NULL) {
            if (!GetActorAnimForEffectType(EFFECT_RELOAD_BEGIN, NULL, NULL, NULL, NULL) && !GetActorAnimForEffectType(EFFECT_RELOAD_END, NULL, NULL, NULL, NULL)) {
                *pbAnimatedTween = true;
            }
        }
        break;
    case EFFECT_RELOAD_END:
        uParameterHash = 0xEB0D023A;
        if (pfTweenInTime != NULL) {
            *pfTweenInTime = 0.0f;
        }
        if (pbAnimatedTween != NULL) {
            *pbAnimatedTween = true;
        }
        break;
    case EFFECT_FIRE_SHOT:
    case EFFECT_FIRE_SHOT_LAST:
        uParameterHash = 0xA0ACD2C5;
        if (pfTweenInTime != NULL) {
            *pfTweenInTime = dbg_fWeaponAnimTweenInTime;
        }
        if (pfTweenOutTime != NULL) {
            *pfTweenOutTime = dbg_fWeaponAnimTweenOutTime;
        }
        if (pbAnimatedTween != NULL) {
            *pbAnimatedTween = true;
        }
        break;
    default:
        uParameterHash = 0u;
        break;
    }
    unsigned int uHash = 0u;
    if (uParameterHash != 0u && m_pxClientData != NULL) {
        const Asura_Blueprint *pxBlueprint = m_xParentWeapon.GetBlueprint();
        Asura_Value xValue;
        Sniper2_ClientEntity_Actor *pxOwner = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
        if (pxOwner == NULL) {
            Sniper2_ClientEntity_Turret *pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_uOwnerGuid);
            pxOwner = (pxTurret != NULL) ? Sniper2_ClientEntity_Actor::FindEntity(pxTurret->GetOccupierGuid()) : NULL;
        }
        if (pxOwner != NULL && pxBlueprint != NULL) {
            const unsigned int uAnimBPHash = pxBlueprint->GetParameterAsHash(0xB039C7AD, 0u);
            const Asura_Blueprint *pxAnimBP = Asura_Blueprint_System::GetBlueprintByHashID(0x63AC2282, uAnimBPHash);
            if (pxOwner->GetBlueprintValueForCurrentMovementState(pxAnimBP, uParameterHash, xValue, true)) {
                uHash = xValue.GetHashIDValue();
            }
            if (puExtraDelta != NULL && pxOwner->GetActionDeltaAnimForCurrentStateFromBP(pxAnimBP, uParameterHash, xValue, true)) {
                *puExtraDelta = xValue.GetHashIDValue();
            }
            if (uHash == 0u && eEffect == EFFECT_RELOAD_ROUND_EMPTY) {
                return GetActorAnimForEffectType(EFFECT_RELOAD_ROUND, pfTweenInTime, pfTweenOutTime, pbAnimatedTween, puExtraDelta);
            }
        }
    }
    return uHash;
}
















































// match: 0x016DFEB0
// Sniper2_RangedWeapon_ClientEffectsHandler::GetWeaponAnimForEffectType
unsigned int Sniper2_RangedWeapon_ClientEffectsHandler::GetWeaponAnimForEffectType(Sniper2_RangedWeapon_ClientEffectsHandler::EffectType eEffect) const
{
    unsigned int uHash;
    switch (eEffect) {
    case EFFECT_IDLE:
    case EFFECT_RELOAD_BEGIN:
    case EFFECT_RELOAD_ROUND:
    case EFFECT_RELOAD_END:
    case EFFECT_FIRE_SHOT:
    case EFFECT_FIRE_SHOT_LAST:
    case EFFECT_FIRE_CHAMBER:
    case EFFECT_UNSTOW:
        uHash = m_pxClientData->m_auAnimHash[eEffect];
        break;
    case EFFECT_RELOAD_ROUND_EMPTY:
        uHash = m_pxClientData->m_auAnimHash[eEffect];
        if (uHash == 0u) {
            uHash = m_pxClientData->m_auAnimHash[4];
        }
        break;
    case EFFECT_IDLE_EMPTY:
        uHash = m_pxClientData->m_auAnimHash[eEffect];
        if (uHash == 0u) {
            uHash = m_pxClientData->m_auAnimHash[0];
        }
        break;
    case EFFECT_IDLE_STOWED:
        uHash = m_pxClientData->m_auAnimHash[eEffect];
        if (uHash == 0u) {
            if (m_xParentWeapon.IsEmpty() && m_pxClientData->m_auAnimHash[1] != 0u) {
                uHash = m_pxClientData->m_auAnimHash[1];
            } else {
                uHash = m_pxClientData->m_auAnimHash[0];
            }
        }
        break;
    default:
        uHash = 0u;
        break;
    }
    return uHash;
}















// data: 0x01A38FA4
static float dbg_fEphemeronDefaultLifetime = 10.0f;
// data: 0x01A38FA8
static float dbg_fEphemeronDefaultVisibleDistance = 30.0f;
// data: 0x01A38FAC
static float dbg_fLinearVelocityThreshold = 0.25f;
// data: 0x01A38FB0
static float dbg_fImpactVolumeConstant = 0.159999996f;
// data: 0x01A38FB4
static float dbg_fImpulseOffset = 0.0199999996f;
// match: 0x016E0080
// Sniper2_RangedWeapon_ClientEffectsHandler::DoWeaponRecoilGrunt
void Sniper2_RangedWeapon_ClientEffectsHandler::DoWeaponRecoilGrunt(float fWeaponRecoilStrength)
{
    Sniper2_ClientEntity_Actor *pxOwner;
    Sniper2_ClientEntity_Turret *pxTurret;
    pxOwner = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
    if (pxOwner == NULL) {
        pxTurret = Sniper2_ClientEntity_Turret::FindEntity(m_uOwnerGuid);
        pxOwner = (pxTurret != NULL) ? Sniper2_ClientEntity_Actor::FindEntity(pxTurret->GetOccupierGuid()) : NULL;
    }
    if (pxOwner != NULL) {
        if (pxOwner->GetCurrentVocalisationEvent() == Sniper2_ClientEntity_Actor::NUM_VOCAL_EVENTS) {
            if (0.699999988f > fWeaponRecoilStrength) {
                pxOwner->TriggerVocalEvent(Sniper2_ClientEntity_Actor::VOCAL_RECOIL_GRUNT_LIGHT);


                return;
            }

            pxOwner->TriggerVocalEvent(Sniper2_ClientEntity_Actor::VOCAL_RECOIL_GRUNT_HEAVY);


        }
    }
} // pdbx: the closing brace's line entry is line 1348

// match: 0x016E0180
// Sniper2_RangedWeapon_ClientEffectsHandler::StopCameraShake
void Sniper2_RangedWeapon_ClientEffectsHandler::StopCameraShake()
{
    if (m_iShakeHandle != -1) {
        Asura_Shake_System::StopShakeByID(m_iShakeHandle);
        m_iShakeHandle = -1;
    }
}
// data: 0x01E6794C
static float dbg_fEphemeronDefaultVerticalFOV = Asura_Maths::DegToRad(46.7000008f); // dynamic initializer 0x018F1870




// match: 0x016E01F0
// Sniper2_Ephemeron_Emitter::Sniper2_Ephemeron_Emitter
Sniper2_Ephemeron_Emitter::Sniper2_Ephemeron_Emitter(unsigned int uSkinHash, unsigned int uMaxItems, unsigned int uOwnerGuid, bool bSphereStack)
    : m_uNextIndex(0u)
    , m_uOwnerGuid(uOwnerGuid)
    , m_bSphereStack(bSphereStack)
    , m_bNeedsRender(false)
    , m_uMaxNumItems(uMaxItems)
    , m_uMaxImpactsForSound(3u)
    , m_uSoundEventHash(0u)
{
    m_fMaxTime = dbg_fEphemeronDefaultLifetime;
    m_fFOVScaledVisibleDistanceFromCam = dbg_fEphemeronDefaultVisibleDistance * dbg_fEphemeronDefaultVerticalFOV;
    m_fYOffset = 0.0f;
    m_pxItems = new Item[m_uMaxNumItems];
    m_ppxAnimations = new Asura_Animation *[m_uMaxNumItems];
    for (unsigned int u = 0u; u < m_uMaxNumItems; u = u + 1) {

        m_ppxAnimations[u] = new Asura_Animation(uSkinHash);
        m_pxItems[u].m_fTimer = 0.0f;
        m_pxItems[u].m_uNumImpacts = 0u;
        m_pxItems[u].m_pxDynamicObject = NULL;
    }
}

// match: 0x016E04F0
// Sniper2_Ephemeron_Emitter::~Sniper2_Ephemeron_Emitter
Sniper2_Ephemeron_Emitter::~Sniper2_Ephemeron_Emitter() {
    for (unsigned int u = 0u; u < m_uMaxNumItems; u = u + 1) {
        if (m_pxItems[u].m_pxDynamicObject != NULL) {
            Asura_Physics_Object::Destroy(m_pxItems[u].m_pxDynamicObject);
        }
        delete m_ppxAnimations[u];
    }
    delete[] m_pxItems;
    delete[] m_ppxAnimations;
}
// match: 0x016E0660
// Sniper2_Ephemeron_Emitter::Render
void Sniper2_Ephemeron_Emitter::Render()
{
    bool bAnyActive = false;
    for (unsigned int u = 0u; u < m_uMaxNumItems; u = u + 1) {
        if (m_pxItems[u].m_fTimer > 0.0f) {
            if (m_pxItems[u].m_pxDynamicObject != NULL) {
                Asura_Vector_3 xPos(m_pxItems[u].m_pxDynamicObject->GetPosition());
                xPos.y = xPos.y + m_fYOffset;
                m_ppxAnimations[u]->SetPositionAndOrientation(xPos, m_pxItems[u].m_pxDynamicObject->GetOrientation());
                m_ppxAnimations[u]->Update(-1.0f, true);
                m_ppxAnimations[u]->Render(0u, ~0u);
                if (m_pxItems[u].m_pxDynamicObject->GetEnvironmentCollisionReportList() != NULL &&
                    m_pxItems[u].m_pxDynamicObject->GetLinVelocity().MagnitudeSquared() > dbg_fLinearVelocityThreshold &&
                    m_pxItems[u].m_uNumImpacts < m_uMaxImpactsForSound) {
                    PlayImpactSound(m_pxItems[u].m_pxDynamicObject->GetPosition(), 1.0f - static_cast<float>(m_pxItems[u].m_uNumImpacts) * dbg_fImpactVolumeConstant);
                    m_pxItems[u].m_uNumImpacts = m_pxItems[u].m_uNumImpacts + 1;
                }
            }
            m_pxItems[u].m_fTimer = m_pxItems[u].m_fTimer - Asura_Timers::GetGameTimeSlice();
            if (m_pxItems[u].m_fTimer <= 0.0f) {
                if (m_pxItems[u].m_pxDynamicObject != NULL) {
                    Asura_Physics_Object::Destroy(m_pxItems[u].m_pxDynamicObject);
                    m_pxItems[u].m_pxDynamicObject = NULL;
                }
            } else {
                bAnyActive = true;
            }
        }
    }
    m_bNeedsRender = bAnyActive;
}







// match: 0x016E09C0
// Sniper2_Ephemeron_Emitter::Launch
void Sniper2_Ephemeron_Emitter::Launch(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const Asura_Vector_3 &xVelocity)
{
    bool bWithinRange = false;
    const Sniper2_ClientEntity_Actor *pxPlayerClient = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Game_Core::GetPlayer()->GetPuppetGuid());
    const Sniper2_ClientEntity_PhysicalObject *pxOwner = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uOwnerGuid, true);
    if (pxPlayerClient != NULL && pxPlayerClient->GetActorCamera() && pxOwner != NULL) {
        Asura_Vector_3 xOwnerToCam = pxPlayerClient->GetActorCamera()->GetCameraPosition() - pxOwner->GetCurrentPosition();
        float fFOVScaledDistance = xOwnerToCam.Magnitude() * pxPlayerClient->GetActorCamera()->GetCameraFOV();
        if (m_fFOVScaledVisibleDistanceFromCam >= fFOVScaledDistance) {
            bWithinRange = true;
        }
    }
    if (!bWithinRange) {
        return;
    }
    if (m_pxItems[m_uNextIndex].m_pxDynamicObject == NULL) {
        m_pxItems[m_uNextIndex].m_pxDynamicObject = Asura_Physics_Object::Create(static_cast<ASURA_PHYSICS_OBJECT_TYPE>(2));
        if (m_pxItems[m_uNextIndex].m_pxDynamicObject != NULL) {
            m_pxItems[m_uNextIndex].m_pxDynamicObject->SetFlagsOfPolysToIgnore(0x204u);
            Asura_Animation_BoundsData xBoundsData(m_ppxAnimations[0]->GetCachedBoundsData());
            Asura_Bounding_Box xBB = xBoundsData.GetBoundingBox();
            Asura_Vector_3 xSize = xBB.CalculateExtents();
            if (0.0500000007f > xSize.x) {
                xBB.MaxX = (0.0500000007f - xSize.x) / 2.0f + xBB.MaxX;
                xBB.MinX = xBB.MinX - (0.0500000007f - xSize.x) / 2.0f;
            }
            if (0.0500000007f > xSize.y) {
                m_fYOffset = (0.0500000007f - xSize.y) / 2.0f;
                xBB.MaxY = xBB.MaxY + m_fYOffset;
                xBB.MinY = xBB.MinY - m_fYOffset;
            }
            if (0.100000001f > xSize.z) {
                xBB.MaxZ = (0.100000001f - xSize.z) / 2.0f + xBB.MaxZ;
                xBB.MinZ = xBB.MinZ - (0.100000001f - xSize.z) / 2.0f;
            }
            Asura_Collision_Box xCollisionObject(xBB);
            m_pxItems[m_uNextIndex].m_pxDynamicObject->SetCollisionObject(&xCollisionObject);
            if (m_bSphereStack) {
                m_pxItems[m_uNextIndex].m_pxDynamicObject->SetCollisionProxy(Asura_Physics_Object::COLLISION_PROXY_SPHERESTACK);
            }
            m_pxItems[m_uNextIndex].m_pxDynamicObject->SetOnlyCollideWithEnvironmentAndStaticObjects(true);
            m_pxItems[m_uNextIndex].m_pxDynamicObject->SetIgnoreExternalControlObjects(false);
            m_pxItems[m_uNextIndex].m_pxDynamicObject->SetReportEnvironmentCollisions(true);
        }
    }
    if (m_pxItems[m_uNextIndex].m_pxDynamicObject != NULL) {
        Asura_Vector_3 xOffsetPos(xPosition);
        xOffsetPos.y = xOffsetPos.y - m_fYOffset;
        m_pxItems[m_uNextIndex].m_pxDynamicObject->SetPosition(xOffsetPos);
        m_pxItems[m_uNextIndex].m_pxDynamicObject->SetOrientation(xOrientation, false);
        m_pxItems[m_uNextIndex].m_pxDynamicObject->ZeroAngularMomentum();
        m_pxItems[m_uNextIndex].m_pxDynamicObject->ZeroMomentum();
        Asura_Vector_3 xImpulsePoint(m_pxItems[m_uNextIndex].m_pxDynamicObject->GetCentreOfMass());
        xImpulsePoint.y = xImpulsePoint.y - dbg_fImpulseOffset;
        m_pxItems[m_uNextIndex].m_pxDynamicObject->ApplyImpulse(xVelocity, xImpulsePoint, true);
        m_pxItems[m_uNextIndex].m_fTimer = m_fMaxTime;
        m_bNeedsRender = true;
    }
    m_uNextIndex = m_uNextIndex + 1;
    if (m_uNextIndex >= m_uMaxNumItems) {
        m_uNextIndex = 0u;
    }
}























// match: 0x016E12D0
// Sniper2_Ephemeron_Emitter::PlayImpactSound
void Sniper2_Ephemeron_Emitter::PlayImpactSound(const Asura_Vector_3 &xPosition, float fVol)
{
    const Asura_Sound_Event *pxEvent;
    pxEvent = Asura_Sound_Event_Storage::FindEvent(m_uSoundEventHash);
    if (pxEvent != NULL) {
        Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, &xPosition, fVol, 999u, 1.0f);
    }
}

// data: 0x01A38F88
float Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintConeInnerRadius = 5.0f;
// data: 0x01A38F8C
float Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintConeOuterRadius = 20.0f;
// data: 0x01A38F90
float Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintInnerMinBrightness = 0.600000024f;
// data: 0x01A38F94
float Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintOuterMinBrightness = 0.25f;
// data: 0x01A38F98
float Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintAboutFireBrightness = 1.0f;

// pdbx: globals the PDB places in Sniper2_RangedWeapon_ClientEffectsHandler.obj (their lines are not recorded):
//   0x01A039BC  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x01A039C0  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x01A039C4  const float LargeFloat;
//   0x01A039C8  const float Pi;
//   0x01A039CC  const float fSQRT_2;
//   0x01A38F20  const char *szPFX_EFFECT_STATS_LOGFILE;
//   0x01A38F24  const char *szPFX_SOURCE_STATS_LOGFILE;
//   0x01A38F28  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A38F2C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A38F30  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A38F34  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A38F38  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A38F3C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A38F40  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A38F44  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A38F48  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A38F4C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A38F50  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A38F54  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A38F58  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A38F5C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A38F60  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A38F64  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A38F68  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A38F6C  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A38F70  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A38F74  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A38F78  float dbg_fOverLoadTimeout;
//   0x01A38F7C  float dbg_fWeaponAnimTweenInTime;
//   0x01A38F80  float dbg_fWeaponAnimTweenOutTime;
//   0x01A38F84  float dbg_fReloadTweenTime;
//   0x01A38F88  float Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintConeInnerRadius;
//   0x01A38F8C  float Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintConeOuterRadius;
//   0x01A38F90  float Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintInnerMinBrightness;
//   0x01A38F94  float Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintOuterMinBrightness;
//   0x01A38F98  float Sniper2_RangedWeapon_ClientEffectsHandler::s_fGlintAboutFireBrightness;
//   0x01A38F9C  float dbg_fMaxBrightStartAge;
//   0x01A38FA0  float dbg_fAgeStep;
//   0x01A38FA4  float dbg_fEphemeronDefaultLifetime;
//   0x01A38FA8  float dbg_fEphemeronDefaultVisibleDistance;
//   0x01A38FAC  float dbg_fLinearVelocityThreshold;
//   0x01A38FB0  float dbg_fImpactVolumeConstant;
//   0x01A38FB4  float dbg_fImpulseOffset;
//   0x01E67470  float Sniper2_BulletTrail_Manager::s_afPFXAge[100];
//   0x01E67600  unsigned int Sniper2_BulletTrail_Manager::s_auBulletPFXID[100];
//   0x01E67790  Asura_Spline<Asura_Vector_3> *Sniper2_BulletTrail_Manager::s_axBulletTracerSplines[100];
//   0x01E67928  const float fASURA_PFX_PHYSICS_TIMESLICE;
//   0x01E6792C  const float fONE_OVER_SQRT_2;
//   0x01E67930  const float Deg90;
//   0x01E67934  const float fSNIPER2_KNOWLEDGE_INVALID_TIMER;
//   0x01E67948  const float DegToRadConstant;
//   0x01E67A4C  void *(__cdecl *Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::s_pMemSupplyFuncPtr)();
//   0x01E67A54  void (__cdecl *Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::s_pMemReturnFuncPtr)(void *);

// pdbx: functions the PDB places in Sniper2_RangedWeapon_ClientEffectsHandler.obj whose lines are in other files (or that have none):
//   0x016E1BC0  Asura_CollectionHelper_Serialisation::ReadFromChunkStream<Asura_Collection_Vector<Asura_Vector_3> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:492
//   0x016E1C80  Asura_CollectionHelper_Serialisation::ReadFromChunkStream<Asura_Collection_Vector<float> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:492
//   0x016E1D40  Asura_CollectionHelper_Serialisation::ReadFromChunkStream<Asura_Collection_Vector<unsigned char> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:492
//   0x016E1E00  Asura_CollectionHelper_Serialisation::WriteToChunkStream<Asura_Collection_Vector<Asura_Vector_3> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:506
//   0x016E1EC0  Asura_CollectionHelper_Serialisation::WriteToChunkStream<Asura_Collection_Vector<float> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:506
//   0x016E1F80  Asura_CollectionHelper_Serialisation::WriteToChunkStream<Asura_Collection_Vector<unsigned char> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:506
//   0x018F18D0  `dynamic initializer for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x016E2120  Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:91
//   0x016E2310  Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::~Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:113
//   0x016E1370  Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::AddObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:138
//   0x016E1500  Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::FindObjectByHashID  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:204
//   0x016E1590  Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::Clear  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:246
//   0x016E18B0  Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::GetTableSize  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:260
//   0x016E1AE0  Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::GetRowForHashID  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:265
//   0x016E18F0  Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::GetRow  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:271
//   0x016E1990  Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::ClearRow  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:277
//   0x016E1B30  Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::FreeNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:295
//   0x016E1A40  Asura_HashTable<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::FindNodeByHashID  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:351
//   0x016E1680  Asura_HashTable_It<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::Asura_HashTable_It<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:400
//   0x016E1750  Asura_HashTable_It<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:414
//   0x016E1790  Asura_HashTable_It<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:438
//   0x016E1860  Asura_HashTable_It<Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:459
//   0x018F1680  Asura_Maths::`dynamic initializer for 'Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x018F16D0  Asura_Maths::`dynamic initializer for 'DegToRadConstant''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:167
//   0x016DF380  Asura_Maths::Lerp  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:385
//   0x018F1770  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x016DF770  _mm_asura_hadd3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:74
//   0x016DF660  _mm_asura_loadu3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:99
//   0x016DF560  Asura_Maths::DegToRad  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:44
//   0x016E2040  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x016E20B0  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x016DF5A0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x016E22A0  Asura_Maths::GetCeilLog2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:131
//   0x016DF600  Asura_Maths::ArcCosine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:208
//   0x016E1140  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x018F1720  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x018F17C0  `dynamic initializer for 'fSNIPER2_KNOWLEDGE_INVALID_TIMER''  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:30
//   0x016E1950  Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData::GetHashID  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_rangedweapon_clienteffectshandler.h:159
//   0x016DF520  Sniper2_RangedWeapon_ClientEffectsHandler::Sniper2_RangedWeapon_ClientData::GetScopeGlintMarker  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_rangedweapon_clienteffectshandler.h:162
//   0x016DC120  Sniper2_PFX_Effect_PostCreateFunctor_SetSpline::~Sniper2_PFX_Effect_PostCreateFunctor_SetSpline  (no line entries)
//   0x016DC350  Sniper2_PFX_Effect_PostCreateFunctor_SetSpline::`scalar deleting destructor'  (no line entries)
//   0x016DCC50  Sniper2_RangedWeapon_ClientEffectsHandler::`scalar deleting destructor'  (no line entries)
//   0x016E0480  Sniper2_Ephemeron_Emitter::`scalar deleting destructor'  (no line entries)
//   0x016E11E0  Asura_Animation_BoundsData::Asura_Animation_BoundsData  (no line entries)
//   0x01910610  `dynamic atexit destructor for 'Sniper2_RangedWeapon_ClientEffectsHandler::s_xClientDataTree''  (no line entries)
//   0x01910660  `dynamic atexit destructor for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  (no line entries)
