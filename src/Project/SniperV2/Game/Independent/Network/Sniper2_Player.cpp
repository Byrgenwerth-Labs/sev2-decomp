#include "Network/Sniper2_Player.h"

#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_HUDPromptHandler.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Actor/Sniper2_Actor_PlayerLoadoutSelector.h"
#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "Actor/Vertebrates/Sniper2_Vertebrate_AnimationHandler.h"
#include "Animation/Asura_Animation.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "Camera/Asura_FlyCam.h"
#include "Camera/Sniper2_Actor_Camera.h"
#include "Cheat/Sniper2_Cheat_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Debugging/Asura_DebugText.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_RequestVictim.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Multiplayer/Sniper2_Multiplayer_GameRules.h"
#include "Network/Sniper2_Stats.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_Server.h"
#include "Rendering/Asura_Frustum.h"
#include "Rendering/Asura_Render.h"
#include "Sound/Asura_Audio_System.h"





// data: 0x01A37C64
static unsigned int g_auFixedStats[4][3] = {{SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_HIGHEST_SCORE_SNIPER_SHOT, SNIPER2_STATID_LONGEST_DISTANCE_SNIPER_SHOT}, {SNIPER2_STATID_KILLS, SNIPER2_STATID_WAVES_COMPLETED, SNIPER2_STATID_PLAYER_REVIVALS}, {SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_PARTS_COLLECTED, SNIPER2_STATID_INVALID}, {SNIPER2_STATID_TOTAL_MISSION_SCORE, SNIPER2_STATID_TAGGED_KILLS, SNIPER2_STATID_INVALID}};
// data: 0x01A37C94
static float dbg_fShimmyAngleLimit = 1.31f;
// data: 0x01A37C98
static float dbg_fPeekAngleLimit = 0.79f;
// data: 0x01A37C9C
static float dbg_fHorMod = 1.0f;
// data: 0x01A37CA0
static float dbg_fVertMod = 5.0f;
// data: 0x01A37CA4
static float dvs_fPlayerLightValuePower = 1.0f;



// data: 0x01E66EAC
static float dbg_fTurnSpeed = Pi;
// data: 0x01E66EB0
static float dbg_fTiltSpeed = Pi * 0.5f;
// data: 0x01E66EB4
static float dbg_fTiltLimit = Pi * 0.4f;


