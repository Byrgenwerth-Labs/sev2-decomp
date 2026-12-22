#include "Vehicle/Sniper2_Truck_AnimationHandler.h"
#include "Entity/PhysicalObject/Vehicle/Truck/Sniper2_ClientVehicle_Truck.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_Vehicle_Messages.h"
#include "Entity/Sniper2_Messages.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "SpecialFX/PFX/Asura_PFX_Effect.h"
#include "SpecialFX/PFX/Asura_PFX_System.h"
#include "SpecialFX/PFX/Asura_PFX_Enums.h"
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_TacticalNavigation.h"

// data: 0x01A3AC64
static float dbg_fSpeedModifier = 0.5f;
// data: 0x01A3AC68
static float dbg_fTimeStep = 0.025f;



























// match: 0x017CEFC0
// Sniper2_Truck_AnimationHandler::Sniper2_Truck_AnimationHandler
Sniper2_Truck_AnimationHandler::Sniper2_Truck_AnimationHandler(Sniper2_ClientEntity_Vehicle &xOwner)
    : Sniper2_Vehicle_AnimationHandler(xOwner), m_pxIdleAnimController(NULL), m_pxBackLeftWheelAnimController(NULL), m_pxBackRightWheelAnimController(NULL), m_pxFrontLeftWheelAnimController(NULL), m_pxFrontRightWheelAnimController(NULL), m_pxFrontWheelsTurnAnimController(NULL), m_pxLeftDoorTurnAnimController(NULL), m_pxRightDoorTurnAnimController(NULL), m_pxMoveAnimController(NULL), m_pxFrontLeftWheelModifier(NULL), m_pxFrontRightWheelModifier(NULL), m_pxBackLeftWheelModifier(NULL), m_pxBackRightWheelModifier(NULL), m_fWheelsAnimDuration(1.0f), m_fMaxVelocity(8.0f), m_bIsDestroyed(0.0f), m_uExhaustLeftMarkerPoint(0u), m_uExhaustLeftPFXHandle(0u), m_bPlaying(false), m_uLeftFrontWheelPFXMarkerPoint(0u), m_uLeftFrontWheelPFXHandle(0u), m_uLeftBackWheelPFXMarkerPoint(0u), m_uLeftBackWheelPFXHandle(0u), m_uRightFrontWheelPFXMarkerPoint(0u), m_uRightFrontWheelPFXHandle(0u), m_uRightBackWheelPFXMarkerPoint(0u), m_uRightBackWheelPFXHandle(0u)
{

}


// match: 0x017CF200
Sniper2_Truck_AnimationHandler::~Sniper2_Truck_AnimationHandler()
{
    if (m_uExhaustLeftPFXHandle != 0u) {

        Asura_PFX_System::DestroyEffect(m_uExhaustLeftPFXHandle);
    }

    if (m_uLeftFrontWheelPFXHandle != 0u) {

        Asura_PFX_System::DestroyEffect(m_uLeftFrontWheelPFXHandle);
    }

    if (m_uLeftBackWheelPFXHandle != 0u) {

        Asura_PFX_System::DestroyEffect(m_uLeftBackWheelPFXHandle);
    }

    if (m_uRightFrontWheelPFXHandle != 0u) {

        Asura_PFX_System::DestroyEffect(m_uRightFrontWheelPFXHandle);
    }

    if (m_uRightBackWheelPFXHandle != 0u) {

        Asura_PFX_System::DestroyEffect(m_uRightBackWheelPFXHandle);
    }
}


