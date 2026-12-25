#include "Actor/Sniper2_Actor_InputHandler.h"

#include "Actor/Sniper2_Actor_HeartRateHandler.h"
#include "Camera/Sniper2_Actor_Camera.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_HUDPromptHandler.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Actor/Sniper2_Actor_PhysicsObjectHandler.h"
#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "Inventory/Items/Sniper2_InventoryItem_Projectile.h"
#include "Camera/Sniper2_Bullet_Camera.h"
#include "Camera/Sniper2_Spectator_Camera.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_BitPacker.h"
#include "Core/Asura_Core.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Profile/Sniper2_PlayerProfile_Controls.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/PhysicalObject/Actor/Sniper2_Actor_Messages.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Triggers/Asura_ClientEntity_VolumeTrigger.h"
#include "Entity/Triggers/Asura_ServerEntity_ActionTrigger.h"
#include "Entity/Triggers/Sniper2_ClientEntity_Airlock.h"
#include "Entity/Triggers/Sniper2_ClientEntity_InteractionTrigger.h"
#include "Entity/Triggers/Sniper2_ClientEntity_SearchTrigger.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "FrontEnd/Sniper2_FrontEnd_Multiplayer.h"
#include "Input/Asura_ControlManager.h"
#include "Input/Asura_ControlMapping_Axis.h"
#include "Input/Asura_Input.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Items/Sniper2_InventoryItem_Weapon.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Sniper2_Inventory_Group.h"
#include "Inventory/Sniper2_Inventory_Item.h"
#include "Inventory/Sniper2_Inventory_System.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_Player.h"
#include "Rendering/Asura_Render.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "SpecialFX/PFX/Asura_PFX_Enums.h"

// data: 0x01A07BC0
static const float fSNIPER2_INPUT_DEADZONE = 0.1f;
// data: 0x01A07BC4
static const float fSNIPER2_INPUT_MEDIUM_MOVEMENT_SPEED_THRESHOLD = 0.8f;
// data: 0x01A07BD0
static const float fCUTSCENE_MIN_PLAYING_TIME = 1.0f;



// data: 0x01A3954C
static float dbg_fSniper2_TurnSpeed = 3.0f;
// data: 0x01A39550
static float dvs_fRecoilVelScale = 0.01f;
// data: 0x01A39554
static bool dvs_bThreeStepZoom = true;
// data: 0x01A39555
bool Sniper2_Actor_InputHandler::s_bDefaultZoomEnabled = true;
// data: 0x01A39556
bool Sniper2_Actor_InputHandler::s_bRunAtWallEnabled = true;
// data: 0x01E67E10
static float dbg_fGimbalEpsilonUp = Asura_Maths::DegToRad(5.0f);
// data: 0x01E67E14
static float dbg_fGimbalEpsilonDown = Asura_Maths::DegToRad(15.0f);
// data: 0x01E67DE4
static bool dvs_bUseScopeMomentum = false;
// data: 0x01A39558
static float dvs_fScopeMomentumTurn = -0.1f;
// data: 0x01A3955C
static float dvs_fScopeMomentumDecay = 0.5f;
// data: 0x01A39560
static float dvs_fMinAimTime = 0.5f;
// data: 0x01A39564
static float dvs_fFastTurnSpeed = 15.0f;
// data: 0x01A39568
static float dvs_fWeaponCycleDelay = 0.3f;
// data: 0x01A3956C
static float dvs_fSniper2_Airlock_PlayerRadius = 0.5f;
// data: 0x01A39570
static float dvs_fSniper2_Airlock_FastSafety = 2.5f;
// data: 0x01A39574
static float dvs_fSniper2_Airlock_SlowSafety = 0.5f;
// data: 0x01A39578
static float dvs_fSniper2_Airlock_MaxDeflectDP = 0.8f;

// data: 0x01A3957C
float Sniper2_Actor_InputHandler::s_fBaseTurnSpeed = 1.5f;

// data: 0x01A39580
unsigned int Sniper2_Actor_InputHandler::s_auInputMappingHashes[NUM_INPUT_MAPPINGS] = {
    0x14D933DAu, 0x14D9342Fu, 0xDB345ECBu, 0xDFE22CA0u,
    0x320C2C95u, 0xAFD012A0u, 0x34C010F5u, 0xB283F700u,
    0x469E99AAu, 0xB68DF3BFu, 0x4A1F57EAu, 0x4A1F5968u,
    0xF9715912u, 0x17D0F7A7u, 0xCFED4DDBu, 0x9656E430u,
    0x065825F6u, 0x00018621u, 0x6129B4EAu, 0x502B6460u,
    0x7932BA4Au, 0xE8B07AD9u, 0xE8B17336u, 0x2DB6DEE5u,
    0x85C154FAu, 0x2D919F2Du, 0x805CC442u, 0x805DBC9Fu,
    0x0035EA01u, 0x002FD85Cu, 0xAF6A75BAu, 0x065FC924u,
    0xC84A8199u, 0x002FF636u, 0xA8C170BBu, 0xEF1BCACBu,
    0x746DE050u, 0x428FF461u, 0x3FA06E5Au, 0x38A73D12u,
    0x4A8F4C74u, 0x7AB9AFCDu, 0x82E7E2D1u, 0x4168CD28u,
    0xC0DB58B4u, 0x21FF9636u, 0x05A753B7u, 0xBFE65BE9u,
    0x0771945Eu, 0x9DA82B20u, 0xC5150A7Cu, 0xC0395775u,
    0x91678EC6u, 0x3937B48Eu, 0xDFA98F89u, 0xDFAA87E6u,
    0xF9715911u, 0x34B9E0E2u, 0x1E6F0559u, 0x3C8C739Fu,
    0x926519C3u, 0xD2652D0Bu, 0xC9FA65A8u, 0x30C7BE43u
};

// data: 0x01A39680
float Sniper2_Actor_InputHandler::s_fLookAssistFarRange = 30.0f;
// data: 0x01A39684
float Sniper2_Actor_InputHandler::s_fLookAssistNearRange = 2.0f;
// data: 0x01A39688
float Sniper2_Actor_InputHandler::s_fLookAssistOuterMultiplier = 2.0f;
// data: 0x01A3968C
float Sniper2_Actor_InputHandler::s_fLookAssistInnerMultiplier = 1.0f;

// data: 0x01A39690
float Sniper2_Actor_InputHandler::s_fScopeTurnInputThreshold = 0.1f;
// data: 0x01A39694
float Sniper2_Actor_InputHandler::s_fScopeTurnAngleThreshold = 0.5f;
// data: 0x01A39698
float Sniper2_Actor_InputHandler::s_fScopeWobbleResumeDelay = 0.1f;
// data: 0x01A3969C
float Sniper2_Actor_InputHandler::s_fScopeStandRecoilBoost = 0.2f;
// data: 0x01A396A0
float Sniper2_Actor_InputHandler::s_fScopeHRRecoilBoost = 0.01f;
// data: 0x01A396A4
float Sniper2_Actor_InputHandler::s_fScopeDamageKickMin = 0.05f;
// data: 0x01A396A8
float Sniper2_Actor_InputHandler::s_fScopeDamageKickMax = 0.15f;
// data: 0x01A396AC
float Sniper2_Actor_InputHandler::s_fScopeSpring = 5.0f;
// data: 0x01A396B0
float Sniper2_Actor_InputHandler::s_fScopeDamp = 2.5f;
// data: 0x01A396B4
float Sniper2_Actor_InputHandler::s_fScopeXFreq = 0.98f;
// data: 0x01A396B8
float Sniper2_Actor_InputHandler::s_fScopeXFreqHRBoost = 0.001f;
// data: 0x01A396BC
float Sniper2_Actor_InputHandler::s_fScopeXFreqStandBoost = 0.5f;
// data: 0x01A396C0
float Sniper2_Actor_InputHandler::s_fScopeYFreq = 2.21f;
// data: 0x01A396C4
float Sniper2_Actor_InputHandler::s_fScopeYFreqHRBoost = 0.001f;
// data: 0x01A396C8
float Sniper2_Actor_InputHandler::s_fScopeYFreqStandBoost = 0.5f;
// data: 0x01A396CC
float Sniper2_Actor_InputHandler::s_fScopeXAmp = 0.0025f;
// data: 0x01A396D0
float Sniper2_Actor_InputHandler::s_fScopeXAmpHRBoost = 0.0001f;
// data: 0x01A396D4
float Sniper2_Actor_InputHandler::s_fScopeYAmp = 0.01f;

// data: 0x01A396D8
float Sniper2_Actor_InputHandler::s_fSavedTimeScale = 1.0f;
// data: 0x01E67DE8
float Sniper2_Actor_InputHandler::s_fAnimatorTurnSpeedScaleX = 0.0f;
// data: 0x01E67DEC
float Sniper2_Actor_InputHandler::s_fAnimatorTurnSpeedScaleY = 0.0f;
// data: 0x01E67DF0
float Sniper2_Actor_InputHandler::s_fTimeInLockedAirlock = 0.0f;

// data: 0x01A396DC
static float dbg_fAimDirectionLimitAngleLeewayMultiplier = 1.05f;






































































// match: 0x0170C240
// Sniper2_Actor_InputHandler::GetControlMappingHash
unsigned int Sniper2_Actor_InputHandler::GetControlMappingHash(unsigned int uIndex)
{
    if (uIndex < NUM_INPUT_MAPPINGS) {
        return s_auInputMappingHashes[uIndex];
    }

    return 0;
}























// match: 0x0170C290
// Sniper2_Actor_InputHandler::Sniper2_Actor_InputHandler
Sniper2_Actor_InputHandler::Sniper2_Actor_InputHandler(const unsigned int uOwnerGuid)
    : m_uOwnerGuid(uOwnerGuid),
      m_uOwnerPuppetGuid(ASURA_GUID_UNREGISTERED),
      m_xMovementInput(Asura_Maths::ZeroVector3),
      m_xTrueInput(Asura_Maths::ZeroVector3),
      m_xLookInput(Asura_Maths::ZeroEuler3),
      m_xMapFirstPerson(NUM_INPUT_MAPPINGS),
      m_xMapCutscene(NUM_INPUT_MAPPINGS),
      m_xMapSpectatorCam(NUM_INPUT_MAPPINGS),
      m_xMapBulletCam(NUM_INPUT_MAPPINGS),
      m_pxCurrentControlMap(NULL),
      m_fTurnSize(0.0f),
      m_xScopeWobbleOffset(Asura_Maths::ZeroVector2),
      m_fScopeWobbleXPhase(0.0f),
      m_fScopeWobbleYPhase(0.0f),
      m_fScopeWobbleScale(0.0f),
      m_fScopeWobblePause(0.0f),
      m_fScopeRecoil(0.0f),
      m_xScopeKick(Asura_Maths::ZeroVector2),
      m_xScopeKickVelocity(Asura_Maths::ZeroVector2),
      m_fScopeKickLastHealth(0.0f),
      m_xScopeMomentum(Asura_Maths::ZeroVector2),
      m_eCurrentAim(AT_NOT_AIMING),
      m_ePreviousAim(AT_NOT_AIMING),
      m_fTimeInAim(0.0f),
      m_eRequestedAim(AT_NOT_AIMING),
      m_bScopeADSToggled(false),
      m_bScopeToggled(false),
      m_bADSToggled(false),
      m_bBinsToggled(false),
      m_fCurrentWeaponZoom(0.0f),
      m_uCycledWeapon(0),
      m_fWeaponCycleTimer(0.0f),
      m_bLockCamera(false),
      m_bLockZoom(false),
      m_uLockZoomTarget(ASURA_GUID_UNREGISTERED),
      m_fLockZoomCone(0.0f),
      m_bUsingSpectatorOrKillCam(false),
      m_fSprintTimer(0.0f),
      m_fMaxSprintTime(5.0f),
      m_fSprintCoolDownTime(3.0f),
      m_fSprintCoolDownTimer(0.0f),
      m_fSprintCameraTurnSpeedReduction(0.0f),
      m_bSprintCoolDown(false),
      m_uFlags(0)
{
    m_pxCurrentControlMap = &m_xMapFirstPerson;
    Asura_ControlManager::AddDefaultControls(m_uOwnerGuid, m_pxCurrentControlMap);

    RefreshBlueprintData();
    Platform_InitialiseControlMap();

    Sniper2_Settings::GetPlayerProfile().SetFPKeyMappings(m_xMapFirstPerson);
    Sniper2_Settings::GetPlayerProfile().ApplyControllerConfig();

    for (unsigned int u = 0; u < NUM_INPUT_MAPPINGS; ++u) {
        m_abControlDisableFlags[u] = false;
    }

    s_fTimeInLockedAirlock = 0.0f;
}





// match: 0x0170C6E0
// Sniper2_Actor_InputHandler::~Sniper2_Actor_InputHandler
Sniper2_Actor_InputHandler::~Sniper2_Actor_InputHandler()
{
    Asura_ControlManager::RemoveDefaultControls(m_uOwnerGuid);
    Sniper2_Settings::GetPlayerProfile().UnsetFPKeyMappings();
}
// match: 0x0170C7D0
// Sniper2_Actor_InputHandler::AddConsoleVars
void Sniper2_Actor_InputHandler::AddConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Player.ContextMovePrompted", &Sniper2_Actor_MoveTestsHandler::s_bContextMovePrompted);
    Asura_CommandConsole::AddVar(L"Player.ScopeUseDefaultZoom", &s_bDefaultZoomEnabled);
    Asura_CommandConsole::AddVar(L"Player.UseRunAtWallTests", &s_bRunAtWallEnabled);
    Asura_CommandConsole::AddVar(L"Player.FirstPersonTurnSpeedX", &s_fAnimatorTurnSpeedScaleX, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"Player.FirstPersonTurnSpeedY", &s_fAnimatorTurnSpeedScaleY, 0.0f, 1.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.TimeInLockedAirlock", &s_fTimeInLockedAirlock, 0.0f, LargeFloat);
    Asura_CommandConsole::AddVar(L"Player.Scope.RecoilVelScale", &dvs_fRecoilVelScale, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"Player.Scope.ThreeStepZoom", &dvs_bThreeStepZoom);
    Asura_CommandConsole::AddVar(L"Player.Scope.UseScopeMomentum", &dvs_bUseScopeMomentum);
    Asura_CommandConsole::AddVar(L"Player.Scope.ScopeMomentumTurn", &dvs_fScopeMomentumTurn, -100.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"Player.Scope.ScopeMomentumDecay", &dvs_fScopeMomentumDecay, -100.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"Player.FastTurnSpeedValue", &dvs_fFastTurnSpeed, 0.0f, 100.0f);
    Asura_CommandConsole::AddVar(L"Player.WeaponCycleDelay", &dvs_fWeaponCycleDelay, 0.0f, 10.0f);
}



