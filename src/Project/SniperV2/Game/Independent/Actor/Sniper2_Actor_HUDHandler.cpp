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
#include "Core/Sniper2_TacticalNavigation.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Asura_TiledTextureManagement.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_CollisionAvoidance_Controller.h"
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
#include "Knowledge/Sniper2_Knowledge.h"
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
#include "SpecialFX/Pfx/Asura_PFX_System.h"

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
Sniper2_Actor_HUDHandler::Sniper2_Actor_HUDHandler(const Sniper2_ClientEntity_Actor &xClient) : m_fLeft(static_cast<float>(Asura_Viewport::GetWidth()) * Asura_Camera::GetViewingArea()->m_fXOffset),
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
// match: 0x016F3AD0
// Sniper2_Actor_HUDHandler::~Sniper2_Actor_HUDHandler
Sniper2_Actor_HUDHandler::~Sniper2_Actor_HUDHandler()
{
    if (m_pxAwarenessMeterInstance != NULL)
    {
        delete m_pxAwarenessMeterInstance;
        m_pxAwarenessMeterInstance = NULL;
    }
    if (s_pxHUDHandler == NULL || s_pxHUDHandler == this)
    {
        Sniper2_Actor_AwarenessMeter::Release();
        Sniper2_Actor_HUDPromptHandler::Shutdown();
        s_pxHUDHandler = NULL;
        SetHUDEnabled(false, GUIMENU_ID_MAX);
    }
    if (m_pxWaveDescription != NULL)
    {
        delete[] m_pxWaveDescription;
    }
    if (s_iBuddyDownLoopSoundHandle != -1)
    {
        Asura_Sound_Event_System::Stop(s_iBuddyDownLoopSoundHandle, -1.0f, true);
    }
    s_bPlayedDownSound = false;
    s_bPlayedRevivedSound = false;
    s_xRenderedObjectivesCollection.Release();
}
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
    for (unsigned int u = 0; u < 4; u++)
    {
        s_bNoStanceChange[u] = false;
        s_bStance[u] = false;
    }
    s_bNoStanceChange[uStance] = true;

    if (m_fNoStanceChangeIconTimer == 0.0f)
    {
        m_fNoStanceChangeIconTimer = 2.0f;
    }
}