// match: 0x017CF2F0
void Sniper2_Truck_AnimationHandler::Initialise()
{
    Sniper2_Vehicle_AnimationHandler::Initialise();

    Sniper2_ClientVehicle_Truck &xTruck = static_cast<Sniper2_ClientVehicle_Truck &>(m_xOwnerVehicle);

    if (xTruck.IsVehicleDestroyed()) {

        Asura_Blueprint *pxBlueprint = m_xOwnerVehicle.GetBlueprint();

        if (pxBlueprint != NULL) {

            unsigned int uDestroyedSkinHash = pxBlueprint->GetParameterAsHash(0x8C46C716, 0u);

            Asura_AnimationController_Group &xRootGroup = m_pxAnimation->GetRootControllerGroup();
            xRootGroup.DestroyAllChildControllers();

            m_pxIdleAnimController = NULL;
            m_pxBackLeftWheelAnimController = NULL;
            m_pxBackRightWheelAnimController = NULL;
            m_pxFrontLeftWheelAnimController = NULL;
            m_pxFrontRightWheelAnimController = NULL;
            m_pxFrontWheelsTurnAnimController = NULL;
            m_pxLeftDoorTurnAnimController = NULL;
            m_pxRightDoorTurnAnimController = NULL;
            m_pxMoveAnimController = NULL;
            m_pxFrontLeftWheelModifier = NULL;
            m_pxFrontRightWheelModifier = NULL;
            m_pxBackLeftWheelModifier = NULL;
            m_pxBackRightWheelModifier = NULL;

            m_pxAnimation->SetSkin(uDestroyedSkinHash, 0u);

            m_bIsDestroyed = 1.0f;

            unsigned int uPostDestroyedPFXHash = pxBlueprint->GetParameterAsHash(0xE1E66129, 0u);
            unsigned int uPostDestroyedPFXMarkerPoint = pxBlueprint->GetParameterAsHash(0x8555E89F, 0u);

            if (uPostDestroyedPFXHash != 0u && uPostDestroyedPFXMarkerPoint != 0u) {


                Asura_Vector_3 xPos;
                Asura_Matrix_3x3 xOri;

                if (m_xOwnerVehicle.GetWorldSpaceMarkerPoint(uPostDestroyedPFXMarkerPoint, &xPos, &xOri)) {

                    Asura_PFX_Effect::Create(xPos, xOri, uPostDestroyedPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
                }
            }
        }
    }

}


// match: 0x017CF5A0
void Sniper2_Truck_AnimationHandler::Shutdown()
{
    Sniper2_Vehicle_AnimationHandler::Shutdown();

    if (m_pxAnimation != NULL) {

        Asura_AnimationController_Group &xRootGroup = m_pxAnimation->GetRootControllerGroup();
        xRootGroup.DestroyAllChildControllers();

        m_pxIdleAnimController = NULL;
        m_pxBackLeftWheelAnimController = NULL;
        m_pxBackRightWheelAnimController = NULL;
        m_pxFrontLeftWheelAnimController = NULL;
        m_pxFrontRightWheelAnimController = NULL;
        m_pxFrontWheelsTurnAnimController = NULL;
        m_pxLeftDoorTurnAnimController = NULL;
        m_pxRightDoorTurnAnimController = NULL;
        m_pxMoveAnimController = NULL;

        delete m_pxFrontLeftWheelModifier;
        delete m_pxFrontRightWheelModifier;
        delete m_pxBackLeftWheelModifier;
        delete m_pxBackRightWheelModifier;

        m_pxFrontLeftWheelModifier = NULL;
        m_pxFrontRightWheelModifier = NULL;
        m_pxBackLeftWheelModifier = NULL;
        m_pxBackRightWheelModifier = NULL;
    }

    Asura_PFX_System::DestroyEffect(m_uExhaustLeftPFXHandle);

    Asura_PFX_System::DestroyEffect(m_uLeftFrontWheelPFXHandle);
    Asura_PFX_System::DestroyEffect(m_uLeftBackWheelPFXHandle);
    Asura_PFX_System::DestroyEffect(m_uRightFrontWheelPFXHandle);
    Asura_PFX_System::DestroyEffect(m_uRightBackWheelPFXHandle);
}

// match: 0x017CF8B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Truck_AnimationHandler::UpdateSkin()
{
    Sniper2_Vehicle_AnimationHandler::UpdateSkin();

    Sniper2_ClientVehicle_Truck &xOurTruck = static_cast<Sniper2_ClientVehicle_Truck &>(GetOwnerVehicle());

    Asura_AnimationAttachment_Animation *pxBackLeftWheel = xOurTruck.GetWheelAnimationAttachment(0x8EEE4832);
    Asura_AnimationAttachment_Animation *pxBackRightWheel = xOurTruck.GetWheelAnimationAttachment(0x4F311F51);
    Asura_AnimationAttachment_Animation *pxFrontLeftWheel = xOurTruck.GetWheelAnimationAttachment(0xE9D961A8);
    Asura_AnimationAttachment_Animation *pxFrontRightWheel = xOurTruck.GetWheelAnimationAttachment(0x51A9349B);

    Asura_Blueprint *pxOurBlueprint = xOurTruck.GetBlueprint();

    if (pxOurBlueprint == NULL) {

        return;
    }

    unsigned int uIdleAnimHash = 0u;
    unsigned int uWheelMoveAnimHash = 0u;
    unsigned int uWheelTurnAnimHash = 0u;

    uIdleAnimHash = pxOurBlueprint->GetParameterAsHash(0x0352F7E5, 0u);

    if (uIdleAnimHash != 0u) {

        Asura_AnimationBlend *pxIdleAnimBlend = new Asura_AnimationBlend(1.0f);
        m_pxIdleAnimController = GetAnimation()->CreateControllerAnimation(0x90005, 2u, uIdleAnimHash, pxIdleAnimBlend, NULL);
    }




    unsigned int uMoveAnimHash = pxOurBlueprint->GetParameterAsHash(0x3CF47A0E, 0u);

    if (uMoveAnimHash != 0u) {

        Asura_AnimationBlend *pxAnimBlend = new Asura_AnimationBlend(1.0f);
        m_pxMoveAnimController = GetAnimation()->CreateControllerAnimation(0x90005, 1u, uMoveAnimHash, pxAnimBlend, NULL);
        m_pxMoveAnimController->Pause();
    }


    uWheelMoveAnimHash = pxOurBlueprint->GetParameterAsHash(0xA4F2DDBD, 0u);

    if (uWheelMoveAnimHash != 0u) {

        if (pxBackLeftWheel != NULL && pxBackLeftWheel->GetAttachedAnimation()) {

            Asura_AnimationBlend *pxBackLeftAnimBlend = new Asura_AnimationBlend(1.0f);
            m_pxBackLeftWheelAnimController = pxBackLeftWheel->GetAttachedAnimation()->CreateControllerAnimation(0x90005, 0u, uWheelMoveAnimHash, pxBackLeftAnimBlend, NULL);
            m_fWheelsAnimDuration = m_pxBackLeftWheelAnimController->GetDuration();
        }

        if (pxBackRightWheel != NULL && pxBackRightWheel->GetAttachedAnimation()) {

            Asura_AnimationBlend *pxBackRightAnimBlend = new Asura_AnimationBlend(1.0f);
            m_pxBackRightWheelAnimController = pxBackRightWheel->GetAttachedAnimation()->CreateControllerAnimation(0x90005, 0u, uWheelMoveAnimHash, pxBackRightAnimBlend, NULL);
            m_fWheelsAnimDuration = m_pxBackRightWheelAnimController->GetDuration();
        }

        if (pxFrontLeftWheel != NULL && pxFrontLeftWheel->GetAttachedAnimation()) {

            Asura_AnimationBlend *pxFrontLeftAnimBlend = new Asura_AnimationBlend(1.0f);
            m_pxFrontLeftWheelAnimController = pxFrontLeftWheel->GetAttachedAnimation()->CreateControllerAnimation(0x90005, 0u, uWheelMoveAnimHash, pxFrontLeftAnimBlend, NULL);
            m_fWheelsAnimDuration = m_pxFrontLeftWheelAnimController->GetDuration();
        }

        if (pxFrontRightWheel != NULL && pxFrontRightWheel->GetAttachedAnimation()) {

            Asura_AnimationBlend *pxFrontRightAnimBlend = new Asura_AnimationBlend(1.0f);
            m_pxFrontRightWheelAnimController = pxFrontRightWheel->GetAttachedAnimation()->CreateControllerAnimation(0x90005, 0u, uWheelMoveAnimHash, pxFrontRightAnimBlend, NULL);
            m_fWheelsAnimDuration = m_pxFrontRightWheelAnimController->GetDuration();
        }
    }

    uWheelTurnAnimHash = pxOurBlueprint->GetParameterAsHash(0xB32BEC69, 0u);

    if (uWheelTurnAnimHash != 0u) {

        Asura_AnimationBlend *pxFrontLeftAnimBlend = new Asura_AnimationBlend(1.0f);

        m_pxFrontWheelsTurnAnimController = GetAnimation()->CreateControllerAnimation(0x80005, 0u, uWheelTurnAnimHash, pxFrontLeftAnimBlend, NULL);
        m_pxFrontWheelsTurnAnimController->Stop();
        m_pxFrontWheelsTurnAnimController->SetParametricTimer(0.5f, true);
    }

    Asura_Animation *pxAnimation = GetAnimation();
    if (pxAnimation != NULL) {


        const float fExtension = pxOurBlueprint->GetParameterAsFloat(0xCB41430E, 0.5f);

        const float fCompression = pxOurBlueprint->GetParameterAsFloat(0x64B00875, 0.5f);

        const float fResultOffset = pxOurBlueprint->GetParameterAsFloat(0xF62FDEA3, 0.0f);



        Asura_Value xBoneValue;

        if (pxOurBlueprint->GetParameterValueByHashID(0x492C715B, xBoneValue) && xBoneValue.GetIntValue() >= 0) {

            m_pxFrontLeftWheelModifier = new Sniper2_Vehicle_BoneDataModifier_Tracks(GetOwnerVehicle(), pxAnimation);
            m_pxFrontLeftWheelModifier->AddSingleWheel(xBoneValue.GetIntValue());
            m_pxFrontLeftWheelModifier->SetExtensionLimit(fExtension);
            m_pxFrontLeftWheelModifier->SetCompressionLimit(fCompression);
            m_pxFrontLeftWheelModifier->SetResultOffset(fResultOffset);
        }


        if (pxOurBlueprint->GetParameterValueByHashID(0xDCB81B48, xBoneValue) && xBoneValue.GetIntValue() >= 0) {

            m_pxFrontRightWheelModifier = new Sniper2_Vehicle_BoneDataModifier_Tracks(GetOwnerVehicle(), pxAnimation);
            m_pxFrontRightWheelModifier->AddSingleWheel(xBoneValue.GetIntValue());
            m_pxFrontRightWheelModifier->SetExtensionLimit(fExtension);
            m_pxFrontRightWheelModifier->SetCompressionLimit(fCompression);
            m_pxFrontRightWheelModifier->SetResultOffset(fResultOffset);
        }


        if (pxOurBlueprint->GetParameterValueByHashID(0x4FF0F61F, xBoneValue) && xBoneValue.GetIntValue() >= 0) {

            m_pxBackLeftWheelModifier = new Sniper2_Vehicle_BoneDataModifier_Tracks(GetOwnerVehicle(), pxAnimation);
            m_pxBackLeftWheelModifier->AddSingleWheel(xBoneValue.GetIntValue());
            m_pxBackLeftWheelModifier->SetExtensionLimit(fExtension);
            m_pxBackLeftWheelModifier->SetCompressionLimit(fCompression);
            m_pxBackLeftWheelModifier->SetResultOffset(fResultOffset);
        }


        if (pxOurBlueprint->GetParameterValueByHashID(0xAE842F04, xBoneValue) && xBoneValue.GetIntValue() >= 0) {

            m_pxBackRightWheelModifier = new Sniper2_Vehicle_BoneDataModifier_Tracks(GetOwnerVehicle(), pxAnimation);
            m_pxBackRightWheelModifier->AddSingleWheel(xBoneValue.GetIntValue());
            m_pxBackRightWheelModifier->SetExtensionLimit(fExtension);
            m_pxBackRightWheelModifier->SetCompressionLimit(fCompression);
            m_pxBackRightWheelModifier->SetResultOffset(fResultOffset);
        }
    }

    m_fMaxVelocity = 3.5f;




    m_uExhaustLeftMarkerPoint = pxOurBlueprint->GetParameterAsHash(0x408F4D85, 0u);
    unsigned int uExhuastLeftPFXHash = pxOurBlueprint->GetParameterAsHash(0xCA63A771, 0u);

    if (m_uExhaustLeftMarkerPoint != 0u && uExhuastLeftPFXHash != 0u) {

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;

        if (xOurTruck.GetWorldSpaceMarkerPoint(m_uExhaustLeftMarkerPoint, &xPos, &xOri)) {


            m_uExhaustLeftPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uExhuastLeftPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
        }
    }



    Asura_Value xValue;


    if (pxOurBlueprint->GetParameterValueByHashID(0xE9D961A8, xValue)) {

        unsigned int uLeftFrontWheelasBPHash = xValue.GetHashIDValue();

        if (uLeftFrontWheelasBPHash != 0u) {

            Asura_Blueprint *pxLeftFrontWheelBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uLeftFrontWheelasBPHash);

            if (pxLeftFrontWheelBlueprint != NULL) {

                unsigned int uAtatchPFXHash = pxLeftFrontWheelBlueprint->GetParameterAsHash(0xA62FA13F, 0u);
                m_uLeftFrontWheelPFXMarkerPoint = pxLeftFrontWheelBlueprint->GetParameterAsHash(0x0E875596, 0u);

                if (m_uLeftFrontWheelPFXMarkerPoint != 0u && uAtatchPFXHash != 0u) {

                    Asura_Vector_3 xPos;
                    Asura_Matrix_3x3 xOri;

                    if (xOurTruck.GetWorldSpaceMarkerPoint(m_uLeftFrontWheelPFXMarkerPoint, &xPos, &xOri)) {

                        m_uLeftFrontWheelPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uAtatchPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
                    }
                }
            }
        }
    }


    if (pxOurBlueprint->GetParameterValueByHashID(0x8EEE4832, xValue)) {

        unsigned int uLeftBackWheelasBPHash = xValue.GetHashIDValue();

        if (uLeftBackWheelasBPHash != 0u) {

            Asura_Blueprint *pxLeftBackWheelBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uLeftBackWheelasBPHash);

            if (pxLeftBackWheelBlueprint != NULL) {

                unsigned int uAtatchPFXHash = pxLeftBackWheelBlueprint->GetParameterAsHash(0xA62FA13F, 0u);
                m_uLeftBackWheelPFXMarkerPoint = pxLeftBackWheelBlueprint->GetParameterAsHash(0x0E875596, 0u);

                if (m_uLeftBackWheelPFXMarkerPoint != 0u && uAtatchPFXHash != 0u) {

                    Asura_Vector_3 xPos;
                    Asura_Matrix_3x3 xOri;

                    if (xOurTruck.GetWorldSpaceMarkerPoint(m_uLeftBackWheelPFXMarkerPoint, &xPos, &xOri)) {

                        m_uLeftBackWheelPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uAtatchPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
                    }
                }
            }
        }
    }


    if (pxOurBlueprint->GetParameterValueByHashID(0x51A9349B, xValue)) {

        unsigned int uRightFrontWheelasBPHash = xValue.GetHashIDValue();

        if (uRightFrontWheelasBPHash != 0u) {

            Asura_Blueprint *pxRightFrontWheelBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uRightFrontWheelasBPHash);

            if (pxRightFrontWheelBlueprint != NULL) {

                unsigned int uAtatchPFXHash = pxRightFrontWheelBlueprint->GetParameterAsHash(0xA62FA13F, 0u);
                m_uRightFrontWheelPFXMarkerPoint = pxRightFrontWheelBlueprint->GetParameterAsHash(0x0E875596, 0u);

                if (m_uRightFrontWheelPFXMarkerPoint != 0u && uAtatchPFXHash != 0u) {

                    Asura_Vector_3 xPos;
                    Asura_Matrix_3x3 xOri;

                    if (xOurTruck.GetWorldSpaceMarkerPoint(m_uRightFrontWheelPFXMarkerPoint, &xPos, &xOri)) {

                        m_uRightFrontWheelPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uAtatchPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
                    }
                }
            }
        }
    }



    if (pxOurBlueprint->GetParameterValueByHashID(0x4F311F51, xValue)) {

        unsigned int uRightBackWheelasBPHash = xValue.GetHashIDValue();

        if (uRightBackWheelasBPHash != 0u) {

            Asura_Blueprint *pxRightBackWheelBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uRightBackWheelasBPHash);

            if (pxRightBackWheelBlueprint != NULL) {

                unsigned int uAtatchPFXHash = pxRightBackWheelBlueprint->GetParameterAsHash(0xA62FA13F, 0u);
                m_uRightBackWheelPFXMarkerPoint = pxRightBackWheelBlueprint->GetParameterAsHash(0x0E875596, 0u);

                if (m_uRightBackWheelPFXMarkerPoint != 0u && uAtatchPFXHash != 0u) {

                    Asura_Vector_3 xPos;
                    Asura_Matrix_3x3 xOri;

                    if (xOurTruck.GetWorldSpaceMarkerPoint(m_uRightBackWheelPFXMarkerPoint, &xPos, &xOri)) {

                        m_uRightBackWheelPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uAtatchPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
                    }
                }
            }
        }
    }
}


