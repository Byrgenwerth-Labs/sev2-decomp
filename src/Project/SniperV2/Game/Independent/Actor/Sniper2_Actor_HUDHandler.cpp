#include "Actor/Sniper2_Actor_HUDHandler.h"

#include "Actor/Sniper2_Actor_AwarenessMeter.h"
#include "Actor/Sniper2_Actor_HeartRateHandler.h"
#include "Actor/Sniper2_Actor_HUDPromptHandler.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Actor/Sniper2_Actor_PhysicsObjectHandler.h"
#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint.h"
#include "Camera/Asura_Camera.h"
#include "Camera/Sniper2_Actor_Camera.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_CollectionHelper_Allocation.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_Iterator_HashTable.h"
#include "Collections/Asura_Pair.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Asura_TiledTextureManagement.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Maths.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Affectors/Sniper2_ClientEntity_Affector_Wind.h"
#include "Entity/HUDMarkers/Sniper2_ClientEntity_Coop_AmmoMarker.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/Objective/Asura_ClientEntity_Objective.h"
#include "Entity/Objective/Asura_ClientEntity_ObjectiveMarker.h"
#include "Entity/Objective/Sniper2_ClientEntity_ObjectiveMarker.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_ClientEntity_Pickup.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ClientEntity_Projectile.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_ClientProjectile_GenericProjectile.h"
#include "Entity/PhysicalObject/Projectile/Sniper2_GenericProjectileData.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "FrontEnd/InGame/HUD/Sniper2_HUD_Scope.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "GUIMenu/Asura_GUIMenu_Element_Base.h"
#include "GUIMenu/Asura_GUIMenu_Element_Custom.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_Element_Text.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Widget_ListBox.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Items/Sniper2_InventoryItem_Projectile.h"
#include "Inventory/Items/Sniper2_InventoryItem_Trap.h"
#include "Inventory/Items/Sniper2_InventoryItem_Weapon.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_AmmoStore.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Inventory/Sniper2_Inventory_Item.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Multiplayer/Sniper2_Multiplayer_Game.h"
#include "Network/Sniper2_Player.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Skin_Instance.h"
#include "Rendering/Asura_Viewport.h"
#include "Rendering/Sniper2_Platform_Stencil_Setup.h"
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Core/Asura_TextureManagement.h"

// data: 0x01A393AC
static int g_iCurScopeHUDIndex = -1;
// data: 0x01A393B0
static bool dvs_UseObjectiveDisplayOption1 = true;
// data: 0x01A393E0
static bool g_bOverrideHUDRender = true;
// data: 0x01A393E1
static bool g_bOnlyDisplayReiculeInADS = true;
// data: 0x01A393E4
static float dvs_fRewardPopupTime = 10.0f;
// data: 0x01A393E8
static float dvs_fBlurTime = 0.25f;
// data: 0x01A393EC
static float g_fCachedObjectiveIndicatorAlpha = 0.5f;
// data: 0x01E67BB0
static unsigned int g_uStandardCamFSFX;
// data: 0x01E67BB6
static bool dbg_bUsePerTargetAimHelper;
// data: 0x01A393B1
bool Sniper2_Actor_HUDHandler::s_bDisplayFSFXForHealth = true;
// data: 0x01A393B2
bool Sniper2_Actor_HUDHandler::s_bHeartBeatOn = true;
// data: 0x01A393B3
bool Sniper2_Actor_HUDHandler::s_bShowAwareness = true;
// data: 0x01A393B4
float Sniper2_Actor_HUDHandler::s_fEmptyLungSaturateAtDuration = 6.0f;
// data: 0x01A393B8
unsigned int Sniper2_Actor_HUDHandler::s_uActionPromptToShow = 64;
// data: 0x01A393BC
bool Sniper2_Actor_HUDHandler::s_bAllowNoise = true;
// data: 0x01A393BD
bool Sniper2_Actor_HUDHandler::s_bRotateAwarenessMeterWithCamera = true;
// data: 0x01A393BE
bool Sniper2_Actor_HUDHandler::s_bIconRenderOverride = true;
// data: 0x01A393BF
bool Sniper2_Actor_HUDHandler::s_bDisplayWindMeter = true;
// data: 0x01A393C0
float Sniper2_Actor_HUDHandler::s_fPetalGraphDisplayTime = 2.0f;
// data: 0x01A393C4
float Sniper2_Actor_HUDHandler::s_fAllowedNoiseLevel = 1.0f;
// data: 0x01A393C8
float Sniper2_Actor_HUDHandler::s_fNoiseBreachIndicationTimer = 2.0f;
// data: 0x01A393CC
float Sniper2_Actor_HUDHandler::s_fHelperIncludeRadius = 0.35f;
// data: 0x01A393D0
float Sniper2_Actor_HUDHandler::s_fHelperExcludeRadius = 0.45f;
// data: 0x01A393D4
float Sniper2_Actor_HUDHandler::s_fHelperFadeTime = 2.0f;
// data: 0x01A393D8
float Sniper2_Actor_HUDHandler::s_fMaxCrosshairSpread = 0.3491f;
// data: 0x01A393DC
int Sniper2_Actor_HUDHandler::s_iBuddyDownLoopSoundHandle = -1;
// data: 0x01A393F4
unsigned int Sniper2_Collection_RenderedObjectives::s_uCurrentBreadcrumb = 999;
// data: 0x01A393F8
unsigned int Sniper2_Collection_RenderedObjectives::s_uCurrentObjective = 999;
// data: 0x01E67BA4
bool Sniper2_Actor_HUDHandler::s_bWaveComplete;
// data: 0x01E67BA8
float Sniper2_Actor_HUDHandler::s_fWaveCountdownTimer;
// data: 0x01E67BAC
int Sniper2_Actor_HUDHandler::s_iWaveNumber;

