// match: 0x0170C9E0
// Sniper2_Actor_InputHandler::Reset
void Sniper2_Actor_InputHandler::Reset()
{
    ResetLookAndMovement();
    ResetScopeDrift();
    ResetZoom();

    m_bUsingSpectatorOrKillCam = false;
    m_fSprintTimer = 0.0f;
    m_fSprintCoolDownTimer = 0.0f;
    m_bSprintCoolDown = false;
    m_bLockCamera = false;
    m_bLockZoom = false;
    m_uLockZoomTarget = ASURA_GUID_UNREGISTERED;
    m_fLockZoomCone = 0.0f;

    s_fTimeInLockedAirlock = 0.0f;

    for (unsigned int u = 0; u < NUM_INPUT_MAPPINGS; ++u) {
        m_abControlDisableFlags[u] = false;
    }
}


// match: 0x0170CB20
// Sniper2_Actor_InputHandler::WriteToChunkStream
void Sniper2_Actor_InputHandler::WriteToChunkStream(Asura_Chunk_Stream &xChunkStream)
{
    xChunkStream << CURRENT_CHUNK_VERSION;
    xChunkStream << m_bLockCamera;
    xChunkStream << m_bLockZoom;
    xChunkStream << m_uLockZoomTarget;
    xChunkStream << m_fLockZoomCone;
    xChunkStream << NUM_INPUT_MAPPINGS;

    for (unsigned int u = 0; u < NUM_INPUT_MAPPINGS; ++u) {
        xChunkStream << m_abControlDisableFlags[u];
    }
}
// match: 0x0170CC20
// Sniper2_Actor_InputHandler::ReadFromChunkStream
void Sniper2_Actor_InputHandler::ReadFromChunkStream(Asura_Chunk_Stream &xChunkStream)
{
    unsigned int uVersion;
    xChunkStream >> uVersion;

    if (uVersion == CURRENT_CHUNK_VERSION) {
        xChunkStream >> m_bLockCamera;
        xChunkStream >> m_bLockZoom;
        xChunkStream >> m_uLockZoomTarget;
        xChunkStream >> m_fLockZoomCone;

        unsigned int uMappingsInChunk;
        xChunkStream >> uMappingsInChunk;

        for (unsigned int u = 0; u < uMappingsInChunk; ++u) {
            if (u < NUM_INPUT_MAPPINGS) {
                xChunkStream >> m_abControlDisableFlags[u];
            } else {
                bool bTemp;
                xChunkStream >> bTemp;
            }
        }
        return;
    }



    ASURA_ASSERT(0, "Old version of Sniper2_Actor_InputHandler chunk, ignoring");
}
// match: 0x0170CE20
// Sniper2_Actor_InputHandler::ResetLookAndMovement
void Sniper2_Actor_InputHandler::ResetLookAndMovement()
{
    m_xMovementInput.Zero();
    m_xTrueInput.Zero();
    m_xLookInput.Zero();

    Sniper2_ClientEntity_Actor *pxPuppet = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerPuppetGuid);
    if (pxPuppet != NULL) {
        pxPuppet->SetMovementSpeed(SNIPER2_MOVESPEED_BEGIN);
        pxPuppet->SetMovementDirection(Asura_Maths::ZeroAVector3, -1.0f);
    }
}

// match: 0x0170CEE0
// Sniper2_Actor_InputHandler::ResetZoom
void Sniper2_Actor_InputHandler::ResetZoom()
{
    m_bScopeADSToggled = false;
    m_bScopeToggled = false;
    m_bADSToggled = false;
    m_bBinsToggled = false;
}




// match: 0x0170CF50
// Sniper2_Actor_InputHandler::UpdateCurrentControlMap
void Sniper2_Actor_InputHandler::UpdateCurrentControlMap()
{
    if (Asura_Render::GetCutsceneHasCameraControl()) {
        PushControlsIfNecessary(&m_xMapCutscene);
    } else if (Sniper2_Game_Core::IsBulletCamActive()) {
        PushControlsIfNecessary(&m_xMapBulletCam);
    } else if (IsUsingSpectatorOrKillCam()) {
        PushControlsIfNecessary(&m_xMapSpectatorCam);
    } else {
        PopControlsIfNecessary();
    }
}











// match: 0x0170D020
// Sniper2_Actor_InputHandler::Update
Asura_Message *Sniper2_Actor_InputHandler::Update(unsigned int uPuppetGuid)
{
    Sniper2_ClientEntity_Actor *pxClientActor = Sniper2_ClientEntity_Actor::FindEntity(uPuppetGuid);
    bool bAllowObjectives = false;
    bool bAllowMPChat = false;

    m_bFireControlConsumed = 0;

    if (!Sniper2_FrontEnd_InGame::IsPauseMenuOpen(false)) {
        if (Asura_Render::GetCutsceneHasCameraControl() && Asura_Timers::GetGameTimeScale() != 0.0f) {
            if (Asura_Cutscene_System::GetCanSkipCutscenes(fCUTSCENE_MIN_PLAYING_TIME)) {
                if (Asura_Input::DebouncedHasAnyKeyBeenPressed(false) && GetControlMapValue(TOGGLE_PAUSED) == 0.0f) {
                    Sniper2_Actor_HUDPromptHandler::AddInfoPromptForSkipCutscene();
                }

                if (GetControlMapValue(SKIP_CUTSCENE) != 0.0f) {
                    Asura_Cutscene_System::CheckAndRequestSkipCutscenes(fCUTSCENE_MIN_PLAYING_TIME);
                }
            }

            if (pxClientActor != NULL && !pxClientActor->IsDead()) {
                pxClientActor->SetIdleForFidget(false);
            }
        } else if (IsUsingSpectatorOrKillCam()) {
            bAllowMPChat = true;
        } else if (!Sniper2_Game_Core::IsBulletCamActive()) {
            if (pxClientActor != NULL && !pxClientActor->IsDead()) {
                UpdateLookInput(*pxClientActor);
                UpdateMovementInput(*pxClientActor);
                UpdateMovement(*pxClientActor);
                UpdateAiming(*pxClientActor);
                UpdateWeapons(*pxClientActor);
                UpdateItems(*pxClientActor);
                UpdateInteractions(*pxClientActor);

                pxClientActor->SetIdleForFidget(IsIdle() && !pxClientActor->IsMounted());
            } else {
                SetAimType(AT_NOT_AIMING);
            }

            bAllowObjectives = true;
            bAllowMPChat = true;

            if (GetControlMapValue(COMPASS) != 0.0f) {
                Sniper2_Actor_HUDHandler::RegisterObjectiveInfoForDisplay();
            }
        }
    }

    if (GetControlMapValue(TOGGLE_PAUSED) != 0.0f) {
        Sniper2_FrontEnd_InGame::RequestPauseMenu();
    } else if (bAllowObjectives && GetControlMapValue(OBJECTIVES) != 0.0f) {
        Asura_ServerEntity_ActionTrigger::TriggerAction(0xA0F8C73D);
        Sniper2_FrontEnd_InGame::RequestMapAndObjectivesScreen(true);
    }

    if (bAllowMPChat) {
        if (GetControlMapValue(MP_GAME_CHAT) != 0.0f) {
            Sniper2_FrontEnd_Multiplayer::RequestChatEntry(false);
        } else if (GetControlMapValue(MP_GAME_TEAM_CHAT) != 0.0f) {
            Sniper2_FrontEnd_Multiplayer::RequestChatEntry(true);
        }
    }

    Sniper2_FrontEnd_InGame::ProcessMenuPageRequests();

    if (Asura_Network::IsSendingDataAtEndOfFrame() && pxClientActor != NULL) {
        return CreatePlayerCommandMessageToServer(*pxClientActor);
    } else {
        return NULL;
    }
}
































































// match: 0x0170D460
// Sniper2_Actor_InputHandler::GetKeyOrAxisForControl
unsigned short Sniper2_Actor_InputHandler::GetKeyOrAxisForControl(const Asura_ControlMapping &xCurrentMapping, ASURA_CONTROL_MAPPING_TYPES &eControlType, bool &bIsAxis, bool bUseAxisNegativeID) const
{
    unsigned short uKeyID = 0;

    eControlType = xCurrentMapping.GetType();
    bIsAxis = (eControlType == ASURA_CONTROL_MAPPING_AXIS);

    if (bIsAxis) {
        unsigned int uPositiveMapping = 0;
        unsigned int uNegativeMapping = 0;
        static_cast<const Asura_ControlMapping_Axis &>(xCurrentMapping).GetKeyIds(uPositiveMapping, uNegativeMapping);
        uKeyID = static_cast<unsigned short>(bUseAxisNegativeID ? uNegativeMapping : uPositiveMapping);
    } else {
        uKeyID = static_cast<unsigned short>(xCurrentMapping.GetControlID());
    }

    return uKeyID;
}



// match: 0x0170D5E0
// Sniper2_Actor_InputHandler::GetKeyOrAxisForControl
unsigned short Sniper2_Actor_InputHandler::GetKeyOrAxisForControl(unsigned int uControlID, unsigned int &uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES &eControlType, bool &bIsAxis, bool bUseAxisNegativeID) const
{
    const Asura_ControlMapping *pxCurrentMapping = Platform_GetCorrectControlMapping(uControlID, uCurrentControllerIndex);
    if (pxCurrentMapping != NULL) {
        return GetKeyOrAxisForControl(*pxCurrentMapping, eControlType, bIsAxis, bUseAxisNegativeID);
    }

    return static_cast<unsigned short>(Asura_Input::GetNumKeys(uCurrentControllerIndex));
}
// match: 0x0170D680
// Sniper2_Actor_InputHandler::UpdateInteractions
void Sniper2_Actor_InputHandler::UpdateInteractions(Sniper2_ClientEntity_Actor &xClient)
{
    unsigned int uNewResusTarget = ASURA_GUID_UNREGISTERED;

    m_bInteractControlConsumed = xClient.IsIncapacitated();

    const bool bIsBlockingMove = xClient.IsCarryingBody() || xClient.IsInCover(false) ||
        (xClient.IsMoveInProgress() && !xClient.DoesMoveAllowContextMoves());

    Sniper2_Inventory_Item *pxCurrentItem = xClient.GetCurrentItem();
    const bool bUsingWeapon = (pxCurrentItem != NULL) ?
        (((pxCurrentItem->GetWeaponType() == SNIPER2_WT_GRENADE || pxCurrentItem->GetWeaponType() == SNIPER2_WT_ROCK) && pxCurrentItem->IsUsing(true)) ||
        IsScoped() || LookingThroughBins()) : false;

    Sniper2_Actor_MoveTestsHandler *pxMoveTestHandler = xClient.GetMoveTestsHandler();
    if (pxMoveTestHandler != NULL && !m_bInteractControlConsumed && !bUsingWeapon && (!bIsBlockingMove || xClient.IsResuscitating())) {
        const Sniper2_ClientEntity_PlayerInfo *pxOtherPlayer = Sniper2_ClientEntity_PlayerInfo::FindEntity(Sniper2_Game_Core::FindOtherPlayerGuid());
        if (pxOtherPlayer != NULL) {
            unsigned int uTeamMateGuid = pxOtherPlayer->GetPuppetGuid();
            if (uTeamMateGuid != ASURA_GUID_UNREGISTERED) {
                const Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(uTeamMateGuid);
                if (pxActor != NULL && pxActor->IsIncapacitated()) {
                    if (pxMoveTestHandler->CheckResuscitation(*pxActor, xClient.IsResuscitating())) {
                        uNewResusTarget = uTeamMateGuid;
                        Sniper2_Actor_HUDPromptHandler::AddActionPromptForMove(19, NULL, ASURA_GUID_UNREGISTERED);
                    }
                }
            }
        }
    }

    xClient.SetResuscitationTarget(uNewResusTarget);
    m_bInteractControlConsumed |= (uNewResusTarget != ASURA_GUID_UNREGISTERED);

    if (GetControlMapValue(INTERACT) != 0.0f && uNewResusTarget != ASURA_GUID_UNREGISTERED) {
        if (!xClient.IsResuscitating()) {
            xClient.SetResuscitating(true);
            Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_RESUSCITATION_START, sizeof(Sniper2_Message_Resuscitation_Start), 0, NULL);
            if (pxMessage != NULL) {
                Sniper2_Message_Resuscitation_Start *pxData = static_cast<Sniper2_Message_Resuscitation_Start *>(pxMessage->GetData());
                pxData->m_uResuscitationTarget = uNewResusTarget;
                pxMessage->SetFromGuid(xClient.GetGuid());
                pxMessage->SetToGuid(xClient.GetGuid());
                pxMessage->UseGuaranteedDelivery();
                Asura_Network::Send(pxMessage, true, true);
            }
        }
    } else if (xClient.IsResuscitating()) {
        Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_RESUSCITATION_ABORT, 0, 0, NULL);
        if (pxMessage != NULL) {
            pxMessage->SetFromGuid(xClient.GetGuid());
            pxMessage->SetToGuid(xClient.GetGuid());
            pxMessage->UseGuaranteedDelivery();
            Asura_Network::Send(pxMessage, true, true);
        }
        xClient.SetResuscitating(false);
    }

    if (!m_bInteractControlConsumed && !bUsingWeapon && (!bIsBlockingMove || xClient.IsPlayerOnGS2())) {
        for (Asura_Hashed_List_It<Sniper2_ClientEntity_InteractionTrigger> xInteractionIt(Sniper2_ClientEntity_InteractionTrigger::GetList(), true);
             !xInteractionIt.Done() && !m_bInteractControlConsumed;
             xInteractionIt.Next()) {
            Sniper2_ClientEntity_InteractionTrigger *pxInteraction = xInteractionIt.GetCurrent();
            if (pxInteraction != NULL && pxInteraction->GetClassification() != 0x8020) {
                if (pxInteraction->CanBeTriggered()) {
                    m_bInteractControlConsumed = 1;
                    if (GetControlMapValue(INTERACT) != 0.0f) {
                        pxInteraction->SetTriggered();
                    }
                }
            }
        }

        for (Asura_Hashed_List_It<Sniper2_ClientEntity_SearchTrigger> xSearchIt(Sniper2_ClientEntity_SearchTrigger::GetList(), true);
             !xSearchIt.Done(); xSearchIt.Next()) {
            Sniper2_ClientEntity_SearchTrigger *pxSearch = xSearchIt.GetCurrent();
            if (pxSearch != NULL) {
                if (!m_bInteractControlConsumed && pxSearch->ProcessInput(GetControlMapValue(SEARCH) != 0.0f)) {
                    m_bInteractControlConsumed = 1;
                }
            }
        }
    }
}










































