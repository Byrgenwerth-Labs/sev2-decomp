#include "Actor/Sniper2_Actor_TaggingSystem.h"

#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_HUDPromptHandler.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Actor/Sniper2_Actor_PhysicsObjectHandler.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint.h"
#include "Camera/Asura_Camera.h"
#include "Camera/Asura_Frustum_Planes.h"
#include "Camera/Sniper2_Actor_Camera.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Core/Asura_Classified_List.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Maths.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_DebugOverlay.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Sniper2_Messages.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_Element_Text.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "Inventory/Items/Sniper2_InventoryItem_Weapon.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Core/Asura_LOS.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_Player.h"
#include "Physics/Asura_Physics_Object.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/PFX/Asura_PFX_System.h"

// data: 0x01E68040
static bool dvs_RenderDebugInfo = false;

// data: 0x01A39BE8
unsigned int Sniper2_Actor_Tagging_System::s_uOwnerGuid = 999u;
// data: 0x01A39BEC
unsigned int Sniper2_Actor_Tagging_System::s_uOwnerPuppetGuid = 999u;
// data: 0x01A39BF0
bool Sniper2_Actor_Tagging_System::s_bTaggedAllowHostileEnemies = true;
// data: 0x01E68041
bool Sniper2_Actor_Tagging_System::s_bIsTagging = false;
// data: 0x01E68042
bool Sniper2_Actor_Tagging_System::s_bLookingAtTag = false;
// data: 0x01E68043
bool Sniper2_Actor_Tagging_System::s_bDislayingInfoRow1 = false;
// data: 0x01E68044
Sniper2_Actor_Tagging_System *Sniper2_Actor_Tagging_System::s_pxTaggingSystem = NULL;
// data: 0x01E68048
float Sniper2_Actor_Tagging_System::s_fTagTimer = 0.0f;
// data: 0x01E6804C
float Sniper2_Actor_Tagging_System::s_fMaxTaggingDisplayTime = 0.0f;
// data: 0x01E68050
float Sniper2_Actor_Tagging_System::s_fDecayTime = 0.0f;
// data: 0x01E68054
float Sniper2_Actor_Tagging_System::s_fDecayRate = 0.0f;
// data: 0x01E68058
float Sniper2_Actor_Tagging_System::s_fScaledTaggingTimer = 0.0f;
// data: 0x01E6805C
bool Sniper2_Actor_Tagging_System::s_bDislayingInfoRow2 = false;
// data: 0x01E6805D
bool Sniper2_Actor_Tagging_System::s_bDislayingInfoRow3 = false;
// data: 0x01E6805E
bool Sniper2_Actor_Tagging_System::s_bDislayingInfoRow4 = false;
// data: 0x01E6805F
bool Sniper2_Actor_Tagging_System::s_bDislayingInfoRow5 = false;
// data: 0x01E68060
bool Sniper2_Actor_Tagging_System::s_bDislayingInfoRow6 = false;
// data: 0x01E68064
unsigned int Sniper2_Actor_Tagging_System::s_uInfoDisplayCount = 0u;
// data: 0x01E68068
int Sniper2_Actor_Tagging_System::s_iKillTallyAutoTagThreshold = 0;
// data: 0x01E6806C
float Sniper2_Actor_Tagging_System::s_fTaggedBulletCamLimit = 0.0f;

// data: 0x01E68088
Asura_Hashed_List<Sniper2_Tag> Sniper2_Tag::s_xList(5, false); // dynamic initializer 0x018F39C0
// data: 0x01E6809C
Asura_Hashed_List<Sniper2_Tag_Actor> Sniper2_Tag_Actor::s_xList(5, false); // dynamic initializer 0x018F3A20
// data: 0x01E680B0
Asura_Hashed_List<Sniper2_Tag_Vehicle> Sniper2_Tag_Vehicle::s_xList(5, false); // dynamic initializer 0x018F3A80
// data: 0x01E680C4
Asura_Hashed_List<Sniper2_Tag_Environment> Sniper2_Tag_Environment::s_xList(5, false); // dynamic initializer 0x018F3AE0



















// match: 0x0173D9E0
// Sniper2_Tag::Sniper2_Tag
Sniper2_Tag::Sniper2_Tag()
    : m_eCurrentState(TS_INVALID)
    , m_eRequestedState(TS_INVALID)
    , m_uTagGuid(999u)
    , m_fTagLifeSpan(0.0f)
    , m_fInitTimer(0.0f)
    , m_fDistance(LargeFloat)
    , m_bTaggedByBuddy(false)
    , m_bIsInFrustrum(false)
    , m_xRenderPosition(0.0f, 0.0f, 0.0f)
    , m_uSoundType_NewTag(0u)
    , m_uSoundType_DeadTag(0u)
    , m_uAllegiance(0xB587E586)
    , m_pxIndicator(NULL)
{
    Sniper2_Tag::s_xList.AddToList(this, true);
} // pdbx: the closing brace's line entry is line 144
// match: 0x0173DE90
Sniper2_Tag::Sniper2_Tag(unsigned int uActorGuid, float fLifeSpan)
    : m_eCurrentState(TS_INVALID)
    , m_eRequestedState(TS_INVALID)
    , m_uTagGuid(uActorGuid)
    , m_fTagLifeSpan(fLifeSpan)
    , m_fInitTimer(0.0f)
    , m_fDistance(LargeFloat)
    , m_bTaggedByBuddy(false)
    , m_bIsInFrustrum(false)
    , m_xRenderPosition(0.0f, 0.0f, 0.0f)
    , m_uSoundType_NewTag(0u)
    , m_uSoundType_DeadTag(0u)
    , m_uAllegiance(0xB587E586)
    , m_pxIndicator(NULL)
{
    m_pxIndicator = new Asura_GUIMenu_Element_Image;
    Asura_GUIMenu_Root *pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(TAG_POSITION_INDICATOR, 7u, false, true);
    if (pxRoot != NULL) {
        if (pxRoot->GetType() == 1001) {
            m_pxIndicator->Copy(pxRoot);
        }
    }
    Asura_Blueprint *pxTaggingBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xA3B4CCB5, 0x2E06D1);
    if (pxTaggingBlueprint != NULL) {
        m_uSoundType_NewTag = pxTaggingBlueprint->GetParameterAsHash(0x8A2725CE, 0u);
        m_uSoundType_DeadTag = pxTaggingBlueprint->GetParameterAsHash(0xA8823F62, 0u);
    }
    Sniper2_ClientEntity_PhysicalObject *pxPhysObj = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uTagGuid, true);
    if (pxPhysObj != NULL) {
        pxPhysObj->SetTagged(true);
    }
    RequestState(TS_INIT);
    Sniper2_Tag::s_xList.AddToList(this, true);
} // pdbx: the closing brace's line entry is line 185




// pdbx: overlap: the first line entry of Sniper2_Tag::~Sniper2_Tag is line 188, but line 191 is the first free one
// match: 0x0173E130
// Sniper2_Tag::~Sniper2_Tag
Sniper2_Tag::~Sniper2_Tag()
{
    Sniper2_ClientEntity_PhysicalObject *pxPhysObj;
    if (m_pxIndicator != NULL) {
        delete m_pxIndicator;
        m_pxIndicator = NULL;
    }
    pxPhysObj = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uTagGuid, true);
    if (pxPhysObj != NULL) {
        pxPhysObj->SetTagged(false);
    }
    Sniper2_Tag::s_xList.RemoveFromList(this);
} // pdbx: the closing brace's line entry is line 202

// pdbx: overlap: the first line entry of Sniper2_Tag::Update is line 205, but line 209 is the first free one
// match: 0x0173E240
// Sniper2_Tag::Update
void Sniper2_Tag::Update()
{
    if (m_eCurrentState != m_eRequestedState) {
        OnStateChange();
    }
    switch (m_eCurrentState) {
        case TS_INIT:
            Update_StateInitialise();
            break;
        case TS_ALIVE:
            Update_StateAlive();
            break;
        case TS_DEAD:
            Update_StateDead();
            break;
        default:
            break;
    }
} // pdbx: the closing brace's line entry is line 235











// pdbx: overlap: the first line entry of Sniper2_Tag::Update_Internal is line 238, but line 236 is the first free one
// match: 0x0173E330
// stop: exact bytes and referents; relocation CRC mismatch (local label / RTC table symbol numbering)
void Sniper2_Tag::Update_Internal()
{
    Sniper2_ClientEntity_PhysicalObject *pxPhysObj;
    m_fTagLifeSpan = m_fTagLifeSpan - Asura_Timers::GetGameTimeSlice();
    if (0.0f >= m_fTagLifeSpan) {
        RequestState(TS_INVALID);
        return;
    }
    if (IsDead()) {
        RequestState(TS_DEAD);
        return;
    }
    pxPhysObj = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uTagGuid, true);
    if (pxPhysObj != NULL && Sniper2_Actor_Tagging_System::s_pxTaggingSystem != NULL) {
        if (pxPhysObj->GetControllingPhysicsObject()) {
            const Asura_Bounding_Box &xPhysicsBox = pxPhysObj->GetControllingPhysicsObject()->GetBoundingBox();
            Asura_Vector_3 xExtents = xPhysicsBox.CalculateExtents();
            m_xRenderPosition = xPhysicsBox.CalculateCentre();
            m_xRenderPosition.y = m_xRenderPosition.y - xExtents.y * 0.5f;


            m_bIsInFrustrum = Asura_Camera::IsAABBInFrustum(pxPhysObj->GetControllingPhysicsObject()->GetBoundingBox());
        }

        const Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Actor_Tagging_System::s_uOwnerPuppetGuid);
        if (pxPlayer != NULL) {
            m_fDistance = (pxPlayer->GetCurrentPosition() - pxPhysObj->GetCurrentPosition()).Magnitude();
        }
        return;
    }
    RequestState(TS_INVALID);
} // pdbx: the closing brace's line entry is line 278








// pdbx: overlap: the first line entry of Sniper2_Tag::Update_StateInitialise is line 281, but line 297 is the first free one
// match: 0x0173E6A0
// Sniper2_Tag::Update_StateInitialise
void Sniper2_Tag::Update_StateInitialise()
{
    Update_Internal();
    m_fInitTimer = m_fInitTimer - Asura_Timers::GetGameTimeSlice();
    if (0.0f >= m_fInitTimer) {
        RequestState(TS_ALIVE);
    }
} // pdbx: the closing brace's line entry is line 289
// pdbx: overlap: the first line entry of Sniper2_Tag::RenderLocation is line 292, but line 308 is the first free one
// match: 0x0173E750
// Sniper2_Tag::RenderLocation
void Sniper2_Tag::RenderLocation()
{
    switch (m_eCurrentState) {
        case TS_INIT:
            RenderLocation_StateInitialise();
            break;
        case TS_ALIVE:
            RenderLocation_StateAlive();
            break;
        case TS_DEAD:
            RenderLocation_StateDead();
            break;
        default:
            break;
    }
} // pdbx: the closing brace's line entry is line 317









