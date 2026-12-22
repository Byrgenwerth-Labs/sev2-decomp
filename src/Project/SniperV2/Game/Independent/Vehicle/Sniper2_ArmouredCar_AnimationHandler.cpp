#include "Vehicle/Sniper2_ArmouredCar_AnimationHandler.h"

#include "Entity/PhysicalObject/Vehicle/ArmouredCar/Sniper2_ClientVehicle_ArmouredCar.h"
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
#include "Debugging/Asura_Assert.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Collections/Asura_Pair.h"

#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"

// data: 0x01A3AAB8
static float dbg_fSpeedModifier = 0.5f;
// data: 0x01A3AABC
static float dbg_fTimeStep = 0.025f;










































// match: 0x017BF970
Sniper2_ArmouredCar_AnimationHandler::Sniper2_ArmouredCar_AnimationHandler(Sniper2_ClientEntity_Vehicle &xOwner)
    : Sniper2_Vehicle_AnimationHandler(xOwner), m_pxIdleAnimController(NULL), m_pxBackLeftWheelAnimController(NULL), m_pxBackRightWheelAnimController(NULL), m_pxFrontLeftWheelAnimController(NULL), m_pxFrontRightWheelAnimController(NULL), m_pxFrontWheelsTurnAnimController(NULL), m_pxFrontLeftWheelModifier(NULL), m_pxFrontRightWheelModifier(NULL), m_pxBackLeftWheelModifier(NULL), m_pxBackRightWheelModifier(NULL), m_pxTurretAnimController(NULL), m_pxTurretElevationAnimController(NULL), m_pxSecTurretElevationAnimController(NULL), m_pxMoveAnimController(NULL), m_eCurrentDirectionState(TURRET_DIRECTION_NONE), m_eTargetDirectionState(TURRET_DIRECTION_NONE), m_eLastDirectionState(TURRET_DIRECTION_NONE), m_fWheelsAnimDuration(1.0f), m_fMaxVelocity(8.0f), m_fTurretSpeed(0.0f), m_fMinGunElevation(0.0f), m_fMainGunCentreOffset(0.0f), m_fMainGunHalfFireCone(0.0f), m_fSecGunCentreOffset(0.0f), m_fSecGunHalfFireCone(0.0f), m_fTargetTime(0.0f), m_fCurrentTime(0.0f), m_fSecondaryTargetTime(0.0f), m_fAimTime(0.0f), m_uExhaustLeftMarkerPoint(0), m_uExhaustRightMarkerPoint(0), m_uExhaustLeftPFXHandle(0), m_uExhaustRightPFXHandle(0), m_bPlaying(false), m_uLeftFrontWheelPFXMarkerPoint(0), m_uLeftFrontWheelPFXHandle(0), m_uLeftBackWheelPFXMarkerPoint(0), m_uLeftBackWheelPFXHandle(0), m_uRightFrontWheelPFXMarkerPoint(0), m_uRightFrontWheelPFXHandle(0), m_uRightBackWheelPFXMarkerPoint(0), m_uRightBackWheelPFXHandle(0), m_bIsDestroyed(false)
{

}


// match: 0x017BFD10
Sniper2_ArmouredCar_AnimationHandler::~Sniper2_ArmouredCar_AnimationHandler()
{
    if (m_uExhaustLeftPFXHandle != 0)
    {
        Asura_PFX_System::DestroyEffect(m_uExhaustLeftPFXHandle);
    }

    if (m_uExhaustRightPFXHandle != 0)
    {
        Asura_PFX_System::DestroyEffect(m_uExhaustRightPFXHandle);
    }

    if (m_uLeftFrontWheelPFXHandle != 0)
    {
        Asura_PFX_System::DestroyEffect(m_uLeftFrontWheelPFXHandle);
    }

    if (m_uLeftBackWheelPFXHandle != 0)
    {
        Asura_PFX_System::DestroyEffect(m_uLeftBackWheelPFXHandle);
    }

    if (m_uRightFrontWheelPFXHandle != 0)
    {
        Asura_PFX_System::DestroyEffect(m_uRightFrontWheelPFXHandle);
    }

    if (m_uRightBackWheelPFXHandle != 0)
    {
        Asura_PFX_System::DestroyEffect(m_uRightBackWheelPFXHandle);
    }
}


