#include "Actor/Sniper2_Actor_HeartRateHandler.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_PlayerStats.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_DebugText.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Sniper2_Inventory_Item.h"
#include "Rendering/Asura_Render.h"
#include "Shakes/Asura_Shake_System.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
// data: 0x01A392D0
static float dbg_fDefaultRestingHeartRate = 60.0f;
// data: 0x01A392D4
static float dbg_fMaxHeartRate = 180.0f;
// data: 0x01A392D8
static float dbg_fHeartRateModifierUp = 3.0f;
// data: 0x01A392DC
static float dbg_fHeartRateModifierDown = 2.5f;
// data: 0x01A392E0
static float dbg_fMaxEmptyLungTime = 5.0f;
// data: 0x01A392E4
static float dbg_fMaxDamageTime = 2.0f;
// data: 0x01A392E8
static float dbg_fMaxHealthLost = 10.0f;
// data: 0x01A392EC
static float dbg_fIncreaseFromClimb = 10.0f;
// data: 0x01A392F0
static float dbg_fIncreaseFromMantle = 9.0f;
// data: 0x01A392F4
static float dbg_fIncreaseFromVault = 6.0f;
// data: 0x01A392F8
static float dvs_fHRSpeedUp = 0.2f;
// data: 0x01E67B94
static bool dvs_bEnableHRSpeedUp = false;
// data: 0x01A392FC
float Sniper2_Actor_HeartRateHandler::s_fEmptyLungCurrentTimeScale = 1.0f;
// data: 0x01A39300
float Sniper2_Actor_HeartRateHandler::s_fEmptyLungCurrentZoomBoost = 1.0f;




























