// match: 0x0170DF70
// Sniper2_Actor_InputHandler::UpdateLookInput
void Sniper2_Actor_InputHandler::UpdateLookInput(Sniper2_ClientEntity_Actor &xClient)
{
    if (GetControlMapValue(CAMERA_OFFSET_SWAP) != 0.0f) {
        Sniper2_Actor_Camera *pxCamera = xClient.GetActorCamera();
        if (pxCamera != NULL && IsAimingDownSights()) {
            pxCamera->SwapXOffset();
        }
    }

    Sniper2_ClientEntity_Actor::AimDirectionUsage eAimUsage = xClient.GetAimDirectionUsage();
    Asura_Euler_3 xInputOrientation(0.0f, 0.0f, 0.0f);
    Sniper2_Actor_Camera *pxCamera = xClient.GetActorCamera();
    if (pxCamera != NULL) {
        switch (pxCamera->GetCurrentMode()) {
            case Sniper2_Actor_Camera::THIRD_PERSON_CAM:
            case Sniper2_Actor_Camera::THROW_CAM:
                {
                    if (xClient.IsMounted()) {
                        xInputOrientation.x = GetControlMapValue(LOOK_UP_DOWN_TURRET);
                        xInputOrientation.y = GetControlMapValue(LOOK_LEFT_RIGHT_TURRET);
                    } else {
                        xInputOrientation.x = GetControlMapValue(LOOK_UP_DOWN);
                        xInputOrientation.y = GetControlMapValue(LOOK_LEFT_RIGHT);
                    }
                    break;
                }

            case Sniper2_Actor_Camera::FIRST_PERSON_CAM:
                {
                    float fTurnSpeedX = 0.0f;
                    float fTurnSpeedY = 0.0f;
                    float fScaleX = 0.0f;
                    float fScaleY = 0.0f;
                    if (m_pxCurrentControlMap != NULL) {
                        if (eAimUsage == Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED || eAimUsage == Sniper2_ClientEntity_Actor::AIM_DIRECTION_LIMIT) {
                            Sniper2_Actor_HeartRateHandler *pxHeartRateHandler = xClient.GetHeartRateHandler();
                            if (pxHeartRateHandler != NULL && pxHeartRateHandler->GetIsEmptyLung()) {
                                xInputOrientation.x = GetControlMapValue(LOOK_UP_DOWN_EMPTYLUNG);
                                xInputOrientation.y = GetControlMapValue(LOOK_LEFT_RIGHT_EMPTYLUNG);
                                fScaleX = m_pxCurrentControlMap->GetScale(LOOK_UP_DOWN_EMPTYLUNG);
                                fScaleY = m_pxCurrentControlMap->GetScale(LOOK_LEFT_RIGHT_EMPTYLUNG);
                            } else {
                                xInputOrientation.x = GetControlMapValue(LOOK_UP_DOWN_SCOPED);
                                xInputOrientation.y = GetControlMapValue(LOOK_LEFT_RIGHT_SCOPED);
                                fScaleX = m_pxCurrentControlMap->GetScale(LOOK_UP_DOWN_SCOPED);
                                fScaleY = m_pxCurrentControlMap->GetScale(LOOK_LEFT_RIGHT_SCOPED);
                            }
                            fTurnSpeedX = xInputOrientation.y / fScaleY;
                            fTurnSpeedY = xInputOrientation.x / fScaleX;
                            xInputOrientation *= GetZoomLookSpeedModifier(xClient);
                        }
                    }
                    break;
                }

            case Sniper2_Actor_Camera::ADS_CAM:
                {
                    xInputOrientation.x = GetControlMapValue(LOOK_UP_DOWN_ADS);
                    xInputOrientation.y = GetControlMapValue(LOOK_LEFT_RIGHT_ADS);
                    break;
                }

            default:
                {
                    break;
                }
        }
    }

    Sniper2_ControlsSettings xControlSettings = Sniper2_Settings::GetPlayerProfile().GetControlsSettings();
    xInputOrientation.x *= (xControlSettings.IsLookInverted() ? -1.0f : 1.0f);
    xInputOrientation.x *= xControlSettings.GetSensitivityY();
    xInputOrientation.y *= xControlSettings.GetSensitivityX();
    xInputOrientation *= s_fBaseTurnSpeed;

    if (xInputOrientation.MagnitudeSquared() > s_fScopeTurnInputThreshold * s_fScopeTurnInputThreshold) {
        m_fTurnSize += Asura_Maths::Sqrt(xInputOrientation.MagnitudeSquared());
    } else {
        m_fTurnSize = 0.0f;
    }

    xInputOrientation *= Asura_Timers::GetGameTimeSlice();

    Asura_Vector_3 xLookDir;
    xClient.GetLookDirection(xLookDir);

    if (!IsScoped() && !LookingThroughBins() && (xInputOrientation.x != 0.0f || xInputOrientation.y != 0.0f)) {
        Asura_Vector_3 xOrigin;
        xOrigin = *Asura_Camera::GetPosition();

        unsigned int uHitGuid;
        float fHitDistance;
        float fHitRadiusParametric;
        if (Sniper2_ClientEntity_Actor::TestRayAgainstTargetingSpheres(xOrigin, xLookDir, s_fLookAssistFarRange, xClient.GetGuid(), &uHitGuid, &fHitDistance, &fHitRadiusParametric)) {
            const Sniper2_ClientEntity_Actor *pxTarget = Sniper2_ClientEntity_Actor::FindEntity(uHitGuid);


































            ASURA_ASSERT(NULL != pxTarget, "Unable to find target entity");
            if (pxTarget != NULL) {
                Asura_Vector_3 xChestPos;
                pxTarget->GetChestPosition(xChestPos, true);
                Asura_Vector_3 xDir = xChestPos - xOrigin;
                xDir.Normalise();
                Asura_LOS_InputData xIn(xOrigin, xDir, xClient.GetGuid(), fHitDistance);
                const Asura_LOS_OutputData *xOut = Asura_LOS::TestAgainstEnvironment(&xIn);
                if (!xOut->m_bHitEnvironment) {
                    float fWeight = Asura_Maths::ClampToRange<float>((s_fLookAssistFarRange - fHitDistance) / (s_fLookAssistFarRange - s_fLookAssistNearRange), 0.0f, 1.0f);
                    fWeight = (1.0f - fHitRadiusParametric) * fWeight;
                    xInputOrientation *= Asura_Maths::Lerp(s_fLookAssistOuterMultiplier, s_fLookAssistInnerMultiplier, fWeight);
                }
            }
        }
    }

    if (xClient.GetMovementSpeed() == SNIPER2_MOVESPEED_FAST) {
        xInputOrientation.y *= m_fSprintCameraTurnSpeedReduction;
    }

    Sniper2_Actor_HeartRateHandler *pxHeartRateHandler = xClient.GetHeartRateHandler();
    if (pxHeartRateHandler != NULL && !pxHeartRateHandler->GetIsEmptyLung() && IsScoped() && dvs_bUseScopeMomentum) {
        m_xScopeMomentum -= m_xScopeMomentum * dvs_fScopeMomentumDecay * Asura_Timers::GetGameTimeSlice();
        m_xScopeMomentum.x += xInputOrientation.y * dvs_fScopeMomentumTurn * Asura_Timers::GetGameTimeSlice();
        m_xScopeMomentum.y += xInputOrientation.x * dvs_fScopeMomentumTurn * Asura_Timers::GetGameTimeSlice();
        if (Asura_Maths::Abs(xInputOrientation.x) < Asura_Maths::Abs(m_xScopeMomentum.y)) {
            xInputOrientation.x = m_xScopeMomentum.y;
        }
        if (Asura_Maths::Abs(xInputOrientation.y) < Asura_Maths::Abs(m_xScopeMomentum.x)) {
            xInputOrientation.y = m_xScopeMomentum.x;
        }
    } else {
        m_xScopeMomentum.Zero();
    }

    const Asura_Movement_System *pxMovementSystem = xClient.GetMovementSystem();
    const Asura_Move *pxCurrentMove = (pxMovementSystem != NULL) ? pxMovementSystem->GetCurrentMove() : NULL;
    if (xClient.GetPhysicsObjectHandler() && xClient.GetPhysicsObjectHandler()->GetPhysicsObject() && (pxCurrentMove == NULL || pxCurrentMove->GetOrientationUsage() != Asura_Move::ORIENTATION_SET_DIRECTLY)) {
        const float fCurrentPhysicsHeading = xClient.GetPhysicsObjectHandler()->GetPhysicsObject()->GetOrientation().Heading();
        Asura_Matrix_3x3 xOldOri;
        xClient.GetPhysicsObjectHandler()->GetOrientationPassedIntoPhysics().ToMatrix(xOldOri);
        const float fLastPhysicsHeading = xOldOri.Heading();
        Asura_Euler_3 xEulerRot(0.0f, Asura_Maths::RadiansToZeroMinimumRange(fCurrentPhysicsHeading - fLastPhysicsHeading), 0.0f);
        Asura_Quat xRot(xEulerRot);
        xLookDir = xRot.RotateVector(xLookDir);
    }

    Asura_Euler_3 xFlattenedEuler(0.0f, xClient.GetCurrentOrientation().Heading(), 0.0f);
    Asura_Matrix_3x3 xOri;
    xFlattenedEuler.ToMatrix(xOri);
    xLookDir = xOri.ApplyTranspose(xLookDir);

    Asura_Euler_3 xOSAim;
    xOSAim.x = Asura_Maths::ArcSine(-xLookDir.GetY());
    xOSAim.y = Asura_Maths::ArcTangent(xLookDir.GetX(), xLookDir.GetZ());

    Asura_Euler_3 xCachedOSAim(xOSAim);
    UpdateScopeDrift(xOSAim, xClient);

    float fTheta = Asura_Maths::ClampToRange<float>(xOSAim.x + xInputOrientation.x, -(Asura_Maths::Deg90 - dbg_fGimbalEpsilonDown), Asura_Maths::Deg90 - dbg_fGimbalEpsilonUp);
    float fPhi = Asura_Maths::RadiansToZeroCentredRange(xOSAim.y + xInputOrientation.y);

    if (pxCamera->GetCurrentMode() == Sniper2_Actor_Camera::FIRST_PERSON_CAM) {
        float fChangeX = (fPhi - xCachedOSAim.y) / Asura_Timers::GetGameTimeSlice();
        float fChangeY = (fTheta - xCachedOSAim.x) / Asura_Timers::GetGameTimeSlice();
        s_fAnimatorTurnSpeedScaleX = Asura_Maths::RadToDeg(fChangeX) / dvs_fFastTurnSpeed;
        s_fAnimatorTurnSpeedScaleY = Asura_Maths::RadToDeg(fChangeY) / dvs_fFastTurnSpeed;
        const float fReferenceAspectRation = 16.0f / 9.0f;
        const float fCurrentAspectRatio = Asura_Camera::GetPhysicalScreenAspectRatio();
        s_fAnimatorTurnSpeedScaleX = (fCurrentAspectRatio / fReferenceAspectRation) * s_fAnimatorTurnSpeedScaleX;

        if (s_fAnimatorTurnSpeedScaleX > 1.0f) {
            s_fAnimatorTurnSpeedScaleX = 1.0f;
        } else if (s_fAnimatorTurnSpeedScaleX < -1.0f) {
            s_fAnimatorTurnSpeedScaleX = -1.0f;
        }
        if (s_fAnimatorTurnSpeedScaleY > 1.0f) {
            s_fAnimatorTurnSpeedScaleY = 1.0f;
        } else if (s_fAnimatorTurnSpeedScaleY < -1.0f) {
            s_fAnimatorTurnSpeedScaleY = -1.0f;
        }

        s_fAnimatorTurnSpeedScaleX += 1.0f;
        s_fAnimatorTurnSpeedScaleX *= 0.5f;
        s_fAnimatorTurnSpeedScaleY += 1.0f;
        s_fAnimatorTurnSpeedScaleY *= 0.5f;
    }

    float fSinTheta;
    float fCosTheta;
    Asura_Maths::SinCos(fTheta, fSinTheta, fCosTheta);
    float fSinPhi;
    float fCosPhi;
    Asura_Maths::SinCos(fPhi, fSinPhi, fCosPhi);

    Asura_Vector_3 xNewAim(fCosTheta * fSinPhi, -fSinTheta, fCosTheta * fCosPhi);
    xNewAim = xNewAim * xOri;

    if (Asura_Maths::Abs(1.0f - xNewAim.MagnitudeSquared()) > 0.00001f) {
        xNewAim.Normalise();
    }

    if ((m_bLockZoom || m_bLockCamera) && m_uLockZoomTarget != ASURA_GUID_UNREGISTERED) {
        const Sniper2_ClientEntity_PhysicalObject *pxTarget = Sniper2_ClientEntity_PhysicalObject::FindEntity(m_uLockZoomTarget, true);
        if (pxTarget != NULL) {
            Asura_Vector_3 xToTarget = pxTarget->GetCurrentPosition() - xClient.GetCurrentPosition();
            xToTarget.Normalise();
            if (m_fLockZoomCone < 0.01f) {
                xNewAim = xToTarget;
            } else {
                Asura_Matrix_3x3 xToTargetOri;
                Asura_Maths::OrientationFromDirection(xToTargetOri, xToTarget);
                Asura_Vector_3 xTargetAim = xToTargetOri.ApplyTranspose(xNewAim);
                float fDPLimit = Asura_Maths::Cosine(m_fLockZoomCone);
                if (xTargetAim.z < fDPLimit) {
                    xTargetAim.z = Asura_Maths::Sqrt((fDPLimit * fDPLimit) * (xTargetAim.x * xTargetAim.x + xTargetAim.y * xTargetAim.y) / (1.0f - fDPLimit * fDPLimit));
                    xTargetAim.Normalise();
                    xNewAim = xTargetAim * xToTargetOri;
                }
            }
        }
    }

    if (xClient.IsProned() || xClient.IsMounted()) {
        xClient.GetMoveTestsHandler()->CheckLookInputLimitation(xNewAim);
    }

    xClient.SetLookDirection(xNewAim, -1.0f);
}

























