// match: 0x017BFEB0
void Sniper2_ArmouredCar_AnimationHandler::Initialise()
{
    Sniper2_Vehicle_AnimationHandler::Initialise();

    Sniper2_ClientVehicle_ArmouredCar &xCar = static_cast<Sniper2_ClientVehicle_ArmouredCar &>(m_xOwnerVehicle);

    if (xCar.IsVehicleDestroyed())
    {
        Asura_Blueprint *pxBlueprint = m_xOwnerVehicle.GetBlueprint();

        if (pxBlueprint != NULL)
        {
            unsigned int uDestroyedSkinHash = pxBlueprint->GetParameterAsHash(0x8C46C716, 0);

            Asura_AnimationController_Group &xRootGroup = m_pxAnimation->GetRootControllerGroup();
            xRootGroup.DestroyAllChildControllers();

            m_pxIdleAnimController = NULL;
            m_pxBackLeftWheelAnimController = NULL;
            m_pxBackRightWheelAnimController = NULL;
            m_pxFrontLeftWheelAnimController = NULL;
            m_pxFrontRightWheelAnimController = NULL;
            m_pxFrontWheelsTurnAnimController = NULL;
            m_pxFrontLeftWheelModifier = NULL;
            m_pxFrontRightWheelModifier = NULL;
            m_pxBackLeftWheelModifier = NULL;
            m_pxBackRightWheelModifier = NULL;
            m_pxTurretAnimController = NULL;
            m_pxTurretElevationAnimController = NULL;
            m_pxSecTurretElevationAnimController = NULL;
            m_pxMoveAnimController = NULL;

            m_pxAnimation->SetSkin(uDestroyedSkinHash, 0);

            m_bIsDestroyed = true;

            unsigned int uPostDestroyedPFXHash = pxBlueprint->GetParameterAsHash(0xE1E66129, 0);
            unsigned int uPostDestroyedPFXMarkerPoint = pxBlueprint->GetParameterAsHash(0x8555E89F, 0);

            if (uPostDestroyedPFXHash != 0 && uPostDestroyedPFXMarkerPoint != 0)
            {

                Asura_Vector_3 xPos;
                Asura_Matrix_3x3 xOri;

                if (m_xOwnerVehicle.GetWorldSpaceMarkerPoint(uPostDestroyedPFXMarkerPoint, &xPos, &xOri))
                {
                    Asura_PFX_Effect::Create(xPos, xOri, uPostDestroyedPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
                }
            }
        }
    }

}


// match: 0x017C0160
void Sniper2_ArmouredCar_AnimationHandler::Shutdown()
{
    if (m_pxAnimation != NULL)
    {
        Asura_AnimationController_Group &xRootGroup = m_pxAnimation->GetRootControllerGroup();
        xRootGroup.DestroyAllChildControllers();

        m_pxIdleAnimController = NULL;
        m_pxBackLeftWheelAnimController = NULL;
        m_pxBackRightWheelAnimController = NULL;
        m_pxFrontLeftWheelAnimController = NULL;
        m_pxFrontRightWheelAnimController = NULL;
        m_pxFrontWheelsTurnAnimController = NULL;
        m_pxTurretAnimController = NULL;
        m_pxTurretElevationAnimController = NULL;
        m_pxSecTurretElevationAnimController = NULL;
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
    Asura_PFX_System::DestroyEffect(m_uExhaustRightPFXHandle);

    Asura_PFX_System::DestroyEffect(m_uLeftFrontWheelPFXHandle);
    Asura_PFX_System::DestroyEffect(m_uLeftBackWheelPFXHandle);
    Asura_PFX_System::DestroyEffect(m_uRightFrontWheelPFXHandle);
    Asura_PFX_System::DestroyEffect(m_uRightBackWheelPFXHandle);

    Sniper2_Vehicle_AnimationHandler::Shutdown();
}

// match: 0x017C04A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_ArmouredCar_AnimationHandler::UpdateSkin()
{
    Sniper2_Vehicle_AnimationHandler::UpdateSkin();

    Sniper2_ClientVehicle_ArmouredCar &xOurCar = static_cast<Sniper2_ClientVehicle_ArmouredCar &>(GetOwnerVehicle());

    Asura_AnimationAttachment_Animation *pxBackLeftWheel = xOurCar.GetAnimationAttachment(0x8EEE4832);
    Asura_AnimationAttachment_Animation *pxBackRightWheel = xOurCar.GetAnimationAttachment(0x4F311F51);
    Asura_AnimationAttachment_Animation *pxFrontLeftWheel = xOurCar.GetAnimationAttachment(0xE9D961A8);
    Asura_AnimationAttachment_Animation *pxFrontRightWheel = xOurCar.GetAnimationAttachment(0x51A9349B);

    Asura_Blueprint *pxOurBlueprint = xOurCar.GetBlueprint();

    if (pxOurBlueprint == NULL)
    {
        return;
    }

    unsigned int uIdleAnimHash = 0;
    unsigned int uWheelMoveAnimHash = 0;
    unsigned int uWheelTurnAnimHash = 0;

    uIdleAnimHash = pxOurBlueprint->GetParameterAsHash(0x352F7E5, 0);

    if (uIdleAnimHash != 0)
    {
        Asura_AnimationBlend *pxIdleAnimBlend = new Asura_AnimationBlend(1.0f);
        m_pxIdleAnimController = GetAnimation()->CreateControllerAnimation(0x90005, 2, uIdleAnimHash, pxIdleAnimBlend, NULL);
    }


    uWheelMoveAnimHash = pxOurBlueprint->GetParameterAsHash(0xA4F2DDBD, 0);

    if (uWheelMoveAnimHash != 0)
    {
        if (pxBackLeftWheel != NULL && pxBackLeftWheel->GetAttachedAnimation())
        {
            Asura_AnimationBlend *pxBackLeftAnimBlend = new Asura_AnimationBlend(1.0f);
            m_pxBackLeftWheelAnimController = pxBackLeftWheel->GetAttachedAnimation()->CreateControllerAnimation(0x90005, 0, uWheelMoveAnimHash, pxBackLeftAnimBlend, NULL);
            m_fWheelsAnimDuration = m_pxBackLeftWheelAnimController->GetDuration();
        }

        if (pxBackRightWheel != NULL && pxBackRightWheel->GetAttachedAnimation())
        {
            Asura_AnimationBlend *pxBackRightAnimBlend = new Asura_AnimationBlend(1.0f);
            m_pxBackRightWheelAnimController = pxBackRightWheel->GetAttachedAnimation()->CreateControllerAnimation(0x90005, 0, uWheelMoveAnimHash, pxBackRightAnimBlend, NULL);
            m_fWheelsAnimDuration = m_pxBackRightWheelAnimController->GetDuration();
        }

        if (pxFrontLeftWheel != NULL && pxFrontLeftWheel->GetAttachedAnimation())
        {
            Asura_AnimationBlend *pxFrontLeftAnimBlend = new Asura_AnimationBlend(1.0f);
            m_pxFrontLeftWheelAnimController = pxFrontLeftWheel->GetAttachedAnimation()->CreateControllerAnimation(0x90005, 0, uWheelMoveAnimHash, pxFrontLeftAnimBlend, NULL);
            m_fWheelsAnimDuration = m_pxFrontLeftWheelAnimController->GetDuration();
        }

        if (pxFrontRightWheel != NULL && pxFrontRightWheel->GetAttachedAnimation())
        {
            Asura_AnimationBlend *pxFrontRightAnimBlend = new Asura_AnimationBlend(1.0f);
            m_pxFrontRightWheelAnimController = pxFrontRightWheel->GetAttachedAnimation()->CreateControllerAnimation(0x90005, 0, uWheelMoveAnimHash, pxFrontRightAnimBlend, NULL);
            m_fWheelsAnimDuration = m_pxFrontRightWheelAnimController->GetDuration();
        }
    }

    uWheelTurnAnimHash = pxOurBlueprint->GetParameterAsHash(0xB32BEC69, 0);

    if (uWheelTurnAnimHash != 0)
    {
        Asura_AnimationBlend *pxFrontLeftAnimBlend = new Asura_AnimationBlend(1.0f);

        m_pxFrontWheelsTurnAnimController = GetAnimation()->CreateControllerAnimation(0x80005, 0, uWheelTurnAnimHash, pxFrontLeftAnimBlend, NULL);
        m_pxFrontWheelsTurnAnimController->Stop();
        m_pxFrontWheelsTurnAnimController->SetParametricTimer(0.5f, true);
    }

    Asura_Animation *pxAnimation = GetAnimation();
    if (pxAnimation != NULL)
    {

        const float fExtension = pxOurBlueprint->GetParameterAsFloat(0xCB41430E, 0.5f);

        const float fCompression = pxOurBlueprint->GetParameterAsFloat(0x64B00875, 0.5f);

        const float fResultOffset = pxOurBlueprint->GetParameterAsFloat(0xF62FDEA3, 0.0f);



        Asura_Value xBoneValue;

        if (pxOurBlueprint->GetParameterValueByHashID(0x492C715B, xBoneValue) && xBoneValue.GetIntValue() >= 0)
        {
            m_pxFrontLeftWheelModifier = new Sniper2_Vehicle_BoneDataModifier_Tracks(GetOwnerVehicle(), pxAnimation);
            m_pxFrontLeftWheelModifier->AddSingleWheel(xBoneValue.GetIntValue());
            m_pxFrontLeftWheelModifier->SetExtensionLimit(fExtension);
            m_pxFrontLeftWheelModifier->SetCompressionLimit(fCompression);
            m_pxFrontLeftWheelModifier->SetResultOffset(fResultOffset);
        }


        if (pxOurBlueprint->GetParameterValueByHashID(0xDCB81B48, xBoneValue) && xBoneValue.GetIntValue() >= 0)
        {
            m_pxFrontRightWheelModifier = new Sniper2_Vehicle_BoneDataModifier_Tracks(GetOwnerVehicle(), pxAnimation);
            m_pxFrontRightWheelModifier->AddSingleWheel(xBoneValue.GetIntValue());
            m_pxFrontRightWheelModifier->SetExtensionLimit(fExtension);
            m_pxFrontRightWheelModifier->SetCompressionLimit(fCompression);
            m_pxFrontRightWheelModifier->SetResultOffset(fResultOffset);
        }


        if (pxOurBlueprint->GetParameterValueByHashID(0x4FF0F61F, xBoneValue) && xBoneValue.GetIntValue() >= 0)
        {
            m_pxBackLeftWheelModifier = new Sniper2_Vehicle_BoneDataModifier_Tracks(GetOwnerVehicle(), pxAnimation);
            m_pxBackLeftWheelModifier->AddSingleWheel(xBoneValue.GetIntValue());
            m_pxBackLeftWheelModifier->SetExtensionLimit(fExtension);
            m_pxBackLeftWheelModifier->SetCompressionLimit(fCompression);
            m_pxBackLeftWheelModifier->SetResultOffset(fResultOffset);
        }


        if (pxOurBlueprint->GetParameterValueByHashID(0xAE842F04, xBoneValue) && xBoneValue.GetIntValue() >= 0)
        {
            m_pxBackRightWheelModifier = new Sniper2_Vehicle_BoneDataModifier_Tracks(GetOwnerVehicle(), pxAnimation);
            m_pxBackRightWheelModifier->AddSingleWheel(xBoneValue.GetIntValue());
            m_pxBackRightWheelModifier->SetExtensionLimit(fExtension);
            m_pxBackRightWheelModifier->SetCompressionLimit(fCompression);
            m_pxBackRightWheelModifier->SetResultOffset(fResultOffset);
        }
    }




    unsigned int uMoveAnimHash = pxOurBlueprint->GetParameterAsHash(0x3CF47A0E, 0);

    if (uMoveAnimHash != 0)
    {
        Asura_AnimationBlend *pxAnimBlend = new Asura_AnimationBlend(1.0f);
        m_pxMoveAnimController = GetAnimation()->CreateControllerAnimation(0x90005, 1, uMoveAnimHash, pxAnimBlend, NULL);
        m_pxMoveAnimController->Pause();
    }

    unsigned int uTurretTurnAnimHash = 0;
    unsigned int uTurretElevationAnimHash = 0;
    unsigned int uSecTurretElevationAnimHash = 0;




    uTurretTurnAnimHash = pxOurBlueprint->GetParameterAsHash(0xAD563CFE, 0);
    uTurretElevationAnimHash = pxOurBlueprint->GetParameterAsHash(0x994D0EFE, 0);
    uSecTurretElevationAnimHash = pxOurBlueprint->GetParameterAsHash(0xE33AE84, 0);

    m_fTurretSpeed = pxOurBlueprint->GetParameterAsFloat(0xFE6FE2FA, 0.0f);
    m_fMinGunElevation = pxOurBlueprint->GetParameterAsFloat(0xE6030D3B, 0.0f);

    m_fMainGunCentreOffset = Asura_Maths::DegToRad(pxOurBlueprint->GetParameterAsFloat(0xFDA6F8E0, 0.0f));
    m_fMainGunHalfFireCone = Asura_Maths::DegToRad(pxOurBlueprint->GetParameterAsFloat(0xC6554E3E, 0.0f));
    m_fSecGunCentreOffset = Asura_Maths::DegToRad(pxOurBlueprint->GetParameterAsFloat(0xDB8255EB, 0.0f));
    m_fSecGunHalfFireCone = Asura_Maths::DegToRad(pxOurBlueprint->GetParameterAsFloat(0xA430AB49, 0.0f));






    Asura_AnimationBlend *pxTurnAnimBlend = new Asura_AnimationBlend(1.0f);
    Asura_AnimationBlend *pxElevateAnimBlend = new Asura_AnimationBlend(1.0f);
    Asura_AnimationBlend *pxSecElevateAnimBlend = new Asura_AnimationBlend(1.0f);

    m_pxTurretAnimController = GetAnimation()->CreateControllerAnimation(0x80005, 0, uTurretTurnAnimHash, pxTurnAnimBlend, NULL);

    m_pxTurretElevationAnimController = GetAnimation()->CreateControllerAnimation(0x80005, 0, uTurretElevationAnimHash, pxElevateAnimBlend, NULL);
    m_pxTurretElevationAnimController->Stop();
    m_pxTurretElevationAnimController->SetParametricTimer(0.5f, true);

    m_pxSecTurretElevationAnimController = GetAnimation()->CreateControllerAnimation(0x80005, 0, uSecTurretElevationAnimHash, pxSecElevateAnimBlend, NULL);
    m_pxSecTurretElevationAnimController->Stop();
    m_pxSecTurretElevationAnimController->SetParametricTimer(0.5f, true);

    m_fMaxVelocity = 3.5f;




    m_uExhaustLeftMarkerPoint = pxOurBlueprint->GetParameterAsHash(0x408F4D85, 0);
    unsigned int uExhuastLeftPFXHash = pxOurBlueprint->GetParameterAsHash(0xCA63A771, 0);

    if (m_uExhaustLeftMarkerPoint != 0 && uExhuastLeftPFXHash != 0)
    {
        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;

        if (xOurCar.GetWorldSpaceMarkerPoint(m_uExhaustLeftMarkerPoint, &xPos, &xOri))
        {

            m_uExhaustLeftPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uExhuastLeftPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
        }
    }


    m_uExhaustRightMarkerPoint = pxOurBlueprint->GetParameterAsHash(0xCFBE3EC6, 0);
    unsigned int uExhuastRightPFXHash = pxOurBlueprint->GetParameterAsHash(0xC5FEF4D0, 0);

    if (m_uExhaustRightMarkerPoint != 0 && uExhuastRightPFXHash != 0)
    {
        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;

        if (xOurCar.GetWorldSpaceMarkerPoint(m_uExhaustRightMarkerPoint, &xPos, &xOri))
        {
            m_uExhaustRightPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uExhuastRightPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
        }
    }


    Asura_Value xValue;


    if (pxOurBlueprint->GetParameterValueByHashID(0xE9D961A8, xValue))
    {
        unsigned int uLeftFrontWheelasBPHash = xValue.GetHashIDValue();

        if (uLeftFrontWheelasBPHash != 0)
        {
            Asura_Blueprint *pxLeftFrontWheelBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uLeftFrontWheelasBPHash);

            if (pxLeftFrontWheelBlueprint != NULL)
            {
                unsigned int uAtatchPFXHash = pxLeftFrontWheelBlueprint->GetParameterAsHash(0xA62FA13F, 0);
                m_uLeftFrontWheelPFXMarkerPoint = pxLeftFrontWheelBlueprint->GetParameterAsHash(0xE875596, 0);

                if (m_uLeftFrontWheelPFXMarkerPoint != 0 && uAtatchPFXHash != 0)
                {
                    Asura_Vector_3 xPos;
                    Asura_Matrix_3x3 xOri;

                    if (xOurCar.GetWorldSpaceMarkerPoint(m_uLeftFrontWheelPFXMarkerPoint, &xPos, &xOri))
                    {
                        m_uLeftFrontWheelPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uAtatchPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
                    }
                }
            }
        }
    }


    if (pxOurBlueprint->GetParameterValueByHashID(0x8EEE4832, xValue))
    {
        unsigned int uLeftBackWheelasBPHash = xValue.GetHashIDValue();

        if (uLeftBackWheelasBPHash != 0)
        {
            Asura_Blueprint *pxLeftBackWheelBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uLeftBackWheelasBPHash);

            if (pxLeftBackWheelBlueprint != NULL)
            {
                unsigned int uAtatchPFXHash = pxLeftBackWheelBlueprint->GetParameterAsHash(0xA62FA13F, 0);
                m_uLeftBackWheelPFXMarkerPoint = pxLeftBackWheelBlueprint->GetParameterAsHash(0xE875596, 0);

                if (m_uLeftBackWheelPFXMarkerPoint != 0 && uAtatchPFXHash != 0)
                {
                    Asura_Vector_3 xPos;
                    Asura_Matrix_3x3 xOri;

                    if (xOurCar.GetWorldSpaceMarkerPoint(m_uLeftBackWheelPFXMarkerPoint, &xPos, &xOri))
                    {
                        m_uLeftBackWheelPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uAtatchPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
                    }
                }
            }
        }
    }


    if (pxOurBlueprint->GetParameterValueByHashID(0x51A9349B, xValue))
    {
        unsigned int uRightFrontWheelasBPHash = xValue.GetHashIDValue();

        if (uRightFrontWheelasBPHash != 0)
        {
            Asura_Blueprint *pxRightFrontWheelBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uRightFrontWheelasBPHash);

            if (pxRightFrontWheelBlueprint != NULL)
            {
                unsigned int uAtatchPFXHash = pxRightFrontWheelBlueprint->GetParameterAsHash(0xA62FA13F, 0);
                m_uRightFrontWheelPFXMarkerPoint = pxRightFrontWheelBlueprint->GetParameterAsHash(0xE875596, 0);

                if (m_uRightFrontWheelPFXMarkerPoint != 0 && uAtatchPFXHash != 0)
                {
                    Asura_Vector_3 xPos;
                    Asura_Matrix_3x3 xOri;

                    if (xOurCar.GetWorldSpaceMarkerPoint(m_uRightFrontWheelPFXMarkerPoint, &xPos, &xOri))
                    {
                        m_uRightFrontWheelPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uAtatchPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
                    }
                }
            }
        }
    }



    if (pxOurBlueprint->GetParameterValueByHashID(0x4F311F51, xValue))
    {
        unsigned int uRightBackWheelasBPHash = xValue.GetHashIDValue();

        if (uRightBackWheelasBPHash != 0)
        {
            Asura_Blueprint *pxRightBackWheelBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uRightBackWheelasBPHash);

            if (pxRightBackWheelBlueprint != NULL)
            {
                unsigned int uAtatchPFXHash = pxRightBackWheelBlueprint->GetParameterAsHash(0xA62FA13F, 0);
                m_uRightBackWheelPFXMarkerPoint = pxRightBackWheelBlueprint->GetParameterAsHash(0xE875596, 0);

                if (m_uRightBackWheelPFXMarkerPoint != 0 && uAtatchPFXHash != 0)
                {
                    Asura_Vector_3 xPos;
                    Asura_Matrix_3x3 xOri;

                    if (xOurCar.GetWorldSpaceMarkerPoint(m_uRightBackWheelPFXMarkerPoint, &xPos, &xOri))
                    {
                        m_uRightBackWheelPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uAtatchPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
                    }
                }
            }
        }
    }
}