// match: 0x016F1230
Sniper2_Actor_HeartRateHandler::Sniper2_Actor_HeartRateHandler(Sniper2_ClientEntity_Actor &xOwnerClient)
    : m_xOwner(xOwnerClient), m_bHeartBeat(false), m_bIsEmptyLung(false), m_bTargetAssist(false), m_bFocusTime(false), m_bHit(false), m_bMoveIncreaseDone(false), m_fHeartRate(dbg_fDefaultRestingHeartRate), m_fRestingHeartRate(dbg_fDefaultRestingHeartRate), m_fBonusHeartRate(dbg_fDefaultRestingHeartRate - 5.0f), m_fFocusStartHeartRate(dbg_fDefaultRestingHeartRate), m_fFocusEndHeartRate(dbg_fDefaultRestingHeartRate), m_fTargetHeartRate(dbg_fDefaultRestingHeartRate), m_fTimeToNextHeartBeat(0.0f), m_fHeartRateModifierUp(dbg_fHeartRateModifierUp), m_fHeartRateModifierDown(dbg_fHeartRateModifierDown), m_fHeartRateModifierDownNotStanding(dbg_fHeartRateModifierDown), m_fHeartRateModifierDownProne(dbg_fHeartRateModifierDown), m_fTargetHeartRateForRun(dbg_fDefaultRestingHeartRate), m_fTargetHeartRateForSprint(dbg_fDefaultRestingHeartRate), m_fHeartRateModifierRun(dbg_fHeartRateModifierUp), m_fHeartRateModifierSprint(dbg_fHeartRateModifierUp), m_fHeartBeatTime(0.0f), m_fEmptyLungTimer(0.0f), m_fMaxEmptyLungTime(dbg_fMaxEmptyLungTime), m_fEmptyLungCooldownTimer(0.0f), m_fMaxEmptyLungCooldownTime(3.0f), m_fEmptyLungHRBoostRate(1.0f), m_fBonusHRDropRate(0.5f), m_fEmptyLungDuration(0.0f), m_fEmptyLungTimeHRStep(10.0f), m_fEmptyLungTimeFactor(0.1f), m_fEmptyLungCooldownTimeHRStep(10.0f), m_fEmptyLungCooldownTimeFactor(0.1f), m_fHeartRateIncreaseFromMove(0.0f), m_fHeartRateIncreaseFromClimb(dbg_fIncreaseFromClimb), m_fHeartRateIncreaseFromMantle(dbg_fIncreaseFromMantle), m_fHeartRateIncreaseFromVault(dbg_fIncreaseFromVault), m_fHRBoostOnDamagePercent(1.0f), m_fMaxHRBoostOnDamage(5.0f), m_fLastHealth(100.0f), m_fMaxHeartRate(dbg_fMaxHeartRate), m_fEmptyLungTimeScale(0.75f), m_fEmptyLungTimeSlowDownRate(0.5f), m_fEmptyLungTimeSpeedUpRate(1.0f), m_fEmptyLungZoomBoost(1.0f), m_fEmptyLungZoomBoostRate(1.0f), m_iShakeHandle(-1)
{
    m_fLastHealth = m_xOwner.GetHealth();



    const Asura_Blueprint *pxHeartRateBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xC00AA26);
    if (pxHeartRateBlueprint != NULL) {

        m_fRestingHeartRate = pxHeartRateBlueprint->GetParameterAsFloat(0xACDB004C, dbg_fDefaultRestingHeartRate);
        m_fBonusHeartRate = pxHeartRateBlueprint->GetParameterAsFloat(0xE024C71B, m_fBonusHeartRate);
        m_fFocusStartHeartRate = pxHeartRateBlueprint->GetParameterAsFloat(0x64D6A140, m_fRestingHeartRate);
        m_fFocusEndHeartRate = pxHeartRateBlueprint->GetParameterAsFloat(0x8FBD7927, m_fRestingHeartRate);
        m_fHeartRate = m_fRestingHeartRate;
        m_fTargetHeartRate = m_fRestingHeartRate;

        m_fTargetHeartRateForRun = pxHeartRateBlueprint->GetParameterAsFloat(0xA12F81C7, dbg_fDefaultRestingHeartRate);
        m_fTargetHeartRateForSprint = pxHeartRateBlueprint->GetParameterAsFloat(0x58E1215E, dbg_fDefaultRestingHeartRate);

        m_fHeartRateModifierRun = pxHeartRateBlueprint->GetParameterAsFloat(0xCA08354E, dbg_fHeartRateModifierUp);
        m_fHeartRateModifierSprint = pxHeartRateBlueprint->GetParameterAsFloat(0xB2A4EC77, dbg_fHeartRateModifierUp);

        m_fHeartRateModifierUp = m_fHeartRateModifierRun;
        m_fHeartRateModifierDown = pxHeartRateBlueprint->GetParameterAsFloat(0x76FE3971, dbg_fHeartRateModifierDown);
        m_fHeartRateModifierDownNotStanding = pxHeartRateBlueprint->GetParameterAsFloat(0x74EEDC5A, m_fHeartRateModifierDown);
        m_fHeartRateModifierDownProne = pxHeartRateBlueprint->GetParameterAsFloat(0x9A4A7DB5, m_fHeartRateModifierDownNotStanding);

        m_fHeartRateIncreaseFromClimb = pxHeartRateBlueprint->GetParameterAsFloat(0x87092024, dbg_fIncreaseFromClimb);
        m_fHeartRateIncreaseFromMantle = pxHeartRateBlueprint->GetParameterAsFloat(0x6A92B9C4, dbg_fIncreaseFromMantle);
        m_fHeartRateIncreaseFromVault = pxHeartRateBlueprint->GetParameterAsFloat(0x88100BA1, dbg_fIncreaseFromVault);

        m_fMaxEmptyLungTime = pxHeartRateBlueprint->GetParameterAsFloat(0xD18A6418, dbg_fMaxEmptyLungTime);
        m_fMaxEmptyLungCooldownTime = pxHeartRateBlueprint->GetParameterAsFloat(0x5A1C5977, m_fMaxEmptyLungCooldownTime);

        m_fEmptyLungHRBoostRate = pxHeartRateBlueprint->GetParameterAsFloat(0x31E2BB28, m_fEmptyLungHRBoostRate);
        m_fBonusHRDropRate = pxHeartRateBlueprint->GetParameterAsFloat(0x273E8447, m_fBonusHRDropRate);

        m_fEmptyLungTimeHRStep = pxHeartRateBlueprint->GetParameterAsFloat(0x877FE81A, m_fEmptyLungTimeHRStep);
        m_fEmptyLungTimeFactor = pxHeartRateBlueprint->GetParameterAsFloat(0x4234B257, m_fEmptyLungTimeFactor);
        m_fEmptyLungCooldownTimeHRStep = pxHeartRateBlueprint->GetParameterAsFloat(0x72B20E79, m_fEmptyLungCooldownTimeHRStep);
        m_fEmptyLungCooldownTimeFactor = pxHeartRateBlueprint->GetParameterAsFloat(0x3104C418, m_fEmptyLungCooldownTimeFactor);

        m_fHRBoostOnDamagePercent = pxHeartRateBlueprint->GetParameterAsFloat(0x29FC5CA2, m_fHRBoostOnDamagePercent);
        m_fMaxHRBoostOnDamage = pxHeartRateBlueprint->GetParameterAsFloat(0x5A525441, m_fMaxHRBoostOnDamage);

        m_fMaxHeartRate = pxHeartRateBlueprint->GetParameterAsFloat(0x3288B4B6, dbg_fMaxHeartRate);

        m_fEmptyLungTimeScale = pxHeartRateBlueprint->GetParameterAsFloat(0xFBC3262D, m_fEmptyLungTimeScale);
        m_fEmptyLungTimeSlowDownRate = pxHeartRateBlueprint->GetParameterAsFloat(0x9EBF9D45, m_fEmptyLungTimeSlowDownRate);
        m_fEmptyLungTimeSpeedUpRate = pxHeartRateBlueprint->GetParameterAsFloat(0xF0E99100, m_fEmptyLungTimeSpeedUpRate);

        m_fEmptyLungZoomBoost = pxHeartRateBlueprint->GetParameterAsFloat(0x5B2E2340, m_fEmptyLungZoomBoost);
        m_fEmptyLungZoomBoostRate = pxHeartRateBlueprint->GetParameterAsFloat(0x9DD5EA7F, m_fEmptyLungZoomBoostRate);
    }
}
// match: 0x016F1B50
Sniper2_Actor_HeartRateHandler::~Sniper2_Actor_HeartRateHandler()
{
}
// match: 0x016F1B90
void Sniper2_Actor_HeartRateHandler::AddConsoleVars()
{

    Asura_CommandConsole::AddVar(L"Player.HR.HRSpeedU", &dvs_fHRSpeedUp, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"Player.HR.EnableHRSpeedUp", &dvs_bEnableHRSpeedUp);

}
// match: 0x016F1C10
float Sniper2_Actor_HeartRateHandler::GetEmptyLungTimeScale()
{

    if (Sniper2_Settings::IsSinglePlayer()) {

        return s_fEmptyLungCurrentTimeScale;

    } else {

        return 1.0f;
    }
}
// match: 0x016F1C70
void Sniper2_Actor_HeartRateHandler::UpdateHeartRate()
{
    const float fTimeSlice = Asura_Timers::GetGameTimeSlice();


    m_fHeartRate += m_fHeartRateIncreaseFromMove;


    if (m_fTargetHeartRate > m_fHeartRate) {

        m_fHeartRate += fTimeSlice * m_fHeartRateModifierUp;

        if (m_fHeartRate > m_fTargetHeartRate) { m_fHeartRate = m_fTargetHeartRate; }

    } else {

        if (m_xOwner.GetStance(false) == SNIPER2_STAND) {

            m_fHeartRate -= fTimeSlice * m_fHeartRateModifierDown;

        } else if (m_xOwner.GetStance(false) == SNIPER2_PRONE) {

            m_fHeartRate -= fTimeSlice * m_fHeartRateModifierDownProne;

        } else {

            m_fHeartRate -= fTimeSlice * m_fHeartRateModifierDownNotStanding;
        }

        if (m_fTargetHeartRate > m_fHeartRate) { m_fHeartRate = m_fTargetHeartRate; }
    }




    if (m_fHeartBeatTime <= 0.0f) {

        m_bHeartBeat = false;
    }


    m_fTimeToNextHeartBeat -= fTimeSlice;
    m_fHeartBeatTime -= fTimeSlice;


    if (m_fTimeToNextHeartBeat <= 0.0f) {

        PlayHeartBeat();
        m_bHeartBeat = true;
        m_fHeartBeatTime = 0.25f;
        CalculateTimeToNextHeartBeat();
    }


    if (m_fHeartRate >= m_fMaxHeartRate) {

        m_fHeartRate = m_fMaxHeartRate;
    }
}
// match: 0x016F1EE0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Actor_HeartRateHandler::Update() {

    float fCurrentHealth = m_xOwner.GetHealth();


    if (m_fLastHealth > fCurrentHealth) {


        float fHealthLost = m_fLastHealth - fCurrentHealth;
        float fHealthLostAsPercentage = fHealthLost / m_xOwner.GetMaxHealth() * 100.0f;

        m_fHeartRate += Asura_Maths::Min(m_fMaxHRBoostOnDamage, fHealthLostAsPercentage * m_fHRBoostOnDamagePercent);
    }

    m_fLastHealth = fCurrentHealth;


    m_fHeartRateIncreaseFromMove = 0.0f;
    if (m_xOwner.IsMoveInProgress()) {


        if (!m_bMoveIncreaseDone) {

            if (m_xOwner.IsClimbing()) {

                m_fHeartRateIncreaseFromMove = m_fHeartRateIncreaseFromClimb;
                m_bMoveIncreaseDone = true;

            } else if (m_xOwner.IsMantling()) {

                m_fHeartRateIncreaseFromMove = m_fHeartRateIncreaseFromMantle;
                m_bMoveIncreaseDone = true;

            } else if (m_xOwner.IsVaulting()) {

                m_fHeartRateIncreaseFromMove = m_fHeartRateIncreaseFromVault;
                m_bMoveIncreaseDone = true;
            }
        }

    } else {

        m_bMoveIncreaseDone = false;
    }

    if (m_xOwner.GetStance(false) == SNIPER2_PRONE) {


        m_fTargetHeartRate = m_fRestingHeartRate;

    } else {


        Sniper2_MovementSpeed eMoveSpeed = m_xOwner.GetMovementSpeed();
        switch (eMoveSpeed) {
        case SNIPER2_MOVESPEED_IDLE:
        case SNIPER2_MOVESPEED_SLOW:
        case SNIPER2_MOVESPEED_END:


            m_fTargetHeartRate = m_fRestingHeartRate;
            break;
        case SNIPER2_MOVESPEED_MEDIUM:


            m_fTargetHeartRate = m_fTargetHeartRateForRun;
            m_fHeartRateModifierUp = m_fHeartRateModifierRun;
            break;
        case SNIPER2_MOVESPEED_FAST:


            m_fTargetHeartRate = m_fTargetHeartRateForSprint;
            m_fHeartRateModifierUp = m_fHeartRateModifierSprint;
            break;
        }
    }


    if (Sniper2_Settings::ShowHeartRate()) {

        Asura_DebugText::AddTextBlock(5, 10, 0xFFFFFFFFu, 0, "Heart Rate %f", m_fHeartRate);
    }

    float fTimer = Asura_Timers::GetGameTimeSlice();


    if (m_bIsEmptyLung) {

        m_fHeartRate += fTimer * m_fEmptyLungHRBoostRate;
        m_fTargetHeartRate = m_fHeartRate;

        m_fEmptyLungDuration += Asura_Timers::GetFrameTime();

        if (m_fHeartRate >= m_fFocusEndHeartRate) {

            m_bFocusTime = false;
        }

        if (!m_bFocusTime) {

            m_fEmptyLungTimer -= fTimer;
        }

        if (m_fEmptyLungTimer <= 0.0f) {


            SetIsEmptyLung(false);
        }

    } else {


        if (m_fEmptyLungCooldownTimer > 0.0f) {

            m_fEmptyLungCooldownTimer -= fTimer;
        }
        bool bUsingItem = false;

        if (m_xOwner.GetCurrentItem() && m_xOwner.GetCurrentItem()->IsUsing(false)) {

            bUsingItem = true;
        }



        if (m_xOwner.GetMovementSpeed() == SNIPER2_MOVESPEED_IDLE && !m_xOwner.IsMoveInProgress() && !bUsingItem && m_fRestingHeartRate >= m_fHeartRate) {

            m_fHeartRate -= fTimer * m_fBonusHRDropRate;
            if (m_fBonusHeartRate > m_fHeartRate) {

                m_fHeartRate = m_fBonusHeartRate;
            }
            m_fTargetHeartRate = m_fHeartRate;
        }
    }

    if (m_bFocusTime) {

        if (s_fEmptyLungCurrentTimeScale > m_fEmptyLungTimeScale) {

            if (Asura_Timers::GetGameTimeScale() != 0.0f) {


                s_fEmptyLungCurrentTimeScale = Asura_Maths::Max(m_fEmptyLungTimeScale, s_fEmptyLungCurrentTimeScale - Asura_Timers::GetFrameTime() * m_fEmptyLungTimeSlowDownRate);
            }
        }

        if (s_fEmptyLungCurrentZoomBoost > m_fEmptyLungZoomBoost) {

            if (Asura_Timers::GetGameTimeScale() != 0.0f) {


                s_fEmptyLungCurrentZoomBoost = Asura_Maths::Max(m_fEmptyLungZoomBoost, s_fEmptyLungCurrentZoomBoost - Asura_Timers::GetFrameTime() * m_fEmptyLungZoomBoostRate);
            }
        }

    } else {

        float fTargetTimeScale = 1.0f;
        if (dvs_bEnableHRSpeedUp) {

            fTargetTimeScale += (m_fHeartRate - m_fRestingHeartRate) * dvs_fHRSpeedUp / 100.0f;
        }
        if (fTargetTimeScale > s_fEmptyLungCurrentTimeScale) {

            if (Asura_Timers::GetGameTimeScale() != 0.0f) {


                s_fEmptyLungCurrentTimeScale = Asura_Maths::Min(fTargetTimeScale, s_fEmptyLungCurrentTimeScale + Asura_Timers::GetFrameTime() * m_fEmptyLungTimeSpeedUpRate);
            }

        } else {

            s_fEmptyLungCurrentTimeScale = fTargetTimeScale;
        }

        if (1.0f > s_fEmptyLungCurrentZoomBoost) {

            if (Asura_Timers::GetGameTimeScale() != 0.0f) {


                s_fEmptyLungCurrentZoomBoost = Asura_Maths::Min(1.0f, s_fEmptyLungCurrentZoomBoost + Asura_Timers::GetFrameTime() * m_fEmptyLungZoomBoostRate);
            }
        }
    }


    if (Asura_Render::GetCutsceneHasCameraControl()) {

        m_fHeartRate = m_fRestingHeartRate;
        m_fTargetHeartRate = m_fRestingHeartRate;
    }


    UpdateHeartRate();
}
// match: 0x016F2850
void Sniper2_Actor_HeartRateHandler::CalculateTimeToNextHeartBeat()
{

    m_fTimeToNextHeartBeat = 60.0f / m_fHeartRate;
}
// match: 0x016F28B0
void Sniper2_Actor_HeartRateHandler::SetIsEmptyLung(bool bSet)
{
    if (bSet != m_bIsEmptyLung) {

        if (bSet) {

            if (m_fEmptyLungCooldownTimer <= 0.0f) {

                m_bIsEmptyLung = true;
                m_fEmptyLungTimer = m_fMaxEmptyLungTime;
                m_fEmptyLungCooldownTimer = m_fMaxEmptyLungCooldownTime;
                if (m_fHeartRate > m_fRestingHeartRate) {

                    float fPower = (m_fHeartRate - m_fRestingHeartRate) / m_fEmptyLungTimeHRStep;
                    m_fEmptyLungTimer *= Asura_Maths::Power(1.0f - m_fEmptyLungTimeFactor, fPower);
                    fPower = (m_fHeartRate - m_fRestingHeartRate) / m_fEmptyLungCooldownTimeHRStep;
                    m_fEmptyLungCooldownTimer *= Asura_Maths::Power(1.0f - m_fEmptyLungCooldownTimeFactor, fPower);
                }
                m_fEmptyLungDuration = 0.0f;

                m_bTargetAssist = true;

                if (m_fFocusStartHeartRate > m_fHeartRate) {

                    m_bFocusTime = true;
                }
                m_xOwner.TriggerVocalEvent(Sniper2_ClientEntity_Actor::VOCAL_ENTER_HOLD_BREATH);
            }

        } else {

            m_bIsEmptyLung = false;
            m_bTargetAssist = false;
            m_bFocusTime = false;
            Sniper2_PlayerStats_System::IncrementStat(SNIPER2_SC_BREATHHOLD, m_fEmptyLungDuration / 60.0f);
            m_xOwner.TriggerVocalEvent(Sniper2_ClientEntity_Actor::VOCAL_EXIT_HOLD_BREATH);
        }
    }
}
// match: 0x016F2B40
bool Sniper2_Actor_HeartRateHandler::CanEmptyLung() const
{
    return m_fEmptyLungCooldownTimer <= 0.0f;
}
// match: 0x016F2BB0
bool Sniper2_Actor_HeartRateHandler::CanTargetAssist() const
{
    return CanEmptyLung();
}
// match: 0x016F2C00
bool Sniper2_Actor_HeartRateHandler::CanFocusTime() const
{
    return CanEmptyLung() && m_fRestingHeartRate > m_fHeartRate;
}