// data: 0x01E66EB8
Asura_Hashed_List<Sniper2_Player> Sniper2_Player::s_xList(2);
// data: 0x01E66E90
bool Sniper2_Player::s_bFlyCamEnabled;
// data: 0x01E66E91
bool Sniper2_Player::s_bFixCamEnabled;
// data: 0x01E66E92
bool Sniper2_Player::s_bShowCam;
// data: 0x01E66E93
bool Sniper2_Player::s_bConfirmedLoadout;
// data: 0x01E66E94
static bool dvs_bRenderPlayerLightValue;
// match: 0x01680520
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_Player::Sniper2_Player(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_Entity_Player(usClassification, ASURA_GUID_UNREGISTERED, false),
      m_bInitialised(false),
      m_uPuppetGuid(ASURA_GUID_UNREGISTERED),
      m_bRequestRespawn(false),
      m_fRespawnTimer(0.0f),
      m_xSpectatorCam(ASURA_GUID_UNREGISTERED),
      m_xBulletCamera(ASURA_GUID_UNREGISTERED),
      m_pxInputHandler(NULL),
      m_fBulletCamScoreThreshold(0.0f),
      m_fBulletCamScoreReductionTimer(0.0f),
      m_fBulletCamScoreMultiplierAt0Time(1.0f),
      m_fBulletCamScoreMultiplierTimer(0.0f),
      m_fBulletCamScoreMultiplierTimeLimit(0.0f)

{
    s_xList.AddToList(this, true);

    m_pxInputHandler = new Sniper2_Actor_InputHandler(GetGuid());
    m_pxTaggingSystem = Sniper2_Actor_Tagging_System::Create(GetGuid());
    m_pxAIThreatAudio = new Sniper2_Dynamic_Audio();

    Reset();





    Sniper2_PlayerStats_System::GetSessionStats().Reset();
}


// match: 0x01680880
Sniper2_Player::~Sniper2_Player()
{
    s_xList.RemoveFromList(this);





    if (m_pxInputHandler != NULL) {

        delete m_pxInputHandler;
        m_pxInputHandler = NULL;
    }

    if (m_pxTaggingSystem != NULL) {

        delete m_pxTaggingSystem;
        m_pxTaggingSystem = NULL;
    }


    if (m_pxAIThreatAudio != NULL) {

        delete m_pxAIThreatAudio;
        m_pxAIThreatAudio = NULL;
    }

    s_bConfirmedLoadout = false;
}


// match: 0x01680B70
void Sniper2_Player::Reset()
{
    m_bInitialised = false;
    m_uPuppetGuid = ASURA_GUID_UNREGISTERED;

    if (m_pxInputHandler != NULL) {

        m_pxInputHandler->Reset();
        m_pxInputHandler->RefreshBlueprintData();
    }

    if (m_pxTaggingSystem != NULL) {

        m_pxTaggingSystem->Reset();
    }

    if (m_pxAIThreatAudio != NULL) {

        m_pxAIThreatAudio->Reset();
    }

    if (m_xBulletCamera.IsActive()) {

        m_xBulletCamera.Shutdown(false);
    }

    m_fBulletCamScoreThreshold = 0.0f;
    m_fBulletCamScoreReductionTimer = 0.0f;
    m_fBulletCamScoreMultiplierAt0Time = 1.0f;
    m_fBulletCamScoreMultiplierTimer = 0.0f;
    m_fBulletCamScoreMultiplierTimeLimit = 0.0f;

    Sniper2_PlayerStats_System::GetSessionStats().Reset();
}
// match: 0x01680D00
void Sniper2_Player::Render()
{

    if (dvs_bRenderPlayerLightValue) {

        const Sniper2_ServerEntity_Actor *pxPlayerServerActor = Sniper2_ServerEntity_Actor::FindEntity(m_uPuppetGuid);

        if (pxPlayerServerActor != NULL) {

            const float fPlayerLightValueToPower = Asura_Maths::Power(pxPlayerServerActor->GetPlayerLightValue(), dvs_fPlayerLightValuePower);
            Asura_DebugText::AddTextBlock(10, 10, 0xFFFFFFFFu, 0, "Player Light Value %0.6f", fPlayerLightValueToPower);
        }
    }



    m_xBulletCamera.Render();
}
// match: 0x01680E40
void Sniper2_Player::Render_Deferred()
{
    m_xBulletCamera.Render_Deferred();
}
// match: 0x01680EA0
void Sniper2_Player::SetCamera()
{
    Asura_Camera::SetCameraIndex(0);



    Asura_Audio_System::SetListenerUsesCurrentCamera(0);
    Asura_Camera::ResetNearFarClip();

    Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(m_uPuppetGuid);

    Sniper2_Actor_Camera *pxCurrentApplicableCamera = NULL;
    if (m_xBulletCamera.IsActive() && (pxClient == NULL || pxClient->IsDead())) {

        pxCurrentApplicableCamera = &m_xBulletCamera;

    } else



    if (Sniper2_Settings::IsMultiPlayer() && (Sniper2_Settings::UseSpectatorCamera() || Sniper2_Settings::UseKillCamera()) && (pxClient == NULL || (GetInputHandler() && GetInputHandler()->IsUsingSpectatorOrKillCam()))) {

        pxCurrentApplicableCamera = &m_xSpectatorCam;

    } else if (m_xBulletCamera.IsActive() && pxClient != NULL) {

        pxCurrentApplicableCamera = &m_xBulletCamera;

    } else if (pxClient != NULL) {

        pxCurrentApplicableCamera = pxClient->GetActorCamera();

    }





    if (pxCurrentApplicableCamera != NULL) {

        pxCurrentApplicableCamera->Update();



        if (Sniper2_Player::IsFlyCamEnabled() || Sniper2_Player::IsFixCamEnabled() || Asura_Render::GetCutsceneHasCameraControl()) {

            if (Sniper2_Player::s_bShowCam) {


                Asura_Frustum xViewFrustum;
                float fTanHalfFovY = Asura_Maths::Tangent(pxCurrentApplicableCamera->GetCameraFOV() / 2.0f);
                xViewFrustum.SetForFOV(0.1f, 10.0f, fTanHalfFovY, fTanHalfFovY);
                Asura_DebugLineRender::AddFrustum(xViewFrustum, pxCurrentApplicableCamera->GetCameraPosition(), pxCurrentApplicableCamera->GetCameraOrientation(), 0xFFFFFFFFu);
                Asura_DebugLineRender::AddAxis(pxCurrentApplicableCamera->GetCameraPosition(), pxCurrentApplicableCamera->GetCameraOrientation(), 1.0f, 1.0f);

            }
            pxCurrentApplicableCamera->PostSetCamera();
            pxCurrentApplicableCamera = NULL;
        }
    }

    if (pxCurrentApplicableCamera != NULL) {

        const Asura_Matrix_3x3 &xCamOri = pxCurrentApplicableCamera->GetCameraOrientation();

        Asura_Camera::SetPosition(pxCurrentApplicableCamera->GetCameraPosition(), false);
        Asura_Camera::SetOrientation(xCamOri, false);
        Asura_Camera::SetVerticalFieldOfView(pxCurrentApplicableCamera->GetCameraFOV(), 1.0f);

        float fNearClipOverride;
        if (pxCurrentApplicableCamera->GetCameraNearClipOverride(&fNearClipOverride)) {

            Asura_Camera::SetNearClip(fNearClipOverride);
        }

        Asura_ViewingArea xViewingArea;
        xViewingArea.m_fWidth = 1.0f;
        xViewingArea.m_fHeight = 1.0f;
        xViewingArea.m_fXOffset = 0.0f;
        xViewingArea.m_fYOffset = 0.0f;
        Asura_Camera::SetViewingArea(xViewingArea);

        Asura_Vector_3 xAudioListenerPositionOverride;
        if (pxCurrentApplicableCamera->GetAudioListenerPositionOverride(&xAudioListenerPositionOverride)) {

            Asura_Audio_System::SetListenerPosition(xAudioListenerPositionOverride, xCamOri, 0);
        }

        pxCurrentApplicableCamera->PostSetCamera();

    } else if (Sniper2_Player::IsFlyCamEnabled()) {

        Asura_FlyCam::Update();
    }

    if (m_xBulletCamera.IsActive() && Asura_Render::GetCutsceneHasCameraControl()) {


        m_xBulletCamera.Shutdown(false);
    }
}
// match: 0x01681590
void Sniper2_Player::SetDeathCamera(const Sniper2_Actor_Camera *pxCamera, const Sniper2_EntityDamage_ApplyToEntity &xDamage, Sniper2_Spectator_Camera::DeathCam_Phase ePhase)
{
    m_xSpectatorCam = Sniper2_Spectator_Camera(*pxCamera);
    m_xSpectatorCam.InitialiseDeathCam(xDamage, ePhase);
}


// match: 0x016823C0
void Sniper2_Player::SetBulletCamera(const Sniper2_Actor_Camera *pxCamera, const Sniper2_BulletPathNode *pxPoints, const unsigned int uNumPoints, const unsigned int uFirerGuid, const unsigned int uShotTicket, const unsigned int uBlueprintID, const float fScore, const bool bMPSync)
{

    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_BULLETCAM, uBlueprintID);
    if (pxBlueprint != NULL) {

        m_xBulletCamera.Setup(*pxCamera);
        m_xBulletCamera.Initialise(pxPoints, uNumPoints, uFirerGuid, uShotTicket, *pxBlueprint, fScore, bMPSync, NULL);
    }
}
// match: 0x01682480
void Sniper2_Player::SetBulletCameraByMessage(const Sniper2_Actor_Camera *pxCamera, const Asura_Message *pxMessage)
{

    if (pxCamera != NULL && pxMessage != NULL && pxMessage->From != GetGuid()) {

        m_xBulletCamera.SetupAndInitialiseByMessage(*pxCamera, *pxMessage);
    }
}
// match: 0x01682520
void Sniper2_Player::MakeCommandMessageForServer()
{
    ASURA_ASSERT(false, "Shouldn't be called any more.");
}