// match: 0x0170FF20
// stop: VC9 -ZI two-phase temp layout only (no intra-function symbol gap): 2 parse temps (mod 607, 816) vs 27 lowering temps (mod 566..607) have 0 one-phase (dp==dl) solutions but 132,431 two-phase solutions (dl-dp mod 1024 in +42..+208, verified 29/29 $T + frame 0x678 + tv spills exact with +100 symbols after function); reloc CRC exact, 231/231 lines, Airlock template order exact
void Sniper2_Actor_InputHandler::UpdateMovementInput(Sniper2_ClientEntity_Actor &xClient)
{
    m_bRunningAtWall = 0;

    if (xClient.IsIncapacitated() || xClient.IsPlayerOnGS2() || xClient.IsMounted()) {
        Sniper2_MovementSpeed eRealSpeed = SNIPER2_MOVESPEED_BEGIN;
        Asura_AVector3 xRealMoveDir = Asura_Maths::ZeroAVector3;
        if (xClient.IsPlayerOnGS2() && xClient.IsMoveInProgress()) {
            Asura_Vector_3 xForceDir(Asura_Maths::ZeroVector3);
            Sniper2_MovementSpeed eForceSpeed;
            if (xClient.GetForcedMovementInput(xForceDir, eForceSpeed)) {
                eRealSpeed = eForceSpeed;
                xRealMoveDir = Asura_AVector3(xForceDir);
            }
        }
        xClient.SetMovementSpeed(eRealSpeed);
        xClient.SetMovementDirection(xRealMoveDir, -1.0f);
        return;
    }

    Asura_Vector_3 xInput(GetControlMapValue(STRAFE_LEFT_RIGHT), 0.0f, GetControlMapValue(FORWARDS_BACKWARDS));
    m_xTrueInput = xInput;

    float fFastModifier = Asura_Maths::Abs(GetControlMapValue(FAST));
    float fSlowModifier = Asura_Maths::Abs(GetControlMapValue(SLOW));
    Sniper2_MovementSpeed eCurrentSpeed = xClient.GetMovementSpeed();

    if (Asura_Maths::Abs(xInput.x) > xInput.z || xInput.z < 0.0f) {
        fFastModifier = 0.0f;
    }

    if (!m_bScopeToggled && !m_bADSToggled && !m_bBinsToggled && m_eCurrentAim != AT_NOT_AIMING) {
        fFastModifier = 0.0f;
    }

    if (fFastModifier > 0.0f && (eCurrentSpeed == SNIPER2_MOVESPEED_FAST || xInput.z > 0.0f)) {
        xInput.Normalise();
    }

    if (eCurrentSpeed == SNIPER2_MOVESPEED_FAST) {
        xClient.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVEMENTSTATE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_LIMIT);
        xClient.SetAimDirectionLimitAngle(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVEMENTSTATE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_UP, 0.0f);
        xClient.SetAimDirectionLimitAngle(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVEMENTSTATE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_DOWN, 0.0f);
        if (!xClient.GetMoveTestsHandler()->CanSprint()) {
            fFastModifier = 0.0f;
        }
    } else if (!xClient.IsInCover(false)) {
        xClient.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVEMENTSTATE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_NOT_USED);
    }

    Sniper2_MovementSpeed eMovementSpeed = SNIPER2_MOVESPEED_BEGIN;
    Sniper2_MovementSpeed eSpeedLimit = SNIPER2_MOVESPEED_FAST;

    const Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = xClient.GetCurrentWeapon();
    bool bShooting = (pxCurrentWeapon != NULL && pxCurrentWeapon->IsUsing(false) && pxCurrentWeapon->GetCurrentUsageType() != 1u);
    bool bShootingEmptyMG = (pxCurrentWeapon != NULL && pxCurrentWeapon->IsFullAuto() && pxCurrentWeapon->GetCurrentAmmoQuantity() == 0.0f && GetControlMapValue(PRIMARY_ATTACK) > 0.0f);
    bool bReloading = (pxCurrentWeapon != NULL && pxCurrentWeapon->IsUsing(false) && pxCurrentWeapon->GetCurrentUsageType() == 1u);
    Sniper2_Inventory_Item *pxItem = xClient.GetCurrentItem();
    bool bDoingActionWhenProne = (xClient.IsProned() && (xClient.IsSwappingWeapon() || bShooting || (bReloading && fFastModifier == 0.0f) || bShootingEmptyMG));
    if (bDoingActionWhenProne) {
        eSpeedLimit = SNIPER2_MOVESPEED_BEGIN;
    }

    if (pxCurrentWeapon != NULL && pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_RPG && bShooting) {
        eSpeedLimit = SNIPER2_MOVESPEED_BEGIN;
    }

    Asura_Vector_3 xAirlockCheckDir = xInput * xClient.GetCurrentOrientation();
    bool bReverseOri = false;
    xAirlockCheckDir.Normalise();
    if (xClient.IsInCover(false) && !xClient.IsEmergedFromCover()) {
        xAirlockCheckDir *= -1.0f;
        bReverseOri = true;
    }

    Asura_Vector_3 xTestpos(xClient.GetCurrentPosition());
    xTestpos.y -= dvs_fSniper2_Airlock_PlayerRadius;
    Asura_Vector_3 xFastTestpos = xTestpos + xAirlockCheckDir * dvs_fSniper2_Airlock_FastSafety;
    Asura_Vector_3 xSlowTestpos = xTestpos + xAirlockCheckDir * dvs_fSniper2_Airlock_SlowSafety;
    bool bInLockedAirlock = false;

    Asura_Hashed_List_It<Sniper2_ClientEntity_Airlock> xAirlockIt(Sniper2_ClientEntity_Airlock::GetList(), true);
    while (!xAirlockIt.Done()) {
        Sniper2_ClientEntity_Airlock *pxAirlock = xAirlockIt.GetCurrent();
        if (pxAirlock != NULL) {
            if (pxAirlock->IsBlocker() && pxAirlock->GetVolumeGroup() != NULL) {
                if (pxAirlock->Contains(xTestpos)) {
                    Asura_Bounding_Box xBB;
                    pxAirlock->GetVolumeGroup()->GetEncompassingAABB(xBB);
                    xInput = xTestpos - xBB.CalculateCentre();
                    xInput.y = 0.0f;
                    xInput.Normalise();
                    xInput = xClient.GetCurrentOrientation().ApplyTranspose(xInput);
                    if (bReverseOri) {
                        xInput *= -1.0f;
                    }
                    if (xInput.MagnitudeSquared() == 0.0f) {
                        xInput.z = -1.0f;
                    }
                    eSpeedLimit = SNIPER2_MOVESPEED_SLOW;
                } else if (xInput.MagnitudeSquared() != 0.0f) {
                    Asura_Vector_3 xNormal;
                    float fDistance;
                    if (pxAirlock->GetVolumeGroup()->RayIntersects(xTestpos, xAirlockCheckDir, &fDistance, NULL, NULL, &xNormal)) {
                        if (fDistance < dvs_fSniper2_Airlock_SlowSafety) {
                            Asura_Vector_3 xPullback = xClient.GetCurrentOrientation().ApplyTranspose(xNormal);
                            if (bReverseOri) {
                                xPullback *= -1.0f;
                            }
                            xInput.Normalise();
                            xInput += xPullback * ((-xPullback) * xInput);
                            xInput.Normalise();
                            eSpeedLimit = SNIPER2_MOVESPEED_SLOW;
                        } else if (fDistance < dvs_fSniper2_Airlock_FastSafety) {
                            eSpeedLimit = SNIPER2_MOVESPEED_SLOW;
                        }
                    }
                }
            } else if (pxAirlock->Contains(xTestpos)) {
                fFastModifier = 0.0f;
                if (!pxAirlock->IsReversed()) {
                    bInLockedAirlock = true;
                }
                bool bPullBack = false;
                const Asura_Vector_3 &xDirection = pxAirlock->GetCurrentDirection();
                float fDistance = -pxAirlock->DistanceFrom(xTestpos);
                if (fDistance < dvs_fSniper2_Airlock_PlayerRadius && fDistance > -pxAirlock->DistanceFrom(xTestpos + xDirection * 0.01f)) {
                    xInput = xClient.GetCurrentOrientation().ApplyTranspose(-xDirection);
                    if (bReverseOri) {
                        xInput *= -1.0f;
                    }
                    eSpeedLimit = SNIPER2_MOVESPEED_SLOW;
                    bPullBack = true;
                } else {
                    float fSlowDistance = -pxAirlock->DistanceFrom(xSlowTestpos);
                    if (fSlowDistance < dvs_fSniper2_Airlock_PlayerRadius && fSlowDistance > -pxAirlock->DistanceFrom(xSlowTestpos + xDirection * 0.01f)) {
                        eSpeedLimit = SNIPER2_MOVESPEED_BEGIN;
                        bPullBack = true;
                    } else {
                        float fFastDistance = -pxAirlock->DistanceFrom(xFastTestpos);
                        if (fFastDistance < dvs_fSniper2_Airlock_PlayerRadius && fFastDistance > -pxAirlock->DistanceFrom(xFastTestpos + xDirection * 0.01f)) {
                            eSpeedLimit = SNIPER2_MOVESPEED_SLOW;
                        }
                    }
                }
                if (bPullBack) {
                    Asura_Vector_3 xNormal;
                    if (pxAirlock->GetVolumeGroup()->RayIntersects(xTestpos + xDirection * 5.0f, -xDirection, NULL, NULL, NULL, &xNormal)) {
                        xNormal.y = 0.0f;
                        xNormal.Normalise();
                        if (eSpeedLimit != SNIPER2_MOVESPEED_BEGIN || xNormal * xAirlockCheckDir < dvs_fSniper2_Airlock_MaxDeflectDP) {
                            Asura_Vector_3 xPullback = xClient.GetCurrentOrientation().ApplyTranspose(-xNormal);
                            if (bReverseOri) {
                                xPullback *= -1.0f;
                            }
                            if (eSpeedLimit == SNIPER2_MOVESPEED_BEGIN) {
                                xInput.Normalise();
                                xInput += xPullback * ((-xPullback) * xInput);
                                xInput.Normalise();
                            } else {
                                xInput = xPullback;
                            }
                            eSpeedLimit = SNIPER2_MOVESPEED_SLOW;
                        }
                    }
                }
                break;
            }
        }
        xAirlockIt.Next();
    }

    if (bInLockedAirlock) {
        s_fTimeInLockedAirlock += Asura_Timers::GetGameTimeSlice();
    } else {
        s_fTimeInLockedAirlock = 0.0f;
    }

    if (xInput.MagnitudeSquared() >= fSNIPER2_INPUT_DEADZONE * fSNIPER2_INPUT_DEADZONE && !xClient.IsInCover(false) && !xClient.IsProned()) {
        Asura_Vector_3 xCurrentInputDir(xInput);
        xCurrentInputDir.Normalise();
        Asura_Vector_3 xCurrentMoveDir;
        xClient.GetCurrentVelocity(xCurrentMoveDir);
        xCurrentMoveDir = xClient.GetCurrentOrientation().ApplyTranspose(xCurrentMoveDir);
        xCurrentMoveDir.y = 0.0f;
        xCurrentMoveDir.Normalise();

        Sniper2_MovementSpeed eInputSpeed;
        if (xInput.MagnitudeSquared() < fSNIPER2_INPUT_MEDIUM_MOVEMENT_SPEED_THRESHOLD * fSNIPER2_INPUT_MEDIUM_MOVEMENT_SPEED_THRESHOLD || fSlowModifier != 0.0f) {
            eInputSpeed = SNIPER2_MOVESPEED_SLOW;
        } else {
            eInputSpeed = SNIPER2_MOVESPEED_MEDIUM;
        }

        Asura_Vector_3 xCheckDir = xCurrentInputDir * xClient.GetCurrentOrientation();
        if (xCurrentMoveDir.Magnitude() == 0.0f) {
            Asura_Matrix_3x3 xOri;
            xClient.GetLookDirection(xCheckDir);
            xCheckDir.y = 0.0f;
            xCheckDir.Normalise();
            Asura_Maths::OrientationFromDirection(xOri, xCheckDir);
            xCheckDir = xCurrentInputDir * xOri;
        }

        if (xClient.GetMoveTestsHandler() != NULL && s_bRunAtWallEnabled) {
            xClient.GetMoveTestsHandler()->UpdateActorData();
            Asura_Vector_3 xDirection(Asura_Maths::ZeroVector3);
            Sniper2_MovementSpeed eAllowedSpeed = xClient.GetMoveTestsHandler()->CanMoveInDir(xCheckDir, eInputSpeed, &xDirection);
            m_bRunningAtWall = (eAllowedSpeed < eInputSpeed || xDirection.MagnitudeSquared() != 0.0f);
            if (m_bRunningAtWall) {
                if (xDirection.MagnitudeSquared() == 0.0f) {
                    xDirection = xCheckDir;
                }
                m_eInputSpeed = eInputSpeed;
                if (eAllowedSpeed < SNIPER2_MOVESPEED_MEDIUM) {
                    eSpeedLimit = Asura_Maths::Min(eSpeedLimit, eAllowedSpeed);
                }
                xInput = xClient.GetCurrentOrientation().ApplyTranspose(xDirection);
            }
        }
    }

    if ((IsAimingDownSights() && !(m_bADSToggled && fFastModifier > 0.0f)) ||
        (IsScoped() && !(m_bScopeToggled && fFastModifier > 0.0f)) ||
        LookingThroughBins() ||
        xClient.IsCarryingBody() ||
        (xClient.IsCrouching() && !xClient.IsInCover(false)) ||
        (bShooting && !bShootingEmptyMG) ||
        !xClient.IsChangeToRunAllowed()) {
        eSpeedLimit = Asura_Maths::Min(eSpeedLimit, SNIPER2_MOVESPEED_SLOW);
    }

    if (pxItem != NULL) {
        eSpeedLimit = Asura_Maths::Min(eSpeedLimit, pxItem->GetMovementSpeedLimit());
    }

    if (eSpeedLimit == SNIPER2_MOVESPEED_BEGIN) {
        xInput.Zero();
        fFastModifier = 0.0f;
        fSlowModifier = 0.0f;
    }

    if (xClient.IsInCover(false) || (xClient.IsExitingCover() && xClient.IsBeginningExitCover()) || xClient.IsEnteringCover()) {
        xClient.GetMoveTestsHandler()->UpdateActorData();
        xClient.GetMoveTestsHandler()->UpdateCoverMovement(xInput, GetControlMapValue(PRIMARY_ATTACK) != 0.0f, GetControlMapValue(ENTER_EXIT_COVER) != 0.0f, GetControlMapValue(FAST) != 0.0f);
    } else if (xClient.IsProned()) {
        xClient.GetMoveTestsHandler()->CheckMovementInputLimitation(xInput);
    }

    if (fFastModifier > 0.0f && !xClient.IsStandUp() && !xClient.IsCarryingBody() && (!xClient.IsMoveInProgress() || xClient.DoesMoveAllowStanceChange())) {
        if (xClient.IsProned() && xClient.CanChangeProneState()) {
            if (xClient.GetCurrentWeapon() != NULL && xClient.GetCurrentWeapon()->IsUsing(false) && xClient.GetCurrentWeapon()->GetCurrentUsageType() == 1u) {
                xClient.GetCurrentWeapon()->RequestEndUsage(true, 0);
            }
            xClient.SetStance(SNIPER2_STAND, false);
        } else if (xInput.z > 0.0f && xClient.IsCrouching() && xClient.CanChangeCrouchState()) {
            xClient.SetStance(SNIPER2_STAND, false);
        }
    }

    if (m_bSprintCoolDown) {
        if (fFastModifier > 0.0f) {
            fFastModifier = 0.0f;
        }
        m_fSprintCoolDownTimer += Asura_Timers::GetGameTimeSlice();
        if (m_fSprintCoolDownTimer >= m_fSprintCoolDownTime) {
            m_bSprintCoolDown = false;
            m_fSprintCoolDownTimer = 0.0f;
            m_fSprintTimer = 0.0f;
        }
    } else if (fFastModifier <= 0.0f && m_fSprintTimer > 0.0f) {
        m_fSprintTimer -= Asura_Timers::GetGameTimeSlice();
        if (m_fSprintTimer <= 0.0f) {
            m_fSprintTimer = 0.0f;
        }
    }

    Asura_Vector_3 xWSInput;
    if (xClient.GetForcedMovementInput(xWSInput, eMovementSpeed)) {
        m_xMovementInput = xInput;
    } else {
        const bool bIsStationary = (xInput.MagnitudeSquared() < fSNIPER2_INPUT_DEADZONE * fSNIPER2_INPUT_DEADZONE);
        if (bIsStationary) {
            xInput.Zero();
        } else {
            bool bWasMoving = (eCurrentSpeed != SNIPER2_MOVESPEED_BEGIN);
            bool bMoveFast = (fFastModifier > 0.0f && eSpeedLimit >= SNIPER2_MOVESPEED_FAST);
            bool bMoveSlow = (fFastModifier == 0.0f && (fSlowModifier > 0.0f || xInput.MagnitudeSquared() < fSNIPER2_INPUT_MEDIUM_MOVEMENT_SPEED_THRESHOLD * fSNIPER2_INPUT_MEDIUM_MOVEMENT_SPEED_THRESHOLD));
            bMoveSlow |= (eSpeedLimit == SNIPER2_MOVESPEED_SLOW);

            if (bMoveSlow) {
                eMovementSpeed = SNIPER2_MOVESPEED_SLOW;
            } else if (bMoveFast) {
                eMovementSpeed = SNIPER2_MOVESPEED_FAST;
                if (!m_bSprintCoolDown) {
                    m_fSprintTimer += Asura_Timers::GetGameTimeSlice();
                    if (m_fSprintTimer > m_fMaxSprintTime) {
                        m_bSprintCoolDown = true;
                    }
                }
            } else {
                if ((!bWasMoving || eCurrentSpeed == SNIPER2_MOVESPEED_SLOW) && xClient.IsStandUp()) {
                    xClient.TriggerVocalEvent(Sniper2_ClientEntity_Actor::VOCAL_ENTER_SPRINT);
                }
                eMovementSpeed = SNIPER2_MOVESPEED_MEDIUM;
            }
            xInput.Normalise();
        }
        m_xMovementInput = xInput;

        Asura_Vector_3 xLookDir;
        xClient.GetLookDirection(xLookDir);
        float fHeading = Asura_Maths::ArcTangent(xLookDir.GetX(), xLookDir.GetZ());
        Asura_Euler_3 xEuler(0.0f, fHeading, 0.0f);
        Asura_Quat xRotation(xEuler);
        xWSInput = xRotation.RotateVector(xInput);
    }

    xClient.SetMovementSpeed(eMovementSpeed);
    xClient.SetMovementDirection(Asura_AVector3(xWSInput), -1.0f);
}

























































































































































