// pdbx: overlap: the first line entry of Sniper2_Tag::RenderLocation_Internal is line 320, but line 326 is the first free one

// match: 0x0173E820
// Sniper2_Tag::RenderLocation_Internal
void Sniper2_Tag::RenderLocation_Internal() {
    if (Sniper2_Actor_Tagging_System::s_pxTaggingSystem != NULL) {
        const Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Actor_Tagging_System::s_uOwnerPuppetGuid);
        if (pxPlayer != NULL) {
            float fMaxIndicatorHeight = Sniper2_Actor_Tagging_System::s_pxTaggingSystem->m_fIndicatorOffset;
            Asura_Vector_3 xMarkerPosition(m_xRenderPosition);
            Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xMarkerPosition);
            xMarkerPosition.y = xMarkerPosition.y - (float)Asura_Viewport::GetHeight() * fMaxIndicatorHeight;
            if (!m_bIsInFrustrum) {
                STORED_WIDGETS uArrowLookUp = GetGUIMenuOffScreenArrowID();
                Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(uArrowLookUp, 7u, false, true);
                if (pxRootObject != NULL) {
                    if (pxRootObject->GetType() == 1001) {
                        Asura_Bounding_Rectangle xRenderBounds;
                        const Asura_GUIMenu_Root *pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(TAG_INDICATOR_CUSTOM, 7u, false, true);
                        if (pxRoot != NULL) {
                            xRenderBounds = pxRoot->GetScaledWorldBounds();
                        }
                        Asura_GUIMenu_Element_Image *pxArrowImage = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);
                        float fHalfViewportWidth = xRenderBounds.GetWidth() * 0.5f;
                        float fHalfViewportHeight = xRenderBounds.GetHeight() * 0.5f;
                        Asura_Vector_2 xScreenCentre = xRenderBounds.GetTopLeft() + xRenderBounds.GetDimension() * 0.5f;
                        xMarkerPosition.x = xMarkerPosition.x - xScreenCentre.x;
                        xMarkerPosition.y = xMarkerPosition.y - xScreenCentre.y;
                        float fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(0.0f, -1.0f), Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y));
                        Sniper2_Maths::ProjectToScreenEdge(xMarkerPosition, fRotation);
                        xMarkerPosition.x = Asura_Maths::ClampToRange<float>(xMarkerPosition.x, -fHalfViewportWidth + pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f, fHalfViewportWidth - pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f);
                        xMarkerPosition.y = Asura_Maths::ClampToRange<float>(xMarkerPosition.y, -fHalfViewportHeight + pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f, fHalfViewportHeight - pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f);
                        fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(-(xScreenCentre.x * 0.5f), -1.0f), Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y));
                        pxArrowImage->SetRotation(-fRotation);
                        xMarkerPosition.x = xMarkerPosition.x + xScreenCentre.x;
                        xMarkerPosition.y = xMarkerPosition.y + xScreenCentre.y;
                        xMarkerPosition.x = xMarkerPosition.x - pxArrowImage->GetScaledWorldBounds().GetWidth() * 0.5f;
                        xMarkerPosition.y = xMarkerPosition.y - pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f;

                        pxArrowImage->Reposition(xMarkerPosition.x, xMarkerPosition.y);
                        pxArrowImage->Render(2u, pxArrowImage->GetScaledWorldBounds());
                    }
                }
                return;
            }
            if (m_pxIndicator != NULL) {


                xMarkerPosition.x = xMarkerPosition.x - m_pxIndicator->GetScaledWorldBounds().GetWidth() * 0.5f;
                xMarkerPosition.y = xMarkerPosition.y - m_pxIndicator->GetScaledWorldBounds().GetHeight() * 0.5f;

                m_pxIndicator->Reposition(xMarkerPosition.x, xMarkerPosition.y);
                m_pxIndicator->Render(2u, m_pxIndicator->GetScaledWorldBounds());



            }
        }
    }
} // pdbx: the closing brace's line entry is line 399






















// pdbx: overlap: the first line entry of Sniper2_Tag::RenderLocation_StateInitialise is line 402, but line 401 is the first free one
// match: 0x0173F0B0
// Sniper2_Tag::RenderLocation_StateInitialise
void Sniper2_Tag::RenderLocation_StateInitialise()
{
    RenderLocation_Internal();
    Asura_Vector_3 xMarkerPosition(m_xRenderPosition);
    Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xMarkerPosition);
    float fMaxIndicatorHeight = Sniper2_Actor_Tagging_System::s_pxTaggingSystem->m_fIndicatorOffset;
    xMarkerPosition.y = xMarkerPosition.y - (float)Asura_Viewport::GetHeight() * fMaxIndicatorHeight;
    Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(GetGUIMenuWidgetBackgroundID(), 7u, false, true);
    if (pxRootObject != NULL) {

        xMarkerPosition.x = xMarkerPosition.x - pxRootObject->GetScaledWorldBounds().GetWidth() * 0.5f;
        xMarkerPosition.y = xMarkerPosition.y - pxRootObject->GetScaledWorldBounds().GetHeight() * 0.5f;

        pxRootObject->Reposition(xMarkerPosition.x, xMarkerPosition.y);
        pxRootObject->Render(0u);
    }
}




// pdbx: overlap: the first line entry of Sniper2_Tag::PlayNewTagSoundEvent is line 426, but line 423 is the first free one
// match: 0x0173F290
// Sniper2_Tag::PlayNewTagSoundEvent
void Sniper2_Tag::PlayNewTagSoundEvent()
{
    const Asura_Sound_Event *pxEvent;
    pxEvent = Asura_Sound_Event_Storage::FindEvent(m_uSoundType_NewTag);
    if (pxEvent != NULL) {
        Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
    }
}
// pdbx: overlap: the first line entry of Sniper2_Tag::PlayDeadTagSoundEvent is line 437, but line 434 is the first free one
// match: 0x0173F320
// Sniper2_Tag::PlayDeadTagSoundEvent
void Sniper2_Tag::PlayDeadTagSoundEvent()
{
    const Asura_Sound_Event *pxEvent;
    pxEvent = Asura_Sound_Event_Storage::FindEvent(m_uSoundType_DeadTag);
    if (pxEvent != NULL) {
        Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
    }
}
// pdbx: overlap: the first line entry of Sniper2_Tag::RequestState is line 448, but line 445 is the first free one
// match: 0x0173F3B0
// Sniper2_Tag::RequestState
void Sniper2_Tag::RequestState(const Sniper2_Tag::Sniper2_Tag_State &eRequestedState)
{
    if (m_eCurrentState != eRequestedState) {
        m_eRequestedState = eRequestedState;
    }
} // pdbx: the closing brace's line entry is line 453
// pdbx: overlap: the first line entry of Sniper2_Tag::IsFriendly is line 456, but line 454 is the first free one
// match: 0x0173F410
// Sniper2_Tag::IsFriendly
bool Sniper2_Tag::IsFriendly() const
{
    return (m_uAllegiance == 0xABAAAD87 || m_uAllegiance == 0x6DEE1DC7);
} // pdbx: the closing brace's line entry is line 458
// pdbx: overlap: the first line entry of Sniper2_Tag::GetUseTagBulletCam is line 461, but line 464 is the first free one
// match: 0x0173F490
// Sniper2_Tag::GetUseTagBulletCam
bool Sniper2_Tag::GetUseTagBulletCam() const
{
    float fTimeAlive;
    fTimeAlive = Sniper2_Actor_Tagging_System::GetTagInitialLifeSpan() - m_fTagLifeSpan;
    return (fTimeAlive <= Sniper2_Actor_Tagging_System::GetTaggedBulletCamLimit());
} // pdbx: the closing brace's line entry is line 464
// pdbx: overlap: the first line entry of Sniper2_Tag::OnStateChange is line 467, but line 479 is the first free one
// match: 0x0173F5D0
// Sniper2_Tag::OnStateChange
void Sniper2_Tag::OnStateChange()
{
    switch (m_eCurrentState) {
        case TS_INIT:
            ExitStateInitialise();
            break;
        case TS_ALIVE:
            ExitStateAlive();
            break;
        case TS_DEAD:
            ExitStateDead();
            break;
        default:
            break;
    }
    switch (m_eRequestedState) {
        case TS_INIT:
            EnterStateInitialise();
            break;
        case TS_ALIVE:
            EnterStateAlive();
            break;
        case TS_DEAD:
            EnterStateDead();
            break;
        default:
            break;
    }
    m_eCurrentState = m_eRequestedState;
} // pdbx: the closing brace's line entry is line 522



















// pdbx: overlap: the first line entry of Sniper2_Tag::EnterStateInitialise is line 525, but line 526 is the first free one
// match: 0x0173F740
// Sniper2_Tag::EnterStateInitialise
void Sniper2_Tag::EnterStateInitialise()
{
    PlayNewTagSoundEvent();
    if (m_pxIndicator->GetAnimatorCount() > 0u) {
        for (unsigned int u = 0u; u < m_pxIndicator->GetAnimatorCount(); u++) {
            m_pxIndicator->GetAnimator(u)->Start();
        }
        m_fInitTimer = m_pxIndicator->GetAnimatorBySequenceHash(0x50B0BC5F) ? m_pxIndicator->GetAnimatorBySequenceHash(0x50B0BC5F)->GetDuration() : 1.0f;
        m_pxIndicator->ProcessTriggerEvent(Asura_GUIMenu_Trigger::EXIT_HIDE, true);
    }
    Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(GetGUIMenuWidgetBackgroundID(), 7u, false, true);
    if (pxRootObject != NULL) {
        if (pxRootObject->GetAnimatorCount() > 0u) {
            for (unsigned int u = 0u; u < pxRootObject->GetAnimatorCount(); u++) {
                pxRootObject->GetAnimator(0u)->Start();
            }
            pxRootObject->ProcessTriggerEvent(Asura_GUIMenu_Trigger::EXIT_HIDE, true);
        }
    }
} // pdbx: the closing brace's line entry is line 555










// pdbx: overlap: the first line entry of Sniper2_Tag::ExitStateInitialise is line 558, but line 556 is the first free one
// match: 0x0173F940
// Sniper2_Tag::ExitStateInitialise
void Sniper2_Tag::ExitStateInitialise()
{
    if (m_pxIndicator->GetAnimatorCount() > 0u) {
        for (unsigned int u = 0u; u < m_pxIndicator->GetAnimatorCount(); u++) {
            m_pxIndicator->GetAnimator(u)->Finish();
        }
    }
} // pdbx: the closing brace's line entry is line 567

// pdbx: overlap: the first line entry of Sniper2_Tag::EnterStateDead is line 570, but line 569 is the first free one
// match: 0x0173F9F0
// Sniper2_Tag::EnterStateDead
void Sniper2_Tag::EnterStateDead()
{
    PlayDeadTagSoundEvent();
    if (m_pxIndicator->GetAnimatorCount() > 0u) {
        for (unsigned int u = 0u; u < m_pxIndicator->GetAnimatorCount(); u++) {
            m_pxIndicator->GetAnimator(u)->Start();
        }
        m_fTagLifeSpan = m_pxIndicator->GetAnimatorBySequenceHash(0xBF32F148)->GetDuration();
        m_pxIndicator->ProcessTriggerEvent(Asura_GUIMenu_Trigger::ENTER_HIDE, true);

        return;
    }
    m_fTagLifeSpan = 1.0f;

}