// match: 0x016825D0
void Sniper2_Player::UpdateEarly()
{


    Sniper2_Actor_HUDPromptHandler::RemovePromptByType(HP_TYPE_INFO);
    Sniper2_Actor_HUDPromptHandler::RemovePromptByType(HP_TYPE_ACTION);

    Sniper2_Actor_HUDHandler::SetIsHitIndicatorActive(false);

    UpdateInput();
}
// match: 0x01682690
void Sniper2_Player::Update()
{

    if (!IsInitialised() || !Sniper2_Game_Core::HasGameStarted()) {

        return;
    }

    Sniper2_ClientEntity_Actor *const pxClientActor = Sniper2_ClientEntity_Actor::FindEntity(m_uPuppetGuid);

    if (!Sniper2_Player::IsFlyCamEnabled()) {



        if (pxClientActor != NULL) {

            UpdateInterpolator();


            Sniper2_Actor_AnimationHandler *pxAnimHandler = pxClientActor->GetAnimationHandler();
            if (pxAnimHandler != NULL) {


                if (pxAnimHandler->GetAnimation()) {

                    const Asura_Vector_3 &xClientPosition = pxClientActor->GetCurrentPosition();
                    Asura_Matrix_3x3 xAnimOrientation = pxClientActor->GetCurrentOrientation();

                    pxAnimHandler->GetAnimation()->SetPositionAndOrientation(xClientPosition, xAnimOrientation);

                } else {

                    ASURA_ASSERT(false, "Sniper2_Player::Update() - No animation, unable to update!");
                }
            }
        }
    }



    if (pxClientActor != NULL && m_pxTaggingSystem != NULL) {

        m_pxTaggingSystem->Update();
    }

    if (m_pxAIThreatAudio != NULL) {

        m_pxAIThreatAudio->Update();
    }

    if (m_fBulletCamScoreThreshold > 0.0f) {

        m_fBulletCamScoreReductionTimer -= Asura_Timers::GetGameTimeSlice();
        if (m_fBulletCamScoreReductionTimer <= 0.0f) {


            m_fBulletCamScoreThreshold *= Sniper2_InventoryWeapon_RangedWeapon::GetBulletCamScoreThresholdReductionMultiplier();

            m_fBulletCamScoreReductionTimer = Sniper2_InventoryWeapon_RangedWeapon::GetBulletCamScoreThresholdReductionTime();


            if (m_fBulletCamScoreThreshold <= Sniper2_InventoryWeapon_RangedWeapon::GetBulletCamScoreThresholdZeroValue()) {

                m_fBulletCamScoreThreshold = 0.0f;
            }
        }
    }

    if (m_fBulletCamScoreMultiplierTimeLimit > m_fBulletCamScoreMultiplierTimer) {

        m_fBulletCamScoreMultiplierTimer += Asura_Timers::GetGameTimeSlice();
        if (m_fBulletCamScoreMultiplierTimer >= m_fBulletCamScoreMultiplierTimeLimit) {

            m_fBulletCamScoreMultiplierAt0Time = 1.0f;
            m_fBulletCamScoreMultiplierTimeLimit = 0.0f;
            m_fBulletCamScoreMultiplierTimer = 0.0f;
        }
    }

    if ((pxClientActor == NULL || pxClientActor->IsRagdoll() || !pxClientActor->IsEntityActive() || m_xBulletCamera.IsActive()) && !Sniper2_Settings::GetIsGameEnding()) {


        bool bAllowToRespawn = false;
        Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(GetGuid());
        if (pxPlayerInfo != NULL) {

            bAllowToRespawn = pxPlayerInfo->GetAllowToRespawn();
        }

        if (Sniper2_Settings::IsMultiPlayer() && bAllowToRespawn) {







            if (m_fRespawnTimer > 0.0f) {

                bAllowToRespawn = false;

                m_bRequestRespawn = m_bRequestRespawn ? Sniper2_Multiplayer_GameRules::GetAutoRespawn() : false;

                m_fRespawnTimer = Asura_Maths::Max(m_fRespawnTimer - Asura_Timers::GetFrameTime(), 0.0f);
            }
        }


        if (bAllowToRespawn && Sniper2_Settings::IsAdversarialMP()) {

            SendActorCreateMessage(true);
            m_bRequestRespawn = Sniper2_Multiplayer_GameRules::GetAutoRespawn();
            m_fRespawnTimer = 1.0f;
        }
    }
}
// match: 0x01682D90
void Sniper2_Player::UpdateInterpolator()
{
    Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(m_uPuppetGuid);
    if (pxClient != NULL && !pxClient->IsDead()) {



        pxClient->UpdateInterpolator();
    }

}
// match: 0x01682E20
Sniper2_Dynamic_Audio_State Sniper2_Player::GetGeneralAIThreatState()
{
    if (m_pxAIThreatAudio != NULL) {

        return m_pxAIThreatAudio->GetCurrentState();
    }

    return NUM_DYNAMIC_AUDIO_STATES;
}