// match: 0x017D0CF0
void Sniper2_Truck_AnimationHandler::Reset()
{
    Sniper2_Vehicle_AnimationHandler::Reset();
}


// match: 0x017D0D40
void Sniper2_Truck_AnimationHandler::Update()
{

    Sniper2_Vehicle_AnimationHandler::Update();

    if (m_bIsDestroyed == 0.0f) {

        UpdateWheelMoveAnims();

        UpdateWheelTurnAnims();

        UpdateMoveAnim();
        Sniper2_ClientVehicle_Truck &xOurCar = static_cast<Sniper2_ClientVehicle_Truck &>(GetOwnerVehicle());

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;

        if (xOurCar.GetAnimation() != NULL) {

            if (xOurCar.GetAnimation()->GetCachedMarkerLocationFromHash(m_uExhaustLeftMarkerPoint, &xPos, &xOri, true, -1)) {

                Asura_PFX_System::SetEffectPosition(m_uExhaustLeftPFXHandle, xPos, xOri, false);
            }

            if (xOurCar.GetAnimation()->GetCachedMarkerLocationFromHash(m_uLeftFrontWheelPFXMarkerPoint, &xPos, &xOri, true, -1)) {

                Asura_PFX_System::SetEffectPosition(m_uLeftFrontWheelPFXHandle, xPos, xOri, false);
            }

            if (xOurCar.GetAnimation()->GetCachedMarkerLocationFromHash(m_uRightFrontWheelPFXMarkerPoint, &xPos, &xOri, true, -1)) {

                Asura_PFX_System::SetEffectPosition(m_uRightFrontWheelPFXHandle, xPos, xOri, false);
            }

            if (xOurCar.GetAnimation()->GetCachedMarkerLocationFromHash(m_uLeftBackWheelPFXMarkerPoint, &xPos, &xOri, true, -1)) {

                Asura_PFX_System::SetEffectPosition(m_uLeftBackWheelPFXHandle, xPos, xOri, false);
            }

            if (xOurCar.GetAnimation()->GetCachedMarkerLocationFromHash(m_uRightBackWheelPFXMarkerPoint, &xPos, &xOri, true, -1)) {

                Asura_PFX_System::SetEffectPosition(m_uRightBackWheelPFXHandle, xPos, xOri, false);
            }

            const unsigned int uMovementMode = GetOwnerVehicle().GetMovementMode();

            if (uMovementMode == Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_IDLE) {

                Asura_PFX_System::StopEffect(m_uExhaustLeftPFXHandle, false);
                Asura_PFX_System::StopEffect(m_uLeftFrontWheelPFXHandle, false);
                Asura_PFX_System::StopEffect(m_uLeftBackWheelPFXHandle, false);
                Asura_PFX_System::StopEffect(m_uRightFrontWheelPFXHandle, false);
                Asura_PFX_System::StopEffect(m_uRightBackWheelPFXHandle, false);
                m_bPlaying = false;
            }
            else {

                if (!m_bPlaying) {

                    PlayExhaustStartupPFX();
                    Asura_PFX_System::StartEffect(m_uExhaustLeftPFXHandle);
                    Asura_PFX_System::StartEffect(m_uLeftFrontWheelPFXHandle);
                    Asura_PFX_System::StartEffect(m_uLeftBackWheelPFXHandle);
                    Asura_PFX_System::StartEffect(m_uRightFrontWheelPFXHandle);
                    Asura_PFX_System::StartEffect(m_uRightBackWheelPFXHandle);
                    m_bPlaying = true;
                }
            }
        }
    }
    else {

        Asura_PFX_System::DestroyEffect(m_uExhaustLeftPFXHandle);
        Asura_PFX_System::DestroyEffect(m_uLeftFrontWheelPFXHandle);
        Asura_PFX_System::DestroyEffect(m_uLeftBackWheelPFXHandle);
        Asura_PFX_System::DestroyEffect(m_uRightFrontWheelPFXHandle);
        Asura_PFX_System::DestroyEffect(m_uRightBackWheelPFXHandle);
    }




























}