// match: 0x016F3E10
// Sniper2_Actor_HUDHandler::SetStance
void Sniper2_Actor_HUDHandler::SetStance(unsigned int uStance)
{
    bool bCanDisplay = true;
    for (unsigned int u = 0; u < 4; u++)
    {
        s_bStance[u] = false;


        if (s_bNoStanceChange[u])
        {
            bCanDisplay = false;
        }
    }

    if (bCanDisplay)
    {
        s_bStance[uStance] = true;
    }
}
// match: 0x016F3EB0
// Sniper2_Actor_HUDHandler::Update
void Sniper2_Actor_HUDHandler::Update()
{
    m_fWidth = static_cast<float>(Asura_Viewport::GetWidth()) * Asura_Camera::GetViewingArea()->m_fWidth;
    m_fHeight = static_cast<float>(Asura_Viewport::GetHeight()) * Asura_Camera::GetViewingArea()->m_fHeight;
    Sniper2_Actor_HUDPromptHandler::Update();
    if (Sniper2_Settings::IsMultiPlayer())
    {
        if (Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY)
        {
            const int iRemainingHostileAI = Sniper2_Multiplayer_Game::GetRemainingHostileAI();
            if (iRemainingHostileAI <= 0)
            {
                s_bDisplayRemainingEnemies = false;
            }
            else if (iRemainingHostileAI <= static_cast<int>(s_uRemainingAIDisplayCounter))
            {
                s_bDisplayRemainingEnemies = true;
            }
        }
        UpdateIncapacitationAndResuscitation();
        unsigned int uNumKills = Sniper2_PlayerStats_System::GetSessionStats().GetStat(SNIPER2_SD_KILLS);
        UpdatePlayerKillsTicker(uNumKills);
    }
    if (s_bHUDEnabled)
    {
        Sniper2_HUD_ShotScoreTracker::Update();
        if (Asura_Render::GetCutsceneHasCameraControl())
        {
            s_bClosedForCutscene = true;
            SetHUDEnabled(false, GUIMENU_ID_MAX);
        }
        s_bShowNoStanceChangeIcon = m_fNoStanceChangeIconTimer != 0.0f;
        m_fNoStanceChangeIconTimer = Asura_Maths::Max<float>(0.0f, m_fNoStanceChangeIconTimer - Asura_Timers::GetGameTimeSlice());
        if (!s_bShowNoStanceChangeIcon)
        {
            for (unsigned int u = 0; u < 4; u++)
            {
                s_bNoStanceChange[u] = false;
            }
        }
        const Asura_ClientEntity_Objective *pxObjective = Asura_ClientEntity_Objective::FindEntity(Sniper2_Collection_RenderedObjectives::GetCurrentObjective());
        if (pxObjective != NULL && pxObjective->IsEntityActive() && pxObjective->IsReady())
        {
            if (Sniper2_Collection_RenderedObjectives::GetCurrentBreadcrumb() != pxObjective->GetCurrentVolumeMarker())
            {
                RegisterObjectiveIndicatorsForDisplay(true);
                Sniper2_Collection_RenderedObjectives::SetCurrentBreadcrumb(pxObjective->GetCurrentVolumeMarker());
            }
        }
        else
        {
            for (Asura_List_ConstIt<Asura_ClientEntity_Objective> xIt(Asura_ClientEntity_Objective::GetSortedList()); !xIt.Done(); xIt.Next())
            {
                const Asura_ClientEntity_Objective *pxNewObjective = xIt.GetCurrent();
                if (pxNewObjective->HasBreadcrumbs() && pxNewObjective->IsEntityActive() && pxNewObjective->IsReady())
                {
                    Sniper2_Collection_RenderedObjectives::SetCurrentObjective(pxNewObjective->GetGuid());
                }
            }
        }
        if (s_bDisplayWaveDescription)
        {
            s_fWaveDescriptionDisplayTimer += Asura_Timers::GetGameTimeSlice();
            if (s_fWaveDescriptionDisplayTimer >= s_fWaveDescriptionDisplayTime)
            {
                s_bDisplayWaveDescription = false;
            }
        }
        if (s_bDisplayRoundStats)
        {
            s_fRoundStatsDisplayTimer += Asura_Timers::GetGameTimeSlice();
            if (s_fRoundStatsDisplayTimer >= s_fRoundStatsDisplayTime)
            {
                s_bDisplayRoundStats = false;
                s_fRoundStatsDisplayTimer = 0.0f;
            }
        }
    }
    else if (!Asura_Render::GetCutsceneHasCameraControl() && s_bClosedForCutscene)
    {
        s_bClosedForCutscene = false;
        SetHUDEnabled(true, GUIMENU_ID_HUD);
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
    s_fRemainingHealth = m_xOwner.GetHealth() / m_xOwner.GetMaxHealth();
    g_iCurScopeHUDIndex = -1;
    const Sniper2_InventoryWeapon_RangedWeapon *pxCurWeapon = m_xOwner.GetCurrentWeapon();
    if (pxCurWeapon != NULL)
    {
        if (pxCurWeapon->GetWeaponType() != SNIPER2_WT_BINS)
        {
            s_uRemainingAmmoInClip = pxCurWeapon->GetCurrentAmmoQuantity();
            const Sniper2_AmmoType *pxAmmo = pxCurWeapon->GetAmmoTypePtr();
            if (pxAmmo != NULL)
            {
                if (pxAmmo->GetUnlimited())
                {
                    s_uRemainingAmmo = 10000u;
                }
                else
                {
                    s_uRemainingAmmo = pxAmmo->GetAmmoQuantity();
                }
            }
            else
            {
                s_uRemainingAmmo = 0u;
            }
        }
        if (pxCurWeapon->GetWeaponType() == SNIPER2_WT_RIFLE)
        {
            const Sniper2_InventoryWeapon_RangedWeapon *pxCurRifle = pxCurWeapon;
            const Asura_Blueprint *pxWeaponBP = pxCurRifle->GetBlueprint();
            if (pxWeaponBP != NULL)
            {
                g_iCurScopeHUDIndex = pxWeaponBP->GetParameterAsInt(0x1E2CC08F, -1);
            }
            if (pxCurRifle->IsUsing(true) && pxCurRifle->GetCurrentUsageType() == 3u)
            {
                s_bRifleShotFired = true;
            }
            else
            {
                s_bRifleShotFired = false;
            }
            if (s_bRifleShotFired || s_uRemainingAmmoInClip <= 2)
            {
                Sniper2_HUD_Scope::DisplayAmmo(s_uRemainingAmmoInClip <= 2);
            }
        }
    }
    CalculateHUDDisplayConditions();
    const Sniper2_Inventory_Item *pxItem = m_xOwner.GetCurrentItem();
    if (pxItem != NULL)
    {
        s_uRemainingItems = pxItem->GetCurrentQuantity();
        s_wszItemName = pxItem->GetItemName();
        s_uItemImageHash = pxItem->GetItemImageHash();
    }
    else
    {
        s_uRemainingItems = 0u;
        s_wszItemName = NULL;
    }
    Asura_AVector3 xPlayerAimDirection;
    m_xOwner.GetAimDirection(xPlayerAimDirection);
    Asura_Vector_3 xPlayerDirection(xPlayerAimDirection);
    xPlayerDirection.y = 0.0f;
    xPlayerDirection.Normalise();
    Asura_Vector_2 xDir(-xPlayerDirection.x, xPlayerDirection.z);
    s_fPlayerFacingAngle = Asura_Maths::ArcTangent(xDir.x, xDir.y);
    float fCachedObjectiveOffet = s_xRenderedObjectivesCollection.GetCurrentOffset();
    s_xRenderedObjectivesCollection.UpdateRenderedObjective();
    if (s_xRenderedObjectivesCollection.GetCurrentOffset() != fCachedObjectiveOffet)
    {
        s_fObjectiveInfoVisibilityTimer = 0.0f;
    }
    SetObjectiveOffset(s_xRenderedObjectivesCollection.GetCurrentOffset());
    if (s_bDisplayObjectiveInfo || s_bDisplayObjectiveIndicators)
    {
        if (s_fObjectivesDisplayTimer >= s_fCurrentObjectiveIndicatorDisplayTime && s_fCurrentObjectiveIndicatorDisplayTime > 0.0f)
        {
            s_fCurrentObjectiveIndicatorDisplayTime -= Asura_Timers::GetGameTimeSlice();
        }
        else if (s_fCurrentObjectiveIndicatorDisplayTime <= 0.0f || (s_bDisplayObjectiveInfo && !s_xRenderedObjectivesCollection.CanRenderObjectives()))
        {
            s_bDisplayObjectiveInfo = false;
            s_bDisplayObjectiveIndicators = false;
            s_xRenderedObjectivesCollection.Clear();
        }
    }
    if (m_xOwner.IsProned())
    {
        SetStance(1u);
    }
    else if (m_xOwner.IsCrouching())
    {
        SetStance(0u);
    }
    else
    {
        SetStance(2u);
    }
}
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
    const Sniper2_Actor_HeartRateHandler *pxHeartRateHandler = m_xOwner.GetHeartRateHandler();
    if (pxHeartRateHandler != NULL)
    {
        s_bHeartBeat = pxHeartRateHandler->ShouldHeartBeat();
        s_uHeartRate = static_cast<unsigned int>(pxHeartRateHandler->GetHeartRate());

        if (pxHeartRateHandler->CanEmptyLung())
        {
            s_bEmptyLung = true;
        }
        else
        {
            s_bEmptyLung = false;
        }

        const Sniper2_Actor_InputHandler *pxInputHandler = m_xOwner.GetInputHandler();
        if (pxInputHandler != NULL && pxInputHandler->IsScoped() && !s_bEmptyLung)
        {

            if (pxHeartRateHandler->IsHit())
                m_bPulseHealth = true;
        }
        else
        {
            m_bPulseHealth = false;
        }

        if (Sniper2_FrontEnd_InGame::IsScopeMenuOpen(false) && !m_xOwner.IsDead())
        {

            float fBeatsPerSecond = m_xOwner.GetHeartRateHandler()->GetHeartRate() / 60.0f;

            s_fHeartRateAnimTimer += Asura_Timers::GetGameTimeSlice() * fBeatsPerSecond;
            if (s_fHeartRateAnimTimer > 1.0f)
            {
                s_fHeartRateAnimTimer -= 1.0f;
            }
        }
        else if (s_fHeartRateAnimTimer != 0.0f)
        {

            s_fHeartRateAnimTimer = 0.0f;
        }


        if (m_bPulseHealth)
        {
            static float fMaxFlashesPerSecond = 1.5f;
            float fBlinkRate = fMaxFlashesPerSecond;
            float fTime = Asura_Timers::GetLocalScaledTime();

            fBlinkRate = 2.0f * Pi * fBlinkRate;
            float xAngle = fTime * fBlinkRate;

            float fOutput = Asura_Maths::Sine(xAngle);

            if (fOutput >= 0.0f)
            {
                s_bHeartBeatOn = true;
            }
            else
            {
                s_bHeartBeatOn = false;
            }
        }
        else
        {
            s_bHeartBeatOn = true;
        }



        s_bCanEmptyLungModifier = pxHeartRateHandler->CanEmptyLung();
        s_bCanTargetAssistModifier = pxHeartRateHandler->CanTargetAssist();
        s_bCanFocusTimeModifier = pxHeartRateHandler->CanFocusTime();

        if (s_fEmptyLungSaturateAtDuration > 0.0f)
        {
            s_fEmptyLungDurationParametric = Asura_Maths::ClampToRange<float>(pxHeartRateHandler->GetEmptyLungDuration() / s_fEmptyLungSaturateAtDuration, 0.0f, 1.0f);
        }
    }

}
// match: 0x016F53F0
// Sniper2_Actor_HUDHandler::UpdateWind
void Sniper2_Actor_HUDHandler::UpdateWind()
{
    if (Sniper2_Settings::IsWindEnabled() && Sniper2_ClientEntity_Affector_Wind::GetAffectorInstance())
    {
        s_bDisplayWindMeter = true;

        Asura_Vector_3 xWindVelocity(Sniper2_ClientEntity_Affector_Wind::GetVelocity());
        Asura_Vector_3 xWindDirection(xWindVelocity);
        m_fWindSpeedForPlayer = xWindDirection.Normalise();

        Asura_AVector3 xAimDirection;

        m_xOwner.GetAimDirection(xAimDirection);

        Asura_Vector_3 xForward(xAimDirection);
        xForward.y = 0.0f;
        xForward.Normalise();


        Asura_Matrix_3x3 xOri;
        Asura_Maths::OrientationFromDirection(xOri, xForward);


        Asura_Vector_3 xRight(xOri.e11, xOri.e21, xOri.e31);




        float fWindDP = xRight * xWindDirection;
        m_fWindSpeedForPlayer *= fWindDP;

        float fMaxWindSpeed = Sniper2_ClientEntity_Affector_Wind::GetMaxWindSpeed();

        float fHUDWindIndicator = 0.5f;

        if (fMaxWindSpeed > 0.0f)
        {
            fHUDWindIndicator = m_fWindSpeedForPlayer / fMaxWindSpeed;
            fHUDWindIndicator *= 0.5f;
            fHUDWindIndicator += 0.5f;
        }


        s_fWindSpeed = fHUDWindIndicator;



        if (s_fWindSpeed > 0.5)
        {
            s_fWindDirection = 1.0f;
        }
        else if (0.5 > s_fWindSpeed)
        {

            s_fWindDirection = -1.0f;
        }
        else
        {

            s_fWindDirection = 0.0f;
        }
    }
    else
    {
        s_bDisplayWindMeter = false;
    }
}
// match: 0x016F5800
// Sniper2_Actor_HUDHandler::UpdateAwarenessMeterColour
unsigned int Sniper2_Actor_HUDHandler::UpdateAwarenessMeterColour(const Sniper2_ClientEntity_PhysicalObject &xAttacker, float fMaxVisionTimer)
{
    float fWeight = xAttacker.GetCurrentAIVisionTimer(Sniper2_Game_Core::GetPlayerGuid()) / fMaxVisionTimer;
    float fR = 1.0f;
    float fG = Asura_Maths::Lerp(0.0f, 1.0f, fWeight);
    float fB = 0.0f;
    float fA = 1.0f;
    Asura_RGBA xCurrentAwarenessColour(fR, fG, fB, fA);
    return xCurrentAwarenessColour.ToUIntRGBA(false);
} // pdbx: the closing brace's line entry is line 1003
// match: 0x016F5B70
// Sniper2_Actor_HUDHandler::CalculateHUDDisplayConditions
void Sniper2_Actor_HUDHandler::CalculateHUDDisplayConditions()
{
    const Sniper2_Inventory_Item *pxItem = m_xOwner.GetCurrentWeapon();
    if (pxItem != NULL && pxItem->GetItemType() == SNIPER2_INVENTORYITEMTYPE_WEAPON_RANGED)
    {
        const Sniper2_InventoryWeapon_RangedWeapon &xWeapon = *static_cast<const Sniper2_InventoryWeapon_RangedWeapon *>(pxItem);
        if (xWeapon.IsPrimaryWeapon())
        {
            if (s_uRemainingAmmo != 0 || s_uRemainingAmmoInClip != 0)
            {
                if (xWeapon.IsReloading() || xWeapon.IsUsing(false) || s_uRemainingAmmoInClip == 0)
                {
                    s_fWeaponsAndAmmoDisplayTimer = 0.0f;
                    s_bDisplayWeaponsAndAmmo = true;
                }
            }
            else if (xWeapon.IsUsing(false))
            {
                s_fWeaponsAndAmmoDisplayTimer = 0.0f;
                s_bDisplayWeaponsAndAmmo = true;
            }
        }
    }
    pxItem = m_xOwner.GetCurrentItem();
    if (pxItem != NULL)
    {
        if (pxItem->GetItemType() == SNIPER2_INVENTORYITEMTYPE_PROJECTILE)
        {
            if (pxItem->IsUsing(false))
            {
                s_bDisplayWeaponsAndAmmo = true;
            }
        }
    }
    if (s_bDisplayWeaponsAndAmmo && s_fWeaponsAndAmmoDisplayTimer < s_fWeaponsAndAmmoTime)
    {
        s_fWeaponsAndAmmoDisplayTimer += Asura_Timers::GetGameTimeSlice();
        if (s_fWeaponsAndAmmoDisplayTimer >= s_fWeaponsAndAmmoTime)
        {
            s_bDisplayWeaponsAndAmmo = false;
            if (s_uRemainingAmmo != 0 || s_uRemainingAmmoInClip != 0)
            {
                s_fWeaponsAndAmmoDisplayTimer = 0.0f;
            }
        }
    }
    if (s_bDisplayPetalGraph && s_fPetalGraphDisplayTimer < s_fPetalGraphDisplayTime)
    {
        s_fPetalGraphDisplayTimer += Asura_Timers::GetGameTimeSlice();
        if (s_fPetalGraphDisplayTimer >= s_fPetalGraphDisplayTime)
        {
            s_bDisplayPetalGraph = false;
        }
    }
}
// match: 0x016F5DE0
// Sniper2_Actor_HUDHandler::ShouldHudBeDisplayed
bool Sniper2_Actor_HUDHandler::ShouldHudBeDisplayed()
{
    if (!Asura_Render::GetCutsceneHasCameraControl() && !m_xOwner.IsRagdoll() && !Sniper2_Settings::GetIsGameEnding())
    {
        return true;
    }
    else
    {
        return false;
    }
}
// match: 0x016F5E80
// Sniper2_Actor_HUDHandler::HandleObjectiveChanged
void Sniper2_Actor_HUDHandler::HandleObjectiveChanged(const Asura_ClientEntity_Objective *pxObjective, bool bCreated, unsigned int uCurrentState, unsigned int uPreviousState, unsigned int uCurrentValue, unsigned int uPreviousValue)
{
    if (s_xRenderedObjectivesCollection.GetMaximumRenderedObjectives() == 0)
    {
        const Asura_Blueprint *pxHUDBP = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, 0x94FD5E8F);
        ASURA_ASSERT(pxHUDBP, "Cannot access HUD BP when HUDHandler is contructed.");
        if (pxHUDBP != NULL)
        {
            unsigned int uMaxObjectivesDisplayed = pxHUDBP->GetParameterAsUInt(0xA6D89815, 8u);
            s_xRenderedObjectivesCollection.Reserve(uMaxObjectivesDisplayed);

            s_uSoundType_ObjectiveNew = pxHUDBP->GetParameterAsHash(0x4E6C076B, 0u);
            s_uSoundType_ObjectiveComplete = pxHUDBP->GetParameterAsHash(0xD34BA4E, 0u);
            s_uSoundType_ObjectiveFailed = pxHUDBP->GetParameterAsHash(0xFF8F5E92, 0u);
        }
    }






    if (pxObjective->CanDisplay() && (uCurrentState == 1u || uCurrentState == 2u) && !pxObjective->IsUpdatingTimer())
    {
        if (bCreated)
        {
            if (pxObjective->GetObjectiveText() && !pxObjective->IsComplete())
            {

                s_xRenderedObjectivesCollection.AddRenderedObjective(pxObjective, SortObjective, !pxObjective->IsComplete(), false);
            }

            const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(s_uSoundType_ObjectiveNew);
            if (pxEvent != NULL)
            {
                Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
            }
        }
        else
        {
            if (pxObjective->GetObjectiveText())
            {
                bool bNewObjective = false;
                bool bUpdate = false;


                if (uPreviousState == 0u && uCurrentState == 1u)
                {
                    bNewObjective = true;
                }
                else
                {

                    bUpdate = (uCurrentValue != uPreviousValue && uCurrentState != 2u);
                }


                s_xRenderedObjectivesCollection.AddRenderedObjective(pxObjective, SortObjective, bNewObjective, bUpdate);
            }

            const Asura_Sound_Event *pxEvent = NULL;
            if (uCurrentState == 2u)
            {
                pxEvent = Asura_Sound_Event_Storage::FindEvent(s_uSoundType_ObjectiveComplete);
            }
            else if (uCurrentState == 3u)
            {

                pxEvent = Asura_Sound_Event_Storage::FindEvent(s_uSoundType_ObjectiveFailed);
            }
            else
            {
                pxEvent = Asura_Sound_Event_Storage::FindEvent(s_uSoundType_ObjectiveNew);
            }

            if (pxEvent != NULL)
            {
                Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
            }
        }
    }
}
// match: 0x016F6300
// Sniper2_Actor_HUDHandler::HandleObjectiveTimerChanges
void Sniper2_Actor_HUDHandler::HandleObjectiveTimerChanges(const Asura_ClientEntity_Objective *pxObjective, bool bStarted)
{
    if (s_xRenderedObjectivesCollection.GetMaximumRenderedObjectives() == 0)
    {
        const Asura_Blueprint *pxHUDBP = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, 0x94FD5E8F);
        ASURA_ASSERT(pxHUDBP, "Cannot access HUD BP when HUDHandler is contructed.");
        if (pxHUDBP != NULL)
        {
            unsigned int uMaxObjectivesDisplayed = pxHUDBP->GetParameterAsUInt(0xA6D89815, 8u);
            s_xRenderedObjectivesCollection.Reserve(uMaxObjectivesDisplayed);

            s_uSoundType_ObjectiveNew = pxHUDBP->GetParameterAsHash(0x4E6C076B, 0u);
            s_uSoundType_ObjectiveComplete = pxHUDBP->GetParameterAsHash(0xD34BA4E, 0u);
            s_uSoundType_ObjectiveFailed = pxHUDBP->GetParameterAsHash(0xFF8F5E92, 0u);
        }
    }


    if (bStarted)
    {
        if (pxObjective->GetObjectiveText())
        {

            s_xRenderedObjectivesCollection.AddRenderedObjective(pxObjective, SortObjective, false, false);
        }

        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(s_uSoundType_ObjectiveNew);
        if (pxEvent != NULL)
        {
            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
        }
    }
    else
    {

        s_xRenderedObjectivesCollection.FindAndEraseRenderedObjective(pxObjective->GetGuid());

        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(s_uSoundType_ObjectiveFailed);
        if (pxEvent != NULL)
        {
            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
        }
    }
}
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




    m_fWidth = static_cast<float>(Asura_Viewport::GetWidth()) * Asura_Camera::GetViewingArea()->m_fWidth;
    m_fHeight = static_cast<float>(Asura_Viewport::GetHeight()) * Asura_Camera::GetViewingArea()->m_fHeight;
    m_fLeft = static_cast<float>(Asura_Viewport::GetWidth()) * Asura_Camera::GetViewingArea()->m_fXOffset;
    m_fTop = static_cast<float>(Asura_Viewport::GetHeight()) * Asura_Camera::GetViewingArea()->m_fYOffset;
    m_fRight = m_fLeft + m_fWidth;
    m_fBottom = m_fTop + m_fHeight;
}
// match: 0x016F6840
// Sniper2_Actor_HUDHandler::Reset
void Sniper2_Actor_HUDHandler::Reset()
{
} // pdbx: the closing brace's line entry is line 1257
// match: 0x016F6880
// Sniper2_Actor_HUDHandler::GetActorBlueprint
const Asura_Blueprint *Sniper2_Actor_HUDHandler::GetActorBlueprint() const
{
    return Asura_Blueprint_System::GetBlueprintByHashID(0x766161D2, m_xOwner.GetBlueprintHashID());
}
// match: 0x016F6910
// Sniper2_Actor_HUDHandler::GetPlayerBlueprint
const Asura_Blueprint *Sniper2_Actor_HUDHandler::GetPlayerBlueprint() const
{
    return Asura_Blueprint_System::GetBlueprintByHashID(0xE294C1B2, m_xOwner.GetBlueprintHashID());
}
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
    if (bSet)
    {
        if (CanEnableHUD())
        {
            s_bHUDEnabled = true;

            if (uHUDPageToOpen < GUIMENU_ID_MAX)
            {
                Sniper2_FrontEnd_InGame::RequestInGameScreen(uHUDPageToOpen, false);
            }
        }

    }
    else
    {
        s_bHUDEnabled = false;
        Sniper2_FrontEnd_InGame::ReleaseHUDScreen(true, true);
        Sniper2_FrontEnd_InGame::ReleaseScopeScreen(true, false);
        Sniper2_FrontEnd_InGame::ReleaseBinocularsScreen(true, false);
    }
}
// match: 0x016F6B20
// Sniper2_Actor_HUDHandler::CanEnableHUD
bool Sniper2_Actor_HUDHandler::CanEnableHUD()
{
    const bool bBulletCamActive = Sniper2_Game_Core::GetPlayer() && Sniper2_Game_Core::GetPlayer()->IsBulletCamActive();

    return !bBulletCamActive && !Asura_Render::GetCutsceneHasCameraControl() && !Sniper2_Settings::GetIsGameEnding();
}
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
// match: 0x016F7100
// Sniper2_Actor_HUDHandler::AddConsoleVars
void Sniper2_Actor_HUDHandler::AddConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Player.InScope", &s_bInScope);
    Asura_CommandConsole::AddVar(L"Player.LookingThroughBins", &s_bInBinoculars);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ShowNoStanceChangeIcon", &s_bShowNoStanceChangeIcon);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ShowExplosiveTimer", &s_bShowExplosiveTimer);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.CanNotCrouch", &s_bNoStanceChange[0]);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.CanNotProne", &s_bNoStanceChange[1]);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.CanNotStand", &s_bNoStanceChange[2]);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.PlayerIsCrouch", &s_bStance[0]);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.PlayerIsProne", &s_bStance[1]);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.PlayerIsStanding", &s_bStance[2]);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.Enable", &s_bHUDEnabled);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ReticuleScalar", &s_fReticuleScale, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ReticuleOnlyInADS", &g_bOnlyDisplayReiculeInADS);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.RewardPopupTime", &dvs_fRewardPopupTime, 0.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.UsePerTargetAimHelper", &dbg_bUsePerTargetAimHelper);
    Asura_CommandConsole::AddVar(L"SE2.HUD.PlaceBreadcrumbsOnAToggle", &dvs_UseObjectiveDisplayOption1);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.IsAiming", &s_bShowAimingHUD);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.HeartBeat", &s_bHeartBeat);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ShowAimReticule", &s_bShowAimReticule);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.FadeReticuleOnWeaponUse", &s_bFadeReticuleOnWeaponUse);
    Asura_CommandConsole::AddVar(L"Sniper2.HUD.ShowGrenadeIndicator", &s_uShowGrenadeIndicator, 0u, 4u);
    Asura_CommandConsole::AddVar(L"SE2.HUD.EmptyLungPossible", &s_bEmptyLung);
    Asura_CommandConsole::AddVar(L"SE2.HUD.EmptyLungSaturateAtDuration", &s_fEmptyLungSaturateAtDuration, 0.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.EmptyLungDurationParametric", &s_fEmptyLungDurationParametric, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.IsPlayerHitScope", &s_bHitScopeIndicatorActive);
    Asura_CommandConsole::AddVar(L"SE2.HUD.IsPlayerHit", &s_bHitIndicatorActive);
    Asura_CommandConsole::AddVar(L"SE2.HUD.NearMissIndicatorActive", &s_bNearMissIndicatorActive);
    Asura_CommandConsole::AddVar(L"SE2.HUD.PlayerDirection", &s_fPlayerFacingAngle, -Pi, Pi);
    Asura_CommandConsole::AddVar(L"SE2.HUD.WindStrength", &s_fWindSpeed, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.WindDirection", &s_fWindDirection, -Pi, Pi);
    Asura_CommandConsole::AddVar(L"SE2.HUD.RemainingHealth", &s_fRemainingHealth, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.FullHealthRechargeRate", &s_fFullHealthRechargeValue, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.LowHealthRechargeRate", &s_fLowHealthRechargeValue, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayFSFXForHealth", &s_bDisplayFSFXForHealth);
    Asura_CommandConsole::AddVar(L"SE2.HUD.IsHealthRecharging", &s_bHealthRecharge);
    Asura_CommandConsole::AddVar(L"SE2.HUD.AimingAidAlpha", &s_fAimingAidAlpha, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.HeartBeatOn", &s_bHeartBeatOn);
    Asura_CommandConsole::AddVar(L"SE2.HUD.HeartRateAnimTimer", &s_fHeartRateAnimTimer, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.ResuscitationProgress", &s_fResuscitationProgress, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayWeaponsAndAmmo", &s_bDisplayWeaponsAndAmmo);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayPetalGraph", &s_bDisplayPetalGraph);
    Asura_CommandConsole::AddVar(L"SE2.HUD.NextItemPressedModifier", &s_bDisplayNextItemModifier);
    Asura_CommandConsole::AddVar(L"SE2.HUD.PreviousItemPressedModifier", &s_bDisplayPreviousItemModifier);
    Asura_CommandConsole::AddVar(L"SE2.HUD.RiflePressedModifier", &s_bDisplayRifleModifier);
    Asura_CommandConsole::AddVar(L"SE2.HUD.NextWeaponPressedModifier", &s_bDisplayWeaponModifier);
    InitialiseNoiseMeterVars();
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayAwarenessMeter", &s_bShowAwareness);
    Asura_CommandConsole::AddVar(L"SE2.HUD.AwarenessRenderOverride", &g_bOverrideHUDRender);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Helper.IncludeRadius", &s_fHelperIncludeRadius, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Helper.ExcludeRadius", &s_fHelperExcludeRadius, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Helper.FadeInTime", &s_fHelperFadeTime, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.RotateAwarenessMeterWithCamera", &s_bRotateAwarenessMeterWithCamera);
    Asura_CommandConsole::AddVar(L"SE2.HUD.IconRenderOverride", &s_bIconRenderOverride);
    Asura_CommandConsole::AddVar(L"SE2.HUD.BuddyIsIncap", &s_bBuddyIncapModifier);
    Asura_CommandConsole::AddVar(L"SE2.HUD.RemainingAmmoInClipVar", &s_uRemainingAmmoInClip, 0u, 0x7FFFFFFF);
    Asura_CommandConsole::AddVar(L"SE2.HUD.RemainingAmmoVar", &s_uRemainingAmmo, 0u, 0x7FFFFFFF);
    Asura_CommandConsole::AddVar(L"SE2.HUD.ScopeIndex", &g_iCurScopeHUDIndex, -1, 0x7FFFFFFF);
    Asura_CommandConsole::AddVar(L"SE2.HUD.ShowBulletDropMarker", &s_bShowBulletDropMarker);
    Asura_CommandConsole::AddVar(L"SE2.HUD.RemainingItemCount", &s_uRemainingItems, 0u, 100u);
    Asura_CommandConsole::AddVar(L"SE2.HUD.CanEmptyLung", &s_bCanEmptyLungModifier);
    Asura_CommandConsole::AddVar(L"SE2.HUD.CanTargetAssist", &s_bCanTargetAssistModifier);
    Asura_CommandConsole::AddVar(L"SE2.HUD.CanFocusTime", &s_bCanFocusTimeModifier);
    Asura_CommandConsole::AddVar(L"SE2.HUD.ObjectiveOffset", &s_fObjectiveOffset, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DeathFadeTimer", &s_fDeathFadeMenuTimer, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplaySearchProgressBar", &s_bDisplaySearchProgressBar);
    Asura_CommandConsole::AddVar(L"SE2.HUD.SearchProgress", &s_fSearchProgress, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.CarryingPart", &s_bCarryingPart);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayWaveDescription", &s_bDisplayWaveDescription);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayRoundStats", &s_bDisplayRoundStats);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayRemainingEnemies", &s_bDisplayRemainingEnemies);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayBleedoutTimer", &s_bDisplayBleedoutTimer);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayResusitationProgress", &s_bDisplayResuscitationProgress);
    Asura_CommandConsole::AddVar(L"SE2.HUD.RifleShotFired", &s_bRifleShotFired);
    Asura_CommandConsole::AddVar(L"SE2.HUD.RifleZoomToggled", &s_bRifleZoomToggled);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayWindMeter", &s_bDisplayWindMeter);
    Asura_CommandConsole::AddVar(L"SE2.HUD.DisplayShotScore", &s_bDisplayShotScore);
    Asura_CommandConsole::AddVar(L"SE2.HUD.WaveNumber", &s_iWaveNumber, 0, 9999);
    Asura_CommandConsole::AddVar(L"SE2.HUD.WaveCountdownTimer", &s_fWaveCountdownTimer, 0.0f, 9999.9f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.WaveComplete", &s_bWaveComplete);
    Asura_CommandConsole::AddVar(L"SE2.HUD.LocalPlayerKillsChanged", &s_bLocalPlayerSessionKillsChanged);
    Sniper2_Actor_AwarenessMeter::AddVariables();
    Sniper2_Actor_HUDPromptHandler::AddVars();
}
// match: 0x016F79F0
// Sniper2_Actor_HUDHandler::InitialiseNoiseMeterVars
void Sniper2_Actor_HUDHandler::InitialiseNoiseMeterVars()
{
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
    if (bInterrogate || bHelp)
    {
        return true;
    }
    else
    {
        Asura_CommandConsole::Printf(L"%d", s_uHeartRate);
        return true;
    }
}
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
    if (!bInterrogate && !bHelp)
    {
        if (s_uItemImageHash != 0u)
        {

            const Asura_TiledTextureInfo *pxTileInfo = Asura_TiledTextureManagement::GetTileInfoByHash(s_uItemImageHash);
            if (pxTileInfo != NULL)
            {
                Asura_GUIMenu_ImageDesc xImageDesc(*pxTileInfo);
                Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementCallback(xImageDesc);
            }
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
// match: 0x016F8130
// Sniper2_Actor_HUDHandler::RenderAimingAid
void Sniper2_Actor_HUDHandler::RenderAimingAid() const
{
    Asura_GUIMenu_Element_Image *pxImageAimingAid = static_cast<Asura_GUIMenu_Element_Image *>(Sniper2_FrontEnd_InGame::GetGUIMenuElement(AIMING_AID_RETICLE, 2u, false, true));
    if (pxImageAimingAid != NULL)
    {
        if (dbg_bUsePerTargetAimHelper)
        {
            AimHelperCollection::ConstIterator xIt = m_xAimHelpers.BeginIteration();
            while (xIt.IsValid())
            {
                AimHelperEntity *pxHelper = xIt.GetData();
                if (pxHelper != NULL)
                {
                    Asura_Bounding_Rectangle xBounds;
                    float fSize = static_cast<float>(Asura_Viewport::GetHeight()) / 20.0f / (pxHelper->m_fActiveFactor + 0.1f) * 1.1f;
                    xBounds.Set(pxHelper->m_xScreenPos.x - fSize, pxHelper->m_xScreenPos.y - fSize, pxHelper->m_xScreenPos.x + fSize, pxHelper->m_xScreenPos.y + fSize);
                    if (pxHelper->m_bPrimary)
                    {
                        pxImageAimingAid->SetColour(1.0f, 0.5f, 0.5f, pxHelper->m_fActiveFactor);
                    }
                    else
                    {
                        pxImageAimingAid->SetColour(1.0f, 0.8f, 0.8f, pxHelper->m_fActiveFactor * 0.5f);
                    }
                    pxImageAimingAid->Render(0u, xBounds);
                }
                xIt.Next();
            }
        }
        else
        {
            const Asura_Blueprint *pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();
            bool bEnabled = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxWeaponDiff, 0xFFA2A28, true);
            if (bEnabled)
            {
                const Sniper2_Actor_HeartRateHandler *pxHeartRateHandler = m_xOwner.GetHeartRateHandler();
                if ((pxHeartRateHandler != NULL && pxHeartRateHandler->GetTargetAssist()) || s_bShowBulletDropMarker)
                {
                    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = m_xOwner.GetCurrentWeapon();
                    if (pxWeapon != NULL)
                    {
                        Asura_Vector_3 xImpactPos(pxWeapon->GetFirstImpact());
                        if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xImpactPos, true) && xImpactPos.z > 0.0f)
                        {
                            Asura_Bounding_Rectangle xBounds;
                            float fSize = static_cast<float>(Asura_Viewport::GetHeight()) / 100.0f;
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
// match: 0x016F8680
// Sniper2_Actor_HUDHandler::GetMaxVisionTimerForAI
float Sniper2_Actor_HUDHandler::GetMaxVisionTimerForAI(const Sniper2_ClientEntity_PhysicalObject &xAttacker)
{
    const Asura_Blueprint *pxVisionBlueprint = NULL;
    unsigned int uParameterID = 0u;
    float fMaxAIVisionTimer = 0.0f;
    if (xAttacker.GetBlueprint())
    {
        switch (xAttacker.GetCurrentAlertState())
        {
            case SNIPER2_ALERT_STATE_PASSIVE:
            {
                uParameterID = 0xCDB1A9A7;
                break;
            }
            case SNIPER2_ALERT_STATE_SUSPICIOUS:
            {
                uParameterID = 0xA847B0DD;
                break;
            }
            case SNIPER2_ALERT_STATE_ALERT:
            {
                uParameterID = 0xCFFD63DC;
                break;
            }
            case SNIPER2_ALERT_STATE_AGGRESSIVE:
            {
                uParameterID = 0xE4B09184;
                break;
            }
            default:
            {
                break;
            }
        }
        unsigned int uBlueprintHash = xAttacker.GetBlueprint()->GetParameterAsHash(uParameterID, 0u);
        pxVisionBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC28, uBlueprintHash);
    }
    if (pxVisionBlueprint != NULL)
    {
        fMaxAIVisionTimer = pxVisionBlueprint->GetParameterAsFloat(0x2666301A, 2.0f);
    }
    return fMaxAIVisionTimer;
}
// match: 0x016F8800
// Sniper2_Actor_HUDHandler::RegisterObjectiveInfoForDisplay
void Sniper2_Actor_HUDHandler::RegisterObjectiveInfoForDisplay()
{
    if (s_pxHUDHandler != NULL)
    {

        Asura_List_ConstIt<Asura_ClientEntity_Objective> xIt(Asura_ClientEntity_Objective::GetSortedList());

        for (; !xIt.Done(); xIt.Next())
        {
            const Asura_ClientEntity_Objective *pxObjective = xIt.GetCurrent();

            if (pxObjective != NULL && pxObjective->CanDisplay())
            {
                if (pxObjective->IsEntityActive() && pxObjective->IsReady() && pxObjective->GetObjectiveText())
                {

                    s_xRenderedObjectivesCollection.AddRenderedObjective(pxObjective, SortObjective, false, false);
                }
            }
            else
            {
                RegisterObjectiveIndicatorsForDisplay(false);
            }
        }

        DisplayWeaponsAndAmmo();
    }
}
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
    if (s_pxHUDHandler != NULL)
    {

        s_bDisplayObjectiveIndicators = true;

        s_fCurrentObjectiveIndicatorDisplayTime = s_fObjectivesDisplayTimer;

        if (bResetInfoDisplay && s_xRenderedObjectivesCollection.GetNumberOfRenderedObjectives() > 0)
        {
            s_xRenderedObjectivesCollection.ResetTimerAtIndex(0);
        }
    }
}
// match: 0x016F8AE0
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveTimer
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveTimer(int iValue, bool bInterrogate, bool bHelp)
{
    if (!bInterrogate && !bHelp)
    {
        for (Asura_List_ConstIt<Asura_ClientEntity_Objective> xIt(Asura_ClientEntity_Objective::GetSortedList()); !xIt.Done(); xIt.Next())
        {
            const Asura_ClientEntity_Objective *pxObjective = xIt.GetCurrent();
            if (pxObjective != NULL && pxObjective->IsEntityActive() && pxObjective->IsReady() && pxObjective->IsUpdatingTimer())
            {
                int iMinutes = Asura_Maths::FloatToInt_Chop(pxObjective->GetUpdatedTime() / 60.0f);
                int iSeconds = Asura_Maths::FloatToInt_Chop(pxObjective->GetUpdatedTime() - (iMinutes * 60));
                Asura_CommandConsole::Printf(L"%02d:%02d", iMinutes, iSeconds);
                return true;
            }
            else
            {
                Asura_CommandConsole::PrintRaw(L"");
            }
        }
    }
    return false;
}
// match: 0x016F8D20
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveInfo
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderObjectiveInfo(int iValue, bool bInterrogate, bool bHelp)
{
    if ((!bInterrogate || bHelp) && s_pxHUDHandler != NULL && s_bDisplayObjectiveInfo)
    {

        if (static_cast<unsigned int>(iValue) < s_xRenderedObjectivesCollection.GetNumberOfRenderedObjectives())
        {

            const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *pxSniper2_Objective = s_xRenderedObjectivesCollection.FindRenderedObjective(iValue);

            if (pxSniper2_Objective != NULL)
            {
                return pxSniper2_Objective->Render();
            }
        }
        else
        {
            return false;
        }
    }

    return false;
}
// match: 0x016F8DE0
// Sniper2_Actor_HUDHandler::ConsoleCmd_CanRenderObjectiveInfoForHUD
bool Sniper2_Actor_HUDHandler::ConsoleCmd_CanRenderObjectiveInfoForHUD(int iValue, bool bInterrogate, bool bHelp)
{
    if ((!bInterrogate || bHelp) && s_pxHUDHandler != NULL && s_bDisplayObjectiveInfo)
    {
        if (static_cast<unsigned int>(iValue) < s_xRenderedObjectivesCollection.GetNumberOfRenderedObjectives())
        {
            const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *pxSniper2_Objective = s_xRenderedObjectivesCollection.FindRenderedObjective(iValue);
            if (pxSniper2_Objective != NULL)
            {
                if (iValue > static_cast<int>(s_fObjectiveOffset) * -1)
                {
                    s_fObjectiveInfoVisibilityTimer += Asura_Timers::GetGameTimeSlice();
                    if (s_fObjectiveInfoVisibilityTimer >= s_fMaxObjectiveInfoVisibilityTime)
                    {
                        Asura_CommandConsole::Printf(L"1");
                        return true;
                    }
                }
                else
                {
                    Asura_CommandConsole::Printf(L"1");
                    return true;
                }
            }
        }
    }
    Asura_CommandConsole::Printf(L"0");
    return true;
}
// match: 0x016F8F10
// Sniper2_Actor_HUDHandler::Visibility_ObjectiveIsTimed
bool Sniper2_Actor_HUDHandler::Visibility_ObjectiveIsTimed(int iValue, bool bInterrogate, bool bHelp)
{
    if ((!bInterrogate || bHelp) && s_pxHUDHandler != NULL)
    {
        Asura_List_ConstIt<Asura_ClientEntity_Objective> xIt(Asura_ClientEntity_Objective::GetSortedList());

        for (; !xIt.Done(); xIt.Next())
        {
            const Asura_ClientEntity_Objective *pxObjective = xIt.GetCurrent();

            if (pxObjective != NULL && pxObjective->IsEntityActive() && pxObjective->IsReady())
            {
                if (pxObjective->IsUpdatingTimer())
                {
                    Asura_CommandConsole::Printf(L"1");
                }
                else
                {
                    Asura_CommandConsole::Printf(L"0");
                }
                return true;
            }
            else
            {
                Asura_CommandConsole::Printf(L"0");
            }
        }
    }

    return false;
}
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
    if (!bInterrogate && !bHelp && s_pxHUDHandler != NULL)
    {
        if (uElementIndex != 0u)
        {
            return false;
        }
        if (s_pxHUDHandler->m_wszRewardPopupProgress)
        {
            Asura_CommandConsole::Printf(L"%s", s_pxHUDHandler->m_wszRewardPopupProgress);
        }
        else
        {
            Asura_CommandConsole::Printf(L"");
        }
    }


    return true;
}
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
// match: 0x016F9740
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWaveDescriptionImage
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWaveDescriptionImage(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate && s_pxHUDHandler != NULL)
    {
        const unsigned int uDescriptionCount = s_pxHUDHandler->m_uDescriptionsCount;
        const Enemy_Description *pxDescriptionList = s_pxHUDHandler->m_pxWaveDescription;
        if (pxDescriptionList != NULL && uValue < uDescriptionCount)
        {
            const Asura_Blueprint *pxActorBP = pxDescriptionList[uValue].GetBlueprint();
            if (pxActorBP != NULL)
            {
                const unsigned int uWaveDesriptionImage = pxActorBP->GetParameterAsHash(0xD193B392, 0u);
                if (uWaveDesriptionImage != 0)
                {
                    Asura_GUIMenu_ImageDesc xImageDesc(Asura_Texture_Management::GetIndexFromHashID(uWaveDesriptionImage));
                    Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementCallback(xImageDesc);
                }
            }
        }
    }
    return true;
}
// match: 0x016F9880
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWaveDescriptionCount
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWaveDescriptionCount(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate && s_pxHUDHandler != NULL)
    {
        const unsigned int uDescriptionCount = s_pxHUDHandler->m_uDescriptionsCount;
        const Enemy_Description *pxDescriptionList = s_pxHUDHandler->m_pxWaveDescription;

        if (pxDescriptionList != NULL && uValue < uDescriptionCount)
        {
            const unsigned int uCount = pxDescriptionList[uValue].m_uEnemyCount;

            Asura_CommandConsole::Printf(L"%u", uCount);
        }
    }

    return true;
}
// match: 0x016F9940
// Sniper2_Actor_HUDHandler::ConsoleCmd_CanDisplayEnemyDescription
bool Sniper2_Actor_HUDHandler::ConsoleCmd_CanDisplayEnemyDescription(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate && s_pxHUDHandler != NULL)
    {
        const unsigned int uDescriptionCount = s_pxHUDHandler->m_uDescriptionsCount;
        Asura_CommandConsole::Printf(uValue < uDescriptionCount ? L"1" : L"0");
    }


    return true;
}
// match: 0x016F99F0
// Sniper2_Actor_HUDHandler::ConsoleCmd_DisplayRemainingEnemies
bool Sniper2_Actor_HUDHandler::ConsoleCmd_DisplayRemainingEnemies(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate)
    {
        if (Sniper2_Settings::IsMultiPlayer() && Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_KILL_TALLY)
        {
            const int iRemainingEnemies = Sniper2_Multiplayer_Game::GetRemainingHostileAI();
            if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0xA3B3AFAF) && iRemainingEnemies > 0)
            {
                const wchar_t *szString = NULL;
                szString = Asura_HashedLocalisedText::GetString(0x33155F, 0xA3B3AFAF);
                Asura_CommandConsole::Printf(szString, iRemainingEnemies);
            }
            else
            {
                Asura_CommandConsole::PrintRaw(L"");
            }
        }
    }
    return true;
}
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