// match: 0x01682E90
bool Sniper2_Player::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL) {

        return false;
    }

    switch (pxMessage->GetMsgID()) {


    case SNIPER2_MSGID_PLAYERINITIALISE:
        m_bInitialised = true;
        return true;


    case SNIPER2_MSGID_RESTART_LEVEL:

        Sniper2_Game::Restart(false);
        return true;


    case SNIPER2_MSGID_RESTART_FROM_CHECKPOINT:

        Sniper2_Game::Restart(true);
        return true;


    case SNIPER2_MSGID_ROTATE_MAP:

        Sniper2_Game::ContinueToNextLevel();
        return true;


    case SNIPER2_MSGID_FORCE_STATE: {

        Sniper2_ClientEntity_Actor *const pxClientActor = Sniper2_ClientEntity_Actor::FindEntity(m_uPuppetGuid);
        if (pxClientActor != NULL) {

            return pxClientActor->HandleMessage(pxMessage);

        } else {

            return false;
        }
    }

    case SNIPER2_MSGID_TAGGED: {

        const Sniper2_Message_Tag_Complete *pxData = static_cast<const Sniper2_Message_Tag_Complete *>(pxMessage->GetData());


        if (pxData != NULL) {

            if (pxData->GetOwnerGuid() != GetGuid() && m_pxTaggingSystem != NULL) {

                if (pxData->IsEnvironmentTag()) {

                    m_pxTaggingSystem->AddRemoteEnvironmentTag(pxData->GetEnvironmentPosition(), pxData->GetEnvironmentDirection());

                } else

                if (pxData->IsNewTag()) {

                    m_pxTaggingSystem->AddTag(pxData->GetTagGuid(), true, pxData->WasTaggedByPlayer());

                } else {

                    m_pxTaggingSystem->RemoveTag(pxData->GetTagGuid());
                }
            }


            if (!pxData->IsEnvironmentTag()) {

                Sniper2_ClientEntity_PhysicalObject *pxPhysObj = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxData->GetTagGuid(), true);
                if (pxPhysObj != NULL) {

                    pxPhysObj->HandleMessage(pxMessage);
                }
            }
        }

        return true;
    }

    case SNIPER2_MSGID_REQUEST_TUTORIAL_PROMPT:

        if (Sniper2_Settings::GetPlayerProfile().TutorialsEnabled()) {

            const Sniper2_Message_Add_Tutorial_Prompt *pxData = static_cast<const Sniper2_Message_Add_Tutorial_Prompt *>(pxMessage->GetData());

            if (pxData != NULL && GetGuid() == Sniper2_Game_Core::GetPlayerGuid()) {

                unsigned int uKeyID = pxData->GetKeyID();
                unsigned int uPageID = pxData->GetPageID();
                unsigned int uTextID = pxData->GetTextID();
                const wchar_t *pszString = NULL;

                if (uPageID != 0 && uTextID != 0) {

                    if (Asura_HashedLocalisedText::IsValidString(uPageID, uTextID)) {

                        pszString = Asura_HashedLocalisedText::GetString(uPageID, uTextID);
                    }
                }

                Sniper2_Actor_HUDPromptHandler::AddMessageControlledTutorialPrompt(static_cast<SNIPER2_HUD_PROMPT_ID>(uKeyID), pxData->HighPriority(), pxData->UseTimer(), pszString, ASURA_GUID_UNREGISTERED);
            }
        }

        return true;


    case SNIPER2_MSGID_REMOVE_TUTORIAL_PROMPT: {

        const Sniper2_Message_Remove_Tutorial_Prompt *pxData = static_cast<const Sniper2_Message_Remove_Tutorial_Prompt *>(pxMessage->GetData());

        if (pxData != NULL && GetGuid() == Sniper2_Game_Core::GetPlayerGuid()) {

            unsigned int uKeyID = pxData->GetKeyID();

            if (Sniper2_Actor_HUDPromptHandler::IsPromptActive(static_cast<SNIPER2_HUD_PROMPT_ID>(uKeyID))) {

                Sniper2_Actor_HUDPromptHandler::RemovePrompt(static_cast<SNIPER2_HUD_PROMPT_ID>(uKeyID), ASURA_GUID_UNREGISTERED);
            }
        }

        return true;
    }

    case SNIPER2_MSGID_INCOMING_WAVE_DESCRIPTION: {

        const Sniper2_Message_Incoming_Wave_Description *pxData = static_cast<const Sniper2_Message_Incoming_Wave_Description *>(pxMessage->GetData());

        if (pxData != NULL) {

            Sniper2_ClientEntity_Actor *pxPuppet = Sniper2_ClientEntity_Actor::FindEntity(m_uPuppetGuid);
            Sniper2_Actor_HUDHandler *pxHUDHandler = pxPuppet->GetHUDHandler(); // RULE-EXCEPTION: R36, the original used pxPuppet before testing it for NULL
            if (pxPuppet != NULL && pxHUDHandler != NULL) {

                pxHUDHandler->ProcessAndDisplayWaveDescription(*pxData);
            }
        }

        return true;
    }

    case SNIPER2_MSGID_DISPLAY_ROUND_STATS: {

        Sniper2_ClientEntity_Actor *pxPuppet = Sniper2_ClientEntity_Actor::FindEntity(m_uPuppetGuid);
        if (pxPuppet != NULL) {

            Sniper2_Actor_HUDHandler *pxHUDHandler = pxPuppet->GetHUDHandler();
            if (pxPuppet != NULL && pxHUDHandler != NULL) {

                pxHUDHandler->DisplayRoundStats();
            }
        }


        Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SD_WAVES_COMPLETED, 1);

        return true;
    }

    case SNIPER2_MSGID_SYNCHRONISED_BULLETCAM: {

        Sniper2_ClientEntity_Actor *pxPuppet = Sniper2_ClientEntity_Actor::FindEntity(m_uPuppetGuid);
        if (pxPuppet != NULL) {

            SetBulletCameraByMessage(pxPuppet->GetActorCamera(), pxMessage);
        }
        return true;
    }
    default:
        break;
    }


    return Asura_Entity::HandleMessage(pxMessage);
}
// match: 0x01683860
void Sniper2_Player::SendActorCreateMessage(bool bRespawn)
{
    Sniper2_Message_CreatePlayerActor xData;
    xData.m_bRespawn = bRespawn;

    Asura_Message *pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_CREATEPLAYERACTOR, sizeof(xData), GetClassification(), &xData);

    Send(pxMessage, 0);
}
// match: 0x01683950
void Sniper2_Player::AddConsoleCmdsAndVars()
{

    Asura_CommandConsole::AddCmd(L"Player.ListRespawnTimeSeconds", Cmd_ListRespawnTimeSeconds);
    Asura_CommandConsole::AddCmd(L"Player.RespawnTimeSecs", Cmd_RespawnTimeSeconds);
    Asura_CommandConsole::AddCmd(L"Player.RequestRespawn", Cmd_RequestRespawn);
    Asura_CommandConsole::AddCmd(L"Player.Die", Cmd_Die);

    Asura_CommandConsole::AddVar(L"Player.FlyCam", &s_bFlyCamEnabled);
    Asura_CommandConsole::AddVar(L"Player.FixCam", &s_bFixCamEnabled);
    Asura_CommandConsole::AddVar(L"Player.ShowCam", &s_bShowCam);



    Asura_CommandConsole::AddVar(L"Player.RenderPlayerLightValue", &dvs_bRenderPlayerLightValue);
    Asura_CommandConsole::AddVar(L"Player.PlayerLightValuePower", &dvs_fPlayerLightValuePower, 0.0f, 100.0f);


}
// match: 0x01683A70
void Sniper2_Player::UpdateCurrentControlMap()
{
    if (!IsInitialised() || !Sniper2_Game_Core::HasGameStarted()) {

        return;
    }

    if (!IsFlyCamEnabled()) {

        if (GetInputHandler()) {

            GetInputHandler()->UpdateCurrentControlMap();
        }
    }
}
// match: 0x01683B10
void Sniper2_Player::UpdateInput()
{
    if (!IsInitialised() || !Sniper2_Game_Core::HasGameStarted()) {

        return;
    }

    if (!IsFlyCamEnabled()) {

        if (GetInputHandler()) {


            Asura_Message *pxMessage = GetInputHandler()->Update(GetPuppetGuid());

            if (pxMessage != NULL) {

                Send(pxMessage, GetPuppetGuid());
            }
        }
    }
}
// match: 0x01683BF0
bool Sniper2_Player::IsLocalPlayer(unsigned int uGuid)
{
    unsigned int uPlayerGuid = GetGuid();

    if (uGuid == uPlayerGuid || uGuid == m_uPuppetGuid) {

        return true;

    } else {

        const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(uGuid);
        if (pxClient != NULL) {

            return pxClient->IsLocalPlayer();

        } else {

            return false;
        }
    }
}
// match: 0x01683CC0
void Sniper2_Player::SendPlayerConnectedMsg(bool bRestart)
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_PLAYERCONNECTED, sizeof(Sniper2_MsgData_PlayerConnected), 0, NULL);

    if (pxMessage != NULL) {

        Sniper2_MsgData_PlayerConnected *pxData = static_cast<Sniper2_MsgData_PlayerConnected *>(pxMessage->GetData());

        pxData->PlayerGuid = GetGuid();
        pxMessage->To = 0;
        pxMessage->UseGuaranteedDelivery();






        pxData->SetPlayerReady(s_bConfirmedLoadout);


        pxData->SetIsRestarting(bRestart);

        Asura_Network::Send(pxMessage, true, true);
    }
}
// match: 0x01683E50
void Sniper2_Player::SendPlayerPausedMessage(bool bPaused)
{

    if (Sniper2_Settings::IsAdversarialMP()) return;

    Asura_Message *pxMessage = NULL;

    if (bPaused) {

        pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_PAUSED, 0, 0, NULL);

    } else {

        pxMessage = Asura_Network::CreateMessage(SNIPER2_MSGID_UNPAUSED, 0, 0, NULL);
    }

    if (pxMessage != NULL) {

        pxMessage->From = GetGuid();
        pxMessage->To = 0;
        pxMessage->UseGuaranteedDelivery();

        Asura_Network::Send(pxMessage, true, true);
    }
}
// match: 0x01683F50
void Sniper2_Player::SendLoadoutConfirmMessage()
{

    Asura_Chunk_Memory_Stream xStream(0x20000, true);





    WriteToLoadoutStream(xStream);

    unsigned int uSize = xStream.GetPosition();

    Asura_Message *pxMsg = Asura_Network::CreateMessage(SNIPER2_MSGID_LOADOUT_CONFIRM, uSize, GetClassification(), xStream.GetStartAddress());
    if (pxMsg != NULL) {

        pxMsg->SetFromGuid(GetGuid());
        pxMsg->SetToGuid(0);
        pxMsg->UseGuaranteedDelivery();

        Asura_Network::Send(pxMsg, true, true);
    }
}
// match: 0x016840B0
void Sniper2_Player::WriteToLoadoutStream(Asura_Chunk_Memory_Stream &xStream)
{

    xStream << GetGuid();

    xStream << Sniper2_Actor_PlayerLoadoutSelector::GetPlayerLoadout();

    xStream << Sniper2_Actor_PlayerLoadoutSelector::GetRifleOverride();

    xStream << Sniper2_Actor_PlayerLoadoutSelector::GetPistolOverride();

    xStream << Sniper2_Actor_PlayerLoadoutSelector::GetSMGOverride();

    xStream << Sniper2_Actor_PlayerLoadoutSelector::GetBinoculars();

    xStream << Sniper2_Actor_PlayerLoadoutSelector::GetRocks();


    unsigned int uNumberOfItems = Sniper2_Actor_PlayerLoadoutSelector::GetNumberOfItemsSelectedByPlayer();
    xStream << uNumberOfItems;


    xStream << Sniper2_Actor_PlayerLoadoutSelector::GetTotalPlayerItemQuantity();

    for (unsigned int u = 0; u < Sniper2_Actor_PlayerLoadoutSelector::GetNumberOfAvailableItems(); u++) {


        if (Sniper2_Actor_PlayerLoadoutSelector::GetItemCountOverride(u) > 0) {


            xStream << Sniper2_Actor_PlayerLoadoutSelector::GetItemOverride(u);

            xStream << Sniper2_Actor_PlayerLoadoutSelector::GetItemCountOverride(u);
        }
    }
}
// match: 0x01684550
void Sniper2_Player::SetBulletCamThreshold(float fShotBulletCamScore)
{


    float fThresholdAdjustedScore = Sniper2_InventoryWeapon_RangedWeapon::GetBulletCamScoreThresholdInitialMultiplier() * fShotBulletCamScore;
    if (Sniper2_InventoryWeapon_RangedWeapon::GetBulletCamScoreThresholdAddNewScore()) {

        m_fBulletCamScoreThreshold += fThresholdAdjustedScore;

    } else {

        m_fBulletCamScoreThreshold = fThresholdAdjustedScore;
    }
    m_fBulletCamScoreReductionTimer = Sniper2_InventoryWeapon_RangedWeapon::GetBulletCamScoreThresholdHoldTime();


    if (fShotBulletCamScore >= Sniper2_InventoryWeapon_RangedWeapon::GetBulletCamRecentSequenceHighScoreThreshold()) {


        m_fBulletCamScoreMultiplierAt0Time = GetCurrentBulletCamScoreMultiplier() * Sniper2_InventoryWeapon_RangedWeapon::GetBulletCamRecentSequenceHighScoreMultiplier();


        m_fBulletCamScoreMultiplierTimeLimit = (m_fBulletCamScoreMultiplierTimeLimit - m_fBulletCamScoreMultiplierTimer) + Sniper2_InventoryWeapon_RangedWeapon::GetBulletCamRecentSequenceHighScoreDecayTime();
        m_fBulletCamScoreMultiplierTimer = 0.0f;

    } else if (fShotBulletCamScore >= Sniper2_InventoryWeapon_RangedWeapon::GetBulletCamRecentSequenceLowScoreThreshold()) {


        m_fBulletCamScoreMultiplierAt0Time = GetCurrentBulletCamScoreMultiplier() * Sniper2_InventoryWeapon_RangedWeapon::GetBulletCamRecentSequenceLowScoreMultiplier();


        m_fBulletCamScoreMultiplierTimeLimit = (m_fBulletCamScoreMultiplierTimeLimit - m_fBulletCamScoreMultiplierTimer) + Sniper2_InventoryWeapon_RangedWeapon::GetBulletCamRecentSequenceLowScoreDecayTime();
        m_fBulletCamScoreMultiplierTimer = 0.0f;
    }
}
// match: 0x01684960
bool Sniper2_Player::CanActivateBulletCam(float fShotBulletCamScore, bool bIgnoreThreshold) const
{

    if (Sniper2_Settings::GetIsGameEnding()) {

        return false;
    }

    return bIgnoreThreshold || fShotBulletCamScore >= m_fBulletCamScoreThreshold;
}
// match: 0x01684A00
float Sniper2_Player::GetCurrentBulletCamScoreMultiplier() const
{
    if (m_fBulletCamScoreMultiplierTimer >= m_fBulletCamScoreMultiplierTimeLimit) {

        return 1.0f;

    } else {

        float fTimerMultiplier = m_fBulletCamScoreMultiplierTimer / m_fBulletCamScoreMultiplierTimeLimit;

        fTimerMultiplier *= fTimerMultiplier;


        float fResult = (1.0f - m_fBulletCamScoreMultiplierAt0Time) * fTimerMultiplier + m_fBulletCamScoreMultiplierAt0Time;

        return fResult;
    }
}
// match: 0x01684AD0
void Sniper2_Player::OnPuppetTeleportFromStaticMessage()
{
    if (m_pxInputHandler != NULL) {

        m_pxInputHandler->ForceAimType(Sniper2_Actor_InputHandler::AT_NOT_AIMING);
        m_pxInputHandler->ClearPendingWeaponChange();
    }
}
// match: 0x01684C20
void Sniper2_Player::SetPuppetGuid(unsigned int uGuid)
{


    if (m_uPuppetGuid != uGuid) {



        m_uPuppetGuid = uGuid;
        m_xSpectatorCam = Sniper2_Spectator_Camera(m_uPuppetGuid);
        m_xBulletCamera.Setup(m_uPuppetGuid);

        if (m_pxInputHandler != NULL) {

            m_pxInputHandler->SetOwnerPuppetGuid(m_uPuppetGuid);




            m_pxInputHandler->RefreshBlueprintData();
        }

        if (m_pxTaggingSystem != NULL && m_pxTaggingSystem->GetOwnerPuppet() != m_uPuppetGuid) {

            m_pxTaggingSystem->SetOwnerPuppet(m_uPuppetGuid);
        }

        if (Sniper2_Settings::IsMultiPlayer() && m_uPuppetGuid != ASURA_GUID_UNREGISTERED) {

            m_fRespawnTimer = static_cast<float>(Sniper2_Multiplayer_GameRules::GetRespawnTimeSecs());
            m_bRequestRespawn = false;
        }


        m_bInitialised = (m_uPuppetGuid != ASURA_GUID_UNREGISTERED) ? true : false;
    }
}
// match: 0x01684EA0
bool Sniper2_Player::Cmd_ListRespawnTimeSeconds(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Display respawn time in seconds for player");
        return true;

    } else {

        if (uIndex == 0) {

            Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
            if (pxPlayer != NULL) {

                Asura_CommandConsole::Printf(L"%d", Asura_Maths::FloatToInt_Ceil(pxPlayer->GetRespawnTimeSecs()));

            } else {

                Asura_CommandConsole::PrintRaw(L"0");
            }

            return true;
        }
    }

    return false;
}
// match: 0x01685090
bool Sniper2_Player::Cmd_RespawnTimeSeconds(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf("Return respawn time in seconds for player");
        return true;

    } else {

        Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxPlayer != NULL) {

            Asura_CommandConsole::Printf(L"%d", Asura_Maths::FloatToInt_Ceil(pxPlayer->GetRespawnTimeSecs()));

        } else {

            Asura_CommandConsole::PrintRaw(L"0");
        }
    }

    return true;
}
// match: 0x01685150
bool Sniper2_Player::Cmd_RequestRespawn(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf("Display respawn time in seconds for player");
        return true;

    } else {

        Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxPlayer != NULL) {

            pxPlayer->RequestRespawn();
        }
    }

    return true;
}
// match: 0x01685210
bool Sniper2_Player::Cmd_Die(bool bHelp)
{
    if (bHelp) {

        Asura_CommandConsole::Printf("Kill the local player");
        return true;

    } else {

        Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
        if (pxPlayer != NULL) {

            unsigned int uPuppetGuid = pxPlayer->GetPuppetGuid();
            float fTimeStamp = Asura_Timers::GetServerAbsoluteTime();
            float fDamage = 1000.0f;













            Sniper2_EntityDamage_RequestVictim xDamage(0, 0, fDamage, uPuppetGuid, 0, fTimeStamp, uPuppetGuid, Asura_Vector_3(0.0f, 0.0f, 0.0f), Asura_Vector_3(0.0f, 1.0f, 0.0f), Asura_Vector_3(0.0f, -1.0f, 0.0f), 0, 0, false, 1.0f, -1, ASURA_GUID_UNREGISTERED, -1, false, -1, false, false, false, false, 0);

            Sniper2_Message_EntityDamage_RequestVictim::Send(xDamage, uPuppetGuid, uPuppetGuid, 0.0f, true, 0);

        }
    }

    return true;
}
// match: 0x01685460
void Sniper2_Player::RenderPlayerAimingAid()
{
    Asura_Hashed_List_It<Sniper2_Player> xItr(s_xList, true);
    while (!xItr.Done()) {

        Sniper2_Player *pxPlayer = xItr.GetCurrent();

        if (pxPlayer != NULL) {

            Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(pxPlayer->m_uPuppetGuid);

            if (pxClient != NULL && !pxClient->IsRagdoll() && pxClient->IsEntityActive() && Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_HUD)) {

                xItr.GetCurrent()->RenderAimingAid();
            }
        }

        xItr.Next();
    }
}
// match: 0x016855C0
void Sniper2_Player::RenderAimingAid() const {
    Sniper2_ClientEntity_Actor *pxClient = Sniper2_Game_Core::GetPlayerActor();




    if (pxClient != NULL && !pxClient->IsRagdoll() && pxClient->IsEntityActive() && pxClient->GetInputHandler() && pxClient->GetInputHandler()->IsScoped() && Sniper2_FrontEnd_InGame::IsScopeMenuOpen(false) && Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_HUD)) {

        const Sniper2_Actor_HUDHandler *pxHUDHandler = pxClient->GetHUDHandler();
        if (pxHUDHandler != NULL) {

            pxHUDHandler->RenderAimingAid();
        }
    }
}