// data: 0x01E67D10
Sniper2_Collection_RenderedObjectives Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection; // dynamic initializer 0x018F2380
// data: 0x01E67BB4
bool Sniper2_Actor_HUDHandler::s_bHUDEnabled;
// data: 0x01E67BB5
bool Sniper2_Actor_HUDHandler::s_bMultiplayerHUDEnabled;
// data: 0x01E67BB7
bool Sniper2_Actor_HUDHandler::s_bShowAimingHUD;
// data: 0x01E67BB8
Sniper2_Actor_HUDHandler *Sniper2_Actor_HUDHandler::s_pxHUDHandler;
// data: 0x01E67BBC
bool Sniper2_Actor_HUDHandler::s_bShowAimReticule;
// data: 0x01E67BBD
bool Sniper2_Actor_HUDHandler::s_bFadeReticuleOnWeaponUse;
// data: 0x01E67BBE
bool Sniper2_Actor_HUDHandler::s_bShowExplosiveTimer;
// data: 0x01E67BBF
bool Sniper2_Actor_HUDHandler::s_bHeartBeat;
// data: 0x01E67BC0
unsigned int Sniper2_Actor_HUDHandler::s_uShowGrenadeIndicator;
// data: 0x01E67BC4
float Sniper2_Actor_HUDHandler::s_fGrenadeIndicatorAlpha;
// data: 0x01E67BC8
float Sniper2_Actor_HUDHandler::s_fReticuleScale;
// data: 0x01E67BCC
bool Sniper2_Actor_HUDHandler::s_bEmptyLung;
// data: 0x01E67BCD
bool Sniper2_Actor_HUDHandler::s_bShowNoStanceChangeIcon;
// data: 0x01E67BCE
bool Sniper2_Actor_HUDHandler::s_bHitScopeIndicatorActive;
// data: 0x01E67BCF
bool Sniper2_Actor_HUDHandler::s_bHitIndicatorActive;
// data: 0x01E67BD0
float Sniper2_Actor_HUDHandler::s_fEmptyLungDurationParametric;
// data: 0x01E67BD4
unsigned int Sniper2_Actor_HUDHandler::s_uHeartRate;
// data: 0x01E67BD8
bool Sniper2_Actor_HUDHandler::s_bNoStanceChange[4];
// data: 0x01E67BDC
bool Sniper2_Actor_HUDHandler::s_bStance[4];
// data: 0x01E67BE0
unsigned int Sniper2_Actor_HUDHandler::s_uRemainingItems;
// data: 0x01E67BE4
const wchar_t *Sniper2_Actor_HUDHandler::s_wszItemName;
// data: 0x01E67BE8
unsigned int Sniper2_Actor_HUDHandler::s_uItemImageHash;
// data: 0x01E67BEC
unsigned int Sniper2_Actor_HUDHandler::s_uRemainingAmmo;
// data: 0x01E67BF0
unsigned int Sniper2_Actor_HUDHandler::s_uRemainingAmmoInClip;
// data: 0x01E67BF4
float Sniper2_Actor_HUDHandler::s_fPlayerFacingAngle;
// data: 0x01E67BF8
float Sniper2_Actor_HUDHandler::s_fWindSpeed;
// data: 0x01E67BFC
float Sniper2_Actor_HUDHandler::s_fWindDirection;
// data: 0x01E67C00
float Sniper2_Actor_HUDHandler::s_fRemainingHealth;
// data: 0x01E67C04
float Sniper2_Actor_HUDHandler::s_fHealthRechargeStartValue;
// data: 0x01E67C08
float Sniper2_Actor_HUDHandler::s_fFullHealthRechargeValue;
// data: 0x01E67C0C
float Sniper2_Actor_HUDHandler::s_fLowHealthRechargeValue;
// data: 0x01E67C10
bool Sniper2_Actor_HUDHandler::s_bHealthRecharge;
// data: 0x01E67C11
bool Sniper2_Actor_HUDHandler::s_bCanEmptyLungModifier;
// data: 0x01E67C12
bool Sniper2_Actor_HUDHandler::s_bCanTargetAssistModifier;
// data: 0x01E67C13
bool Sniper2_Actor_HUDHandler::s_bCanFocusTimeModifier;
// data: 0x01E67C14
unsigned int Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveNew;
// data: 0x01E67C18
unsigned int Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveComplete;
// data: 0x01E67C1C
unsigned int Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveFailed;
// data: 0x01E67C20
bool Sniper2_Actor_HUDHandler::s_bNearMissIndicatorActive;
// data: 0x01E67C21
bool Sniper2_Actor_HUDHandler::s_bDisplayBleedoutTimer;
// data: 0x01E67C22
bool Sniper2_Actor_HUDHandler::s_bDisplayRemainingEnemies;
// data: 0x01E67C23
bool Sniper2_Actor_HUDHandler::s_bDisplayRoundStats;
// data: 0x01E67C24
float Sniper2_Actor_HUDHandler::s_fAimingAidAlpha;
// data: 0x01E67C28
bool Sniper2_Actor_HUDHandler::s_bDisplayWaveDescription;
// data: 0x01E67C29
bool Sniper2_Actor_HUDHandler::s_bClosedForCutscene;
// data: 0x01E67C2A
bool Sniper2_Actor_HUDHandler::s_bInScope;
// data: 0x01E67C2B
bool Sniper2_Actor_HUDHandler::s_bInBinoculars;
// data: 0x01E67C2C
float Sniper2_Actor_HUDHandler::s_fHeartRateAnimTimer;
// data: 0x01E67C30
float Sniper2_Actor_HUDHandler::s_fResuscitationProgress;
// data: 0x01E67C34
bool Sniper2_Actor_HUDHandler::s_bDisplay3DPointers;
// data: 0x01E67C35
bool Sniper2_Actor_HUDHandler::s_bDisplayWeaponsAndAmmo;
// data: 0x01E67C36
bool Sniper2_Actor_HUDHandler::s_bDisplayNextItemModifier;
// data: 0x01E67C37
bool Sniper2_Actor_HUDHandler::s_bDisplayPreviousItemModifier;
// data: 0x01E67C38
bool Sniper2_Actor_HUDHandler::s_bDisplayRifleModifier;
// data: 0x01E67C39
bool Sniper2_Actor_HUDHandler::s_bDisplayWeaponModifier;
// data: 0x01E67C3A
bool Sniper2_Actor_HUDHandler::s_bDisplayPetalGraph;
// data: 0x01E67C3B
bool Sniper2_Actor_HUDHandler::s_bPulseCurrentNoise;
// data: 0x01E67C3C
bool Sniper2_Actor_HUDHandler::s_bNoiseLevelForTagsOnly;
// data: 0x01E67C3D
bool Sniper2_Actor_HUDHandler::s_bNoiseLevelBreached;
// data: 0x01E67C3E
bool Sniper2_Actor_HUDHandler::s_bDisplayObjectiveInfo;
// data: 0x01E67C3F
bool Sniper2_Actor_HUDHandler::s_bDisplayObjectiveIndicators;
// data: 0x01E67C40
bool Sniper2_Actor_HUDHandler::s_bBuddyIncapModifier;
// data: 0x01E67C41
bool Sniper2_Actor_HUDHandler::s_bDisplaySearchProgressBar;
// match: 0x016F2E70
// Sniper2_Actor_HUDHandler::Sniper2_Actor_HUDHandler
Sniper2_Actor_HUDHandler::Sniper2_Actor_HUDHandler(const Sniper2_ClientEntity_Actor &xClient)
    : m_fLeft(static_cast<float>(Asura_Viewport::GetWidth()) * Asura_Camera::GetViewingArea()->m_fXOffset),
    m_fTop(static_cast<float>(Asura_Viewport::GetHeight()) * Asura_Camera::GetViewingArea()->m_fYOffset),
    m_fRight(m_fLeft + m_fWidth),
    m_fBottom(m_fTop + m_fHeight),
    m_fWidth(static_cast<float>(Asura_Viewport::GetWidth()) * Asura_Camera::GetViewingArea()->m_fWidth),
    m_fHeight(static_cast<float>(Asura_Viewport::GetHeight()) * Asura_Camera::GetViewingArea()->m_fHeight),
    m_fWindSpeedForPlayer(0.0f),
    m_fNoStanceChangeIconTimer(0.0f),
    m_xOwner(xClient),
    m_bIsAiming(false),
    m_fAimingAidTimer(0.0f),
    m_fRewardPopupTimer(0.0f),
    m_wszRewardPopupName(NULL),
    m_fHealthParametric(0.0f),
    m_fNearDeathParametric(0.0f),
    m_fHealth1FSFXMinStrength(0.0f),
    m_fHealth2FSFXMinStrength(0.0f),
    m_fHealth1FSFXMaxStrength(0.0f),
    m_fHealth2FSFXMaxStrength(0.0f),
    m_xAimHelpers(256u),
    m_pxAwarenessMeterInstance(NULL),
    m_fHitScopeIndicatorLifeSpan(1.0f),
    m_fNearMissIndicatorLifeTimer(0.0f),
    m_fNearMissIndicatorLifeSpan(0.5f),
    m_uSearchingPartImageHash(0u),
    m_uReviveBuddyImageHash(0u),
    m_pxWaveDescription(NULL),
    m_uDescriptionsCount(0u),
    m_bPulseHealth(false),
    m_bMaskNoiseMeterSounds(false)
{
    m_uOwnerGuid = xClient.GetGuid();

    s_bShowAimingHUD = false;
    s_bShowAimReticule = false;
    s_bFadeReticuleOnWeaponUse = false;
    s_uShowGrenadeIndicator = 0u;


    {
        const Asura_Blueprint *pxCameraBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xAE79C325);
        if (pxCameraBlueprint != NULL)
        {
            g_uStandardCamFSFX = pxCameraBlueprint->GetParameterAsHash(0x7A1617D9, 0u);
        }
    }

    const Asura_Blueprint *pxHUDBP = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, 0x94FD5E8F);
    ASURA_ASSERT(pxHUDBP, "Cannot access HUD BP when HUDHandler is contructed.");
    if (pxHUDBP != NULL)
    {
        s_fWeaponsAndAmmoTime = pxHUDBP->GetParameterAsFloat(0xF5B380F4, 6.0f);

        m_fHealthParametric = pxHUDBP->GetParameterAsFloat(0xA2490FC9, 0.0f);
        m_fNearDeathParametric = pxHUDBP->GetParameterAsFloat(0xA9FAB528, 0.0f);


        m_fHealth1FSFXMinStrength = pxHUDBP->GetParameterAsFloat(0x598A663B, 0.0f);
        m_fHealth2FSFXMinStrength = pxHUDBP->GetParameterAsFloat(0xAA34443C, 0.0f);

        m_fHealth1FSFXMaxStrength = pxHUDBP->GetParameterAsFloat(0x81EB334D, 0.0f);
        m_fHealth2FSFXMaxStrength = pxHUDBP->GetParameterAsFloat(0xD295114E, 0.0f);

        s_fObjectivesDisplayTimer = pxHUDBP->GetParameterAsFloat(0xBD04B588, 5.0f);
        s_fMaxObjectiveInfoVisibilityTime = pxHUDBP->GetParameterAsFloat(0xC877DA1E, 1.0f);

        s_fAwarenessMeterOffset_Standing = pxHUDBP->GetParameterAsFloat(0x426FD8F2, 1.0f);
        s_fAwarenessMeterOffset_Crouched = pxHUDBP->GetParameterAsFloat(0x72D6987F, 0.5f);
        s_fAwarenessMeterOffset_Prone = pxHUDBP->GetParameterAsFloat(0x99A4DE3E, 0.3f);

        s_fMaxAwarenessMeterAngle = pxHUDBP->GetParameterAsFloat(0x98CF8DED, 10.0f);
        s_fAwarenessMeterInterTime = pxHUDBP->GetParameterAsFloat(0x8B2BD88B, 1.0f);
        s_fMaxCameraAngleBeforeInterp = pxHUDBP->GetParameterAsFloat(0xC55E575, 14.0f);
        s_fMinCameraAngleBeforeInterp = pxHUDBP->GetParameterAsFloat(0x7CC011E3, 12.5f);

        s_fCoopAmmoIndicatorFar = pxHUDBP->GetParameterAsFloat(0xB72C1B68, 20.0f);
        s_fCoopAmmoIndicatorNear = pxHUDBP->GetParameterAsFloat(0x2E5B01F7, 5.0f);

        s_fMaxCrosshairSpread = pxHUDBP->GetParameterAsFloat(0xF3F55DAB, 0.3491f);

        m_uSearchingPartImageHash = pxHUDBP->GetParameterAsHash(0xBFBF2A34, 0u);
        m_uReviveBuddyImageHash = pxHUDBP->GetParameterAsHash(0xDC612B8, 0u);

        s_fWaveDescriptionDisplayTime = pxHUDBP->GetParameterAsFloat(0x23AF7613, 5.0f);
        s_fRoundStatsDisplayTime = pxHUDBP->GetParameterAsFloat(0x7A375A1B, 2.0f);

        s_uRemainingAIDisplayCounter = pxHUDBP->GetParameterAsInt(0xD78104CD, 10);

        s_fBombingRunObjectiveDisplayRange = pxHUDBP->GetParameterAsFloat(0xFD5B1B87, 100.0f);

        s_uSoundType_BuddyDown = pxHUDBP->GetParameterAsHash(0x5F6BC6C3, 0u);
        s_uSoundType_BuddyDownLoop = pxHUDBP->GetParameterAsHash(0x3F109080, 0u);
        s_uSoundType_BuddyRevived = pxHUDBP->GetParameterAsHash(0x4AEB9736, 0u);

        const float fMinDistanceForShotScore = pxHUDBP->GetParameterAsFloat(0xAC6B6D13, 100.0f);
        const float fShotMovementSpeedThreshold = pxHUDBP->GetParameterAsFloat(0x1C34C14D, 2.0f);
        Sniper2_HUD_ShotScoreTracker::SetShotThreshold(fMinDistanceForShotScore);
        Sniper2_HUD_ShotScoreTracker::SetMovementSpeedThreshold(fShotMovementSpeedThreshold);

        if (s_fMaxCrosshairSpread == 0.0f)
        {
            s_fMaxCrosshairSpread = 0.3491f;
            ASURA_ASSERT(false, "Max crosshair spread is set to zero in BP, defaulting to 0.3491");
        }
    }

    s_fAwarenessMeterInterTimer = 0.0f;
    s_fWeaponsAndAmmoDisplayTimer = 0.0f;
    s_bDisplayWeaponsAndAmmo = false;
    s_bShowAwareness = true;

    m_pxAwarenessMeterInstance = new Asura_Skin_Instance;
    m_pxAwarenessMeterInstance->SetSkinAndAnimID(0x81EFD14, 0u, 0, 0.0f);

    s_pxHUDHandler = this;

    Sniper2_ClientEntity_ObjectiveMarker::SetPositionUpdateCallback(UpdateMarkerPositions);

    m_xHitIndicators.Reserve(16u);
    Sniper2_Actor_AwarenessMeter::Create(m_uOwnerGuid, 8u);
    Sniper2_Actor_HUDPromptHandler::Create();

    m_wszRewardPopupProgress[0] = 0;

    SetHUDEnabled(true, GUIMENU_ID_HUD);

    s_fObjectiveOffset = 0.0f;

    s_fDeathFadeMenuTimer = 0.0f;

    s_bCarryingPart = false;
    s_bDisplaySearchProgressBar = false;
    s_bIsPlacingPart = false;
    s_bDisplayRemainingEnemies = false;
    s_bDisplayRoundStats = false;
    s_bDisplayWaveDescription = false;
    s_bDisplayBleedoutTimer = false;
    s_bDisplayResuscitationProgress = false;
    s_bRifleZoomToggled = false;
    s_bDisplayWindMeter = true;
    s_bDisplayShotScore = false;
    s_bDisplayPetalGraph = false;
    s_bWaveComplete = false;
    s_iWaveNumber = 0;

    s_uCached_LocalPlayerSessionKills = 0u;
    s_bLocalPlayerSessionKillsChanged = false;

    Sniper2_HUD_Scope::ResetDisplayConditions();


    const Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(OBJECTIVE_INDICATOR_POSITION_SMALL, 8u, false, true);
    if (pxRootObject != NULL)
    {
        g_fCachedObjectiveIndicatorAlpha = pxRootObject->GetColour().m_fA;
    }


































}
#if 0 // WIP // match: 0x016F3AD0
// Sniper2_Actor_HUDHandler::~Sniper2_Actor_HUDHandler
Sniper2_Actor_HUDHandler::~Sniper2_Actor_HUDHandler()
{
    // pdbx: partial lift (1 of 67 instructions unrecognised)
    if (m_pxAwarenessMeterInstance != NULL) {
        if (m_pxAwarenessMeterInstance != NULL) {
            m_pxAwarenessMeterInstance->~Asura_Skin_Instance();
            // unrec +0x0079: mov dword ptr [ebp - 0xf4], eax
        } else {
        }
        m_pxAwarenessMeterInstance = NULL;
    }
    if (Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        if (Sniper2_Actor_HUDHandler::s_pxHUDHandler == this) {
            Sniper2_Actor_AwarenessMeter::Release();
            Sniper2_Actor_HUDPromptHandler::Shutdown();
            Sniper2_Actor_HUDHandler::s_pxHUDHandler = NULL;
            Sniper2_Actor_HUDHandler::SetHUDEnabled(false, GUIMENU_ID_MAX);
        }
        if (m_pxWaveDescription != NULL) {
            operator delete[](m_pxWaveDescription);
        }
        if (Sniper2_Actor_HUDHandler::s_iBuddyDownLoopSoundHandle != -1) {

            Asura_Sound_Event_System::Stop(Sniper2_Actor_HUDHandler::s_iBuddyDownLoopSoundHandle, -1.0f, true);
        }

        Sniper2_Actor_HUDHandler::s_bPlayedDownSound = false;
        Sniper2_Actor_HUDHandler::s_bPlayedRevivedSound = false;

        Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.Release();
    }
} // pdbx: the closing brace's line entry is line 526
#endif // WIP
// match: 0x016F3C90
// Sniper2_Actor_HUDHandler::GetScreenCoordinatesFrom3DPosition
Asura_Vector_2 Sniper2_Actor_HUDHandler::GetScreenCoordinatesFrom3DPosition(Asura_Vector_3 &xTargetPosition) const
{
    Asura_Vector_2 xScreenPos;
    Asura_Camera::ProjectWorldCoordsToScreenSpace(xTargetPosition, true);
    xScreenPos.x = xTargetPosition.x;
    xScreenPos.y = xTargetPosition.y;
    return xScreenPos;
} // pdbx: the closing brace's line entry is line 537
// match: 0x016F3D60
// Sniper2_Actor_HUDHandler::SetCanNotChangeStance
void Sniper2_Actor_HUDHandler::SetCanNotChangeStance(unsigned int uStance)
{
    // pdbx: partial lift (3 of 23 instructions unrecognised)
    unsigned int u;
    u = 0u;
    for (; u < 4u; u = u + 1) {
        // unrec +0x003E: mov byte ptr [eax + 0x1e67bd8], 0
        // unrec +0x0048: mov byte ptr [eax + 0x1e67bdc], 0
    }
    // unrec +0x0054: mov byte ptr [eax + 0x1e67bd8], 1
    if (m_fNoStanceChangeIconTimer == 0.0f) {
        m_fNoStanceChangeIconTimer = 2.0f;
    }
} // pdbx: the closing brace's line entry is line 552
// match: 0x016F3E10
// Sniper2_Actor_HUDHandler::SetStance
void Sniper2_Actor_HUDHandler::SetStance(unsigned int uStance)
{
    // pdbx: partial lift (5 of 21 instructions unrecognised)
    bool bCanDisplay;
    unsigned int u;
    bCanDisplay = true;
    u = 0u;
    for (; u < 4u; u = u + 1) {
        // unrec +0x0042: mov byte ptr [eax + 0x1e67bdc], 0
        // unrec +0x004C: movzx ecx, byte ptr [eax + 0x1e67bd8]
        // unrec +0x0053: test ecx, ecx
        // unrec +0x0055: je 0x16f3e6b
        bCanDisplay = false;
    }
    if (bCanDisplay) {
        // unrec +0x0068: mov byte ptr [eax + 0x1e67bdc], 1
    }
} // pdbx: the closing brace's line entry is line 572
#if 0 // WIP // match: 0x016F3EB0
// Sniper2_Actor_HUDHandler::Update
void Sniper2_Actor_HUDHandler::Update()
{
    // pdbx: partial lift (44 of 510 instructions unrecognised)
    float fCachedObjectiveOffet;
    const Sniper2_Inventory_Item *pxItem;
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurWeapon;
    unsigned int uNumKills;
    const int iRemainingHostileAI;
    const Asura_ClientEntity_Objective *pxObjective;
    unsigned int u;
    const Asura_ClientEntity_Objective *pxNewObjective;
    const Sniper2_AmmoType *pxAmmo;
    const Asura_Blueprint *pxWeaponBP;
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurRifle;
    Asura_Camera::GetViewingArea();
    m_fWidth = (float)Asura_Viewport::GetWidth() * Asura_Camera::GetViewingArea()->m_fWidth;
    Asura_Camera::GetViewingArea();
    m_fHeight = (float)Asura_Viewport::GetHeight() * Asura_Camera::GetViewingArea()->m_fHeight;
    Sniper2_Actor_HUDPromptHandler::Update();
    if (Sniper2_Settings::IsMultiPlayer()) {
        if (Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY) {
            iRemainingHostileAI = Sniper2_Multiplayer_Game::GetRemainingHostileAI();
            if (iRemainingHostileAI <= 0) {
                Sniper2_Actor_HUDHandler::s_bDisplayRemainingEnemies = false;
            } else {
                if (iRemainingHostileAI <= Sniper2_Actor_HUDHandler::s_uRemainingAIDisplayCounter) {
                    Sniper2_Actor_HUDHandler::s_bDisplayRemainingEnemies = true;
                }
            }
        }
        UpdateIncapacitationAndResuscitation();
        uNumKills = Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_KILLS);
        Sniper2_Actor_HUDHandler::UpdatePlayerKillsTicker(uNumKills);
    }
    if (Sniper2_Actor_HUDHandler::s_bHUDEnabled) {
        Sniper2_HUD_ShotScoreTracker::Update();

        if (Asura_Render::GetCutsceneHasCameraControl()) {

            Sniper2_Actor_HUDHandler::s_bClosedForCutscene = true;
            Sniper2_Actor_HUDHandler::SetHUDEnabled(false, GUIMENU_ID_MAX);
        }

        Sniper2_Actor_HUDHandler::s_bShowNoStanceChangeIcon = m_fNoStanceChangeIconTimer != 0.0f;
        m_fNoStanceChangeIconTimer = Asura_Maths::Max<float>(0.0f, m_fNoStanceChangeIconTimer - Asura_Timers::GetGameTimeSlice());
        if (!Sniper2_Actor_HUDHandler::s_bShowNoStanceChangeIcon) {

            u = 0u;
            for (; u < 4u; u = u + 1) {
                // unrec +0x01C0: mov byte ptr [eax + 0x1e67bd8], 0
            }
        }

        pxObjective = Asura_ClientEntity_Objective::FindEntity(Sniper2_Collection_RenderedObjectives::GetCurrentObjective());
        if (pxObjective != NULL) {
            // unrec +0x01E3: mov ecx, dword ptr [eax + 4]
            // unrec +0x01E6: mov edx, dword ptr [ecx + 4]
            // unrec +0x01EC: lea ecx, [eax + edx + 4]
            // unrec +0x01F0: call 0xae9578
            // unrec +0x01F5: movzx ecx, al
            // unrec +0x01F8: test ecx, ecx
            // unrec +0x01FA: je 0x16f40ee
            if (pxObjective->IsReady()) {
                if (Sniper2_Collection_RenderedObjectives::GetCurrentBreadcrumb() != pxObjective->GetCurrentVolumeMarker()) {
                    Sniper2_Actor_HUDHandler::RegisterObjectiveIndicatorsForDisplay(true);
                    Sniper2_Collection_RenderedObjectives::SetCurrentBreadcrumb(pxObjective->GetCurrentVolumeMarker());
                }
            } else {
                Asura_List_ConstIt<Asura_ClientEntity_Objective> xIt(Asura_ClientEntity_Objective::GetSortedList());
                for (; !xIt.Done(); xIt.Next()) {
                    pxNewObjective = xIt.GetCurrent();
                    if (pxNewObjective->HasBreadcrumbs()) {
                        // unrec +0x0282: mov ecx, dword ptr [eax + 4]
                        // unrec +0x0285: mov edx, dword ptr [ecx + 4]
                        // unrec +0x028B: lea ecx, [eax + edx + 4]
                        // unrec +0x028F: call 0xae9578
                        // unrec +0x0294: movzx ecx, al
                        // unrec +0x0297: test ecx, ecx
                        // unrec +0x0299: je 0x16f4178
                        if (pxNewObjective->IsReady()) {
                            // unrec +0x02AD: mov ecx, dword ptr [eax + 4]
                            // unrec +0x02B0: mov edx, dword ptr [ecx + 4]
                            // unrec +0x02B6: lea ecx, [eax + edx + 4]
                            // unrec +0x02BA: call 0xb249d4
                            // unrec +0x02BF: push eax
                            // unrec +0x02C0: call 0xafc173
                        }
                    }
                }
            }
            if (Sniper2_Actor_HUDHandler::s_bDisplayWaveDescription) {
                Sniper2_Actor_HUDHandler::s_fWaveDescriptionDisplayTimer = Asura_Timers::GetGameTimeSlice() + Sniper2_Actor_HUDHandler::s_fWaveDescriptionDisplayTimer;
                if (Sniper2_Actor_HUDHandler::s_fWaveDescriptionDisplayTimer >= Sniper2_Actor_HUDHandler::s_fWaveDescriptionDisplayTime) {
                    Sniper2_Actor_HUDHandler::s_bDisplayWaveDescription = false;
                }
            }
            if (Sniper2_Actor_HUDHandler::s_bDisplayRoundStats) {
                Sniper2_Actor_HUDHandler::s_fRoundStatsDisplayTimer = Asura_Timers::GetGameTimeSlice() + Sniper2_Actor_HUDHandler::s_fRoundStatsDisplayTimer;
                if (Sniper2_Actor_HUDHandler::s_fRoundStatsDisplayTimer >= Sniper2_Actor_HUDHandler::s_fRoundStatsDisplayTime) {
                    Sniper2_Actor_HUDHandler::s_bDisplayRoundStats = false;
                    Sniper2_Actor_HUDHandler::s_fRoundStatsDisplayTimer = 0.0f;
                }
            }
            // unrec +0x0342: jmp 0x16f421e
            if (!Asura_Render::GetCutsceneHasCameraControl() && Sniper2_Actor_HUDHandler::s_bClosedForCutscene) {
                Sniper2_Actor_HUDHandler::s_bClosedForCutscene = false;
                Sniper2_Actor_HUDHandler::SetHUDEnabled(true, GUIMENU_ID_HUD);
            }
            UpdateAIMReticule();
            UpdateGrenadeIndicator();
            UpdateHeartRate();
            UpdateWind();
            UpdateHitIndicator();
            UpdateNearMissIndicator();
            UpdateAimingAid();
            UpdateRewardPopup();
            UpdateFSFX();
            // unrec +0x03C8: mov eax, dword ptr [edx + 4]
            // unrec +0x03CB: mov ecx, dword ptr [eax + 8]
            // unrec +0x03D4: mov eax, dword ptr [edx + 4]
            // unrec +0x03D7: mov edx, dword ptr [eax + 8]
            // unrec +0x03E0: lea edx, [eax + edx + 4]
            // unrec +0x03EA: mov eax, dword ptr [eax + ecx + 4]
            // unrec +0x03F0: mov ecx, edx
            // unrec +0x03F2: mov edx, dword ptr [eax + 0x40]
            // unrec +0x03F5: call edx
            // unrec +0x0404: fstp dword ptr [ebp - 0x1c4]
            // unrec +0x040A: call 0xb21c20
            // unrec +0x040F: fdivr dword ptr [ebp - 0x1c4]
            // unrec +0x0415: fstp dword ptr [0x1e67c00]
            g_iCurScopeHUDIndex = -1;
            pxCurWeapon = m_xOwner.GetCurrentWeapon();
            if (pxCurWeapon != NULL) {
                if (pxCurWeapon->GetWeaponType() != SNIPER2_WT_BINS) {
                    Sniper2_Actor_HUDHandler::s_uRemainingAmmoInClip = pxCurWeapon->GetCurrentAmmoQuantity();
                    pxAmmo = pxCurWeapon->GetAmmoTypePtr();
                    if (pxAmmo != NULL) {
                        if (pxAmmo->GetUnlimited()) {
                            Sniper2_Actor_HUDHandler::s_uRemainingAmmo = 10000u;
                        } else {
                            Sniper2_Actor_HUDHandler::s_uRemainingAmmo = pxAmmo->GetAmmoQuantity();
                        }

                    } else {

                        Sniper2_Actor_HUDHandler::s_uRemainingAmmo = 0u;
                    }
                }


                if (pxCurWeapon->GetWeaponType() == SNIPER2_WT_RIFLE) {

                    pxCurRifle = pxCurWeapon;
                    pxWeaponBP = pxCurRifle->GetBlueprint();
                    if (pxWeaponBP != NULL) {

                        g_iCurScopeHUDIndex = pxWeaponBP->GetParameterAsInt(0x1E2CC08F, -1);
                    }

                    if (pxCurRifle->IsUsing(true)) {
                        if (pxCurRifle->GetCurrentUsageType() == 3u) {
                            Sniper2_Actor_HUDHandler::s_bRifleShotFired = true;

                        } else {

                            Sniper2_Actor_HUDHandler::s_bRifleShotFired = false;
                        }

                        if (!Sniper2_Actor_HUDHandler::s_bRifleShotFired) {
                            if (Sniper2_Actor_HUDHandler::s_uRemainingAmmoInClip <= 2u) {
                                Sniper2_HUD_Scope::DisplayAmmo(Sniper2_Actor_HUDHandler::s_uRemainingAmmoInClip <= 2u);
                            }



                            CalculateHUDDisplayConditions();

                            pxItem = m_xOwner.GetCurrentItem();
                            if (pxItem != NULL) {

                                Sniper2_Actor_HUDHandler::s_uRemainingItems = pxItem->GetCurrentQuantity();
                                Sniper2_Actor_HUDHandler::s_wszItemName = pxItem->GetItemName();
                                Sniper2_Actor_HUDHandler::s_uItemImageHash = pxItem->GetItemImageHash();

                            } else {

                                Sniper2_Actor_HUDHandler::s_uRemainingItems = 0u;
                                Sniper2_Actor_HUDHandler::s_wszItemName = NULL;
                            }

                            Asura_AVector3 xPlayerAimDirection;
                            m_xOwner.GetAimDirection(xPlayerAimDirection);
                            Asura_Vector_3 xPlayerDirection(xPlayerAimDirection);
                            xPlayerDirection.y = 0.0f;

                            Asura_Vector_2 xDir(-xPlayerDirection.x, xPlayerDirection.z);
                            Sniper2_Actor_HUDHandler::s_fPlayerFacingAngle = Asura_Maths::ArcTangent(xDir.x, xDir.y);

                            fCachedObjectiveOffet = Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.GetCurrentOffset();
                            Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.UpdateRenderedObjective();
                            // unrec +0x06C8: fxch st(1)
                            // unrec +0x06CA: fucompi st(1)
                            // unrec +0x06CC: fstp st(0)
                            // unrec +0x06CE: lahf
                            // unrec +0x06CF: test ah, 0x44
                            // unrec +0x06D2: jnp 0x16f4594
                            Sniper2_Actor_HUDHandler::s_fObjectiveInfoVisibilityTimer = 0.0f;
                            // unrec +0x06EE: push ecx
                            // unrec +0x06EF: fstp dword ptr [esp]
                            // unrec +0x06F2: call 0xb01ed9
                            if (!Sniper2_Actor_HUDHandler::s_bDisplayObjectiveInfo) {
                                if (Sniper2_Actor_HUDHandler::s_bDisplayObjectiveIndicators) {
                                    if (Sniper2_Actor_HUDHandler::s_fObjectivesDisplayTimer >= Sniper2_Actor_HUDHandler::s_fCurrentObjectiveIndicatorDisplayTime && Sniper2_Actor_HUDHandler::s_fCurrentObjectiveIndicatorDisplayTime > 0.0f) {


                                        Sniper2_Actor_HUDHandler::s_fCurrentObjectiveIndicatorDisplayTime = Sniper2_Actor_HUDHandler::s_fCurrentObjectiveIndicatorDisplayTime - Asura_Timers::GetGameTimeSlice();
                                    } else {
                                        if (0.0f < Sniper2_Actor_HUDHandler::s_fCurrentObjectiveIndicatorDisplayTime) {
                                            if (Sniper2_Actor_HUDHandler::s_bDisplayObjectiveInfo) {
                                                if (!Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.CanRenderObjectives()) {
                                                    Sniper2_Actor_HUDHandler::s_bDisplayObjectiveInfo = false;
                                                    Sniper2_Actor_HUDHandler::s_bDisplayObjectiveIndicators = false;
                                                    Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.Clear();
                                                }
                                            }

                                            if (m_xOwner.IsProned()) {

                                                SetStance(1u);
                                                return;
                                            }
                                            if (m_xOwner.IsCrouching()) {
                                                SetStance(0u);

                                                return;
                                            }
                                            SetStance(2u);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 818
#endif // WIP
// match: 0x016F4DB0
// Sniper2_Actor_HUDHandler::SetActionPromptIndex
void Sniper2_Actor_HUDHandler::SetActionPromptIndex(unsigned int uIndex, unsigned int uCoverIndex)
{
    Sniper2_Actor_HUDHandler::s_uActionPromptToShow = Sniper2_Actor_HUDPromptHandler::GetPromptIDFromMove(uIndex);
    Sniper2_Actor_HUDPromptHandler::AddActionPromptForMove(uIndex, NULL, 999u);
    Sniper2_Actor_HUDPromptHandler::AddActionPromptForMove(uCoverIndex, NULL, 999u);






}
// match: 0x016F4E40
// Sniper2_Actor_HUDHandler::UpdateHeartRate
void Sniper2_Actor_HUDHandler::UpdateHeartRate()
{
    // pdbx: partial lift (16 of 153 instructions unrecognised)
    const Sniper2_Actor_HeartRateHandler *pxHeartRateHandler;
    const Sniper2_Actor_InputHandler *pxInputHandler;
    float fBeatsPerSecond;
    static float fMaxFlashesPerSecond;
    float xAngle;
    float fBlinkRate;
    float fTime;
    float fOutput;
    pxHeartRateHandler = m_xOwner.GetHeartRateHandler();
    if (pxHeartRateHandler != NULL) {
        Sniper2_Actor_HUDHandler::s_bHeartBeat = pxHeartRateHandler->ShouldHeartBeat();
        // unrec +0x0050: fnstcw word ptr [ebp - 0x146]
        // unrec +0x0056: movzx eax, word ptr [ebp - 0x146]
        // unrec +0x005D: or eax, 0xc00
        // unrec +0x0062: mov dword ptr [ebp - 0x14c], eax
        // unrec +0x0068: fldcw word ptr [ebp - 0x14c]
        // unrec +0x006E: fistp qword ptr [ebp - 0x154]
        // unrec +0x0074: fldcw word ptr [ebp - 0x146]
        // unrec +0x007A: mov eax, dword ptr [ebp - 0x154]
        // unrec +0x0080: mov dword ptr [0x1e67bd4], eax
        if (pxHeartRateHandler->CanEmptyLung()) {
            Sniper2_Actor_HUDHandler::s_bEmptyLung = true;
        } else {
            Sniper2_Actor_HUDHandler::s_bEmptyLung = false;
        }
        pxInputHandler = m_xOwner.GetInputHandler();
        if (pxInputHandler != NULL) {
            if (pxInputHandler->IsScoped() && !Sniper2_Actor_HUDHandler::s_bEmptyLung) {
                if (pxHeartRateHandler->IsHit()) {
                    m_bPulseHealth = true;
                }
            } else {
                m_bPulseHealth = false;
            }
            if (Sniper2_FrontEnd_InGame::IsScopeMenuOpen(false)) {
                // unrec +0x011E: mov eax, dword ptr [edx + 4]
                // unrec +0x0121: mov ecx, dword ptr [eax + 8]
                // unrec +0x012A: lea ecx, [edx + ecx + 4]
                // unrec +0x012E: call 0xb040d5
                // unrec +0x0133: movzx eax, al
                // unrec +0x0136: test eax, eax
                // unrec +0x0138: jne 0x16f4fd4
                fBeatsPerSecond = m_xOwner.GetHeartRateHandler()->GetHeartRate() / 60.0f;
                Sniper2_Actor_HUDHandler::s_fHeartRateAnimTimer = Asura_Timers::GetGameTimeSlice() * fBeatsPerSecond + Sniper2_Actor_HUDHandler::s_fHeartRateAnimTimer;
                if (Sniper2_Actor_HUDHandler::s_fHeartRateAnimTimer > 1.0f) {
                    Sniper2_Actor_HUDHandler::s_fHeartRateAnimTimer = Sniper2_Actor_HUDHandler::s_fHeartRateAnimTimer - 1.0f;
                }
            } else {
                if (Sniper2_Actor_HUDHandler::s_fHeartRateAnimTimer != 0.0f) {
                    Sniper2_Actor_HUDHandler::s_fHeartRateAnimTimer = 0.0f;
                }
            }
            if (m_bPulseHealth) {
                fBlinkRate = fMaxFlashesPerSecond;
                fTime = Asura_Timers::GetLocalScaledTime();
                fBlinkRate = 2.0f * Pi * fBlinkRate;
                xAngle = fTime * fBlinkRate;
                fOutput = Asura_Maths::Sine(xAngle);
                if (fOutput >= 0.0f) {
                    Sniper2_Actor_HUDHandler::s_bHeartBeatOn = true;
                } else {
                    Sniper2_Actor_HUDHandler::s_bHeartBeatOn = false;
                }
            } else {
                Sniper2_Actor_HUDHandler::s_bHeartBeatOn = true;
            }

            Sniper2_Actor_HUDHandler::s_bCanEmptyLungModifier = pxHeartRateHandler->CanEmptyLung();
            Sniper2_Actor_HUDHandler::s_bCanTargetAssistModifier = pxHeartRateHandler->CanTargetAssist();
            Sniper2_Actor_HUDHandler::s_bCanFocusTimeModifier = pxHeartRateHandler->CanFocusTime();

            if (Sniper2_Actor_HUDHandler::s_fEmptyLungSaturateAtDuration > 0.0f) {

                Sniper2_Actor_HUDHandler::s_fEmptyLungDurationParametric = Asura_Maths::ClampToRange<float>(pxHeartRateHandler->GetEmptyLungDuration() / Sniper2_Actor_HUDHandler::s_fEmptyLungSaturateAtDuration, 0.0f, 1.0f);

            }
        }
    }
} // pdbx: the closing brace's line entry is line 925
// match: 0x016F53F0
// Sniper2_Actor_HUDHandler::UpdateWind
void Sniper2_Actor_HUDHandler::UpdateWind()
{
    // pdbx: partial lift (3 of 108 instructions unrecognised)
    float fWindDP;
    float fHUDWindIndicator;
    float fMaxWindSpeed;
    if (Sniper2_Settings::IsWindEnabled()) {
        if (Sniper2_ClientEntity_Affector_Wind::GetAffectorInstance()) {
            Sniper2_Actor_HUDHandler::s_bDisplayWindMeter = true;
            Asura_Vector_3 xWindVelocity(Sniper2_ClientEntity_Affector_Wind::GetVelocity());
            Asura_Vector_3 xWindDirection(xWindVelocity);
            m_fWindSpeedForPlayer = xWindDirection.Normalise();
            Asura_AVector3 xAimDirection;
            m_xOwner.GetAimDirection(xAimDirection);
            Asura_Vector_3 xForward(xAimDirection);
            xForward.y = 0.0f;
            Asura_Matrix_3x3 xOri;
            Asura_Maths::OrientationFromDirection(xOri, xForward);

            Asura_Vector_3 xRight(xOri.e11, xOri.e21, xOri.e31);




            fWindDP = xRight * xWindDirection;
            m_fWindSpeedForPlayer = m_fWindSpeedForPlayer * fWindDP;

            fMaxWindSpeed = Sniper2_ClientEntity_Affector_Wind::GetMaxWindSpeed();

            fHUDWindIndicator = 0.5f;

            if (fMaxWindSpeed > 0.0f) {

                fHUDWindIndicator = m_fWindSpeedForPlayer / fMaxWindSpeed;
                fHUDWindIndicator = fHUDWindIndicator * 0.5f;
                fHUDWindIndicator = fHUDWindIndicator + 0.5f;
            }

            Sniper2_Actor_HUDHandler::s_fWindSpeed = fHUDWindIndicator;



            // unrec +0x01C9: comisd xmm0, xmmword ptr [0x1a05360]
            // unrec +0x01D1: jbe 0x16f55d5
            Sniper2_Actor_HUDHandler::s_fWindDirection = 1.0f;
            // unrec +0x01E3: jmp 0x16f560d
            if (0.5 > Sniper2_Actor_HUDHandler::s_fWindSpeed) {

                Sniper2_Actor_HUDHandler::s_fWindDirection = -1.0f;

            } else {

                Sniper2_Actor_HUDHandler::s_fWindDirection = 0.0f;
            }

            return;
        }
    }
    Sniper2_Actor_HUDHandler::s_bDisplayWindMeter = false;
}
// match: 0x016F5800
// Sniper2_Actor_HUDHandler::UpdateAwarenessMeterColour
unsigned int Sniper2_Actor_HUDHandler::UpdateAwarenessMeterColour(const Sniper2_ClientEntity_PhysicalObject &xAttacker, float fMaxVisionTimer)
{
    float fWeight;
    float fR;
    float fB;
    float fA;
    float fG;
    fWeight = xAttacker.GetCurrentAIVisionTimer(Sniper2_Game_Core::GetPlayerGuid()) / fMaxVisionTimer;
    fR = 1.0f;
    fG = Asura_Maths::Lerp(0.0f, 1.0f, fWeight);
    fB = 0.0f;
    fA = 1.0f;
    Asura_RGBA xCurrentAwarenessColour(fR, fG, fB, fA);
    return xCurrentAwarenessColour.ToUIntRGBA(false);
} // pdbx: the closing brace's line entry is line 1003
#if 0 // WIP // match: 0x016F5B70
// Sniper2_Actor_HUDHandler::CalculateHUDDisplayConditions
void Sniper2_Actor_HUDHandler::CalculateHUDDisplayConditions()
{
    // pdbx: partial lift (1 of 104 instructions unrecognised)
    const Sniper2_Inventory_Item *pxItem;
    const Sniper2_InventoryWeapon_RangedWeapon &xWeapon;
    pxItem = m_xOwner.GetCurrentWeapon();
    if (pxItem != NULL) {
        if (!pxItem->GetItemType()) {
            xWeapon = *pxItem;
            if (xWeapon.IsPrimaryWeapon()) {
                if (Sniper2_Actor_HUDHandler::s_uRemainingAmmo == 0u) {
                    if (Sniper2_Actor_HUDHandler::s_uRemainingAmmoInClip != 0u) {
                        if (!xWeapon.IsReloading()) {
                            if (!xWeapon.IsUsing(false)) {
                                if (Sniper2_Actor_HUDHandler::s_uRemainingAmmoInClip == 0u) {
                                    Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoDisplayTimer = 0.0f;
                                    Sniper2_Actor_HUDHandler::s_bDisplayWeaponsAndAmmo = true;
                                }
                                // unrec +0x00C5: jmp 0x16f5c5f
                                if (xWeapon.IsUsing(false)) {
                                    Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoDisplayTimer = 0.0f;
                                    Sniper2_Actor_HUDHandler::s_bDisplayWeaponsAndAmmo = true;
                                }



                                pxItem = m_xOwner.GetCurrentItem();
                                if (pxItem != NULL) {

                                    if (pxItem->GetItemType() == SNIPER2_INVENTORYITEMTYPE_PROJECTILE) {

                                        if (pxItem->IsUsing(false)) {

                                            Sniper2_Actor_HUDHandler::s_bDisplayWeaponsAndAmmo = true;
                                        }
                                    }
                                }


                                if (Sniper2_Actor_HUDHandler::s_bDisplayWeaponsAndAmmo && Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoTime > Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoDisplayTimer) {

                                    Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoDisplayTimer = Asura_Timers::GetGameTimeSlice() + Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoDisplayTimer;

                                    if (Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoDisplayTimer >= Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoTime) {

                                        Sniper2_Actor_HUDHandler::s_bDisplayWeaponsAndAmmo = false;



                                        if (Sniper2_Actor_HUDHandler::s_uRemainingAmmo == 0u) {
                                            if (Sniper2_Actor_HUDHandler::s_uRemainingAmmoInClip != 0u) {
                                                Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoDisplayTimer = 0.0f;
                                            }




                                            if (Sniper2_Actor_HUDHandler::s_bDisplayPetalGraph && Sniper2_Actor_HUDHandler::s_fPetalGraphDisplayTime > Sniper2_Actor_HUDHandler::s_fPetalGraphDisplayTimer) {

                                                Sniper2_Actor_HUDHandler::s_fPetalGraphDisplayTimer = Asura_Timers::GetGameTimeSlice() + Sniper2_Actor_HUDHandler::s_fPetalGraphDisplayTimer;

                                                if (Sniper2_Actor_HUDHandler::s_fPetalGraphDisplayTimer >= Sniper2_Actor_HUDHandler::s_fPetalGraphDisplayTime) {

                                                    Sniper2_Actor_HUDHandler::s_bDisplayPetalGraph = false;

                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1077
#endif // WIP
// match: 0x016F5DE0
// Sniper2_Actor_HUDHandler::ShouldHudBeDisplayed
bool Sniper2_Actor_HUDHandler::ShouldHudBeDisplayed()
{
    if (!Asura_Render::GetCutsceneHasCameraControl()) {
        if (!m_xOwner.IsRagdoll()) {
            if (!Sniper2_Settings::GetIsGameEnding()) {
                return true;
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1090
// match: 0x016F5E80
// Sniper2_Actor_HUDHandler::HandleObjectiveChanged
void Sniper2_Actor_HUDHandler::HandleObjectiveChanged(const Asura_ClientEntity_Objective *pxObjective, bool bCreated, unsigned int uCurrentState, unsigned int uPreviousState, unsigned int uCurrentValue, unsigned int uPreviousValue)
{
    const Asura_Blueprint *pxHUDBP;
    static unsigned char ucIgnore;
    unsigned int uMaxObjectivesDisplayed;
    const Asura_Sound_Event *pxEvent;
    bool bUpdate;
    bool bNewObjective;
    if (!Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.GetMaximumRenderedObjectives()) {
        pxHUDBP = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, 0x94FD5E8F);
        ASURA_ASSERT(pxHUDBP, "Cannot access HUD BP when HUDHandler is contructed.");
        if (pxHUDBP != NULL) {
            uMaxObjectivesDisplayed = pxHUDBP->GetParameterAsUInt(0xA6D89815, 8u);
            Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.Reserve(uMaxObjectivesDisplayed);
            Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveNew = pxHUDBP->GetParameterAsHash(0x4E6C076B, 0u);
            Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveComplete = pxHUDBP->GetParameterAsHash(0xD34BA4E, 0u);
            Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveFailed = pxHUDBP->GetParameterAsHash(0xFF8F5E92, 0u);
        }
    }
    if (pxObjective->CanDisplay()) {
        if (uCurrentState != 1u) {
            if (uCurrentState == 2u) {
                if (!pxObjective->IsUpdatingTimer()) {
                    if (bCreated) {
                        if (pxObjective->GetObjectiveText()) {
                            if (!pxObjective->IsComplete()) {
                                Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.AddRenderedObjective(pxObjective, Sniper2_Actor_HUDHandler::SortObjective, pxObjective->IsComplete() == pxObjective->IsComplete(), false);
                            }
                        }
                        pxEvent = Asura_Sound_Event_Storage::FindEvent(Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveNew);
                        if (pxEvent != NULL) {
                            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
                        }
                        return;
                    }
                    if (pxObjective->GetObjectiveText()) {
                        bNewObjective = false;
                        bUpdate = false;
                        if (uPreviousState == 0u && uCurrentState == 1u) {
                            bNewObjective = true;
                        } else {
                            if (uCurrentValue != uPreviousValue && uCurrentState != 2u) {
                            } else {
                            }
                            bUpdate = false;
                        }
                        Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.AddRenderedObjective(pxObjective, Sniper2_Actor_HUDHandler::SortObjective, bNewObjective, bUpdate);
                    }
                    pxEvent = NULL;
                    if (uCurrentState == 2u) {
                        pxEvent = Asura_Sound_Event_Storage::FindEvent(Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveComplete);
                    } else {
                        if (uCurrentState == 3u) {
                            pxEvent = Asura_Sound_Event_Storage::FindEvent(Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveFailed);


                        } else {

                            pxEvent = Asura_Sound_Event_Storage::FindEvent(Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveNew);
                        }
                    }
                    if (pxEvent != NULL) {

                        Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);


                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1173
// match: 0x016F6300
// Sniper2_Actor_HUDHandler::HandleObjectiveTimerChanges
void Sniper2_Actor_HUDHandler::HandleObjectiveTimerChanges(const Asura_ClientEntity_Objective *pxObjective, bool bStarted)
{
    // pdbx: partial lift (6 of 119 instructions unrecognised)
    const Asura_Blueprint *pxHUDBP;
    static unsigned char ucIgnore;
    unsigned int uMaxObjectivesDisplayed;
    const Asura_Sound_Event *pxEvent;
    if (!Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.GetMaximumRenderedObjectives()) {
        pxHUDBP = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, 0x94FD5E8F);
        ASURA_ASSERT(pxHUDBP, "Cannot access HUD BP when HUDHandler is contructed.");
        if (pxHUDBP != NULL) {
            uMaxObjectivesDisplayed = pxHUDBP->GetParameterAsUInt(0xA6D89815, 8u);
            Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.Reserve(uMaxObjectivesDisplayed);
            Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveNew = pxHUDBP->GetParameterAsHash(0x4E6C076B, 0u);
            Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveComplete = pxHUDBP->GetParameterAsHash(0xD34BA4E, 0u);
            Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveFailed = pxHUDBP->GetParameterAsHash(0xFF8F5E92, 0u);
        }
    }
    if (bStarted) {
        if (pxObjective->GetObjectiveText()) {
            Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.AddRenderedObjective(pxObjective, Sniper2_Actor_HUDHandler::SortObjective, false, false);
        }
        pxEvent = Asura_Sound_Event_Storage::FindEvent(Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveNew);
        if (pxEvent != NULL) {
            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
        }
        return;
    }
    // unrec +0x0159: mov ecx, dword ptr [eax + 4]
    // unrec +0x015C: mov edx, dword ptr [ecx + 4]
    // unrec +0x0162: lea ecx, [eax + edx + 4]
    // unrec +0x0166: call 0xb249d4
    // unrec +0x016B: push eax
    // unrec +0x0171: call 0xb16816
    pxEvent = Asura_Sound_Event_Storage::FindEvent(Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveFailed);
    if (pxEvent != NULL) {
        Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
    }
} // pdbx: the closing brace's line entry is line 1217
// match: 0x016F6540
// Sniper2_Actor_HUDHandler::UpdateMarkerPositions
void Sniper2_Actor_HUDHandler::UpdateMarkerPositions(Sniper2_ClientEntity_ObjectiveMarker &xMarker)
{
    Asura_ClientEntity_PhysicalObject *pxAttachedTo;
    Asura_Bounding_Box xAABB;
    pxAttachedTo = Asura_ClientEntity_PhysicalObject::FindEntity(xMarker.GetAttachedEntityGuid());
    if (pxAttachedTo != NULL) {
        pxAttachedTo->GetLineOfSightAABB(xAABB);
        Asura_Vector_3 xNewPostion = xAABB.CalculateCentre();
        xNewPostion.y = xNewPostion.y - 0.5f;
        xMarker.SetPosition(xNewPostion);
    }
} // pdbx: the closing brace's line entry is line 1231
// match: 0x016F6690
// Sniper2_Actor_HUDHandler::SortObjective
int Sniper2_Actor_HUDHandler::SortObjective(const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &xObjective1, const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &xObjective2)
{
    return xObjective1.m_uObjectiveNumber - xObjective2.m_uObjectiveNumber;
} // pdbx: the closing brace's line entry is line 1237
// match: 0x016F66D0
// Sniper2_Actor_HUDHandler::Render
void Sniper2_Actor_HUDHandler::Render()
{
    Asura_Font_System::SetTranslucencyMode(ASURA_TRANSLUCENCY_NORMAL);
    Asura_Camera::GetViewingArea();
    m_fWidth = (float)Asura_Viewport::GetWidth() * Asura_Camera::GetViewingArea()->m_fWidth;
    Asura_Camera::GetViewingArea();
    m_fHeight = (float)Asura_Viewport::GetHeight() * Asura_Camera::GetViewingArea()->m_fHeight;
    Asura_Camera::GetViewingArea();
    m_fLeft = (float)Asura_Viewport::GetWidth() * Asura_Camera::GetViewingArea()->m_fXOffset;
    Asura_Camera::GetViewingArea();
    m_fTop = (float)Asura_Viewport::GetHeight() * Asura_Camera::GetViewingArea()->m_fYOffset;
    m_fRight = m_fLeft + m_fWidth;
    m_fBottom = m_fTop + m_fHeight;
} // pdbx: the closing brace's line entry is line 1253
// match: 0x016F6840
// Sniper2_Actor_HUDHandler::Reset
void Sniper2_Actor_HUDHandler::Reset()
{
} // pdbx: the closing brace's line entry is line 1257
#if 0 // WIP // match: 0x016F6880
// Sniper2_Actor_HUDHandler::GetActorBlueprint
const Asura_Blueprint *Sniper2_Actor_HUDHandler::GetActorBlueprint() const
{
    // pdbx: partial lift (6 of 13 instructions unrecognised)
    // unrec +0x0035: mov eax, dword ptr [edx + 4]
    // unrec +0x0038: mov ecx, dword ptr [eax + 4]
    // unrec +0x0041: lea ecx, [edx + ecx + 4]
    // unrec +0x0045: call 0xaf845b
    // unrec +0x004A: push eax
    // unrec +0x0050: call 0xb0544e
} // pdbx: the closing brace's line entry is line 1267
#endif // WIP
#if 0 // WIP // match: 0x016F6910
// Sniper2_Actor_HUDHandler::GetPlayerBlueprint
const Asura_Blueprint *Sniper2_Actor_HUDHandler::GetPlayerBlueprint() const
{
    // pdbx: partial lift (6 of 13 instructions unrecognised)
    // unrec +0x0035: mov eax, dword ptr [edx + 4]
    // unrec +0x0038: mov ecx, dword ptr [eax + 4]
    // unrec +0x0041: lea ecx, [edx + ecx + 4]
    // unrec +0x0045: call 0xaf845b
    // unrec +0x004A: push eax
    // unrec +0x0050: call 0xb0544e
} // pdbx: the closing brace's line entry is line 1276
#endif // WIP
// match: 0x016F69A0
// Sniper2_Actor_HUDHandler::SetFSFXValue
bool Sniper2_Actor_HUDHandler::SetFSFXValue(const unsigned int uFSFXParameterHash, const float fValue, const float fTime)
{
    return false;
} // pdbx: the closing brace's line entry is line 1290
// match: 0x016F69E0
// Sniper2_Actor_HUDHandler::SetFSFXValue
bool Sniper2_Actor_HUDHandler::SetFSFXValue(const unsigned int uFSFXParameterHash, const unsigned int uValueParameterHash, const unsigned int uTimeParameterHash)
{
    return false;
} // pdbx: the closing brace's line entry is line 1298
// match: 0x016F6A20
// Sniper2_Actor_HUDHandler::ResetFSFXValue
bool Sniper2_Actor_HUDHandler::ResetFSFXValue(const unsigned int uParameterHash)
{
    return false;
} // pdbx: the closing brace's line entry is line 1310
// match: 0x016F6A60
// Sniper2_Actor_HUDHandler::SetHUDEnabled
void Sniper2_Actor_HUDHandler::SetHUDEnabled(const bool bSet, GUIMENU_ID uHUDPageToOpen)
{
    if (bSet) {
        Sniper2_Actor_HUDHandler::s_bHUDEnabled = true;
        if (Sniper2_Actor_HUDHandler::CanEnableHUD()) {
            Sniper2_Actor_HUDHandler::s_bHUDEnabled = true;
            if (uHUDPageToOpen < GUIMENU_ID_MAX) {
                Sniper2_FrontEnd_InGame::RequestInGameScreen(uHUDPageToOpen, false);
            }
        }

        return;
    }
    Sniper2_Actor_HUDHandler::s_bHUDEnabled = false;
    Sniper2_FrontEnd_InGame::ReleaseHUDScreen(true, true);
    Sniper2_FrontEnd_InGame::ReleaseScopeScreen(true, false);
    Sniper2_FrontEnd_InGame::ReleaseBinocularsScreen(true, false);

}
#if 0 // WIP // match: 0x016F6B20
// Sniper2_Actor_HUDHandler::CanEnableHUD
bool Sniper2_Actor_HUDHandler::CanEnableHUD()
{
    const bool bBulletCamActive;
    if (Sniper2_Game_Core::GetPlayer()) {
        bBulletCamActive = Sniper2_Game_Core::GetPlayer()->IsBulletCamActive();
        if (!bBulletCamActive) {
            if (!Asura_Render::GetCutsceneHasCameraControl()) {
            }
        }
    }
    return !Sniper2_Settings::GetIsGameEnding();
} // pdbx: the closing brace's line entry is line 1340
#endif // WIP
// match: 0x016F6BF0
// Sniper2_Actor_HUDHandler::SetInScope
void Sniper2_Actor_HUDHandler::SetInScope(bool bInScope)
{
    Sniper2_Actor_HUDHandler::s_bInScope = bInScope;
    if (Sniper2_Actor_HUDHandler::s_bInScope) {
        Sniper2_FrontEnd_InGame::ReleaseHUDScreen(true, true);
        Sniper2_FrontEnd_InGame::ReleaseBinocularsScreen(true, false);
    }
} // pdbx: the closing brace's line entry is line 1351
// match: 0x016F6C70
// Sniper2_Actor_HUDHandler::SetInBinoculars
void Sniper2_Actor_HUDHandler::SetInBinoculars(bool bInBinoculars)
{
    Sniper2_Actor_HUDHandler::s_bInBinoculars = bInBinoculars;
    if (Sniper2_Actor_HUDHandler::s_bInBinoculars) {
        Sniper2_FrontEnd_InGame::ReleaseHUDScreen(true, false);
        Sniper2_FrontEnd_InGame::ReleaseScopeScreen(true, false);
    }
} // pdbx: the closing brace's line entry is line 1362
// match: 0x016F6CF0
// Sniper2_Actor_HUDHandler::UpdatePlayerKillsTicker
void Sniper2_Actor_HUDHandler::UpdatePlayerKillsTicker(const unsigned int uCurrentKills)
{
    if (uCurrentKills != Sniper2_Actor_HUDHandler::s_uCached_LocalPlayerSessionKills) {
        Sniper2_Actor_HUDHandler::s_uCached_LocalPlayerSessionKills = uCurrentKills;
        Sniper2_Actor_HUDHandler::s_bLocalPlayerSessionKillsChanged = true;
        return;
    }
    Sniper2_Actor_HUDHandler::s_bLocalPlayerSessionKillsChanged = false;
} // pdbx: the closing brace's line entry is line 1376
// match: 0x016F6D50
// Sniper2_Actor_HUDHandler::GetVisualSettingsBlueprint
const Asura_Blueprint *Sniper2_Actor_HUDHandler::GetVisualSettingsBlueprint(const unsigned int uItemHash)
{
    return Asura_Blueprint_System::GetBlueprintByHashID(0xE3810363, uItemHash);
} // pdbx: the closing brace's line entry is line 1381
// match: 0x016F6DB0
// Sniper2_Actor_HUDHandler::AddConsoleCmds
void Sniper2_Actor_HUDHandler::AddConsoleCmds()
{
    if (!Asura_CommandConsole::CmdExists(L"Sniper2.CMD.ActionPromptList")) {
        Asura_CommandConsole::AddCmd(L"Sniper2.HUD.PopulateExplosiveTimer", Sniper2_Actor_HUDHandler::ConsoleCmd_ExplosiveTimer);
        Asura_CommandConsole::AddCmd(L"Sniper2.CMD.HeartRate", Sniper2_Actor_HUDHandler::ConsoleCmd_HeartRate);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RemainingAmmo", Sniper2_Actor_HUDHandler::ConsoleCmd_RemainingAmmo);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RemainingAmmoInClip", Sniper2_Actor_HUDHandler::ConsoleCmd_RemainingAmmoInClip);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RemainingItems", Sniper2_Actor_HUDHandler::ConsoleCmd_RemainingItems);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.ItemName", Sniper2_Actor_HUDHandler::ConsoleCmd_ItemName);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.ItemImage", Sniper2_Actor_HUDHandler::ConsoleCmd_ItemImage);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.WeaponName", Sniper2_Actor_HUDHandler::ConsoleCmd_WeaponName);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderAwarenessMeter", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderAwarenessMeter);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.UpdateAwarenessMeter", Sniper2_Actor_HUDHandler::ConsoleCmd_UpdateAwarenessMeter);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderObjectiveIndicator", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveIndicator);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderObjectiveTimer", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveTimer);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderObjectiveInfo", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveInfo);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.CanRenderObjectiveInfo", Sniper2_Actor_HUDHandler::ConsoleCmd_CanRenderObjectiveInfoForHUD);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.ObjectiveIsTimed", Sniper2_Actor_HUDHandler::Visibility_ObjectiveIsTimed);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.PopulateRewardPopupName", Sniper2_Actor_HUDHandler::ConsoleCmd_PopulateRewardPopupName);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.PopulateRewardPopupProgress", Sniper2_Actor_HUDHandler::ConsoleCmd_PopulateRewardPopupProgress);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderRewardPopup", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderRewardPopup);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderBuddyPosition", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderBuddyPosition);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderTagIndicators", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderTagIndicators);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderCoopAmmoIndicators", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderCoopAmmoIndicators);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.PopulateProgressBarImage", Sniper2_Actor_HUDHandler::ConsoleCmd_PopulateProgressBarImage);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.WaveDescription_RenderImage", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWaveDescriptionImage);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.WaveDescription_RenderCount", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWaveDescriptionCount);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.WaveDescription_CanDisplayDescription", Sniper2_Actor_HUDHandler::ConsoleCmd_CanDisplayEnemyDescription);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderRemainingEnemeies", Sniper2_Actor_HUDHandler::ConsoleCmd_DisplayRemainingEnemies);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderBleedoutTimer", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderBleedoutTimer);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderBleedoutText", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderBleedoutText);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.ProgressBarText", Sniper2_Actor_HUDHandler::ConsoleCmd_PopulateProgressBarText);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderWeaponInSlot", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWeaponInSlot);

        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderShotScoreString", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderShotScoreInfo);
        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderShotScore", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderShotScore);

        Asura_CommandConsole::AddCmd(L"SE2.HUD.RenderGrenadeIndicator", Sniper2_Actor_HUDHandler::ConsoleCmd_RenderGrenadeIndicator);

        Sniper2_Actor_HUDPromptHandler::AddCmds();
    }
}
#if 0 // WIP // match: 0x016F7100
// Sniper2_Actor_HUDHandler::AddConsoleVars
void Sniper2_Actor_HUDHandler::AddConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Player.InScope", &Sniper2_Actor_HUDHandler::s_bInScope);
    Asura_CommandConsole::AddVar(L"Player.LookingThroughBins", &Sniper2_Actor_HUDHandler::s_bInBinoculars);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ShowNoStanceChangeIcon", &Sniper2_Actor_HUDHandler::s_bShowNoStanceChangeIcon);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ShowExplosiveTimer", &Sniper2_Actor_HUDHandler::s_bShowExplosiveTimer);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.CanNotCrouch", &Sniper2_Actor_HUDHandler::s_bNoStanceChange);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.CanNotProne", 0x1E67BD9);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.CanNotStand", 0x1E67BDA);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.PlayerIsCrouch", &Sniper2_Actor_HUDHandler::s_bStance);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.PlayerIsProne", 0x1E67BDD);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.PlayerIsStanding", 0x1E67BDE);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.Enable", &Sniper2_Actor_HUDHandler::s_bHUDEnabled);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ReticuleScalar", &Sniper2_Actor_HUDHandler::s_fReticuleScale, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ReticuleOnlyInADS", &g_bOnlyDisplayReiculeInADS);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.RewardPopupTime", &dvs_fRewardPopupTime, 0.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.UsePerTargetAimHelper", &dbg_bUsePerTargetAimHelper);
    Asura_CommandConsole::AddVar(L"SE2.HUD.PlaceBreadcrumbsOnAToggle", &dvs_UseObjectiveDisplayOption1);

    Asura_CommandConsole::AddVar(L"Sniper2.HUD.IsAiming", &Sniper2_Actor_HUDHandler::s_bShowAimingHUD);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.HeartBeat", &Sniper2_Actor_HUDHandler::s_bHeartBeat);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ShowAimReticule", &Sniper2_Actor_HUDHandler::s_bShowAimReticule);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.FadeReticuleOnWeaponUse", &Sniper2_Actor_HUDHandler::s_bFadeReticuleOnWeaponUse);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ShowGrenadeIndicator", &Sniper2_Actor_HUDHandler::s_uShowGrenadeIndicator, 0u, 4u);
    Asura_CommandConsole::AddVar(L"SE2.HUD.EmptyLungPossible", &Sniper2_Actor_HUDHandler::s_bEmptyLung);
    Asura_CommandConsole::AddVar(L"SE2.HUD.EmptyLungSaturateAtDuration", &Sniper2_Actor_HUDHandler::s_fEmptyLungSaturateAtDuration, 0.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.EmptyLungDurationParametric", &Sniper2_Actor_HUDHandler::s_fEmptyLungDurationParametric, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.IsPlayerHitScope", &Sniper2_Actor_HUDHandler::s_bHitScopeIndicatorActive);
    Asura_CommandConsole::AddVar(L"SE2.HUD.IsPlayerHit", &Sniper2_Actor_HUDHandler::s_bHitIndicatorActive);

    Asura_CommandConsole::AddVar(L"SE2.HUD.NearMissIndicatorActive", &Sniper2_Actor_HUDHandler::s_bNearMissIndicatorActive);

    Asura_CommandConsole::AddVar(L"SE2.HUD.PlayerDirection", &Sniper2_Actor_HUDHandler::s_fPlayerFacingAngle, -Pi, Pi);
    Asura_CommandConsole::AddVar(L"SE2.HUD.WindStrength", &Sniper2_Actor_HUDHandler::s_fWindSpeed, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.WindDirection", &Sniper2_Actor_HUDHandler::s_fWindDirection, -Pi, Pi);

    Asura_CommandConsole::AddVar(L"SE2.HUD.RemainingHealth", &Sniper2_Actor_HUDHandler::s_fRemainingHealth, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.FullHealthRechargeRate", &Sniper2_Actor_HUDHandler::s_fFullHealthRechargeValue, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.LowHealthRechargeRate", &Sniper2_Actor_HUDHandler::s_fLowHealthRechargeValue, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayFSFXForHealth", &Sniper2_Actor_HUDHandler::s_bDisplayFSFXForHealth);
    Asura_CommandConsole::AddVar(L"SE2.HUD.IsHealthRecharging", &Sniper2_Actor_HUDHandler::s_bHealthRecharge);

    Asura_CommandConsole::AddVar(L"SE2.HUD.AimingAidAlpha", &Sniper2_Actor_HUDHandler::s_fAimingAidAlpha, 0.0f, 1.0f);

    Asura_CommandConsole::AddVar(L"SE2.HUD.HeartBeatOn", &Sniper2_Actor_HUDHandler::s_bHeartBeatOn);
    Asura_CommandConsole::AddVar(L"SE2.HUD.HeartRateAnimTimer", &Sniper2_Actor_HUDHandler::s_fHeartRateAnimTimer, 0.0f, 1.0f);

    Asura_CommandConsole::AddVar(L"SE2.HUD.ResuscitationProgress", &Sniper2_Actor_HUDHandler::s_fResuscitationProgress, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayWeaponsAndAmmo", &Sniper2_Actor_HUDHandler::s_bDisplayWeaponsAndAmmo);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayPetalGraph", &Sniper2_Actor_HUDHandler::s_bDisplayPetalGraph);
    Asura_CommandConsole::AddVar(L"SE2.HUD.NextItemPressedModifier", &Sniper2_Actor_HUDHandler::s_bDisplayNextItemModifier);
    Asura_CommandConsole::AddVar(L"SE2.HUD.PreviousItemPressedModifier", &Sniper2_Actor_HUDHandler::s_bDisplayPreviousItemModifier);

    Asura_CommandConsole::AddVar(L"SE2.HUD.RiflePressedModifier", &Sniper2_Actor_HUDHandler::s_bDisplayRifleModifier);
    Asura_CommandConsole::AddVar(L"SE2.HUD.NextWeaponPressedModifier", &Sniper2_Actor_HUDHandler::s_bDisplayWeaponModifier);

    Sniper2_Actor_HUDHandler::InitialiseNoiseMeterVars();



    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayAwarenessMeter", &Sniper2_Actor_HUDHandler::s_bShowAwareness);

    Asura_CommandConsole::AddVar(L"SE2.HUD.AwarenessRenderOverride", &g_bOverrideHUDRender);

    Asura_CommandConsole::AddVar(L"SE2.HUD.Helper.IncludeRadius", &Sniper2_Actor_HUDHandler::s_fHelperIncludeRadius, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Helper.ExcludeRadius", &Sniper2_Actor_HUDHandler::s_fHelperExcludeRadius, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Helper.FadeInTime", &Sniper2_Actor_HUDHandler::s_fHelperFadeTime, 0.0f, 10.0f);

    Asura_CommandConsole::AddVar(L"SE2.HUD.RotateAwarenessMeterWithCamera", &Sniper2_Actor_HUDHandler::s_bRotateAwarenessMeterWithCamera);

    Asura_CommandConsole::AddVar(L"SE2.HUD.IconRenderOverride", &Sniper2_Actor_HUDHandler::s_bIconRenderOverride);
    Asura_CommandConsole::AddVar(L"SE2.HUD.BuddyIsIncap", &Sniper2_Actor_HUDHandler::s_bBuddyIncapModifier);

    Asura_CommandConsole::AddVar(L"SE2.HUD.RemainingAmmoInClipVar", &Sniper2_Actor_HUDHandler::s_uRemainingAmmoInClip, 0u, 0x7FFFFFFF);
    Asura_CommandConsole::AddVar(L"SE2.HUD.RemainingAmmoVar", &Sniper2_Actor_HUDHandler::s_uRemainingAmmo, 0u, 0x7FFFFFFF);

    Asura_CommandConsole::AddVar(L"SE2.HUD.ScopeIndex", &g_iCurScopeHUDIndex, -1, 0x7FFFFFFF);
    Asura_CommandConsole::AddVar(L"SE2.HUD.ShowBulletDropMarker", &Sniper2_Actor_HUDHandler::s_bShowBulletDropMarker);

    Asura_CommandConsole::AddVar(L"SE2.HUD.RemainingItemCount", &Sniper2_Actor_HUDHandler::s_uRemainingItems, 0u, 100u);

    Asura_CommandConsole::AddVar(L"SE2.HUD.CanEmptyLung", &Sniper2_Actor_HUDHandler::s_bCanEmptyLungModifier);
    Asura_CommandConsole::AddVar(L"SE2.HUD.CanTargetAssist", &Sniper2_Actor_HUDHandler::s_bCanTargetAssistModifier);
    Asura_CommandConsole::AddVar(L"SE2.HUD.CanFocusTime", &Sniper2_Actor_HUDHandler::s_bCanFocusTimeModifier);

    Asura_CommandConsole::AddVar(L"SE2.HUD.ObjectiveOffset", &Sniper2_Actor_HUDHandler::s_fObjectiveOffset, 0.0f, 10.0f);

    Asura_CommandConsole::AddVar(L"SE2.HUD.DeathFadeTimer", &Sniper2_Actor_HUDHandler::s_fDeathFadeMenuTimer, 0.0f, 1.0f);

    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplaySearchProgressBar", &Sniper2_Actor_HUDHandler::s_bDisplaySearchProgressBar);
    Asura_CommandConsole::AddVar(L"SE2.HUD.SearchProgress", &Sniper2_Actor_HUDHandler::s_fSearchProgress, 0.0f, 1.0f);

    Asura_CommandConsole::AddVar(L"SE2.HUD.CarryingPart", &Sniper2_Actor_HUDHandler::s_bCarryingPart);

    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayWaveDescription", &Sniper2_Actor_HUDHandler::s_bDisplayWaveDescription);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayRoundStats", &Sniper2_Actor_HUDHandler::s_bDisplayRoundStats);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayRemainingEnemies", &Sniper2_Actor_HUDHandler::s_bDisplayRemainingEnemies);

    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayBleedoutTimer", &Sniper2_Actor_HUDHandler::s_bDisplayBleedoutTimer);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayResusitationProgress", &Sniper2_Actor_HUDHandler::s_bDisplayResuscitationProgress);

    Asura_CommandConsole::AddVar(L"SE2.HUD.RifleShotFired", &Sniper2_Actor_HUDHandler::s_bRifleShotFired);
    Asura_CommandConsole::AddVar(L"SE2.HUD.RifleZoomToggled", &Sniper2_Actor_HUDHandler::s_bRifleZoomToggled);

    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayWindMeter", &Sniper2_Actor_HUDHandler::s_bDisplayWindMeter);

    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayShotScore", &Sniper2_Actor_HUDHandler::s_bDisplayShotScore);

    Asura_CommandConsole::AddVar(L"SE2.HUD.WaveNumber", &Sniper2_Actor_HUDHandler::s_iWaveNumber, 0, 9999);
    Asura_CommandConsole::AddVar(L"SE2.HUD.WaveCountdownTimer", &Sniper2_Actor_HUDHandler::s_fWaveCountdownTimer, 0.0f, 9999.90039f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.WaveComplete", &Sniper2_Actor_HUDHandler::s_bWaveComplete);
    Asura_CommandConsole::AddVar(L"SE2.HUD.LocalPlayerKillsChanged", &Sniper2_Actor_HUDHandler::s_bLocalPlayerSessionKillsChanged);

    Sniper2_Actor_AwarenessMeter::AddVariables();

    Sniper2_Actor_HUDPromptHandler::AddVars();
}
#endif // WIP
// match: 0x016F79F0
// Sniper2_Actor_HUDHandler::InitialiseNoiseMeterVars
void Sniper2_Actor_HUDHandler::InitialiseNoiseMeterVars()
{
    static unsigned char ucIgnore;
    Sniper2_Actor_HUDHandler::s_pxNoiseMeterBP = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, 0x528BE4AF);
    ASURA_ASSERT(s_pxNoiseMeterBP, "Cannot access NoiseMeter BP");
    if (Sniper2_Actor_HUDHandler::s_pxNoiseMeterBP != NULL) {
        Sniper2_Actor_HUDHandler::s_fNoiseMeterMaxRange = Sniper2_Actor_HUDHandler::s_pxNoiseMeterBP->GetParameterAsFloat(0xDF8473E9, 0.0f);
        Sniper2_Actor_HUDHandler::s_fNoiseMeter_DecayRate = Sniper2_Actor_HUDHandler::s_pxNoiseMeterBP->GetParameterAsFloat(0x7FF779A, 0.0f);
        Sniper2_Actor_HUDHandler::s_fNoiseMeter_PulseRate = Sniper2_Actor_HUDHandler::s_pxNoiseMeterBP->GetParameterAsFloat(0x72FCF3F9, 0.00999999978f);
        Sniper2_Actor_HUDHandler::s_fNoiseMeter_DisplayPercentage = Sniper2_Actor_HUDHandler::s_pxNoiseMeterBP->GetParameterAsFloat(0xE88480DC, 10.0f);
    }

    Asura_CommandConsole::AddVar(L"SE2.HUD.AllowedNoiseLevel", &Sniper2_Actor_HUDHandler::s_fAllowedNoiseLevel, 0.0f, Sniper2_Actor_HUDHandler::s_fNoiseMeterMaxRange);
    Asura_CommandConsole::AddVar(L"SE2.HUD.CurrentNoiseLevel", &Sniper2_Actor_HUDHandler::s_fNoiseLevel, 0.0f, Sniper2_Actor_HUDHandler::s_fNoiseMeterMaxRange);
    Asura_CommandConsole::AddVar(L"SE2.HUD.AllowNoise", &Sniper2_Actor_HUDHandler::s_bAllowNoise);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayAllowedNoiseForTagsOnly", &Sniper2_Actor_HUDHandler::s_bNoiseLevelForTagsOnly);
    Asura_CommandConsole::AddVar(L"SE2.HUD.NoiseLevelBreached", &Sniper2_Actor_HUDHandler::s_bNoiseLevelBreached);
    Asura_CommandConsole::AddVar(L"SE2.HUD.PulseCurrentNoise", &Sniper2_Actor_HUDHandler::s_bPulseCurrentNoise);
    Asura_CommandConsole::AddVar(L"SE2.HUD.MaskSound", &Sniper2_Actor_HUDHandler::s_fNoiseMaskingAnimatorLink, 0.0f, 1.0f);
}
// match: 0x016F7C30
// Sniper2_Actor_HUDHandler::ConsoleCmd_HeartRate
bool Sniper2_Actor_HUDHandler::ConsoleCmd_HeartRate(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate) {
        if (bHelp) {
            return true;
        }
        Asura_CommandConsole::Printf(L"%d", Sniper2_Actor_HUDHandler::s_uHeartRate);

    }
    return true;
} // pdbx: the closing brace's line entry is line 1590
// match: 0x016F7CB0
// Sniper2_Actor_HUDHandler::ConsoleCmd_RemainingAmmo
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RemainingAmmo(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate && !bHelp) {
        if (Sniper2_Actor_HUDHandler::s_uRemainingAmmo >= 10000u) {
            Asura_CommandConsole::Printf(L"inf");
        } else {

            Asura_CommandConsole::Printf(L"%03d", Sniper2_Actor_HUDHandler::s_uRemainingAmmo);
        }
    }
    return true;
}
// match: 0x016F7D40
// Sniper2_Actor_HUDHandler::ConsoleCmd_RemainingAmmoInClip
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RemainingAmmoInClip(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate && !bHelp) {
        Asura_CommandConsole::Printf(L"%02d", Sniper2_Actor_HUDHandler::s_uRemainingAmmoInClip);
    }
    return true;
} // pdbx: the closing brace's line entry is line 1615
// match: 0x016F7DB0
// Sniper2_Actor_HUDHandler::ConsoleCmd_RemainingItems
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RemainingItems(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate && !bHelp) {
        Asura_CommandConsole::Printf(L"%d", Sniper2_Actor_HUDHandler::s_uRemainingItems);
    }
    return true;
} // pdbx: the closing brace's line entry is line 1624
// match: 0x016F7E20
// Sniper2_Actor_HUDHandler::ConsoleCmd_ItemName
bool Sniper2_Actor_HUDHandler::ConsoleCmd_ItemName(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate && !bHelp && Sniper2_Actor_HUDHandler::s_wszItemName != NULL) {
        Asura_CommandConsole::Printf(L"%s", Sniper2_Actor_HUDHandler::s_wszItemName);
    }
    return true;
}
// match: 0x016F7EA0
// Sniper2_Actor_HUDHandler::ConsoleCmd_ItemImage
bool Sniper2_Actor_HUDHandler::ConsoleCmd_ItemImage(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    const Asura_TiledTextureInfo *pxTileInfo;
    if (!bInterrogate && !bHelp && Sniper2_Actor_HUDHandler::s_uItemImageHash != 0u) {

        pxTileInfo = Asura_TiledTextureManagement::GetTileInfoByHash(Sniper2_Actor_HUDHandler::s_uItemImageHash);
        if (pxTileInfo != NULL) {

            Asura_GUIMenu_ImageDesc xImageDesc(*pxTileInfo);
            Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementCallback(xImageDesc);
        }
    }











    return true;
}
// match: 0x016F7F80
// Sniper2_Actor_HUDHandler::ConsoleCmd_WeaponName
bool Sniper2_Actor_HUDHandler::ConsoleCmd_WeaponName(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate && !bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        if (Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xOwner.GetCurrentWeapon()) {
            if (Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xOwner.GetCurrentWeapon()->GetWeaponType() != SNIPER2_WT_BINS) {
                Asura_CommandConsole::Printf(Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xOwner.GetCurrentWeapon()->GetItemName());
            }
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 1676
// match: 0x016F80C0
// Sniper2_Actor_HUDHandler::ConsoleCmd_ExplosiveTimer
bool Sniper2_Actor_HUDHandler::ConsoleCmd_ExplosiveTimer(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate && !bHelp) {
        if (Sniper2_Game_Core::GetPlayer()) {















            Asura_CommandConsole::Printf(L"");
        }
    }
    return true;
}
#if 0 // WIP // match: 0x016F8130
// Sniper2_Actor_HUDHandler::RenderAimingAid
void Sniper2_Actor_HUDHandler::RenderAimingAid() const
{
    Asura_GUIMenu_Element_Image *pxImageAimingAid;
    Sniper2_Actor_HUDHandler::AimHelperEntity *pxHelper;
    float fSize;
    const Asura_Blueprint *pxWeaponDiff;
    bool bEnabled;
    const Sniper2_Actor_HeartRateHandler *pxHeartRateHandler;
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon;
    pxImageAimingAid = Sniper2_FrontEnd_InGame::GetGUIMenuElement(AIMING_AID_RETICLE, 2u, false, true);
    if (pxImageAimingAid != NULL) {
        if (dbg_bUsePerTargetAimHelper) {
            Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> > xIt = m_xAimHelpers.BeginIteration();
            while (xIt.IsValid()) {
                xIt.GetData();
                pxHelper = xIt.GetData();
                if (pxHelper != NULL) {
                    Asura_Bounding_Rectangle xBounds;
                    fSize = (float)Asura_Viewport::GetHeight() / 20.0f / (pxHelper->m_fActiveFactor + 0.100000001f) * 1.10000002f;
                    xBounds.Set(pxHelper->m_xScreenPos.x - fSize, pxHelper->m_xScreenPos.y - fSize, pxHelper->m_xScreenPos.x + fSize, pxHelper->m_xScreenPos.y + fSize);
                    if (pxHelper->m_bPrimary) {
                        pxImageAimingAid->SetColour(1.0f, 0.5f, 0.5f, pxHelper->m_fActiveFactor);
                    } else {
                        pxImageAimingAid->SetColour(1.0f, 0.800000012f, 0.800000012f, pxHelper->m_fActiveFactor * 0.5f);
                    }
                    pxImageAimingAid->Render(0u, xBounds);
                }
                xIt.Next();
            }
            return;
        }
        pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();
        bEnabled = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxWeaponDiff, 0xFFA2A28, true);

        if (bEnabled) {

            pxHeartRateHandler = m_xOwner.GetHeartRateHandler();
            if (pxHeartRateHandler != NULL) {
                if (!pxHeartRateHandler->GetTargetAssist()) {
                    if (Sniper2_Actor_HUDHandler::s_bShowBulletDropMarker) {
                        pxWeapon = m_xOwner.GetCurrentWeapon();
                        if (pxWeapon != NULL) {
                            Asura_Vector_3 xImpactPos(pxWeapon->GetFirstImpact());

                            if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xImpactPos, true) && xImpactPos.z > 0.0f) {

                                Asura_Bounding_Rectangle xBounds;
                                fSize = (float)Asura_Viewport::GetHeight() / 100.0f;
                                xBounds.Set(xImpactPos.x - fSize, xImpactPos.y - fSize, xImpactPos.x + fSize, xImpactPos.y + fSize);
                                pxImageAimingAid->SetColour(1.0f, 0.0f, 0.0f, 1.0f);
                                pxImageAimingAid->Render(0u, xBounds);





                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1766
#endif // WIP
#if 0 // WIP // match: 0x016F8680
// Sniper2_Actor_HUDHandler::GetMaxVisionTimerForAI
float Sniper2_Actor_HUDHandler::GetMaxVisionTimerForAI(const Sniper2_ClientEntity_PhysicalObject &xAttacker)
{
    // pdbx: partial lift (17 of 60 instructions unrecognised)
    const Asura_Blueprint *pxVisionBlueprint;
    float fMaxAIVisionTimer;
    unsigned int uParameterID;
    unsigned int uBlueprintHash;
    pxVisionBlueprint = NULL;
    uParameterID = 0u;
    fMaxAIVisionTimer = 0.0f;
    // unrec +0x003C: mov ecx, dword ptr [eax + 4]
    // unrec +0x003F: mov edx, dword ptr [ecx + 4]
    // unrec +0x0045: lea ecx, [eax + edx + 4]
    // unrec +0x0049: call 0xaea7fc
    // unrec +0x004E: test eax, eax
    // unrec +0x0050: je 0x16f8763
    if (xAttacker.GetCurrentAlertState() <= 3u) {
        // unrec +0x0081: jmp dword ptr [ecx*4 + 0x16f879c]
        uParameterID = 0xCDB1A9A7;
        // unrec +0x008F: jmp 0x16f872a
        uParameterID = 0xA847B0DD;
        // unrec +0x0098: jmp 0x16f872a
        uParameterID = 0xCFFD63DC;
        // unrec +0x00A1: jmp 0x16f872a
        uParameterID = 0xE4B09184;
    }






    // unrec +0x00B3: mov edx, dword ptr [ecx + 4]
    // unrec +0x00B6: mov eax, dword ptr [edx + 4]
    // unrec +0x00BC: lea ecx, [ecx + eax + 4]
    // unrec +0x00C0: call 0xaea7fc
    // unrec +0x00C5: mov ecx, eax
    // unrec +0x00C7: call 0xaf319f
    // unrec +0x00CC: mov dword ptr [ebp - 0x2c], eax
    pxVisionBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(3112u, uBlueprintHash);
    if (pxVisionBlueprint != NULL) {
        fMaxAIVisionTimer = pxVisionBlueprint->GetParameterAsFloat(0x2666301A, 2.0f);
    }
    return fMaxAIVisionTimer;
} // pdbx: the closing brace's line entry is line 1819
#endif // WIP
// match: 0x016F8800
// Sniper2_Actor_HUDHandler::RegisterObjectiveInfoForDisplay
void Sniper2_Actor_HUDHandler::RegisterObjectiveInfoForDisplay()
{
    // pdbx: partial lift (8 of 55 instructions unrecognised)
    const Asura_ClientEntity_Objective *pxObjective;
    if (Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        Asura_List_ConstIt<Asura_ClientEntity_Objective> xIt(Asura_ClientEntity_Objective::GetSortedList());
        for (; !xIt.Done(); xIt.Next()) {
            pxObjective = xIt.GetCurrent();
            if (pxObjective != NULL) {
                if (pxObjective->CanDisplay()) {
                    // unrec +0x0075: mov ecx, dword ptr [eax + 4]
                    // unrec +0x0078: mov edx, dword ptr [ecx + 4]
                    // unrec +0x007E: lea ecx, [eax + edx + 4]
                    // unrec +0x0082: call 0xae9578
                    // unrec +0x0087: movzx ecx, al
                    // unrec +0x008A: test ecx, ecx
                    // unrec +0x008C: je 0x16f88c0
                    if (pxObjective->IsReady()) {
                        if (pxObjective->GetObjectiveText()) {
                            Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.AddRenderedObjective(pxObjective, Sniper2_Actor_HUDHandler::SortObjective, false, false);
                        }
                    }
                } else {
                    Sniper2_Actor_HUDHandler::RegisterObjectiveIndicatorsForDisplay(false);
                }
                // unrec +0x00CC: jmp 0x16f883b
                Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1845
// match: 0x016F8960
// Sniper2_Actor_HUDHandler::SetObjectiveInfoDisplayConditions
void Sniper2_Actor_HUDHandler::SetObjectiveInfoDisplayConditions(bool bDisplayUntilListIsEmpty)
{
    if (bDisplayUntilListIsEmpty) {
        Sniper2_Actor_HUDHandler::s_fCurrentObjectiveIndicatorDisplayTime = Sniper2_Actor_HUDHandler::s_fObjectivesDisplayTimer + 1.0f;
    } else {
        Sniper2_Actor_HUDHandler::s_fCurrentObjectiveIndicatorDisplayTime = Sniper2_Actor_HUDHandler::s_fObjectivesDisplayTimer;
    }
    Sniper2_Actor_HUDHandler::s_bDisplayObjectiveInfo = true;
    Sniper2_Actor_HUDHandler::s_bDisplayObjectiveIndicators = true;
} // pdbx: the closing brace's line entry is line 1865
// match: 0x016F89E0
// Sniper2_Actor_HUDHandler::RegisterObjectiveIndicatorsForDisplay
void Sniper2_Actor_HUDHandler::RegisterObjectiveIndicatorsForDisplay(bool bResetInfoDisplay)
{
    Sniper2_Actor_HUDHandler::s_bDisplayObjectiveIndicators = true;
    Sniper2_Actor_HUDHandler::s_fCurrentObjectiveIndicatorDisplayTime = Sniper2_Actor_HUDHandler::s_fObjectivesDisplayTimer;
    if (Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        Sniper2_Actor_HUDHandler::s_bDisplayObjectiveIndicators = true;
        Sniper2_Actor_HUDHandler::s_fCurrentObjectiveIndicatorDisplayTime = Sniper2_Actor_HUDHandler::s_fObjectivesDisplayTimer;
        if (bResetInfoDisplay) {
            if (Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.GetNumberOfRenderedObjectives() > 0) {
                Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.ResetTimerAtIndex(0u);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1881
#if 0 // WIP // match: 0x016F8AE0
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveTimer
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveTimer(int iValue, bool bInterrogate, bool bHelp)
{
    // pdbx: partial lift (17 of 76 instructions unrecognised)
    const Asura_ClientEntity_Objective *pxObjective;
    int iSeconds;
    int iMinutes;
    if (!bInterrogate && !bHelp) {
        Asura_List_ConstIt<Asura_ClientEntity_Objective> xIt(Asura_ClientEntity_Objective::GetSortedList());
        for (; !xIt.Done(); xIt.Next()) {
            pxObjective = xIt.GetCurrent();
            if (pxObjective != NULL) {
                // unrec +0x0079: mov ecx, dword ptr [eax + 4]
                // unrec +0x007C: mov edx, dword ptr [ecx + 4]
                // unrec +0x0082: lea ecx, [eax + edx + 4]
                // unrec +0x0086: call 0xae9578
                // unrec +0x008B: movzx ecx, al
                // unrec +0x008E: test ecx, ecx
                // unrec +0x0090: je 0x16f8bf1
                if (pxObjective->IsReady()) {
                    if (pxObjective->IsUpdatingTimer()) {
                        // unrec +0x00BE: push ecx
                        // unrec +0x00BF: fstp dword ptr [esp]
                        // unrec +0x00C2: call 0x16f8ca0
                        // unrec +0x00CA: mov dword ptr [ebp - 0x24], eax
                        // unrec +0x00E1: fisub dword ptr [ebp - 0xf8]
                        // unrec +0x00E7: push ecx
                        // unrec +0x00E8: fstp dword ptr [esp]
                        // unrec +0x00EB: call 0x16f8ca0
                        // unrec +0x00F3: mov dword ptr [ebp - 0x30], eax
                        Asura_CommandConsole::Printf(L"%02d:%02d", iMinutes, iSeconds);
                        return true;
                    } else {
                        Asura_CommandConsole::PrintRaw(L"");
                    }
                    // unrec +0x011E: jmp 0x16f8b26
                }
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1906
#endif // WIP
#if 0 // WIP // match: 0x016F8D20
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveInfo
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveInfo(int iValue, bool bInterrogate, bool bHelp)
{
    const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *pxSniper2_Objective;
    if (bInterrogate) {
        if (bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL && Sniper2_Actor_HUDHandler::s_bDisplayObjectiveInfo) {
            if (iValue < Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.GetNumberOfRenderedObjectives()) {
                pxSniper2_Objective = Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.FindRenderedObjective(iValue);
                if (pxSniper2_Objective != NULL) {
                    return pxSniper2_Objective->Render();
                }
            } else {
                return false;
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1929
#endif // WIP
#if 0 // WIP // match: 0x016F8DE0
// Sniper2_Actor_HUDHandler::ConsoleCmd_CanRenderObjectiveInfoForHUD
bool Sniper2_Actor_HUDHandler::ConsoleCmd_CanRenderObjectiveInfoForHUD(int iValue, bool bInterrogate, bool bHelp)
{
    const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *pxSniper2_Objective;
    if (bInterrogate) {
        if (bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL && Sniper2_Actor_HUDHandler::s_bDisplayObjectiveInfo) {
            if (iValue < Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.GetNumberOfRenderedObjectives()) {
                pxSniper2_Objective = Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.FindRenderedObjective(iValue);
                if (pxSniper2_Objective != NULL) {
                    if (iValue > (int)Sniper2_Actor_HUDHandler::s_fObjectiveOffset * -1) {
                        Sniper2_Actor_HUDHandler::s_fObjectiveInfoVisibilityTimer = Asura_Timers::GetGameTimeSlice() + Sniper2_Actor_HUDHandler::s_fObjectiveInfoVisibilityTimer;
                        if (Sniper2_Actor_HUDHandler::s_fObjectiveInfoVisibilityTimer >= Sniper2_Actor_HUDHandler::s_fMaxObjectiveInfoVisibilityTime) {
                            Asura_CommandConsole::Printf(L"1");
                            return true;
                        }
                    } else {
                        Asura_CommandConsole::Printf(L"1");
                        return true;
                    }
                }
            }
        }
        Asura_CommandConsole::Printf(L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 1963
#endif // WIP
// match: 0x016F8F10
// Sniper2_Actor_HUDHandler::Visibility_ObjectiveIsTimed
bool Sniper2_Actor_HUDHandler::Visibility_ObjectiveIsTimed(int iValue, bool bInterrogate, bool bHelp)
{
    // pdbx: partial lift (8 of 59 instructions unrecognised)
    const Asura_ClientEntity_Objective *pxObjective;
    if (bInterrogate) {
        if (bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
            Asura_List_ConstIt<Asura_ClientEntity_Objective> xIt(Asura_ClientEntity_Objective::GetSortedList());
            for (; !xIt.Done(); xIt.Next()) {
                pxObjective = xIt.GetCurrent();
                if (pxObjective != NULL) {
                    // unrec +0x007A: mov ecx, dword ptr [eax + 4]
                    // unrec +0x007D: mov edx, dword ptr [ecx + 4]
                    // unrec +0x0083: lea ecx, [eax + edx + 4]
                    // unrec +0x0087: call 0xae9578
                    // unrec +0x008C: movzx ecx, al
                    // unrec +0x008F: test ecx, ecx
                    // unrec +0x0091: je 0x16f8fe3
                    if (pxObjective->IsReady()) {
                        if (pxObjective->IsUpdatingTimer()) {
                            Asura_CommandConsole::Printf(L"1");
                        } else {
                            Asura_CommandConsole::Printf(L"0");
                        }
                        return true;
                    } else {
                        Asura_CommandConsole::Printf(L"0");
                    }
                    // unrec +0x00E0: jmp 0x16f8f5f
                }
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1993
// match: 0x016F9080
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderAwarenessMeter
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderAwarenessMeter(bool bHelp)
{
    if (!bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        if (!Asura_Render::GetCutsceneHasCameraControl() && Sniper2_Actor_HUDHandler::s_bShowAwareness) {
            Sniper2_Actor_AwarenessMeter::Render3D();
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2007
// match: 0x016F9100
// Sniper2_Actor_HUDHandler::ConsoleCmd_UpdateAwarenessMeter
bool Sniper2_Actor_HUDHandler::ConsoleCmd_UpdateAwarenessMeter(bool bHelp)
{
    if (!bHelp) {
        Sniper2_Actor_AwarenessMeter::Update();
    }
    return true;
} // pdbx: the closing brace's line entry is line 2017
// match: 0x016F9160
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveIndicator
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveIndicator(bool bHelp)
{
    if (bHelp) {
        return true;
    }
    if (Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        Sniper2_Actor_HUDHandler::s_pxHUDHandler->RenderObjectiveIndicator();
    }
    return true;
} // pdbx: the closing brace's line entry is line 2029
// match: 0x016F91D0
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderBuddyPosition
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderBuddyPosition(bool bHelp)
{
    if (bHelp) {
        return true;
    }
    if (Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        Sniper2_Actor_HUDHandler::s_pxHUDHandler->RenderBuddyPosition();
    }
    return true;
} // pdbx: the closing brace's line entry is line 2041
// match: 0x016F9240
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderTagIndicators
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderTagIndicators(bool bHelp)
{
    if (bHelp) {
        return true;
    }
    Sniper2_Actor_Tagging_System::DoRenderLocationIndicators();
    return true;
} // pdbx: the closing brace's line entry is line 2050
// match: 0x016F92A0
// Sniper2_Actor_HUDHandler::ConsoleCmd_PopulateRewardPopupName
bool Sniper2_Actor_HUDHandler::ConsoleCmd_PopulateRewardPopupName(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate && !bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        if (uElementIndex != 0u) {
            return false;
        }
        if (Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_wszRewardPopupName != NULL) {
            Asura_CommandConsole::Printf(L"%s", Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_wszRewardPopupName);
        } else {
            Asura_CommandConsole::Printf(L"");
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2071
// match: 0x016F9350
// Sniper2_Actor_HUDHandler::ConsoleCmd_PopulateRewardPopupProgress
bool Sniper2_Actor_HUDHandler::ConsoleCmd_PopulateRewardPopupProgress(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    // pdbx: partial lift (2 of 26 instructions unrecognised)
    if (!bInterrogate && !bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        if (uElementIndex != 0u) {
            return false;
        }
        // unrec +0x0049: je 0x16f93b3
        Asura_CommandConsole::Printf(L"%s", &Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_wszRewardPopupProgress);
        // unrec +0x0061: jmp 0x16f93c0
        Asura_CommandConsole::Printf(L"");
    }
    return true;
} // pdbx: the closing brace's line entry is line 2092
// match: 0x016F9400
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderRewardPopup
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderRewardPopup(bool bHelp)
{
    if (!bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        if (Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_fRewardPopupTimer > 0.0f) {
            Asura_CommandConsole::Printf(L"1");
        } else {
            Asura_CommandConsole::Printf(L"0");
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2109
// match: 0x016F94A0
// Sniper2_Actor_HUDHandler::ConsoleCmd_PopulateProgressBarImage
bool Sniper2_Actor_HUDHandler::ConsoleCmd_PopulateProgressBarImage(bool bHelp)
{
    if (!bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        if (Sniper2_Actor_HUDHandler::s_bDisplaySearchProgressBar) {
            Asura_GUIMenu_ImageDesc xImageDesc(Asura_Texture_Management::GetIndexFromHashID(Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_uSearchingPartImageHash));
            Asura_GUIMenu_Element_Image::ImagePopulationCallback(xImageDesc);
        } else {
            if (Sniper2_Actor_HUDHandler::s_bDisplayResuscitationProgress) {
                Asura_GUIMenu_ImageDesc xImageDesc(Asura_Texture_Management::GetIndexFromHashID(Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_uReviveBuddyImageHash));
                Asura_GUIMenu_Element_Image::ImagePopulationCallback(xImageDesc);
            }
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2128
// match: 0x016F95E0
// Sniper2_Actor_HUDHandler::ConsoleCmd_PopulateProgressBarText
bool Sniper2_Actor_HUDHandler::ConsoleCmd_PopulateProgressBarText(bool bHelp)
{
    const wchar_t *szString;
    if (!bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        szString = NULL;
        if (Sniper2_Actor_HUDHandler::s_bDisplaySearchProgressBar) {
            if (Sniper2_Actor_HUDHandler::s_bIsPlacingPart) {
                szString = Asura_HashedLocalisedText::GetString(0x33155F, 0x87BA6CE8);
            } else {
                szString = Asura_HashedLocalisedText::GetString(0x33155F, 0x81B9651E);
            }
        } else {
            if (Sniper2_Actor_HUDHandler::s_bDisplayResuscitationProgress) {
                if (Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xOwner.IsIncapacitated()) {
                    szString = Asura_HashedLocalisedText::GetString(0x33155F, 0x55A8C13);
                } else {
                    szString = Asura_HashedLocalisedText::GetString(0x33155F, 0x5A062FF1);
                }
            }
        }
        if (szString != NULL) {
            Asura_CommandConsole::Printf(szString);
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2166
#if 0 // WIP // match: 0x016F9740
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWaveDescriptionImage
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWaveDescriptionImage(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    const unsigned int uDescriptionCount;
    const Enemy_Description *pxDescriptionList;
    const Asura_Blueprint *pxActorBP;
    const unsigned int uWaveDesriptionImage;
    if (!bHelp && !bInterrogate && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        uDescriptionCount = Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_uDescriptionsCount;
        pxDescriptionList = Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_pxWaveDescription;
        if (pxDescriptionList != NULL && uValue < uDescriptionCount) {
            pxActorBP = uValue * 12 + pxDescriptionList->GetBlueprint();
            if (pxActorBP != NULL) {
                uWaveDesriptionImage = pxActorBP->GetParameterAsHash(0xD193B392, 0u);
                if (uWaveDesriptionImage != 0u) {
                    Asura_GUIMenu_ImageDesc xImageDesc(Asura_Texture_Management::GetIndexFromHashID(uWaveDesriptionImage));
                    Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementCallback(xImageDesc);
                }
            }
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2191
#endif // WIP
#if 0 // WIP // match: 0x016F9880
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWaveDescriptionCount
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWaveDescriptionCount(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    // pdbx: partial lift (2 of 30 instructions unrecognised)
    const unsigned int uDescriptionCount;
    const Enemy_Description *pxDescriptionList;
    const unsigned int uCount;
    if (!bHelp && !bInterrogate && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        uDescriptionCount = Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_uDescriptionsCount;
        pxDescriptionList = Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_pxWaveDescription;
        if (pxDescriptionList != NULL && uValue < uDescriptionCount) {
            // unrec +0x006A: mov edx, dword ptr [ecx + eax + 8]
            // unrec +0x006E: mov dword ptr [ebp - 0x20], edx
            Asura_CommandConsole::Printf(L"%u", uCount);
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2208
#endif // WIP
#if 0 // WIP // match: 0x016F9940
// Sniper2_Actor_HUDHandler::ConsoleCmd_CanDisplayEnemyDescription
bool Sniper2_Actor_HUDHandler::ConsoleCmd_CanDisplayEnemyDescription(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    const unsigned int uDescriptionCount;
    if (!bHelp && !bInterrogate && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        uDescriptionCount = Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_uDescriptionsCount;
        Asura_CommandConsole::Printf(uValue < uDescriptionCount ? L"1" : L"0");
    }
    return true;
} // pdbx: the closing brace's line entry is line 2219
#endif // WIP
#if 0 // WIP // match: 0x016F99F0
// Sniper2_Actor_HUDHandler::ConsoleCmd_DisplayRemainingEnemies
bool Sniper2_Actor_HUDHandler::ConsoleCmd_DisplayRemainingEnemies(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    const int iRemainingEnemies;
    const wchar_t *szString;
    if (!bHelp && !bInterrogate) {
        if (Sniper2_Settings::IsMultiPlayer()) {
            if (Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY) {
                iRemainingEnemies = Sniper2_Multiplayer_Game::GetRemainingHostileAI();
                if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0xA3B3AFAF) && iRemainingEnemies > 0) {
                    szString = NULL;
                    szString = Asura_HashedLocalisedText::GetString(0x33155F, 0xA3B3AFAF);

                    Asura_CommandConsole::Printf(szString, iRemainingEnemies);

                } else {

                    Asura_CommandConsole::PrintRaw(L"");
                }
            }
        }
    }
    return true;
}
#endif // WIP
// match: 0x016F9AE0
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderBleedoutText
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderBleedoutText(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    const wchar_t *szString;
    if (!bHelp && !bInterrogate && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        szString = NULL;
        if (Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xOwner.IsIncapacitated()) {
            szString = Asura_HashedLocalisedText::GetString(0x33155F, 0x232DF08D);

        } else {

            szString = Asura_HashedLocalisedText::GetString(0x33155F, 0xEF80A894);
        }

        if (szString != NULL) {

            Asura_CommandConsole::Printf(szString);
        }
    }

    return true;
}


#if 0 // WIP // match: 0x016F9BE0
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWeaponInSlot
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWeaponInSlot(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    // pdbx: partial lift (1 of 95 instructions unrecognised)
    const unsigned int uWeaponHash;
    const Sniper2_Inventory_Item *pxWeapon;
    const Asura_TiledTextureInfo *pxTileInfo;
    unsigned int uNoWeaponImageHash;
    if (!bHelp && !bInterrogate && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL && Sniper2_Actor_HUDHandler::s_bDisplayPetalGraph) {
        uWeaponHash = Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xOwner.GetWeaponInSlot(uValue);
        if (uWeaponHash != 0u) {
            if (Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xOwner.GetInventorySystem()) {
                pxWeapon = Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xOwner.GetInventorySystem()->GetItem(uWeaponHash);
                if (pxWeapon != NULL) {
                    pxTileInfo = Asura_TiledTextureManagement::GetTileInfoByHash(pxWeapon->GetItemImageHash());
                    if (pxTileInfo != NULL) {

                        Asura_GUIMenu_ImageDesc xImageDesc(*pxTileInfo);
                        Asura_GUIMenu_Element_Image::ImagePopulationCallback(xImageDesc);
                    }
                }
            }









        } else {

            uNoWeaponImageHash = 0u;
            if (uValue != 0u) {
                if (uValue != 1u) {
                    if (uValue != 2u) {
                    } else {


                        uNoWeaponImageHash = 0xF7A4D9DB;
                        // unrec +0x0135: jmp 0x16f9d1e




                        uNoWeaponImageHash = 0x854A3C1B;
                    }




                    pxTileInfo = Asura_TiledTextureManagement::GetTileInfoByHash(uNoWeaponImageHash);
                    if (pxTileInfo != NULL) {

                        Asura_GUIMenu_ImageDesc xImageDesc(*pxTileInfo);
                        Asura_GUIMenu_Element_Image::ImagePopulationCallback(xImageDesc);
                    }











                }
            }
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2348
#endif // WIP
#if 0 // WIP // match: 0x016F9E30
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderShotScoreInfo
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderShotScoreInfo(bool bHelp)
{
    wchar_t szShotString[256];
    if (!bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL && Sniper2_Actor_HUDHandler::s_bDisplayShotScore) {
        szShotString[0] = 0;
        Sniper2_HUD_ShotScoreTracker::GetQualifiedShotString(&szShotString, Sniper2_HUD_ShotScoreTracker::s_xQualifiedShotResult);
        if (&szShotString) {
            Asura_CommandConsole::Printf(&szShotString);
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2365
#endif // WIP
// match: 0x016F9F30
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderShotScore
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderShotScore(bool bHelp)
{
    // pdbx: partial lift (1 of 23 instructions unrecognised)
    if (!bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL && Sniper2_Actor_HUDHandler::s_bDisplayShotScore) {
        if (Sniper2_HUD_ShotScoreTracker::GetQualifiedShotResult()) {
            Sniper2_HUD_ShotScoreTracker::GetQualifiedShotResult();
            // unrec +0x0067: call 0xaea0ef
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2375
// match: 0x016FA020
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderBleedoutTimer
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderBleedoutTimer(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    int iSeconds;
    int iMinutes;
    if (!bHelp && !bInterrogate) {
        iMinutes = Asura_Maths::FloatToInt_Chop(Sniper2_Actor_HUDHandler::s_fIncapacitatedTime / 60.0f);
        iSeconds = Asura_Maths::FloatToInt_Chop(Sniper2_Actor_HUDHandler::s_fIncapacitatedTime - (float)(iMinutes * 60));
        Asura_CommandConsole::Printf(L"%02d:%02d", iMinutes, iSeconds);
    }
    return true;
} // pdbx: the closing brace's line entry is line 2388
#if 0 // WIP // match: 0x016FA0F0
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderCoopAmmoIndicators
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderCoopAmmoIndicators(bool bHelp)
{
    // pdbx: partial lift (60 of 403 instructions unrecognised)
    const Sniper2_ClientEntity_Pickup *pxPickup;
    const float fDistance;
    const bool bIsRGP;
    Asura_Bounding_Box xPhysicsBox;
    Asura_GUIMenu_Root *pxRootObject;
    STORED_WIDGETS uWidget;
    float fAlpha;
    Asura_GUIMenu_Element_Image *pxIndicator;
    float fRange;
    float fDelta;
    const Sniper2_ClientEntity_AmmoMarker *pxAmmoMarker;
    if (bHelp) {
        return true;
    }
    if (Sniper2_Settings::IsCoop() && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_Pickup> xIt(Sniper2_ClientEntity_Pickup::GetList(), true);
        while (!xIt.Done()) {
            pxPickup = xIt.GetCurrent();
            xIt.Next();
            // unrec +0x0094: mov eax, dword ptr [edx + 4]
            // unrec +0x0097: mov ecx, dword ptr [eax + 8]
            // unrec +0x00A0: mov eax, dword ptr [edx + 4]
            // unrec +0x00A3: mov edx, dword ptr [eax + 8]
            // unrec +0x00AC: lea edx, [eax + edx + 4]
            // unrec +0x00B6: mov eax, dword ptr [eax + ecx + 4]
            // unrec +0x00BC: mov ecx, edx
            // unrec +0x00BE: mov edx, dword ptr [eax + 4]
            // unrec +0x00C1: call edx
            // unrec +0x00CA: push eax
            // unrec +0x00D5: mov edx, dword ptr [ecx + 4]
            // unrec +0x00D8: mov eax, dword ptr [edx + 8]
            // unrec +0x00DE: mov edx, dword ptr [ecx + 4]
            // unrec +0x00E1: mov ecx, dword ptr [edx + 8]
            // unrec +0x00E7: lea ecx, [edx + ecx + 4]
            // unrec +0x00EE: mov eax, dword ptr [edx + eax + 4]
            // unrec +0x00F4: mov edx, dword ptr [eax + 4]
            // unrec +0x00F7: call edx
            // unrec +0x0100: mov ecx, eax
            // unrec +0x0102: call 0xb18f08
            // unrec +0x0107: mov ecx, eax
            // unrec +0x0109: call 0xafbe44
            // unrec +0x010E: fstp dword ptr [ebp - 0x2c]
            if (pxPickup->GetWeaponType() != SNIPER2_WT_RPG) {
                bIsRGP = pxPickup->GetAmmoBPHash() == 0x1B9E9;
                if (Sniper2_Actor_HUDHandler::s_fCoopAmmoIndicatorFar < fDistance) {
                    if (bIsRGP) {
                        // unrec +0x0163: mov ecx, dword ptr [eax + 4]
                        // unrec +0x0166: mov edx, dword ptr [ecx + 4]
                        // unrec +0x016C: lea ecx, [eax + edx + 4]
                        // unrec +0x0170: call 0xae9578
                        // unrec +0x0175: movzx ecx, al
                        // unrec +0x0178: test ecx, ecx
                        // unrec +0x017A: je 0x16fa4c8
                        if (!pxPickup->WasDropped()) {
                            if (!pxPickup->GetCollected()) {
                                // unrec +0x01AF: mov edx, dword ptr [ecx + 4]
                                // unrec +0x01B2: mov eax, dword ptr [edx + 8]
                                // unrec +0x01B8: mov edx, dword ptr [ecx + 4]
                                // unrec +0x01BB: mov ecx, dword ptr [edx + 8]
                                // unrec +0x01C1: lea ecx, [edx + ecx + 4]
                                // unrec +0x01C8: mov eax, dword ptr [edx + eax + 4]
                                // unrec +0x01CC: mov edx, dword ptr [eax + 0x34]
                                // unrec +0x01CF: call edx
                                if (Asura_Camera::IsAABBInFrustum(xPhysicsBox)) {
                                    uWidget = (bIsRGP != 0) + 67;
                                    pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(uWidget, 8u, false, true);
                                    if (pxRootObject != NULL) {
                                        if (pxRootObject->GetType() == 1001) {
                                            pxIndicator = pxRootObject;
                                            Asura_Vector_3 xExtents = xPhysicsBox.CalculateExtents();
                                            Asura_Vector_3 xPosition = xPhysicsBox.CalculateCentre();
                                            xPosition.y = xPosition.y - xExtents.y;
                                            Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xPosition);
                                            xPosition.x = xPosition.x - pxIndicator->GetScaledWorldBounds().GetWidth() * 0.5f;
                                            xPosition.y = xPosition.y - pxIndicator->GetScaledWorldBounds().GetHeight() * 0.5f;
                                            fAlpha = 1.0f;
                                            if (Sniper2_Actor_HUDHandler::s_fCoopAmmoIndicatorNear >= fDistance) {
                                                fRange = Sniper2_Actor_HUDHandler::s_fCoopAmmoIndicatorNear - 2.0f;
                                                fDelta = Sniper2_Actor_HUDHandler::s_fCoopAmmoIndicatorNear - fDistance;
                                                fAlpha = 1.0f - fDelta / fRange;
                                            }
                                            pxIndicator->GetColour();
                                            pxIndicator->GetColour();
                                            pxIndicator->GetColour();
                                            pxIndicator->SetColour(pxIndicator->GetColour().m_fR, pxIndicator->GetColour().m_fG, pxIndicator->GetColour().m_fB, fAlpha);
                                            pxIndicator->Reposition(xPosition.x, xPosition.y);
                                            pxIndicator->Render(0u, pxIndicator->GetScaledWorldBounds());
                                        }
                                    }
                                }
                            }
                        }
                    }
                    // unrec +0x03D8: jmp 0x16fa14a
                    Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_AmmoMarker> xIter(Sniper2_ClientEntity_AmmoMarker::GetList(), true);
                    while (!xIter.Done()) {
                        pxAmmoMarker = xIter.GetCurrent();
                        xIter.Next();
                        Asura_Vector_3 xPosition = pxAmmoMarker->GetPosition();
                        // unrec +0x0448: mov eax, dword ptr [edx + 4]
                        // unrec +0x044B: mov ecx, dword ptr [eax + 8]
                        // unrec +0x0454: mov eax, dword ptr [edx + 4]
                        // unrec +0x0457: mov edx, dword ptr [eax + 8]
                        // unrec +0x0460: lea edx, [eax + edx + 4]
                        // unrec +0x046A: mov eax, dword ptr [eax + ecx + 4]
                        // unrec +0x0470: mov ecx, edx
                        // unrec +0x0472: mov edx, dword ptr [eax + 4]
                        // unrec +0x0475: call edx
                        // unrec +0x047E: push eax
                        // unrec +0x048C: call 0xb18f08
                        // unrec +0x0491: mov ecx, eax
                        // unrec +0x0493: call 0xafbe44
                        // unrec +0x0498: fstp dword ptr [ebp - 0x10c]
                        if (fDistance > Sniper2_Actor_HUDHandler::s_fCoopAmmoIndicatorFar) {
                            // unrec +0x04B9: mov ecx, dword ptr [eax + 4]
                            // unrec +0x04BC: mov edx, dword ptr [ecx + 4]
                            // unrec +0x04C5: lea ecx, [eax + edx + 4]
                            // unrec +0x04C9: call 0xae9578
                            // unrec +0x04CE: movzx ecx, al
                            // unrec +0x04D1: test ecx, ecx
                            // unrec +0x04D3: je 0x16fa707
                            if (Asura_Camera::IsSphereInFrustum(xPosition, 0.0f)) {
                                pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(COOP_AMMO_INDICATOR, 8u, false, true);
                                if (pxRootObject != NULL) {
                                    if (pxRootObject->GetType() == 1001) {
                                        pxIndicator = pxRootObject;
                                        Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xPosition);
                                        xPosition.x = xPosition.x - pxIndicator->GetScaledWorldBounds().GetWidth() * 0.5f;
                                        xPosition.y = xPosition.y - pxIndicator->GetScaledWorldBounds().GetHeight() * 0.5f;
                                        pxIndicator->Reposition(xPosition.x, xPosition.y);
                                        pxIndicator->Render(0u, pxIndicator->GetScaledWorldBounds());
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2501
#endif // WIP
#if 0 // WIP // match: 0x016FAC40
// Sniper2_Actor_HUDHandler::RenderScopeHitIndicators
void Sniper2_Actor_HUDHandler::RenderScopeHitIndicators()
{
    Asura_GUIMenu_Root *pxRootObject;
    Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator &xIndicator;
    Asura_GUIMenu_Element_Image *pxImageElement;
    if (Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> > xIter = Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xHitIndicators.BeginIteration();
        while (!xIter.IsDone()) {
            xIndicator = xIter.GetData();
            xIter.Next();
            pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(SCOPE_HIT_INDICATOR, 2u, false, true);
            if (pxRootObject != NULL) {
                if (pxRootObject->GetType() == 1001) {
                    pxImageElement = pxRootObject;
                    pxImageElement->SetRotation(xIndicator.m_fDamageAngle);
                    pxImageElement->Render(0u, pxImageElement->GetScaledWorldBounds());
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2523
#endif // WIP
// match: 0x016FADB0
// Sniper2_Actor_HUDHandler::OpenRewardPopup
bool Sniper2_Actor_HUDHandler::OpenRewardPopup(const wchar_t *wszName, float fProgress, float fTarget)
{
    // pdbx: partial lift (1 of 26 instructions unrecognised)
    if (Sniper2_Actor_HUDHandler::s_bDisplayShotScore) {
        return false;
    }
    m_fRewardPopupTimer = dvs_fRewardPopupTime;
    m_wszRewardPopupName = wszName;
    // unrec +0x0075: call 0xaf363b
    return true;
} // pdbx: the closing brace's line entry is line 2535
#if 0 // WIP // match: 0x016FAE70
// Sniper2_Actor_HUDHandler::OpenRewardPopup
bool Sniper2_Actor_HUDHandler::OpenRewardPopup(const wchar_t *wszName, unsigned int uProgress, unsigned int uTarget)
{
    if (Sniper2_Actor_HUDHandler::s_bDisplayShotScore) {
        return false;
    }
    m_fRewardPopupTimer = dvs_fRewardPopupTime;
    m_wszRewardPopupName = wszName;
    Asura_PrintfToBfr(&m_wszRewardPopupProgress, L"%u / %u", 32u, true, uProgress, uTarget);
    return true;
} // pdbx: the closing brace's line entry is line 2547
#endif // WIP
#if 0 // WIP // match: 0x016FAF20
// Sniper2_Actor_HUDHandler::RenderAwarenessMeter
void Sniper2_Actor_HUDHandler::RenderAwarenessMeter()
{
    // pdbx: partial lift (25 of 327 instructions unrecognised)
    const Asura_Blueprint *pxTacticalDiff;
    bool bEnabled;
    Asura_Vector_3 xPosition;
    float fCameraAngle;
    float fAngle;
    float fDot;
    float fTimeDelta;
    pxTacticalDiff = Sniper2_Settings::GetDifficultyBPTactical();
    bEnabled = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxTacticalDiff, 0x58178130, true);
    if (!bEnabled) {
        Sniper2_Actor_HUDHandler::s_bShowAwareness = false;
    }
    if (Sniper2_Actor_HUDHandler::s_bShowAwareness && bEnabled) {
        if (!m_xOwner.IsIncapacitated()) {
            if (m_xOwner.GetActorCamera()) {
                if (m_xOwner.GetActorCamera()->GetCurrentMode() != Sniper2_Actor_Camera::FIRST_PERSON_CAM && m_pxAwarenessMeterInstance != NULL) {
                    if (m_pxAwarenessMeterInstance->GetAnimation()) {
                        // unrec +0x0129: mov eax, dword ptr [edx + 4]
                        // unrec +0x012C: mov ecx, dword ptr [eax + 8]
                        // unrec +0x0135: mov eax, dword ptr [edx + 4]
                        // unrec +0x0138: mov edx, dword ptr [eax + 8]
                        // unrec +0x0141: lea edx, [eax + edx + 4]
                        // unrec +0x014B: mov eax, dword ptr [eax + ecx + 4]
                        // unrec +0x0151: mov ecx, edx
                        // unrec +0x0153: mov edx, dword ptr [eax + 4]
                        // unrec +0x0156: call edx
                        // unrec +0x015F: push eax
                        // unrec +0x0163: call 0xb0a4b2
                        if (m_xOwner.GetStance(false) != SNIPER2_CROUCH) {
                            if (m_xOwner.GetStance(false) != SNIPER2_PRONE) {
                                xPosition.y = xPosition.y - Sniper2_Actor_HUDHandler::s_fAwarenessMeterOffset_Standing;
                                // unrec +0x019F: jmp 0x16fb0e7
                                xPosition.y = xPosition.y - Sniper2_Actor_HUDHandler::s_fAwarenessMeterOffset_Crouched;
                            } else {
                                xPosition.y = xPosition.y - Sniper2_Actor_HUDHandler::s_fAwarenessMeterOffset_Prone;
                            }
                            Asura_Matrix_3x3 xOri;
                            xOri.Identity();
                            Asura_Vector_3 xCameraDirection(m_xOwner.GetActorCamera()->GetCameraDirection());
                            if (Sniper2_Actor_HUDHandler::s_bRotateAwarenessMeterWithCamera) {
                                Asura_Vector_3 xDirection(xCameraDirection);
                                xDirection.y = 0.0f;
                                Asura_Vector_3 xAxis;
                                xAxis.x = m_xOwner.GetActorCamera()->GetCameraOrientation().e11;
                                m_xOwner.GetActorCamera()->GetCameraOrientation();
                                xAxis.y = 0.0f;
                                xAxis.z = m_xOwner.GetActorCamera()->GetCameraOrientation().e31;
                                m_xOwner.GetActorCamera()->GetCameraOrientation();
                                fDot = xCameraDirection * xDirection;
                                // unrec +0x02F8: fstp dword ptr [esp]
                                // unrec +0x02FB: call 0x16fb740
                                // unrec +0x0303: fstp dword ptr [ebp - 0xb4]
                                if (fCameraAngle >= Sniper2_Actor_HUDHandler::s_fMaxCameraAngleBeforeInterp && 0.0f >= xCameraDirection.y) {
                                    if (Sniper2_Actor_HUDHandler::s_fAwarenessMeterAngle != Sniper2_Actor_HUDHandler::s_fMaxAwarenessMeterAngle && Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTime > Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTimer) {
                                        Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTimer = Asura_Timers::GetGameTimeSlice() + Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTimer;
                                        fTimeDelta = Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTimer / Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTime;
                                        Sniper2_Actor_HUDHandler::s_fAwarenessMeterAngle = Sniper2_Actor_HUDHandler::s_fMaxAwarenessMeterAngle * fTimeDelta;
                                        if (Sniper2_Actor_HUDHandler::s_fAwarenessMeterAngle > Sniper2_Actor_HUDHandler::s_fMaxAwarenessMeterAngle) {
                                            Sniper2_Actor_HUDHandler::s_fAwarenessMeterAngle = Sniper2_Actor_HUDHandler::s_fMaxAwarenessMeterAngle;
                                        }
                                    }
                                } else {
                                    if (Sniper2_Actor_HUDHandler::s_fMinCameraAngleBeforeInterp >= fCameraAngle && Sniper2_Actor_HUDHandler::s_fAwarenessMeterAngle != 0.0f && Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTimer > 0.0f) {
                                        Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTimer = Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTimer - Asura_Timers::GetGameTimeSlice();
                                        fTimeDelta = Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTimer / Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTime;
                                        Sniper2_Actor_HUDHandler::s_fAwarenessMeterAngle = Sniper2_Actor_HUDHandler::s_fMaxAwarenessMeterAngle * fTimeDelta;
                                        if (0.0f > Sniper2_Actor_HUDHandler::s_fAwarenessMeterAngle) {
                                            Sniper2_Actor_HUDHandler::s_fAwarenessMeterAngle = 0.0f;
                                        }
                                    }
                                }
                                fAngle = Asura_Maths::DegToRad(-Sniper2_Actor_HUDHandler::s_fAwarenessMeterAngle);
                                Asura_Quat xOrientation;
                                xOrientation.FromRotation(fAngle, xAxis);
                                xOrientation.ToMatrix(xOri);
                            }
                            Asura_MaterialResponse_System::SetMaterialProjectContextCallback(Sniper2_PlatformStencilSetup::MaterialContextCallback);
                            Sniper2_PlatformStencilSetup::PrepareForAwarenessMeterRendering();
                            Sniper2_PlatformStencilSetup::SetRenderingPlayer(true);
                            // unrec +0x04E5: mov eax, dword ptr [edx + 4]
                            // unrec +0x04E8: mov ecx, dword ptr [eax + 8]
                            // unrec +0x04F1: lea ecx, [edx + ecx + 4]
                            // unrec +0x04FD: mov edx, dword ptr [eax + 4]
                            // unrec +0x0500: mov eax, dword ptr [edx + 8]
                            // unrec +0x0509: mov eax, dword ptr [edx + eax + 4]
                            // unrec +0x050D: mov edx, dword ptr [eax + 0x48]
                            // unrec +0x0510: call edx
                            // unrec +0x0519: mov ecx, eax
                            // unrec +0x051B: call 0xb10d3f
                            Sniper2_PlatformStencilSetup::SetRenderingPlayer(false);
                            m_pxAwarenessMeterInstance->SetNewPosAndOri(xPosition, xOri);
                            Sniper2_PlatformStencilSetup::SetRenderingAwarenessMode(Sniper2_PlatformStencilSetup::PHASE_PLAYERMASKED);
                            m_pxAwarenessMeterInstance->Render(-1);
                            Sniper2_PlatformStencilSetup::SetRenderingAwarenessMode(Sniper2_PlatformStencilSetup::PHASE_NORMAL);
                            m_pxAwarenessMeterInstance->Render(-1);
                            Sniper2_PlatformStencilSetup::SetRenderingAwarenessMode(Sniper2_PlatformStencilSetup::PHASE_NONE);
                            Sniper2_PlatformStencilSetup::FinishAwarenessMeterRendering();
                            Asura_MaterialResponse_System::SetMaterialProjectContextCallback(NULL);
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2700
#endif // WIP
#if 0 // WIP // match: 0x016FB970
// Sniper2_Actor_HUDHandler::RenderBuddyPosition
void Sniper2_Actor_HUDHandler::RenderBuddyPosition()
{
    // pdbx: partial lift (20 of 537 instructions unrecognised)
    Asura_GUIMenu_Root *pxRootObject;
    Asura_Bounding_Rectangle xScreenBounds;
    const Asura_GUIMenu_Element_Custom *pxCustomElement;
    const Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo;
    const Sniper2_ClientEntity_Actor *pxPlayer;
    STORED_WIDGETS uGUIImageID;
    const Asura_Bounding_Box &xPhysicsBox;
    Asura_GUIMenu_Element_Image *pxIndicator;
    float fZoomDelta;
    float fCurrentZoom;
    float fHeightDelta;
    float fHalfViewportWidth;
    float fHalfViewportHeight;
    Asura_GUIMenu_Element_Image *pxImage;
    float fRotation;
    if (Sniper2_Settings::IsCoop()) {
        pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(BUDDY_POSITION_GROUP, 8u, false, true);
        if (pxRootObject != NULL) {
            if (pxRootObject->GetType() == 1007) {
                pxCustomElement = pxRootObject;
                xScreenBounds.MinX = pxCustomElement->GetScaledWorldBounds().MinX;
                xScreenBounds.MinY = pxCustomElement->GetScaledWorldBounds().MinY;
                xScreenBounds.MaxX = pxCustomElement->GetScaledWorldBounds().MaxX;
                xScreenBounds.MaxY = pxCustomElement->GetScaledWorldBounds().MaxY;
                pxCustomElement->GetScaledWorldBounds();
                Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_PlayerInfo> xIt(Sniper2_ClientEntity_PlayerInfo::GetList(), true);
                while (!xIt.Done()) {
                    pxPlayerInfo = xIt.GetCurrent();
                    xIt.Next();
                    // unrec +0x00D2: mov ecx, dword ptr [eax + 4]
                    // unrec +0x00D5: mov edx, dword ptr [ecx + 4]
                    // unrec +0x00DB: lea ecx, [eax + edx + 4]
                    // unrec +0x00DF: call 0xb249d4
                    // unrec +0x00E4: push eax
                    // unrec +0x00E5: call 0xaeb274
                    // unrec +0x00ED: movzx ecx, al
                    // unrec +0x00F0: test ecx, ecx
                    // unrec +0x00F2: jne 0x16fc1dc
                    pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(pxPlayerInfo->GetPuppetGuid());
                    if (pxPlayer != NULL) {
                        if (pxPlayer->GetControllingPhysicsObjectHandler()) {
                            if (pxPlayer->GetControllingPhysicsObjectHandler()->GetPhysicsObject()) {
                                if (pxPlayer->GetControllingPhysicsObjectHandler()->GetPhysicsObject()) {
                                    uGUIImageID = BUDDY_POSITION_INDICATOR_SNIPER;
                                    if (!pxPlayer->IsIncapacitated()) {
                                        // unrec +0x017E: mov ecx, dword ptr [eax + 4]
                                        // unrec +0x0181: mov edx, dword ptr [ecx + 8]
                                        // unrec +0x0187: lea ecx, [eax + edx + 4]
                                        // unrec +0x018B: call 0xb040d5
                                        // unrec +0x0190: movzx ecx, al
                                        // unrec +0x0193: test ecx, ecx
                                        // unrec +0x0195: je 0x16fbb17
                                    }
                                    uGUIImageID = BUDDY_POSITION_INCAP;
                                    Sniper2_Actor_HUDHandler::s_bBuddyIncapModifier = true;
                                    // unrec +0x01A5: jmp 0x16fbb32
                                    if (pxPlayerInfo->GetPlayerSlot() == SNIPER2_PLAYER_SPOTTER) {
                                        uGUIImageID = BUDDY_POSITION_INDICATOR_SPOTTER;
                                    }
                                    Sniper2_Actor_HUDHandler::s_bBuddyIncapModifier = false;
                                    pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(uGUIImageID, 8u, false, true);
                                    if (pxRootObject != NULL) {
                                        if (pxRootObject->GetType() == 1001) {
                                            pxIndicator = pxRootObject;
                                            xPhysicsBox = pxPlayer->GetControllingPhysicsObjectHandler()->GetPhysicsObject()->GetBoundingBox();
                                            Asura_Vector_3 xMarkerPosition = xPhysicsBox.CalculateCentre();
                                            Asura_Vector_3 xExtents = xPhysicsBox.CalculateExtents();
                                            xMarkerPosition.y = xMarkerPosition.y - xExtents.y * 0.5f;
                                            if (m_xOwner.GetInputHandler()) {
                                                if (!m_xOwner.GetInputHandler()->LookingThroughBins()) {
                                                    if (m_xOwner.GetInputHandler()->IsScoped()) {
                                                        if (m_xOwner.GetCurrentWeapon()) {
                                                        } else {
                                                        }
                                                        fCurrentZoom = 0.0f;
                                                        fZoomDelta = 1.0f - fCurrentZoom;
                                                        fHeightDelta = 0.699999988f * fZoomDelta + 0.300000012f;
                                                        xMarkerPosition.y = xMarkerPosition.y - fHeightDelta;
                                                    } else {
                                                        xMarkerPosition.y = xMarkerPosition.y - 1.0f;
                                                    }
                                                    Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xMarkerPosition);
                                                    if (0.0f <= xMarkerPosition.z) {
                                                        if (!xScreenBounds.Contains(Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y))) {
                                                            pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(BUDDY_POSITION_ARROW, 8u, false, true);
                                                            if (pxRootObject != NULL) {
                                                                if (pxRootObject->GetType() == 1001) {
                                                                    pxImage = pxRootObject;
                                                                    fHalfViewportWidth = xScreenBounds.GetWidth() * 0.5f;
                                                                    fHalfViewportHeight = xScreenBounds.GetHeight() * 0.5f;
                                                                    Asura_Vector_2 xScreenCentre = xScreenBounds.GetTopLeft() + xScreenBounds.GetDimension() * 0.5f;
                                                                    xMarkerPosition.x = xMarkerPosition.x - xScreenCentre.x;
                                                                    xMarkerPosition.y = xMarkerPosition.y - xScreenCentre.y;
                                                                    fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(0.0f, -1.0f), Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y));
                                                                    Sniper2_Maths::ProjectToScreenEdge(xMarkerPosition, fRotation);
                                                                    xMarkerPosition.x = Asura_Maths::ClampToRange<float>(xMarkerPosition, pxImage->GetScaledWorldBounds().GetHeight() * 0.5f + -fHalfViewportWidth, fHalfViewportWidth - pxImage->GetScaledWorldBounds().GetHeight() * 0.5f);
                                                                    // unrec +0x0635: call 0xb0ba74
                                                                    // unrec +0x063D: fstp dword ptr [ebp - 0x9c]
                                                                    fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(-(xScreenCentre.x * 0.5f), -1.0f), Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y));
                                                                    pxImage->SetRotation(-fRotation);
                                                                    xMarkerPosition.x = xMarkerPosition.x + xScreenCentre.x;
                                                                    xMarkerPosition.y = xMarkerPosition.y + xScreenCentre.y;
                                                                    xMarkerPosition.x = xMarkerPosition.x - pxImage->GetScaledWorldBounds().GetWidth() * 0.5f;
                                                                    xMarkerPosition.y = xMarkerPosition.y - pxImage->GetScaledWorldBounds().GetHeight() * 0.5f;
                                                                    pxImage->Reposition(xMarkerPosition.x, xMarkerPosition.y);
                                                                    pxImage->Render(2u, pxImage->GetScaledWorldBounds());
                                                                }
                                                            }
                                                        } else {
                                                            xMarkerPosition.x = xMarkerPosition.x - pxIndicator->GetScaledWorldBounds().GetWidth() * 0.5f;
                                                            xMarkerPosition.y = xMarkerPosition.y - pxIndicator->GetScaledWorldBounds().GetHeight() * 0.5f;
                                                            pxIndicator->Reposition(xMarkerPosition.x, xMarkerPosition.y);
                                                            pxIndicator->Render(2u, pxIndicator->GetScaledWorldBounds());
                                                        }



                                                        // unrec +0x086C: jmp 0x16fba19

                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2832
#endif // WIP
#if 0 // WIP // match: 0x016FC5C0
// Sniper2_Actor_HUDHandler::RenderObjectiveIndicator
void Sniper2_Actor_HUDHandler::RenderObjectiveIndicator()
{
    // pdbx: partial lift (28 of 647 instructions unrecognised)
    const Sniper2_ClientEntity_Actor *pxPlayer;
    const Asura_ClientEntity_Objective *pxObjective;
    unsigned int uCounter;
    unsigned int uMarker;
    STORED_WIDGETS uIndicatorToDisplay;
    const Sniper2_ClientEntity_ObjectiveMarker *pxMarker;
    Asura_GUIMenu_Root *pxRootObject;
    float fHalfViewportWidth;
    Asura_Bounding_Rectangle xScreenBounds;
    const Asura_GUIMenu_Element_Custom *pxCustomElement;
    float fHalfViewportHeight;
    int iDistance;
    Asura_GUIMenu_Element_Image *pxContainerItem;
    float fAlpha;
    Asura_GUIMenu_Element_Text *pxDistanceText;
    Asura_GUIMenu_Element_Image *pxArrowImage;
    float fRotation;
    pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
    if (pxPlayer != NULL) {
        Asura_List_ConstIt<Asura_ClientEntity_Objective> xIter(Asura_ClientEntity_Objective::GetSortedList());
        for (; !xIter.Done(); xIter.Next()) {
            pxObjective = xIter.GetCurrent();
            if (pxObjective != NULL) {
                if (pxObjective->IsReady()) {
                    uCounter = 0u;
                    uMarker = 999u;
                    uIndicatorToDisplay = NUM_STORED_WIDGETS;
                    uCounter = uCounter + 1;
                    uMarker = pxObjective->GetMarker(uCounter);
                    pxMarker = Sniper2_ClientEntity_ObjectiveMarker::FindEntity(uMarker);
                    if (pxMarker != NULL) {
                        // unrec +0x00E3: mov ecx, dword ptr [eax + 4]
                        // unrec +0x00E6: mov edx, dword ptr [ecx + 4]
                        // unrec +0x00EC: lea ecx, [eax + edx + 4]
                        // unrec +0x00F0: call 0xae9578
                        // unrec +0x00F5: movzx ecx, al
                        // unrec +0x00F8: test ecx, ecx
                        // unrec +0x00FA: je 0x16fc6d3
                        uIndicatorToDisplay = GetIndicatorID(uMarker, *pxObjective, *pxMarker);
                    }
                    if (uIndicatorToDisplay < NUM_STORED_WIDGETS) {
                        pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(OBJECTIVE_INDICATOR_GROUP, 8u, false, true);
                        if (pxRootObject != NULL) {
                            if (pxRootObject->GetType() == 1007) {
                                pxCustomElement = pxRootObject;
                                xScreenBounds.MinX = pxCustomElement->GetScaledWorldBounds().MinX;
                                xScreenBounds.MinY = pxCustomElement->GetScaledWorldBounds().MinY;
                                xScreenBounds.MaxX = pxCustomElement->GetScaledWorldBounds().MaxX;
                                xScreenBounds.MaxY = pxCustomElement->GetScaledWorldBounds().MaxY;
                                pxCustomElement->GetScaledWorldBounds();
                                fHalfViewportWidth = xScreenBounds.GetWidth() * 0.5f;
                                fHalfViewportHeight = xScreenBounds.GetHeight() * 0.5f;
                                Asura_Vector_2 xScreenCentre = xScreenBounds.GetTopLeft() + xScreenBounds.GetDimension() * 0.5f;
                                pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(uIndicatorToDisplay, 8u, false, true);
                                if (pxRootObject != NULL) {
                                    if (pxRootObject->GetType() == 1001) {
                                        pxContainerItem = pxRootObject;
                                        Asura_Vector_3 xMarkerPosition(pxMarker->GetCurrentPosition());
                                        Asura_RGBA xColourWithAlphaChange(pxContainerItem->GetColour());
                                        fAlpha = xColourWithAlphaChange.m_fA;
                                        // unrec +0x0292: mov ecx, dword ptr [eax + 4]
                                        // unrec +0x0295: mov edx, dword ptr [ecx + 8]
                                        // unrec +0x029B: mov ecx, dword ptr [eax + 4]
                                        // unrec +0x029E: mov eax, dword ptr [ecx + 8]
                                        // unrec +0x02A4: lea ecx, [ecx + eax + 4]
                                        // unrec +0x02AB: mov edx, dword ptr [eax + edx + 4]
                                        // unrec +0x02B1: mov eax, dword ptr [edx + 4]
                                        // unrec +0x02B4: call eax
                                        // unrec +0x02BD: push eax
                                        // unrec +0x02CB: call 0xb18f08
                                        // unrec +0x02D0: mov ecx, eax
                                        // unrec +0x02D2: call 0xafbe44
                                        // unrec +0x02D7: push ecx
                                        // unrec +0x02D8: fstp dword ptr [esp]
                                        // unrec +0x02DB: call 0x16f8ca0
                                        // unrec +0x02E3: mov dword ptr [ebp - 0x108], eax
                                        Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xMarkerPosition);
                                        if (Sniper2_Settings::IsMultiPlayer()) {
                                            if (Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_BOMBINGRUN && !Sniper2_Actor_HUDHandler::s_bDisplayObjectiveIndicators) {
                                                if ((float)iDistance > Sniper2_Actor_HUDHandler::s_fBombingRunObjectiveDisplayRange) {
                                                    // unrec +0x0336: jmp 0x16fd037
                                                } else {
                                                    if ((float)iDistance > Sniper2_Actor_HUDHandler::s_fBombingRunObjectiveDisplayRange / 2.0f) {
                                                        fAlpha = (Sniper2_Actor_HUDHandler::s_fBombingRunObjectiveDisplayRange - (float)iDistance) / (Sniper2_Actor_HUDHandler::s_fBombingRunObjectiveDisplayRange / 2.0f);
                                                        fAlpha = fAlpha * g_fCachedObjectiveIndicatorAlpha;
                                                        xColourWithAlphaChange.m_fA = fAlpha;
                                                    } else {
                                                        xColourWithAlphaChange.m_fA = g_fCachedObjectiveIndicatorAlpha;
                                                    }
                                                }
                                            }
                                        }
                                        if (xMarkerPosition.z > 0.0f) {
                                            if (xScreenBounds.Contains(Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y))) {
                                                if (Sniper2_Actor_HUDHandler::s_bDisplayObjectiveIndicators) {
                                                    pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(OBJECTIVE_INDICATOR_DISTANCE, 8u, false, true);
                                                    if (pxRootObject != NULL) {
                                                        if (pxRootObject->GetType() == 1002) {
                                                            pxDistanceText = pxRootObject;
                                                            Asura_String xText;
                                                            xText += iDistance;
                                                            xText += "m";
                                                            pxDistanceText->SetText(Asura_String(xText.GetString()));
                                                            Asura_Vector_3 xTextPosition(xMarkerPosition);
                                                            xTextPosition.x = xTextPosition.x - pxDistanceText->GetScaledWorldBounds().GetWidth() * 0.5f;
                                                            xTextPosition.y = xTextPosition.y - pxDistanceText->GetScaledWorldBounds().GetHeight() * 0.5f;
                                                            xTextPosition.y = pxContainerItem->GetScaledWorldBounds().GetHeight() + xTextPosition.y;
                                                            pxDistanceText->Reposition(xTextPosition.x, xTextPosition.y);
                                                            pxDistanceText->Render(0u, pxDistanceText->GetScaledWorldBounds());
                                                        }
                                                    }
                                                } else {
                                                    pxContainerItem->SetColour(xColourWithAlphaChange);
                                                }
                                                xMarkerPosition.x = xMarkerPosition.x - pxContainerItem->GetScaledWorldBounds().GetWidth() * 0.5f;
                                                xMarkerPosition.y = xMarkerPosition.y - pxContainerItem->GetScaledWorldBounds().GetHeight() * 0.5f;
                                                pxContainerItem->Reposition(xMarkerPosition.x, xMarkerPosition.y);
                                                pxContainerItem->Render(0u, pxContainerItem->GetScaledWorldBounds());
                                            } else {
                                                if (Sniper2_Actor_HUDHandler::s_bDisplayObjectiveIndicators) {
                                                    pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(OBJECTIVE_INDICATOR_ARROW, 8u, false, true);
                                                    if (pxRootObject != NULL) {
                                                        if (pxRootObject->GetType() == 1001) {
                                                            pxArrowImage = pxRootObject;
                                                            xColourWithAlphaChange = pxArrowImage->GetColour();
                                                            if (Sniper2_Settings::IsMultiPlayer()) {
                                                                if (Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_BOMBINGRUN) {
                                                                    xColourWithAlphaChange.m_fA = fAlpha;
                                                                }
                                                            }
                                                            xMarkerPosition.x = xMarkerPosition.x - xScreenCentre.x;
                                                            xMarkerPosition.y = xMarkerPosition.y - xScreenCentre.y;
                                                            fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(0.0f, -1.0f), Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y));
                                                            Sniper2_Maths::ProjectToScreenEdge(xMarkerPosition, fRotation);
                                                            xMarkerPosition.x = Asura_Maths::ClampToRange<float>(xMarkerPosition, pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f + -fHalfViewportWidth, fHalfViewportWidth - pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f);
                                                            // unrec +0x08F1: call 0xb0ba74
                                                            // unrec +0x08F9: fstp dword ptr [ebp - 0xd4]
                                                            fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(-(xScreenCentre.x * 0.5f), -1.0f), Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y));
                                                            pxArrowImage->SetRotation(-fRotation);
                                                            xMarkerPosition.x = xMarkerPosition.x + xScreenCentre.x;
                                                            xMarkerPosition.y = xMarkerPosition.y + xScreenCentre.y;
                                                            xMarkerPosition.x = xMarkerPosition.x - pxArrowImage->GetScaledWorldBounds().GetWidth() * 0.5f;
                                                            xMarkerPosition.y = xMarkerPosition.y - pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f;
                                                            pxArrowImage->Reposition(xMarkerPosition.x, xMarkerPosition.y);
                                                            pxArrowImage->Render(0u, pxArrowImage->GetScaledWorldBounds());
                                                        }
                                                    }
                                                }
                                            }
                                            // unrec +0x0A7B: jb 0x16fc660
                                            // unrec +0x0A81: jmp 0x16fc60f
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2998
#endif // WIP
#if 0 // WIP // match: 0x016FD480
// Sniper2_Actor_HUDHandler::UpdateAimingAid
void Sniper2_Actor_HUDHandler::UpdateAimingAid()
{
    // pdbx: partial lift (45 of 451 instructions unrecognised)
    Sniper2_Actor_HUDHandler::AimHelperEntity *pxBestHelper;
    const Asura_Blueprint *pxWeaponDiff;
    bool bNeedTag;
    float fBestHelpDist;
    bool bActive;
    bool bEnabled;
    const Sniper2_Actor_InputHandler *pxInputHandler;
    const Sniper2_Actor_HeartRateHandler *pxHeartRateHandler;
    Sniper2_Actor_HUDHandler::AimHelperEntity *pxHelper;
    const Sniper2_ClientEntity_Actor *pxCurrent;
    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> > xIt;
    bool bInclude;
    bool bExclude;
    float fDistFromReticule;
    float fRange;
    const Asura_LOS_OutputData *pxOutput;
    float fDist;
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon;
    bActive = false;
    pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();
    bEnabled = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxWeaponDiff, 0xFFA2A28, true);
    bNeedTag = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxWeaponDiff, 0xBC40F73F, true);
    if (bEnabled) {
        pxInputHandler = m_xOwner.GetInputHandler();
        if (pxInputHandler != NULL) {
            if (pxInputHandler->IsScoped()) {
                pxHeartRateHandler = m_xOwner.GetHeartRateHandler();
                if (pxHeartRateHandler != NULL && pxHeartRateHandler != NULL) {
                    if (pxHeartRateHandler->GetIsEmptyLung()) {
                        if (!m_xOwner.GetMovementSpeed()) {
                            bActive = true;
                        }
                    }
                }
            }
        }
    }
    if (!bActive) {
        pxHelper = NULL;
        Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> > xIt = m_xAimHelpers.BeginIteration();
        while (xIt.IsValid()) {
            xIt.GetData();
            pxHelper = xIt.GetData();
            m_xAimHelpers.Erase(xIt);
            operator delete(pxHelper);
        }
        return;
    }
    pxBestHelper = NULL;
    fBestHelpDist = LargeFloat;
    Asura_Vector_2 xScreenCentre(Asura_Viewport::CentreX, Asura_Viewport::CentreY);
    Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_Actor> xListItr(Sniper2_ClientEntity_Actor::GetList(), true);
    for (; !xListItr.Done(); xListItr.Next()) {
        pxCurrent = xListItr.GetCurrent();
        // unrec +0x01C9: mov ecx, dword ptr [eax + 4]
        // unrec +0x01CC: mov edx, dword ptr [ecx + 4]
        // unrec +0x01D5: lea ecx, [eax + edx + 4]
        // unrec +0x01D9: call 0xb249d4
        // unrec +0x01E1: cmp eax, dword ptr [ecx + 0x28]
        // unrec +0x01E4: je 0x16fd6aa
        // unrec +0x01EC: mov ecx, dword ptr [eax + 4]
        // unrec +0x01EF: mov edx, dword ptr [ecx + 8]
        // unrec +0x01F8: lea ecx, [eax + edx + 4]
        // unrec +0x01FC: call 0xb040d5
        // unrec +0x0201: movzx ecx, al
        // unrec +0x0204: test ecx, ecx
        // unrec +0x0206: jne 0x16fd6aa
        if (bNeedTag) {
            if (!pxCurrent->HasBeenTagged()) {
                pxHelper = NULL;
                // unrec +0x023A: mov ecx, dword ptr [eax + 4]
                // unrec +0x023D: mov edx, dword ptr [ecx + 4]
                // unrec +0x0246: lea ecx, [eax + edx + 4]
                // unrec +0x024A: call 0xb249d4
                // unrec +0x024F: push eax
                m_xAimHelpers.FindIterator(&xIt);
                if (xIt.IsValid()) {
                    xIt.GetData();
                    pxHelper = xIt.GetData();
                    m_xAimHelpers.Erase(xIt);
                    operator delete(pxHelper);
                    pxHelper = NULL;
                }
            } else {
                Asura_Vector_3 xTargetPos;
                pxCurrent->GetEyesPosition(xTargetPos, false);
                bInclude = false;
                bExclude = true;
                Asura_Vector_3 xScreenTargetPos(xTargetPos);
                if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xScreenTargetPos, true) && xScreenTargetPos.z > 0.0f) {
                    xScreenTargetPos.z = 0.0f;
                    xScreenTargetPos.x = xScreenTargetPos.x - Asura_Viewport::CentreX;
                    xScreenTargetPos.y = xScreenTargetPos.y - Asura_Viewport::CentreY;
                    xScreenTargetPos *= 1.0f / (float)Asura_Viewport::GetHeight();
                    fDistFromReticule = xScreenTargetPos.Magnitude();
                    if (Sniper2_Actor_HUDHandler::s_fHelperIncludeRadius > fDistFromReticule) {
                        bInclude = true;
                    }
                    if (Sniper2_Actor_HUDHandler::s_fHelperExcludeRadius > fDistFromReticule) {
                        bExclude = false;
                    }
                }
                pxHelper = NULL;
                // unrec +0x03F0: mov ecx, dword ptr [eax + 4]
                // unrec +0x03F3: mov edx, dword ptr [ecx + 4]
                // unrec +0x03FC: lea ecx, [eax + edx + 4]
                // unrec +0x0400: call 0xb249d4
                // unrec +0x0405: push eax
                // unrec +0x040F: call 0xb223ff
                // unrec +0x0414: movzx ecx, al
                // unrec +0x0417: test ecx, ecx
                // unrec +0x0419: je 0x16fd9fd
                // unrec +0x0425: mov ecx, dword ptr [eax + 4]
                // unrec +0x0428: mov edx, dword ptr [ecx + 4]
                // unrec +0x0431: lea ecx, [eax + edx + 4]
                // unrec +0x0435: call 0xb249d4
                // unrec +0x043A: push eax
                m_xAimHelpers.FindIterator(&xIt);
                if (xIt.IsValid()) {
                    xIt.GetData();
                    pxHelper = xIt.GetData();
                    if (!bExclude) {
                        Asura_Vector_3 xCamPos(*Asura_Camera::GetPosition());
                        Asura_Vector_3 xDirection(xTargetPos);
                        xDirection -= xCamPos;
                        fRange = xDirection.Normalise();
                        Asura_LOS_InputData xInput(xCamPos, xDirection, m_uOwnerGuid, fRange);
                        pxOutput = Asura_LOS::TestAgainstEnvironment(&xInput);
                        if (fRange > pxOutput->m_fDistanceToIntersection + 0.100000001f) {
                            bExclude = true;
                        }
                    }
                    if (bExclude) {
                        m_xAimHelpers.Erase(xIt);
                        operator delete(pxHelper);
                        pxHelper = NULL;
                    }
                }
                // unrec +0x0578: jmp 0x16fdadb
                if (bInclude) {
                    pxHelper = new Sniper2_Actor_HUDHandler::AimHelperEntity;
                    pxHelper->Zero();
                    pxHelper->m_fActiveFactor = 0.0f;
                    // unrec +0x0602: mov ecx, dword ptr [eax + 4]
                    // unrec +0x0605: mov edx, dword ptr [ecx + 4]
                    // unrec +0x060E: lea ecx, [eax + edx + 4]
                    // unrec +0x0612: call 0xb249d4
                    // unrec +0x061D: mov dword ptr [ecx + 8], eax
                    pxHelper->m_bPrimary = false;
                    // unrec +0x0637: mov edx, dword ptr [ecx + 4]
                    // unrec +0x063A: mov eax, dword ptr [edx + 4]
                    // unrec +0x0643: lea ecx, [ecx + eax + 4]
                    // unrec +0x0647: call 0xb249d4
                    // unrec +0x064C: push eax
                    // unrec +0x0656: call 0xae67c9
                }
                if (pxHelper != NULL) {
                    Asura_Vector_3 xAimPos(xTargetPos);
                    pxWeapon = m_xOwner.GetCurrentWeapon();
                    if (pxWeapon != NULL) {
                        pxWeapon->CalculateAimPoint(xAimPos, pxCurrent->GetSmoothedVelocity());
                    }
                    Asura_Camera::ProjectWorldCoordsToScreenSpace(xAimPos, true);
                    pxHelper->m_xScreenPos.x = xAimPos.x;
                    pxHelper->m_xScreenPos.y = xAimPos.y;
                    fDist = xScreenCentre - *pxHelper.Magnitude();
                    if (fBestHelpDist > fDist) {
                        fBestHelpDist = fDist;
                        pxBestHelper = pxHelper;
                    }
                    pxHelper->m_bPrimary = false;
                    if (1.0f > pxHelper->m_fActiveFactor) {
                        pxHelper->m_fActiveFactor = Asura_Maths::Min<float>(1.0f, Asura_Timers::GetGameTimeSlice() / Sniper2_Actor_HUDHandler::s_fHelperFadeTime + pxHelper->m_fActiveFactor);
                    }
                }
            }
            // unrec +0x07B2: jmp 0x16fd611
            if (pxBestHelper != NULL) {
                pxBestHelper->m_bPrimary = true;
            }
        }
    }
} // pdbx: the closing brace's line entry is line 3167
#endif // WIP
// match: 0x016FE000
// Sniper2_Actor_HUDHandler::EnableNoiseMeterSoundMasking
void Sniper2_Actor_HUDHandler::EnableNoiseMeterSoundMasking(bool bMask)
{
    if (Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_bMaskNoiseMeterSounds = bMask;
        if (bMask) {
            Sniper2_Actor_HUDHandler::s_fNoiseMaskingAnimatorLink = 1.0f;
        } else {
            Sniper2_Actor_HUDHandler::s_fNoiseMaskingAnimatorLink = 0.0f;
        }
        if (bMask) {
            Sniper2_Actor_HUDPromptHandler::AddCodeControlledTutorialPrompt(HP_ID_SOUND_MASKING, 999u);
        }
    }
} // pdbx: the closing brace's line entry is line 3183
#if 0 // WIP // match: 0x016FE0E0
// Sniper2_Actor_HUDHandler::DisplayPetalGraph
void Sniper2_Actor_HUDHandler::DisplayPetalGraph(const unsigned int uHighlightedWeaponHash)
{
    // pdbx: partial lift (1 of 107 instructions unrecognised)
    Sniper2_Inventory_System *pxInventory;
    Sniper2_Inventory_Group *pxGroup;
    const Sniper2_Inventory_Item *pxHighlightedWeapon;
    Asura_GUIMenu_Element_Base *pxSniperImage;
    Asura_GUIMenu_Element_Base *pxPistolImage;
    Asura_GUIMenu_Element_Base *pxSMGImage;
    if (Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        Sniper2_Actor_HUDHandler::s_bDisplayPetalGraph = true;
        Sniper2_Actor_HUDHandler::s_fPetalGraphDisplayTimer = 0.0f;
        pxInventory = Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xOwner.GetInventorySystem();
        if (pxInventory != NULL) {
            pxGroup = pxInventory->GetGroup(0xD0CDC21C);
            if (pxGroup != NULL) {
                pxHighlightedWeapon = pxGroup->GetItem(uHighlightedWeaponHash);
                if (pxHighlightedWeapon != NULL) {
                    pxSniperImage = Sniper2_FrontEnd_InGame::GetGUIMenuElement(WEAPON_SELECTOR_RIFLE_IMAGE, 0u, false, true);
                    pxPistolImage = Sniper2_FrontEnd_InGame::GetGUIMenuElement(WEAPON_SELECTOR_PISTOL_IMAGE, 0u, false, true);
                    pxSMGImage = Sniper2_FrontEnd_InGame::GetGUIMenuElement(WEAPON_SELECTOR_SMG_IMAGE, 0u, false, true);
                    if (pxSniperImage != NULL && pxPistolImage != NULL && pxSMGImage != NULL) {
                        if (pxHighlightedWeapon->GetWeaponType() - 1 <= SNIPER2_WT_MG) {
                            // unrec +0x012C: jmp dword ptr [ecx*4 + 0x16fe2a4]
                            pxSniperImage->SetStateOverride(32u);
                            pxPistolImage->SetStateOverride(2u);
                            pxSMGImage->SetStateOverride(2u);
                            Sniper2_Actor_HUDHandler::DisplayRifleModifier(true);
                            return;
                            pxPistolImage->SetStateOverride(32u);
                            pxSniperImage->SetStateOverride(2u);
                            pxSMGImage->SetStateOverride(2u);
                            Sniper2_Actor_HUDHandler::DisplayWeaponModifier(true);
                            return;
                            pxSMGImage->SetStateOverride(32u);
                            pxSniperImage->SetStateOverride(2u);
                            pxPistolImage->SetStateOverride(2u);
                            Sniper2_Actor_HUDHandler::DisplayWeaponModifier(true);
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 3256
#endif // WIP
// match: 0x016FE3D0
// Sniper2_Actor_HUDHandler::UpdateRewardPopup
void Sniper2_Actor_HUDHandler::UpdateRewardPopup()
{
    // pdbx: partial lift (4 of 15 instructions unrecognised)
    if (m_fRewardPopupTimer > 0.0f) {
        // unrec +0x003B: fxch st(1)
        // unrec +0x003D: fcompi st(1)
        // unrec +0x003F: fstp st(0)
        // unrec +0x0041: jbe 0x16fe424
        m_fRewardPopupTimer = m_fRewardPopupTimer - Asura_Timers::GetFrameTime();
    }
} // pdbx: the closing brace's line entry is line 3267
// match: 0x016FE460
// Sniper2_Actor_HUDHandler::UpdateAIMReticule
void Sniper2_Actor_HUDHandler::UpdateAIMReticule()
{
    // pdbx: partial lift (8 of 207 instructions unrecognised)
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon;
    bool bIsUsing;
    const Sniper2_InventoryWeapon_RangedWeapon *pxRangedWeapon;
    pxWeapon = m_xOwner.GetCurrentWeapon();
    Sniper2_Actor_HUDHandler::s_bShowAimReticule = false;
    Sniper2_Actor_HUDHandler::s_bFadeReticuleOnWeaponUse = false;
    if (m_xOwner.IsMounted()) {
        Sniper2_Actor_HUDHandler::s_bShowAimReticule = true;
    } else {
        // unrec +0x0082: mov eax, dword ptr [edx + 4]
        // unrec +0x0085: mov ecx, dword ptr [eax + 8]
        // unrec +0x008E: lea ecx, [edx + ecx + 4]
        // unrec +0x0092: call 0xb040d5
        // unrec +0x0097: movzx eax, al
        // unrec +0x009A: test eax, eax
        // unrec +0x009C: jne 0x16fe537
        if (m_xOwner.IsInCover(false)) {
            if (m_xOwner.GetMovementSpeed()) {
                if (m_xOwner.GetInputHandler()) {
                    if (!m_xOwner.GetInputHandler()->IsAimingDownSights()) {
                        if (!g_bOnlyDisplayReiculeInADS) {
                            if (pxWeapon != NULL) {
                                bIsUsing = pxWeapon->IsUsing(true);
                                if (pxWeapon->GetWeaponType() > SNIPER2_WT_UNSET) {
                                    if (pxWeapon->GetWeaponType() > SNIPER2_WT_RPG) {
                                    } else {
                                        Sniper2_Actor_HUDHandler::s_bFadeReticuleOnWeaponUse = true;
                                    }
                                }
                                if (pxWeapon->GetWeaponType() == SNIPER2_WT_RIFLE) {
                                    if (m_xOwner.GetInputHandler()) {
                                        if (!m_xOwner.GetInputHandler()->IsScoped()) {
                                            Sniper2_Actor_HUDHandler::s_bShowAimReticule = m_xOwner.GetMovementSpeed() <= SNIPER2_MOVESPEED_SLOW;
                                        }
                                    }
                                } else {
                                    if (pxWeapon->GetWeaponType() == SNIPER2_WT_RPG) {
                                        if (m_xOwner.GetInputHandler()) {
                                            if (m_xOwner.GetInputHandler()->IsAimingDownSights()) {
                                                Sniper2_Actor_HUDHandler::s_bShowAimReticule = true;
                                            }
                                        }
                                    } else {
                                        if (!bIsUsing) {
                                            if (m_xOwner.GetMovementSpeed() == SNIPER2_MOVESPEED_SLOW) {
                                                if (m_xOwner.IsProned()) {
                                                    if (!m_xOwner.GetMovementSpeed()) {
                                                        Sniper2_Actor_HUDHandler::s_bShowAimReticule = true;
                                                    }
                                                    // unrec +0x027A: jmp 0x16fe70b
                                                    if (m_xOwner.IsIncapacitated()) {

                                                        Sniper2_Actor_HUDHandler::s_bShowAimReticule = true;
                                                    }



                                                    pxRangedWeapon = pxWeapon;
                                                    if (pxWeapon != NULL) {
                                                        pxRangedWeapon = pxWeapon;
                                                        if (pxRangedWeapon != NULL) {
                                                            Sniper2_Actor_HUDHandler::s_fReticuleScale = pxRangedWeapon->GetCurrentSpread() / Sniper2_Actor_HUDHandler::s_fMaxCrosshairSpread;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 3350
#if 0 // WIP // match: 0x016FE800
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderGrenadeIndicator
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderGrenadeIndicator(bool bHelp)
{
    // pdbx: partial lift (31 of 431 instructions unrecognised)
    Asura_GUIMenu_Root *pxRootObject;
    Sniper2_ClientEntity_Actor *pxOwner;
    Asura_GUIMenu_Element_Image *pxGrenIndicator;
    float fHalfViewportWidth;
    Asura_Vector_3 xPlayerPosition;
    float fHalfViewportHeight;
    const Asura_GUIMenu_Root *pxRoot;
    const Sniper2_ClientProjectile_GenericProjectile *pxProjectile;
    const Sniper2_GenericProjectileData *pxProjectileData;
    Asura_Bounding_Box xPhysicsBox;
    const float fProjectileMinDamageRadius;
    Asura_Vector_3 xProjectilePosition;
    const float fDistance;
    const float fProjectileMaxDamageRadius;
    const float fAlpha;
    float fRotation;
    if (!bHelp && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(GRENADE_INDICATOR, 7u, false, true);
        if (pxRootObject != NULL) {
            if (pxRootObject->GetType() == 1001) {
                pxGrenIndicator = pxRootObject;
                pxOwner = Sniper2_ClientEntity_Actor::FindEntity(Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_uOwnerGuid);
                if (pxOwner != NULL) {
                    // unrec +0x0091: mov ecx, dword ptr [eax + 4]
                    // unrec +0x0094: mov edx, dword ptr [ecx + 8]
                    // unrec +0x009A: mov ecx, dword ptr [eax + 4]
                    // unrec +0x009D: mov eax, dword ptr [ecx + 8]
                    // unrec +0x00A3: lea ecx, [ecx + eax + 4]
                    // unrec +0x00AA: mov edx, dword ptr [eax + edx + 4]
                    // unrec +0x00B0: mov eax, dword ptr [edx + 4]
                    // unrec +0x00B3: call eax
                    // unrec +0x00BC: push eax
                    // unrec +0x00C0: call 0xb0a4b2
                    Asura_Bounding_Rectangle xRenderBounds;
                    pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(GRENADE_INDICATOR_GROUP, 7u, false, true);
                    if (pxRoot != NULL) {
                        xRenderBounds.MinX = pxRoot->GetScaledWorldBounds().MinX;
                        xRenderBounds.MinY = pxRoot->GetScaledWorldBounds().MinY;
                        xRenderBounds.MaxX = pxRoot->GetScaledWorldBounds().MaxX;
                        xRenderBounds.MaxY = pxRoot->GetScaledWorldBounds().MaxY;
                        pxRoot->GetScaledWorldBounds();
                    }
                    fHalfViewportWidth = xRenderBounds.GetWidth() * 0.5f;
                    fHalfViewportHeight = xRenderBounds.GetHeight() * 0.5f;
                    Asura_Hashed_List_It<Sniper2_ClientProjectile_GenericProjectile> xProjIt(Sniper2_ClientProjectile_GenericProjectile::GetList(), true);
                    while (!xProjIt.Done()) {
                        pxProjectile = xProjIt.GetCurrent();
                        xProjIt.Next();
                        if (pxProjectile->IsLaunched()) {
                            pxProjectileData = pxProjectile->GetProjectileData();
                            if (pxProjectileData != NULL) {
                                if (pxProjectileData->GetProjectileHash() != 0x64ADE63) {
                                    if (pxProjectileData->GetProjectileHash() == 0xC7E71F2B) {
                                        // unrec +0x01E5: mov edx, dword ptr [ecx + 4]
                                        // unrec +0x01E8: mov eax, dword ptr [edx + 8]
                                        // unrec +0x01F1: mov edx, dword ptr [ecx + 4]
                                        // unrec +0x01F4: mov ecx, dword ptr [edx + 8]
                                        // unrec +0x01FD: lea ecx, [edx + ecx + 4]
                                        // unrec +0x0207: mov eax, dword ptr [edx + eax + 4]
                                        // unrec +0x020B: mov edx, dword ptr [eax + 0x34]
                                        // unrec +0x020E: call edx
                                        if (!Asura_Camera::IsAABBInFrustum(xPhysicsBox)) {
                                            // unrec +0x0237: mov ecx, dword ptr [eax + 4]
                                            // unrec +0x023A: mov edx, dword ptr [ecx + 8]
                                            // unrec +0x0243: mov ecx, dword ptr [eax + 4]
                                            // unrec +0x0246: mov eax, dword ptr [ecx + 8]
                                            // unrec +0x024F: lea ecx, [ecx + eax + 4]
                                            // unrec +0x0259: mov edx, dword ptr [eax + edx + 4]
                                            // unrec +0x025F: mov eax, dword ptr [edx + 4]
                                            // unrec +0x0262: call eax
                                            // unrec +0x026B: push eax
                                            // unrec +0x0272: call 0xb0a4b2
                                            fProjectileMinDamageRadius = pxProjectileData->GetRadialFarRange();
                                            fProjectileMaxDamageRadius = pxProjectileData->GetRadialNearRange();
                                            fDistance = xPlayerPosition - xProjectilePosition.Magnitude();
                                            if (fProjectileMinDamageRadius >= fDistance) {
                                                Asura_RGBA xColourWithAlphaChange(pxRootObject->GetColour());
                                                fAlpha = Asura_Maths::ClampToRange<float>(1.0f - (fDistance - fProjectileMaxDamageRadius) / (fProjectileMinDamageRadius - fProjectileMaxDamageRadius), 0.0f, 1.0f);
                                                xColourWithAlphaChange.m_fA = fAlpha;
                                                pxGrenIndicator->SetColour(xColourWithAlphaChange);
                                                Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xProjectilePosition);
                                                Asura_Vector_2 xScreenCentre = xRenderBounds.GetTopLeft() + xRenderBounds.GetDimension() * 0.5f;
                                                xProjectilePosition.x = xProjectilePosition.x - xScreenCentre.x;
                                                xProjectilePosition.y = xProjectilePosition.y - xScreenCentre.y;
                                                fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(0.0f, -1.0f), Asura_Vector_2(xProjectilePosition.x, xProjectilePosition.y));
                                                Sniper2_Maths::ProjectToScreenEdge(xProjectilePosition, fRotation);
                                                xProjectilePosition.x = Asura_Maths::ClampToRange<float>(xProjectilePosition, pxGrenIndicator->GetScaledWorldBounds().GetHeight() * 0.5f + -fHalfViewportWidth, fHalfViewportWidth - pxGrenIndicator->GetScaledWorldBounds().GetHeight() * 0.5f);
                                                // unrec +0x0567: call 0xb0ba74
                                                // unrec +0x056F: fstp dword ptr [ebp - 0xd0]
                                                fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(-(xScreenCentre.x * 0.5f), -1.0f), Asura_Vector_2(xProjectilePosition.x, xProjectilePosition.y));
                                                pxGrenIndicator->SetRotation(-fRotation);
                                                xProjectilePosition.x = xProjectilePosition.x + xScreenCentre.x;
                                                xProjectilePosition.y = xProjectilePosition.y + xScreenCentre.y;
                                                xProjectilePosition.x = xProjectilePosition.x - pxGrenIndicator->GetScaledWorldBounds().GetWidth() * 0.5f;
                                                xProjectilePosition.y = xProjectilePosition.y - pxGrenIndicator->GetScaledWorldBounds().GetHeight() * 0.5f;
                                                pxGrenIndicator->Reposition(xProjectilePosition.x, xProjectilePosition.y);
                                                pxGrenIndicator->Render(0u, pxGrenIndicator->GetScaledWorldBounds());
                                            }
                                        }
                                    }
                                    // unrec +0x06CF: jmp 0x16fe948
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 3445
#endif // WIP
#if 0 // WIP // match: 0x016FF260
// Sniper2_Actor_HUDHandler::UpdateGrenadeIndicator
void Sniper2_Actor_HUDHandler::UpdateGrenadeIndicator()
{
    // pdbx: partial lift (8 of 64 instructions unrecognised)
    const Sniper2_Inventory_Item *pxItem;
    const Sniper2_InventoryItem_Projectile *pxProjectile;
    const Sniper2_InventoryItem_Trap *pxTrap;
    pxItem = m_xOwner.GetCurrentItem();
    if (pxItem != NULL) {
        if (pxItem->GetItemType() == SNIPER2_INVENTORYITEMTYPE_PROJECTILE) {
            if (pxItem->IsUsing(true)) {
                if (!m_xOwner.IsEmergingFromCover()) {
                    pxProjectile = pxItem;
                    // unrec +0x0075: push ecx
                    // unrec +0x0076: fstp dword ptr [esp]
                    // unrec +0x0079: call 0x16f8ca0
                    // unrec +0x0081: mov dword ptr [0x1e67bc0], eax
                    Sniper2_Actor_HUDHandler::s_bShowExplosiveTimer = false;
                    return;
                }
            }
        }
    }
    if (pxItem != NULL) {
        if (pxItem->GetItemType() == SNIPER2_INVENTORYITEMTYPE_TRAP) {
            if (pxItem->IsUsing(true)) {
                pxTrap = pxItem;
                // unrec +0x00D2: push ecx
                // unrec +0x00D3: fstp dword ptr [esp]
                // unrec +0x00D6: call 0x16ff3c0
                // unrec +0x00DE: mov dword ptr [0x1e67bc0], eax
                Sniper2_Actor_HUDHandler::s_bShowExplosiveTimer = false;
                return;
            }
        }
    }
    Sniper2_Actor_HUDHandler::s_bShowExplosiveTimer = false;
    Sniper2_Actor_HUDHandler::s_uShowGrenadeIndicator = 0u;
} // pdbx: the closing brace's line entry is line 3468
#endif // WIP
// match: 0x016FF460
// Sniper2_Actor_HUDHandler::RegisterHit
void Sniper2_Actor_HUDHandler::RegisterHit(const unsigned int xAttacker)
{
    Sniper2_ClientEntity_Actor *pxPlayer;
    Sniper2_ClientEntity_Actor *pxShooterActor;
    unsigned int u;
    Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator xNewIndicator;
    pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
    if (pxPlayer != NULL) {
        if (xAttacker != m_uOwnerGuid) {
            u = 0u;
            for (; u < m_xHitIndicators.GetSize(); u = u + 1) {
                if (xAttacker == m_xHitIndicators[u].m_xAttacker) {
                    m_xHitIndicators[u].m_fHitIndicatorLifeTimer = m_fHitScopeIndicatorLifeSpan;
                    m_xHitIndicators[u];
                    return;
                }
            }
            pxShooterActor = Sniper2_ClientEntity_Actor::FindEntity(xAttacker);
            if (pxShooterActor != NULL) {
                if (!m_xHitIndicators.IsFull()) {
                    xNewIndicator.m_xAttacker = xAttacker;
                    xNewIndicator.m_fHitIndicatorLifeTimer = m_fHitScopeIndicatorLifeSpan;
                    xNewIndicator.m_fDamageAngle = CalculateHitAngle(xAttacker, m_uOwnerGuid);
                    m_xHitIndicators.PushBack(xNewIndicator);
                    Sniper2_Actor_HUDHandler::s_bHitScopeIndicatorActive = true;
                }
            }
        }
        Sniper2_Actor_HUDHandler::s_bHitIndicatorActive = true;
    }
} // pdbx: the closing brace's line entry is line 3507
// match: 0x016FF630
// Sniper2_Actor_HUDHandler::RegisterNearMiss
void Sniper2_Actor_HUDHandler::RegisterNearMiss(const Asura_Vector_3 &xPos)
{
    if (Sniper2_Actor_HUDHandler::s_fRemainingHealth == 1.0f && !Sniper2_Actor_HUDHandler::s_bHitIndicatorActive && !Sniper2_Actor_HUDHandler::s_bHitScopeIndicatorActive) {
        Sniper2_Actor_HUDHandler::s_bNearMissIndicatorActive = true;
        m_fNearMissIndicatorLifeTimer = m_fNearMissIndicatorLifeSpan;
    }
} // pdbx: the closing brace's line entry is line 3517
#if 0 // WIP // match: 0x016FF6C0
// Sniper2_Actor_HUDHandler::UpdateIncapacitationAndResuscitation
void Sniper2_Actor_HUDHandler::UpdateIncapacitationAndResuscitation()
{
    // pdbx: partial lift (12 of 256 instructions unrecognised)
    bool bBuddyIsIncap;
    const bool bIncap;
    const bool bDead;
    bool bBuddyIsDead;
    Sniper2_ClientEntity_PlayerInfo *pxPlayer;
    Sniper2_ClientEntity_Actor *pxBuddyActor;
    bool bBuddyIsBeingResuscitated;
    const bool bBeingResuscitated;
    const Asura_Sound_Event *pxEventDown;
    const Asura_Sound_Event *pxEventDownLoop;
    const Asura_Sound_Event *pxEvent;
    const Sniper2_ClientEntity_Actor &xDownActor;
    float fResuscitationPercentage;
    float fResuscitationTimer;
    float fResuscitationTime;
    bBeingResuscitated = m_xOwner.IsBeingResuscitated();
    // unrec +0x0043: mov eax, dword ptr [edx + 4]
    // unrec +0x0046: mov ecx, dword ptr [eax + 8]
    // unrec +0x004F: lea ecx, [edx + ecx + 4]
    // unrec +0x0053: call 0xb040d5
    // unrec +0x0058: mov byte ptr [ebp - 0x1d], al
    bIncap = m_xOwner.IsIncapacitated();
    bBuddyIsIncap = false;
    bBuddyIsBeingResuscitated = false;
    bBuddyIsDead = false;
    pxBuddyActor = NULL;
    pxPlayer = Sniper2_ClientEntity_PlayerInfo::FindEntity(Sniper2_Game_Core::FindOtherPlayerGuid());
    if (pxPlayer != NULL) {
        pxBuddyActor = Sniper2_ClientEntity_Actor::FindEntity(pxPlayer->GetPuppetGuid());
        if (pxBuddyActor != NULL) {
            // unrec +0x00C6: mov ecx, dword ptr [eax + 4]
            // unrec +0x00C9: mov edx, dword ptr [ecx + 8]
            // unrec +0x00CF: lea ecx, [eax + edx + 4]
            // unrec +0x00D3: call 0xb040d5
            // unrec +0x00D8: movzx ecx, al
            // unrec +0x00DB: test ecx, ecx
            // unrec +0x00DD: je 0x16ff7a3
            bBuddyIsDead = true;
            if (pxBuddyActor->IsIncapacitated()) {
                bBuddyIsIncap = true;
            }
            if (pxBuddyActor->IsBeingResuscitated()) {
                bBuddyIsBeingResuscitated = true;
            }
        }
    }
    if (bBuddyIsIncap && !Sniper2_Actor_HUDHandler::s_bPlayedDownSound) {
        pxEventDown = Asura_Sound_Event_Storage::FindEvent(Sniper2_Actor_HUDHandler::s_uSoundType_BuddyDown);
        if (pxEventDown != NULL) {
            Asura_Sound_Event_System::PlayEvent(pxEventDown, NULL, NULL, 1.0f, 999u, 1.0f);
        }
        if (Sniper2_Actor_HUDHandler::s_iBuddyDownLoopSoundHandle == -1) {
            pxEventDownLoop = Asura_Sound_Event_Storage::FindEvent(Sniper2_Actor_HUDHandler::s_uSoundType_BuddyDownLoop);
            if (pxEventDownLoop != NULL) {
                Asura_Sound_Event_System::PlayEvent(pxEventDownLoop, &Sniper2_Actor_HUDHandler::s_iBuddyDownLoopSoundHandle, NULL, 1.0f, 999u, 1.0f);
            }
        }
        Sniper2_Actor_HUDHandler::s_bPlayedDownSound = true;
        Sniper2_Actor_HUDHandler::s_bPlayedRevivedSound = false;
    }
    if (Sniper2_Actor_HUDHandler::s_bPlayedDownSound && !bBuddyIsIncap && !Sniper2_Actor_HUDHandler::s_bPlayedRevivedSound) {
        pxEvent = Asura_Sound_Event_Storage::FindEvent(Sniper2_Actor_HUDHandler::s_uSoundType_BuddyRevived);
        if (pxEvent != NULL) {
            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
        }
        if (Sniper2_Actor_HUDHandler::s_iBuddyDownLoopSoundHandle != -1) {
            Asura_Sound_Event_System::Stop(Sniper2_Actor_HUDHandler::s_iBuddyDownLoopSoundHandle, -1.0f, true);
        }
        Sniper2_Actor_HUDHandler::s_bPlayedRevivedSound = true;
        Sniper2_Actor_HUDHandler::s_bPlayedDownSound = false;
    }
    if (bBuddyIsDead && Sniper2_Actor_HUDHandler::s_iBuddyDownLoopSoundHandle != -1) {
        Asura_Sound_Event_System::Stop(Sniper2_Actor_HUDHandler::s_iBuddyDownLoopSoundHandle, -1.0f, true);
    }
    if (!bDead) {
        if (bBuddyIsDead) {
            Sniper2_Actor_HUDHandler::s_bDisplayBleedoutTimer = false;
            Sniper2_Actor_HUDHandler::s_bDisplayResuscitationProgress = false;
            return;
        }
        if (!bBeingResuscitated) {
            if (bBuddyIsBeingResuscitated) {
                Sniper2_Actor_HUDHandler::s_bDisplayBleedoutTimer = false;
                Sniper2_Actor_HUDHandler::s_bDisplayResuscitationProgress = true;
                if (bBuddyIsBeingResuscitated) {
                } else {
                }
                xDownActor = m_xOwner;
                fResuscitationTimer = xDownActor.GetResuscitationTimer();
                if (0.0f > fResuscitationTimer) {
                    fResuscitationTimer = 0.0f;
                }
                fResuscitationTime = xDownActor.GetResuscitationTime();
                fResuscitationPercentage = fResuscitationTimer / fResuscitationTime;
                Sniper2_Actor_HUDHandler::s_fResuscitationProgress = 1.0f - fResuscitationPercentage;
                return;
            }
            if (bIncap) {
                if (bBuddyIsIncap) {
                    if (!bIncap && bBuddyIsIncap) {
                        Sniper2_Actor_HUDHandler::s_bDisplayBleedoutTimer = true;
                        Sniper2_Actor_HUDHandler::s_bDisplayResuscitationProgress = false;
                        if (bBuddyIsIncap) {
                        } else {
                        }
                        xDownActor = m_xOwner;
                        Sniper2_Actor_HUDHandler::s_fIncapacitatedTime = xDownActor.GetIncapacitatedTimer();
                        return;
                    }
                    Sniper2_Actor_HUDHandler::s_bDisplayBleedoutTimer = false;
                    Sniper2_Actor_HUDHandler::s_bDisplayResuscitationProgress = false;
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 3639
#endif // WIP
#if 0 // WIP // match: 0x016FFC90
// Sniper2_Actor_HUDHandler::UpdateHitIndicator
void Sniper2_Actor_HUDHandler::UpdateHitIndicator()
{
    Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator &xIndicator;
    if (Sniper2_Actor_HUDHandler::s_bHitScopeIndicatorActive && Sniper2_Actor_HUDHandler::s_pxHUDHandler != NULL) {
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> > xIter = Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xHitIndicators.BeginIteration();
        while (!xIter.IsDone()) {
            xIndicator = xIter.GetData();
            if (xIndicator.m_fHitIndicatorLifeTimer > 0.0f) {
                xIndicator.m_fHitIndicatorLifeTimer = xIndicator.m_fHitIndicatorLifeTimer - Asura_Timers::GetGameTimeSlice();
                xIndicator.m_fDamageAngle = Sniper2_Actor_HUDHandler::s_pxHUDHandler->CalculateHitAngle(xIndicator.m_xAttacker, Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_uOwnerGuid);
                xIter.Next();
            } else {
                Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xHitIndicators.Erase(xIter);
            }
        }
        if (!Sniper2_Actor_HUDHandler::s_pxHUDHandler->m_xHitIndicators.GetSize()) {
            Sniper2_Actor_HUDHandler::s_bHitScopeIndicatorActive = false;
        }
    }
} // pdbx: the closing brace's line entry is line 3667
#endif // WIP
// match: 0x016FFE10
// Sniper2_Actor_HUDHandler::CalculateHitAngle
float Sniper2_Actor_HUDHandler::CalculateHitAngle(unsigned int uAttackerGuid, unsigned int uAttackedGuid)
{
    // pdbx: partial lift (29 of 136 instructions unrecognised)
    float fAngle;
    Sniper2_ClientEntity_Actor *pxMe;
    Sniper2_ClientEntity_Actor *pxShooterActor;
    Asura_Vector_3 xDirection;
    fAngle = 0.0f;
    if (uAttackerGuid != 999u && uAttackedGuid != 999u) {
        pxShooterActor = Sniper2_ClientEntity_Actor::FindEntity(uAttackerGuid);
        pxMe = Sniper2_ClientEntity_Actor::FindEntity(uAttackedGuid);
        if (pxShooterActor != NULL && pxMe != NULL) {
            Asura_Matrix_3x3 xOri;
            Asura_AVector3 xTemp;
            pxMe->GetAimDirection(xTemp);
            // unrec +0x00C0: push ecx
            // unrec +0x00C1: fstp dword ptr [esp]
            // unrec +0x00CC: push ecx
            // unrec +0x00CD: fstp dword ptr [esp]
            // unrec +0x00D8: push ecx
            // unrec +0x00D9: fstp dword ptr [esp]
            // unrec +0x00E2: call 0xae7bb5
            Asura_Maths::OrientationFromDirection(xOri, xDirection);
            // unrec +0x00FD: mov ecx, dword ptr [eax + 4]
            // unrec +0x0100: mov edx, dword ptr [ecx + 8]
            // unrec +0x0106: mov ecx, dword ptr [eax + 4]
            // unrec +0x0109: mov eax, dword ptr [ecx + 8]
            // unrec +0x010F: lea ecx, [ecx + eax + 4]
            // unrec +0x0116: mov edx, dword ptr [eax + edx + 4]
            // unrec +0x011C: mov eax, dword ptr [edx + 4]
            // unrec +0x011F: call eax
            // unrec +0x0128: push eax
            // unrec +0x0133: mov eax, dword ptr [edx + 4]
            // unrec +0x0136: mov ecx, dword ptr [eax + 8]
            // unrec +0x013C: mov eax, dword ptr [edx + 4]
            // unrec +0x013F: mov edx, dword ptr [eax + 8]
            // unrec +0x0145: lea edx, [eax + edx + 4]
            // unrec +0x014C: mov eax, dword ptr [eax + ecx + 4]
            // unrec +0x0152: mov ecx, edx
            // unrec +0x0154: mov edx, dword ptr [eax + 4]
            // unrec +0x0157: call edx
            // unrec +0x0160: mov ecx, eax
            // unrec +0x0162: call 0xb18f08
            // unrec +0x0167: push eax
            // unrec +0x0171: call 0xae681e
            m_xHitDirection.y = 0.0f;
            m_xHitDirection = xOri.ApplyTranspose(m_xHitDirection);
        }
        Asura_Vector_2 xHitDir(-m_xHitDirection.z, m_xHitDirection.x);
        fAngle = Asura_Maths::ArcTangent(xHitDir.x, xHitDir.y);
    }
    return fAngle;
} // pdbx: the closing brace's line entry is line 3697
// match: 0x01700150
// Sniper2_Actor_HUDHandler::UpdateNearMissIndicator
void Sniper2_Actor_HUDHandler::UpdateNearMissIndicator()
{
    if (Sniper2_Actor_HUDHandler::s_bNearMissIndicatorActive) {
        m_fNearMissIndicatorLifeTimer = m_fNearMissIndicatorLifeTimer - Asura_Timers::GetGameTimeSlice();
        if (0.0f > m_fNearMissIndicatorLifeTimer) {
            m_fNearMissIndicatorLifeTimer = 0.0f;
            Sniper2_Actor_HUDHandler::s_bNearMissIndicatorActive = false;
        }
    }
} // pdbx: the closing brace's line entry is line 3712
#if 0 // WIP // match: 0x01700200
// Sniper2_Actor_HUDHandler::ProcessAndDisplayWaveDescription
void Sniper2_Actor_HUDHandler::ProcessAndDisplayWaveDescription(const Sniper2_Message_Incoming_Wave_Description &xMsgData)
{
    unsigned int uDescriptionCount;
    Enemy_Description *pxDescriptionList;
    unsigned int u;
    uDescriptionCount = xMsgData.GetDescriptionsCount();
    pxDescriptionList = new Enemy_Description[uDescriptionCount];
    u = 0u;
    for (; u < uDescriptionCount; u = u + 1) {
        u * 12 + pxDescriptionList->operator=(*xMsgData.GetDescriptionByIndex(u));
    }
    m_uDescriptionsCount = uDescriptionCount;
    operator delete[](m_pxWaveDescription);
    m_pxWaveDescription = pxDescriptionList;
    Sniper2_Actor_HUDHandler::s_bDisplayWaveDescription = true;
    Sniper2_Actor_HUDHandler::s_fWaveDescriptionDisplayTimer = 0.0f;
    Sniper2_Actor_HUDHandler::s_bDisplayRemainingEnemies = false;
    Sniper2_Multiplayer_Game::ResetRemainingEnemies();
    Sniper2_Multiplayer_Game::SetRemainingEnemies(xMsgData.GetWaveCount());
    Sniper2_Actor_Tagging_System::AllowTaggingOfAllHostiles();
} // pdbx: the closing brace's line entry is line 3735
#endif // WIP
// match: 0x01700540
// Sniper2_Actor_HUDHandler::DisplayRoundStats
void Sniper2_Actor_HUDHandler::DisplayRoundStats()
{
    Sniper2_Actor_HUDHandler::s_bDisplayRoundStats = true;
    if (Sniper2_Game_Core::GetPlayer()) {
        if (Sniper2_Game_Core::GetPlayer()->GetTaggingSystem()) {
            Sniper2_Game_Core::GetPlayer()->GetTaggingSystem()->RemoveAllTags();
        }
    }
} // pdbx: the closing brace's line entry is line 3745
// match: 0x017005D0
// Sniper2_Actor_HUDHandler::SetRifleZoomToggled
void Sniper2_Actor_HUDHandler::SetRifleZoomToggled(bool bToggled)
{
    Sniper2_Actor_HUDHandler::s_bRifleZoomToggled = bToggled;
    if (bToggled) {
        Sniper2_HUD_Scope::BeginZoomClickFSFX();
    }
} // pdbx: the closing brace's line entry is line 3754
// match: 0x01700680
// Sniper2_Actor_HUDHandler::FindObjectiveByIndex
Asura_ClientEntity_Objective *Sniper2_Actor_HUDHandler::FindObjectiveByIndex(unsigned int uIndex) const
{
    const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *pxSniper2Objective;
    pxSniper2Objective = Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection.FindRenderedObjective(uIndex);
    if (pxSniper2Objective != NULL) {
        return Asura_ClientEntity_Objective::FindEntity(pxSniper2Objective->m_uAsuraObjective);
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 3767
#if 0 // WIP // match: 0x01700700
// Sniper2_Actor_HUDHandler::UpdateFSFX
void Sniper2_Actor_HUDHandler::UpdateFSFX()
{
    // pdbx: partial lift (13 of 158 instructions unrecognised)
    float fStandardCamFSFXIntensity;
    bool bIsScoped;
    bool bIsInBinoculars;
    const Asura_Blueprint *pxBlueprint;
    float fHealth;
    const float fStrength;
    fStandardCamFSFXIntensity = 0.0f;
    if (!Sniper2_Game_Core::IsBulletCamActive()) {
        if (!Asura_Render::GetCutsceneHasCameraControl()) {
            if (m_xOwner.GetInputHandler()) {
                if (m_xOwner.GetInputHandler()->IsScoped()) {
                    bIsScoped = Sniper2_FrontEnd_InGame::IsScopeMenuOpen(false);
                    if (!bIsScoped) {
                        if (m_xOwner.GetInputHandler()) {
                            if (m_xOwner.IsLookingThroughBins()) {
                                bIsInBinoculars = Sniper2_FrontEnd_InGame::IsBinocularsMenuOpen(false);
                                if (!bIsScoped && !bIsInBinoculars) {
                                    fStandardCamFSFXIntensity = 1.0f;
                                }
                                if (Sniper2_Actor_HUDHandler::s_bDisplayFSFXForHealth) {
                                    // unrec +0x0153: mov eax, dword ptr [edx + 4]
                                    // unrec +0x0156: mov ecx, dword ptr [eax + 8]
                                    // unrec +0x015F: mov eax, dword ptr [edx + 4]
                                    // unrec +0x0162: mov edx, dword ptr [eax + 8]
                                    // unrec +0x016B: lea edx, [eax + edx + 4]
                                    // unrec +0x0175: mov eax, dword ptr [eax + ecx + 4]
                                    // unrec +0x017B: mov ecx, edx
                                    // unrec +0x017D: mov edx, dword ptr [eax + 0x40]
                                    // unrec +0x0180: call edx
                                    // unrec +0x018F: fstp dword ptr [ebp - 0x11c]
                                    // unrec +0x0195: call 0xb21c20
                                    // unrec +0x019A: fdivr dword ptr [ebp - 0x11c]
                                    // unrec +0x01A0: fstp dword ptr [ebp - 0x38]
                                    pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, 0x94FD5E8F);
                                    if (pxBlueprint != NULL) {
                                        if (m_fHealthParametric >= fHealth) {
                                            fStrength = Asura_Maths::Lerp(m_fHealth1FSFXMinStrength, m_fHealth1FSFXMaxStrength, 1.0f - fHealth / m_fHealthParametric);
                                            Sniper2_Core::SetFSFXValue(*pxBlueprint, 0xE0FE9758, fStrength, 0.0f);
                                        } else {
                                            Sniper2_Core::ResetFSFXValue(*pxBlueprint, 0xE0FE9758);
                                        }
                                    }
                                }
                                Sniper2_Core::SetFSFXValue(g_uStandardCamFSFX, fStandardCamFSFXIntensity, 0.0f);
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 3806
#endif // WIP
// data: 0x01E67D1C
Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList; // dynamic initializer 0x018F23E0
// match: 0x01700A20
// Sniper2_Collection_RenderedObjectives::Reserve
void Sniper2_Collection_RenderedObjectives::Reserve(unsigned int uCapacity)
{
    Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.Release();
    Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.Reserve(uCapacity);
} // pdbx: the closing brace's line entry is line 3816
// match: 0x01700A90
// Sniper2_Collection_RenderedObjectives::Release
void Sniper2_Collection_RenderedObjectives::Release()
{
    Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.Release();
    m_fCurrentOffset = 0.0f;
} // pdbx: the closing brace's line entry is line 3822
// match: 0x01700B00
// Sniper2_Collection_RenderedObjectives::Clear
void Sniper2_Collection_RenderedObjectives::Clear()
{
    Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.Clear();
    m_fCurrentOffset = 0.0f;
} // pdbx: the closing brace's line entry is line 3828
#if 0 // WIP // match: 0x01700B70
// Sniper2_Collection_RenderedObjectives::UpdateRenderedObjective
void Sniper2_Collection_RenderedObjectives::UpdateRenderedObjective()
{
    // pdbx: partial lift (1 of 76 instructions unrecognised)
    unsigned int u;
    Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &pxSniper2_Objective;
    const Asura_ClientEntity_Objective *pxEngineObjective;
    if (Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetSize() > 0) {
        if (!Sniper2_FrontEnd_InGame::IsHUDOpen(false)) {
            if (!Sniper2_FrontEnd_InGame::IsScopeMenuOpen(false)) {
                if (Sniper2_FrontEnd_InGame::IsBinocularsMenuOpen(false)) {
                    u = 0u;
                    for (; u < Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetSize(); u = u + 1) {
                        pxSniper2_Objective = Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList[u];
                        if (!pxSniper2_Objective.m_bRemoved) {
                            pxEngineObjective = Asura_ClientEntity_Objective::FindEntity(pxSniper2_Objective.m_uAsuraObjective);
                            if (pxSniper2_Objective.m_fDisplay_LifeSpan < Sniper2_Actor_HUDHandler::GetObjectivesDisplayTimer()) {
                                if (pxEngineObjective != NULL) {
                                    if (!pxEngineObjective->IsPending()) {
                                        if (pxEngineObjective == NULL) {
                                            pxSniper2_Objective.m_bRemoved = true;
                                            m_fCurrentOffset = m_fCurrentOffset - 1.0f;
                                        } else {
                                            pxSniper2_Objective.m_fDisplay_LifeSpan = Asura_Timers::GetGameTimeSlice() + pxSniper2_Objective.m_fDisplay_LifeSpan;
                                        }
                                        return;
                                        // unrec +0x011C: jmp 0x1700be5
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 3861
#endif // WIP
#if 0 // WIP // match: 0x01700D40
// Sniper2_Collection_RenderedObjectives::AddRenderedObjective
void Sniper2_Collection_RenderedObjectives::AddRenderedObjective(const Asura_ClientEntity_Objective *pxObjective, int (__cdecl *pfnComparison)(const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &, const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &), bool bNewObjective, bool bUpdated)
{
    // pdbx: partial lift (5 of 152 instructions unrecognised)
    unsigned int uIndex;
    Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &xObjective;
    static unsigned char ucIgnore;
    Sniper2_Actor_HUDHandler::SetObjectiveInfoDisplayConditions(true);
    Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective xNewObjective;
    // unrec +0x0038: mov ecx, dword ptr [eax + 4]
    // unrec +0x003B: mov edx, dword ptr [ecx + 4]
    // unrec +0x0041: lea ecx, [eax + edx + 4]
    // unrec +0x0045: call 0xb249d4
    // unrec +0x004A: mov dword ptr [ebp - 0x28], eax
    xNewObjective.m_uObjectiveNumber = pxObjective->GetObjectiveNumber();
    xNewObjective.m_uState = pxObjective->GetState();
    xNewObjective.m_uCurrentValue = pxObjective->GetCurrentValue();
    if (pxObjective->GetIsPermanentDisplay()) {
        xNewObjective.m_fDisplay_LifeSpan = -1.0f;
    } else {
        xNewObjective.m_fDisplay_LifeSpan = 0.0f;
    }
    xNewObjective.m_bIsUpdatingTimer = pxObjective->IsUpdatingTimer();
    xNewObjective.m_bNewObjective = bNewObjective;
    xNewObjective.m_bObjectiveUpdated = bUpdated;
    xNewObjective.m_bRemoved = false;
    if (pfnComparison != NULL) {
        if (Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetSize() > 0) {
            uIndex = 0u;
            for (; uIndex < Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetSize(); uIndex = uIndex + 1) {
                xObjective = Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList[uIndex];
                if (pfnComparison(xNewObjective, xObjective) < 0) {
                    Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.InsertIndex(uIndex, xNewObjective);
                    if (pxObjective->HasBreadcrumbs()) {
                        Sniper2_Collection_RenderedObjectives::s_uCurrentBreadcrumb = pxObjective->GetCurrentVolumeMarker();
                    }
                    return;
                } else {
                    if (!pfnComparison(xNewObjective, xObjective)) {
                        if (xObjective == xNewObjective) {
                            return;
                        }
                    }
                }
            }
            if (Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetSize() < Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetCapacity()) {
                Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.PushBack(xNewObjective);
            } else {
                ASURA_ASSERT(0, "Not enough room in the list for a new objective");
            }
        } else {
            Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.PushFront(xNewObjective);
        }
        if (pxObjective->HasBreadcrumbs()) {
            Sniper2_Collection_RenderedObjectives::s_uCurrentBreadcrumb = pxObjective->GetCurrentVolumeMarker();
        }
    }
} // pdbx: the closing brace's line entry is line 3943
#endif // WIP
#if 0 // WIP // match: 0x01701150
// Sniper2_Collection_RenderedObjectives::FindRenderedObjective
Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *Sniper2_Collection_RenderedObjectives::FindRenderedObjective(int iIndex) const
{
    // pdbx: partial lift (1 of 43 instructions unrecognised)
    static unsigned char ucIgnore;
    const bool bSetupOK;
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter) {
        if (iIndex >= Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetSize()) {
            bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\sniper2_actor_hudhandler.cpp", 3947 + 2, "static_cast< u_int >( iIndex ) < s_xObjectivesRenderList.GetSize()", &ucIgnore);
            if (bSetupOK) {
                if (Asura_AssertfFired("Index %i is greater than the number of objectives %u", iIndex, Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetSize())) {
                    // unrec +0x0097: int3
                }
            }
        }
    }
    if (iIndex < Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetCapacity()) {
        return &Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList[iIndex];
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 3957
#endif // WIP
#if 0 // WIP // match: 0x01701260
// Sniper2_Collection_RenderedObjectives::FindRenderedObjective
Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *Sniper2_Collection_RenderedObjectives::FindRenderedObjective(unsigned int uGuid) const
{
    Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &xSniper2_Objective;
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> > xIter = Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.BeginIteration();
    while (!xIter.IsDone()) {
        xSniper2_Objective = xIter.GetData();
        xIter.Next();
        if (xSniper2_Objective.m_uAsuraObjective == uGuid) {
            return &xSniper2_Objective;
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 3975
#endif // WIP
#if 0 // WIP // match: 0x01701340
// Sniper2_Collection_RenderedObjectives::FindAndEraseRenderedObjective
bool Sniper2_Collection_RenderedObjectives::FindAndEraseRenderedObjective(const unsigned int uGuid)
{
    Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &xSniper2_Objective;
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> > xIter = Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.BeginIteration();
    while (!xIter.IsDone()) {
        xSniper2_Objective = xIter.GetData();
        if (xSniper2_Objective.m_uAsuraObjective == uGuid) {
            Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.Erase(xIter);
            return true;
        } else {
            xIter.Next();
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 3996
#endif // WIP
// match: 0x01701430
// Sniper2_Collection_RenderedObjectives::FindAndEraseRenderedObjective
bool Sniper2_Collection_RenderedObjectives::FindAndEraseRenderedObjective(const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *pxObjective)
{
    if (pxObjective != NULL) {
        return FindAndEraseRenderedObjective(pxObjective->m_uAsuraObjective);
    }
    return false;
} // pdbx: the closing brace's line entry is line 4006
#if 0 // WIP // match: 0x017014A0
// Sniper2_Collection_RenderedObjectives::ResetTimerAtIndex
void Sniper2_Collection_RenderedObjectives::ResetTimerAtIndex(unsigned int uObjectiveIndex)
{
    // pdbx: partial lift (1 of 65 instructions unrecognised)
    static unsigned char ucIgnore;
    const bool bSetupOK;
    Asura_ClientEntity_Objective *pxObjective;
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter) {
        if (uObjectiveIndex >= Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetSize()) {
            bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\sniper2_actor_hudhandler.cpp", 4009 + 1, "uObjectiveIndex < s_xObjectivesRenderList.GetSize()", &ucIgnore);
            if (bSetupOK) {
                if (Asura_AssertfFired("Index '%u' out of range.  There are less than '%u' objectives in the render list", uObjectiveIndex, uObjectiveIndex)) {
                    // unrec +0x0090: int3
                }
            }
        }
    }
    if (uObjectiveIndex < Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetSize()) {
        Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList[uObjectiveIndex];
        pxObjective = Asura_ClientEntity_Objective::FindEntity(Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList[uObjectiveIndex].m_uAsuraObjective);
        if (pxObjective != NULL) {
            if (pxObjective->GetIsPermanentDisplay()) {
                Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList[uObjectiveIndex].m_fDisplay_LifeSpan = -1.0f;
                Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList[uObjectiveIndex];
                return;
            }
            Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList[uObjectiveIndex].m_fDisplay_LifeSpan = 0.0f;
            Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList[uObjectiveIndex];
        }
    }
} // pdbx: the closing brace's line entry is line 4027
#endif // WIP
// match: 0x01701610
// Sniper2_Collection_RenderedObjectives::CanRenderObjectives
bool Sniper2_Collection_RenderedObjectives::CanRenderObjectives()
{
    unsigned int u;
    if (Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetSize() > 0) {
        u = 0u;
        for (; u < Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList.GetSize(); u = u + 1) {
            if (!Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList[u].m_bRemoved) {
                return true;
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 4043
#if 0 // WIP // match: 0x017016C0
// Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective::Render
bool Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective::Render() const
{
    // pdbx: partial lift (1 of 167 instructions unrecognised)
    const Asura_ClientEntity_Objective *pxObjective;
    wchar_t szText[256];
    const unsigned int uTargetCount;
    pxObjective = Asura_ClientEntity_Objective::FindEntity(m_uAsuraObjective);
    if (pxObjective != NULL) {
        if (!m_bRemoved) {
            if (Asura_HashedLocalisedText::IsValidString(pxObjective->GetTextPage(), pxObjective->GetTextHash())) {
                szText[0] = 0;
                if (m_bNewObjective) {
                    if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x7D99AF7E)) {
                        Asura_StringUtil::Concatenate(&szText, Asura_HashedLocalisedText::GetString(0x33155F, 0x7D99AF7E), 256u);
                    }
                } else {
                    if (m_bObjectiveUpdated) {
                        if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x364CC799)) {
                            Asura_StringUtil::Concatenate(&szText, Asura_HashedLocalisedText::GetString(0x33155F, 0x364CC799), 256u);
                        }
                    } else {
                        if (pxObjective->IsComplete()) {
                            if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x20BC261B)) {
                                Asura_StringUtil::Concatenate(&szText, Asura_HashedLocalisedText::GetString(0x33155F, 0x20BC261B), 256u);
                            }
                        } else {
                            if (pxObjective->IsFailed()) {
                                if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x20BC261B)) {
                                    Asura_StringUtil::Concatenate(&szText, Asura_HashedLocalisedText::GetString(0x33155F, 0x31A9599F), 256u);
                                }
                            }
                        }
                    }
                }
                if (m_uState != 2u && m_uState != 3u) {
                    Asura_StringUtil::Concatenate(&szText, pxObjective->GetObjectiveText(), 256u);
                }
                uTargetCount = pxObjective->GetTargetValue();
                if (uTargetCount != 0u) {
                    if (!pxObjective->IsComplete()) {
                        if (!pxObjective->IsFailed()) {
                            Asura_CommandConsole::Printf(L"%s (%u / %u)", &szText, m_uCurrentValue, uTargetCount);
                        } else {
                            Asura_CommandConsole::Printf(&szText);
                        }
                        return true;
                        // unrec +0x0260: jmp 0x1701933
                        Asura_CommandConsole::Printf(L"");
                        return true;
                    }
                }
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 4115
#endif // WIP
// match: 0x01701A30
// Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective::operator==
bool Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective::operator==(const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &xOtherObjective) const
{
    if (m_uAsuraObjective == xOtherObjective.m_uAsuraObjective && m_uObjectiveNumber == xOtherObjective.m_uObjectiveNumber && m_uState == xOtherObjective.m_uState && m_uCurrentValue == xOtherObjective.m_uCurrentValue && m_bIsUpdatingTimer == xOtherObjective.m_bIsUpdatingTimer && m_bObjectiveUpdated == xOtherObjective.m_bObjectiveUpdated) {
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 4130
// data: 0x01E67D2C
Sniper2_HUD_ShotScoreTracker::Shot Sniper2_HUD_ShotScoreTracker::s_xQualifiedShotResult; // dynamic initializer 0x018F2440
// data: 0x01E67D40
Sniper2_HUD_ShotScoreTracker::Shot Sniper2_HUD_ShotScoreTracker::s_xPendingShotResult; // dynamic initializer 0x018F2490
// match: 0x01701AE0
// Sniper2_HUD_ShotScoreTracker::Shot::Reset
void Sniper2_HUD_ShotScoreTracker::Shot::Reset()
{
    m_fScore = 0.0f;
    m_fDistance = 0.0f;
    m_fMovementSpeed = 0.0f;
    m_eShotLocation = Sniper2_HUD_ShotScoreTracker::SL_INVALID;
    m_uVictomCount = 0u;
} // pdbx: the closing brace's line entry is line 4164
// match: 0x01701B70
// Sniper2_HUD_ShotScoreTracker::Reset
void Sniper2_HUD_ShotScoreTracker::Reset()
{
    Sniper2_HUD_ShotScoreTracker::s_xPendingShotResult.Reset();
} // pdbx: the closing brace's line entry is line 4172
// match: 0x01701BC0
// Sniper2_HUD_ShotScoreTracker::Update
void Sniper2_HUD_ShotScoreTracker::Update()
{
    if (Sniper2_HUD_ShotScoreTracker::s_fDisplayTimer >= 0.0f) {
        Sniper2_HUD_ShotScoreTracker::s_fDisplayTimer = Sniper2_HUD_ShotScoreTracker::s_fDisplayTimer - Asura_Timers::GetGameTimeSlice();
        if (0.0f >= Sniper2_HUD_ShotScoreTracker::s_fDisplayTimer) {
            Sniper2_Actor_HUDHandler::DisplayShotScore(false);
        }
    }
} // pdbx: the closing brace's line entry is line 4185
// match: 0x01701C90
// Sniper2_HUD_ShotScoreTracker::QualifyShot
void Sniper2_HUD_ShotScoreTracker::QualifyShot(const float fScore)
{
    if (fScore > 0.0f) {
        Sniper2_HUD_ShotScoreTracker::s_xPendingShotResult.m_fScore = fScore;
        Sniper2_HUD_ShotScoreTracker::s_xQualifiedShotResult.m_fScore = Sniper2_HUD_ShotScoreTracker::s_xPendingShotResult.m_fScore;
        Sniper2_HUD_ShotScoreTracker::s_xQualifiedShotResult.m_fDistance = Sniper2_HUD_ShotScoreTracker::s_xPendingShotResult.m_fDistance;
        Sniper2_HUD_ShotScoreTracker::s_xQualifiedShotResult.m_fMovementSpeed = Sniper2_HUD_ShotScoreTracker::s_xPendingShotResult.m_fMovementSpeed;
        Sniper2_HUD_ShotScoreTracker::s_xQualifiedShotResult.m_eShotLocation = Sniper2_HUD_ShotScoreTracker::s_xPendingShotResult.m_eShotLocation;
        Sniper2_HUD_ShotScoreTracker::s_xQualifiedShotResult.m_uVictomCount = Sniper2_HUD_ShotScoreTracker::s_xPendingShotResult.m_uVictomCount;
        Sniper2_HUD_ShotScoreTracker::s_fDisplayTimer = dvs_fRewardPopupTime;
        Sniper2_Actor_HUDHandler::DisplayShotScore(true);
    }
} // pdbx: the closing brace's line entry is line 4198
#if 0 // WIP // match: 0x01701D60
// Sniper2_HUD_ShotScoreTracker::GetMovingTargetString
const wchar_t *Sniper2_HUD_ShotScoreTracker::GetMovingTargetString(const Sniper2_HUD_ShotScoreTracker::Shot &xCurrentShot)
{
    // pdbx: partial lift (3 of 12 instructions unrecognised)
    const unsigned int uStringHash;
    // unrec +0x0028: and ecx, 0x6260e786
    // unrec +0x002E: add ecx, 0x845c47d9
    // unrec +0x0034: mov dword ptr [ebp - 8], ecx
    return Asura_HashedLocalisedText::GetString(0x33155F, uStringHash);
} // pdbx: the closing brace's line entry is line 4206
#endif // WIP
// match: 0x01701DE0
// Sniper2_HUD_ShotScoreTracker::GetMuliKillString
const wchar_t *Sniper2_HUD_ShotScoreTracker::GetMuliKillString()
{
    return Asura_HashedLocalisedText::GetString(0x33155F, 0xE1E2FAFA);
} // pdbx: the closing brace's line entry is line 4211
// match: 0x01701E40
// Sniper2_HUD_ShotScoreTracker::GetStringFromShotLocation
const wchar_t *Sniper2_HUD_ShotScoreTracker::GetStringFromShotLocation(const Sniper2_HUD_ShotScoreTracker::Shot &xCurrentShot)
{
    return Asura_HashedLocalisedText::GetString(0x33155F, Sniper2_HUD_ShotScoreTracker::s_uShotLocationTextIDs[xCurrentShot.m_eShotLocation]);
} // pdbx: the closing brace's line entry is line 4216
#if 0 // WIP // match: 0x01701EA0
// Sniper2_HUD_ShotScoreTracker::GetQualifiedShotString
void Sniper2_HUD_ShotScoreTracker::GetQualifiedShotString(wchar_t *szString, const Sniper2_HUD_ShotScoreTracker::Shot &xCurrentShot)
{
    // pdbx: partial lift (1 of 201 instructions unrecognised)
    const wchar_t *szShotString;
    unsigned int uLength;
    const bool bDisplayDistance;
    const bool bDisplayShotLocation;
    const bool bDisplayMovingTarget;
    wchar_t szDistanceString[10];
    const wchar_t *szLocationString;
    const wchar_t *szTargetString;
    const wchar_t *szKillString;
    if (xCurrentShot.m_uVictomCount > 1u) {
        szShotString = Sniper2_HUD_ShotScoreTracker::GetMuliKillString();
        Asura_PrintfToBfr(szString, szShotString, Asura_StringUtil::GetLength(szShotString), true, xCurrentShot.m_uVictomCount);
        return;
    }
    uLength = 1u;
    bDisplayDistance = xCurrentShot.m_fDistance >= Sniper2_HUD_ShotScoreTracker::s_fDistanceThreshold;
    bDisplayMovingTarget = xCurrentShot.m_fMovementSpeed >= Sniper2_HUD_ShotScoreTracker::s_fMovementSpeedThreshold;
    bDisplayShotLocation = xCurrentShot.m_eShotLocation != SL_INVALID;
    if (bDisplayDistance) {
        szDistanceString[0] = 0;
        // unrec +0x00F7: call 0xaf363b
        uLength = Asura_StringUtil::GetLength(&szDistanceString) + uLength;
        Asura_StringUtil::Concatenate(szString, &szDistanceString, uLength);
    }
    if (bDisplayShotLocation) {
        if (bDisplayMovingTarget) {
            uLength = uLength + 1;
            Asura_StringUtil::Concatenate(szString, L" ", uLength);
            szTargetString = Sniper2_HUD_ShotScoreTracker::GetMovingTargetString(xCurrentShot);
            uLength = Asura_StringUtil::GetLength(szTargetString) + uLength;
            Asura_StringUtil::Concatenate(szString, szTargetString, uLength);
        }
        uLength = uLength + 1;
        Asura_StringUtil::Concatenate(szString, L" ", uLength);
        szLocationString = Sniper2_HUD_ShotScoreTracker::GetStringFromShotLocation(xCurrentShot);
        uLength = Asura_StringUtil::GetLength(szLocationString) + uLength;
        Asura_StringUtil::Concatenate(szString, szLocationString, uLength);
        return;
    }
    if (bDisplayMovingTarget) {
        uLength = uLength + 1;
        Asura_StringUtil::Concatenate(szString, L" ", uLength);
        szTargetString = Sniper2_HUD_ShotScoreTracker::GetMovingTargetString(xCurrentShot);
        uLength = Asura_StringUtil::GetLength(szTargetString) + uLength;
        Asura_StringUtil::Concatenate(szString, szTargetString, uLength);
        return;
    }
    uLength = uLength + 1;
    Asura_StringUtil::Concatenate(szString, L" ", uLength);
    szKillString = Asura_HashedLocalisedText::GetString(0x33155F, 0x6D023434);
    uLength = Asura_StringUtil::GetLength(szKillString) + uLength;
    Asura_StringUtil::Concatenate(szString, szKillString, uLength);
} // pdbx: the closing brace's line entry is line 4290
#endif // WIP
#if 0 // WIP // match: 0x01702260
// Sniper2_Actor_HUDHandler::GetIndicatorID
STORED_WIDGETS Sniper2_Actor_HUDHandler::GetIndicatorID(const unsigned int uMarker, const Asura_ClientEntity_Objective &xObjective, const Sniper2_ClientEntity_ObjectiveMarker &xMarker)
{
    // pdbx: partial lift (10 of 95 instructions unrecognised)
    if (xMarker.GetMarkerType() <= Sniper2_ClientEntity_ObjectiveMarker::MARKER_K) {
        // unrec +0x0044: jmp dword ptr [eax*4 + 0x17023ec]
        if (dvs_UseObjectiveDisplayOption1) {
            if (xObjective.HasBreadcrumbs()) {
                if (xMarker.IsBreadcrumb()) {
                    if (Sniper2_Actor_HUDHandler::s_bDisplayObjectiveIndicators) {
                        if (uMarker == xObjective.GetCurrentVolumeMarker()) {
                            return OBJECTIVE_INDICATOR_BREADCRUMB;
                        }
                    }
                } else {
                    // unrec +0x00A3: add eax, 0x1b
                    // unrec +0x00A6: jmp 0x17023d4
                }
                // unrec +0x00AB: jmp 0x1702380
                if (xObjective.HasBreadcrumbs()) {
                    if (xMarker.IsBreadcrumb()) {
                        if (uMarker == xObjective.GetCurrentVolumeMarker()) {
                            return OBJECTIVE_INDICATOR_BREADCRUMB;
                        }
                    } else {
                        if (xObjective.GetCurrentVolumeMarker() != 999u) {
                            if (Sniper2_Actor_HUDHandler::s_bDisplayObjectiveIndicators) {
                                // unrec +0x0109: add eax, 0x1b
                                // unrec +0x010C: jmp 0x17023d4
                            }
                            // unrec +0x010E: jmp 0x1702380
                            // unrec +0x011B: add eax, 0x1b
                            // unrec +0x011E: jmp 0x17023d4
                            // unrec +0x0120: jmp 0x17023cf
                            return OBJECTIVE_INDICATOR_A;
                            return OBJECTIVE_INDICATOR_B;
                            return OBJECTIVE_INDICATOR_C;
                            return OBJECTIVE_INDICATOR_D;
                            return OBJECTIVE_INDICATOR_E;
                            return OBJECTIVE_INDICATOR_F;
                            return OBJECTIVE_INDICATOR_G;
                            return OBJECTIVE_INDICATOR_H;
                            return OBJECTIVE_INDICATOR_I;
                            return OBJECTIVE_INDICATOR_J;
                            return OBJECTIVE_INDICATOR_K;
                        }
                    }
                }
            }
        }
    }
    return NUM_STORED_WIDGETS;
} // pdbx: the closing brace's line entry is line 4385

// pdbx: globals the PDB places in Sniper2_Actor_HUDHandler.obj (their lines are not recorded):
//   0x01A051F0  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x01A051F4  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x01A051F8  const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_PAGE_HASH_SHOT_SCORE_TEXT_PAGE;
//   0x01A051FC  const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_MOVING_TARGET;
//   0x01A05200  const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_MOVING_TARGET_SPECIAL;
//   0x01A05204  const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_MULTI_KILL;
//   0x01A05208  const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_KILL;
//   0x01A0520C  const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_TARGET_HEAD;
//   0x01A05210  const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_TARGET_VITAL;
//   0x01A05214  const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_TARGET_DETONATION;
//   0x01A05218  const unsigned int Sniper2_HUD_ShotScoreTracker::s_uShotLocationTextIDs[4];
//   0x01A05228  const float LargeFloat;
//   0x01A0522C  const float Pi;
//   0x01A05230  const float fSQRT_2;
//   0x01A39320  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A39324  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A39328  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A3932C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A39330  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A39334  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A39338  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A3933C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A39340  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A39344  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A39348  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A3934C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A39350  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A39354  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A39358  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A3935C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A39360  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A39364  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A39368  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A3936C  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A39370  float dbg_fOverLoadTimeout;
//   0x01A39374  const char *szPFX_EFFECT_STATS_LOGFILE;
//   0x01A39378  const char *szPFX_SOURCE_STATS_LOGFILE;
//   0x01A3937C  unsigned int g_auFixedStats[4][3];
//   0x01A393AC  int g_iCurScopeHUDIndex;
//   0x01A393B0  bool dvs_UseObjectiveDisplayOption1;
//   0x01A393B1  bool Sniper2_Actor_HUDHandler::s_bDisplayFSFXForHealth;
//   0x01A393B2  bool Sniper2_Actor_HUDHandler::s_bHeartBeatOn;
//   0x01A393B3  bool Sniper2_Actor_HUDHandler::s_bShowAwareness;
//   0x01A393B4  float Sniper2_Actor_HUDHandler::s_fEmptyLungSaturateAtDuration;
//   0x01A393B8  unsigned int Sniper2_Actor_HUDHandler::s_uActionPromptToShow;
//   0x01A393BC  bool Sniper2_Actor_HUDHandler::s_bAllowNoise;
//   0x01A393BD  bool Sniper2_Actor_HUDHandler::s_bRotateAwarenessMeterWithCamera;
//   0x01A393BE  bool Sniper2_Actor_HUDHandler::s_bIconRenderOverride;
//   0x01A393BF  bool Sniper2_Actor_HUDHandler::s_bDisplayWindMeter;
//   0x01A393C0  float Sniper2_Actor_HUDHandler::s_fPetalGraphDisplayTime;
//   0x01A393C4  float Sniper2_Actor_HUDHandler::s_fAllowedNoiseLevel;
//   0x01A393C8  float Sniper2_Actor_HUDHandler::s_fNoiseBreachIndicationTimer;
//   0x01A393CC  float Sniper2_Actor_HUDHandler::s_fHelperIncludeRadius;
//   0x01A393D0  float Sniper2_Actor_HUDHandler::s_fHelperExcludeRadius;
//   0x01A393D4  float Sniper2_Actor_HUDHandler::s_fHelperFadeTime;
//   0x01A393D8  float Sniper2_Actor_HUDHandler::s_fMaxCrosshairSpread;
//   0x01A393DC  int Sniper2_Actor_HUDHandler::s_iBuddyDownLoopSoundHandle;
//   0x01A393E0  bool g_bOverrideHUDRender;
//   0x01A393E1  bool g_bOnlyDisplayReiculeInADS;
//   0x01A393E4  float dvs_fRewardPopupTime;
//   0x01A393E8  float dvs_fBlurTime;
//   0x01A393EC  float g_fCachedObjectiveIndicatorAlpha;
//   0x01A393F4  unsigned int Sniper2_Collection_RenderedObjectives::s_uCurrentBreadcrumb;
//   0x01A393F8  unsigned int Sniper2_Collection_RenderedObjectives::s_uCurrentObjective;
//   0x01E67BA4  bool Sniper2_Actor_HUDHandler::s_bWaveComplete;
//   0x01E67BA8  float Sniper2_Actor_HUDHandler::s_fWaveCountdownTimer;
//   0x01E67BAC  int Sniper2_Actor_HUDHandler::s_iWaveNumber;
//   0x01E67BB0  unsigned int g_uStandardCamFSFX;
//   0x01E67BB4  bool Sniper2_Actor_HUDHandler::s_bHUDEnabled;
//   0x01E67BB5  bool Sniper2_Actor_HUDHandler::s_bMultiplayerHUDEnabled;
//   0x01E67BB6  bool dbg_bUsePerTargetAimHelper;
//   0x01E67BB7  bool Sniper2_Actor_HUDHandler::s_bShowAimingHUD;
//   0x01E67BB8  Sniper2_Actor_HUDHandler *Sniper2_Actor_HUDHandler::s_pxHUDHandler;
//   0x01E67BBC  bool Sniper2_Actor_HUDHandler::s_bShowAimReticule;
//   0x01E67BBD  bool Sniper2_Actor_HUDHandler::s_bFadeReticuleOnWeaponUse;
//   0x01E67BBE  bool Sniper2_Actor_HUDHandler::s_bShowExplosiveTimer;
//   0x01E67BBF  bool Sniper2_Actor_HUDHandler::s_bHeartBeat;
//   0x01E67BC0  unsigned int Sniper2_Actor_HUDHandler::s_uShowGrenadeIndicator;
//   0x01E67BC4  float Sniper2_Actor_HUDHandler::s_fGrenadeIndicatorAlpha;
//   0x01E67BC8  float Sniper2_Actor_HUDHandler::s_fReticuleScale;
//   0x01E67BCC  bool Sniper2_Actor_HUDHandler::s_bEmptyLung;
//   0x01E67BCD  bool Sniper2_Actor_HUDHandler::s_bShowNoStanceChangeIcon;
//   0x01E67BCE  bool Sniper2_Actor_HUDHandler::s_bHitScopeIndicatorActive;
//   0x01E67BCF  bool Sniper2_Actor_HUDHandler::s_bHitIndicatorActive;
//   0x01E67BD0  float Sniper2_Actor_HUDHandler::s_fEmptyLungDurationParametric;
//   0x01E67BD4  unsigned int Sniper2_Actor_HUDHandler::s_uHeartRate;
//   0x01E67BD8  bool Sniper2_Actor_HUDHandler::s_bNoStanceChange[4];
//   0x01E67BDC  bool Sniper2_Actor_HUDHandler::s_bStance[4];
//   0x01E67BE0  unsigned int Sniper2_Actor_HUDHandler::s_uRemainingItems;
//   0x01E67BE4  const wchar_t *Sniper2_Actor_HUDHandler::s_wszItemName;
//   0x01E67BE8  unsigned int Sniper2_Actor_HUDHandler::s_uItemImageHash;
//   0x01E67BEC  unsigned int Sniper2_Actor_HUDHandler::s_uRemainingAmmo;
//   0x01E67BF0  unsigned int Sniper2_Actor_HUDHandler::s_uRemainingAmmoInClip;
//   0x01E67BF4  float Sniper2_Actor_HUDHandler::s_fPlayerFacingAngle;
//   0x01E67BF8  float Sniper2_Actor_HUDHandler::s_fWindSpeed;
//   0x01E67BFC  float Sniper2_Actor_HUDHandler::s_fWindDirection;
//   0x01E67C00  float Sniper2_Actor_HUDHandler::s_fRemainingHealth;
//   0x01E67C04  float Sniper2_Actor_HUDHandler::s_fHealthRechargeStartValue;
//   0x01E67C08  float Sniper2_Actor_HUDHandler::s_fFullHealthRechargeValue;
//   0x01E67C0C  float Sniper2_Actor_HUDHandler::s_fLowHealthRechargeValue;
//   0x01E67C10  bool Sniper2_Actor_HUDHandler::s_bHealthRecharge;
//   0x01E67C11  bool Sniper2_Actor_HUDHandler::s_bCanEmptyLungModifier;
//   0x01E67C12  bool Sniper2_Actor_HUDHandler::s_bCanTargetAssistModifier;
//   0x01E67C13  bool Sniper2_Actor_HUDHandler::s_bCanFocusTimeModifier;
//   0x01E67C14  unsigned int Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveNew;
//   0x01E67C18  unsigned int Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveComplete;
//   0x01E67C1C  unsigned int Sniper2_Actor_HUDHandler::s_uSoundType_ObjectiveFailed;
//   0x01E67C20  bool Sniper2_Actor_HUDHandler::s_bNearMissIndicatorActive;
//   0x01E67C21  bool Sniper2_Actor_HUDHandler::s_bDisplayBleedoutTimer;
//   0x01E67C22  bool Sniper2_Actor_HUDHandler::s_bDisplayRemainingEnemies;
//   0x01E67C23  bool Sniper2_Actor_HUDHandler::s_bDisplayRoundStats;
//   0x01E67C24  float Sniper2_Actor_HUDHandler::s_fAimingAidAlpha;
//   0x01E67C28  bool Sniper2_Actor_HUDHandler::s_bDisplayWaveDescription;
//   0x01E67C29  bool Sniper2_Actor_HUDHandler::s_bClosedForCutscene;
//   0x01E67C2A  bool Sniper2_Actor_HUDHandler::s_bInScope;
//   0x01E67C2B  bool Sniper2_Actor_HUDHandler::s_bInBinoculars;
//   0x01E67C2C  float Sniper2_Actor_HUDHandler::s_fHeartRateAnimTimer;
//   0x01E67C30  float Sniper2_Actor_HUDHandler::s_fResuscitationProgress;
//   0x01E67C34  bool Sniper2_Actor_HUDHandler::s_bDisplay3DPointers;
//   0x01E67C35  bool Sniper2_Actor_HUDHandler::s_bDisplayWeaponsAndAmmo;
//   0x01E67C36  bool Sniper2_Actor_HUDHandler::s_bDisplayNextItemModifier;
//   0x01E67C37  bool Sniper2_Actor_HUDHandler::s_bDisplayPreviousItemModifier;
//   0x01E67C38  bool Sniper2_Actor_HUDHandler::s_bDisplayRifleModifier;
//   0x01E67C39  bool Sniper2_Actor_HUDHandler::s_bDisplayWeaponModifier;
//   0x01E67C3A  bool Sniper2_Actor_HUDHandler::s_bDisplayPetalGraph;
//   0x01E67C3B  bool Sniper2_Actor_HUDHandler::s_bPulseCurrentNoise;
//   0x01E67C3C  bool Sniper2_Actor_HUDHandler::s_bNoiseLevelForTagsOnly;
//   0x01E67C3D  bool Sniper2_Actor_HUDHandler::s_bNoiseLevelBreached;
//   0x01E67C3E  bool Sniper2_Actor_HUDHandler::s_bDisplayObjectiveInfo;
//   0x01E67C3F  bool Sniper2_Actor_HUDHandler::s_bDisplayObjectiveIndicators;
//   0x01E67C40  bool Sniper2_Actor_HUDHandler::s_bBuddyIncapModifier;
//   0x01E67C41  bool Sniper2_Actor_HUDHandler::s_bDisplaySearchProgressBar;
//   0x01E67C42  bool Sniper2_Actor_HUDHandler::s_bIsPlacingPart;
//   0x01E67C43  bool Sniper2_Actor_HUDHandler::s_bCarryingPart;
//   0x01E67C44  bool Sniper2_Actor_HUDHandler::s_bDisplayResuscitationProgress;
//   0x01E67C45  bool Sniper2_Actor_HUDHandler::s_bRifleShotFired;
//   0x01E67C46  bool Sniper2_Actor_HUDHandler::s_bRifleZoomToggled;
//   0x01E67C47  bool Sniper2_Actor_HUDHandler::s_bDisplayShotScore;
//   0x01E67C48  float Sniper2_Actor_HUDHandler::s_fBombingRunObjectiveDisplayRange;
//   0x01E67C4C  float Sniper2_Actor_HUDHandler::s_fIncapacitatedTime;
//   0x01E67C50  float Sniper2_Actor_HUDHandler::s_fRoundStatsDisplayTime;
//   0x01E67C54  float Sniper2_Actor_HUDHandler::s_fRoundStatsDisplayTimer;
//   0x01E67C58  float Sniper2_Actor_HUDHandler::s_fWaveDescriptionDisplayTime;
//   0x01E67C5C  float Sniper2_Actor_HUDHandler::s_fWaveDescriptionDisplayTimer;
//   0x01E67C60  float Sniper2_Actor_HUDHandler::s_fSearchProgress;
//   0x01E67C64  float Sniper2_Actor_HUDHandler::s_fCoopAmmoIndicatorFar;
//   0x01E67C68  float Sniper2_Actor_HUDHandler::s_fCoopAmmoIndicatorNear;
//   0x01E67C6C  float Sniper2_Actor_HUDHandler::s_fObjectiveInfoVisibilityTimer;
//   0x01E67C70  float Sniper2_Actor_HUDHandler::s_fMaxObjectiveInfoVisibilityTime;
//   0x01E67C74  float Sniper2_Actor_HUDHandler::s_fMinCameraAngleBeforeInterp;
//   0x01E67C78  float Sniper2_Actor_HUDHandler::s_fMaxCameraAngleBeforeInterp;
//   0x01E67C7C  float Sniper2_Actor_HUDHandler::s_fMaxAwarenessMeterAngle;
//   0x01E67C80  float Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTime;
//   0x01E67C84  float Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTimer;
//   0x01E67C88  float Sniper2_Actor_HUDHandler::s_fAwarenessMeterAngle;
//   0x01E67C8C  float Sniper2_Actor_HUDHandler::s_fObjectivesDisplayTimer;
//   0x01E67C90  float Sniper2_Actor_HUDHandler::s_fCurrentObjectiveIndicatorDisplayTime;
//   0x01E67C94  float Sniper2_Actor_HUDHandler::s_fNoiseMaskingAnimatorLink;
//   0x01E67C98  float Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoTime;
//   0x01E67C9C  float Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoDisplayTimer;
//   0x01E67CA0  float Sniper2_Actor_HUDHandler::s_fPetalGraphDisplayTimer;
//   0x01E67CA4  float Sniper2_Actor_HUDHandler::s_fNoiseLevel;
//   0x01E67CA8  float Sniper2_Actor_HUDHandler::s_fNoiseMeterMaxRange;
//   0x01E67CAC  float Sniper2_Actor_HUDHandler::s_fNoiseMeter_DecayRate;
//   0x01E67CB0  float Sniper2_Actor_HUDHandler::s_fNoiseMeter_PulseRate;
//   0x01E67CB4  float Sniper2_Actor_HUDHandler::s_fNoiseMeter_DisplayPercentage;
//   0x01E67CB8  float Sniper2_Actor_HUDHandler::s_fAwarenessMeterOffset_Standing;
//   0x01E67CBC  float Sniper2_Actor_HUDHandler::s_fAwarenessMeterOffset_Crouched;
//   0x01E67CC0  float Sniper2_Actor_HUDHandler::s_fAwarenessMeterOffset_Prone;
//   0x01E67CC4  const Asura_Blueprint *Sniper2_Actor_HUDHandler::s_pxNoiseMeterBP;
//   0x01E67CC8  bool Sniper2_Actor_HUDHandler::s_bShowBulletDropMarker;
//   0x01E67CC9  bool Sniper2_Actor_HUDHandler::s_bLocalPlayerSessionKillsChanged;
//   0x01E67CCA  bool Sniper2_Actor_HUDHandler::s_bPlayedDownSound;
//   0x01E67CCB  bool Sniper2_Actor_HUDHandler::s_bPlayedRevivedSound;
//   0x01E67CCC  float Sniper2_Actor_HUDHandler::s_fObjectiveOffset;
//   0x01E67CD0  unsigned int Sniper2_Actor_HUDHandler::s_uRemainingAIDisplayCounter;
//   0x01E67CD4  unsigned int Sniper2_Actor_HUDHandler::s_uCached_LocalPlayerSessionKills;
//   0x01E67CD8  float Sniper2_Actor_HUDHandler::s_fDeathFadeMenuTimer;
//   0x01E67CDC  unsigned int Sniper2_Actor_HUDHandler::s_uSoundType_BuddyDown;
//   0x01E67CE0  unsigned int Sniper2_Actor_HUDHandler::s_uSoundType_BuddyDownLoop;
//   0x01E67CE4  unsigned int Sniper2_Actor_HUDHandler::s_uSoundType_BuddyRevived;
//   0x01E67CF0  float Sniper2_HUD_ShotScoreTracker::s_fDisplayTimer;
//   0x01E67CF4  float Sniper2_HUD_ShotScoreTracker::s_fDistanceThreshold;
//   0x01E67CF8  float Sniper2_HUD_ShotScoreTracker::s_fMovementSpeedThreshold;
//   0x01E67D00  const float fONE_OVER_SQRT_2;
//   0x01E67D04  const float fSNIPER2_KNOWLEDGE_INVALID_TIMER;
//   0x01E67D08  const float Deg90;
//   0x01E67D0C  const float fASURA_PFX_PHYSICS_TIMESLICE;
//   0x01E67D14  const float RadToDegConstant;
//   0x01E67D18  const float DegToRadConstant;

// pdbx: functions the PDB places in Sniper2_Actor_HUDHandler.obj whose lines are in other files (or that have none):
//   0x01706CA0  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:137
//   0x01702670  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:152
//   0x017026D0  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:153
//   0x017057B0  Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *>::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:315
//   0x01703B80  Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *>::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:322
//   0x01703BE0  Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *>::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:323
//   0x01705810  Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *>::GetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:327
//   0x01706CF0  Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *>::SetNext  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:329
//   0x01704CD0  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:370
//   0x01704D60  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::~Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:386
//   0x01705EC0  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::SetNumBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:433
//   0x017050C0  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:453
//   0x01705060  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:459
//   0x01704DC0  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:520
//   0x01706120  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:549
//   0x01704E30  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:575
//   0x01707580  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:591
//   0x017060C0  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:607
//   0x01706260  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::Find  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:615
//   0x01704EC0  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::FindIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:635
//   0x01705000  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::Contains  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:677
//   0x01707650  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:687
//   0x017077E0  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::DeallocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:717
//   0x01707880  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::AllocateBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:738
//   0x01707980  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::DeallocateBuckets  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:759
//   0x01706350  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::Hash  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:782
//   0x017063D0  Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >::InsertReturningBucket  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:789
//   0x01708250  Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *>::Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:863
//   0x017024D0  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:166
//   0x01702730  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:166
//   0x01703780  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:182
//   0x017037D0  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:182
//   0x01702590  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:188
//   0x017027F0  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:188
//   0x017025D0  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:189
//   0x017081D0  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:189
//   0x01702830  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x01705700  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x01702610  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:204
//   0x01702880  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:204
//   0x01704130  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:237
//   0x01704170  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:237
//   0x01708190  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:240
//   0x01708210  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:240
//   0x01705120  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:262
//   0x017086A0  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:262
//   0x017051A0  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::~Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x01708810  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::~Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x01704770  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x01705200  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x01704890  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x01706800  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x01704C60  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:423
//   0x01705520  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:423
//   0x01705990  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::InsertIndexReturningData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:456
//   0x01704A70  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::InsertIndex  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:500
//   0x01704900  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x01705320  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x01704A10  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::PushFront  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:553
//   0x017058E0  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::EraseIndex  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:609
//   0x01706870  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::EraseIndex  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:609
//   0x01704B70  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:625
//   0x01705430  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:625
//   0x01704AE0  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x01707B80  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x01705B30  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x01706920  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x01705C20  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x01706A10  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x01705CC0  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x01706AB0  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x01705D90  Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x01706B70  Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x01706F20  Asura_CollectionHelper_Algorithms::Shift<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *,Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:620
//   0x01707C10  Asura_CollectionHelper_Algorithms::Shift<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator *,Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:620
//   0x017082C0  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x01708330  Asura_CollectionHelper_Allocation::Deallocate<Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:49
//   0x01707150  Asura_CollectionHelper_Allocation::AllocateArray<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x01707E40  Asura_CollectionHelper_Allocation::AllocateArray<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x017083B0  Asura_CollectionHelper_Allocation::AllocateArray<Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x017071C0  Asura_CollectionHelper_Allocation::DeallocateArray<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x01707EB0  Asura_CollectionHelper_Allocation::DeallocateArray<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x01708420  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> *>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x017066C0  Asura_CollectionIterator_Factory<Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> > >::CreateInvalid<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:68
//   0x01706720  Asura_CollectionIterator_Factory<Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> > >::Create<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> > const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x01706790  Asura_CollectionIterator_Factory<Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> > >::Create<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x01705E40  Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> > >::Create<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>,Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x01706640  Asura_CollectionIterator_Factory<Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> > >::Create<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x01706C20  Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> > >::Create<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>,Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x01705850  Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:41
//   0x017085D0  Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::GetBucket  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:45
//   0x01708610  Asura_CollectionHelper_Algorithms::Implementation::HashTable_InitialData<Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::GetNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:46
//   0x01705750  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:101
//   0x01702B50  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:103
//   0x01703B30  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:108
//   0x01702BF0  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::IsValid  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:110
//   0x01703270  Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:164
//   0x01706E00  Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:173
//   0x01707A30  Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> ><Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:174
//   0x01707A90  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:198
//   0x017084A0  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> ><Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:214
//   0x01705590  Asura_ConstIterator_HashTable<Asura_Collection_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_Default_Hash<unsigned int> >,Sniper2_Actor_HUDHandler::AimHelperEntity *,Asura_CollectionNode_HashTable<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:303
//   0x017031B0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:87
//   0x017036C0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:87
//   0x01703FA0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:96
//   0x017040D0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:96
//   0x01703210  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >::IsDone  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:97
//   0x01703720  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >::IsDone  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:97
//   0x01703F40  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:183
//   0x01704070  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:183
//   0x01703160  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:184
//   0x01703670  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:184
//   0x01706D40  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:191
//   0x01706E60  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:191
//   0x01706DA0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:192
//   0x01706EC0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:192
//   0x01707490  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:216
//   0x017080A0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:216
//   0x01707240  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:224
//   0x01707F30  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:224
//   0x01707520  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:249
//   0x01708130  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:249
//   0x01705660  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >::Increment  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:311
//   0x017056B0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >::Increment  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:311
//   0x01705DE0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:330
//   0x01706BC0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:330
//   0x01708570  Asura_Pair<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *>::Asura_Pair<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *>  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:50
//   0x017058A0  Asura_Pair<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *>::GetValue1  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x018F24E0  `dynamic initializer for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x01704610  Asura_Pair<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *>::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:84
//   0x01704650  Asura_Pair<unsigned int,Sniper2_Actor_HUDHandler::AimHelperEntity *>::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:85
//   0x017029A0  Asura_List_ConstIt<Asura_ClientEntity_Objective>::Asura_List_ConstIt<Asura_ClientEntity_Objective>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:541
//   0x01702A60  Asura_List_ConstIt<Asura_ClientEntity_Objective>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:550
//   0x01702AA0  Asura_List_ConstIt<Asura_ClientEntity_Objective>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:556
//   0x01702B00  Asura_List_ConstIt<Asura_ClientEntity_Objective>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:565
//   0x01703AE0  Asura_List_ConstIt<Asura_ClientEntity_Objective>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_list.h:571
//   0x017028E0  Asura_Hashed_List<Asura_ClientEntity_Objective>::FindEntity  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:222
//   0x01702940  Asura_Hashed_List<Sniper2_ClientEntity_ObjectiveMarker>::FindEntity  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:222
//   0x017041B0  Asura_Hashed_List<Sniper2_ClientEntity_AmmoMarker>::FlushDeletedNodes  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:235
//   0x01704340  Asura_Hashed_List<Sniper2_ClientEntity_Pickup>::FlushDeletedNodes  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:235
//   0x017044D0  Asura_Hashed_List<Sniper2_ClientProjectile_GenericProjectile>::FlushDeletedNodes  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:235
//   0x017039C0  Asura_Hashed_List<Sniper2_ClientProjectile_GenericProjectile>::StartIteration  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:273
//   0x017042F0  Asura_Hashed_List<Sniper2_ClientEntity_AmmoMarker>::StartIteration  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:273
//   0x01704480  Asura_Hashed_List<Sniper2_ClientEntity_Pickup>::StartIteration  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:273
//   0x01703820  Asura_Hashed_List<Sniper2_ClientEntity_AmmoMarker>::FinishIteration  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:278
//   0x017038F0  Asura_Hashed_List<Sniper2_ClientEntity_Pickup>::FinishIteration  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:278
//   0x01703A10  Asura_Hashed_List<Sniper2_ClientProjectile_GenericProjectile>::FinishIteration  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:278
//   0x01703310  Asura_Hashed_List_It<Sniper2_ClientProjectile_GenericProjectile>::Asura_Hashed_List_It<Sniper2_ClientProjectile_GenericProjectile>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:310
//   0x01703C40  Asura_Hashed_List_It<Sniper2_ClientEntity_Pickup>::Asura_Hashed_List_It<Sniper2_ClientEntity_Pickup>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:310
//   0x01703DC0  Asura_Hashed_List_It<Sniper2_ClientEntity_AmmoMarker>::Asura_Hashed_List_It<Sniper2_ClientEntity_AmmoMarker>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:310
//   0x01702CF0  Asura_Hashed_List_It<Sniper2_ClientEntity_Pickup>::~Asura_Hashed_List_It<Sniper2_ClientEntity_Pickup>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:332
//   0x01702F80  Asura_Hashed_List_It<Sniper2_ClientEntity_AmmoMarker>::~Asura_Hashed_List_It<Sniper2_ClientEntity_AmmoMarker>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:332
//   0x017033E0  Asura_Hashed_List_It<Sniper2_ClientProjectile_GenericProjectile>::~Asura_Hashed_List_It<Sniper2_ClientProjectile_GenericProjectile>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:332
//   0x01703440  Asura_Hashed_List_It<Sniper2_ClientProjectile_GenericProjectile>::GetCurrent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:338
//   0x01703D10  Asura_Hashed_List_It<Sniper2_ClientEntity_Pickup>::GetCurrent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:338
//   0x01703E90  Asura_Hashed_List_It<Sniper2_ClientEntity_AmmoMarker>::GetCurrent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:338
//   0x01702D50  Asura_Hashed_List_It<Sniper2_ClientEntity_Pickup>::Next  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:347
//   0x01702FE0  Asura_Hashed_List_It<Sniper2_ClientEntity_AmmoMarker>::Next  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:347
//   0x017034F0  Asura_Hashed_List_It<Sniper2_ClientProjectile_GenericProjectile>::Next  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:347
//   0x01702E80  Asura_Hashed_List_It<Sniper2_ClientEntity_Pickup>::Done  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:370
//   0x01703110  Asura_Hashed_List_It<Sniper2_ClientEntity_AmmoMarker>::Done  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:370
//   0x01703620  Asura_Hashed_List_It<Sniper2_ClientProjectile_GenericProjectile>::Done  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:370
//   0x01704000  Asura_Hashed_List_It<Sniper2_ClientProjectile_GenericProjectile>::Restart  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:374
//   0x01704690  Asura_Hashed_List_It<Sniper2_ClientEntity_Pickup>::Restart  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:374
//   0x01704700  Asura_Hashed_List_It<Sniper2_ClientEntity_AmmoMarker>::Restart  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:374
//   0x01702C40  Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_Pickup>::Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_Pickup>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:405
//   0x01702ED0  Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_AmmoMarker>::Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_AmmoMarker>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:405
//   0x01702CA0  Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_Pickup>::GetCurrent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:412
//   0x01702F30  Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_AmmoMarker>::GetCurrent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:412
//   0x016FB840  Asura_MaterialResponse_System::SetMaterialProjectContextCallback  c:\sourcecode\asura_root\asura\independent\core\asura_materialresponse_system.h:709
//   0x018F21A0  Asura_Maths::`dynamic initializer for 'Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x018F21F0  Asura_Maths::`dynamic initializer for 'DegToRadConstant''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:167
//   0x018F2240  Asura_Maths::`dynamic initializer for 'RadToDegConstant''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:168
//   0x01705FD0  Asura_Maths::IsPowerOf2  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:360
//   0x016F5950  Asura_Maths::Lerp  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:385
//   0x017010D0  Asura_ClientEntity_Objective::GetState  c:\sourcecode\asura_root\asura\independent\entity\objective\asura_cliententity_objective.h:63
//   0x016F4BE0  Asura_ClientEntity_Objective::GetCurrentVolumeMarker  c:\sourcecode\asura_root\asura\independent\entity\objective\asura_cliententity_objective.h:70
//   0x016F6240  Asura_ClientEntity_Objective::CanDisplay  c:\sourcecode\asura_root\asura\independent\entity\objective\asura_cliententity_objective.h:73
//   0x01701110  Asura_ClientEntity_Objective::GetIsPermanentDisplay  c:\sourcecode\asura_root\asura\independent\entity\objective\asura_cliententity_objective.h:74
//   0x016F4C20  Asura_ClientEntity_Objective::HasBreadcrumbs  c:\sourcecode\asura_root\asura\independent\entity\objective\asura_cliententity_objective.h:75
//   0x016F62C0  Asura_ClientEntity_Objective::IsUpdatingTimer  c:\sourcecode\asura_root\asura\independent\entity\objective\asura_cliententity_objective.h:77
//   0x016F4C60  Asura_ClientEntity_Objective::FindEntity  c:\sourcecode\asura_root\asura\independent\entity\objective\asura_cliententity_objective.h:95
//   0x016F6650  Asura_ClientEntity_ObjectiveMarker::GetAttachedEntityGuid  c:\sourcecode\asura_root\asura\independent\entity\objective\asura_cliententity_objectivemarker.h:52
//   0x016FA9F0  Asura_GUIMenu_Root::Reposition  c:\sourcecode\asura_root\asura\independent\guimenu\asura_guimenu_root.h:531
//   0x018F2330  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x016FB700  Asura_Maths::DegToRad  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:44
//   0x016FB740  Asura_Maths::RadToDeg  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:49
//   0x016F4CC0  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x017073B0  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x016F5240  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x01707420  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x016FA990  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x01706020  Asura_Maths::GetCeilPow2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:166
//   0x016F51E0  Asura_Maths::Sine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:189
//   0x016FB7E0  Asura_Maths::Cosine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:194
//   0x016FB780  Asura_Maths::ArcCosine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:208
//   0x016F4950  Asura_Maths::ArcTangent  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:212
//   0x016F49B0  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x016F5AF0  Asura_Maths::FloatToInt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:274
//   0x016F8CA0  Asura_Maths::FloatToInt_Chop  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:291
//   0x016FF3C0  Asura_Maths::FloatToInt_Ceil  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:297
//   0x018F2290  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x018F22E0  `dynamic initializer for 'fSNIPER2_KNOWLEDGE_INVALID_TIMER''  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:30
//   0x016F52B0  Sniper2_Actor_HeartRateHandler::GetHeartRate  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_heartratehandler.h:43
//   0x016F8600  Sniper2_Actor_HeartRateHandler::GetTargetAssist  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_heartratehandler.h:50
//   0x016F52F0  Sniper2_Actor_HeartRateHandler::GetEmptyLungDuration  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_heartratehandler.h:55
//   0x016F5330  Sniper2_Actor_HeartRateHandler::ShouldHeartBeat  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_heartratehandler.h:60
//   0x016F5370  Sniper2_Actor_HeartRateHandler::IsHit  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_heartratehandler.h:62
//   0x01701060  Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective::Sniper2_Rendered_Objective  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:58
//   0x01708650  Sniper2_Collection_RenderedObjectives::Sniper2_Collection_RenderedObjectives  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:75
//   0x017087B0  Sniper2_Collection_RenderedObjectives::~Sniper2_Collection_RenderedObjectives  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:76
//   0x016F8A80  Sniper2_Collection_RenderedObjectives::GetNumberOfRenderedObjectives  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:81
//   0x016F61E0  Sniper2_Collection_RenderedObjectives::GetMaximumRenderedObjectives  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:82
//   0x016F4A50  Sniper2_Collection_RenderedObjectives::GetCurrentBreadcrumb  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:97
//   0x016F4A90  Sniper2_Collection_RenderedObjectives::SetCurrentBreadcrumb  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:98
//   0x016F4AD0  Sniper2_Collection_RenderedObjectives::GetCurrentObjective  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:99
//   0x016F4B10  Sniper2_Collection_RenderedObjectives::SetCurrentObjective  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:100
//   0x016F4B50  Sniper2_Collection_RenderedObjectives::GetCurrentOffset  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:101
//   0x01708720  Sniper2_HUD_ShotScoreTracker::Shot::Shot  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:131
//   0x016F9FE0  Sniper2_HUD_ShotScoreTracker::GetQualifiedShotResult  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:146
//   0x016F39A0  Sniper2_HUD_ShotScoreTracker::SetMovementSpeedThreshold  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:148
//   0x016F39E0  Sniper2_HUD_ShotScoreTracker::SetShotThreshold  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:149
//   0x016FE330  Sniper2_Actor_HUDHandler::DisplayRifleModifier  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:376
//   0x016FE380  Sniper2_Actor_HUDHandler::DisplayWeaponModifier  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:384
//   0x01700D00  Sniper2_Actor_HUDHandler::GetObjectivesDisplayTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:405
//   0x016F4B90  Sniper2_Actor_HUDHandler::SetObjectiveOffset  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:411
//   0x01701C50  Sniper2_Actor_HUDHandler::DisplayShotScore  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:426
//   0x016FC4F0  Sniper2_Actor_PhysicsObjectHandler::GetPhysicsObject  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_physicsobjecthandler.h:97
//   0x017003D0  Sniper2_Actor_Tagging_System::AllowTaggingOfAllHostiles  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_taggingsystem.h:293
//   0x016F5780  Sniper2_Settings::IsWindEnabled  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_settings.h:197
//   0x016F57C0  Sniper2_ClientEntity_Affector_Wind::GetAffectorInstance  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\affectors\sniper2_cliententity_affector_wind.h:40
//   0x016FAA80  Sniper2_ClientEntity_AmmoMarker::GetPosition  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\hudmarkers\sniper2_cliententity_coop_ammomarker.h:40
//   0x016FAAE0  Sniper2_ClientEntity_AmmoMarker::GetList  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\hudmarkers\sniper2_cliententity_coop_ammomarker.h:43
//   0x01702490  Sniper2_ClientEntity_ObjectiveMarker::GetMarkerType  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\objective\sniper2_cliententity_objectivemarker.h:53
//   0x016F3A20  Sniper2_ClientEntity_ObjectiveMarker::SetPositionUpdateCallback  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\objective\sniper2_cliententity_objectivemarker.h:58
//   0x016FD420  Sniper2_ClientEntity_ObjectiveMarker::FindEntity  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\objective\sniper2_cliententity_objectivemarker.h:61
//   0x016FC530  Sniper2_ClientEntity_Actor::GetControllingPhysicsObjectHandler  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:481
//   0x016F53B0  Sniper2_ClientEntity_Actor::GetHeartRateHandler  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:500
//   0x016FFBD0  Sniper2_ClientEntity_Actor::GetIncapacitatedTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:676
//   0x016FFC10  Sniper2_ClientEntity_Actor::GetResuscitationTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:678
//   0x016FFC50  Sniper2_ClientEntity_Actor::GetResuscitationTime  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\actor\sniper2_cliententity_actor.h:679
//   0x016FAB20  Sniper2_ClientEntity_Pickup::GetList  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\pickup\sniper2_cliententity_pickup.h:39
//   0x016FAB60  Sniper2_ClientEntity_Pickup::WasDropped  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\pickup\sniper2_cliententity_pickup.h:62
//   0x016FF1E0  Sniper2_ClientEntity_Projectile::IsLaunched  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\projectile\sniper2_cliententity_projectile.h:58
//   0x016FF220  Sniper2_ClientProjectile_GenericProjectile::GetList  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\projectile\sniper2_clientprojectile_genericprojectile.h:72
//   0x01700410  Sniper2_Message_Incoming_Wave_Description::GetDescriptionByIndex  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\sniper2_staticmessage_classes.h:810
//   0x01700480  Sniper2_Message_Incoming_Wave_Description::GetDescriptionsCount  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\sniper2_staticmessage_classes.h:812
//   0x017004C0  Sniper2_Message_Incoming_Wave_Description::GetWaveCount  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\sniper2_staticmessage_classes.h:813
//   0x01700630  Sniper2_HUD_Scope::BeginZoomClickFSFX  c:\sourcecode\asura_root\project\sniperv2\game\independent\frontend\ingame\hud\sniper2_hud_scope.h:26
//   0x016FF420  Sniper2_InventoryItem_Projectile::GetTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\sniper2_inventoryitem_projectile.h:80
//   0x016FC580  Sniper2_InventoryItem_Weapon::GetCurrentWeaponZoom  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\sniper2_inventoryitem_weapon.h:122
//   0x016F8640  Sniper2_InventoryWeapon_RangedWeapon::GetFirstImpact  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\items\weapons\sniper2_inventoryweapon_rangedweapon.h:327
//   0x016F4D70  Sniper2_AmmoType::GetUnlimited  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_ammostore.h:93
//   0x016F4D30  Sniper2_Inventory_Item::GetItemImageHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\inventory\sniper2_inventory_item.h:166
//   0x01700500  Sniper2_Multiplayer_Game::ResetRemainingEnemies  c:\sourcecode\asura_root\project\sniperv2\game\independent\multiplayer\sniper2_multiplayer_game.h:98
//   0x016FB880  Sniper2_PlatformStencilSetup::MaterialContextCallback  c:\sourcecode\asura_root\project\sniperv2\game\pc-cli\rendering\sniper2_platform_stencil_setup.h:28
//   0x016FB8B0  Sniper2_PlatformStencilSetup::PrepareForAwarenessMeterRendering  c:\sourcecode\asura_root\project\sniperv2\game\pc-cli\rendering\sniper2_platform_stencil_setup.h:29
//   0x016FB8E0  Sniper2_PlatformStencilSetup::SetRenderingPlayer  c:\sourcecode\asura_root\project\sniperv2\game\pc-cli\rendering\sniper2_platform_stencil_setup.h:30
//   0x016FB910  Sniper2_PlatformStencilSetup::SetRenderingAwarenessMode  c:\sourcecode\asura_root\project\sniperv2\game\pc-cli\rendering\sniper2_platform_stencil_setup.h:31
//   0x016FB940  Sniper2_PlatformStencilSetup::FinishAwarenessMeterRendering  c:\sourcecode\asura_root\project\sniperv2\game\pc-cli\rendering\sniper2_platform_stencil_setup.h:32
//   0x016F3A60  Sniper2_Actor_HUDHandler::`scalar deleting destructor'  (no line entries)
//   0x016FABA0  Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_Pickup>::~Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_Pickup>  (no line entries)
//   0x016FABF0  Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_AmmoMarker>::~Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_AmmoMarker>  (no line entries)
//   0x016FDFA0  Sniper2_Actor_HUDHandler::AimHelperEntity::AimHelperEntity  (no line entries)
//   0x01910930  `dynamic atexit destructor for 'Sniper2_Actor_HUDHandler::s_xRenderedObjectivesCollection''  (no line entries)
//   0x01910980  `dynamic atexit destructor for 'Sniper2_Collection_RenderedObjectives::s_xObjectivesRenderList''  (no line entries)
//   0x019109D0  `dynamic atexit destructor for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  (no line entries)

#endif // WIP
// data: 0x01E67C42
bool Sniper2_Actor_HUDHandler::s_bIsPlacingPart;
// data: 0x01E67C43
bool Sniper2_Actor_HUDHandler::s_bCarryingPart;
// data: 0x01E67C44
bool Sniper2_Actor_HUDHandler::s_bDisplayResuscitationProgress;
// data: 0x01E67C45
bool Sniper2_Actor_HUDHandler::s_bRifleShotFired;
// data: 0x01E67C46
bool Sniper2_Actor_HUDHandler::s_bRifleZoomToggled;
// data: 0x01E67C47
bool Sniper2_Actor_HUDHandler::s_bDisplayShotScore;
// data: 0x01E67C48
float Sniper2_Actor_HUDHandler::s_fBombingRunObjectiveDisplayRange;
// data: 0x01E67C4C
float Sniper2_Actor_HUDHandler::s_fIncapacitatedTime;
// data: 0x01E67C50
float Sniper2_Actor_HUDHandler::s_fRoundStatsDisplayTime;
// data: 0x01E67C54
float Sniper2_Actor_HUDHandler::s_fRoundStatsDisplayTimer;
// data: 0x01E67C58
float Sniper2_Actor_HUDHandler::s_fWaveDescriptionDisplayTime;
// data: 0x01E67C5C
float Sniper2_Actor_HUDHandler::s_fWaveDescriptionDisplayTimer;
// data: 0x01E67C60
float Sniper2_Actor_HUDHandler::s_fSearchProgress;
// data: 0x01E67C64
float Sniper2_Actor_HUDHandler::s_fCoopAmmoIndicatorFar;
// data: 0x01E67C68
float Sniper2_Actor_HUDHandler::s_fCoopAmmoIndicatorNear;
// data: 0x01E67C6C
float Sniper2_Actor_HUDHandler::s_fObjectiveInfoVisibilityTimer;
// data: 0x01E67C70
float Sniper2_Actor_HUDHandler::s_fMaxObjectiveInfoVisibilityTime;
// data: 0x01E67C74
float Sniper2_Actor_HUDHandler::s_fMinCameraAngleBeforeInterp;
// data: 0x01E67C78
float Sniper2_Actor_HUDHandler::s_fMaxCameraAngleBeforeInterp;
// data: 0x01E67C7C
float Sniper2_Actor_HUDHandler::s_fMaxAwarenessMeterAngle;
// data: 0x01E67C80
float Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTime;
// data: 0x01E67C84
float Sniper2_Actor_HUDHandler::s_fAwarenessMeterInterTimer;
// data: 0x01E67C88
float Sniper2_Actor_HUDHandler::s_fAwarenessMeterAngle;
// data: 0x01E67C8C
float Sniper2_Actor_HUDHandler::s_fObjectivesDisplayTimer;
// data: 0x01E67C90
float Sniper2_Actor_HUDHandler::s_fCurrentObjectiveIndicatorDisplayTime;
// data: 0x01E67C94
float Sniper2_Actor_HUDHandler::s_fNoiseMaskingAnimatorLink;
// data: 0x01E67C98
float Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoTime;
// data: 0x01E67C9C
float Sniper2_Actor_HUDHandler::s_fWeaponsAndAmmoDisplayTimer;
// data: 0x01E67CA0
float Sniper2_Actor_HUDHandler::s_fPetalGraphDisplayTimer;
// data: 0x01E67CA4
float Sniper2_Actor_HUDHandler::s_fNoiseLevel;
// data: 0x01E67CA8
float Sniper2_Actor_HUDHandler::s_fNoiseMeterMaxRange;
// data: 0x01E67CAC
float Sniper2_Actor_HUDHandler::s_fNoiseMeter_DecayRate;
// data: 0x01E67CB0
float Sniper2_Actor_HUDHandler::s_fNoiseMeter_PulseRate;
// data: 0x01E67CB4
float Sniper2_Actor_HUDHandler::s_fNoiseMeter_DisplayPercentage;
// data: 0x01E67CB8
float Sniper2_Actor_HUDHandler::s_fAwarenessMeterOffset_Standing;
// data: 0x01E67CBC
float Sniper2_Actor_HUDHandler::s_fAwarenessMeterOffset_Crouched;
// data: 0x01E67CC0
float Sniper2_Actor_HUDHandler::s_fAwarenessMeterOffset_Prone;
// data: 0x01E67CC4
const Asura_Blueprint *Sniper2_Actor_HUDHandler::s_pxNoiseMeterBP;
// data: 0x01E67CC8
bool Sniper2_Actor_HUDHandler::s_bShowBulletDropMarker;
// data: 0x01E67CC9
bool Sniper2_Actor_HUDHandler::s_bLocalPlayerSessionKillsChanged;
// data: 0x01E67CCA
bool Sniper2_Actor_HUDHandler::s_bPlayedDownSound;
// data: 0x01E67CCB
bool Sniper2_Actor_HUDHandler::s_bPlayedRevivedSound;
// data: 0x01E67CCC
float Sniper2_Actor_HUDHandler::s_fObjectiveOffset;
// data: 0x01E67CD0
unsigned int Sniper2_Actor_HUDHandler::s_uRemainingAIDisplayCounter;
// data: 0x01E67CD4
unsigned int Sniper2_Actor_HUDHandler::s_uCached_LocalPlayerSessionKills;
// data: 0x01E67CD8
float Sniper2_Actor_HUDHandler::s_fDeathFadeMenuTimer;
// data: 0x01E67CDC
unsigned int Sniper2_Actor_HUDHandler::s_uSoundType_BuddyDown;
// data: 0x01E67CE0
unsigned int Sniper2_Actor_HUDHandler::s_uSoundType_BuddyDownLoop;
// data: 0x01E67CE4
unsigned int Sniper2_Actor_HUDHandler::s_uSoundType_BuddyRevived;
// data: 0x01E67CF0
float Sniper2_HUD_ShotScoreTracker::s_fDisplayTimer;
// data: 0x01E67CF4
float Sniper2_HUD_ShotScoreTracker::s_fDistanceThreshold;
// data: 0x01E67CF8
float Sniper2_HUD_ShotScoreTracker::s_fMovementSpeedThreshold;