// match: 0x017C1FA0
void Sniper2_ArmouredCar_AnimationHandler::Reset()
{
    Sniper2_Vehicle_AnimationHandler::Reset();
}


// match: 0x017C1FF0
void Sniper2_ArmouredCar_AnimationHandler::Update()
{
    Sniper2_Vehicle_AnimationHandler::Update();

    if (!m_bIsDestroyed)
    {
        UpdateWheelMoveAnims();

        UpdateWheelTurnAnims();

        UpdateTurretTurnAnims();

        UpdateTurretGunElevationAnims();

        UpdateMoveAnim();
        Sniper2_ClientVehicle_ArmouredCar &xOurCar = static_cast<Sniper2_ClientVehicle_ArmouredCar &>(GetOwnerVehicle());

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;

        if (xOurCar.GetAnimation() != NULL)
        {
            if (xOurCar.GetAnimation()->GetCachedMarkerLocationFromHash(m_uExhaustLeftMarkerPoint, &xPos, &xOri, true, -1))
            {
                Asura_PFX_System::SetEffectPosition(m_uExhaustLeftPFXHandle, xPos, xOri, false);
            }

            if (xOurCar.GetAnimation()->GetCachedMarkerLocationFromHash(m_uExhaustRightMarkerPoint, &xPos, &xOri, true, -1))
            {
                Asura_PFX_System::SetEffectPosition(m_uExhaustRightPFXHandle, xPos, xOri, false);
            }

            if (xOurCar.GetAnimation()->GetCachedMarkerLocationFromHash(m_uLeftFrontWheelPFXMarkerPoint, &xPos, &xOri, true, -1))
            {
                Asura_PFX_System::SetEffectPosition(m_uLeftFrontWheelPFXHandle, xPos, xOri, false);
            }

            if (xOurCar.GetAnimation()->GetCachedMarkerLocationFromHash(m_uRightFrontWheelPFXMarkerPoint, &xPos, &xOri, true, -1))
            {
                Asura_PFX_System::SetEffectPosition(m_uRightFrontWheelPFXHandle, xPos, xOri, false);
            }

            if (xOurCar.GetAnimation()->GetCachedMarkerLocationFromHash(m_uLeftBackWheelPFXMarkerPoint, &xPos, &xOri, true, -1))
            {
                Asura_PFX_System::SetEffectPosition(m_uLeftBackWheelPFXHandle, xPos, xOri, false);
            }

            if (xOurCar.GetAnimation()->GetCachedMarkerLocationFromHash(m_uRightBackWheelPFXMarkerPoint, &xPos, &xOri, true, -1))
            {
                Asura_PFX_System::SetEffectPosition(m_uRightBackWheelPFXHandle, xPos, xOri, false);
            }

            const unsigned int uMovementMode = GetOwnerVehicle().GetMovementMode();

            if (uMovementMode == Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_IDLE)
            {
                Asura_PFX_System::StopEffect(m_uExhaustLeftPFXHandle, false);
                Asura_PFX_System::StopEffect(m_uExhaustRightPFXHandle, false);
                Asura_PFX_System::StopEffect(m_uLeftFrontWheelPFXHandle, false);
                Asura_PFX_System::StopEffect(m_uLeftBackWheelPFXHandle, false);
                Asura_PFX_System::StopEffect(m_uRightFrontWheelPFXHandle, false);
                Asura_PFX_System::StopEffect(m_uRightBackWheelPFXHandle, false);
                m_bPlaying = false;
            }
            else
            {
                if (!m_bPlaying)
                {
                    PlayExhaustStartupPFX();

                    Asura_PFX_System::StartEffect(m_uExhaustLeftPFXHandle);
                    Asura_PFX_System::StartEffect(m_uExhaustRightPFXHandle);
                    Asura_PFX_System::StartEffect(m_uLeftFrontWheelPFXHandle);
                    Asura_PFX_System::StartEffect(m_uLeftBackWheelPFXHandle);
                    Asura_PFX_System::StartEffect(m_uRightFrontWheelPFXHandle);
                    Asura_PFX_System::StartEffect(m_uRightBackWheelPFXHandle);
                    m_bPlaying = true;
                }
            }
        }
    }
    else
    {
        Asura_PFX_System::DestroyEffect(m_uExhaustLeftPFXHandle);
        Asura_PFX_System::DestroyEffect(m_uExhaustRightPFXHandle);
        Asura_PFX_System::DestroyEffect(m_uLeftFrontWheelPFXHandle);
        Asura_PFX_System::DestroyEffect(m_uLeftBackWheelPFXHandle);
        Asura_PFX_System::DestroyEffect(m_uRightFrontWheelPFXHandle);
        Asura_PFX_System::DestroyEffect(m_uRightBackWheelPFXHandle);
    }
}