// match: 0x016856E0
void Sniper2_Player::RenderPlayerCoordinates()
{
    Sniper2_ClientEntity_Actor *pxActor = Sniper2_Game_Core::GetPlayerActor();
    if (pxActor != NULL) {

        if (Sniper2_Cheat_System::IsCheatActive(uSNIPER2_CHEAT_PLAYER_SHOWCOORDINATES)) {

            Asura_DebugText::AddTextBlock(4, 3, 0xFFFFFFFFu, 0, "Pos: x:%0.2f , y:%0.2f, z:%0.2f", pxActor->GetCurrentPosition().GetX(), pxActor->GetCurrentPosition().GetY(), pxActor->GetCurrentPosition().GetZ());
        }
    }
}

// match: 0x01685850
void Sniper2_Player::RenderScopeHitIndicators()
{
    Sniper2_ClientEntity_Actor *pxClient = Sniper2_Game_Core::GetPlayerActor();



    if (pxClient != NULL && !pxClient->IsRagdoll() && pxClient->IsEntityActive() && pxClient->GetInputHandler() && pxClient->GetInputHandler()->IsScoped() && Sniper2_FrontEnd_InGame::IsScopeMenuOpen(true) && Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_HUD)) {

        if (pxClient->GetHUDHandler()) {

            pxClient->GetHUDHandler()->RenderScopeHitIndicators();
        }
    }
}
// match: 0x01685970
void Sniper2_Player::RenderPlayerAwarenessMeter()
{
    Sniper2_Player::Platform_PreRenderAwarenessMeter();

    Asura_Hashed_List_It<Sniper2_Player> xItr(s_xList, true);
    while (!xItr.Done()) {

        Sniper2_Player *pxPlayer = xItr.GetCurrent();

        if (pxPlayer != NULL) {

            Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(pxPlayer->m_uPuppetGuid);

            if (pxClient != NULL && !pxClient->IsRagdoll() && pxClient->IsEntityActive() && Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_HUD)) {

                if (pxClient->GetHUDHandler()) {

                    pxClient->GetHUDHandler()->RenderAwarenessMeter();
                }
            }
        }

        xItr.Next();
    }

    Sniper2_Player::Platform_PostRenderAwarenessMeter();
}
// match: 0x01685B00
void Sniper2_Dynamic_Audio::Initialise()
{
    Reset();
}
// match: 0x01685B50
void Sniper2_Dynamic_Audio::Reset()
{
    SetCurrentState(PASSIVE);
}
// match: 0x01685BB0
void Sniper2_Dynamic_Audio::SetCurrentState(Sniper2_Dynamic_Audio_State eState)
{
    m_eCurrentState = eState;
    m_fCurrentStateTime = 0.0f;
}
// match: 0x01685C10
Sniper2_Dynamic_Audio_State Sniper2_Dynamic_Audio::GetCurrentState()
{
    return m_eCurrentState;
}
// match: 0x01685C50
bool Sniper2_Dynamic_Audio::IsActorViable(const Sniper2_ServerEntity_Actor *pxActor)
{
    if (pxActor != NULL) {

        if (pxActor->IsPlayer()) {

            return false;
        }

        if (pxActor->IsDead() || !pxActor->IsEntityActive() || pxActor->IsDestroyed()) {

            return false;
        }
    }
    return true;

}
// match: 0x01685D40
void Sniper2_Dynamic_Audio::Update()
{

    m_fCurrentStateTime += Asura_Timers::GetGameTimeSlice();

    unsigned int uNumPassive = 0;
    unsigned int uNumSuspicious = 0;
    unsigned int uNumAlert = 0;
    unsigned int uNumAggressive = 0;

    for (int i = 0; i < SNIPER2_NUM_PLAYERSLOTS; i++) {

        unsigned int uPlayerGuid = i + ASURA_GUID_FIRSTPLAYER;

        Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = Sniper2_ClientEntity_PlayerInfo::FindEntity(uPlayerGuid);

        if (pxPlayerInfo != NULL) {

            Sniper2_ClientEntity_Actor *pxPlayerActor = Sniper2_ClientEntity_Actor::FindEntity(pxPlayerInfo->GetPuppetGuid());
            if (pxPlayerActor != NULL && !pxPlayerActor->IsDead() && !pxPlayerActor->IsIncapacitated()) {



                Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_Actor> xActorIter(Sniper2_ClientEntity_Actor::GetList(), true);
                for (;
                     !xActorIter.Done(); xActorIter.Next()) {

                    const Sniper2_ClientEntity_Actor *pxActor = xActorIter.GetCurrent();
                    if (pxActor != NULL && !pxActor->IsDead() && !pxActor->IsIncapacitated() && !pxActor->IsAISniper()) {

                        if (pxActor->IsAwareOfPlayer(uPlayerGuid)) {

                            SNIPER2_AI_ALERT_STATE eState = static_cast<SNIPER2_AI_ALERT_STATE>(pxActor->GetCurrentAlertState());
                            switch (eState) {


                            case SNIPER2_ALERT_STATE_PASSIVE: {
                                uNumPassive++;
                                break;
                            }

                            case SNIPER2_ALERT_STATE_SUSPICIOUS: {
                                uNumSuspicious++;
                                break;
                            }

                            case SNIPER2_ALERT_STATE_ALERT: {
                                uNumAlert++;
                                break;
                            }

                            case SNIPER2_ALERT_STATE_AGGRESSIVE: {
                                uNumAggressive++;
                                break;
                            }


                            default:
                                ASURA_ASSERT((eState == SNIPER2_ALERT_STATE_NUM_ENTRIES), "Unexpected state from AI in Sniper2_Dynamic_Audio::Update");
                            }
                        }
                    }
                }
            }
        }

    }

    if (uNumAggressive != 0) {

        SetCurrentState(ATTACKING);

    } else if (uNumAlert != 0) {

        SetCurrentState(ALERT);

    } else if (uNumSuspicious != 0) {

        SetCurrentState(SUSPICIOUS);

    } else {

        SetCurrentState(PASSIVE);
    }

}