// match: 0x0173FB10
// Sniper2_Tag_Actor::Sniper2_Tag_Actor
Sniper2_Tag_Actor::Sniper2_Tag_Actor(unsigned int uActorGuid, float fLifeSpan)
    : Sniper2_Tag(uActorGuid, fLifeSpan)
{
    Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(uActorGuid);
    if (pxActor != NULL) {
        const Asura_Blueprint *pxActorBp = pxActor->GetBlueprint();

        ASURA_ASSERT(pxActorBp, "There is no BP for the actor being tagged");
        if (pxActorBp != NULL) {
            SetAllegiance(pxActorBp->GetParameterAsHash(0x843F8D15, 0u));
        }
        if (IsFriendly()) {
            Asura_GUIMenu_Root *pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(TAG_POSITION_INDICATOR_FRIENDLY, 7u, false, true);
            if (pxRoot != NULL) {
                if (pxRoot->GetType() == 1001) {
                    m_pxIndicator->Copy(pxRoot);
                }
            }
        }
    }
    Sniper2_Tag_Actor::s_xList.AddToList(this, true);
} // pdbx: the closing brace's line entry is line 621



// pdbx: overlap: the first line entry of Sniper2_Tag_Actor::Update_Internal is line 624, but line 624 is the first free one
// match: 0x0173FEE0
// Sniper2_Tag_Actor::Update_Internal
void Sniper2_Tag_Actor::Update_Internal()
{
    const Sniper2_ClientEntity_Actor *pxActor;
    Sniper2_Tag::Update_Internal();
    if (!IsDead()) {
        pxActor = Sniper2_ClientEntity_Actor::FindEntity(m_uTagGuid);
        if (pxActor != NULL) {
            pxActor->GetEyesPosition(m_xRenderPosition, true);
        }
    }
} // pdbx: the closing brace's line entry is line 636

// pdbx: overlap: the first line entry of Sniper2_Tag_Actor::IsDead is line 639, but line 638 is the first free one
// match: 0x0173FF90
// Sniper2_Tag_Actor::IsDead
bool Sniper2_Tag_Actor::IsDead()
{
    // pdbx: partial lift (7 of 38 instructions unrecognised)
    Sniper2_ClientEntity_Actor *pxActor;
    if (m_eCurrentState == Sniper2_Tag::TS_DEAD) {
        return true;
    }
    pxActor = Sniper2_ClientEntity_Actor::FindEntity(m_uTagGuid);
    if (pxActor != NULL) {
        if (pxActor->IsDead() || pxActor->IsIncapacitated()) {
            return true;
        }
        return false;
    }
    return false;
} // pdbx: the closing brace's line entry is line 654
// pdbx: overlap: the first line entry of Sniper2_Tag_Actor::RenderInfo is line 657, but line 664 is the first free one
// match: 0x01740060
// stop: exact bytes and referents; relocation CRC mismatch (switch table local label numbering)
void Sniper2_Tag_Actor::RenderInfo(int iRowID)
{
    const Sniper2_ClientEntity_Actor *pxActor;
    pxActor = Sniper2_ClientEntity_Actor::FindEntity(m_uTagGuid);
    if (pxActor != NULL && m_eCurrentState < Sniper2_Tag::TS_DEAD) {
        switch (iRowID) {
            case 0: {
                const Asura_Blueprint *pxAllegianceBP = Asura_Blueprint_System::GetBlueprintByHashID(0x3B215FE, m_uAllegiance);
                if (pxAllegianceBP != NULL) {
                    unsigned int uTextHash = pxAllegianceBP->GetParameterAsHash(0xFE55DE7B, 0u);
                    if (Asura_HashedLocalisedText::IsValidString(0x33155F, uTextHash)) {
                        Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(0x33155F, uTextHash));
                        break;
                    }
                }
                Asura_CommandConsole::Printf(L" ");
                break;
            }
            case 1: {
                const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = pxActor->GetCurrentWeapon();
                if (pxWeapon != NULL) {
                    if (pxWeapon->GetItemName()) {
                        Asura_CommandConsole::Printf(pxWeapon->GetItemName());
                    }
                }
                break;
            }
            case 2: {
                const Asura_Blueprint *pxActorBP = pxActor->GetBlueprint();
                if (pxActorBP != NULL) {
                    unsigned int uTextStringHash = pxActorBP->GetParameterAsHash(0xE3B7E176, 0u);
                    if (Asura_HashedLocalisedText::IsValidString(0x33155F, uTextStringHash)) {
                        Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(0x33155F, uTextStringHash));
                    }
                }
                break;
            }
            case 3: {
                unsigned int uAlertTextHash = 0u;
                switch (pxActor->GetCurrentAlertState()) {
                    case 0:
                        uAlertTextHash = 0xDEC8EABA;
                        break;
                    case 1:
                        uAlertTextHash = 0x896572EA;
                        break;
                    case 2:
                        uAlertTextHash = 0x3A07CDAF;
                        break;
                    case 3:
                        uAlertTextHash = 0xC5CE5391;
                        break;
                    default:
                        break;
                }
                if (Asura_HashedLocalisedText::IsValidString(0x33155F, uAlertTextHash)) {
                    Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(0x33155F, uAlertTextHash));
                }
                break;
            }
            case 4: {
                float fNewDistance = m_fDistance;
                fNewDistance = Sniper2_InventoryWeapon_RangedWeapon::GetFakeRange(fNewDistance);
                if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0xACF89D2)) {
                    Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(0x33155F, 0xACF89D2), fNewDistance);
                }
                break;
            }
            default:
                break;
        }
    }
} // pdbx: the closing brace's line entry is line 775
















































// match: 0x017403F0
// stop: exact bytes and referents; relocation CRC mismatch (switch table / assert local label numbering)
Sniper2_Tag_Vehicle::Sniper2_Tag_Vehicle(unsigned int uActorGuid, float fLifeSpan)
    : Sniper2_Tag(uActorGuid, fLifeSpan)
    , m_xInfoDisplayList(static_cast<Asura_CollectionHelper_Allocation *>(NULL))
{
    Sniper2_ClientEntity_Vehicle *pxVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(uActorGuid);
    if (pxVehicle != NULL) {
        const Asura_Blueprint *pxVehicleBp = pxVehicle->GetBlueprint();

        ASURA_ASSERT(pxVehicleBp, "There is no BP for the vehicle being tagged");
        if (pxVehicleBp != NULL) {
            SetAllegiance(pxVehicleBp->GetParameterAsHash(0x843F8D15, 0u));
        }
        STORED_WIDGETS uWidget = IsFriendly() ? TAG_POSITION_INDICATOR_FRIENDLY : TAG_POSITION_INDICATOR_VEHICLE;
        Asura_GUIMenu_Root *pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(uWidget, 7u, false, true);
        if (pxRoot != NULL) {
            if (pxRoot->GetType() == 1001) {
                m_pxIndicator->Copy(pxRoot);
            }
        }
        switch (pxVehicle->GetClassification()) {
            case SNIPER2_ENTITYCLASS_TANK:
                m_xInfoDisplayList.Reserve(6u);
                m_xInfoDisplayList.PushBack(VI_ALLEGIANCE);
                m_xInfoDisplayList.PushBack(VI_OCCUPANTS);
                m_xInfoDisplayList.PushBack(VI_PRI_WEAPON);
                m_xInfoDisplayList.PushBack(VI_SEC_WEAPON);
                m_xInfoDisplayList.PushBack(VI_STATE);
                m_xInfoDisplayList.PushBack(VI_DISTANCE);
                break;
            case SNIPER2_ENTITYCLASS_TRUCK:
                m_xInfoDisplayList.Reserve(3u);
                m_xInfoDisplayList.PushBack(VI_ALLEGIANCE);
                m_xInfoDisplayList.PushBack(VI_OCCUPANTS);
                m_xInfoDisplayList.PushBack(VI_DISTANCE);
                break;
            case SNIPER2_ENTITYCLASS_PASSENGERCAR:
                m_xInfoDisplayList.Reserve(3u);
                m_xInfoDisplayList.PushBack(VI_ALLEGIANCE);
                m_xInfoDisplayList.PushBack(VI_OCCUPANTS);
                m_xInfoDisplayList.PushBack(VI_DISTANCE);
                break;
            case SNIPER2_ENTITYCLASS_ARMOUREDCAR:
                m_xInfoDisplayList.Reserve(5u);
                m_xInfoDisplayList.PushBack(VI_ALLEGIANCE);
                m_xInfoDisplayList.PushBack(VI_OCCUPANTS);
                m_xInfoDisplayList.PushBack(VI_PRI_WEAPON);
                m_xInfoDisplayList.PushBack(VI_STATE);
                m_xInfoDisplayList.PushBack(VI_DISTANCE);
                break;
            default:
                break;
        }
    }




    Sniper2_Tag_Vehicle::s_xList.AddToList(this, true);
}