// match: 0x017D1280
void Sniper2_Truck_AnimationHandler::PlayExhaustStartupPFX()
{
    Sniper2_ClientVehicle_Truck &xOurCar = static_cast<Sniper2_ClientVehicle_Truck &>(GetOwnerVehicle());

    Asura_Blueprint *pxOurBlueprint = xOurCar.GetBlueprint();

    if (pxOurBlueprint == NULL) {

        return;
    }


    unsigned int uExhuastLeftPFXHash = pxOurBlueprint->GetParameterAsHash(0xE97C8FAF, 0u);

    if (m_uExhaustLeftMarkerPoint != 0u && uExhuastLeftPFXHash != 0u) {

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;

        if (xOurCar.GetWorldSpaceMarkerPoint(m_uExhaustLeftMarkerPoint, &xPos, &xOri)) {

            Asura_PFX_Effect::Create(xPos, xOri, uExhuastLeftPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
        }
    }
}



// match: 0x017D13E0
void Sniper2_Truck_AnimationHandler::UpdateMoveAnim()
{
    if (m_pxMoveAnimController != NULL) {

        const unsigned int uMovementMode = GetOwnerVehicle().GetMovementMode();

        if (uMovementMode == Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_IDLE) {

            if (m_pxMoveAnimController->IsPlaying()) {

                m_pxMoveAnimController->Pause();
            }
        }
        else {

            if (m_pxMoveAnimController->IsPaused()) {

                m_pxMoveAnimController->Play();
            }
            else {

                Sniper2_ClientVehicle_Truck &xOurTruck = static_cast<Sniper2_ClientVehicle_Truck &>(GetOwnerVehicle());

                float fVelocity = xOurTruck.GetVelocity();
                float fMaxVelocity = 8.0f;
                float fWeight = fVelocity / fMaxVelocity;
                fWeight = Asura_Maths::ClampToRange<float>(fWeight, 0.0f, 1.0f);
                m_pxMoveAnimController->GetBlendToPreviousController()->SetWeight(fWeight);
            }
        }
    }
}




// match: 0x017D1670
void Sniper2_Truck_AnimationHandler::UpdateWheelMoveAnims()
{
    if (m_pxBackLeftWheelAnimController == NULL || m_pxBackRightWheelAnimController == NULL || m_pxFrontLeftWheelAnimController == NULL || m_pxFrontRightWheelAnimController == NULL) {

        ASURA_ASSERTF(false, "Sniper2_Truck_AnimationHandler::UpdateWheelMoveAnims - Wheel Anims Are Invalid");
        return;
    }

    const float fVelocity = GetOwnerVehicle().GetVelocity();

    const unsigned int uMovementMode = GetOwnerVehicle().GetMovementMode();

    switch (uMovementMode) {

    case Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_MOVING: {

        float fDurationToUse = m_fWheelsAnimDuration;

        if (fVelocity != 0.0f) {

            float fModifier = 2.0f / (fVelocity / m_fMaxVelocity);
            fDurationToUse = m_fWheelsAnimDuration * fModifier;
        }

        if (fVelocity == 0.0f) {

            PauseWheelAnims();
        }
        else {

            PlayWheelAnims();
            SetWheelAnimDuration(fDurationToUse);
        }
        break;
    }
    default: {


        PauseWheelAnims();
        break;
    }
    }
}


// match: 0x017D1860
void Sniper2_Truck_AnimationHandler::PauseWheelAnims()
{
    m_pxBackLeftWheelAnimController->Pause();
    m_pxBackRightWheelAnimController->Pause();
    m_pxFrontLeftWheelAnimController->Pause();
    m_pxFrontRightWheelAnimController->Pause();
}


// match: 0x017D18E0
void Sniper2_Truck_AnimationHandler::PlayWheelAnims()
{
    if (m_pxBackLeftWheelAnimController->IsPaused()) {

        m_pxBackLeftWheelAnimController->Play();
    }

    if (m_pxBackRightWheelAnimController->IsPaused()) {

        m_pxBackRightWheelAnimController->Play();
    }

    if (m_pxFrontLeftWheelAnimController->IsPaused()) {

        m_pxFrontLeftWheelAnimController->Play();
    }

    if (m_pxFrontRightWheelAnimController->IsPaused()) {

        m_pxFrontRightWheelAnimController->Play();
    }
}


// match: 0x017D19C0
void Sniper2_Truck_AnimationHandler::SetWheelAnimDuration(float fDuration)
{
    m_pxBackLeftWheelAnimController->SetDuration(fDuration);
    m_pxBackLeftWheelAnimController->SetReversed(false);

    m_pxBackRightWheelAnimController->SetDuration(fDuration);
    m_pxBackRightWheelAnimController->SetReversed(true);

    m_pxFrontLeftWheelAnimController->SetDuration(fDuration);
    m_pxFrontLeftWheelAnimController->SetReversed(false);

    m_pxFrontRightWheelAnimController->SetDuration(fDuration);
    m_pxFrontRightWheelAnimController->SetReversed(true);
}




// match: 0x017D1AB0
void Sniper2_Truck_AnimationHandler::UpdateWheelTurnAnims()
{
    if (m_pxFrontWheelsTurnAnimController == NULL) {

        ASURA_ASSERTF(false, " Sniper2_Truck_AnimationHandler::UpdateWheelTurnAnims - Anim Controllers are invalid");
        return;
    }

    Sniper2_ClientVehicle_Truck &xOurTruck = static_cast<Sniper2_ClientVehicle_Truck &>(GetOwnerVehicle());

    StopTurnAnims();

    Asura_AnimationAttachment_Animation *pxLeftWheel = xOurTruck.GetWheelAnimationAttachment(0xE9D961A8);
    Asura_AnimationAttachment_Animation *pxRightWheel = xOurTruck.GetWheelAnimationAttachment(0x51A9349B);

    if (pxLeftWheel != NULL && pxRightWheel != NULL) {

        Asura_Vector_3 xLeftWheelPos(Asura_Maths::ZeroVector3);
        Asura_Vector_3 xRightWheelPos(Asura_Maths::ZeroVector3);

        Asura_Matrix_3x3 xLeftWheelOri;
        Asura_Matrix_3x3 xRightWheelOri;

        if (pxLeftWheel->GetWorldRelativePosition(&xLeftWheelPos, &xLeftWheelOri) && pxRightWheel->GetWorldRelativePosition(&xRightWheelPos, &xRightWheelOri)) {

            Asura_Matrix_3x3 xOurOri(xOurTruck.GetCurrentOrientation());

            Asura_Vector_3 xWheelFwd = xLeftWheelOri.GetColumn0();
            xWheelFwd.Normalise();

            Asura_Vector_3 xTruckFwd = xOurOri.GetColumn2();
            xTruckFwd.Normalise();

            Asura_Vector_3 xTargetDirection(xOurTruck.GetVelocityVector());
            xTargetDirection.Normalise();

            float fTime = m_pxFrontWheelsTurnAnimController->GetParametricTimer();

            const float fVelocity = GetOwnerVehicle().GetVelocity();

            if (Asura_Maths::ApproximatelyEquals(fVelocity, 0.0f, 0.001f)) {

                if (fTime > 0.5f) {

                    if (0.5f > fTime - dbg_fTimeStep) {

                        fTime = 0.5f;
                    }
                    else {

                        fTime -= dbg_fTimeStep;
                    }
                }
                else if (0.5f > fTime) {

                    if (fTime + dbg_fTimeStep > 0.5f) {

                        fTime = 0.5f;
                    }
                    else {

                        fTime += dbg_fTimeStep;
                    }
                }
            }
            else {

                float fDot = xWheelFwd * xTruckFwd;

                fDot = Asura_Maths::ClampToRange<float>(fDot, -1.0f, 1.0f);

                float fAngle = Asura_Maths::ArcCosine(fDot);

                Asura_Vector_3 xOurPos(xLeftWheelPos);
                Asura_Vector_3 xLeft = xLeftWheelOri.GetColumn2();

                float fDistOrigToPlane = 0.0f;
                float fDistToPlane = 0.0f;

                xLeft.Normalise();

                fDistOrigToPlane = xLeft * xOurPos;

                fDistToPlane = fDistOrigToPlane - xLeft * (xOurPos + xTargetDirection);


                if (fDistToPlane > 0.0f) {

                    fAngle = -fAngle;
                }

                float fMoveAngle = xOurTruck.GetMovementAngle();

                fMoveAngle -= fAngle;

                float fTimeStep = Asura_Timers::GetGameTimeSlice();

                fTimeStep = Asura_Maths::Min<float>(fTimeStep, Asura_Maths::Abs(fMoveAngle));

                if (fMoveAngle > 0.0f) {

                    fTime -= fTimeStep;
                }
                else {

                    fTime += fTimeStep;
                }

                fTime = Asura_Maths::ClampToRange<float>(fTime, 0.0f, 1.0f);
            }

            m_pxFrontWheelsTurnAnimController->SetParametricTimer(fTime, true);
        }
    }
}


// match: 0x017D2500
void Sniper2_Truck_AnimationHandler::StopTurnAnims()
{
    if (m_pxFrontWheelsTurnAnimController != NULL) {

        if (m_pxFrontWheelsTurnAnimController->IsPlaying()) {

            m_pxFrontWheelsTurnAnimController->Stop();
        }
    }
}


// match: 0x017D2580
void Sniper2_Truck_AnimationHandler::Render() const
{
    Sniper2_Vehicle_AnimationHandler::Render();
}


// match: 0x017D25D0
void Sniper2_Truck_AnimationHandler::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {

    case SNIPER2_MSGID_DESTROY_VEHICLE_VIA_FUELCAP:
    case SNIPER2_MSGID_DESTROY_VEHICLE_VIA_EXPLOSIVE: {

        Asura_Blueprint *pxBlueprint = m_xOwnerVehicle.GetBlueprint();

        if (pxBlueprint != NULL) {

            unsigned int uMarkerHash = pxBlueprint->GetParameterAsHash(0x60294BB3, 0u);

            bool bUsePointOfImpact = false;
            Asura_Vector_3 xPointOfImpact;

            if (pxMessage->GetMsgID() == SNIPER2_MSGID_DESTROY_VEHICLE_VIA_FUELCAP) {

                const Sniper2_Message_Tank_FuelTankDestroy *pxData = static_cast<const Sniper2_Message_Tank_FuelTankDestroy *>(pxMessage->GetData());

                if (pxData != NULL) {

                    if (pxData->m_uFuelCapIndex == 0u) {

                        uMarkerHash = pxBlueprint->GetParameterAsHash(0xB9FB1D3F, 0u);
                    }
                    else {

                        uMarkerHash = pxBlueprint->GetParameterAsHash(0x85BEEBE4, 0u);
                    }
                }
            }
            else if (pxMessage->GetMsgID() == SNIPER2_MSGID_DESTROY_VEHICLE_VIA_EXPLOSIVE) {

                const Sniper2_Message_Tank_ExplosionDestroy *pxData = static_cast<const Sniper2_Message_Tank_ExplosionDestroy *>(pxMessage->GetData());

                if (pxData != NULL) {

                    xPointOfImpact = pxData->m_xPointOfImpact;
                    bUsePointOfImpact = true;
                }
            }

            unsigned int uPFXHash = pxBlueprint->GetParameterAsHash(0x57075708, 0u);
            unsigned int uDestroyedSkinHash = pxBlueprint->GetParameterAsHash(0x8C46C716, 0u);
            unsigned int uSoundEventHash = pxBlueprint->GetParameterAsHash(0x70FBFA1B, 0u);

            if ((uMarkerHash != 0u || bUsePointOfImpact) && uPFXHash != 0u && uDestroyedSkinHash != 0u) {


                Asura_Vector_3 xPos;
                Asura_Matrix_3x3 xOri;

                if (bUsePointOfImpact) {

                    xOri.Identity();
                    Asura_PFX_Effect::Create(xPointOfImpact, xOri, uPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);

                    if (uSoundEventHash != 0u) {

                        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEventHash);

                        if (pxEvent != NULL) {

                            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, &xPointOfImpact, 1.0f, m_uOwnerGuid, 1.0f);
                        }
                    }
                }
                else {

                    if (m_xOwnerVehicle.GetWorldSpaceMarkerPoint(uMarkerHash, &xPos, &xOri)) {

                        Asura_PFX_Effect::Create(xPos, xOri, uPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
                    }

                    if (uSoundEventHash != 0u) {

                        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEventHash);

                        if (pxEvent != NULL) {

                            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, &xPos, 1.0f, m_uOwnerGuid, 1.0f);
                        }
                    }
                }

                Asura_AnimationController_Group &xRootGroup = m_pxAnimation->GetRootControllerGroup();
                xRootGroup.DestroyAllChildControllers();

                m_pxIdleAnimController = NULL;
                m_pxBackLeftWheelAnimController = NULL;
                m_pxBackRightWheelAnimController = NULL;
                m_pxFrontLeftWheelAnimController = NULL;
                m_pxFrontRightWheelAnimController = NULL;
                m_pxFrontWheelsTurnAnimController = NULL;
                m_pxLeftDoorTurnAnimController = NULL;
                m_pxRightDoorTurnAnimController = NULL;
                m_pxMoveAnimController = NULL;

                m_pxAnimation->SetSkin(uDestroyedSkinHash, 0u);

                m_bIsDestroyed = 1.0f;

                unsigned int uPostDestroyedPFXHash = pxBlueprint->GetParameterAsHash(0xE1E66129, 0u);
                unsigned int uPostDestroyedPFXMarkerPoint = pxBlueprint->GetParameterAsHash(0x8555E89F, 0u);

                if (uPostDestroyedPFXHash != 0u && uPostDestroyedPFXMarkerPoint != 0u) {

                    if (m_xOwnerVehicle.GetWorldSpaceMarkerPoint(uPostDestroyedPFXMarkerPoint, &xPos, &xOri)) {

                        Asura_PFX_Effect::Create(xPos, xOri, uPostDestroyedPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
                    }
                }
            }
        }

        return;
    }

    case SNIPER2_MSGID_OPENDOOR: {
        const Sniper2_Message_Vehicle_OpenDoor *pxMsgData = static_cast<const Sniper2_Message_Vehicle_OpenDoor *>(pxMessage->GetData());

        if (pxMsgData != NULL) {

            if (pxMsgData->m_bDoorIsLeft) {

                Sniper2_ClientVehicle_Truck &xOurTruck = static_cast<Sniper2_ClientVehicle_Truck &>(GetOwnerVehicle());
                xOurTruck.StopTruckSounds();
            }

            PlayDoorAnim(pxMsgData->m_uAnimHashID, pxMsgData->m_bDoorIsLeft);
        }
        break;
    }

    default:

        Sniper2_Vehicle_AnimationHandler::HandleMessage(pxMessage);
        break;
    }
}