// match: 0x01686130
bool Sniper2_PlayerLoadout_Confirm::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == SNIPER2_MSGID_LOADOUT_CONFIRM) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");

        unsigned char ucNumFields = GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_PlayerLoadout_Confirm));
        RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// match: 0x016862D0
void Sniper2_PlayerLoadout_Confirm::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_PlayerLoadout_Confirm xDummy;
    // RULE-EXCEPTION: R4, the field offset is computed from a dummy object
    pxNetMsg->RegisterField("m_uPlayerGuid", Asura_FieldType_Guid, reinterpret_cast<const char *>(&xDummy.m_uPlayerGuid) - reinterpret_cast<const char *>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
    pxNetMsg->RegisterBitfieldFieldBits("m_uLoadoutField", Asura_FieldType_uint_Bitfield, reinterpret_cast<const char *>(&xDummy.m_uLoadoutField) - reinterpret_cast<const char *>(&xDummy), 32u, 9u, 0, Asura_Threshold_AnyChange, NULL); // RULE-EXCEPTION: R4, the field offset is computed from a dummy object
}


// match: 0x01686400
void Sniper2_PlayerLoadout_Confirm::SetItemOverride(unsigned int uItemIndex, unsigned int uOverride)
{
    switch (uItemIndex) {


    case 0:
        m_uItem1Override = uOverride;
        break;


    case 1:
        m_uItem2Override = uOverride;
        break;


    case 2:
        m_uItem3Override = uOverride;
        break;


    case 3:
        m_uItem4Override = uOverride;
        break;


    case 4:
        m_uItem5Override = uOverride;
        break;


    case 5:
        m_uItem6Override = uOverride;
        break;

    default:
        break;

    }

}
// match: 0x01686560
unsigned int Sniper2_PlayerLoadout_Confirm::GetItemOverride(unsigned int uItemIndex) const
{
    switch (uItemIndex) {


    case 0:
        return m_uItem1Override;


    case 1:
        return m_uItem2Override;


    case 2:
        return m_uItem3Override;


    case 3:
        return m_uItem4Override;


    case 4:
        return m_uItem5Override;


    case 5:
        return m_uItem6Override;


    default:
        return 0;
    }

}