// match: 0x017125F0
// Sniper2_Actor_InputHandler::UpdateMovement
void Sniper2_Actor_InputHandler::UpdateMovement(Sniper2_ClientEntity_Actor &xClient)
{
    if (!xClient.IsPlayerOnGS2() && !xClient.IsCarryingBody() && !xClient.IsIncapacitated() &&
        (!xClient.IsMoveInProgress() || xClient.DoesMoveAllowStanceChange())) {
        if (GetControlMapValue(TOGGLE_CROUCH) != 0.0f && xClient.CanChangeCrouchState()) {
            if (xClient.IsInCover(false)) {
                xClient.SetStanceCoverTransitionPending(SNIPER2_STAND);
            } else if (!xClient.IsCrouching()) {
                Asura_ServerEntity_ActionTrigger::TriggerAction(0x3D47DC1A);
                xClient.SetStance(SNIPER2_CROUCH, false);
            } else {
                Asura_ServerEntity_ActionTrigger::TriggerAction(0x6E371176);
                xClient.SetStance(SNIPER2_STAND, false);
            }
        }

        if (GetControlMapValue(TOGGLE_PRONE) != 0.0f && xClient.CanChangeProneState() && !m_bProneAcknowledged) {
            m_bProneAcknowledged = 1;
            if (!xClient.IsProned()) {
                Asura_ServerEntity_ActionTrigger::TriggerAction(0x6E0C16C4);
                if (xClient.IsInCover(false)) {
                    xClient.SetStanceCoverTransitionPending(SNIPER2_PRONE);
                } else {
                    xClient.SetStance(SNIPER2_PRONE, false);
                }
            } else {
                Asura_ServerEntity_ActionTrigger::TriggerAction(0x6E371176);
                xClient.SetStance(SNIPER2_STAND, false);
            }
        }
    }

    if (GetControlMapValue(TOGGLE_PRONE) == 0.0f) {
        m_bProneAcknowledged = 0;
    }
}















// match: 0x01712930
// Sniper2_Actor_InputHandler::UpdateWeapons
void Sniper2_Actor_InputHandler::UpdateWeapons(Sniper2_ClientEntity_Actor &xClient)
{
    bool bValidToProcessInput = ((xClient.GetSpawnTimeStamp() + 0.25f) <= Asura_Timers::GetServerAbsoluteTime()) &&
        !xClient.IsPlayerOnGS2() && !xClient.IsCarryingBody();
    if (!bValidToProcessInput) {
        return;
    }

    Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = xClient.GetCurrentWeapon();
    Sniper2_Inventory_Item *pxItem = xClient.GetCurrentItem();
    bool bUsingItem = (pxItem != NULL && pxItem->IsUsing(false));

    bool bIsAntiTank = (pxCurrentWeapon != NULL && pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_RPG);
    if (bIsAntiTank && xClient.IsProned()) {
        xClient.SetStance(SNIPER2_CROUCH, false);
    }

    if (pxCurrentWeapon != NULL && !bUsingItem) {
        pxCurrentWeapon->ProcessPlayerInput(xClient);
    }

    if (xClient.IsIncapacitated()) {
        return;
    }

    if (xClient.DoesMoveAllowWeaponUsage() && !bUsingItem && !xClient.IsMounted()) {
        Sniper2_Inventory_System *pxInventory = xClient.GetInventorySystem();
        if (pxInventory != NULL) {
            Sniper2_Inventory_Group *pxGroup = pxInventory->GetGroup(0xD0CDC21C);










            ASURA_ASSERT(pxGroup, "Player has inventory but no weapon group");

            if (pxGroup != NULL) {
                SNIPER2_WEAPON_SLOT eSlot = SNIPER2_WEAPON_SLOT_NUMSLOTS;
                bool bDisplayWeaponsAndAmmoStat = false;
                unsigned int uNextWeaponHash = 0;

                if (GetControlMapValue(SELECT_WEAPON_RIFLE) != 0.0f) {
                    eSlot = SNIPER2_WEAPON_SLOT_SNIPERRIFLE;
                } else if (GetControlMapValue(SELECT_WEAPON_PISTOL) != 0.0f) {
                    eSlot = SNIPER2_WEAPON_SLOT_PISTOL;
                } else if (GetControlMapValue(SELECT_WEAPON_OTHER) != 0.0f) {
                    eSlot = SNIPER2_WEAPON_SLOT_OTHER;
                }

                if (eSlot != SNIPER2_WEAPON_SLOT_NUMSLOTS) {
                    m_uCycledWeapon = xClient.GetWeaponInSlot(eSlot);
                    m_fWeaponCycleTimer = 0.0f;
                } else if (!IsScoped() && !LookingThroughBins()) {
                    unsigned int uStartWeapon = m_uCycledWeapon;
                    if (uStartWeapon == 0) {
                        uStartWeapon = pxGroup->GetCurrentItem();
                    }

                    if (GetControlMapValue(SELECT_DIRECT_NEXT_WEAPON) != 0.0f) {
                        m_uCycledWeapon = pxGroup->GetNextItem(uStartWeapon, true, false, true);
                        m_fWeaponCycleTimer = dvs_fWeaponCycleDelay;
                    } else if (GetControlMapValue(SELECT_NEXT_WEAPON) != 0.0f) {
                        m_uCycledWeapon = pxGroup->GetNextItem(uStartWeapon, true, false, false);
                        m_fWeaponCycleTimer = dvs_fWeaponCycleDelay;
                    } else if (GetControlMapValue(SELECT_DIRECT_LAST_WEAPON) != 0.0f) {
                        m_uCycledWeapon = pxGroup->GetPreviousItem(uStartWeapon, true, true);
                        m_fWeaponCycleTimer = dvs_fWeaponCycleDelay;
                    } else if (GetControlMapValue(SELECT_LAST_WEAPON) != 0.0f) {
                        m_uCycledWeapon = pxGroup->GetPreviousItem(uStartWeapon, true, false);
                        m_fWeaponCycleTimer = dvs_fWeaponCycleDelay;
                    }
                } else {
                    m_fWeaponCycleTimer = 0.0f;
                }

                if (m_uCycledWeapon != 0) {
                    uNextWeaponHash = m_uCycledWeapon;
                    bDisplayWeaponsAndAmmoStat = true;

                    if (!xClient.IsSwappingWeapon() && m_fWeaponCycleTimer <= 0.0f) {
                        if (uNextWeaponHash != pxGroup->GetCurrentItem()) {
                            if (uNextWeaponHash == xClient.GetWeaponInSlot(SNIPER2_WEAPON_SLOT_PISTOL)) {
                                Asura_ServerEntity_ActionTrigger::TriggerAction(0x9D4D7CC4);
                            } else if (pxGroup->GetCurrentItem() == xClient.GetWeaponInSlot(SNIPER2_WEAPON_SLOT_PISTOL)) {
                                Asura_ServerEntity_ActionTrigger::TriggerAction(0x37B1A29D);
                            }
                        }

                        pxGroup->SetCurrentItem(uNextWeaponHash, false);
                        m_uCycledWeapon = 0;
                        m_fWeaponCycleTimer = 0.0f;
                    }
                }

                if (bDisplayWeaponsAndAmmoStat) {
                    Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
                    Sniper2_Actor_HUDHandler::DisplayPetalGraph(uNextWeaponHash);
                } else {
                    Sniper2_Actor_HUDHandler::DisplayRifleModifier(false);
                    Sniper2_Actor_HUDHandler::DisplayWeaponModifier(false);
                }
            }
        }
    }

    m_fWeaponCycleTimer -= Asura_Timers::GetFrameTime();
}