// match: 0x017D2C20
void Sniper2_Truck_AnimationHandler::DestroyBoneDataModifiers()
{
    delete m_pxFrontLeftWheelModifier;
    delete m_pxFrontRightWheelModifier;
    delete m_pxBackLeftWheelModifier;
    delete m_pxBackRightWheelModifier;

    m_pxFrontLeftWheelModifier = NULL;
    m_pxFrontRightWheelModifier = NULL;
    m_pxBackLeftWheelModifier = NULL;
    m_pxBackRightWheelModifier = NULL;
}


// match: 0x017D2E30
void Sniper2_Truck_AnimationHandler::PlayDoorAnim(unsigned int uAnimHashID, bool bDoorIsLeft)
{
    Sniper2_ClientVehicle_Truck &xOurTruck = static_cast<Sniper2_ClientVehicle_Truck &>(GetOwnerVehicle());

    if (bDoorIsLeft) {

        Asura_AnimationAttachment_Animation *pxLeftDoor = xOurTruck.GetLeftDoorAnimationAttachment();

        if (pxLeftDoor != NULL) {

            Asura_AnimationBlend *pxLeftAnimBlend = new Asura_AnimationBlend(1.0f);
            m_pxLeftDoorTurnAnimController = pxLeftDoor->GetAttachedAnimation()->CreateControllerAnimation(0x80005, 0u, uAnimHashID, pxLeftAnimBlend, NULL);
            m_pxLeftDoorTurnAnimController->Play();
        }
    }
    else {

        Asura_AnimationAttachment_Animation *pxRightDoor = xOurTruck.GetRightDoorAnimationAttachment();

        if (pxRightDoor != NULL) {

            Asura_AnimationBlend *pxRightAnimBlend = new Asura_AnimationBlend(1.0f);
            m_pxRightDoorTurnAnimController = pxRightDoor->GetAttachedAnimation()->CreateControllerAnimation(0x80005, 0u, uAnimHashID, pxRightAnimBlend, NULL);
            m_pxRightDoorTurnAnimController->Play();
        }
    }
}



// match: 0x017D3040
void Sniper2_Truck_AnimationHandler::RenderDebugInfo()
{
    Sniper2_Vehicle_AnimationHandler::RenderDebugInfo();
}