// match: 0x017C2670
void Sniper2_ArmouredCar_AnimationHandler::PlayExhaustStartupPFX()
{
    Sniper2_ClientVehicle_ArmouredCar &xOurCar = static_cast<Sniper2_ClientVehicle_ArmouredCar &>(GetOwnerVehicle());

    Asura_Blueprint *pxOurBlueprint = xOurCar.GetBlueprint();

    if (pxOurBlueprint == NULL)
    {
        return;
    }


    unsigned int uExhuastLeftPFXHash = pxOurBlueprint->GetParameterAsHash(0xE97C8FAF, 0);
    unsigned int uExhuastRightPFXHash = pxOurBlueprint->GetParameterAsHash(0xE97C8FAF, 0);

    if (m_uExhaustLeftMarkerPoint != 0 && uExhuastLeftPFXHash != 0)
    {
        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;

        if (xOurCar.GetWorldSpaceMarkerPoint(m_uExhaustLeftMarkerPoint, &xPos, &xOri))
        {
            Asura_PFX_Effect::Create(xPos, xOri, uExhuastLeftPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
        }
    }

    if (m_uExhaustRightMarkerPoint != 0 && uExhuastRightPFXHash != 0)
    {
        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;

        if (xOurCar.GetWorldSpaceMarkerPoint(m_uExhaustRightMarkerPoint, &xPos, &xOri))
        {
            Asura_PFX_Effect::Create(xPos, xOri, uExhuastLeftPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
        }
    }
}


// match: 0x017C28A0
void Sniper2_ArmouredCar_AnimationHandler::UpdateMoveAnim()
{
    if (m_pxMoveAnimController != NULL)
    {
        const unsigned int uMovementMode = GetOwnerVehicle().GetMovementMode();

        if (uMovementMode == Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_IDLE)
        {
            if (m_pxMoveAnimController->IsPlaying())
            {
                m_pxMoveAnimController->Pause();
            }

        }

        else if (m_pxMoveAnimController->IsPaused())
        {
            m_pxMoveAnimController->Play();
        }
        else
        {
            Sniper2_ClientVehicle_ArmouredCar &xOurCar = static_cast<Sniper2_ClientVehicle_ArmouredCar &>(GetOwnerVehicle());

            float fVelocity = xOurCar.GetVelocity();
            float fMaxVelocity = 10.0f;
            float fWeight = fVelocity / fMaxVelocity;
            fWeight = Asura_Maths::ClampToRange<float>(fWeight, 0.0f, 1.0f);
            m_pxMoveAnimController->GetBlendToPreviousController()->SetWeight(fWeight);
        }
    }

}


// match: 0x017C2B30
void Sniper2_ArmouredCar_AnimationHandler::UpdateTurretTurnAnims()
{
    if (m_pxTurretAnimController == NULL)
    {
        ASURA_ASSERTF(false, "Sniper2_Tank_AnimationHandler::UpdateTurretTurnAnims - Turret anim controller is invalid");
        return;
    }

    Sniper2_ClientVehicle_ArmouredCar &xOurCar = static_cast<Sniper2_ClientVehicle_ArmouredCar &>(GetOwnerVehicle());


    m_fTargetTime = xOurCar.GetTimeToPlayTurretAnimUntil();


    if (xOurCar.GetTurretAnimDirectionIsLeft())
    {
        m_eTargetDirectionState = TURRET_DIRECTION_LEFT;
    }
    else
    {
        m_eTargetDirectionState = TURRET_DIRECTION_RIGHT;
    }

    if (m_pxTurretAnimController != NULL)
    {
        if (m_pxTurretAnimController->IsPlaying())
        {
            m_pxTurretAnimController->Stop();
        }
    }


    float fTimeToSet = 0.0f;


    m_fCurrentTime = m_pxTurretAnimController->GetParametricTimer();

    switch (m_eTargetDirectionState)
    {
        case TURRET_DIRECTION_LEFT:
        {
            switch (m_eCurrentDirectionState)
            {
                case TURRET_DIRECTION_LEFT:
                {

                    if (m_pxTurretAnimController->IsMirrored())
                    {
                        m_pxTurretAnimController->SetMirrored(false);
                    }


                    fTimeToSet = GetAnimationTime(m_fTargetTime);
                }
                break;
                case TURRET_DIRECTION_RIGHT:
                {


                    if (m_pxTurretAnimController->IsMirrored())
                    {
                        m_pxTurretAnimController->SetMirrored(true);
                    }


                    if (m_fCurrentTime <= 0.0f + m_fTurretSpeed || m_fCurrentTime >= 1.0f - m_fTurretSpeed)
                    {
                        m_eCurrentDirectionState = TURRET_DIRECTION_LEFT;
                    }


                    fTimeToSet = GetSecondaryAnimationTime();
                }
                break;
                case TURRET_DIRECTION_NONE:
                {


                    m_eCurrentDirectionState = m_eTargetDirectionState;


                    fTimeToSet = m_fCurrentTime;
                }
            }
        }
        break;
        case TURRET_DIRECTION_RIGHT:
        {

            switch (m_eCurrentDirectionState)
            {
                case TURRET_DIRECTION_RIGHT:
                {


                    if (!m_pxTurretAnimController->IsMirrored())
                    {
                        m_pxTurretAnimController->SetMirrored(true);
                    }


                    fTimeToSet = GetAnimationTime(m_fTargetTime);
                }
                break;
                case TURRET_DIRECTION_LEFT:
                {


                    if (m_pxTurretAnimController->IsMirrored())
                    {
                        m_pxTurretAnimController->SetMirrored(false);
                    }


                    if (m_fCurrentTime <= 0.0f + m_fTurretSpeed || m_fCurrentTime >= 1.0f - m_fTurretSpeed)
                    {
                        m_eCurrentDirectionState = TURRET_DIRECTION_RIGHT;
                    }


                    fTimeToSet = GetSecondaryAnimationTime();
                }
                break;
                case TURRET_DIRECTION_NONE:
                {


                    m_eCurrentDirectionState = m_eTargetDirectionState;


                    fTimeToSet = m_fCurrentTime;
                }
            }
        }
        break;
        default: // guess: no line entry; the $LN numbers in the relocation CRC need one label more than the cases give
            break;
    }




    m_fAimTime.SetTargetValue(fTimeToSet);
    m_fAimTime.UpdateTimer(Asura_Timers::GetGameTimeSlice());


    m_pxTurretAnimController->SetParametricTimer(m_fAimTime.GetCurrentValue(), true);
}


// match: 0x017C30B0
float Sniper2_ArmouredCar_AnimationHandler::GetAnimationTime(float fTargetTime)
{

    m_fCurrentTime = m_pxTurretAnimController->GetParametricTimer();


    if (fTargetTime > m_fCurrentTime)
    {

        if (fTargetTime > Asura_Timers::GetGameTimeScale() * m_fTurretSpeed + m_fCurrentTime)
        {

            fTargetTime = Asura_Timers::GetGameTimeScale() * m_fTurretSpeed + m_fCurrentTime;
        }

    }


    else if (fTargetTime < m_fCurrentTime - Asura_Timers::GetGameTimeScale() * m_fTurretSpeed)
    {

        fTargetTime = m_fCurrentTime - Asura_Timers::GetGameTimeScale() * m_fTurretSpeed;
    }



    fTargetTime = Asura_Maths::ClampToRange<float>(fTargetTime, 0.0f, 1.0f);

    return fTargetTime;
}


// match: 0x017C31F0
float Sniper2_ArmouredCar_AnimationHandler::GetSecondaryAnimationTime()
{
    float fTimeToSet = 0.0f;




    if (Asura_Timers::GetGameTimeScale() * m_fTargetTime + m_fCurrentTime >= 1.0f)
    {
        fTimeToSet = 1.0f;
    }







    return GetAnimationTime(fTimeToSet);
}


// match: 0x017C3290
void Sniper2_ArmouredCar_AnimationHandler::UpdateTurretGunElevationAnims()
{
    if (m_pxTurretElevationAnimController == NULL || m_pxSecTurretElevationAnimController == NULL)
    {
        ASURA_ASSERTF(false, " Sniper2_Tank_AnimationHandler::UpdateTurretGunElevationAnims - Turret Elevation Anim Controller is invalid");
        return;
    }

    Sniper2_ClientVehicle_ArmouredCar &xOurTank = static_cast<Sniper2_ClientVehicle_ArmouredCar &>(GetOwnerVehicle());

    if (m_pxTurretElevationAnimController != NULL)
    {
        if (m_pxTurretElevationAnimController->IsPlaying())
        {
            m_pxTurretElevationAnimController->Stop();
        }
    }

    if (m_pxSecTurretElevationAnimController != NULL)
    {
        if (m_pxSecTurretElevationAnimController->IsPlaying())
        {
            m_pxSecTurretElevationAnimController->Stop();
        }
    }

    Asura_Vector_3 xAimDir(xOurTank.GetTurretAimDirection());

    xAimDir.Normalise();


    xAimDir = xOurTank.GetCurrentOrientation().ApplyTranspose(xAimDir);

    const float fAimX = Asura_Maths::ArcSine(xAimDir.GetY());
    float fVertical = Asura_Maths::ClampToRange<float>((-fAimX - m_fMainGunCentreOffset) / (2.0f * m_fMainGunHalfFireCone) + 0.5f, 0.0f, 1.0f);
    float fSecVertical = Asura_Maths::ClampToRange<float>((-fAimX - m_fSecGunCentreOffset) / (2.0f * m_fSecGunHalfFireCone) + 0.5f, 0.0f, 1.0f);

    float fCurrentVertical = m_pxTurretElevationAnimController->GetParametricTimer();
    float fCurrentSecVertical = m_pxSecTurretElevationAnimController->GetParametricTimer();

    if (fVertical > fCurrentVertical)
    {
        fVertical = Asura_Maths::Min<float>(fVertical, fCurrentVertical + 0.001f);
    }
    else if (fVertical < fCurrentVertical)
    {
        fVertical = Asura_Maths::Max<float>(fVertical, fCurrentVertical - 0.001f);
    }

    if (fSecVertical > fCurrentSecVertical)
    {
        fSecVertical = Asura_Maths::Min<float>(fSecVertical, fCurrentSecVertical + 0.01f);
    }
    else if (fVertical < fCurrentVertical)
    {
        fSecVertical = Asura_Maths::Max<float>(fSecVertical, fCurrentSecVertical - 0.01f);
    }

    m_pxTurretElevationAnimController->SetParametricTimer(fVertical, true);
    m_pxSecTurretElevationAnimController->SetParametricTimer(fSecVertical, true);
}




// match: 0x017C38C0
void Sniper2_ArmouredCar_AnimationHandler::UpdateWheelMoveAnims()
{
    if (m_pxBackLeftWheelAnimController == NULL || m_pxBackRightWheelAnimController == NULL || m_pxFrontLeftWheelAnimController == NULL || m_pxFrontRightWheelAnimController == NULL)
    {
        ASURA_ASSERTF(false, "Sniper2_ArmouredCar_AnimationHandler::UpdateWheelMoveAnims - Wheel Anims Are Invalid");
        return;
    }

    if (GetOwnerVehicle().IsVehicleDestroyed())
    {
        return;
    }

    const float fVelocity = GetOwnerVehicle().GetVelocity();

    const unsigned int uMovementMode = GetOwnerVehicle().GetMovementMode();

    switch (uMovementMode)
    {
        case Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_MOVING:
        {
            float fDurationToUse = m_fWheelsAnimDuration;

            if (fVelocity != 0.0f)
            {
                float fModifier = 2.0f / (fVelocity / m_fMaxVelocity);
                fDurationToUse = m_fWheelsAnimDuration * fModifier;
            }

            if (fVelocity == 0.0f)
            {
                PauseWheelAnims();
            }
            else
            {
                PlayWheelAnims();
                SetWheelAnimDuration(fDurationToUse);
            }
        }
        break;
        default:
        {


            PauseWheelAnims();
        }
    }

}


// match: 0x017C3AD0
void Sniper2_ArmouredCar_AnimationHandler::PauseWheelAnims()
{
    m_pxBackLeftWheelAnimController->Pause();
    m_pxBackRightWheelAnimController->Pause();
    m_pxFrontLeftWheelAnimController->Pause();
    m_pxFrontRightWheelAnimController->Pause();
}


// match: 0x017C3B50
void Sniper2_ArmouredCar_AnimationHandler::PlayWheelAnims()
{
    if (m_pxBackLeftWheelAnimController->IsPaused())
    {
        m_pxBackLeftWheelAnimController->Play();
    }

    if (m_pxBackRightWheelAnimController->IsPaused())
    {
        m_pxBackRightWheelAnimController->Play();
    }

    if (m_pxFrontLeftWheelAnimController->IsPaused())
    {
        m_pxFrontLeftWheelAnimController->Play();
    }

    if (m_pxFrontRightWheelAnimController->IsPaused())
    {
        m_pxFrontRightWheelAnimController->Play();
    }
}


// match: 0x017C3C30
void Sniper2_ArmouredCar_AnimationHandler::SetWheelAnimDuration(float fDuration)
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




// match: 0x017C3D90
void Sniper2_ArmouredCar_AnimationHandler::UpdateWheelTurnAnims()
{
    if (m_pxFrontWheelsTurnAnimController == NULL)
    {
        ASURA_ASSERTF(false, " Sniper2_ArmouredCar_AnimationHandler::UpdateWheelTurnAnims - Anim Controllers are invalid");
        return;
    }

    Sniper2_ClientVehicle_ArmouredCar &xOurCar = static_cast<Sniper2_ClientVehicle_ArmouredCar &>(GetOwnerVehicle());

    StopTurnAnims();

    Asura_AnimationAttachment_Animation *pxLeftWheel = xOurCar.GetAnimationAttachment(0xE9D961A8);
    Asura_AnimationAttachment_Animation *pxRightWheel = xOurCar.GetAnimationAttachment(0x51A9349B);

    if (pxLeftWheel != NULL && pxRightWheel != NULL)
    {
        Asura_Vector_3 xLeftWheelPos(Asura_Maths::ZeroVector3);
        Asura_Vector_3 xRightWheelPos(Asura_Maths::ZeroVector3);

        Asura_Matrix_3x3 xLeftWheelOri;
        Asura_Matrix_3x3 xRightWheelOri;

        if (pxLeftWheel->GetWorldRelativePosition(&xLeftWheelPos, &xLeftWheelOri) && pxRightWheel->GetWorldRelativePosition(&xRightWheelPos, &xRightWheelOri))
        {
            Asura_Matrix_3x3 xOurOri(xOurCar.GetCurrentOrientation());

            Asura_Vector_3 xWheelFwd = xLeftWheelOri.GetColumn0();
            xWheelFwd.Normalise();

            Asura_Vector_3 xTruckFwd = xOurOri.GetColumn2();
            xTruckFwd.Normalise();

            Asura_Vector_3 xTargetDirection(xOurCar.GetVelocityVector());
            xTargetDirection.Normalise();

            float fTime = m_pxFrontWheelsTurnAnimController->GetParametricTimer();

            const float fVelocity = GetOwnerVehicle().GetVelocity();

            if (Asura_Maths::ApproximatelyEquals(fVelocity, 0.0f, 0.001f))
            {
                if (fTime > 0.5f)
                {
                    if (fTime - dbg_fTimeStep < 0.5f)
                    {
                        fTime = 0.5f;
                    }
                    else
                    {
                        fTime -= dbg_fTimeStep;
                    }
                }
                else if (fTime < 0.5f)
                {
                    if (fTime + dbg_fTimeStep > 0.5f)
                    {
                        fTime = 0.5f;
                    }
                    else
                    {
                        fTime += dbg_fTimeStep;
                    }
                }
            }
            else
            {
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


                if (fDistToPlane > 0.0f)
                {
                    fAngle = -fAngle;
                }

                float fMoveAngle = xOurCar.GetMovementAngle();

                fMoveAngle -= fAngle;

                float fTimeStep = Asura_Timers::GetGameTimeSlice();

                fTimeStep = Asura_Maths::Min<float>(fTimeStep, Asura_Maths::Abs(fMoveAngle));

                if (fMoveAngle > 0.0f)
                {
                    fTime -= fTimeStep;
                }
                else
                {
                    fTime += fTimeStep;
                }

                fTime = Asura_Maths::ClampToRange<float>(fTime, 0.0f, 1.0f);
            }

            m_pxFrontWheelsTurnAnimController->SetParametricTimer(fTime, true);
        }
    }
}


// match: 0x017C4740
void Sniper2_ArmouredCar_AnimationHandler::StopTurnAnims()
{
    if (m_pxFrontWheelsTurnAnimController != NULL)
    {
        if (m_pxFrontWheelsTurnAnimController->IsPlaying())
        {
            m_pxFrontWheelsTurnAnimController->Stop();
        }
    }
}


// match: 0x017C47C0
void Sniper2_ArmouredCar_AnimationHandler::Render() const
{
    Sniper2_Vehicle_AnimationHandler::Render();
}


// match: 0x017C4810
void Sniper2_ArmouredCar_AnimationHandler::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID())
    {
        case SNIPER2_MSGID_DESTROY_VEHICLE_VIA_FUELCAP:
        case SNIPER2_MSGID_DESTROY_VEHICLE_VIA_EXPLOSIVE:
        {
            Asura_Blueprint *pxBlueprint = m_xOwnerVehicle.GetBlueprint();

            if (pxBlueprint != NULL)
            {
                unsigned int uMarkerHash = pxBlueprint->GetParameterAsHash(0x60294BB3, 0);

                bool bUsePointOfImpact = false;
                Asura_Vector_3 xPointOfImpact;

                if (pxMessage->GetMsgID() == SNIPER2_MSGID_DESTROY_VEHICLE_VIA_FUELCAP)
                {
                    const Sniper2_Message_Tank_FuelTankDestroy *pxData = static_cast<const Sniper2_Message_Tank_FuelTankDestroy *>(pxMessage->GetData());

                    if (pxData != NULL)
                    {
                        uMarkerHash = pxBlueprint->GetParameterAsHash(Sniper2_ClientVehicle_ArmouredCar::GetFuelCapMarkerParam(pxData->m_uFuelCapIndex), 0);
                    }
                }
                else if (pxMessage->GetMsgID() == SNIPER2_MSGID_DESTROY_VEHICLE_VIA_EXPLOSIVE)
                {
                    const Sniper2_Message_Tank_ExplosionDestroy *pxData = static_cast<const Sniper2_Message_Tank_ExplosionDestroy *>(pxMessage->GetData());

                    if (pxData != NULL)
                    {
                        xPointOfImpact = pxData->m_xPointOfImpact;
                        bUsePointOfImpact = true;
                    }
                }

                unsigned int uPFXHash = pxBlueprint->GetParameterAsHash(0x57075708, 0);
                unsigned int uDestroyedSkinHash = pxBlueprint->GetParameterAsHash(0x8C46C716, 0);
                unsigned int uSoundEventHash = pxBlueprint->GetParameterAsHash(0x70FBFA1B, 0);

                if ((uMarkerHash != 0 || bUsePointOfImpact) && uPFXHash != 0 && uDestroyedSkinHash != 0)
                {

                    Asura_Vector_3 xPos;
                    Asura_Matrix_3x3 xOri;

                    if (bUsePointOfImpact)
                    {
                        xOri.Identity();
                        Asura_PFX_Effect::Create(xPointOfImpact, xOri, uPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);

                        if (uSoundEventHash != 0)
                        {
                            const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEventHash);

                            if (pxEvent != NULL)
                            {
                                Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, &xPointOfImpact, 1.0f, m_uOwnerGuid, 1.0f);
                            }
                        }
                    }
                    else
                    {
                        if (m_xOwnerVehicle.GetWorldSpaceMarkerPoint(uMarkerHash, &xPos, &xOri))
                        {
                            Asura_PFX_Effect::Create(xPos, xOri, uPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
                        }

                        if (uSoundEventHash != 0)
                        {
                            const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEventHash);

                            if (pxEvent != NULL)
                            {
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
                    m_pxFrontLeftWheelModifier = NULL;
                    m_pxFrontRightWheelModifier = NULL;
                    m_pxBackLeftWheelModifier = NULL;
                    m_pxBackRightWheelModifier = NULL;
                    m_pxTurretAnimController = NULL;
                    m_pxTurretElevationAnimController = NULL;
                    m_pxSecTurretElevationAnimController = NULL;
                    m_pxMoveAnimController = NULL;

                    m_pxAnimation->SetSkin(uDestroyedSkinHash, 0);

                    m_bIsDestroyed = true;

                    unsigned int uPostDestroyedPFXHash = pxBlueprint->GetParameterAsHash(0xE1E66129, 0);
                    unsigned int uPostDestroyedPFXMarkerPoint = pxBlueprint->GetParameterAsHash(0x8555E89F, 0);

                    if (uPostDestroyedPFXHash != 0 && uPostDestroyedPFXMarkerPoint != 0)
                    {
                        if (m_xOwnerVehicle.GetWorldSpaceMarkerPoint(uPostDestroyedPFXMarkerPoint, &xPos, &xOri))
                        {
                            Asura_PFX_Effect::Create(xPos, xOri, uPostDestroyedPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
                        }
                    }
                }
            }
        }
        break;
        default:
        {

            Sniper2_Vehicle_AnimationHandler::HandleMessage(pxMessage);
        }
    }
}


// match: 0x017C4DA0
void Sniper2_ArmouredCar_AnimationHandler::DestroyBoneDataModifiers()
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



// match: 0x017C4FB0
void Sniper2_ArmouredCar_AnimationHandler::RenderDebugInfo()
{
    Sniper2_Vehicle_AnimationHandler::RenderDebugInfo();
}