// match: 0x017130C0
// Sniper2_Actor_InputHandler::UpdateItems
void Sniper2_Actor_InputHandler::UpdateItems(Sniper2_ClientEntity_Actor &xClient)
{
    if (xClient.IsPlayerOnGS2() || xClient.IsCarryingBody() || xClient.IsMounted() || xClient.IsIncapacitated()) {
        return;
    }

    Sniper2_Inventory_Item *pxCurrentItem = xClient.GetCurrentItem();
    const Sniper2_Inventory_Item *pxNewItem = NULL;
    Sniper2_Inventory_Item *pxCurrentWeapon = xClient.GetCurrentWeapon();
    Sniper2_Inventory_System *pxInventory = xClient.GetInventorySystem();

    if (pxInventory != NULL && (pxCurrentItem == NULL || pxCurrentItem->IsIdling(true)) && !IsScoped() && !LookingThroughBins()) {
        Sniper2_Inventory_Group *pxGroup = pxInventory->GetGroup(0x00317B13);
        if (pxGroup != NULL) {
            if (GetControlMapValue(SELECT_NEXT_ITEM) != 0.0f) {
                const Sniper2_Inventory_Item *pxNextItem = pxInventory->GetItem(pxGroup->GetNextItem(true));
                while (pxNextItem != NULL && !pxNextItem->IsSelectable() && pxNextItem != pxCurrentItem) {
                    pxNextItem = pxInventory->GetItem(pxGroup->GetNextItem(pxNextItem->GetItemBlueprintHash(), true, false, false));
                }

                if (pxNextItem != NULL && pxNextItem != pxCurrentItem) {
                    pxNewItem = pxNextItem;
                    pxGroup->SetCurrentItem(pxNextItem->GetItemBlueprintHash(), false);
                }

                Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
                Sniper2_Actor_HUDHandler::DisplayNextItemModifier(true);
            } else if (GetControlMapValue(SELECT_LAST_ITEM) != 0.0f) {
                const Sniper2_Inventory_Item *pxPreviousItem = pxInventory->GetItem(pxGroup->GetPreviousItem(true));
                while (pxPreviousItem != NULL && !pxPreviousItem->IsSelectable() && pxPreviousItem != pxCurrentItem) {
                    pxPreviousItem = pxInventory->GetItem(pxGroup->GetPreviousItem(pxPreviousItem->GetItemBlueprintHash(), true, false));
                }

                if (pxPreviousItem != NULL && pxPreviousItem != pxCurrentItem) {
                    pxNewItem = pxPreviousItem;
                    pxGroup->SetCurrentItem(pxPreviousItem->GetItemBlueprintHash(), false);
                }

                Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
                Sniper2_Actor_HUDHandler::DisplayPreviousItemModifier(true);
            } else {
                if (GetControlMapValue(SELECT_GRENADE) != 0.0f && (pxCurrentItem == NULL || pxCurrentItem->GetWeaponType() != SNIPER2_WT_GRENADE)) {
                    unsigned int uNewItem = pxGroup->FindLowestPriorityItem();
                    do {
                        pxNewItem = pxInventory->GetItem(uNewItem);
                        if (pxNewItem != NULL && !pxNewItem->IsEmpty() && pxNewItem->GetWeaponType() == SNIPER2_WT_GRENADE) {
                            pxGroup->SetCurrentItem(uNewItem, false);
                            Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
                            break;
                        }
                        uNewItem = pxGroup->FindNextHighestPriorityItem(uNewItem);
                    } while (uNewItem != 0);
                } else {
                    if (pxCurrentItem != NULL && pxCurrentItem->IsEmpty() && pxCurrentItem->GetWeaponType() == SNIPER2_WT_GRENADE) {
                        unsigned int uNewItem = pxGroup->FindLowestPriorityItem();
                        do {
                            pxNewItem = pxInventory->GetItem(uNewItem);
                            if (uNewItem != pxCurrentItem->GetItemBlueprintHash() && pxNewItem != NULL && !pxNewItem->IsEmpty() && pxNewItem->GetWeaponType() == SNIPER2_WT_GRENADE) {
                                pxGroup->SetCurrentItem(uNewItem, false);
                                Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
                                break;
                            }
                            uNewItem = pxGroup->FindNextHighestPriorityItem(uNewItem);
                        } while (uNewItem != 0);
                    } else {
                        Sniper2_Actor_HUDHandler::DisplayNextItemModifier(false);
                        Sniper2_Actor_HUDHandler::DisplayPreviousItemModifier(false);
                    }
                }
            }
        }
    }

    if (pxCurrentItem->GetWeaponType() != SNIPER2_WT_TRIPMINE && pxNewItem != NULL && pxNewItem->GetWeaponType() == SNIPER2_WT_TRIPMINE) {
        Asura_ServerEntity_ActionTrigger::TriggerAction(0xEE59BA56);
    }
    if (pxCurrentItem->GetWeaponType() == SNIPER2_WT_TRIPMINE && pxNewItem != NULL && pxNewItem->GetWeaponType() != SNIPER2_WT_TRIPMINE) {
        Asura_ServerEntity_ActionTrigger::TriggerAction(0x76A4C3AF);
    }
    if (pxCurrentItem->GetWeaponType() != SNIPER2_WT_MINE && pxNewItem != NULL && pxNewItem->GetWeaponType() == SNIPER2_WT_MINE) {
        Asura_ServerEntity_ActionTrigger::TriggerAction(0xB42D1A68);
    }
    if (pxCurrentItem->GetWeaponType() == SNIPER2_WT_MINE && pxNewItem != NULL && pxNewItem->GetWeaponType() != SNIPER2_WT_MINE) {
        Asura_ServerEntity_ActionTrigger::TriggerAction(0x15206741);
    }

    pxCurrentItem = xClient.GetCurrentItem();
    if (pxCurrentItem != NULL && GetControlMapValue(USE_ITEM_ONPRESS) > 0.0f) {
        if (pxCurrentItem->IsIdling(true)) {
            if (pxCurrentWeapon != NULL && pxCurrentWeapon->IsIdling(true) && !xClient.IsSwappingWeapon() && m_uCycledWeapon == 0) {
                if (m_eCurrentAim == AT_NOT_AIMING && m_eRequestedAim == AT_NOT_AIMING) {
                    if (!xClient.IsMoveInProgress() || xClient.IsStanceTransitioning() || xClient.DoesMoveAllowWeaponUsage()) {
                        if (xClient.GetMovementSpeed() != SNIPER2_MOVESPEED_FAST) {
                            if (pxCurrentItem->CanUse()) {
                                pxCurrentItem->RequestBeginUsage(pxCurrentItem->GetUsageType(), 0);
                                Sniper2_Actor_HUDPromptHandler::RemoveTutorialPrompt(HP_ID_USE_ITEM);
                            }
                        }
                    }
                }
            }
        } else if (pxCurrentItem->IsUsing(true)) {
            if (pxCurrentItem->CanUse()) {
                pxCurrentItem->RequestEndUsage(false, 0);
            }
        }
    }

    if (pxCurrentItem != NULL) {
        if (pxCurrentItem->IsUsing(false)) {
            if (GetControlMapValue(USE_ITEM) <= 0.0f && pxCurrentItem->GetCanUseIdling(false, 1)) {
                pxCurrentItem->RequestEndUsage(false, 1);
            }

            if (pxCurrentItem->IsUsing(true) && pxCurrentItem->CanCancelUsing()) {
                if (Sniper2_Actor_HUDPromptHandler::CanRenderPromptForButtonPress(PRIMARY_ATTACK_ONPRESS)) {
                    Sniper2_Actor_HUDPromptHandler::AddPrompt(HP_TYPE_ACTION, HP_ID_CANCEL_USE_ITEM, NULL, ASURA_GUID_UNREGISTERED);
                }

                if (GetControlMapValue(PRIMARY_ATTACK_ONPRESS) > 0.0f) {
                    pxCurrentItem->RequestEndUsage(false, 2);
                }
            }
        }
    }
}







































































// match: 0x01713B90
// Sniper2_Actor_InputHandler::UpdateZoom
void Sniper2_Actor_InputHandler::UpdateZoom(Sniper2_ClientEntity_Actor &xClient)
{
    if (xClient.IsPlayerOnGS2() || xClient.IsCarryingBody()) {
        return;
    }

    Sniper2_Actor_Camera *pxCamera = xClient.GetActorCamera();
    Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = xClient.GetCurrentWeapon();

    if (pxCamera == NULL || pxWeapon == NULL) {
        return;
    }

    if (pxCamera->GetCurrentMode() == Sniper2_Actor_Camera::FIRST_PERSON_CAM) {
        bool bUseThreeStepZoom = dvs_bThreeStepZoom;
        if (m_eCurrentAim == AT_BINOCULARS) {
            bUseThreeStepZoom = false;
        }

        if (m_bLockZoom) {
            pxWeapon->HandleZoomChange(true, false);
        } else {
            if (bUseThreeStepZoom) {
                bool bZoomIn = (GetControlMapValue(ZOOM_IN_TAP) > 0.0f);
                bool bZoomOut = (GetControlMapValue(ZOOM_OUT_TAP) > 0.0f);

                if (!bZoomIn && !bZoomOut) {
                    bZoomIn = (GetControlMapValue(ZOOM_IN) > 0.0f);
                    bZoomOut = (GetControlMapValue(ZOOM_OUT) > 0.0f);
                }

                bool bChanged = pxWeapon->HandleZoomChange(bZoomIn, bZoomOut);
                if (bChanged) {
                    pxWeapon->PlayZoomSound(bZoomIn);
                    Sniper2_Actor_HUDHandler::SetRifleZoomToggled(true);
                } else {
                    Sniper2_Actor_HUDHandler::SetRifleZoomToggled(false);
                }
            } else {
                float fZoomIO = GetControlMapValue(ZOOM_IO);
                bool bChanged = false;

                if (fZoomIO == 0.0f) {
                    bool bZoomIn = (GetControlMapValue(ZOOM_IN) > 0.0f);
                    bool bZoomOut = (GetControlMapValue(ZOOM_OUT) > 0.0f);
                    bChanged = pxWeapon->HandleZoomChange(bZoomIn, bZoomOut);
                } else {
                    bChanged = pxWeapon->HandleZoomChange(fZoomIO);
                }

                if (bChanged) {
                    pxWeapon->PlayZoomSound(fZoomIO >= 0.0f);
                }
            }
        }

        m_fCurrentWeaponZoom = pxWeapon->GetCurrentWeaponZoom();
        pxCamera->SetZoomScale(m_fCurrentWeaponZoom, !(bUseThreeStepZoom && !m_bLockZoom));
    }
}



