// pdbx: overlap: the first line entry of Sniper2_Tag_Vehicle::IsDead is line 853, but line 850 is the first free one
// match: 0x01740AB0
// Sniper2_Tag_Vehicle::IsDead
bool Sniper2_Tag_Vehicle::IsDead()
{
    const Sniper2_ClientEntity_Vehicle *pxVehicle;
    pxVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(m_uTagGuid);
    if (pxVehicle != NULL) {
        return pxVehicle->IsVehicleDestroyed();
    }
    return true;
} // pdbx: the closing brace's line entry is line 861
// pdbx: overlap: the first line entry of Sniper2_Tag_Vehicle::RenderInfo is line 864, but line 862 is the first free one
// match: 0x01740B30
// Sniper2_Tag_Vehicle::RenderInfo
void Sniper2_Tag_Vehicle::RenderInfo(int iRowID)
{
    if (iRowID >= static_cast<int>(m_xInfoDisplayList.GetSize()) || m_eCurrentState >= Sniper2_Tag::TS_DEAD) {
        return;
    }
    Sniper2_Tag_Vehicle::Vehicle_Info eInfoToDisplay = m_xInfoDisplayList[iRowID];
    const Sniper2_ClientEntity_Vehicle *pxVehicle = Sniper2_ClientEntity_Vehicle::FindEntity(m_uTagGuid);
    if (pxVehicle != NULL) {
            switch (eInfoToDisplay) {
                case VI_ALLEGIANCE: {
                    const Asura_Blueprint *pxAllegianceBP = Asura_Blueprint_System::GetBlueprintByHashID(0x3B215FE, m_uAllegiance);
                    if (pxAllegianceBP != NULL) {
                        unsigned int uTextHash = pxAllegianceBP->GetParameterAsHash(0xFE55DE7B, 0u);
                        if (Asura_HashedLocalisedText::IsValidString(0x33155F, uTextHash)) {
                            Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(0x33155F, uTextHash));
                            break;
                        }
                    }
                    Asura_CommandConsole::Printf(L" ");
                    break;
                }
                case VI_OCCUPANTS: {
                    Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(0x33155F, 0xF2EA3019), pxVehicle->GetNumberOfPassengers());
                    break;
                }
                case VI_PRI_WEAPON: {
                    const Asura_Blueprint *pxVehicleBp = pxVehicle->GetBlueprint();
                    if (pxVehicleBp != NULL) {
                        const unsigned int uWeaponHash = pxVehicleBp->GetParameterAsHash(0xE8B0EDFC, 0u);
                        const Asura_Blueprint *pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, uWeaponHash);
                        if (pxWeaponBP != NULL) {
                            const unsigned int uNameHash = pxWeaponBP->GetParameterAsHash(0x7D3E1FD, 0u);
                            if (Asura_HashedLocalisedText::IsValidString(0x9372777F, uNameHash)) {
                                Asura_CommandConsole::PrintRaw(Asura_HashedLocalisedText::GetString(0x9372777F, uNameHash));
                            }
                        }
                    }
                    break;
                }
                case VI_SEC_WEAPON: {
                    const Asura_Blueprint *pxVehicleBp = pxVehicle->GetBlueprint();
                    if (pxVehicleBp != NULL) {
                        const unsigned int uWeaponHash = pxVehicleBp->GetParameterAsHash(0x38C3B11, 0u);
                        const Asura_Blueprint *pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, uWeaponHash);
                        if (pxWeaponBP != NULL) {
                            const unsigned int uNameHash = pxWeaponBP->GetParameterAsHash(0x7D3E1FD, 0u);
                            if (Asura_HashedLocalisedText::IsValidString(0x9372777F, uNameHash)) {
                                Asura_CommandConsole::PrintRaw(Asura_HashedLocalisedText::GetString(0x9372777F, uNameHash));
                            }
                        }
                    }
                    break;
                }
                case VI_STATE: {
                    unsigned int uAlertTextHash = 0u;
                    switch (pxVehicle->GetCurrentAlertState()) {
                        case 0:
                            uAlertTextHash = 0xDEC8EABA;
                            break;
                        case 1:
                            uAlertTextHash = 0x896572EA;
                            break;
                        case 2:
                            uAlertTextHash = 0x3A07CDAF;
                            break;
                        case 3:
                            uAlertTextHash = 0xC5CE5391;
                            break;
                        default:
                            break;
                    }
                    if (Asura_HashedLocalisedText::IsValidString(0x33155F, uAlertTextHash)) {
                        Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(0x33155F, uAlertTextHash));
                    }
                    break;
                }
                case VI_DISTANCE: {
                    float fNewDistance = m_fDistance;
                    fNewDistance = Sniper2_InventoryWeapon_RangedWeapon::GetFakeRange(fNewDistance);
                    if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0xACF89D2)) {
                        Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(0x33155F, 0xACF89D2), fNewDistance);
                    }
                    break;
                }
                default:
                    break;
            }
        }
} // pdbx: the closing brace's line entry is line 1008


























































// match: 0x01741020
// stop: exact bytes and referents; relocation CRC mismatch (assert ucIgnore block numbering)
Sniper2_Tag_Environment::Sniper2_Tag_Environment(unsigned int uActorGuid, float fLifeSpan, Asura_Vector_3 xPosition, Asura_Vector_3 xOrientation)
    : Sniper2_Tag(uActorGuid, fLifeSpan)
    , m_uPFXID(0u)
{
    Asura_GUIMenu_Root *pxRoot;
    Asura_Blueprint *pxTaggingBlueprint;
    unsigned int uPFXHASH;
    m_xRenderPosition = xPosition;
    pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(LOOKAT_ARROW, 7u, false, true);
    if (pxRoot != NULL) {
        if (pxRoot->GetType() == 1001) {
            m_pxIndicator->Copy(pxRoot);
        }
    }
    pxTaggingBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xA3B4CCB5, 0x2E06D1);
    if (pxTaggingBlueprint != NULL) {
        uPFXHASH = 0u;
        if (uActorGuid == 501u) {
            uPFXHASH = pxTaggingBlueprint->GetParameterAsHash(0x801009E9, 0u);
        } else {
            if (uActorGuid == 502u) {
                uPFXHASH = pxTaggingBlueprint->GetParameterAsHash(0xCD56552E, 0u);

            } else {


                ASURA_ASSERT(0, "Creating an environment tag with an invalid guid");
            }
        }
        if (uPFXHASH != 0u) {

            m_uPFXID = Asura_PFX_Effect::Create(m_xRenderPosition, xOrientation, uPFXHASH, NULL, 15, 999u, NULL);
        }
    }

    Sniper2_Tag_Environment::s_xList.AddToList(this, true);
}
// pdbx: overlap: the first line entry of Sniper2_Tag_Environment::~Sniper2_Tag_Environment is line 1052, but line 1049 is the first free one
// match: 0x017414E0
// Sniper2_Tag_Environment::~Sniper2_Tag_Environment
Sniper2_Tag_Environment::~Sniper2_Tag_Environment()
{
    if (Asura_PFX_System::DoesEffectExist(m_uPFXID)) {
        Asura_PFX_System::StopEffect(m_uPFXID, false);
        Asura_PFX_System::DestroyEffect(m_uPFXID);
    }
    Sniper2_Tag_Environment::s_xList.RemoveFromList(this);
}
// pdbx: overlap: the first line entry of Sniper2_Tag_Environment::Update_Internal is line 1063, but line 1060 is the first free one
// match: 0x01741590
// Sniper2_Tag_Environment::Update_Internal
void Sniper2_Tag_Environment::Update_Internal()
{
    if (m_eCurrentState != m_eRequestedState) {
        OnStateChange();
    }
    if (!Asura_PFX_System::DoesEffectExist(m_uPFXID)) {

        RequestState(TS_INVALID);
    }

    Asura_Vector_3 xMarkerPosition(m_xRenderPosition);
    Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xMarkerPosition);

    Asura_Bounding_Rectangle xViewport(0.0f, 0.0f, (float)Asura_Viewport::GetWidth(), (float)Asura_Viewport::GetHeight());

    m_bIsInFrustrum = xViewport.Contains(Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y)) && xMarkerPosition.z > 0.0f;
} // pdbx: the closing brace's line entry is line 1080
// pdbx: overlap: the first line entry of Sniper2_Tag_Environment::RenderLocation_Internal is line 1083, but line 1083 is the first free one
// match: 0x01741760
// stop: exact bytes and referents; relocation CRC mismatch (RTC table local label numbering)
void Sniper2_Tag_Environment::RenderLocation_Internal()
{
    Asura_Vector_3 xMarkerPosition(m_xRenderPosition);
    Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xMarkerPosition);
    if (!m_bIsInFrustrum && m_pxIndicator != NULL) {
        Asura_Bounding_Rectangle xRenderBounds;
        const Asura_GUIMenu_Root *pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(TAG_INDICATOR_CUSTOM, 7u, false, true);
        if (pxRoot != NULL) {
            xRenderBounds = pxRoot->GetScaledWorldBounds();
        }
        float fHalfViewportWidth = xRenderBounds.GetWidth() * 0.5f;
        float fHalfViewportHeight = xRenderBounds.GetHeight() * 0.5f;
        Asura_Vector_2 xScreenCentre = xRenderBounds.GetTopLeft() + xRenderBounds.GetDimension() * 0.5f;
        xMarkerPosition.x = xMarkerPosition.x - xScreenCentre.x;
        xMarkerPosition.y = xMarkerPosition.y - xScreenCentre.y;
        float fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(0.0f, -1.0f), Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y));

        Sniper2_Maths::ProjectToScreenEdge(xMarkerPosition, fRotation);


        xMarkerPosition.x = Asura_Maths::ClampToRange<float>(xMarkerPosition.x, -fHalfViewportWidth + m_pxIndicator->GetScaledWorldBounds().GetHeight() * 0.5f, fHalfViewportWidth - m_pxIndicator->GetScaledWorldBounds().GetHeight() * 0.5f);
        xMarkerPosition.y = Asura_Maths::ClampToRange<float>(xMarkerPosition.y, -fHalfViewportHeight + m_pxIndicator->GetScaledWorldBounds().GetHeight() * 0.5f, fHalfViewportHeight - m_pxIndicator->GetScaledWorldBounds().GetHeight() * 0.5f);

        fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(-(xScreenCentre.x * 0.5f), -1.0f), Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y));
        m_pxIndicator->SetRotation(-fRotation);


        xMarkerPosition.x = xMarkerPosition.x + xScreenCentre.x;
        xMarkerPosition.y = xMarkerPosition.y + xScreenCentre.y;


        xMarkerPosition.x = xMarkerPosition.x - m_pxIndicator->GetScaledWorldBounds().GetWidth() * 0.5f;
        xMarkerPosition.y = xMarkerPosition.y - m_pxIndicator->GetScaledWorldBounds().GetHeight() * 0.5f;

        m_pxIndicator->Reposition(xMarkerPosition.x, xMarkerPosition.y);
        m_pxIndicator->Render(0u, m_pxIndicator->GetScaledWorldBounds());

    }
}