// match: 0x016F2C90
bool Sniper2_Actor_HeartRateHandler::PlayHeartBeat()
{

    const Sniper2_Actor_InputHandler *pxInputHandler = m_xOwner.GetInputHandler();
    if (pxInputHandler != NULL && pxInputHandler->IsScoped()) {

        float fPitch = m_fHeartRate / m_fRestingHeartRate;
        const Asura_Sound_Event *pxSoundEvent = NULL;
        int xSoundHandle = -1;
        if (!GetIsEmptyLung()) {

            pxSoundEvent = Asura_Sound_Event_Storage::FindEvent(0x7EA30289);

        } else {

            pxSoundEvent = Asura_Sound_Event_Storage::FindEvent(0xE02241EE);
        }
        if (pxSoundEvent != NULL) {

            Asura_Sound_Event_System::PlayEvent(pxSoundEvent, &xSoundHandle, NULL, 1.0f, m_xOwner.GetGuid(), 1.0f);
            if (xSoundHandle != -1) {

                Asura_Sound_Event_System::SetPitchScale(xSoundHandle, fPitch);
                Asura_Sound_Event_System::FinishedWithHandle(xSoundHandle);

                Asura_Shake_System::StartShake(0xE2697603, m_xOwner.GetGuid());

                return true;
            }
        }
    }
    return false;
}