// match: 0x01713FC0
// Sniper2_Actor_InputHandler::UpdateAiming
void Sniper2_Actor_InputHandler::UpdateAiming(Sniper2_ClientEntity_Actor &xClient)
{
    Sniper2_Actor_Camera *pxCamera = xClient.GetActorCamera();
    if (pxCamera == NULL) {
        return;
    }

    m_fTimeInAim += Asura_Timers::GetFrameTime();

    const Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
    const bool bInBulletCam = (pxPlayer != NULL && pxPlayer->IsBulletCamActive());

    Sniper2_InventoryWeapon_RangedWeapon *pxCurrentWeapon = xClient.GetCurrentWeapon();
    const Sniper2_Inventory_Item *pxItem = xClient.GetCurrentItem();
    const Sniper2_InventoryItem_Projectile *pxProj = NULL;
    if (pxItem != NULL && pxItem->GetItemType() == SNIPER2_INVENTORYITEMTYPE_PROJECTILE) {
        pxProj = static_cast<const Sniper2_InventoryItem_Projectile *>(pxItem);
    }

    const bool bCurrentWeaponBinoculars = (pxCurrentWeapon != NULL && pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_BINS);

    if (!bInBulletCam) {
        bool bADSOrScope = (GetControlMapValue(ADS_OR_SCOPE) > 0.0f);
        bool bADSOrScopeToggle = (GetControlMapValue(ADS_OR_SCOPE_TOGGLE) > 0.0f);
        bool bADSOnly = (GetControlMapValue(ADS_ONLY) > 0.0f);
        bool bADSOnlyToggle = (GetControlMapValue(ADS_ONLY_TOGGLE) > 0.0f);
        bool bBinoculars = (GetControlMapValue(BINOCULARS) > 0.0f);
        bool bBinocularsToggle = (GetControlMapValue(BINOCULARS_TOGGLE) > 0.0f);
        if (!xClient.GetWeaponInSlot(SNIPER2_WEAPON_SLOT_BINOS)) {
            bBinoculars = false;
        }

        const bool bSprinting = (xClient.GetMovementSpeed() == SNIPER2_MOVESPEED_FAST);

        if (xClient.IsPlayerOnGS2() || xClient.IsCarryingBody() || xClient.IsMounted() || xClient.IsIncapacitated() || bSprinting) {
            m_eRequestedAim = AT_NOT_AIMING;
            m_bScopeToggled = false;
            m_bADSToggled = false;
            m_bBinsToggled = false;
        } else {
            if (bBinoculars) {
                m_eRequestedAim = AT_BINOCULARS;
                m_bScopeToggled = false;
                m_bADSToggled = false;
                m_bBinsToggled = false;
            } else if (bADSOrScope) {
                m_eRequestedAim = AT_SCOPE;
                m_bScopeToggled = false;
                m_bADSToggled = false;
                m_bBinsToggled = false;
            } else if (bADSOnly) {
                m_eRequestedAim = AT_ADS;
                m_bScopeToggled = false;
                m_bADSToggled = false;
                m_bBinsToggled = false;
            } else {
                m_eRequestedAim = AT_NOT_AIMING;
            }

            if (bBinocularsToggle) {
                m_bBinsToggled = !m_bBinsToggled;
                m_bADSToggled = false;
                m_bScopeToggled = false;
            }
            if (m_bBinsToggled) {
                m_eRequestedAim = AT_BINOCULARS;
            }

            bool bHoldingRifle = false;
            if (pxCurrentWeapon != NULL) {
                if (pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_RIFLE) {
                    bHoldingRifle = true;
                } else if (pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_BINS) {
                    Sniper2_Inventory_System *pxInventory = xClient.GetInventorySystem();
                    if (pxInventory != NULL) {
                        Sniper2_Inventory_Group *pxGroup = pxInventory->GetGroup(0xD0CDC21C);
                        if (pxGroup != NULL) {
                            Sniper2_Inventory_Item *pxPreviousWeapon = pxGroup->GetLastUsedInventoryItem();
                            if (pxPreviousWeapon != NULL && pxPreviousWeapon->GetWeaponType() == SNIPER2_WT_RIFLE) {
                                bHoldingRifle = true;
                            }
                        }
                    }
                }
            }

            if (bADSOrScopeToggle) {
                if (bHoldingRifle) {
                    m_bADSToggled = false;
                    m_bScopeToggled = !m_bScopeToggled;
                } else {
                    bADSOnlyToggle = true;
                }
                m_bBinsToggled = false;
            }
            if (m_bScopeToggled) {
                if (bHoldingRifle) {
                    m_eRequestedAim = AT_SCOPE;
                } else {
                    m_bADSToggled = true;
                    m_bScopeToggled = false;
                }
            }

            if (bADSOnlyToggle) {
                m_bScopeToggled = false;
                m_bADSToggled = !m_bADSToggled;
                m_bBinsToggled = false;
            }
            if (m_bADSToggled) {
                m_eRequestedAim = AT_ADS;
            }
        }

        if (m_eRequestedAim == AT_SCOPE && bADSOrScope) {
            if (GetControlMapValue(SCOPE_ADS_TOGGLE) > 0.0f) {
                m_bScopeADSToggled = !m_bScopeADSToggled;
            }
            if (m_bScopeADSToggled) {
                m_eRequestedAim = AT_ADS;
            }
        } else {
            m_bScopeADSToggled = false;
        }
    }

    if (m_bLockZoom) {
        m_eRequestedAim = AT_SCOPE;
    }

    AIMING_TYPE eFinalAim = m_eRequestedAim;
    bool bForce = false;

    bool bShouldWait = (m_fTimeInAim <= dvs_fMinAimTime);

    if (m_eRequestedAim == AT_SCOPE && m_eCurrentAim == AT_ADS && pxCamera->GetPreviousMode() == Sniper2_Actor_Camera::THIRD_PERSON_CAM && pxCamera->IsInTransition()) {
        bShouldWait = false;
    } else {
        if (m_eRequestedAim == AT_NOT_AIMING && m_eCurrentAim == AT_ADS && pxCamera->GetPreviousMode() == Sniper2_Actor_Camera::FIRST_PERSON_CAM && pxCamera->IsInTransition()) {
            bShouldWait = false;
        }
    }

    bool bCanSwapWeapon = false;
    if (!xClient.IsSwappingWeapon() &&
        xClient.DoesMoveAllowWeaponUsage() &&
        (pxItem == NULL || !pxItem->IsUsing(false)) &&
        !xClient.IsMounted() &&
        !bShouldWait &&
        m_uCycledWeapon == 0) {
        bCanSwapWeapon = true;
    }

    if (eFinalAim == AT_BINOCULARS && !bCurrentWeaponBinoculars) {
        eFinalAim = AT_NOT_AIMING;
        if (bCanSwapWeapon) {
            Sniper2_Inventory_System *pxInventory = xClient.GetInventorySystem();
            Sniper2_Inventory_Group *pxGroup = pxInventory->GetGroup(0xD0CDC21C);
            if (pxGroup != NULL) {
                pxGroup->SetCurrentItem(xClient.GetWeaponInSlot(SNIPER2_WEAPON_SLOT_BINOS), false);
            }
        }
    } else if (eFinalAim != AT_BINOCULARS && bCurrentWeaponBinoculars) {
        eFinalAim = AT_NOT_AIMING;
        if (bCanSwapWeapon) {
            Sniper2_Inventory_System *pxInventory = xClient.GetInventorySystem();
            Sniper2_Inventory_Group *pxGroup = pxInventory->GetGroup(0xD0CDC21C);
            if (pxGroup != NULL) {
                pxGroup->ChangeToLastUsedItem();
            }
        }
    }

    if (eFinalAim == AT_SCOPE) {
        if (pxCurrentWeapon != NULL && pxCurrentWeapon->GetWeaponType() != SNIPER2_WT_RIFLE) {
            eFinalAim = AT_ADS;
        }
    }

    if (pxCurrentWeapon != NULL && pxCurrentWeapon->IsReloading()) {
        if (eFinalAim == AT_SCOPE) {
            eFinalAim = AT_ADS;
        }
    }

    if (xClient.IsEmergedFromCover()) {
        if (xClient.IsPlayerThrowingGrenadeFromCover() || (xClient.IsMoveInProgress() && !xClient.DoesMoveAllowWeaponUsage())) {
            eFinalAim = AT_NOT_AIMING;
        }
    } else {
        if ((xClient.IsFalling() && !xClient.DoesFallAllowADSChange()) ||
            (xClient.IsMoveInProgress() && !xClient.DoesMoveAllowWeaponUsage()) ||
            (pxItem != NULL && pxItem->IsUsing(false)) ||
            xClient.IsInCover(false) ||
            xClient.IsIncapacitated()) {
            eFinalAim = AT_NOT_AIMING;
        }
    }

    if (m_eCurrentAim == AT_SCOPE && pxCurrentWeapon != NULL && pxCurrentWeapon->GetWeaponType() != SNIPER2_WT_RIFLE) {
        bForce = true;
    }

    if (pxProj != NULL && pxProj->HasArc()) {
        eFinalAim = AT_THROW;
    }

    if (bForce || !bShouldWait || m_bLockZoom) {
        SetAimType(eFinalAim);
    }

    if (m_eCurrentAim == AT_ADS || m_eCurrentAim == AT_SCOPE) {
        UpdateZoom(xClient);
        if (pxCamera->GetCurrentMode() == Sniper2_Actor_Camera::FIRST_PERSON_CAM && pxCamera->GetTransitionProgression() > 0.5f) {
            Sniper2_FrontEnd_InGame::RequestScopeScreen(false);
        }
    } else if (eFinalAim == AT_NOT_AIMING && s_bDefaultZoomEnabled) {
        if (pxCurrentWeapon != NULL && pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_RIFLE && !pxCurrentWeapon->IsReloading()) {
            pxCurrentWeapon->ResetCurrenZoomLevel();
            m_fCurrentWeaponZoom = pxCurrentWeapon->GetCurrentWeaponZoom();
            pxCamera->SetZoomScale(m_fCurrentWeaponZoom, true);
        }
    }

    if (m_eCurrentAim == AT_BINOCULARS) {
        if (pxCurrentWeapon != NULL && pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_BINS) {
            if (pxCamera->GetTransitionProgression() > 0.5f) {
                Sniper2_FrontEnd_InGame::RequestBinocularsScreen(false);
            }
            UpdateZoom(xClient);
        }
    } else if (eFinalAim == AT_NOT_AIMING && s_bDefaultZoomEnabled) {
        if (pxCurrentWeapon != NULL && pxCurrentWeapon->GetWeaponType() == SNIPER2_WT_BINS) {
            pxCurrentWeapon->ResetCurrenZoomLevel();
            m_fCurrentWeaponZoom = pxCurrentWeapon->GetCurrentWeaponZoom();
            pxCamera->SetZoomScale(m_fCurrentWeaponZoom, true);
        }
    }
}




































































































// match: 0x01715000
// Sniper2_Actor_InputHandler::ResetScopeDrift
void Sniper2_Actor_InputHandler::ResetScopeDrift()
{
    m_fTurnSize = 0.0f;
    m_xScopeWobbleOffset.Zero();
    m_fScopeWobbleXPhase = 0.0f;
    m_fScopeWobbleYPhase = 0.0f;
    m_fScopeWobbleScale = 1.0f;
    m_fScopeWobblePause = 0.0f;
    m_fScopeRecoil = 0.0f;
    m_xScopeKick.Zero();
    m_xScopeKickVelocity.Zero();
    m_fScopeKickLastHealth = 0.0f;
}

// match: 0x01715120
// Sniper2_Actor_InputHandler::UpdateScopeDrift
void Sniper2_Actor_InputHandler::UpdateScopeDrift(Asura_Euler_3 &xAim, Sniper2_ClientEntity_Actor &xClient) {
    if (!IsScoped()) {
        ResetScopeDrift();
        return;
    }

    Sniper2_Actor_HeartRateHandler *pxHeartRateHandler = xClient.GetHeartRateHandler();
    if (pxHeartRateHandler == NULL) {
        return;
    }

    if (GetControlMapValue(EMPTY_LUNG) > 0.0f) {
        if (pxHeartRateHandler->GetIsEmptyLung()) {
            pxHeartRateHandler->SetIsEmptyLung(false);
        } else {
            pxHeartRateHandler->SetIsEmptyLung(true);
        }
    }

    bool bEmptyLung = pxHeartRateHandler->GetIsEmptyLung();

    if (bEmptyLung || m_fTurnSize > s_fScopeTurnAngleThreshold) {
        m_fScopeWobblePause = s_fScopeWobbleResumeDelay;
    }

    float fHRBoost = Asura_Maths::Max(0.0f, pxHeartRateHandler->GetHeartRate() - pxHeartRateHandler->GetRestingHeartRate());
    bool bStanding = xClient.IsStandUp();

    if (m_fScopeRecoil > 0.0f) {
        m_xScopeKick.Zero();
        m_xScopeKickVelocity.Zero();
        m_xScopeWobbleOffset.Zero();
        m_fScopeWobbleScale = 0.0f;

        if (bStanding) {
            m_fScopeRecoil *= (1.0f + s_fScopeStandRecoilBoost);
        }

        m_fScopeRecoil *= (fHRBoost * s_fScopeHRRecoilBoost + 1.0f);
        m_xScopeKickVelocity.y += m_fScopeRecoil;
        m_fScopeRecoil = 0.0f;
    }

    float fTimestep = Asura_Timers::GetGameTimeSlice();
    if (m_fScopeWobblePause > 0.0f) {
        m_fScopeWobbleScale -= fTimestep;
        m_fScopeWobblePause -= fTimestep;
    } else {
        m_fScopeWobbleScale += fTimestep;
    }

    m_fScopeWobbleScale = Asura_Maths::ClampToRange(m_fScopeWobbleScale, 0.0f, 1.0f);

    xAim.x -= m_xScopeWobbleOffset.y * m_fScopeWobbleScale;
    xAim.y -= m_xScopeWobbleOffset.x * m_fScopeWobbleScale;
    xAim.x -= m_xScopeKick.y;
    xAim.y -= m_xScopeKick.x;

    float fNewHealth = xClient.GetHealth();
    if (m_fScopeKickLastHealth > fNewHealth) {
        float fKick = Asura_Random::GetFloat(s_fScopeDamageKickMin, s_fScopeDamageKickMax);
        float fDir = Asura_Random::GetFloat(0.0f, Asura_Maths::Deg360);
        Asura_Vector_2 xKick;
        Asura_Maths::SinCos(fDir, xKick.x, xKick.y);
        m_xScopeKickVelocity += xKick * fKick;
    }
    m_fScopeKickLastHealth = fNewHealth;

    m_xScopeKick += m_xScopeKickVelocity * fTimestep;
    m_xScopeKickVelocity -= m_xScopeKick * fTimestep * s_fScopeSpring;
    m_xScopeKickVelocity -= m_xScopeKickVelocity * fTimestep * s_fScopeDamp;

    float fXFreq = fHRBoost * s_fScopeXFreqHRBoost + s_fScopeXFreq;
    if (bStanding) {
        fXFreq *= (1.0f + s_fScopeXFreqStandBoost);
    }
    m_fScopeWobbleXPhase += fTimestep * fXFreq;

    float fYFreq = fHRBoost * s_fScopeYFreqHRBoost + s_fScopeYFreq;
    if (bStanding) {
        fYFreq *= (1.0f + s_fScopeYFreqStandBoost);
    }
    m_fScopeWobbleYPhase += fTimestep * fYFreq;

    float fXAmp = fHRBoost * s_fScopeXAmpHRBoost + s_fScopeXAmp;
    m_xScopeWobbleOffset.x = Asura_Maths::Sine(m_fScopeWobbleXPhase) * fXAmp;
    m_xScopeWobbleOffset.y = Asura_Maths::Sine(m_fScopeWobbleYPhase) * s_fScopeYAmp;

    xAim.x += m_xScopeWobbleOffset.y * m_fScopeWobbleScale;
    xAim.y += m_xScopeWobbleOffset.x * m_fScopeWobbleScale;
    xAim.x += m_xScopeKick.y;
    xAim.y += m_xScopeKick.x;
}


























// match: 0x01715A40
// Sniper2_Actor_InputHandler::TriggerWeaponRecoil
void Sniper2_Actor_InputHandler::TriggerWeaponRecoil(float fRecoilStrength)
{
    if (IsScoped()) {
        m_fScopeRecoil += fRecoilStrength * dvs_fRecoilVelScale;
    }
}

// match: 0x01715AD0
// Sniper2_Actor_InputHandler::SetAimType
void Sniper2_Actor_InputHandler::SetAimType(Sniper2_Actor_InputHandler::AIMING_TYPE eType)
{
    if (eType == m_eCurrentAim) { return; }

    if (eType == AT_SCOPE) {
        Asura_ServerEntity_ActionTrigger::TriggerAction(0xE2F3A466);
    }
    if (m_eCurrentAim == AT_SCOPE) {
        Asura_ServerEntity_ActionTrigger::TriggerAction(0xF49473AD);
    }
    if (eType == AT_BINOCULARS) {
        Asura_ServerEntity_ActionTrigger::TriggerAction(0x29A5E10A);
    }
    if (m_eCurrentAim == AT_BINOCULARS) {
        Asura_ServerEntity_ActionTrigger::TriggerAction(0x57AA1751);
    }

    m_fTimeInAim = 0.0f;

    Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(m_uOwnerPuppetGuid);
    Sniper2_Actor_Camera *pxCamera = (pxClient != NULL) ? pxClient->GetActorCamera() : NULL;


    if (pxCamera == NULL) { return; }

    AIMING_TYPE ePrevious = m_eCurrentAim;

    switch (eType) {
        default: {






            ASURA_ASSERT(0, "Invalid aiming type, turning aiming off");
        }
        case AT_NOT_AIMING:
        case AT_THROW:
            pxClient->SetAiming(false);
            pxClient->SetLookingThroughBins(false);
            m_eCurrentAim = eType;
            if (m_eCurrentAim == AT_NOT_AIMING) {
                pxCamera->SetCurrentMode(Sniper2_Actor_Camera::THIRD_PERSON_CAM, true);
            } else {
                pxCamera->SetCurrentMode(Sniper2_Actor_Camera::THROW_CAM, true);
            }

            if (ePrevious == AT_SCOPE || ePrevious == AT_BINOCULARS) {
                pxClient->TriggerVocalEvent(Sniper2_ClientEntity_Actor::VOCAL_EXIT_SCOPE);
                const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(0xD4F61CCF);
                if (pxEvent != NULL) {
                    Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, ASURA_GUID_UNREGISTERED, 1.0f);
                }
            }

            if (pxClient->GetHeartRateHandler() && pxClient->GetHeartRateHandler()->GetIsEmptyLung()) {
                pxClient->GetHeartRateHandler()->SetIsEmptyLung(false);
            }
            break;

        case AT_ADS:
            m_eCurrentAim = AT_ADS;
            pxClient->SetAiming(true);
            pxCamera->SetCurrentMode(Sniper2_Actor_Camera::ADS_CAM, true);

            if (ePrevious == AT_SCOPE || ePrevious == AT_BINOCULARS) {
                pxClient->TriggerVocalEvent(Sniper2_ClientEntity_Actor::VOCAL_EXIT_SCOPE);
                const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(0xD4F61CCF);
                if (pxEvent != NULL) {
                    Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, ASURA_GUID_UNREGISTERED, 1.0f);
                }
            }

            if (pxClient->GetHeartRateHandler() && pxClient->GetHeartRateHandler()->GetIsEmptyLung()) {
                pxClient->GetHeartRateHandler()->SetIsEmptyLung(false);
            }
            break;

        case AT_SCOPE:
            m_eCurrentAim = AT_SCOPE;
            pxClient->SetAiming(true);
            pxCamera->SetCurrentMode(Sniper2_Actor_Camera::FIRST_PERSON_CAM, !m_bLockZoom);

            if (ePrevious == AT_NOT_AIMING || ePrevious == AT_THROW || ePrevious == AT_ADS) {
                pxClient->TriggerVocalEvent(Sniper2_ClientEntity_Actor::VOCAL_ENTER_SCOPE);
                const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(0xD4F61B1D);
                if (pxEvent != NULL) {
                    Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, ASURA_GUID_UNREGISTERED, 1.0f);
                }
            }
            break;

        case AT_BINOCULARS:
            m_eCurrentAim = AT_BINOCULARS;
            pxClient->SetLookingThroughBins(true);
            pxClient->SetAiming(false);
            pxCamera->SetCurrentMode(Sniper2_Actor_Camera::FIRST_PERSON_CAM, true);

            if (ePrevious == AT_NOT_AIMING || ePrevious == AT_THROW) {
                pxClient->TriggerVocalEvent(Sniper2_ClientEntity_Actor::VOCAL_ENTER_SCOPE);
                const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(0xD4F61B1D);
                if (pxEvent != NULL) {
                    Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, ASURA_GUID_UNREGISTERED, 1.0f);
                }
            }

            if (pxClient->GetHeartRateHandler() && pxClient->GetHeartRateHandler()->GetIsEmptyLung()) {
                pxClient->GetHeartRateHandler()->SetIsEmptyLung(false);
            }
            break;
    }
}














