// match: 0x016F9BE0
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWeaponInSlot
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderWeaponInSlot(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate && s_pxHUDHandler != NULL && s_bDisplayPetalGraph)
    {
        const unsigned int uWeaponHash = s_pxHUDHandler->m_xOwner.GetWeaponInSlot(static_cast<SNIPER2_WEAPON_SLOT>(uValue));
        if (uWeaponHash != 0)
        {
            if (s_pxHUDHandler->m_xOwner.GetInventorySystem())
            {
                const Sniper2_Inventory_Item *pxWeapon = s_pxHUDHandler->m_xOwner.GetInventorySystem()->GetItem(uWeaponHash);
                if (pxWeapon != NULL)
                {
                    const Asura_TiledTextureInfo *pxTileInfo = Asura_TiledTextureManagement::GetTileInfoByHash(pxWeapon->GetItemImageHash());
                    if (pxTileInfo != NULL)
                    {
                        Asura_GUIMenu_ImageDesc xImageDesc(*pxTileInfo);
                        Asura_GUIMenu_Element_Image::ImagePopulationCallback(xImageDesc);
                    }
                }
            }
        }
        else
        {
            unsigned int uNoWeaponImageHash = 0u;
            switch (uValue)
            {
                case 0:
                case 2:
                {
                    uNoWeaponImageHash = 0xF7A4D9DB;
                    break;
                }
                case 1:
                {
                    uNoWeaponImageHash = 0x854A3C1B;
                }
            }
            const Asura_TiledTextureInfo *pxTileInfo = Asura_TiledTextureManagement::GetTileInfoByHash(uNoWeaponImageHash);
            if (pxTileInfo != NULL)
            {
                Asura_GUIMenu_ImageDesc xImageDesc(*pxTileInfo);
                Asura_GUIMenu_Element_Image::ImagePopulationCallback(xImageDesc);
            }
        }
    }
    return true;
}
// match: 0x016F9E30
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderShotScoreInfo
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderShotScoreInfo(bool bHelp)
{
    if (!bHelp && s_pxHUDHandler != NULL && s_bDisplayShotScore)
    {
        wchar_t szShotString[256];
        szShotString[0] = L'\0';
        Sniper2_HUD_ShotScoreTracker::GetQualifiedShotString(szShotString, Sniper2_HUD_ShotScoreTracker::s_xQualifiedShotResult);
        if (szShotString != NULL)
        {
            Asura_CommandConsole::Printf(szShotString);
        }
    }
    return true;
}
// match: 0x016F9F30
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderShotScore
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderShotScore(bool bHelp)
{
    if (!bHelp && s_pxHUDHandler != NULL && s_bDisplayShotScore && Sniper2_HUD_ShotScoreTracker::GetQualifiedShotResult())
    {
        Asura_CommandConsole::Printf(Asura_HashedLocalisedText::GetString(0x33155F, 0x3E217839), Sniper2_HUD_ShotScoreTracker::GetQualifiedShotResult()->m_fScore);
    }


    return true;
}
// match: 0x016FA020
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderBleedoutTimer
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderBleedoutTimer(unsigned int uValue, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate)
    {
        int iMinutes = Asura_Maths::FloatToInt_Chop(s_fIncapacitatedTime / 60.0f);
        int iSeconds = Asura_Maths::FloatToInt_Chop(s_fIncapacitatedTime - static_cast<float>(iMinutes * 60));
        Asura_CommandConsole::Printf(L"%02d:%02d", iMinutes, iSeconds);
    }

    return true;

}
// match: 0x016FA0F0
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderCoopAmmoIndicators
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderCoopAmmoIndicators(bool bHelp)
{
    if (bHelp) return true;

    if (Sniper2_Settings::IsCoop() && s_pxHUDHandler != NULL)
    {
        Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_Pickup> xIt(Sniper2_ClientEntity_Pickup::GetList(), true);
        while (!xIt.Done())
        {
            const Sniper2_ClientEntity_Pickup *pxPickup = xIt.GetCurrent();
            xIt.Next();
            const float fDistance = (pxPickup->GetCurrentPosition() - s_pxHUDHandler->m_xOwner.GetCurrentPosition()).Magnitude();
            const bool bIsRGP = pxPickup->GetWeaponType() == SNIPER2_WT_RPG || pxPickup->GetAmmoBPHash() == 0x1B9E9;
            if ((fDistance <= s_fCoopAmmoIndicatorFar || bIsRGP) && pxPickup->IsEntityActive() && !pxPickup->WasDropped() && !pxPickup->GetCollected())
            {
                Asura_Bounding_Box xPhysicsBox;
                pxPickup->GetRenderAABB(xPhysicsBox);
                if (Asura_Camera::IsAABBInFrustum(xPhysicsBox))
                {
                    STORED_WIDGETS uWidget = bIsRGP ? COOP_AMMO_INDICATOR_PANZ : COOP_AMMO_INDICATOR;
                    Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(uWidget, 8u, false, true);
                    if (pxRootObject != NULL && pxRootObject->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE)
                    {
                        Asura_GUIMenu_Element_Image *pxIndicator = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);
                        Asura_Vector_3 xExtents = xPhysicsBox.CalculateExtents();
                        Asura_Vector_3 xPosition = xPhysicsBox.CalculateCentre();
                        xPosition.y -= xExtents.y;
                        Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xPosition);
                        xPosition.x -= pxIndicator->GetScaledWorldBounds().GetWidth() * 0.5f;
                        xPosition.y -= pxIndicator->GetScaledWorldBounds().GetHeight() * 0.5f;
                        float fAlpha = 1.0f;
                        if (fDistance <= s_fCoopAmmoIndicatorNear)
                        {
                            float fRange = s_fCoopAmmoIndicatorNear - 2.0f;
                            float fDelta = s_fCoopAmmoIndicatorNear - fDistance;
                            fAlpha = 1.0f - (fDelta / fRange);
                        }
                        pxIndicator->SetColour(pxIndicator->GetColour().m_fR, pxIndicator->GetColour().m_fG, pxIndicator->GetColour().m_fB, fAlpha);
                        pxIndicator->Reposition(xPosition.x, xPosition.y);
                        pxIndicator->Render(0u, pxIndicator->GetScaledWorldBounds());
                    }
                }
            }
        }
        Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_AmmoMarker> xIter(Sniper2_ClientEntity_AmmoMarker::GetList(), true);
        while (!xIter.Done())
        {
            const Sniper2_ClientEntity_AmmoMarker *pxAmmoMarker = xIter.GetCurrent();
            xIter.Next();
            Asura_Vector_3 xPosition = pxAmmoMarker->GetPosition();
            float fDistance = (xPosition - s_pxHUDHandler->m_xOwner.GetCurrentPosition()).Magnitude();
            if (fDistance > s_fCoopAmmoIndicatorFar && pxAmmoMarker->IsEntityActive() && Asura_Camera::IsSphereInFrustum(xPosition, 0.0f))
            {
                Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(COOP_AMMO_INDICATOR, 8u, false, true);
                if (pxRootObject != NULL && pxRootObject->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE)
                {
                    Asura_GUIMenu_Element_Image *pxIndicator = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);
                    Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xPosition);
                    xPosition.x -= pxIndicator->GetScaledWorldBounds().GetWidth() * 0.5f;
                    xPosition.y -= pxIndicator->GetScaledWorldBounds().GetHeight() * 0.5f;
                    pxIndicator->Reposition(xPosition.x, xPosition.y);
                    pxIndicator->Render(0u, pxIndicator->GetScaledWorldBounds());
                }
            }
        }
    }
    return true;
}
// match: 0x016FAC40
// Sniper2_Actor_HUDHandler::RenderScopeHitIndicators
void Sniper2_Actor_HUDHandler::RenderScopeHitIndicators()
{
    if (s_pxHUDHandler != NULL)
    {
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> > xIter = s_pxHUDHandler->m_xHitIndicators.BeginIteration();
        while (!xIter.IsDone())
        {
            Sniper2_Hit_Indicator &xIndicator = xIter.GetData();
            xIter.Next();
            Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(SCOPE_HIT_INDICATOR, 2u, false, true);
            if (pxRootObject != NULL && pxRootObject->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE)
            {
                Asura_GUIMenu_Element_Image *pxImageElement = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);
                pxImageElement->SetRotation(xIndicator.m_fDamageAngle);
                pxImageElement->Render(0u, pxImageElement->GetScaledWorldBounds());
            }
        }
    }
}
// match: 0x016FADB0
// Sniper2_Actor_HUDHandler::OpenRewardPopup
bool Sniper2_Actor_HUDHandler::OpenRewardPopup(const wchar_t *wszName, float fProgress, float fTarget)
{
    if (s_bDisplayShotScore)
    {
        return false;
    }
    m_fRewardPopupTimer = dvs_fRewardPopupTime;
    m_wszRewardPopupName = wszName;

    Asura_PrintfToBfr(m_wszRewardPopupProgress, L"%.1f / %.1f", 32u, true, fProgress, fTarget);
    return true;
}
// match: 0x016FAE70
// Sniper2_Actor_HUDHandler::OpenRewardPopup
bool Sniper2_Actor_HUDHandler::OpenRewardPopup(const wchar_t *wszName, unsigned int uProgress, unsigned int uTarget)
{

    if (s_bDisplayShotScore)
    {
        return false;
    }
    m_fRewardPopupTimer = dvs_fRewardPopupTime;
    m_wszRewardPopupName = wszName;

    Asura_PrintfToBfr(m_wszRewardPopupProgress, L"%u / %u", 32u, true, uProgress, uTarget);
    return true;
}
// match: 0x016FAF20
// Sniper2_Actor_HUDHandler::RenderAwarenessMeter
void Sniper2_Actor_HUDHandler::RenderAwarenessMeter()
{
    const Asura_Blueprint *pxTacticalDiff = Sniper2_Settings::GetDifficultyBPTactical();
    bool bEnabled = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxTacticalDiff, 0x58178130, true);
    if (!bEnabled)
    {
        s_bShowAwareness = false;
    }
    if (s_bShowAwareness && bEnabled)
    {
        if (!m_xOwner.IsIncapacitated() && m_xOwner.GetActorCamera() && m_xOwner.GetActorCamera()->GetCurrentMode() != Sniper2_Actor_Camera::FIRST_PERSON_CAM)
        {
            if (m_pxAwarenessMeterInstance != NULL && m_pxAwarenessMeterInstance->GetAnimation())
            {
                Asura_Vector_3 xPosition(m_xOwner.GetCurrentPosition());
                switch (m_xOwner.GetStance(false))
                {
                    default:
                    {
                        xPosition.y -= s_fAwarenessMeterOffset_Standing;
                        break;
                    }
                    case SNIPER2_CROUCH:
                    {
                        xPosition.y -= s_fAwarenessMeterOffset_Crouched;
                        break;
                    }
                    case SNIPER2_PRONE:
                    {
                        xPosition.y -= s_fAwarenessMeterOffset_Prone;
                        break;
                    }
                }
                Asura_Matrix_3x3 xOri;
                xOri.Identity();
                Asura_Vector_3 xCameraDirection(m_xOwner.GetActorCamera()->GetCameraDirection());
                if (s_bRotateAwarenessMeterWithCamera)
                {
                    Asura_Vector_3 xDirection(xCameraDirection);
                    xDirection.y = 0.0f;
                    xDirection.Normalise();
                    Asura_Vector_3 xAxis;
                    xAxis.x = m_xOwner.GetActorCamera()->GetCameraOrientation().e11;
                    xAxis.y = 0.0f;
                    xAxis.z = m_xOwner.GetActorCamera()->GetCameraOrientation().e31;
                    xAxis.Normalise();
                    float fDot = xCameraDirection * xDirection;
                    float fCameraAngle = Asura_Maths::RadToDeg(Asura_Maths::ArcCosine(fDot));
                    if (fCameraAngle >= s_fMaxCameraAngleBeforeInterp && xCameraDirection.y <= 0.0f)
                    {
                        if (s_fAwarenessMeterAngle != s_fMaxAwarenessMeterAngle)
                        {
                            if (s_fAwarenessMeterInterTimer < s_fAwarenessMeterInterTime)
                            {
                                s_fAwarenessMeterInterTimer += Asura_Timers::GetGameTimeSlice();
                                float fTimeDelta = s_fAwarenessMeterInterTimer / s_fAwarenessMeterInterTime;
                                s_fAwarenessMeterAngle = s_fMaxAwarenessMeterAngle * fTimeDelta;
                                if (s_fAwarenessMeterAngle > s_fMaxAwarenessMeterAngle)
                                {
                                    s_fAwarenessMeterAngle = s_fMaxAwarenessMeterAngle;
                                }
                            }
                        }
                    }
                    else if (fCameraAngle <= s_fMinCameraAngleBeforeInterp)
                    {
                        if (s_fAwarenessMeterAngle != 0.0f)
                        {
                            if (s_fAwarenessMeterInterTimer > 0.0f)
                            {
                                s_fAwarenessMeterInterTimer -= Asura_Timers::GetGameTimeSlice();
                                float fTimeDelta = s_fAwarenessMeterInterTimer / s_fAwarenessMeterInterTime;
                                s_fAwarenessMeterAngle = s_fMaxAwarenessMeterAngle * fTimeDelta;
                                if (s_fAwarenessMeterAngle < 0.0f)
                                {
                                    s_fAwarenessMeterAngle = 0.0f;
                                }
                            }
                        }
                    }
                    float fAngle = Asura_Maths::DegToRad(-s_fAwarenessMeterAngle);
                    Asura_Quat xOrientation;
                    xOrientation.FromRotation(fAngle, xAxis);
                    xOrientation.ToMatrix(xOri);
                }
                Asura_MaterialResponse_System::SetMaterialProjectContextCallback(Sniper2_PlatformStencilSetup::MaterialContextCallback);
                Sniper2_PlatformStencilSetup::PrepareForAwarenessMeterRendering();
                Sniper2_PlatformStencilSetup::SetRenderingPlayer(true);
                m_xOwner.GetAnimation()->Render(0u, 0xFFFFFFFF);
                Sniper2_PlatformStencilSetup::SetRenderingPlayer(false);
                m_pxAwarenessMeterInstance->SetNewPosAndOri(xPosition, xOri);
                Sniper2_PlatformStencilSetup::SetRenderingAwarenessMode(Sniper2_PlatformStencilSetup::PHASE_PLAYERMASKED);
                m_pxAwarenessMeterInstance->Render(0xFFFFFFFF);
                Sniper2_PlatformStencilSetup::SetRenderingAwarenessMode(Sniper2_PlatformStencilSetup::PHASE_NORMAL);
                m_pxAwarenessMeterInstance->Render(0xFFFFFFFF);
                Sniper2_PlatformStencilSetup::SetRenderingAwarenessMode(Sniper2_PlatformStencilSetup::PHASE_NONE);
                Sniper2_PlatformStencilSetup::FinishAwarenessMeterRendering();
                Asura_MaterialResponse_System::SetMaterialProjectContextCallback(NULL);
            }
        }
    }
}
// match: 0x016FB970
// Sniper2_Actor_HUDHandler::RenderBuddyPosition
void Sniper2_Actor_HUDHandler::RenderBuddyPosition()
{
    if (Sniper2_Settings::IsCoop())
    {
        Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(BUDDY_POSITION_GROUP, 8u, false, true);
        if (pxRootObject != NULL && pxRootObject->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM)
        {
            const Asura_GUIMenu_Element_Custom *pxCustomElement = static_cast<Asura_GUIMenu_Element_Custom *>(pxRootObject);
            Asura_Bounding_Rectangle xScreenBounds = pxCustomElement->GetScaledWorldBounds();
            Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_PlayerInfo> xIt(Sniper2_ClientEntity_PlayerInfo::GetList(), true);
            while (!xIt.Done())
            {
                const Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = xIt.GetCurrent();
                xIt.Next();
                if (!Sniper2_Game_Core::IsLocalPlayer(pxPlayerInfo->GetGuid()))
                {
                    const Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(pxPlayerInfo->GetPuppetGuid());
                    if (pxPlayer != NULL && pxPlayer->GetControllingPhysicsObjectHandler() && pxPlayer->GetControllingPhysicsObjectHandler()->GetPhysicsObject() && pxPlayer->GetControllingPhysicsObjectHandler()->GetPhysicsObject() != NULL)
                    {
                        STORED_WIDGETS uGUIImageID = BUDDY_POSITION_INDICATOR_SNIPER;
                        if (pxPlayer->IsIncapacitated() || pxPlayer->IsDead())
                        {
                            uGUIImageID = BUDDY_POSITION_INCAP;
                            s_bBuddyIncapModifier = true;
                        }
                        else
                        {
                            if (pxPlayerInfo->GetPlayerSlot() == 1)
                            {
                                uGUIImageID = BUDDY_POSITION_INDICATOR_SPOTTER;
                            }
                            s_bBuddyIncapModifier = false;
                        }
                        pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(uGUIImageID, 8u, false, true);
                        if (pxRootObject != NULL && pxRootObject->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE)
                        {
                            Asura_GUIMenu_Element_Image *pxIndicator = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);
                            const Asura_Bounding_Box &xPhysicsBox = pxPlayer->GetControllingPhysicsObjectHandler()->GetPhysicsObject()->GetBoundingBox();
                            Asura_Vector_3 xMarkerPosition = xPhysicsBox.CalculateCentre();
                            Asura_Vector_3 xExtents = xPhysicsBox.CalculateExtents();
                            xMarkerPosition.y -= xExtents.y * 0.5f;
                            if (m_xOwner.GetInputHandler() && (m_xOwner.GetInputHandler()->LookingThroughBins() || m_xOwner.GetInputHandler()->IsScoped()))
                            {
                                float fCurrentZoom = m_xOwner.GetCurrentWeapon() ? m_xOwner.GetCurrentWeapon()->GetCurrentWeaponZoom() : 0.0f;
                                float fZoomDelta = 1.0f - fCurrentZoom;
                                float fHeightDelta = 0.3f + (0.7f * fZoomDelta);
                                xMarkerPosition.y -= fHeightDelta;
                            }
                            else
                            {
                                xMarkerPosition.y -= 1.0f;
                            }
                            Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xMarkerPosition);
                            if (xMarkerPosition.z < 0.0f || !xScreenBounds.Contains(Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y)))
                            {
                                pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(BUDDY_POSITION_ARROW, 8u, false, true);
                                if (pxRootObject != NULL && pxRootObject->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE)
                                {
                                    Asura_GUIMenu_Element_Image *pxImage = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);
                                    float fHalfViewportWidth = xScreenBounds.GetWidth() * 0.5f;
                                    float fHalfViewportHeight = xScreenBounds.GetHeight() * 0.5f;
                                    Asura_Vector_2 xScreenCentre = xScreenBounds.GetTopLeft() + xScreenBounds.GetDimension() * 0.5f;
                                    xMarkerPosition.x -= xScreenCentre.x;
                                    xMarkerPosition.y -= xScreenCentre.y;
                                    float fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(0.0f, -1.0f), Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y));
                                    Sniper2_Maths::ProjectToScreenEdge(xMarkerPosition, fRotation);
                                    xMarkerPosition.x = Asura_Maths::ClampToRange(xMarkerPosition.x, -fHalfViewportWidth + pxImage->GetScaledWorldBounds().GetHeight() * 0.5f, fHalfViewportWidth - pxImage->GetScaledWorldBounds().GetHeight() * 0.5f);
                                    xMarkerPosition.y = Asura_Maths::ClampToRange(xMarkerPosition.y, -fHalfViewportHeight + pxImage->GetScaledWorldBounds().GetHeight() * 0.5f, fHalfViewportHeight - pxImage->GetScaledWorldBounds().GetHeight() * 0.5f);
                                    fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(-(xScreenCentre.x * 0.5f), -1.0f), Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y));
                                    pxImage->SetRotation(-fRotation);
                                    xMarkerPosition.x += xScreenCentre.x;
                                    xMarkerPosition.y += xScreenCentre.y;
                                    xMarkerPosition.x -= pxImage->GetScaledWorldBounds().GetWidth() * 0.5f;
                                    xMarkerPosition.y -= pxImage->GetScaledWorldBounds().GetHeight() * 0.5f;
                                    pxImage->Reposition(xMarkerPosition.x, xMarkerPosition.y);
                                    pxImage->Render(2u, pxImage->GetScaledWorldBounds());
                                }
                            }
                            else
                            {
                                xMarkerPosition.x -= pxIndicator->GetScaledWorldBounds().GetWidth() * 0.5f;
                                xMarkerPosition.y -= pxIndicator->GetScaledWorldBounds().GetHeight() * 0.5f;
                                pxIndicator->Reposition(xMarkerPosition.x, xMarkerPosition.y);
                                pxIndicator->Render(2u, pxIndicator->GetScaledWorldBounds());
                            }
                        }
                    }
                }
            }
        }
    }
}
// match: 0x016FC5C0
// Sniper2_Actor_HUDHandler::RenderObjectiveIndicator
void Sniper2_Actor_HUDHandler::RenderObjectiveIndicator()
{
    const Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
    if (pxPlayer != NULL)
    {
        for (Asura_List_ConstIt<Asura_ClientEntity_Objective> xIter(Asura_ClientEntity_Objective::GetSortedList()); !xIter.Done(); xIter.Next())
        {
            const Asura_ClientEntity_Objective *pxObjective = xIter.GetCurrent();
            if (pxObjective != NULL && pxObjective->IsReady())
            {
                unsigned int uCounter = 0;
                unsigned int uMarker = 999;
                do
                {
                    STORED_WIDGETS uIndicatorToDisplay = NUM_STORED_WIDGETS;
                    uMarker = pxObjective->GetMarker(uCounter++);
                    const Sniper2_ClientEntity_ObjectiveMarker *pxMarker = Sniper2_ClientEntity_ObjectiveMarker::FindEntity(uMarker);
                    if (pxMarker != NULL && pxMarker->IsEntityActive())
                    {
                        uIndicatorToDisplay = GetIndicatorID(uMarker, *pxObjective, *pxMarker);
                    }
                    if (uIndicatorToDisplay < NUM_STORED_WIDGETS)
                    {
                        Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(OBJECTIVE_INDICATOR_GROUP, 8u, false, true);
                        if (pxRootObject != NULL && pxRootObject->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM)
                        {
                            const Asura_GUIMenu_Element_Custom *pxCustomElement = static_cast<Asura_GUIMenu_Element_Custom *>(pxRootObject);
                            Asura_Bounding_Rectangle xScreenBounds = pxCustomElement->GetScaledWorldBounds();
                            float fHalfViewportWidth = xScreenBounds.GetWidth() * 0.5f;
                            float fHalfViewportHeight = xScreenBounds.GetHeight() * 0.5f;
                            Asura_Vector_2 xScreenCentre = xScreenBounds.GetTopLeft() + xScreenBounds.GetDimension() * 0.5f;
                            pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(uIndicatorToDisplay, 8u, false, true);
                            if (pxRootObject != NULL && pxRootObject->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE)
                            {
                                Asura_GUIMenu_Element_Image *pxContainerItem = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);
                                Asura_Vector_3 xMarkerPosition(pxMarker->GetCurrentPosition());
                                Asura_RGBA xColourWithAlphaChange(pxContainerItem->GetColour());
                                float fAlpha = xColourWithAlphaChange.m_fA;
                                int iDistance = Asura_Maths::FloatToInt_Chop((xMarkerPosition - pxPlayer->GetCurrentPosition()).Magnitude());
                                Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xMarkerPosition);
                                if (Sniper2_Settings::IsMultiPlayer() && Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_BOMBINGRUN && !s_bDisplayObjectiveIndicators)
                                {
                                    if (static_cast<float>(iDistance) > s_fBombingRunObjectiveDisplayRange)
                                        continue;
                                    else
                                    {
                                        if (static_cast<float>(iDistance) > s_fBombingRunObjectiveDisplayRange / 2.0f)
                                        {
                                            fAlpha = (s_fBombingRunObjectiveDisplayRange - static_cast<float>(iDistance)) / (s_fBombingRunObjectiveDisplayRange / 2.0f);
                                            fAlpha *= g_fCachedObjectiveIndicatorAlpha;
                                            xColourWithAlphaChange.m_fA = fAlpha;
                                        }
                                        else
                                        {
                                            xColourWithAlphaChange.m_fA = g_fCachedObjectiveIndicatorAlpha;
                                        }
                                    }
                                }
                                if (xMarkerPosition.z > 0.0f && xScreenBounds.Contains(Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y)))
                                {
                                    if (s_bDisplayObjectiveIndicators)
                                    {
                                        pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(OBJECTIVE_INDICATOR_DISTANCE, 8u, false, true);
                                        if (pxRootObject != NULL && pxRootObject->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_TEXT)
                                        {
                                            Asura_GUIMenu_Element_Text *pxDistanceText = static_cast<Asura_GUIMenu_Element_Text *>(pxRootObject);
                                            Asura_String xText;
                                            xText += iDistance;
                                            xText += "m";
                                            pxDistanceText->SetText(xText.GetString());
                                            Asura_Vector_3 xTextPosition(xMarkerPosition);
                                            xTextPosition.x -= pxDistanceText->GetScaledWorldBounds().GetWidth() * 0.5f;
                                            xTextPosition.y -= pxDistanceText->GetScaledWorldBounds().GetHeight() * 0.5f;
                                            xTextPosition.y += pxContainerItem->GetScaledWorldBounds().GetHeight();
                                            pxDistanceText->Reposition(xTextPosition.x, xTextPosition.y);
                                            pxDistanceText->Render(0u, pxDistanceText->GetScaledWorldBounds());
                                        }
                                    }
                                    else
                                    {
                                        pxContainerItem->SetColour(xColourWithAlphaChange);
                                    }
                                    xMarkerPosition.x -= pxContainerItem->GetScaledWorldBounds().GetWidth() * 0.5f;
                                    xMarkerPosition.y -= pxContainerItem->GetScaledWorldBounds().GetHeight() * 0.5f;
                                    pxContainerItem->Reposition(xMarkerPosition.x, xMarkerPosition.y);
                                    pxContainerItem->Render(0u, pxContainerItem->GetScaledWorldBounds());
                                }
                                else if (s_bDisplayObjectiveIndicators)
                                {
                                    pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(OBJECTIVE_INDICATOR_ARROW, 8u, false, true);
                                    if (pxRootObject != NULL && pxRootObject->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE)
                                    {
                                        Asura_GUIMenu_Element_Image *pxArrowImage = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);
                                        xColourWithAlphaChange = pxArrowImage->GetColour();
                                        if (Sniper2_Settings::IsMultiPlayer() && Sniper2_Settings::GetGameType() == SNIPER2_GAMETYPE_BOMBINGRUN)
                                        {
                                            xColourWithAlphaChange.m_fA = fAlpha;
                                        }
                                        xMarkerPosition.x -= xScreenCentre.x;
                                        xMarkerPosition.y -= xScreenCentre.y;
                                        float fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(0.0f, -1.0f), Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y));
                                        Sniper2_Maths::ProjectToScreenEdge(xMarkerPosition, fRotation);
                                        xMarkerPosition.x = Asura_Maths::ClampToRange(xMarkerPosition.x, -fHalfViewportWidth + pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f, fHalfViewportWidth - pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f);
                                        xMarkerPosition.y = Asura_Maths::ClampToRange(xMarkerPosition.y, -fHalfViewportHeight + pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f, fHalfViewportHeight - pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f);
                                        fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(-(xScreenCentre.x * 0.5f), -1.0f), Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.y));
                                        pxArrowImage->SetRotation(-fRotation);
                                        xMarkerPosition.x += xScreenCentre.x;
                                        xMarkerPosition.y += xScreenCentre.y;
                                        xMarkerPosition.x -= pxArrowImage->GetScaledWorldBounds().GetWidth() * 0.5f;
                                        xMarkerPosition.y -= pxArrowImage->GetScaledWorldBounds().GetHeight() * 0.5f;
                                        pxArrowImage->Reposition(xMarkerPosition.x, xMarkerPosition.y);
                                        pxArrowImage->Render(0u, pxArrowImage->GetScaledWorldBounds());
                                    }
                                }
                            }
                        }
                    }
                }
                while (uCounter < 8);
            }
        }
    }
}
// match: 0x016FD480
// Sniper2_Actor_HUDHandler::UpdateAimingAid
void Sniper2_Actor_HUDHandler::UpdateAimingAid()
{
    bool bActive = false;
    const Asura_Blueprint *pxWeaponDiff = Sniper2_Settings::GetDifficultyBPWeapon();
    bool bEnabled = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxWeaponDiff, 0xFFA2A28, true);
    bool bNeedTag = Sniper2_Blueprint_Helpers::GetParameterAsBool(pxWeaponDiff, 0xBC40F73F, true);
    if (bEnabled)
    {
        const Sniper2_Actor_InputHandler *pxInputHandler = m_xOwner.GetInputHandler();
        if (pxInputHandler != NULL && pxInputHandler->IsScoped())
        {
            const Sniper2_Actor_HeartRateHandler *pxHeartRateHandler = m_xOwner.GetHeartRateHandler();
            if (pxHeartRateHandler != NULL)
            {
                if (pxHeartRateHandler != NULL && pxHeartRateHandler->GetIsEmptyLung())
                {
                    if (m_xOwner.GetMovementSpeed() == SNIPER2_MOVESPEED_IDLE)
                    {
                        bActive = true;
                    }
                }
            }
        }
    }
    if (!bActive)
    {
        AimHelperEntity *pxHelper = NULL;
        AimHelperCollection::Iterator xIt = m_xAimHelpers.BeginIteration();
        while (xIt.IsValid())
        {
            pxHelper = xIt.GetData();
            m_xAimHelpers.Erase(xIt);
            delete pxHelper;
        }
        return;
    }
    AimHelperEntity *pxBestHelper = NULL;
    float fBestHelpDist = LargeFloat;
    Asura_Vector_2 xScreenCentre(Asura_Viewport::CentreX, Asura_Viewport::CentreY);
    Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_Actor> xListItr(Sniper2_ClientEntity_Actor::GetList(), true);
    for (; !xListItr.Done(); xListItr.Next())
    {
        const Sniper2_ClientEntity_Actor *pxCurrent = xListItr.GetCurrent();
        if (pxCurrent->GetGuid() == m_uOwnerGuid || pxCurrent->IsDead() || (bNeedTag && !pxCurrent->HasBeenTagged()))
        {
            AimHelperEntity *pxHelper = NULL;
            AimHelperCollection::Iterator xIt = m_xAimHelpers.FindIterator(pxCurrent->GetGuid());
            if (xIt.IsValid())
            {
                pxHelper = xIt.GetData();
                m_xAimHelpers.Erase(xIt);
                delete pxHelper;
                pxHelper = NULL;
            }
        }
        else
        {
            Asura_Vector_3 xTargetPos;
            pxCurrent->GetEyesPosition(xTargetPos, false);
            bool bInclude = false;
            bool bExclude = true;
            Asura_Vector_3 xScreenTargetPos(xTargetPos);
            if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xScreenTargetPos, true) && xScreenTargetPos.z > 0.0f)
            {
                xScreenTargetPos.z = 0.0f;
                xScreenTargetPos.x -= Asura_Viewport::CentreX;
                xScreenTargetPos.y -= Asura_Viewport::CentreY;
                xScreenTargetPos *= 1.0f / static_cast<float>(Asura_Viewport::GetHeight());
                float fDistFromReticule = xScreenTargetPos.Magnitude();
                if (fDistFromReticule < s_fHelperIncludeRadius)
                {
                    bInclude = true;
                }
                if (fDistFromReticule < s_fHelperExcludeRadius)
                {
                    bExclude = false;
                }
            }
            AimHelperEntity *pxHelper = NULL;
            if (m_xAimHelpers.Contains(pxCurrent->GetGuid()))
            {
                AimHelperCollection::Iterator xIt = m_xAimHelpers.FindIterator(pxCurrent->GetGuid());
                if (xIt.IsValid())
                {
                    pxHelper = xIt.GetData();
                    if (!bExclude)
                    {
                        Asura_Vector_3 xCamPos(*Asura_Camera::GetPosition());
                        Asura_Vector_3 xDirection(xTargetPos);
                        xDirection -= xCamPos;
                        float fRange = xDirection.Normalise();
                        Asura_LOS_InputData xInput(xCamPos, xDirection, m_uOwnerGuid, fRange);
                        const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEnvironment(&xInput);
                        if (pxOutput->m_fDistanceToIntersection + 0.1f < fRange)
                        {
                            bExclude = true;
                        }
                    }
                    if (bExclude)
                    {
                        m_xAimHelpers.Erase(xIt);
                        delete pxHelper;
                        pxHelper = NULL;
                    }
                }
            }
            else
            {
                if (bInclude)
                {
                    pxHelper = new AimHelperEntity;
                    pxHelper->m_xScreenPos.Zero();
                    pxHelper->m_fActiveFactor = 0.0f;
                    pxHelper->m_uGuid = pxCurrent->GetGuid();
                    pxHelper->m_bPrimary = false;
                    m_xAimHelpers.Insert(pxCurrent->GetGuid(), pxHelper);
                }
            }
            if (pxHelper != NULL)
            {
                Asura_Vector_3 xAimPos(xTargetPos);
                const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = m_xOwner.GetCurrentWeapon();
                if (pxWeapon != NULL)
                {
                    pxWeapon->CalculateAimPoint(xAimPos, pxCurrent->GetSmoothedVelocity());
                }
                Asura_Camera::ProjectWorldCoordsToScreenSpace(xAimPos, true);
                pxHelper->m_xScreenPos.x = xAimPos.x;
                pxHelper->m_xScreenPos.y = xAimPos.y;
                float fDist = (xScreenCentre - pxHelper->m_xScreenPos).Magnitude();
                if (fDist < fBestHelpDist)
                {
                    fBestHelpDist = fDist;
                    pxBestHelper = pxHelper;
                }
                pxHelper->m_bPrimary = false;
                if (pxHelper->m_fActiveFactor < 1.0f)
                {
                    pxHelper->m_fActiveFactor = Asura_Maths::Min(1.0f, pxHelper->m_fActiveFactor + Asura_Timers::GetGameTimeSlice() / s_fHelperFadeTime);
                }
            }
        }
    }
    if (pxBestHelper != NULL)
    {
        pxBestHelper->m_bPrimary = true;
    }
}
// match: 0x016FE000
// Sniper2_Actor_HUDHandler::EnableNoiseMeterSoundMasking
void Sniper2_Actor_HUDHandler::EnableNoiseMeterSoundMasking(bool bMask)
{
    if (s_pxHUDHandler != NULL)
    {
        s_pxHUDHandler->m_bMaskNoiseMeterSounds = bMask;


        bMask ? s_fNoiseMaskingAnimatorLink = 1.0f : s_fNoiseMaskingAnimatorLink = 0.0f;

        if (bMask)
        {
            Sniper2_Actor_HUDPromptHandler::AddCodeControlledTutorialPrompt(HP_ID_SOUND_MASKING, 999u);
        }
    }
}
// match: 0x016FE0E0
// Sniper2_Actor_HUDHandler::DisplayPetalGraph
void Sniper2_Actor_HUDHandler::DisplayPetalGraph(const unsigned int uHighlightedWeaponHash)
{
    if (s_pxHUDHandler != NULL)
    {
        s_bDisplayPetalGraph = true;
        s_fPetalGraphDisplayTimer = 0.0f;
        Sniper2_Inventory_System *pxInventory = s_pxHUDHandler->m_xOwner.GetInventorySystem();
        if (pxInventory != NULL)
        {
            Sniper2_Inventory_Group *pxGroup = pxInventory->GetGroup(0xD0CDC21C);
            if (pxGroup != NULL)
            {
                const Sniper2_Inventory_Item *pxHighlightedWeapon = pxGroup->GetItem(uHighlightedWeaponHash);
                if (pxHighlightedWeapon != NULL)
                {
                    Asura_GUIMenu_Element_Base *pxSniperImage = static_cast<Asura_GUIMenu_Element_Base *>(Sniper2_FrontEnd_InGame::GetGUIMenuElement(WEAPON_SELECTOR_RIFLE_IMAGE, 0u, false, true));
                    Asura_GUIMenu_Element_Base *pxPistolImage = static_cast<Asura_GUIMenu_Element_Base *>(Sniper2_FrontEnd_InGame::GetGUIMenuElement(WEAPON_SELECTOR_PISTOL_IMAGE, 0u, false, true));
                    Asura_GUIMenu_Element_Base *pxSMGImage = static_cast<Asura_GUIMenu_Element_Base *>(Sniper2_FrontEnd_InGame::GetGUIMenuElement(WEAPON_SELECTOR_SMG_IMAGE, 0u, false, true));
                    if (pxSniperImage != NULL && pxPistolImage != NULL && pxSMGImage != NULL)
                    {
                        switch (pxHighlightedWeapon->GetWeaponType())
                        {
                            case SNIPER2_WT_RIFLE:
                            {
                                pxSniperImage->SetStateOverride(32u);
                                pxPistolImage->SetStateOverride(2u);
                                pxSMGImage->SetStateOverride(2u);
                                DisplayRifleModifier(true);
                                break;
                            }
                            case SNIPER2_WT_PISTOL:
                            {
                                pxPistolImage->SetStateOverride(32u);
                                pxSniperImage->SetStateOverride(2u);
                                pxSMGImage->SetStateOverride(2u);
                                DisplayWeaponModifier(true);
                                break;
                            }
                            case SNIPER2_WT_SMG:
                            case SNIPER2_WT_MG:
                            case SNIPER2_WT_RPG:
                            {
                                pxSMGImage->SetStateOverride(32u);
                                pxSniperImage->SetStateOverride(2u);
                                pxPistolImage->SetStateOverride(2u);
                                DisplayWeaponModifier(true);
                                break;
                            }
                            default:
                            {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}
// match: 0x016FE3D0
// Sniper2_Actor_HUDHandler::UpdateRewardPopup
void Sniper2_Actor_HUDHandler::UpdateRewardPopup()
{
    if (m_fRewardPopupTimer > 0.0f)
    {
        if (Asura_Timers::GetGameTimeScale() > 0.0f)
        {
            m_fRewardPopupTimer -= Asura_Timers::GetFrameTime();
        }
    }
}
// match: 0x016FE460
// Sniper2_Actor_HUDHandler::UpdateAIMReticule
void Sniper2_Actor_HUDHandler::UpdateAIMReticule()
{
    const Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = m_xOwner.GetCurrentWeapon();
    s_bShowAimReticule = false;
    s_bFadeReticuleOnWeaponUse = false;

    if (m_xOwner.IsMounted())
    {
        s_bShowAimReticule = true;
    }
    else
    {
        if ((!m_xOwner.IsDead() && m_xOwner.IsInCover(false) && m_xOwner.GetMovementSpeed() == SNIPER2_MOVESPEED_IDLE) || (m_xOwner.GetInputHandler() && m_xOwner.GetInputHandler()->IsAimingDownSights()) || !g_bOnlyDisplayReiculeInADS)
        {

            if (pxWeapon != NULL)
            {
                bool bIsUsing = pxWeapon->IsUsing(true);

                switch (pxWeapon->GetWeaponType())
                {
                    case SNIPER2_WT_RIFLE:
                    case SNIPER2_WT_PISTOL:
                    case SNIPER2_WT_SMG:
                    case SNIPER2_WT_MG:
                    case SNIPER2_WT_RPG:
                    {



                        s_bFadeReticuleOnWeaponUse = true;
                    }
                }










                if (pxWeapon->GetWeaponType() == SNIPER2_WT_RIFLE)
                {
                    if (m_xOwner.GetInputHandler() && !m_xOwner.GetInputHandler()->IsScoped())
                    {
                        s_bShowAimReticule = m_xOwner.GetMovementSpeed() <= SNIPER2_MOVESPEED_SLOW;
                    }
                }
                else if (pxWeapon->GetWeaponType() == SNIPER2_WT_RPG)
                {

                    if (m_xOwner.GetInputHandler())
                    {
                        if (m_xOwner.GetInputHandler()->IsAimingDownSights())
                        {
                            s_bShowAimReticule = true;
                        }
                    }
                }
                else
                {

                    if (bIsUsing || (m_xOwner.GetMovementSpeed() == SNIPER2_MOVESPEED_SLOW && !m_xOwner.IsProned()) || m_xOwner.GetMovementSpeed() == SNIPER2_MOVESPEED_IDLE)
                    {
                        s_bShowAimReticule = true;
                    }
                }
            }
        }
        else if (m_xOwner.IsIncapacitated())
        {

            s_bShowAimReticule = true;
        }
    }

    if (pxWeapon != NULL)
    {
        const Sniper2_InventoryWeapon_RangedWeapon *pxRangedWeapon = pxWeapon;
        if (pxRangedWeapon != NULL)
        {
            s_fReticuleScale = pxRangedWeapon->GetCurrentSpread() / s_fMaxCrosshairSpread;
        }
    }
}
// match: 0x016FE800
// Sniper2_Actor_HUDHandler::ConsoleCmd_RenderGrenadeIndicator
bool Sniper2_Actor_HUDHandler::ConsoleCmd_RenderGrenadeIndicator(bool bHelp)
{
    if (!bHelp && s_pxHUDHandler != NULL)
    {
        Asura_GUIMenu_Root *pxRootObject = Sniper2_FrontEnd_InGame::GetGUIMenuElement(GRENADE_INDICATOR, 7u, false, true);
        if (pxRootObject != NULL && pxRootObject->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE)
        {
            Asura_GUIMenu_Element_Image *pxGrenIndicator = static_cast<Asura_GUIMenu_Element_Image *>(pxRootObject);
            Sniper2_ClientEntity_Actor *pxOwner = Sniper2_ClientEntity_Actor::FindEntity(s_pxHUDHandler->m_uOwnerGuid);
            if (pxOwner != NULL)
            {
                Asura_Vector_3 xPlayerPosition(pxOwner->GetCurrentPosition());
                Asura_Bounding_Rectangle xRenderBounds;
                const Asura_GUIMenu_Root *pxRoot = Sniper2_FrontEnd_InGame::GetGUIMenuElement(GRENADE_INDICATOR_GROUP, 7u, false, true);
                if (pxRoot != NULL)
                {
                    xRenderBounds = pxRoot->GetScaledWorldBounds();
                }
                float fHalfViewportWidth = xRenderBounds.GetWidth() * 0.5f;
                float fHalfViewportHeight = xRenderBounds.GetHeight() * 0.5f;
                Asura_Hashed_List_It<Sniper2_ClientProjectile_GenericProjectile> xProjIt(Sniper2_ClientProjectile_GenericProjectile::GetList(), true);
                while (!xProjIt.Done())
                {
                    const Sniper2_ClientProjectile_GenericProjectile *pxProjectile = xProjIt.GetCurrent();
                    xProjIt.Next();
                    if (pxProjectile->IsLaunched())
                    {
                        const Sniper2_GenericProjectileData *pxProjectileData = pxProjectile->GetProjectileData();
                        if (pxProjectileData != NULL && (pxProjectileData->GetProjectileHash() == 0x64ADE63 || pxProjectileData->GetProjectileHash() == 0xC7E71F2B))
                        {
                            Asura_Bounding_Box xPhysicsBox;
                            pxProjectile->GetRenderAABB(xPhysicsBox);
                            if (!Asura_Camera::IsAABBInFrustum(xPhysicsBox))
                            {
                                Asura_Vector_3 xProjectilePosition(pxProjectile->GetCurrentPosition());
                                const float fProjectileMinDamageRadius = pxProjectileData->GetRadialFarRange();
                                const float fProjectileMaxDamageRadius = pxProjectileData->GetRadialNearRange();
                                const float fDistance = (xPlayerPosition - xProjectilePosition).Magnitude();
                                if (fDistance <= fProjectileMinDamageRadius)
                                {
                                    Asura_RGBA xColourWithAlphaChange(pxRootObject->GetColour());
                                    const float fAlpha = Asura_Maths::ClampToRange(1.0f - ((fDistance - fProjectileMaxDamageRadius) / (fProjectileMinDamageRadius - fProjectileMaxDamageRadius)), 0.0f, 1.0f);
                                    xColourWithAlphaChange.m_fA = fAlpha;
                                    pxGrenIndicator->SetColour(xColourWithAlphaChange);
                                    Sniper2_Maths::ProjectWorldSpaceCoordinatesToScreenSpace(xProjectilePosition);
                                    Asura_Vector_2 xScreenCentre = xRenderBounds.GetTopLeft() + xRenderBounds.GetDimension() * 0.5f;
                                    xProjectilePosition.x -= xScreenCentre.x;
                                    xProjectilePosition.y -= xScreenCentre.y;
                                    float fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(0.0f, -1.0f), Asura_Vector_2(xProjectilePosition.x, xProjectilePosition.y));
                                    Sniper2_Maths::ProjectToScreenEdge(xProjectilePosition, fRotation);
                                    xProjectilePosition.x = Asura_Maths::ClampToRange(xProjectilePosition.x, -fHalfViewportWidth + pxGrenIndicator->GetScaledWorldBounds().GetHeight() * 0.5f, fHalfViewportWidth - pxGrenIndicator->GetScaledWorldBounds().GetHeight() * 0.5f);
                                    xProjectilePosition.y = Asura_Maths::ClampToRange(xProjectilePosition.y, -fHalfViewportHeight + pxGrenIndicator->GetScaledWorldBounds().GetHeight() * 0.5f, fHalfViewportHeight - pxGrenIndicator->GetScaledWorldBounds().GetHeight() * 0.5f);
                                    fRotation = Sniper2_Maths::FindAngleBetweenTwoPoints(Asura_Vector_2(-(xScreenCentre.x * 0.5f), -1.0f), Asura_Vector_2(xProjectilePosition.x, xProjectilePosition.y));
                                    pxGrenIndicator->SetRotation(-fRotation);
                                    xProjectilePosition.x += xScreenCentre.x;
                                    xProjectilePosition.y += xScreenCentre.y;
                                    xProjectilePosition.x -= pxGrenIndicator->GetScaledWorldBounds().GetWidth() * 0.5f;
                                    xProjectilePosition.y -= pxGrenIndicator->GetScaledWorldBounds().GetHeight() * 0.5f;
                                    pxGrenIndicator->Reposition(xProjectilePosition.x, xProjectilePosition.y);
                                    pxGrenIndicator->Render(0u, pxGrenIndicator->GetScaledWorldBounds());
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return true;
}
// match: 0x016FF260
// Sniper2_Actor_HUDHandler::UpdateGrenadeIndicator
void Sniper2_Actor_HUDHandler::UpdateGrenadeIndicator()
{
    const Sniper2_Inventory_Item *pxItem = m_xOwner.GetCurrentItem();
    if (pxItem != NULL && pxItem->GetItemType() == SNIPER2_INVENTORYITEMTYPE_PROJECTILE && pxItem->IsUsing(true) && !m_xOwner.IsEmergingFromCover())
    {
        const Sniper2_InventoryItem_Projectile *pxProjectile = static_cast<const Sniper2_InventoryItem_Projectile *>(pxItem);
        s_uShowGrenadeIndicator = Asura_Maths::FloatToInt_Chop(pxProjectile->GetTimer());
        s_bShowExplosiveTimer = false;
    }
    else if (pxItem != NULL && pxItem->GetItemType() == SNIPER2_INVENTORYITEMTYPE_TRAP && pxItem->IsUsing(true))
    {
        const Sniper2_InventoryItem_Trap *pxTrap = static_cast<const Sniper2_InventoryItem_Trap *>(pxItem);
        s_uShowGrenadeIndicator = Asura_Maths::FloatToInt_Ceil(pxTrap->GetTimeProportionForHUD());
        s_bShowExplosiveTimer = false;
    }
    else
    {
        s_bShowExplosiveTimer = false;
        s_uShowGrenadeIndicator = 0u;
    }
}
// match: 0x016FF460
// Sniper2_Actor_HUDHandler::RegisterHit
void Sniper2_Actor_HUDHandler::RegisterHit(const unsigned int xAttacker)
{
    Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerGuid);
    if (pxPlayer != NULL)
    {

        if (xAttacker != m_uOwnerGuid)
        {
            for (unsigned int u = 0; u < m_xHitIndicators.GetSize(); u++)
            {
                if (xAttacker == m_xHitIndicators[u].m_xAttacker)
                {

                    m_xHitIndicators[u].m_fHitIndicatorLifeTimer = m_fHitScopeIndicatorLifeSpan;
                    return;
                }
            }


            Sniper2_ClientEntity_Actor *pxShooterActor = Sniper2_ClientEntity_Actor::FindEntity(xAttacker);
            if (pxShooterActor != NULL)
            {
                if (!m_xHitIndicators.IsFull())
                {

                    Sniper2_Hit_Indicator xNewIndicator;
                    xNewIndicator.m_xAttacker = xAttacker;
                    xNewIndicator.m_fHitIndicatorLifeTimer = m_fHitScopeIndicatorLifeSpan;
                    xNewIndicator.m_fDamageAngle = CalculateHitAngle(xAttacker, m_uOwnerGuid);
                    m_xHitIndicators.PushBack(xNewIndicator);
                    s_bHitScopeIndicatorActive = true;
                }
            }
        }

        s_bHitIndicatorActive = true;
    }
}
// match: 0x016FF630
// Sniper2_Actor_HUDHandler::RegisterNearMiss
void Sniper2_Actor_HUDHandler::RegisterNearMiss(const Asura_Vector_3 &xPos)
{
    if (Sniper2_Actor_HUDHandler::s_fRemainingHealth == 1.0f && !Sniper2_Actor_HUDHandler::s_bHitIndicatorActive && !Sniper2_Actor_HUDHandler::s_bHitScopeIndicatorActive) {
        Sniper2_Actor_HUDHandler::s_bNearMissIndicatorActive = true;
        m_fNearMissIndicatorLifeTimer = m_fNearMissIndicatorLifeSpan;
    }
} // pdbx: the closing brace's line entry is line 3517
// match: 0x016FF6C0
// Sniper2_Actor_HUDHandler::UpdateIncapacitationAndResuscitation
void Sniper2_Actor_HUDHandler::UpdateIncapacitationAndResuscitation()
{
    const bool bBeingResuscitated = m_xOwner.IsBeingResuscitated();
    const bool bDead = m_xOwner.IsDead();
    const bool bIncap = m_xOwner.IsIncapacitated();
    bool bBuddyIsIncap = false;
    bool bBuddyIsBeingResuscitated = false;
    bool bBuddyIsDead = false;
    Sniper2_ClientEntity_Actor *pxBuddyActor = NULL;
    Sniper2_ClientEntity_PlayerInfo *pxPlayer = Sniper2_ClientEntity_PlayerInfo::FindEntity(Sniper2_Game_Core::FindOtherPlayerGuid());
    if (pxPlayer != NULL)
    {
        pxBuddyActor = Sniper2_ClientEntity_Actor::FindEntity(pxPlayer->GetPuppetGuid());
        if (pxBuddyActor != NULL)
        {
            if (pxBuddyActor->IsDead())
            {
                bBuddyIsDead = true;
            }
            if (pxBuddyActor->IsIncapacitated())
            {
                bBuddyIsIncap = true;
            }
            if (pxBuddyActor->IsBeingResuscitated())
            {
                bBuddyIsBeingResuscitated = true;
            }
        }
    }

    if (bBuddyIsIncap)
    {
        if (!s_bPlayedDownSound)
        {
            const Asura_Sound_Event *pxEventDown = Asura_Sound_Event_Storage::FindEvent(s_uSoundType_BuddyDown);
            if (pxEventDown != NULL)
            {
                Asura_Sound_Event_System::PlayEvent(pxEventDown, NULL, NULL, 1.0f, 999u, 1.0f);
            }
            if (s_iBuddyDownLoopSoundHandle == -1)
            {
                const Asura_Sound_Event *pxEventDownLoop = Asura_Sound_Event_Storage::FindEvent(s_uSoundType_BuddyDownLoop);
                if (pxEventDownLoop != NULL)
                {
                    Asura_Sound_Event_System::PlayEvent(pxEventDownLoop, &s_iBuddyDownLoopSoundHandle, NULL, 1.0f, 999u, 1.0f);
                }
            }
            s_bPlayedDownSound = true;
            s_bPlayedRevivedSound = false;
        }
    }
    if (s_bPlayedDownSound && !bBuddyIsIncap && !s_bPlayedRevivedSound)
    {
        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(s_uSoundType_BuddyRevived);
        if (pxEvent != NULL)
        {
            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999u, 1.0f);
        }
        if (s_iBuddyDownLoopSoundHandle != -1)
        {
            Asura_Sound_Event_System::Stop(s_iBuddyDownLoopSoundHandle, -1.0f, true);
        }
        s_bPlayedRevivedSound = true;
        s_bPlayedDownSound = false;
    }
    if (bBuddyIsDead)
    {
        if (s_iBuddyDownLoopSoundHandle != -1)
        {
            Asura_Sound_Event_System::Stop(s_iBuddyDownLoopSoundHandle, -1.0f, true);
        }
    }

    if (bDead || bBuddyIsDead)
    {
        s_bDisplayBleedoutTimer = false;
        s_bDisplayResuscitationProgress = false;
    }
    else if (bBeingResuscitated || bBuddyIsBeingResuscitated)
    {
        s_bDisplayBleedoutTimer = false;
        s_bDisplayResuscitationProgress = true;

        const Sniper2_ClientEntity_Actor &xDownActor = bBuddyIsBeingResuscitated ? *pxBuddyActor : m_xOwner;
        float fResuscitationTimer = xDownActor.GetResuscitationTimer();
        if (fResuscitationTimer < 0.0f)
            fResuscitationTimer = 0.0f;
        float fResuscitationTime = xDownActor.GetResuscitationTime();
        float fResuscitationPercentage = fResuscitationTimer / fResuscitationTime;
        s_fResuscitationProgress = 1.0f - fResuscitationPercentage;
    }
    else if ((bIncap && !bBuddyIsIncap) || (!bIncap && bBuddyIsIncap))
    {
        s_bDisplayBleedoutTimer = true;
        s_bDisplayResuscitationProgress = false;

        const Sniper2_ClientEntity_Actor &xDownActor = bBuddyIsIncap ? *pxBuddyActor : m_xOwner;
        s_fIncapacitatedTime = xDownActor.GetIncapacitatedTimer();
    }
    else
    {
        s_bDisplayBleedoutTimer = false;
        s_bDisplayResuscitationProgress = false;
    }
}
// match: 0x016FFC90
// Sniper2_Actor_HUDHandler::UpdateHitIndicator
void Sniper2_Actor_HUDHandler::UpdateHitIndicator()
{
    if (s_bHitScopeIndicatorActive && s_pxHUDHandler != NULL)
    {
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Actor_HUDHandler::Sniper2_Hit_Indicator> > xIter = s_pxHUDHandler->m_xHitIndicators.BeginIteration();
        while (!xIter.IsDone())
        {
            Sniper2_Hit_Indicator &xIndicator = xIter.GetData();
            if (xIndicator.m_fHitIndicatorLifeTimer > 0.0f)
            {
                xIndicator.m_fHitIndicatorLifeTimer -= Asura_Timers::GetGameTimeSlice();
                xIndicator.m_fDamageAngle = s_pxHUDHandler->CalculateHitAngle(xIndicator.m_xAttacker, s_pxHUDHandler->m_uOwnerGuid);
                xIter.Next();
            }
            else
            {
                s_pxHUDHandler->m_xHitIndicators.Erase(xIter);
            }
        }
        if (s_pxHUDHandler->m_xHitIndicators.GetSize() == 0)
        {
            s_bHitScopeIndicatorActive = false;
        }
    }
}
// match: 0x016FFE10
// Sniper2_Actor_HUDHandler::CalculateHitAngle
float Sniper2_Actor_HUDHandler::CalculateHitAngle(unsigned int uAttackerGuid, unsigned int uAttackedGuid)
{
    float fAngle = 0.0f;

    if (uAttackerGuid != 999u && uAttackedGuid != 999u)
    {
        Sniper2_ClientEntity_Actor *pxShooterActor = Sniper2_ClientEntity_Actor::FindEntity(uAttackerGuid);
        Sniper2_ClientEntity_Actor *pxMe = Sniper2_ClientEntity_Actor::FindEntity(uAttackedGuid);

        if (pxShooterActor != NULL && pxMe != NULL)
        {
            Asura_Matrix_3x3 xOri;
            Asura_AVector3 xTemp;
            pxMe->GetAimDirection(xTemp);
            Asura_Vector_3 xDirection(xTemp.GetX(), xTemp.GetY(), xTemp.GetZ());
            Asura_Maths::OrientationFromDirection(xOri, xDirection);
            m_xHitDirection = pxShooterActor->GetCurrentPosition() - pxMe->GetCurrentPosition();
            m_xHitDirection.y = 0.0f;
            m_xHitDirection.Normalise();
            m_xHitDirection = xOri.ApplyTranspose(m_xHitDirection);
        }


        Asura_Vector_2 xHitDir(-m_xHitDirection.z, m_xHitDirection.x);
        xHitDir.Normalise();

        fAngle = Asura_Maths::ArcTangent(xHitDir.x, xHitDir.y);
    }

    return fAngle;
}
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
// match: 0x01700200
// Sniper2_Actor_HUDHandler::ProcessAndDisplayWaveDescription
void Sniper2_Actor_HUDHandler::ProcessAndDisplayWaveDescription(const Sniper2_Message_Incoming_Wave_Description &xMsgData)
{
    unsigned int uDescriptionCount = xMsgData.GetDescriptionsCount();
    Enemy_Description *pxDescriptionList = new Enemy_Description[uDescriptionCount];

    for (unsigned int u = 0; u < uDescriptionCount; u++)
    {
        pxDescriptionList[u] = *xMsgData.GetDescriptionByIndex(u);
    }
    m_uDescriptionsCount = uDescriptionCount;

    delete[] m_pxWaveDescription;
    m_pxWaveDescription = pxDescriptionList;

    s_bDisplayWaveDescription = true;
    s_fWaveDescriptionDisplayTimer = 0.0f;

    s_bDisplayRemainingEnemies = false;
    Sniper2_Multiplayer_Game::ResetRemainingEnemies();
    Sniper2_Multiplayer_Game::SetRemainingEnemies(xMsgData.GetWaveCount());
    Sniper2_Actor_Tagging_System::AllowTaggingOfAllHostiles();
}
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
// match: 0x01700700
// Sniper2_Actor_HUDHandler::UpdateFSFX
void Sniper2_Actor_HUDHandler::UpdateFSFX()
{
    float fStandardCamFSFXIntensity = 0.0f;
    if (!Sniper2_Game_Core::IsBulletCamActive() && !Asura_Render::GetCutsceneHasCameraControl())
    {
        bool bIsScoped = m_xOwner.GetInputHandler() && m_xOwner.GetInputHandler()->IsScoped() && Sniper2_FrontEnd_InGame::IsScopeMenuOpen(false);
        bool bIsInBinoculars = !bIsScoped && m_xOwner.GetInputHandler() && m_xOwner.IsLookingThroughBins() && Sniper2_FrontEnd_InGame::IsBinocularsMenuOpen(false);
        if (!bIsScoped && !bIsInBinoculars)
        {
            fStandardCamFSFXIntensity = 1.0f;
        }
        if (s_bDisplayFSFXForHealth)
        {
            float fHealth = m_xOwner.GetHealth() / m_xOwner.GetMaxHealth();
            const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, 0x94FD5E8F);
            if (pxBlueprint != NULL)
            {
                if (fHealth <= m_fHealthParametric)
                {
                    const float fStrength = Asura_Maths::Lerp(m_fHealth1FSFXMinStrength, m_fHealth1FSFXMaxStrength, 1.0f - (fHealth / m_fHealthParametric));
                    Sniper2_Core::SetFSFXValue(*pxBlueprint, 0xE0FE9758, fStrength, 0.0f);
                }
                else
                {
                    Sniper2_Core::ResetFSFXValue(*pxBlueprint, 0xE0FE9758);
                }
            }
        }
    }
    Sniper2_Core::SetFSFXValue(g_uStandardCamFSFX, fStandardCamFSFXIntensity, 0.0f);
}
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
// match: 0x01700B70
// Sniper2_Collection_RenderedObjectives::UpdateRenderedObjective
void Sniper2_Collection_RenderedObjectives::UpdateRenderedObjective()
{
    if (s_xObjectivesRenderList.GetSize() > 0 && (Sniper2_FrontEnd_InGame::IsHUDOpen(false) || Sniper2_FrontEnd_InGame::IsScopeMenuOpen(false) || Sniper2_FrontEnd_InGame::IsBinocularsMenuOpen(false)))
    {
        for (unsigned int u = 0; u < s_xObjectivesRenderList.GetSize(); u++)
        {
            Sniper2_Rendered_Objective &pxSniper2_Objective = s_xObjectivesRenderList[u];
            if (!pxSniper2_Objective.m_bRemoved)
            {
                const Asura_ClientEntity_Objective *pxEngineObjective = Asura_ClientEntity_Objective::FindEntity(pxSniper2_Objective.m_uAsuraObjective);
                if (pxSniper2_Objective.m_fDisplay_LifeSpan >= Sniper2_Actor_HUDHandler::GetObjectivesDisplayTimer() || (pxEngineObjective != NULL && pxEngineObjective->IsPending()) || pxEngineObjective == NULL)
                {
                    pxSniper2_Objective.m_bRemoved = true;
                    m_fCurrentOffset -= 1.0f;
                }
                else
                {
                    pxSniper2_Objective.m_fDisplay_LifeSpan += Asura_Timers::GetGameTimeSlice();
                }
                break;
            }
        }
    }
}
// match: 0x01700D40
// Sniper2_Collection_RenderedObjectives::AddRenderedObjective
void Sniper2_Collection_RenderedObjectives::AddRenderedObjective(const Asura_ClientEntity_Objective *pxObjective, int (__cdecl *pfnComparison)(const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &, const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &), bool bNewObjective, bool bUpdated)
{
    Sniper2_Actor_HUDHandler::SetObjectiveInfoDisplayConditions(true);
    Sniper2_Rendered_Objective xNewObjective;
    xNewObjective.m_uAsuraObjective = pxObjective->GetGuid();
    xNewObjective.m_uObjectiveNumber = pxObjective->GetObjectiveNumber();
    xNewObjective.m_uState = pxObjective->GetState();
    xNewObjective.m_uCurrentValue = pxObjective->GetCurrentValue();
    if (pxObjective->GetIsPermanentDisplay())
    {
        xNewObjective.m_fDisplay_LifeSpan = -1.0f;
    }
    else
    {
        xNewObjective.m_fDisplay_LifeSpan = 0.0f;
    }
    xNewObjective.m_bIsUpdatingTimer = pxObjective->IsUpdatingTimer();
    xNewObjective.m_bNewObjective = bNewObjective;
    xNewObjective.m_bObjectiveUpdated = bUpdated;
    xNewObjective.m_bRemoved = false;
    if (pfnComparison != NULL && s_xObjectivesRenderList.GetSize() > 0)
    {
        for (unsigned int uIndex = 0; uIndex < s_xObjectivesRenderList.GetSize(); uIndex++)
        {
            Sniper2_Rendered_Objective &xObjective = s_xObjectivesRenderList[uIndex];
            if (pfnComparison(xNewObjective, xObjective) < 0)
            {
                s_xObjectivesRenderList.InsertIndex(uIndex, xNewObjective);
                if (pxObjective->HasBreadcrumbs())
                {
                    s_uCurrentBreadcrumb = pxObjective->GetCurrentVolumeMarker();
                }
                return;
            }
            else
            {
                if (pfnComparison(xNewObjective, xObjective) == 0)
                {
                    if (xObjective == xNewObjective)
                    {
                        return;
                    }
                }
            }
        }
        if (s_xObjectivesRenderList.GetSize() < s_xObjectivesRenderList.GetCapacity())
        {
            s_xObjectivesRenderList.PushBack(xNewObjective);
        }
        else
        {
            ASURA_ASSERT(0, "Not enough room in the list for a new objective");
        }
    }
    else
    {
        s_xObjectivesRenderList.PushFront(xNewObjective);
    }
    if (pxObjective->HasBreadcrumbs())
    {
        s_uCurrentBreadcrumb = pxObjective->GetCurrentVolumeMarker();
    }
}
// match: 0x01701150
// Sniper2_Collection_RenderedObjectives::FindRenderedObjective
Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *Sniper2_Collection_RenderedObjectives::FindRenderedObjective(const int iIndex) const
{

    ASURA_ASSERTF(static_cast< u_int >( iIndex ) < s_xObjectivesRenderList.GetSize(), "Index %i is greater than the number of objectives %u", iIndex, s_xObjectivesRenderList.GetSize());

    if (static_cast<unsigned int>(iIndex) < s_xObjectivesRenderList.GetCapacity())
    {
        return &s_xObjectivesRenderList[iIndex];
    }
    return NULL;
}
// match: 0x01701260
// Sniper2_Collection_RenderedObjectives::FindRenderedObjective
Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *Sniper2_Collection_RenderedObjectives::FindRenderedObjective(unsigned int uGuid) const
{
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Rendered_Objective> > xIter = s_xObjectivesRenderList.BeginIteration();
    while (!xIter.IsDone())
    {
        Sniper2_Rendered_Objective &xSniper2_Objective = xIter.GetData();
        xIter.Next();
        if (xSniper2_Objective.m_uAsuraObjective == uGuid)
        {
            return &xSniper2_Objective;
        }
    }
    return NULL;
}
// match: 0x01701340
// Sniper2_Collection_RenderedObjectives::FindAndEraseRenderedObjective
bool Sniper2_Collection_RenderedObjectives::FindAndEraseRenderedObjective(const unsigned int uGuid)
{
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_Rendered_Objective> > xIter = s_xObjectivesRenderList.BeginIteration();
    while (!xIter.IsDone())
    {
        Sniper2_Rendered_Objective &xSniper2_Objective = xIter.GetData();
        if (xSniper2_Objective.m_uAsuraObjective == uGuid)
        {
            s_xObjectivesRenderList.Erase(xIter);
            return true;
        }
        else
        {
            xIter.Next();
        }
    }
    return false;
}
// match: 0x01701430
// Sniper2_Collection_RenderedObjectives::FindAndEraseRenderedObjective
bool Sniper2_Collection_RenderedObjectives::FindAndEraseRenderedObjective(const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective *pxObjective)
{
    if (pxObjective != NULL) {
        return FindAndEraseRenderedObjective(pxObjective->m_uAsuraObjective);
    }
    return false;
} // pdbx: the closing brace's line entry is line 4006
// match: 0x017014A0
// Sniper2_Collection_RenderedObjectives::ResetTimerAtIndex
void Sniper2_Collection_RenderedObjectives::ResetTimerAtIndex(unsigned int uObjectiveIndex)
{
    ASURA_ASSERTF(uObjectiveIndex < s_xObjectivesRenderList.GetSize(), "Index '%u' out of range.  There are less than '%u' objectives in the render list", uObjectiveIndex, uObjectiveIndex);
    if (uObjectiveIndex < s_xObjectivesRenderList.GetSize())
    {
        Asura_ClientEntity_Objective *pxObjective = Asura_ClientEntity_Objective::FindEntity(s_xObjectivesRenderList[uObjectiveIndex].m_uAsuraObjective);
        if (pxObjective != NULL)
        {
            if (pxObjective->GetIsPermanentDisplay())
            {
                s_xObjectivesRenderList[uObjectiveIndex].m_fDisplay_LifeSpan = -1.0f;
            }
            else
            {
                s_xObjectivesRenderList[uObjectiveIndex].m_fDisplay_LifeSpan = 0.0f;
            }
        }
    }
}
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
// match: 0x017016C0
// Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective::Render
bool Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective::Render() const
{
    const Asura_ClientEntity_Objective *pxObjective = Asura_ClientEntity_Objective::FindEntity(m_uAsuraObjective);
    if (pxObjective != NULL)
    {
        if (!m_bRemoved && Asura_HashedLocalisedText::IsValidString(pxObjective->GetTextPage(), pxObjective->GetTextHash()))
        {
            wchar_t szText[256];
            szText[0] = L'\0';
            if (m_bNewObjective)
            {
                if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x7D99AF7E))
                {
                    Asura_StringUtil::Concatenate(szText, Asura_HashedLocalisedText::GetString(0x33155F, 0x7D99AF7E), 256u);
                }
            }
            else if (m_bObjectiveUpdated)
            {
                if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x364CC799))
                {
                    Asura_StringUtil::Concatenate(szText, Asura_HashedLocalisedText::GetString(0x33155F, 0x364CC799), 256u);
                }
            }
            else if (pxObjective->IsComplete())
            {
                if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x20BC261B))
                {
                    Asura_StringUtil::Concatenate(szText, Asura_HashedLocalisedText::GetString(0x33155F, 0x20BC261B), 256u);
                }
            }
            else if (pxObjective->IsFailed())
            {
                if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x20BC261B))
                {
                    Asura_StringUtil::Concatenate(szText, Asura_HashedLocalisedText::GetString(0x33155F, 0x31A9599F), 256u);
                }
            }
            if (m_uState != 2 && m_uState != 3)
            {
                Asura_StringUtil::Concatenate(szText, pxObjective->GetObjectiveText(), 256u);
            }
            const unsigned int uTargetCount = pxObjective->GetTargetValue();
            if (uTargetCount != 0 && !pxObjective->IsComplete() && !pxObjective->IsFailed())
            {
                Asura_CommandConsole::Printf(L"%s (%u / %u)", szText, m_uCurrentValue, uTargetCount);
            }
            else
            {
                Asura_CommandConsole::Printf(szText);
            }
            return true;
        }
        else
        {
            Asura_CommandConsole::Printf(L"");
            return true;
        }
    }
    return false;
}
// match: 0x01701A30
// Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective::operator==
bool Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective::operator==(const Sniper2_Collection_RenderedObjectives::Sniper2_Rendered_Objective &xOtherObjective) const
{
    if (m_uAsuraObjective == xOtherObjective.m_uAsuraObjective && m_uObjectiveNumber == xOtherObjective.m_uObjectiveNumber && m_uState == xOtherObjective.m_uState && m_uCurrentValue == xOtherObjective.m_uCurrentValue && m_bIsUpdatingTimer == xOtherObjective.m_bIsUpdatingTimer && m_bObjectiveUpdated == xOtherObjective.m_bObjectiveUpdated) {
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 4130
// data: 0x01A051F8
const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_PAGE_HASH_SHOT_SCORE_TEXT_PAGE = 0x0033155F;
// data: 0x01A051FC
const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_MOVING_TARGET = 0xE6BD2F5F;
// data: 0x01A05200
const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_MOVING_TARGET_SPECIAL = 0x845C47D9;
// data: 0x01A05204
const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_MULTI_KILL = 0xE1E2FAFA;
// data: 0x01A05208
const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_KILL = 0x6D023434;
// data: 0x01A0520C
const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_TARGET_HEAD = 0x7BF00814;
// data: 0x01A05210
const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_TARGET_VITAL = 0x02D85C58;
// data: 0x01A05214
const unsigned int Sniper2_HUD_ShotScoreTracker::s_uSNIPER2_TEXT_HASH_SHOT_SCORE_TARGET_DETONATION = 0x077E1437;
// data: 0x01A05218
const unsigned int Sniper2_HUD_ShotScoreTracker::s_uShotLocationTextIDs[4] = { 0, s_uSNIPER2_TEXT_HASH_SHOT_SCORE_TARGET_HEAD, s_uSNIPER2_TEXT_HASH_SHOT_SCORE_TARGET_VITAL, s_uSNIPER2_TEXT_HASH_SHOT_SCORE_TARGET_DETONATION };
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
    if (fScore > 0.0f)
    {
        s_xPendingShotResult.m_fScore = fScore;
        s_xQualifiedShotResult = s_xPendingShotResult;

        s_fDisplayTimer = dvs_fRewardPopupTime;

        Sniper2_Actor_HUDHandler::DisplayShotScore(true);
    }
}
// match: 0x01701D60
// Sniper2_HUD_ShotScoreTracker::GetMovingTargetString
const wchar_t *Sniper2_HUD_ShotScoreTracker::GetMovingTargetString(const Shot &xCurrentShot)
{

    const unsigned int uStringHash = xCurrentShot.m_eShotLocation != SL_INVALID ? s_uSNIPER2_TEXT_HASH_SHOT_SCORE_MOVING_TARGET : s_uSNIPER2_TEXT_HASH_SHOT_SCORE_MOVING_TARGET_SPECIAL;

    return Asura_HashedLocalisedText::GetString(s_uSNIPER2_PAGE_HASH_SHOT_SCORE_TEXT_PAGE, uStringHash);
}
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
// match: 0x01701EA0
// Sniper2_HUD_ShotScoreTracker::GetQualifiedShotString
void Sniper2_HUD_ShotScoreTracker::GetQualifiedShotString(wchar_t *szString, const Sniper2_HUD_ShotScoreTracker::Shot &xCurrentShot)
{
    if (xCurrentShot.m_uVictomCount > 1)
    {
        const wchar_t *szShotString = GetMuliKillString();
        Asura_PrintfToBfr(szString, szShotString, Asura_StringUtil::GetLength(szShotString), true, xCurrentShot.m_uVictomCount);
    }
    else
    {
        unsigned int uLength = 1u;
        const bool bDisplayDistance = xCurrentShot.m_fDistance >= s_fDistanceThreshold;
        const bool bDisplayMovingTarget = xCurrentShot.m_fMovementSpeed >= s_fMovementSpeedThreshold;
        const bool bDisplayShotLocation = xCurrentShot.m_eShotLocation != SL_INVALID;
        if (bDisplayDistance)
        {
            wchar_t szDistanceString[10];
            szDistanceString[0] = L'\0';
            Asura_PrintfToBfr(szDistanceString, L"%3.1fm", 10u, true, xCurrentShot.m_fDistance);
            uLength += Asura_StringUtil::GetLength(szDistanceString);
            Asura_StringUtil::Concatenate(szString, szDistanceString, uLength);
        }
        if (bDisplayShotLocation)
        {
            if (bDisplayMovingTarget)
            {
                uLength++;
                Asura_StringUtil::Concatenate(szString, L" ", uLength);
                const wchar_t *szTargetString = GetMovingTargetString(xCurrentShot);
                uLength += Asura_StringUtil::GetLength(szTargetString);
                Asura_StringUtil::Concatenate(szString, szTargetString, uLength);
            }
            uLength++;
            Asura_StringUtil::Concatenate(szString, L" ", uLength);
            const wchar_t *szLocationString = GetStringFromShotLocation(xCurrentShot);
            uLength += Asura_StringUtil::GetLength(szLocationString);
            Asura_StringUtil::Concatenate(szString, szLocationString, uLength);
        }
        else if (bDisplayMovingTarget)
        {
            uLength++;
            Asura_StringUtil::Concatenate(szString, L" ", uLength);
            const wchar_t *szTargetString = GetMovingTargetString(xCurrentShot);
            uLength += Asura_StringUtil::GetLength(szTargetString);
            Asura_StringUtil::Concatenate(szString, szTargetString, uLength);
        }
        else
        {
            uLength++;
            Asura_StringUtil::Concatenate(szString, L" ", uLength);
            const wchar_t *szKillString = Asura_HashedLocalisedText::GetString(0x33155F, 0x6D023434);
            uLength += Asura_StringUtil::GetLength(szKillString);
            Asura_StringUtil::Concatenate(szString, szKillString, uLength);
        }
    }
}
// match: 0x01702260
// Sniper2_Actor_HUDHandler::GetIndicatorID
STORED_WIDGETS Sniper2_Actor_HUDHandler::GetIndicatorID(const unsigned int uMarker, const Asura_ClientEntity_Objective &xObjective, const Sniper2_ClientEntity_ObjectiveMarker &xMarker)
{
    switch (xMarker.GetMarkerType())
    {
        case Sniper2_ClientEntity_ObjectiveMarker::MARKER_DEFAULT:
        {
            if (dvs_UseObjectiveDisplayOption1)
            {
                if (xObjective.HasBreadcrumbs() && xMarker.IsBreadcrumb())
                {
                    if (s_bDisplayObjectiveIndicators && uMarker == xObjective.GetCurrentVolumeMarker())
                    {
                        return OBJECTIVE_INDICATOR_BREADCRUMB;
                    }
                }
                else
                {
                    return s_bDisplayObjectiveIndicators ? OBJECTIVE_INDICATOR_POSITION : OBJECTIVE_INDICATOR_POSITION_SMALL;
                }
            }
            else if (xObjective.HasBreadcrumbs())
            {
                if (xMarker.IsBreadcrumb())
                {
                    if (uMarker == xObjective.GetCurrentVolumeMarker())
                    {
                        return OBJECTIVE_INDICATOR_BREADCRUMB;
                    }
                }
                else if (xObjective.GetCurrentVolumeMarker() == 999 || s_bDisplayObjectiveIndicators)
                {
                    return s_bDisplayObjectiveIndicators ? OBJECTIVE_INDICATOR_POSITION : OBJECTIVE_INDICATOR_POSITION_SMALL;
                }
            }
            else
            {
                return s_bDisplayObjectiveIndicators ? OBJECTIVE_INDICATOR_POSITION : OBJECTIVE_INDICATOR_POSITION_SMALL;
            }
            break;
        }
        case Sniper2_ClientEntity_ObjectiveMarker::MARKER_A:
        {
            return OBJECTIVE_INDICATOR_A;
        }
        case Sniper2_ClientEntity_ObjectiveMarker::MARKER_B:
        {
            return OBJECTIVE_INDICATOR_B;
        }
        case Sniper2_ClientEntity_ObjectiveMarker::MARKER_C:
        {
            return OBJECTIVE_INDICATOR_C;
        }
        case Sniper2_ClientEntity_ObjectiveMarker::MARKER_D:
        {
            return OBJECTIVE_INDICATOR_D;
        }
        case Sniper2_ClientEntity_ObjectiveMarker::MARKER_E:
        {
            return OBJECTIVE_INDICATOR_E;
        }
        case Sniper2_ClientEntity_ObjectiveMarker::MARKER_F:
        {
            return OBJECTIVE_INDICATOR_F;
        }
        case Sniper2_ClientEntity_ObjectiveMarker::MARKER_G:
        {
            return OBJECTIVE_INDICATOR_G;
        }
        case Sniper2_ClientEntity_ObjectiveMarker::MARKER_H:
        {
            return OBJECTIVE_INDICATOR_H;
        }
        case Sniper2_ClientEntity_ObjectiveMarker::MARKER_I:
        {
            return OBJECTIVE_INDICATOR_I;
        }
        case Sniper2_ClientEntity_ObjectiveMarker::MARKER_J:
        {
            return OBJECTIVE_INDICATOR_J;
        }
        case Sniper2_ClientEntity_ObjectiveMarker::MARKER_K:
        {
            return OBJECTIVE_INDICATOR_K;
        }
    }
    return NUM_STORED_WIDGETS;
}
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