// match: 0x01741D00
// Sniper2_Actor_Tagging_System::Sniper2_Actor_Tagging_System
Sniper2_Actor_Tagging_System::Sniper2_Actor_Tagging_System()
    : m_xPotentialTagRenderPosition(0.0f, 0.0f, 0.0f), m_eCurrentInputState(TIS_ENVIRONMENTAL_TAGS), m_pxTaggingBlueprint(NULL)
{
    m_fOriginalHeight = 0.0f;
    m_fOriginalWidth = 0.0f;
    m_fTageLifeSpan = 0.0f;
    m_fTagDeathTimer = 0.0f;
    m_fClosestDistance = LargeFloat;
    m_fCurrentDistance = LargeFloat;
    m_fTaggingSpeed = 0.0f;
    m_fIndicatorOffset = 0.0f;
    m_iDataCounter = 5;
    m_uMaximum_Tags = 0u;
    m_bCanBeginTag = false;
    m_bTagHeld = false;
    m_bLookAtHeld = false;
    m_bLOSToHead = false;
    m_pxTaggingBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xA3B4CCB5, 0x2E06D1);
    Sniper2_Actor_Tagging_System::s_pxTaggingSystem = this;
    InitialiseFromBlueprint();
} // pdbx: the closing brace's line entry is line 1162
// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::Sniper2_Actor_Tagging_System is line 1179, but line 1176 is the first free one
// match: 0x01741E90
// Sniper2_Actor_Tagging_System::Sniper2_Actor_Tagging_System
Sniper2_Actor_Tagging_System::Sniper2_Actor_Tagging_System(unsigned int uOwnerGuid)
    : m_xPotentialTagRenderPosition(0.0f, 0.0f, 0.0f), m_eCurrentInputState(TIS_ENVIRONMENTAL_TAGS), m_pxTaggingBlueprint(NULL)
{
    m_fTageLifeSpan = 0.0f;
    m_fTagDeathTimer = 0.0f;
    m_fClosestDistance = LargeFloat;
    m_fCurrentDistance = LargeFloat;
    m_fTaggingSpeed = 0.0f;
    m_fIndicatorOffset = 0.0f;
    m_iDataCounter = 5;
    m_uMaximum_Tags = 0u;
    m_bCanBeginTag = false;
    m_bTagHeld = false;
    m_bLookAtHeld = false;
    m_bLOSToHead = false;
    Sniper2_Actor_Tagging_System::s_uOwnerGuid = uOwnerGuid;
    m_pxTaggingBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xA3B4CCB5, 0x2E06D1);
    Sniper2_Actor_Tagging_System::s_pxTaggingSystem = this;
    InitialiseFromBlueprint();
} // pdbx: the closing brace's line entry is line 1184
// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::~Sniper2_Actor_Tagging_System is line 1187, but line 1199 is the first free one
// match: 0x01742010
// Sniper2_Actor_Tagging_System::~Sniper2_Actor_Tagging_System
Sniper2_Actor_Tagging_System::~Sniper2_Actor_Tagging_System()
{
    Reset();
    m_pxTaggingBlueprint = NULL;
    Sniper2_Actor_Tagging_System::s_pxTaggingSystem = NULL;
} // pdbx: the closing brace's line entry is line 1192
// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::Reset is line 1195, but line 1208 is the first free one
// match: 0x01742080
// Sniper2_Actor_Tagging_System::Reset
void Sniper2_Actor_Tagging_System::Reset()
{
    m_uCurrentTag = 999u;
    Asura_Collection_Vector<unsigned int> xTagsToRemove(Sniper2_Tag::GetList().GetNumEntries(), NULL);
    Asura_Hashed_List_It<Sniper2_Tag> xListItr(&Sniper2_Tag::GetList(), true);
    for (; !xListItr.Done(); xListItr.Next()) {
        const Sniper2_Tag *pxTag = xListItr.GetCurrent();
        Sniper2_ClientEntity_PhysicalObject *pxPhysObj = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxTag->GetGuid(), true);
        if (pxPhysObj != NULL) {
            pxPhysObj->SetTagged(false);
        }
        xTagsToRemove.PushBack(pxTag->GetGuid());
    }
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIter = xTagsToRemove.BeginIteration();
    while (!xIter.IsDone()) {
        unsigned int &uTagGuid = xIter.GetData();
        xIter.Next();
        const Sniper2_Tag *pxTag = Sniper2_Tag::FindEntity(uTagGuid);
        if (pxTag != NULL) {
            delete pxTag;
            pxTag = NULL;
        }
    }
    xTagsToRemove.Clear(); m_bTagHeld = false;
    s_bDislayingInfoRow1 = false; s_bDislayingInfoRow2 = false; s_bDislayingInfoRow3 = false;
    s_bDislayingInfoRow4 = false; s_bDislayingInfoRow5 = false; s_bDislayingInfoRow6 = false;
    s_uInfoDisplayCount = 0u; s_bTaggedAllowHostileEnemies = true;
}

// match: 0x01742330
Sniper2_Actor_Tagging_System *Sniper2_Actor_Tagging_System::Create(unsigned int uOwnerGuid)
{
    ASURA_ASSERT(!s_pxTaggingSystem, "Already instantiated an instance of the tagging system");
    if (Sniper2_Actor_Tagging_System::s_pxTaggingSystem == NULL) {

        return new Sniper2_Actor_Tagging_System(uOwnerGuid);
    }
    return NULL;
}

// match: 0x01742450
void Sniper2_Actor_Tagging_System::InitialiseFromBlueprint()
{
    ASURA_ASSERT(m_pxTaggingBlueprint, "Should have the tagging BP by now.");
    if (m_pxTaggingBlueprint != NULL) {
        Sniper2_Actor_Tagging_System::s_fMaxTaggingDisplayTime = m_pxTaggingBlueprint->GetParameterAsFloat(0x22F07CF8, 1.0f);
        Sniper2_Actor_Tagging_System::s_fDecayRate = m_pxTaggingBlueprint->GetParameterAsFloat(0x7FF779A, 2.0f);
        m_fTageLifeSpan = m_pxTaggingBlueprint->GetParameterAsFloat(0x6F59274B, 5.0f);
        m_uMaximum_Tags = m_pxTaggingBlueprint->GetParameterAsInt(0x18530614, 4);
        m_fIndicatorOffset = m_pxTaggingBlueprint->GetParameterAsFloat(0x597BD07B, 0.300000012f);
        Sniper2_Actor_Tagging_System::s_iKillTallyAutoTagThreshold = m_pxTaggingBlueprint->GetParameterAsInt(0x2170E140, 5);
        Sniper2_Actor_Tagging_System::s_fTaggedBulletCamLimit = m_pxTaggingBlueprint->GetParameterAsFloat(0xC9F67C21, 10.0f);
    }
} // pdbx: the closing brace's line entry is line 1268

// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::AddCmdsAndVars is line 1271, but line 1283 is the first free one
// match: 0x01742610
// Sniper2_Actor_Tagging_System::AddCmdsAndVars
void Sniper2_Actor_Tagging_System::AddCmdsAndVars()
{
    Asura_CommandConsole::AddCmd(L"SE2.HUD.Tagging.PopulateTagInfo", Sniper2_Actor_Tagging_System::Cmd_PopulateTagInfo);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Tagging.RenderDebugInfo", &dvs_RenderDebugInfo);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Tagging.IsTagging", &Sniper2_Actor_Tagging_System::s_bIsTagging);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Tagging.LookingAtTag", &Sniper2_Actor_Tagging_System::s_bLookingAtTag);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Tagging.TagTimer", &Sniper2_Actor_Tagging_System::s_fScaledTaggingTimer, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Tagging.DisplyingRow1", &Sniper2_Actor_Tagging_System::s_bDislayingInfoRow1);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Tagging.DisplyingRow2", &Sniper2_Actor_Tagging_System::s_bDislayingInfoRow2);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Tagging.DisplyingRow3", &Sniper2_Actor_Tagging_System::s_bDislayingInfoRow3);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Tagging.DisplyingRow4", &Sniper2_Actor_Tagging_System::s_bDislayingInfoRow4);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Tagging.DisplyingRow5", &Sniper2_Actor_Tagging_System::s_bDislayingInfoRow5);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Tagging.DisplyingRow6", &Sniper2_Actor_Tagging_System::s_bDislayingInfoRow6);
} // pdbx: the closing brace's line entry is line 1296











// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::ProcessPlayerInput is line 1299, but line 1300 is the first free one
// match: 0x01742760
// stop: exact bytes and referents; relocation CRC mismatch (RTC table local label numbering)
void Sniper2_Actor_Tagging_System::ProcessPlayerInput()
{
    m_eCurrentInputState = TIS_INVALID;
    const Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Actor_Tagging_System::s_uOwnerPuppetGuid);
    if (pxPlayer != NULL) {
        if (pxPlayer->IsLocalPlayer()) {
            const Sniper2_Actor_InputHandler *pxInputHandler = pxPlayer->GetInputHandler();
            const bool bPhysicalTagHeld = pxInputHandler->GetControlMapValue(Sniper2_Actor_InputHandler::PRIMARY_ATTACK) > 0.0f;
            const Sniper2_ClientEntity_PhysicalObject *pxClosestPotentialTag = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uPotentialTag, true);
            if (pxClosestPotentialTag != NULL && bPhysicalTagHeld) {
                if (m_bCanBeginTag) {
                    const bool bNewTag = !pxClosestPotentialTag->HasBeenTagged();
                    if (pxClosestPotentialTag->HasBeenTagged()) {
                        RemoveTag(pxClosestPotentialTag->GetGuid());
                    } else {
                        AddTag(pxClosestPotentialTag->GetGuid(), false, true);
                        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_TAGS, 1u);
                        Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(pxPlayer->GetPlayerInfoGuid());
                        if (pxPlayerInfo != NULL) {
                            if (pxPlayerInfo->GetPlayerSlot() == SNIPER2_PLAYER_SPOTTER) {
                                Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_TAGS_COOP, 1u);
                            }
                        }
                        Sniper2_Actor_HUDPromptHandler::RemoveTutorialPrompt(HP_ID_TAG);
                    }
                    CreateTagMessage(pxClosestPotentialTag->GetGuid(), bNewTag);
                    m_bCanBeginTag = false;
                }
            } else {
                if (!m_bCanBeginTag && !bPhysicalTagHeld) {
                    m_bCanBeginTag = true;
                }
            }
            if (Sniper2_Settings::IsCoop()) {
                if ((pxInputHandler->IsScoped() && Sniper2_FrontEnd_InGame::IsScopeMenuOpen(false)) ||
                    (pxPlayer->IsLookingThroughBins() && Sniper2_FrontEnd_InGame::IsBinocularsMenuOpen(false))) {
                    if (pxInputHandler->GetControlMapValue(Sniper2_Actor_InputHandler::ENVIRONMENTAL_TAG) != 0.0f) {
                        const Sniper2_Actor_Camera *pxCamera = pxPlayer->GetActorCamera();
                        if (pxCamera != NULL) {
                            Asura_Vector_3 xLookAtPosition(0.0f, 0.0f, 0.0f);
                            Asura_Vector_3 xLookAtOrientation(0.0f, 0.0f, 0.0f);
                            if (PerformLOSTestForEnvironmentTag(pxCamera->GetCameraPosition(), pxCamera->GetCameraDirection(), Sniper2_Actor_Tagging_System::s_uOwnerPuppetGuid, &xLookAtPosition, &xLookAtOrientation)) {
                                AddLocalEnvironmentTag(xLookAtPosition, xLookAtOrientation);
                                CreateEnvironmentTagMessage(xLookAtPosition, xLookAtOrientation);
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1367
















// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::SetRandomInfoForDisplay is line 1370, but line 1392 is the first free one
// match: 0x01742BC0
// Sniper2_Actor_Tagging_System::SetRandomInfoForDisplay
void Sniper2_Actor_Tagging_System::SetRandomInfoForDisplay()
{
    if (Sniper2_Actor_Tagging_System::s_uInfoDisplayCount == 6u) {
        return;
    } else if (Sniper2_Actor_Tagging_System::s_uInfoDisplayCount == 0u) {
        Sniper2_Actor_Tagging_System::s_bDislayingInfoRow5 = true;
        Sniper2_Actor_Tagging_System::s_uInfoDisplayCount++;
        return;
    }
    bool bCanDisplayValue = false;
    do {
        int iValue = Asura_Random::GetInt(0, 5);
        switch (iValue) {
            case 0:
                if (!Sniper2_Actor_Tagging_System::s_bDislayingInfoRow1) {
                    bCanDisplayValue = true;
                    Sniper2_Actor_Tagging_System::s_bDislayingInfoRow1 = true;
                    Sniper2_Actor_Tagging_System::s_uInfoDisplayCount++;
                } else {
                    bCanDisplayValue = false;
                }
                break;
            case 1:
                if (!Sniper2_Actor_Tagging_System::s_bDislayingInfoRow2) {
                    bCanDisplayValue = true;
                    Sniper2_Actor_Tagging_System::s_bDislayingInfoRow2 = true;
                    Sniper2_Actor_Tagging_System::s_uInfoDisplayCount++;
                } else {
                    bCanDisplayValue = false;
                }
                break;
            case 2:
                if (!Sniper2_Actor_Tagging_System::s_bDislayingInfoRow3) {
                    bCanDisplayValue = true;
                    Sniper2_Actor_Tagging_System::s_bDislayingInfoRow3 = true;
                    Sniper2_Actor_Tagging_System::s_uInfoDisplayCount++;
                } else {
                    bCanDisplayValue = false;
                }
                break;
            case 3:
                if (!Sniper2_Actor_Tagging_System::s_bDislayingInfoRow4) {
                    bCanDisplayValue = true;
                    Sniper2_Actor_Tagging_System::s_bDislayingInfoRow4 = true;
                    Sniper2_Actor_Tagging_System::s_uInfoDisplayCount++;
                } else {
                    bCanDisplayValue = false;
                }
                break;
            case 4:
                if (!Sniper2_Actor_Tagging_System::s_bDislayingInfoRow5) {
                    bCanDisplayValue = true;
                    Sniper2_Actor_Tagging_System::s_bDislayingInfoRow5 = true;
                    Sniper2_Actor_Tagging_System::s_uInfoDisplayCount++;
                } else {
                    bCanDisplayValue = false;
                }
                break;
            case 5:
                if (!Sniper2_Actor_Tagging_System::s_bDislayingInfoRow6) {
                    bCanDisplayValue = true;
                    Sniper2_Actor_Tagging_System::s_bDislayingInfoRow6 = true;
                    Sniper2_Actor_Tagging_System::s_uInfoDisplayCount++;
                } else {
                    bCanDisplayValue = false;
                }
                break;
            default:
                break;
        }
    } while (!bCanDisplayValue);
}









































// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::TagAllHostileEnemies is line 1486, but line 1483 is the first free one
// match: 0x01742E00
// stop: exact bytes and referents; relocation CRC mismatch (RTC table local label numbering)
void Sniper2_Actor_Tagging_System::TagAllHostileEnemies()
{
    Asura_Classified_List_It<Sniper2_ClientEntity_PhysicalObject> xPhysObjIt(Sniper2_ClientEntity_PhysicalObject::GetList(), true);
    while (!xPhysObjIt.Done()) {
        const Sniper2_ClientEntity_PhysicalObject *pxPhysicalObject = xPhysObjIt.GetCurrent();
        xPhysObjIt.Next();
        if (pxPhysicalObject->SupportsTagging()) {
            if (pxPhysicalObject->IsHostileToPlayer(true)) {
                if (!pxPhysicalObject->HasBeenTagged()) {
                    AddTag(pxPhysicalObject->GetGuid(), false, false);
                }
            }
        }
    }
    Sniper2_Actor_Tagging_System::s_bTaggedAllowHostileEnemies = false;
} // pdbx: the closing brace's line entry is line 1500
// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::Cmd_PopulateTagInfo is line 1503, but line 1509 is the first free one
// match: 0x01742FB0
// Sniper2_Actor_Tagging_System::Cmd_PopulateTagInfo
bool Sniper2_Actor_Tagging_System::Cmd_PopulateTagInfo(int iValue, bool bInterogate, bool bHelp)
{
    if (bHelp || bInterogate) {
        return true;
    }
    if (Sniper2_Actor_Tagging_System::s_pxTaggingSystem != NULL && Sniper2_Actor_Tagging_System::s_pxTaggingSystem->m_uCurrentTag != 999u) {
        Sniper2_Tag *pxCurrentTag = Sniper2_Tag::FindEntity(Sniper2_Actor_Tagging_System::s_pxTaggingSystem->m_uCurrentTag);
        if (pxCurrentTag != NULL) {
            pxCurrentTag->RenderInfo(iValue);
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1520

// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::Update is line 1523, but line 1529 is the first free one
// match: 0x01743070
// stop: c1xx 15.00.30729.01 emits 2-byte xor ecx,ecx before cmp/setne cl for bool assignment (359 vs 357 bytes)
void Sniper2_Actor_Tagging_System::Update()
{
    if (Sniper2_Actor_Tagging_System::s_uOwnerGuid != 999u) {
        ASURA_ASSERT(s_uOwnerPuppetGuid != ASURA_GUID_UNREGISTERED, "The puppet Guid isn't set, ensure SetOwnerPuppet() is correctly called.");
        UpdatePotentialTag();
        ProcessPlayerInput();
        m_uCurrentTag = 999u;
        UpdateCurrentTags();
        Sniper2_Actor_Tagging_System::s_bLookingAtTag = (m_uCurrentTag != 999u);
        UpdateInfoDisplayConditions();
        if (Sniper2_Actor_Tagging_System::s_bTaggedAllowHostileEnemies) {
            if (Sniper2_Settings::IsMultiPlayer()) {
                if (Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY) {
                    const int iRemainingEnemies = Sniper2_Multiplayer_Game::GetRemainingHostileAI();
                    if (iRemainingEnemies <= Sniper2_Actor_Tagging_System::s_iKillTallyAutoTagThreshold && iRemainingEnemies > 0) {
                        TagAllHostileEnemies();
                    }
                }
            }
        }
    } else {
        ASURA_ASSERT(0, "The tagging system does not have the local player assigned as its owner, it therefore won't update. Ensure SetOwner() is correctly called");
    }
} // pdbx: the closing brace's line entry is line 1558











// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::CreateTagMessage is line 1561, but line 1562 is the first free one
// match: 0x01743230
// Sniper2_Actor_Tagging_System::CreateTagMessage
void Sniper2_Actor_Tagging_System::CreateTagMessage(unsigned int uTagGuid, bool bNewTag) const
{
    Asura_Message *pxMsg;
    Sniper2_Message_Tag_Complete *pxMsgData;
    pxMsg = Asura_Network::CreateMessage(32876, 36u, 0, NULL);
    if (pxMsg != NULL) {
        pxMsgData = static_cast<Sniper2_Message_Tag_Complete *>(pxMsg->GetData());
        pxMsgData->SetTagGuid(uTagGuid);
        pxMsgData->SetOwnerGuid(Sniper2_Actor_Tagging_System::s_uOwnerGuid);
        pxMsgData->SetIsNewTag(bNewTag);
        pxMsgData->SetTaggedByPlayer(bNewTag);
        pxMsgData->SetAsEnvironmentTag(false);
        pxMsg->SetToGuid(0u);
        pxMsg->SetFromGuid(Sniper2_Actor_Tagging_System::s_uOwnerGuid);
        Asura_Network::Send(pxMsg, true, true);
    }
} // pdbx: the closing brace's line entry is line 1580


// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::CreateEnvironmentTagMessage is line 1583, but line 1582 is the first free one
// match: 0x01743330
// Sniper2_Actor_Tagging_System::CreateEnvironmentTagMessage
void Sniper2_Actor_Tagging_System::CreateEnvironmentTagMessage(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xOrientation) const
{
    // pdbx: partial lift (8 of 55 instructions unrecognised)
    Asura_Message *pxMsg;
    Sniper2_Message_Tag_Complete *pxMsgData;
    pxMsg = Asura_Network::CreateMessage(32876, 36u, 0, NULL);
    if (pxMsg != NULL) {
        pxMsgData = static_cast<Sniper2_Message_Tag_Complete *>(pxMsg->GetData());
        pxMsgData->SetTagGuid(999u);
        pxMsgData->SetOwnerGuid(Sniper2_Actor_Tagging_System::s_uOwnerGuid);
        pxMsgData->SetIsNewTag(true);
        pxMsgData->SetTaggedByPlayer(true);
        pxMsgData->SetAsEnvironmentTag(true);
        pxMsgData->SetEnvironmentPosition(xPosition);
        pxMsgData->SetEnvironmentDirection(xOrientation);
        pxMsg->SetToGuid(0u);
        pxMsg->SetFromGuid(Sniper2_Actor_Tagging_System::s_uOwnerGuid);
        Asura_Network::Send(pxMsg, true, true);
    }
} // pdbx: the closing brace's line entry is line 1606



// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::UpdatePotentialTag is line 1609, but line 1611 is the first free one
// match: 0x01743520
// stop: exact bytes and referents; relocation CRC mismatch (switch table / assert local label numbering)
void Sniper2_Actor_Tagging_System::UpdatePotentialTag()
{
    m_uPotentialTag = 999u;
    const Asura_Blueprint *pxTacticalDiff = Sniper2_Settings::GetDifficultyBPTactical();
    const bool bEnabled = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxTacticalDiff, 0x40E965F9, true);
    if (bEnabled) {
        const Sniper2_ClientEntity_PhysicalObject *pxClosestPotentialTag = NULL;
        const Sniper2_ClientEntity_Actor *pxOwner = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Actor_Tagging_System::s_uOwnerPuppetGuid);
        if (pxOwner != NULL) {
            if (pxOwner->GetActorCamera()) {
                if (pxOwner->GetInputHandler()) {
                    if (pxOwner->GetInputHandler()->LookingThroughBins()) {
                        const Sniper2_Actor_Camera *pxCamera = pxOwner->GetActorCamera();



                        ASURA_ASSERT(pxCamera, "Cannot get actor camera for player");
                        if (pxCamera != NULL) {
                            if (PerformLOSTestForPhysicalTag(pxCamera->GetCameraPosition(), pxCamera->GetCameraDirection(), Sniper2_Actor_Tagging_System::s_uOwnerPuppetGuid, &m_uPotentialTag)) {
                                pxClosestPotentialTag = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uPotentialTag, true);
                            }
                        }
                    }
                }
            }
        }
        if (pxClosestPotentialTag != NULL) {
            if (pxClosestPotentialTag != NULL) {
                if (Sniper2_Actor_HUDPromptHandler::CanAddCodeControlledTutorialPrompt(HP_ID_TAG)) {
                    Sniper2_Actor_HUDPromptHandler::AddCodeControlledTutorialPrompt(HP_ID_TAG, 999u);
                } else {
                    Sniper2_Actor_HUDPromptHandler::AddPrompt(HP_TYPE_ACTION, HP_ID_TAG, NULL, 999u);
                }
            }
            switch (pxClosestPotentialTag->GetClassification()) {
                case SNIPER2_ENTITYCLASS_ACTOR: {
                    const Sniper2_ClientEntity_Actor *pxActor = static_cast<const Sniper2_ClientEntity_Actor *>(pxClosestPotentialTag);
                    if (!pxActor->IsIncapacitated()) {
                        pxActor->GetEyesPosition(m_xPotentialTagRenderPosition, true);
                    }
                    break;
                }
                case SNIPER2_ENTITYCLASS_TANK:
                case SNIPER2_ENTITYCLASS_TRUCK:
                case SNIPER2_ENTITYCLASS_PASSENGERCAR:
                case SNIPER2_ENTITYCLASS_ARMOUREDCAR:
                    if (pxClosestPotentialTag->GetControllingPhysicsObject()) {
                        const Asura_Bounding_Box &xPhysicsBox = pxClosestPotentialTag->GetControllingPhysicsObject()->GetBoundingBox();
                        Asura_Vector_3 xExtents = xPhysicsBox.CalculateExtents();
                        m_xPotentialTagRenderPosition = xPhysicsBox.CalculateCentre();
                        m_xPotentialTagRenderPosition.y = m_xPotentialTagRenderPosition.y - xExtents.y * 0.5f;
                    }
                    break;
                default:
                    break;
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1688




















// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::UpdateCurrentTags is line 1691, but line 1690 is the first free one
// match: 0x01743900
// stop: exact bytes and referents; relocation CRC mismatch (RTC table local label numbering)
void Sniper2_Actor_Tagging_System::UpdateCurrentTags()
{
    const Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Actor_Tagging_System::s_uOwnerPuppetGuid);
    Asura_Collection_Vector<unsigned int> xTagsToRemove(Sniper2_Tag::GetList().GetNumEntries(), NULL);
    Asura_Hashed_List_It<Sniper2_Tag> xListItr(&Sniper2_Tag::GetList(), true);
    for (; !xListItr.Done(); xListItr.Next()) {
        Sniper2_Tag *pxTag = xListItr.GetCurrent();
        pxTag->Update();
        if (m_uPotentialTag != 0u && pxPlayer != NULL) {
            if (pxPlayer->IsLookingThroughBins()) {
                if (m_uPotentialTag == pxTag->GetGuid()) {
                    m_uCurrentTag = pxTag->GetGuid();
                }
            }
        }
        if (pxTag->GetCurrentState() == Sniper2_Tag::TS_INVALID) {
            xTagsToRemove.PushBack(pxTag->GetGuid());
        }
    }

    Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIter = xTagsToRemove.BeginIteration();
    while (!xIter.IsDone()) {
        unsigned int &uTagGuid = xIter.GetData();
        xIter.Next();
        Sniper2_Tag *pxTag = Sniper2_Tag::FindEntity(uTagGuid);
        if (pxTag != NULL) {
            delete pxTag;
            pxTag = NULL;
        }
    }
    xTagsToRemove.Clear();
} // pdbx: the closing brace's line entry is line 1742



















// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::UpdateInfoDisplayConditions is line 1745, but line 1746 is the first free one
// match: 0x01743C00
// Sniper2_Actor_Tagging_System::UpdateInfoDisplayConditions
void Sniper2_Actor_Tagging_System::UpdateInfoDisplayConditions()
{
    float fTimeInterval;
    if (Sniper2_Actor_Tagging_System::s_bLookingAtTag) {
        if (Sniper2_Actor_Tagging_System::s_fMaxTaggingDisplayTime > Sniper2_Actor_Tagging_System::s_fTagTimer) {
            Sniper2_Actor_Tagging_System::s_fTagTimer = Asura_Timers::GetGameTimeSlice() + Sniper2_Actor_Tagging_System::s_fTagTimer;
            fTimeInterval = Sniper2_Actor_Tagging_System::s_fMaxTaggingDisplayTime / 6.0f;
            if (Sniper2_Actor_Tagging_System::s_fTagTimer >= Sniper2_Actor_Tagging_System::s_uInfoDisplayCount * fTimeInterval) {
                SetRandomInfoForDisplay();
            }
        }
        return;
    }
    Sniper2_Actor_Tagging_System::s_fTagTimer = 0.0f;
    Sniper2_Actor_Tagging_System::s_bDislayingInfoRow1 = false;
    Sniper2_Actor_Tagging_System::s_bDislayingInfoRow2 = false;
    Sniper2_Actor_Tagging_System::s_bDislayingInfoRow3 = false;
    Sniper2_Actor_Tagging_System::s_bDislayingInfoRow4 = false;
    Sniper2_Actor_Tagging_System::s_bDislayingInfoRow5 = false;
    Sniper2_Actor_Tagging_System::s_bDislayingInfoRow6 = false;
    Sniper2_Actor_Tagging_System::s_uInfoDisplayCount = 0u;

}







































































// match: 0x01743D30
// stop: exact bytes and referents; relocation CRC mismatch (switch table local label numbering)
void Sniper2_Actor_Tagging_System::AddTag(const Sniper2_ClientEntity_PhysicalObject *pxActor, bool bTaggedByBuddy, bool)
{

    Sniper2_Tag *pxTag = NULL;
    if (pxActor != NULL) {
        if (!Sniper2_Tag::FindEntity(pxActor->GetGuid())) {
            switch (pxActor->GetClassification()) {
                case SNIPER2_ENTITYCLASS_ACTOR:


                    pxTag = new Sniper2_Tag_Actor(pxActor->GetGuid(), m_fTageLifeSpan);
                    break;
                case SNIPER2_ENTITYCLASS_TANK:
                case SNIPER2_ENTITYCLASS_TRUCK:
                case SNIPER2_ENTITYCLASS_PASSENGERCAR:
                case SNIPER2_ENTITYCLASS_ARMOUREDCAR:



                    pxTag = new Sniper2_Tag_Vehicle(pxActor->GetGuid(), m_fTageLifeSpan);
                    break;
                default:
                    break;
            }
        }
    }
    if (pxTag != NULL) {
        pxTag->SetTaggedByBuddy(bTaggedByBuddy);
    }
} // pdbx: the closing brace's line entry is line 1876





// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::AddTag is line 1879, but line 1895 is the first free one
// match: 0x01743FE0
// Sniper2_Actor_Tagging_System::AddTag
void Sniper2_Actor_Tagging_System::AddTag(unsigned int uActor, bool bTaggedByBuddy, bool bPlayerTag)
{
    const Sniper2_ClientEntity_PhysicalObject *pxActor;
    pxActor = Sniper2_ClientEntity_PhysicalObject::FindEntity(uActor, true);
    if (pxActor != NULL) {
        AddTag(pxActor, bTaggedByBuddy, bPlayerTag);
    }
} // pdbx: the closing brace's line entry is line 1885
// match: 0x01744060
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Actor_Tagging_System::AddEnvironmentTag(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xOrientation, unsigned int uTagGuid) {
    new Sniper2_Tag_Environment(uTagGuid, 0.0f, xPosition, xOrientation);
} // pdbx: the closing brace's line entry is line 1890
// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::AddLocalEnvironmentTag is line 1893, but line 1924 is the first free one
// match: 0x01744130
// Sniper2_Actor_Tagging_System::AddLocalEnvironmentTag
void Sniper2_Actor_Tagging_System::AddLocalEnvironmentTag(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xOrientation)
{
    // pdbx: partial lift (1 of 34 instructions unrecognised)
    Sniper2_Tag *pxTag;
    pxTag = Sniper2_Tag_Environment::FindEntity(501u);
    if (pxTag != NULL) {
        if (pxTag != NULL) {
            delete pxTag;
            pxTag = NULL;
        }
    }
    AddEnvironmentTag(xPosition, xOrientation, 501u);
} // pdbx: the closing brace's line entry is line 1907
// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::AddRemoteEnvironmentTag is line 1910, but line 1942 is the first free one
// match: 0x01744280
// Sniper2_Actor_Tagging_System::AddRemoteEnvironmentTag
void Sniper2_Actor_Tagging_System::AddRemoteEnvironmentTag(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xOrientation)
{
    Sniper2_Tag *pxTag;
    pxTag = Sniper2_Tag_Environment::FindEntity(502u);
    if (pxTag != NULL) {
        if (pxTag != NULL) {
            delete pxTag;
            pxTag = NULL;
        }
    }
    AddEnvironmentTag(xPosition, xOrientation, 502u);
} // pdbx: the closing brace's line entry is line 1924

// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::RemoveTag is line 1927, but line 1960 is the first free one
// match: 0x01744370
// Sniper2_Actor_Tagging_System::RemoveTag
void Sniper2_Actor_Tagging_System::RemoveTag(unsigned int uActor)
{
    Sniper2_Tag *pxTag;
    pxTag = Sniper2_Tag::FindEntity(uActor);
    if (pxTag != NULL) {
        delete pxTag;
        pxTag = NULL;
    }
} // pdbx: the closing brace's line entry is line 1934
// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::RemoveTag is line 1937, but line 1977 is the first free one
// match: 0x01744440
// Sniper2_Actor_Tagging_System::RemoveTag
void Sniper2_Actor_Tagging_System::RemoveTag(Sniper2_Tag &xTag)
{
    RemoveTag(xTag.GetGuid());
} // pdbx: the closing brace's line entry is line 1939
// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::RemoveAllTags is line 1942, but line 1985 is the first free one
// match: 0x017444A0
// Sniper2_Actor_Tagging_System::RemoveAllTags
void Sniper2_Actor_Tagging_System::RemoveAllTags()
{
    Asura_Collection_Vector<unsigned int> xTagsToRemove(Sniper2_Tag::GetList().GetNumEntries(), NULL);
    Asura_Hashed_List_It<Sniper2_Tag> xListItr(&Sniper2_Tag::GetList(), true);
    for (; !xListItr.Done(); xListItr.Next()) {
        const Sniper2_Tag *pxTag = xListItr.GetCurrent();
        xTagsToRemove.PushBack(pxTag->GetGuid());
    }
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIter = xTagsToRemove.BeginIteration();
    while (!xIter.IsDone()) {
        unsigned int &uTagGuid = xIter.GetData();
        xIter.Next();
        const Sniper2_Tag *pxTag = Sniper2_Tag::FindEntity(uTagGuid);
        if (pxTag != NULL) {
            delete pxTag;
            pxTag = NULL;
        }
    }
    xTagsToRemove.Clear();
} // pdbx: the closing brace's line entry is line 1975


































// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::RenderLocationIndicators is line 2003, but line 2016 is the first free one
// match: 0x017446C0
// stop: exact bytes and referents; relocation CRC mismatch (RTC table local label numbering)
void Sniper2_Actor_Tagging_System::RenderLocationIndicators()
{
    if (Sniper2_Tag::GetList().GetNumEntries() > 0) {
        Asura_Hashed_List_It<Sniper2_Tag> xListItr(&Sniper2_Tag::GetList(), true);
        for (; !xListItr.Done(); xListItr.Next()) {
            Sniper2_Tag *pxTag = xListItr.GetCurrent();
            if (pxTag != NULL) {
                pxTag->RenderLocation();
            }
        }
    }
    const Sniper2_ClientEntity_PhysicalObject *pxPotentialTag = Sniper2_ClientEntity_PhysicalObject::FindObject(m_uPotentialTag, true);
    if (pxPotentialTag != NULL) {
        if (!pxPotentialTag->HasBeenTagged()) {
            Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(PRE_TAG_MARKER, 7u, false, true);
            if (pxRootObject != NULL) {
                if (pxRootObject->GetType() == 1001) {
                    Asura_GUIMenu_Element_Image *pxImage = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);
                    Asura_Vector_3 xRenderPosition(m_xPotentialTagRenderPosition);
                    float fMaxIndicatorHeight = Sniper2_Actor_Tagging_System::s_pxTaggingSystem->m_fIndicatorOffset;
                    Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xRenderPosition);
                    xRenderPosition.y = xRenderPosition.y - (float)Asura_Viewport::GetHeight() * fMaxIndicatorHeight;
                    xRenderPosition.x = xRenderPosition.x - pxImage->GetScaledWorldBounds().GetWidth() * 0.5f;
                    xRenderPosition.y = xRenderPosition.y - pxImage->GetScaledWorldBounds().GetHeight() * 0.5f;
                    pxImage->Reposition(xRenderPosition.x, xRenderPosition.y);
                    pxImage->Render(0u, pxImage->GetScaledWorldBounds());
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2039





// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::DoRenderLocationIndicators is line 2042, but line 2055 is the first free one
// match: 0x017449D0
// Sniper2_Actor_Tagging_System::DoRenderLocationIndicators
void Sniper2_Actor_Tagging_System::DoRenderLocationIndicators()
{
    const bool bBulletCamActive = Sniper2_Game_Core::GetPlayer() && Sniper2_Game_Core::GetPlayer()->IsBulletCamActive();
    if (Sniper2_Actor_Tagging_System::s_pxTaggingSystem != NULL && !bBulletCamActive) {
        if (!Asura_Render::GetCutsceneHasCameraControl()) {
            if (!Sniper2_FrontEnd_InGame::IsPauseMenuOpen(false)) {
                if (!Sniper2_FrontEnd_InGame::IsMapAndObjectivesScreenOpen(false)) {
                    Sniper2_Actor_Tagging_System::s_pxTaggingSystem->RenderLocationIndicators();
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2051
// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::DoRenderDebug is line 2055, but line 2074 is the first free one
// match: 0x01744AB0
// Sniper2_Actor_Tagging_System::DoRenderDebug
void Sniper2_Actor_Tagging_System::DoRenderDebug()
{
    if (dvs_RenderDebugInfo && Sniper2_Actor_Tagging_System::s_pxTaggingSystem != NULL) {
        Sniper2_Actor_Tagging_System::s_pxTaggingSystem->RenderDebugInfo();
    }
} // pdbx: the closing brace's line entry is line 2063
// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::RenderDebugInfo is line 2066, but line 2083 is the first free one
// match: 0x01744B20
// Sniper2_Actor_Tagging_System::RenderDebugInfo
void Sniper2_Actor_Tagging_System::RenderDebugInfo()
{
    const int iFontHandle = Asura_Font_System::GetFontHandle(0xB63D2966);
    Asura_Font_System::SetFont(iFontHandle);
    unsigned int uNumberOfTags = Sniper2_Tag::GetList().GetNumEntries();
    Asura_Font_System::Print(100.0f, 20.0f, 0.800000012f, 0xFFFFFFFFu, 4100u, "Tagged Enemies: %u", uNumberOfTags);
    const Sniper2_ClientEntity_PhysicalObject *pxClosestPotentialTag = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uPotentialTag, true);
    Asura_Font_System::Print(100.0f, 50.0f, 0.800000012f, 0xFFFFFFFFu, 4100u, pxClosestPotentialTag != NULL ? "Potential Guid %u" : "Potential Guid 999", m_uPotentialTag);




    Asura_Font_System::Print(100.0f, 80.0f, 0.800000012f, 0xFFFFFFFFu, 4100u, "Current Guid %u", m_uCurrentTag);









    Asura_Font_System::Print(100.0f, 110.0f, 0.800000012f, 0xFFFFFFFFu, 4100u, m_bCanBeginTag ? "Can Tag" : "Can't Tag");


    float fOffset = 140.0f;

    Asura_Hashed_List_It<Sniper2_Tag> xListItr(&Sniper2_Tag::GetList(), true);
    for (; !xListItr.Done(); xListItr.Next()) {

        Sniper2_Tag *pxTag = xListItr.GetCurrent();
        if (pxTag != NULL) {










            Asura_Font_System::Print(100.0f, fOffset, 0.800000012f, 0xFFFFFFFFu, 4100u, "Tag State %u", pxTag->GetCurrentState());
            fOffset = fOffset + 30.0f;










            Asura_Font_System::Print(100.0f, fOffset, 0.800000012f, 0xFFFFFFFFu, 4100u, "Tag Guid %u", pxTag->GetGuid());
        }
        fOffset = fOffset + 30.0f;
    }
}






























// match: 0x01744E90
// Sniper2_Actor_Tagging_System::PerformLOSTest
const Asura_LOS_OutputData &Sniper2_Actor_Tagging_System::PerformLOSTest(const Asura_Vector_3 &xLOSPosition, const Asura_Vector_3 &xLOSDirection, unsigned int uIgnore, const unsigned int uExtraFlagsToIgnore) const
{
    Asura_LOS_InputData xLOSInput(xLOSPosition, xLOSDirection, uIgnore, LargeFloat, false, uExtraFlagsToIgnore | 8);

    Sniper2_ClientEntity_Actor::SetUseBoundingBoxForTaggingLOS();
    const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEverything(&xLOSInput);
    Sniper2_ClientEntity_Actor::UnsetUseBoundingBoxForTaggingLOS();

    return *pxOutputData;
}



// match: 0x01744FF0
// Sniper2_Actor_Tagging_System::PerformLOSTestForPhysicalTag
bool Sniper2_Actor_Tagging_System::PerformLOSTestForPhysicalTag(const Asura_Vector_3 &xLOSPosition, const Asura_Vector_3 &xLOSDirection, unsigned int uIgnore, unsigned int *pxHitGuid)
{
    Sniper2_ClientEntity_PhysicalObject::SetUseIgnoreForAIVisionFlagInLOSTest(true);
    const Asura_LOS_OutputData &xLOSOutput = PerformLOSTest(xLOSPosition, xLOSDirection, uIgnore, 32768u);
    Sniper2_ClientEntity_PhysicalObject::SetUseIgnoreForAIVisionFlagInLOSTest(false);
    if (!xLOSOutput.m_bHitEnvironment && xLOSOutput.m_uHitEntity != 0u) {


        Sniper2_ClientEntity_PhysicalObject *pxPhysObj = Sniper2_ClientEntity_PhysicalObject::FindEntity(xLOSOutput.m_uHitEntity, true);

        if (pxPhysObj != NULL) {
            if (pxPhysObj->SupportsTagging()) {
                if (!pxPhysObj->IsDead()) {
                    if (!pxPhysObj->IsADeadBody()) {
                        if (pxPhysObj->GetClassification() == SNIPER2_ENTITYCLASS_ACTOR) {
                            const Sniper2_ClientEntity_Actor *pxActor = static_cast<const Sniper2_ClientEntity_Actor *>(pxPhysObj);
                            if (pxActor->IsIncapacitated()) {
                                return false;
                            }
                        }
                        if (pxHitGuid != NULL) {
                            *pxHitGuid = xLOSOutput.m_uHitEntity;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 2209






// pdbx: overlap: the first line entry of Sniper2_Actor_Tagging_System::PerformLOSTestForEnvironmentTag is line 2213, but line 2216 is the first free one
// match: 0x017451B0
// Sniper2_Actor_Tagging_System::PerformLOSTestForEnvironmentTag
bool Sniper2_Actor_Tagging_System::PerformLOSTestForEnvironmentTag(const Asura_Vector_3 &xLOSPosition, const Asura_Vector_3 &xLOSDirection, unsigned int uIgnore, Asura_Vector_3 *pxEnvironmentPosition, Asura_Vector_3 *pxEnvironmentOrientation)
{
    const Asura_LOS_OutputData &xLOSOutput = PerformLOSTest(xLOSPosition, xLOSDirection, uIgnore, 0u);
    if (xLOSOutput.m_bHitEnvironment) {
        float fLOSDistance = xLOSOutput.m_fDistanceToIntersection;
        pxEnvironmentPosition->operator=(xLOSPosition + xLOSDirection * fLOSDistance);
        Asura_Vector_3 xNormal(xLOSOutput.m_xNormal);
        xNormal.Normalise();
        pxEnvironmentOrientation->operator=(xNormal);
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 2231






// pdbx: overlap: the first line entry of Sniper2_Message_Tag_Complete::RegisterFields is line 2235, but line 2233 is the first free one
// match: 0x017452E0
// Sniper2_Message_Tag_Complete::RegisterFields
bool Sniper2_Message_Tag_Complete::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == 32876) {


        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");
        unsigned char ucNumFields = static_cast<unsigned char>(Sniper2_Message_Tag_Complete::GetNumFields());


        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, 36);
        Sniper2_Message_Tag_Complete::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// pdbx: overlap: the first line entry of Sniper2_Message_Tag_Complete::RegisterFields is line 2253, but line 2250 is the first free one
// match: 0x01745480
// Sniper2_Message_Tag_Complete::RegisterFields
void Sniper2_Message_Tag_Complete::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_Tag_Complete xDummy;
    // RULE-EXCEPTION: R4, offset calculation for Asura_NetMsg::RegisterField uses pointer subtraction on stack dummy
    pxNetMsg->RegisterField("m_uTagGuid", Asura_FieldType_Guid, reinterpret_cast<const char *>(&xDummy.m_uTagGuid) - reinterpret_cast<const char *>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
    // RULE-EXCEPTION: R4, offset calculation for Asura_NetMsg::RegisterField uses pointer subtraction on stack dummy
    pxNetMsg->RegisterField("s_uOwnerGuid", Asura_FieldType_Guid, reinterpret_cast<const char *>(&xDummy.s_uOwnerGuid) - reinterpret_cast<const char *>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
    // RULE-EXCEPTION: R4, offset calculation for Asura_NetMsg::RegisterBitfieldFieldBits uses pointer subtraction on stack dummy
    pxNetMsg->RegisterBitfieldFieldBits("m_uFlags", Asura_FieldType_uint_Bitfield, reinterpret_cast<const char *>(&xDummy.m_uFlags) - reinterpret_cast<const char *>(&xDummy), 32u, 2u, 0, Asura_Threshold_AnyChange, NULL);
} // pdbx: the closing brace's line entry is line 2259

// pdbx: globals the PDB places in Sniper2_Actor_TaggingSystem.obj (their lines are not recorded):
//   0x01A091D4  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x01A091D8  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x01A091DC  const float LargeFloat;
//   0x01A091E0  const float Pi;
//   0x01A091E4  const float fSQRT_2;