// match: 0x01716040
// Sniper2_Actor_InputHandler::GetZoomLookSpeedModifier
float Sniper2_Actor_InputHandler::GetZoomLookSpeedModifier(Sniper2_ClientEntity_Actor &xClient)
{
    Sniper2_Actor_Camera *pxCamera = xClient.GetActorCamera();
    if (pxCamera != NULL && pxCamera->GetCurrentMode() == Sniper2_Actor_Camera::FIRST_PERSON_CAM)
    {

        if (pxCamera->GetDefaultCameraFOV() != 0.0f)
        {

            return pxCamera->GetCameraFOV() / pxCamera->GetDefaultCameraFOV();
        }
    }

    return 1.0f;
}
// match: 0x01716150
Asura_Message *Sniper2_Actor_InputHandler::CreatePlayerCommandMessageToServer(const Sniper2_ClientEntity_Actor &xClient) const
{
    bool bShouldCompressMessage = Sniper2_Game_Core::ShouldCompressPlayerCommandsMessages();

    if (bShouldCompressMessage) {
        Sniper2_Message_ActorPlayerCommands xActorPlayerCommands(xClient);
        const unsigned int uNoCompressionSize = sizeof(Sniper2_Message_ActorPlayerCommands);
        Asura_BitPacker xPacker(uNoCompressionSize);
        xActorPlayerCommands.Pack(xPacker);

        const unsigned char *pucSrcData = NULL;
        unsigned int uDataSize = 0;
        xPacker.GetResult(&pucSrcData, &uDataSize);

        Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_PLAYERCOMMANDS_COMPRESSED, uDataSize, 0, NULL);
        if (pxMessage != NULL && pucSrcData != NULL && uDataSize != 0) {
            unsigned char *pucDstData = static_cast<unsigned char *>(pxMessage->GetData());
            Asura_Mem::Copy(pucDstData, pucSrcData, uDataSize);
        }









        ASURA_ASSERT(pxMessage, "Failed to create message.");
        return pxMessage;
    } else {
        Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_PLAYERCOMMANDS, sizeof(Sniper2_Message_ActorPlayerCommands), 0, NULL);
        if (pxMessage != NULL) {
            Sniper2_Message_ActorPlayerCommands *pxData = static_cast<Sniper2_Message_ActorPlayerCommands *>(pxMessage->GetData());



            ASURA_ASSERT(pxData, "Cannot find data in message.");
            if (pxData != NULL) {
                pxData->FillActor(xClient);
            }
        }


        ASURA_ASSERT(pxMessage, "Failed to create message.");
        return pxMessage;
    }
}






// match: 0x01716500
// Sniper2_Actor_InputHandler::GetControlMapValue
float Sniper2_Actor_InputHandler::GetControlMapValue(const unsigned int uMapping) const
{
    float fRet = 0.0f;

    if (Asura_Core::IsInputIntercepted()) {
        return 0.0f;
    }

    if (m_abControlDisableFlags[uMapping]) {
        return 0.0f;
    }

    ASURA_ASSERT(m_pxCurrentControlMap != NULL, "Cannot find control-map to use when getting value.");
    if (m_pxCurrentControlMap != NULL) {
        fRet = m_pxCurrentControlMap->GetValue(uMapping);
    }

    return fRet;
}

// match: 0x01716620
// Sniper2_Actor_InputHandler::SetControlDisabled
void Sniper2_Actor_InputHandler::SetControlDisabled(const unsigned int uMapping, const bool bDisabled)
{
    if (uMapping < NUM_INPUT_MAPPINGS) {
        m_abControlDisableFlags[uMapping] = bDisabled;
    }
}
// match: 0x01716680
// Sniper2_Actor_InputHandler::GetIsControlDisabled
bool Sniper2_Actor_InputHandler::GetIsControlDisabled(const unsigned int uMapping) const
{
    if (uMapping < NUM_INPUT_MAPPINGS) {
        return m_abControlDisableFlags[uMapping];
    }


    ASURA_ASSERTF(0, "GetIsControlDisabled() - Mapping %u is greater than the max number of mappings!", uMapping);
    return false;
}
// match: 0x01716760
void Sniper2_Actor_InputHandler::ResetControlMappings()
{
    m_xMapFirstPerson.DeleteMappings();
    m_xMapBulletCam.DeleteMappings();
    m_xMapCutscene.DeleteMappings();
    m_xMapFirstPerson.CreateMappings(NUM_INPUT_MAPPINGS);
    m_xMapBulletCam.CreateMappings(NUM_INPUT_MAPPINGS);
    m_xMapCutscene.CreateMappings(NUM_INPUT_MAPPINGS);

    RefreshBlueprintData();
    Platform_InitialiseControlMap();
}
// match: 0x01716820
void Sniper2_Actor_InputHandler::RefreshBlueprintData()
{
    Asura_Blueprint *pxSprintBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xCA9D021A);
    if (pxSprintBlueprint != NULL) {
        m_fMaxSprintTime = pxSprintBlueprint->GetParameterAsFloat(0xD5C3F74F, 5.0f);
        m_fSprintCoolDownTime = pxSprintBlueprint->GetParameterAsFloat(0x0D134E3A, 3.0f);
        m_fSprintCameraTurnSpeedReduction = pxSprintBlueprint->GetParameterAsFloat(0x60CD97AE, 0.05f);
    }

    const Asura_Blueprint *pxWeaponDifficultyBP = Sniper2_Settings::GetDifficultyBPWeapon();
    if (pxWeaponDifficultyBP != NULL) {
        unsigned int uScopeDriftBPHash = pxWeaponDifficultyBP->GetParameterAsHash(0xF4E12DD5, 0);
        Asura_Blueprint *pxScopeBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x06ABAB03, uScopeDriftBPHash);
        if (pxScopeBlueprint != NULL) {
            s_fScopeTurnInputThreshold = pxScopeBlueprint->GetParameterAsFloat(0xDEA5119E, s_fScopeTurnInputThreshold);
            s_fScopeTurnAngleThreshold = Asura_Maths::DegToRad(pxScopeBlueprint->GetParameterAsFloat(0xFE200AB5, Asura_Maths::RadToDeg(s_fScopeTurnAngleThreshold)));
            s_fScopeWobbleResumeDelay = pxScopeBlueprint->GetParameterAsFloat(0xCE024445, s_fScopeWobbleResumeDelay);
            s_fScopeStandRecoilBoost = pxScopeBlueprint->GetParameterAsFloat(0x9EEB0C0B, s_fScopeStandRecoilBoost);
            s_fScopeHRRecoilBoost = pxScopeBlueprint->GetParameterAsFloat(0xD293BA57, s_fScopeHRRecoilBoost);
            s_fScopeDamageKickMin = pxScopeBlueprint->GetParameterAsFloat(0x831E87FD, s_fScopeDamageKickMin);
            s_fScopeDamageKickMax = pxScopeBlueprint->GetParameterAsFloat(0x831E870F, s_fScopeDamageKickMax);
            s_fScopeSpring = pxScopeBlueprint->GetParameterAsFloat(0xCA9D020D, s_fScopeSpring);
            s_fScopeDamp = pxScopeBlueprint->GetParameterAsFloat(0x002EEEE0, s_fScopeDamp);
            s_fScopeXFreq = pxScopeBlueprint->GetParameterAsFloat(0x06CB1AF0, s_fScopeXFreq);
            s_fScopeXFreqHRBoost = pxScopeBlueprint->GetParameterAsFloat(0x562763E9, s_fScopeXFreqHRBoost);
            s_fScopeXFreqStandBoost = pxScopeBlueprint->GetParameterAsFloat(0xC917847D, s_fScopeXFreqStandBoost);
            s_fScopeYFreq = pxScopeBlueprint->GetParameterAsFloat(0x06D93271, s_fScopeYFreq);
            s_fScopeYFreqHRBoost = pxScopeBlueprint->GetParameterAsFloat(0x5DD90948, s_fScopeYFreqHRBoost);
            s_fScopeYFreqStandBoost = pxScopeBlueprint->GetParameterAsFloat(0x22F2EEBE, s_fScopeYFreqStandBoost);
            s_fScopeXAmp = Asura_Maths::DegToRad(pxScopeBlueprint->GetParameterAsFloat(0x0038064C, Asura_Maths::RadToDeg(s_fScopeXAmp)));
            s_fScopeXAmpHRBoost = Asura_Maths::DegToRad(pxScopeBlueprint->GetParameterAsFloat(0x3458390D, Asura_Maths::RadToDeg(s_fScopeXAmpHRBoost)));
            s_fScopeYAmp = Asura_Maths::DegToRad(pxScopeBlueprint->GetParameterAsFloat(0x00387AAB, Asura_Maths::RadToDeg(s_fScopeYAmp)));
        }
    }

    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xE845FEA3);
    if (pxBlueprint != NULL) {
        s_fLookAssistFarRange = pxBlueprint->GetParameterAsFloat(0x5F28555F, s_fLookAssistFarRange);
        s_fLookAssistNearRange = pxBlueprint->GetParameterAsFloat(0x60DFB45C, s_fLookAssistNearRange);
        s_fLookAssistOuterMultiplier = pxBlueprint->GetParameterAsFloat(0xE910A57B, s_fLookAssistOuterMultiplier);
        s_fLookAssistInnerMultiplier = pxBlueprint->GetParameterAsFloat(0xDF72D0C0, s_fLookAssistInnerMultiplier);
    }
}








// match: 0x01716D40
// Sniper2_Actor_InputHandler::PushControlsIfNecessary
void Sniper2_Actor_InputHandler::PushControlsIfNecessary(Asura_ControlMap *pxControlMap)
{
    if (pxControlMap != m_pxCurrentControlMap) {

        ASURA_ASSERT(&m_xMapFirstPerson == m_pxCurrentControlMap, "Didn't expect more than one level of controls to be pushed");
        m_pxCurrentControlMap = Asura_ControlManager::PushDefaultControls(m_uOwnerGuid, pxControlMap);
        ResetLookAndMovement();
    }
}




// match: 0x01716E30
// Sniper2_Actor_InputHandler::PopControlsIfNecessary
void Sniper2_Actor_InputHandler::PopControlsIfNecessary()
{
    if (&m_xMapFirstPerson != m_pxCurrentControlMap) {
        m_pxCurrentControlMap = Asura_ControlManager::PopDefaultControls(m_uOwnerGuid);

        ASURA_ASSERT(&m_xMapFirstPerson == m_pxCurrentControlMap, "Didn't expect more than one level of controls to be pushed");
    }
}
// match: 0x01716F20
void Sniper2_Actor_InputHandler::LockZoom(unsigned int uTarget, float fCone)
{
    m_bLockZoom = true;
    m_uLockZoomTarget = uTarget;
    m_fLockZoomCone = fCone;
}
// match: 0x01716F90
void Sniper2_Actor_InputHandler::LockCamera(unsigned int uTarget, float fCone)
{
    ASURA_ASSERT(uTarget != ASURA_GUID_UNREGISTERED, "Locking to camera to nothing");
    m_bLockCamera = true;
    m_uLockZoomTarget = uTarget;
    m_fLockZoomCone = fCone;
}
// match: 0x01717070
void Sniper2_Actor_InputHandler::UnlockCamera()
{
    m_bLockZoom = false;
    m_bLockCamera = false;
}
// match: 0x017170C0
bool Sniper2_Actor_InputHandler::IsIdle() const
{
    bool bIdle = true;

    bIdle &= (GetControlMapValue(LOOK_UP_DOWN) == 0.0f);
    bIdle &= (GetControlMapValue(LOOK_LEFT_RIGHT) == 0.0f);
    bIdle &= (GetControlMapValue(FORWARDS_BACKWARDS) == 0.0f);
    bIdle &= (GetControlMapValue(STRAFE_LEFT_RIGHT) == 0.0f);
    bIdle &= (GetControlMapValue(PRIMARY_ATTACK) == 0.0f);
    bIdle &= (GetControlMapValue(USE_ITEM) == 0.0f);
    bIdle &= (GetControlMapValue(PRIMARY_ATTACK_ONPRESS) == 0.0f);
    bIdle &= (GetControlMapValue(USE_ITEM_ONPRESS) == 0.0f);
    bIdle &= !IsAimingDownSights();
    bIdle &= !IsScoped();
    bIdle &= !LookingThroughBins();

    return bIdle;
}
// match: 0x017173C0
// Sniper2_Actor_InputHandler::IsIdleForAutoCenter
bool Sniper2_Actor_InputHandler::IsIdleForAutoCenter() const
{
    bool bIdle = true;

    bIdle &= (GetControlMapValue(LOOK_UP_DOWN) == 0.0f);
    bIdle &= (GetControlMapValue(LOOK_LEFT_RIGHT) == 0.0f);

    return bIdle;
}
