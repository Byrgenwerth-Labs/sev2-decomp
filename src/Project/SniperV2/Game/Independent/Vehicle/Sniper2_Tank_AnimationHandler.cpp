#include "Vehicle/Sniper2_Tank_AnimationHandler.h"

#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ClientVehicle_Tank.h"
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
// data: 0x01A3ABC4
static float dbg_fMaxVelocity = 15.0f;
// data: 0x01A3ABC8
static float dbg_fMinParametricElevation = 0.3f;
// data: 0x01A3ABCC
static float dbg_fElevationStep = 0.005f;
// data: 0x01A3ABD0
static float dbg_fMGStep = 0.01f;
// data: 0x01A3ABD4
static float dbg_fMinMGParametricElevation = 0.25f;


















































// match: 0x017C9E60
Sniper2_Tank_AnimationHandler::Sniper2_Tank_AnimationHandler(Sniper2_ClientEntity_Vehicle &xOwner)
    : Sniper2_Vehicle_AnimationHandler(xOwner), m_pxLeftTracksAnim(NULL), m_pxRightTracksAnim(NULL), m_pxLeftTracksModifier(NULL), m_pxRightTracksModifier(NULL), m_fTargetTime(0.0f), m_fCurrentTime(0.0f), m_fSecondaryTargetTime(0.0f), m_fTurretSpeed(0.0001f), m_pxIdleAnimController(NULL), m_pxTurretAnimController(NULL), m_pxTurretElevationAnimController(NULL), m_pxLeftTracksAnimController(NULL), m_pxRightTracksAnimController(NULL), m_pxScndryWpnAnimControllerRtoL(NULL), m_pxScndryWpnAnimControllerDtoU(NULL), m_pxHatchAnimController(NULL), m_pxMoveAnimController(NULL), m_uHatchOpenAnimHash(0), m_uHatchOpenIdleAnimHash(0), m_uHatchCloseAnimHash(0), m_fWheelsAnimDuration(0.0f), m_fCurrentElevation(0.5f), m_fCurrentMGHorizontalPosition(0.0f), m_fCurrentMGVerticalPosition(0.0f), m_fMinGunElevation(0.0f), m_eCurrentDirectionState(TURRET_DIRECTION_NONE), m_eTargetDirectionState(TURRET_DIRECTION_NONE), m_eLastDirectionState(TURRET_DIRECTION_NONE), m_uLeftTracksPFXMarkerPoint(0), m_uRightTracksPFXMarkerPoint(0), m_uExhaustLeftMarkerPoint(0), m_uExhaustRightMarkerPoint(0), m_uLeftTracksPFXHandle(0), m_uRightTracksPFXHandle(0), m_uExhaustLeftPFXHandle(0), m_uExhaustRightPFXHandle(0), m_bPlaying(false), m_fMainGunCentreOffset(0.0f), m_fMainGunHalfFireCone(0.0f), m_fSecGunCentreOffset(0.0f), m_fSecGunHalfFireConeVertical(0.0f), m_fSecGunHalfFireConeHorizontal(0.0f), m_bIsDestroyed(false), m_fAimTime(0.0f)
{

}


// match: 0x017CA220
Sniper2_Tank_AnimationHandler::~Sniper2_Tank_AnimationHandler()
{
    if (m_uLeftTracksPFXHandle != 0)
    {
        Asura_PFX_System::DestroyEffect(m_uLeftTracksPFXHandle);
    }

    if (m_uRightTracksPFXHandle != 0)
    {
        Asura_PFX_System::DestroyEffect(m_uRightTracksPFXHandle);
    }

    if (m_uExhaustLeftPFXHandle != 0)
    {
        Asura_PFX_System::DestroyEffect(m_uExhaustLeftPFXHandle);
    }

    if (m_uExhaustRightPFXHandle != 0)
    {
        Asura_PFX_System::DestroyEffect(m_uExhaustRightPFXHandle);
    }
}


// match: 0x017CA320
void Sniper2_Tank_AnimationHandler::Initialise()
{
    Sniper2_Vehicle_AnimationHandler::Initialise();

    Sniper2_ClientVehicle_Tank &xTank = static_cast<Sniper2_ClientVehicle_Tank &>(m_xOwnerVehicle);

    if (xTank.IsVehicleDestroyed())
    {
        Asura_Blueprint *pxBlueprint = m_xOwnerVehicle.GetBlueprint();

        if (pxBlueprint != NULL)
        {
            unsigned int uDestroyedSkinHash = pxBlueprint->GetParameterAsHash(0x8C46C716, 0);

            Asura_AnimationController_Group &xRootGroup = m_pxAnimation->GetRootControllerGroup();
            xRootGroup.DestroyAllChildControllers();

            m_pxIdleAnimController = NULL;
            m_pxTurretAnimController = NULL;
            m_pxTurretElevationAnimController = NULL;
            m_pxScndryWpnAnimControllerRtoL = NULL;
            m_pxScndryWpnAnimControllerDtoU = NULL;
            m_pxHatchAnimController = NULL;
            m_pxLeftTracksAnimController = NULL;
            m_pxRightTracksAnimController = NULL;
            m_pxLeftTracksAnim = NULL;
            m_pxRightTracksAnim = NULL;
            m_pxLeftTracksModifier = NULL;
            m_pxRightTracksModifier = NULL;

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


// match: 0x017CA5C0
void Sniper2_Tank_AnimationHandler::Shutdown()
{
    Sniper2_Vehicle_AnimationHandler::Shutdown();

    if (m_pxAnimation != NULL)
    {
        Asura_AnimationController_Group &xRootGroup = m_pxAnimation->GetRootControllerGroup();
        xRootGroup.DestroyAllChildControllers();

        m_pxIdleAnimController = NULL;
        m_pxTurretAnimController = NULL;
        m_pxTurretElevationAnimController = NULL;
        m_pxScndryWpnAnimControllerRtoL = NULL;
        m_pxScndryWpnAnimControllerDtoU = NULL;
        m_pxHatchAnimController = NULL;
        m_pxLeftTracksAnimController = NULL;
        m_pxRightTracksAnimController = NULL;
        m_pxLeftTracksAnim = NULL;
        m_pxRightTracksAnim = NULL;

        delete m_pxLeftTracksModifier;
        delete m_pxRightTracksModifier;

        m_pxLeftTracksModifier = NULL;
        m_pxRightTracksModifier = NULL;
    }

    Asura_PFX_System::DestroyEffect(m_uLeftTracksPFXHandle);
    Asura_PFX_System::DestroyEffect(m_uRightTracksPFXHandle);
    Asura_PFX_System::DestroyEffect(m_uExhaustLeftPFXHandle);
    Asura_PFX_System::DestroyEffect(m_uExhaustRightPFXHandle);
}


// match: 0x017CA7F0
void Sniper2_Tank_AnimationHandler::UpdateSkin()
{
    Sniper2_Vehicle_AnimationHandler::UpdateSkin();

    if (!m_bIsDestroyed)
    {
        Sniper2_ClientVehicle_Tank &xOurTank = static_cast<Sniper2_ClientVehicle_Tank &>(GetOwnerVehicle());

        Asura_AnimationAttachment_Animation *pxLeftTracks = xOurTank.GetLeftTrackAnimationAttachment();
        Asura_AnimationAttachment_Animation *pxRightTracks = xOurTank.GetRightTrackAnimationAttachment();

        if (pxLeftTracks != NULL && pxRightTracks != NULL)
        {
            Asura_Blueprint *pxOurBlueprint = xOurTank.GetBlueprint();

            if (pxOurBlueprint != NULL)
            {
                unsigned int uLeftTracksWheelAnimHashID = 0;
                unsigned int uRightTracksWheelAnimHashID = 0;
                unsigned int uTurretTurnAnimHash = 0;
                unsigned int uTurretElevationAnimHash = 0;
                unsigned int uIdleAnimHash = 0;
                unsigned int uSecWeaponRToLAnimHash = 0;
                unsigned int uSecWeaponDToUAnimHash = 0;

                Asura_Value xValue;




                if (pxOurBlueprint->GetParameterValueByHashID(0x352F7E5, xValue))
                {
                    uIdleAnimHash = xValue.GetHashIDValue();
                }





                if (pxOurBlueprint->GetParameterValueByHashID(0xDEC99B07, xValue))
                {
                    m_uHatchOpenAnimHash = xValue.GetHashIDValue();
                }

                if (pxOurBlueprint->GetParameterValueByHashID(0xA90AD0B5, xValue))
                {
                    m_uHatchOpenIdleAnimHash = xValue.GetHashIDValue();
                }

                if (pxOurBlueprint->GetParameterValueByHashID(0xA837AAB5, xValue))
                {
                    m_uHatchCloseAnimHash = xValue.GetHashIDValue();
                }




                if (pxOurBlueprint->GetParameterValueByHashID(0xAD563CFE, xValue))
                {
                    uTurretTurnAnimHash = xValue.GetHashIDValue();
                }

                if (pxOurBlueprint->GetParameterValueByHashID(0x994D0EFE, xValue))
                {
                    uTurretElevationAnimHash = xValue.GetHashIDValue();
                }

                if (pxOurBlueprint->GetParameterValueByHashID(0xFE6FE2FA, xValue))
                {
                    m_fTurretSpeed = xValue.GetFloatValue() / 10.0f;
                }

                if (pxOurBlueprint->GetParameterValueByHashID(0xE6030D3B, xValue))
                {
                    m_fMinGunElevation = xValue.GetFloatValue();
                }

                if (pxOurBlueprint->GetParameterValueByHashID(0xFDA6F8E0, xValue))
                {
                    m_fMainGunCentreOffset = Asura_Maths::DegToRad(xValue.GetFloatValue());
                }

                if (pxOurBlueprint->GetParameterValueByHashID(0xC6554E3E, xValue))
                {
                    m_fMainGunHalfFireCone = Asura_Maths::DegToRad(xValue.GetFloatValue());
                }
                if (pxOurBlueprint->GetParameterValueByHashID(0xDB8255EB, xValue))
                {
                    m_fSecGunCentreOffset = Asura_Maths::DegToRad(xValue.GetFloatValue());
                }

                if (pxOurBlueprint->GetParameterValueByHashID(0xF759507B, xValue))
                {
                    m_fSecGunHalfFireConeVertical = Asura_Maths::DegToRad(xValue.GetFloatValue());
                }

                if (pxOurBlueprint->GetParameterValueByHashID(0xCCBC47E9, xValue))
                {
                    m_fSecGunHalfFireConeHorizontal = Asura_Maths::DegToRad(xValue.GetFloatValue());
                }




                if (pxOurBlueprint->GetParameterValueByHashID(0xB2C8CA51, xValue))
                {
                    uSecWeaponRToLAnimHash = xValue.GetHashIDValue();
                }

                if (pxOurBlueprint->GetParameterValueByHashID(0x4F07FEA5, xValue))
                {
                    uSecWeaponDToUAnimHash = xValue.GetHashIDValue();
                }




                unsigned int uMoveAnimHash = pxOurBlueprint->GetParameterAsHash(0x3CF47A0E, 0);

                if (uMoveAnimHash != 0)
                {
                    Asura_AnimationBlend *pxAnimBlend = new Asura_AnimationBlend(1.0f);
                    m_pxMoveAnimController = GetAnimation()->CreateControllerAnimation(0x90005, 1, uMoveAnimHash, pxAnimBlend, NULL);
                    m_pxMoveAnimController->Pause();
                }






                if (pxOurBlueprint->GetParameterValueByHashID(0x4639548F, xValue))
                {
                    unsigned int uLeftTrackasBPHash = xValue.GetHashIDValue();

                    if (uLeftTrackasBPHash != 0)
                    {
                        Asura_Blueprint *pxLeftTracksBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uLeftTrackasBPHash);

                        if (pxLeftTracksBlueprint != NULL)
                        {
                            unsigned int uAtatchPFXHash = pxLeftTracksBlueprint->GetParameterAsHash(0xA62FA13F, 0);
                            m_uLeftTracksPFXMarkerPoint = pxLeftTracksBlueprint->GetParameterAsHash(0xE875596, 0);

                            if (m_uLeftTracksPFXMarkerPoint != 0 && uAtatchPFXHash != 0)
                            {
                                Asura_Vector_3 xPos;
                                Asura_Matrix_3x3 xOri;

                                if (xOurTank.GetWorldSpaceMarkerPoint(m_uLeftTracksPFXMarkerPoint, &xPos, &xOri))
                                {
                                    m_uLeftTracksPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uAtatchPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
                                }
                            }
                        }
                    }
                }


                if (pxOurBlueprint->GetParameterValueByHashID(0x81479E94, xValue))
                {
                    unsigned int uRightTrackasBPHash = xValue.GetHashIDValue();

                    if (uRightTrackasBPHash != 0)
                    {
                        Asura_Blueprint *pxRightTracksBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x14638F2C, uRightTrackasBPHash);

                        if (pxRightTracksBlueprint != NULL)
                        {
                            unsigned int uAtatchPFXHash = pxRightTracksBlueprint->GetParameterAsHash(0xA62FA13F, 0);
                            m_uRightTracksPFXMarkerPoint = pxRightTracksBlueprint->GetParameterAsHash(0xE875596, 0);

                            if (m_uRightTracksPFXMarkerPoint != 0 && uAtatchPFXHash != 0)
                            {
                                Asura_Vector_3 xPos;
                                Asura_Matrix_3x3 xOri;

                                if (xOurTank.GetWorldSpaceMarkerPoint(m_uRightTracksPFXMarkerPoint, &xPos, &xOri))
                                {
                                    m_uRightTracksPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uAtatchPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
                                }
                            }
                        }
                    }
                }




                m_uExhaustLeftMarkerPoint = pxOurBlueprint->GetParameterAsHash(0x408F4D85, 0);
                unsigned int uExhuastLeftPFXHash = pxOurBlueprint->GetParameterAsHash(0xCA63A771, 0);

                if (m_uExhaustLeftMarkerPoint != 0 && uExhuastLeftPFXHash != 0)
                {
                    Asura_Vector_3 xPos;
                    Asura_Matrix_3x3 xOri;

                    if (xOurTank.GetWorldSpaceMarkerPoint(m_uExhaustLeftMarkerPoint, &xPos, &xOri))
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

                    if (xOurTank.GetWorldSpaceMarkerPoint(m_uExhaustRightMarkerPoint, &xPos, &xOri))
                    {
                        m_uExhaustRightPFXHandle = Asura_PFX_Effect::Create(xPos, xOri, uExhuastRightPFXHash, NULL, 143, ASURA_GUID_UNREGISTERED, NULL);
                    }
                }






                Asura_AnimationBlend *pxIdleAnimBlend = new Asura_AnimationBlend(1.0f);
                Asura_AnimationBlend *pxTurnAnimBlend = new Asura_AnimationBlend(1.0f);
                Asura_AnimationBlend *pxElevateAnimBlend = new Asura_AnimationBlend(1.0f);
                Asura_AnimationBlend *pxSecWpnRToLAnimBlend = new Asura_AnimationBlend(1.0f);
                Asura_AnimationBlend *pxSecWpnDToUAnimBlend = new Asura_AnimationBlend(1.0f);
                m_pxIdleAnimController = GetAnimation()->CreateControllerAnimation(0x90005, 2, uIdleAnimHash, pxIdleAnimBlend, NULL);
                m_pxScndryWpnAnimControllerRtoL = GetAnimation()->CreateControllerAnimation(0x80005, 0, uSecWeaponRToLAnimHash, pxSecWpnRToLAnimBlend, NULL);
                m_pxScndryWpnAnimControllerRtoL->Stop();
                m_pxScndryWpnAnimControllerRtoL->SetParametricTimer(0.5f, true);
                m_pxScndryWpnAnimControllerDtoU = GetAnimation()->CreateControllerAnimation(0x80005, 0, uSecWeaponDToUAnimHash, pxSecWpnDToUAnimBlend, NULL);
                m_pxScndryWpnAnimControllerDtoU->Stop();
                m_pxScndryWpnAnimControllerDtoU->SetParametricTimer(0.5f, true);
                m_pxTurretAnimController = GetAnimation()->CreateControllerAnimation(0x80005, 0, uTurretTurnAnimHash, pxTurnAnimBlend, NULL);
                m_pxTurretElevationAnimController = GetAnimation()->CreateControllerAnimation(0x80005, 0, uTurretElevationAnimHash, pxElevateAnimBlend, NULL);
                m_pxTurretElevationAnimController->Stop();
                m_pxTurretElevationAnimController->SetParametricTimer(0.5f, true);





                if (pxOurBlueprint->GetParameterValueByHashID(0x2139803C, xValue))
                {
                    uLeftTracksWheelAnimHashID = xValue.GetHashIDValue();
                }

                if (pxOurBlueprint->GetParameterValueByHashID(0x66EAC801, xValue))
                {
                    uRightTracksWheelAnimHashID = xValue.GetHashIDValue();
                }

                if (uLeftTracksWheelAnimHashID != 0 && uRightTracksWheelAnimHashID != 0)
                {
                    Asura_AnimationBlend *pxLeftAnimBlend = new Asura_AnimationBlend(1.0f);
                    Asura_AnimationBlend *pxRightAnimBlend = new Asura_AnimationBlend(1.0f);

                    m_pxLeftTracksAnimController = pxLeftTracks->GetAttachedAnimation()->CreateControllerAnimation(0x90005, 0, uLeftTracksWheelAnimHashID, pxLeftAnimBlend, NULL);
                    m_pxRightTracksAnimController = pxRightTracks->GetAttachedAnimation()->CreateControllerAnimation(0x90005, 0, uRightTracksWheelAnimHashID, pxRightAnimBlend, NULL);

                    m_fWheelsAnimDuration = m_pxLeftTracksAnimController->GetDuration();
                }
            }

            m_pxLeftTracksAnim = pxLeftTracks->GetAttachedAnimation();
            m_pxRightTracksAnim = pxRightTracks->GetAttachedAnimation();
            m_pxLeftTracksAnim->SetTextureAnimSequence(0);
            m_pxRightTracksAnim->SetTextureAnimSequence(0);

            m_pxLeftTracksModifier = new Sniper2_Vehicle_BoneDataModifier_Tracks(GetOwnerVehicle(), m_pxLeftTracksAnim);
            m_pxRightTracksModifier = new Sniper2_Vehicle_BoneDataModifier_Tracks(GetOwnerVehicle(), m_pxRightTracksAnim);

            Sniper2_Blueprint_ParameterEnumerator_TrackWheels xLeftEnumerator(*m_pxLeftTracksModifier);
            pxOurBlueprint->EnumerateParameters(0x863EEE2E, 2, xLeftEnumerator);

            m_pxLeftTracksModifier->SetExtensionLimit(pxOurBlueprint->GetParameterAsFloat(0x3A333E5A, 0.1f));

            m_pxLeftTracksModifier->SetCompressionLimit(pxOurBlueprint->GetParameterAsFloat(0xDF1060C1, 0.5f));

            m_pxLeftTracksModifier->SetResultOffset(pxOurBlueprint->GetParameterAsFloat(0x6521D9EF, -0.08f));

            Sniper2_Blueprint_ParameterEnumerator_TrackWheels xRightEnumerator(*m_pxRightTracksModifier);
            pxOurBlueprint->EnumerateParameters(0xF6B69F09, 2, xRightEnumerator);

            m_pxRightTracksModifier->SetExtensionLimit(pxOurBlueprint->GetParameterAsFloat(0x6B822475, 0.1f));

            m_pxRightTracksModifier->SetCompressionLimit(pxOurBlueprint->GetParameterAsFloat(0xF83E2C1C, 0.5f));

            m_pxRightTracksModifier->SetResultOffset(pxOurBlueprint->GetParameterAsFloat(0x9670C00A, -0.08f));
        }

        m_fAimTime.SetTargetValue(0.0f, 0.0f);
    }
}


// match: 0x017CBCD0
void Sniper2_Tank_AnimationHandler::Reset()
{
    Sniper2_Vehicle_AnimationHandler::Reset();
}


// match: 0x017CBD20
void Sniper2_Tank_AnimationHandler::Update()
{
    if (!m_bIsDestroyed)
    {
        UpdateTrackAnims();
        UpdateWheelAnims();
        UpdateTurretTurnAnims();
        UpdateTurretGunElevationAnims();
        UpdateMGAnims();
        UpdateHatchAnims();
        UpdateMoveAnim();

        Sniper2_ClientVehicle_Tank &xOurTank = static_cast<Sniper2_ClientVehicle_Tank &>(GetOwnerVehicle());

        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;

        if (xOurTank.GetAnimation() != NULL)
        {
            if (xOurTank.GetAnimation()->GetCachedMarkerLocationFromHash(m_uLeftTracksPFXMarkerPoint, &xPos, &xOri, true, -1))
            {
                Asura_PFX_System::SetEffectPosition(m_uLeftTracksPFXHandle, xPos, xOri, false);
            }

            if (xOurTank.GetAnimation()->GetCachedMarkerLocationFromHash(m_uRightTracksPFXMarkerPoint, &xPos, &xOri, true, -1))
            {
                Asura_PFX_System::SetEffectPosition(m_uRightTracksPFXHandle, xPos, xOri, false);
            }

            if (xOurTank.GetAnimation()->GetCachedMarkerLocationFromHash(m_uExhaustLeftMarkerPoint, &xPos, &xOri, true, -1))
            {
                Asura_PFX_System::SetEffectPosition(m_uExhaustLeftPFXHandle, xPos, xOri, false);
            }

            if (xOurTank.GetAnimation()->GetCachedMarkerLocationFromHash(m_uExhaustRightMarkerPoint, &xPos, &xOri, true, -1))
            {
                Asura_PFX_System::SetEffectPosition(m_uExhaustRightPFXHandle, xPos, xOri, false);
            }

            const unsigned int uMovementMode = GetOwnerVehicle().GetMovementMode();

            if (uMovementMode == Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_IDLE)
            {
                Asura_PFX_System::StopEffect(m_uLeftTracksPFXHandle, false);
                Asura_PFX_System::StopEffect(m_uRightTracksPFXHandle, false);
                Asura_PFX_System::StopEffect(m_uExhaustLeftPFXHandle, false);
                Asura_PFX_System::StopEffect(m_uExhaustRightPFXHandle, false);
                m_bPlaying = false;
            }
            else
            {
                if (!m_bPlaying)
                {
                    PlayExhaustStartupPFX();
                    Asura_PFX_System::StartEffect(m_uLeftTracksPFXHandle);
                    Asura_PFX_System::StartEffect(m_uRightTracksPFXHandle);
                    Asura_PFX_System::StartEffect(m_uExhaustLeftPFXHandle);
                    Asura_PFX_System::StartEffect(m_uExhaustRightPFXHandle);
                    m_bPlaying = true;
                }
            }
        }
    }
    else
    {
        Asura_PFX_System::DestroyEffect(m_uLeftTracksPFXHandle);
        Asura_PFX_System::DestroyEffect(m_uRightTracksPFXHandle);
        Asura_PFX_System::DestroyEffect(m_uExhaustLeftPFXHandle);
        Asura_PFX_System::DestroyEffect(m_uExhaustRightPFXHandle);
    }


    Sniper2_Vehicle_AnimationHandler::Update();
}


// match: 0x017CC210
void Sniper2_Tank_AnimationHandler::PlayExhaustStartupPFX()
{
    Sniper2_ClientVehicle_Tank &xOurTank = static_cast<Sniper2_ClientVehicle_Tank &>(GetOwnerVehicle());

    Asura_Blueprint *pxOurBlueprint = xOurTank.GetBlueprint();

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

        if (xOurTank.GetWorldSpaceMarkerPoint(m_uExhaustLeftMarkerPoint, &xPos, &xOri))
        {
            Asura_PFX_Effect::Create(xPos, xOri, uExhuastLeftPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
        }
    }

    if (m_uExhaustRightMarkerPoint != 0 && uExhuastRightPFXHash != 0)
    {
        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xOri;

        if (xOurTank.GetWorldSpaceMarkerPoint(m_uExhaustRightMarkerPoint, &xPos, &xOri))
        {
            Asura_PFX_Effect::Create(xPos, xOri, uExhuastLeftPFXHash, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
        }
    }
}


// match: 0x017CC440
void Sniper2_Tank_AnimationHandler::UpdateHatchAnims()
{
    Sniper2_ClientVehicle_Tank &xOurTank = static_cast<Sniper2_ClientVehicle_Tank &>(GetOwnerVehicle());

    if (!xOurTank.IsHatchOpen())
    {
        if (xOurTank.GetShouldOpenHatch())
        {
            if (m_pxHatchAnimController == NULL)
            {
                Asura_AnimationBlend *pxAnimBlend = new Asura_AnimationBlend(1.0f);
                m_pxHatchAnimController = GetAnimation()->CreateControllerAnimation(0x80005, 0, m_uHatchOpenAnimHash, pxAnimBlend, NULL);
                m_pxHatchAnimController->Play();
            }
            else
            {
                if (m_pxHatchAnimController->GetParametricTimer() == 1.0f)
                {
                    GetAnimation()->DestroyController(m_pxHatchAnimController->GetControllerHash());
                    m_pxHatchAnimController = NULL;
                    xOurTank.SetIsHatchOpen(true);
                    xOurTank.SetShouldOpenHatch(false);

                    Asura_AnimationBlend *pxAnimBlend = new Asura_AnimationBlend(1.0f);
                    m_pxHatchAnimController = GetAnimation()->CreateControllerAnimation(0x90005, 0, m_uHatchOpenIdleAnimHash, pxAnimBlend, NULL);
                    m_pxHatchAnimController->Play();
                }
            }
        }

    }

    else if (xOurTank.GetShouldCloseHatch())
    {
        if (m_pxHatchAnimController == NULL)
        {
            Asura_AnimationBlend *pxAnimBlend = new Asura_AnimationBlend(1.0f);
            m_pxHatchAnimController = GetAnimation()->CreateControllerAnimation(0x80005, 0, m_uHatchCloseAnimHash, pxAnimBlend, NULL);
            m_pxHatchAnimController->Play();
        }
        else
        {
            if (m_pxHatchAnimController->GetAnimationHash() == m_uHatchOpenIdleAnimHash)
            {
                GetAnimation()->DestroyController(m_pxHatchAnimController->GetControllerHash());
                m_pxHatchAnimController = NULL;
            }
            else
            {
                if (m_pxHatchAnimController->GetParametricTimer() == 1.0f)
                {
                    GetAnimation()->DestroyController(m_pxHatchAnimController->GetControllerHash());
                    m_pxHatchAnimController = NULL;
                    xOurTank.SetShouldCloseHatch(false);
                    xOurTank.SetIsHatchOpen(false);
                }
            }
        }
    }

}


// match: 0x017CC9E0
void Sniper2_Tank_AnimationHandler::UpdateTrackAnims()
{
    if (m_pxLeftTracksAnim == NULL || m_pxRightTracksAnim == NULL)
    {
        ASURA_ASSERTF(false, "Sniper2_Tank_AnimationHandler::Update - Track Anims Are Invalid");
        return;
    }

    const unsigned int uMovementMode = GetOwnerVehicle().GetMovementMode();
    const float fMaxVelocity = 5.0f;

    switch (uMovementMode)
    {
        case Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_MOVING:
        {
            const float fVelocity = GetOwnerVehicle().GetVelocity();

            if (fVelocity == 0.0f)
            {
                m_pxLeftTracksAnim->SetTextureAnimSpeed(0.0f);
                m_pxRightTracksAnim->SetTextureAnimSpeed(0.0f);
            }
            else
            {
                float fTrackSpeed = fVelocity / fMaxVelocity;

                m_pxLeftTracksAnim->SetTextureAnimSpeed(fTrackSpeed);
                m_pxRightTracksAnim->SetTextureAnimSpeed(fTrackSpeed);
            }
        } break;
        case Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_IDLE_TURNING:
        case Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_TURNING_AWAY_FROM_ROUTE:
        case Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_TURNING_AWAY_TURNING_TO_ROUTE:
        {




            float fAngVelocity = GetOwnerVehicle().GetAngVelocity();

            if (fAngVelocity != 0.0f)
            {
                float fMaxAngVelocity = 2.0f;
                float fTrackSpeed = Asura_Maths::Abs(fAngVelocity) / fMaxAngVelocity;



                if (fAngVelocity < 0.0f)
                {
                    m_pxLeftTracksAnim->SetTextureAnimSpeed(-fTrackSpeed);
                    m_pxRightTracksAnim->SetTextureAnimSpeed(fTrackSpeed);
                }
                else
                {
                    m_pxLeftTracksAnim->SetTextureAnimSpeed(fTrackSpeed);
                    m_pxRightTracksAnim->SetTextureAnimSpeed(-fTrackSpeed);
                }
            }
            else
            {
                m_pxLeftTracksAnim->SetTextureAnimSpeed(0.0f);
                m_pxRightTracksAnim->SetTextureAnimSpeed(0.0f);
            }
        }
        break;
        default:
        {


            m_pxLeftTracksAnim->SetTextureAnimSpeed(0.0f);
            m_pxRightTracksAnim->SetTextureAnimSpeed(0.0f);
        }
    }
}


// match: 0x017CCD60
void Sniper2_Tank_AnimationHandler::UpdateWheelAnims()
{
    if (m_pxLeftTracksAnimController == NULL || m_pxRightTracksAnimController == NULL)
    {
        ASURA_ASSERTF(false, "Sniper2_Tank_AnimationHandler::UpdateWheelAnims - Track  Wheel Anims Are Invalid");
        return;
    }

    const float fMaxVelocity = 10.0f;
    const float fVelocity = GetOwnerVehicle().GetVelocity();


    const unsigned int uMovementMode = GetOwnerVehicle().GetMovementMode();

    switch (uMovementMode)
    {
        case Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_MOVING:
        {
            float fDurationToUse = m_fWheelsAnimDuration;

            if (fVelocity != 0.0f)
            {
                float fModifier = 1.0f / (fVelocity / fMaxVelocity);
                fDurationToUse = m_fWheelsAnimDuration * fModifier;
            }

            if (fVelocity == 0.0f)
            {
                m_pxLeftTracksAnimController->Pause();
                m_pxRightTracksAnimController->Pause();
            }
            else
            {
                if (m_pxLeftTracksAnimController->IsPaused())
                {
                    m_pxLeftTracksAnimController->Play();
                }

                if (m_pxRightTracksAnimController->IsPaused())
                {
                    m_pxRightTracksAnimController->Play();
                }

                m_pxLeftTracksAnimController->SetDuration(fDurationToUse);
                m_pxLeftTracksAnimController->SetReversed(false);
                m_pxRightTracksAnimController->SetDuration(fDurationToUse);
                m_pxRightTracksAnimController->SetReversed(false);
            }
        } break;
        case Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_IDLE_TURNING:
        case Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_TURNING_AWAY_FROM_ROUTE:
        case Sniper2_ClientEntity_Vehicle::MOVEMENT_MODE_TURNING_AWAY_TURNING_TO_ROUTE:
        {




            float fAngVelocity = GetOwnerVehicle().GetAngVelocity();

            if (fAngVelocity != 0.0f)
            {
                float fMaxAngVelocity = 2.0f;
                float fModifier = 1.0f / (Asura_Maths::Abs(fAngVelocity) / fMaxAngVelocity);
                fModifier = fModifier * 2.0f;
                float fDurationToUse = m_fWheelsAnimDuration * fModifier;

                if (fAngVelocity == 0.0f)
                {
                    m_pxLeftTracksAnimController->Pause();
                    m_pxRightTracksAnimController->Pause();
                }
                else if (fAngVelocity < 0.0f)
                {
                    if (m_pxLeftTracksAnimController->IsPaused())
                    {
                        m_pxLeftTracksAnimController->Play();
                    }

                    if (m_pxRightTracksAnimController->IsPaused())
                    {
                        m_pxRightTracksAnimController->Play();
                    }

                    m_pxLeftTracksAnimController->SetDuration(fDurationToUse);
                    m_pxLeftTracksAnimController->SetReversed(true);
                    m_pxRightTracksAnimController->SetDuration(fDurationToUse);
                    m_pxRightTracksAnimController->SetReversed(false);
                }
                else
                {
                    if (m_pxLeftTracksAnimController->IsPaused())
                    {
                        m_pxLeftTracksAnimController->Play();
                    }

                    if (m_pxRightTracksAnimController->IsPaused())
                    {
                        m_pxRightTracksAnimController->Play();
                    }

                    m_pxLeftTracksAnimController->SetDuration(fDurationToUse);
                    m_pxLeftTracksAnimController->SetReversed(false);
                    m_pxRightTracksAnimController->SetDuration(fDurationToUse);
                    m_pxRightTracksAnimController->SetReversed(true);
                }
            }
            else
            {
                m_pxLeftTracksAnimController->Pause();
                m_pxRightTracksAnimController->Pause();
            }
        }
        break;
        default:
        {


            m_pxLeftTracksAnimController->Pause();
            m_pxRightTracksAnimController->Pause();
        }
    }
}


// match: 0x017CD230
void Sniper2_Tank_AnimationHandler::UpdateTurretTurnAnims()
{
    if (m_pxTurretAnimController == NULL)
    {
        ASURA_ASSERTF(false, "Sniper2_Tank_AnimationHandler::UpdateTurretTurnAnims - Turret anim controller is invalid");
        return;
    }

    Sniper2_ClientVehicle_Tank &xOurTank = static_cast<Sniper2_ClientVehicle_Tank &>(GetOwnerVehicle());


    m_fTargetTime = xOurTank.GetTimeToPlayTurretAnimUntil();


    if (xOurTank.GetTurretAnimDirectionIsLeft())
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


// match: 0x017CD740
float Sniper2_Tank_AnimationHandler::GetAnimationTime(float fTargetTime)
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


// match: 0x017CD960
float Sniper2_Tank_AnimationHandler::GetSecondaryAnimationTime()
{
    float fTimeToSet = 0.0f;




    if (Asura_Timers::GetGameTimeScale() * m_fTargetTime + m_fCurrentTime >= 1.0f)
    {
        fTimeToSet = 1.0f;
    }







    return GetAnimationTime(fTimeToSet);

}


// match: 0x017CDA00
void Sniper2_Tank_AnimationHandler::HandleMessage(const Asura_Message *pxMessage)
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
                        if (pxData->m_uFuelCapIndex == 0)
                        {
                            uMarkerHash = pxBlueprint->GetParameterAsHash(0xB9FB1D3F, 0);
                        }
                        else
                        {
                            uMarkerHash = pxBlueprint->GetParameterAsHash(0x85BEEBE4, 0);
                        }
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
                    m_pxTurretAnimController = NULL;
                    m_pxTurretElevationAnimController = NULL;
                    m_pxScndryWpnAnimControllerRtoL = NULL;
                    m_pxScndryWpnAnimControllerDtoU = NULL;
                    m_pxHatchAnimController = NULL;
                    m_pxLeftTracksAnimController = NULL;
                    m_pxRightTracksAnimController = NULL;
                    m_pxLeftTracksAnim = NULL;
                    m_pxRightTracksAnim = NULL;
                    m_pxMoveAnimController = NULL;

                    m_pxAnimation->SetSkin(0, 0);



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


// match: 0x017CDF80
void Sniper2_Tank_AnimationHandler::DestroyBoneDataModifiers()
{
    delete m_pxLeftTracksModifier;
    delete m_pxRightTracksModifier;

    m_pxLeftTracksModifier = NULL;
    m_pxRightTracksModifier = NULL;
}


// match: 0x017CE0B0
void Sniper2_Tank_AnimationHandler::UpdateTurretGunElevationAnims()
{
    if (m_pxTurretElevationAnimController == NULL)
    {
        ASURA_ASSERTF(false, " Sniper2_Tank_AnimationHandler::UpdateTurretGunElevationAnims - Turret Elevation Anim Controller is invalid");
        return;
    }

    Sniper2_ClientVehicle_Tank &xOurTank = static_cast<Sniper2_ClientVehicle_Tank &>(GetOwnerVehicle());

    if (m_pxTurretElevationAnimController != NULL)
    {
        if (m_pxTurretElevationAnimController->IsPlaying())
        {
            m_pxTurretElevationAnimController->Stop();
        }
    }

    Asura_Vector_3 xAimDir(xOurTank.GetTurretAimDirection());

    xAimDir.Normalise();


    xAimDir = xOurTank.GetCurrentOrientation().ApplyTranspose(xAimDir);

    const float fAimX = Asura_Maths::ArcSine(xAimDir.GetY());
    float fVertical = Asura_Maths::ClampToRange<float>((-fAimX - m_fMainGunCentreOffset) / (2.0f * m_fMainGunHalfFireCone) + 0.5f, 0.0f, 1.0f);

    float fCurrentVertical = m_pxTurretElevationAnimController->GetParametricTimer();

    if (fVertical > fCurrentVertical)
    {
        fVertical = Asura_Maths::Min<float>(fVertical, fCurrentVertical + 0.001f);
    }
    else if (fVertical < fCurrentVertical)
    {
        fVertical = Asura_Maths::Max<float>(fVertical, fCurrentVertical - 0.001f);
    }

    m_pxTurretElevationAnimController->SetParametricTimer(fVertical, true);
}

// match: 0x017CE540
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Tank_AnimationHandler::UpdateMGAnims()
{
    if (m_pxScndryWpnAnimControllerRtoL == NULL)
    {
        ASURA_ASSERTF(false, " Sniper2_Tank_AnimationHandler::UpdateHorizontalMGAnims - Horizontal Secondary Weapon Anim Controller is invalid");
        return;
    }

    if (m_pxScndryWpnAnimControllerDtoU == NULL)
    {
        ASURA_ASSERTF(false, " Sniper2_Tank_AnimationHandler::UpdateVerticalMGAnims - Vertical Secondary Weapon Anim Controller is invalid");
        return;
    }

    Sniper2_ClientVehicle_Tank &xOurTank = static_cast<Sniper2_ClientVehicle_Tank &>(GetOwnerVehicle());

    if (m_pxScndryWpnAnimControllerRtoL != NULL)
    {
        if (m_pxScndryWpnAnimControllerRtoL->IsPlaying())
        {
            m_pxScndryWpnAnimControllerRtoL->Stop();
        }
    }

    if (m_pxScndryWpnAnimControllerDtoU != NULL)
    {
        if (m_pxScndryWpnAnimControllerDtoU->IsPlaying())
        {
            m_pxScndryWpnAnimControllerDtoU->Stop();
        }
    }

    Asura_Vector_3 xAimDir(xOurTank.GetMGAimDirection());

    xAimDir.Normalise();


    xAimDir = xOurTank.GetCurrentOrientation().ApplyTranspose(xAimDir);

    const float fAimX = Asura_Maths::ArcSine(xAimDir.GetY());
    const float fAimY = Asura_Maths::ArcTangent(xAimDir.GetX(), xAimDir.GetZ());

    float fVertical = Asura_Maths::ClampToRange<float>((-fAimX - m_fSecGunCentreOffset) / (2.0f * m_fSecGunHalfFireConeVertical) + 0.5f, 0.0f, 1.0f);
    float fHorizontal = Asura_Maths::ClampToRange<float>(-fAimY / (2.0f * m_fSecGunHalfFireConeHorizontal) + 0.5f, 0.0f, 1.0f);

    float fCurrentVertical = m_pxScndryWpnAnimControllerDtoU->GetParametricTimer();
    float fCurrentHorizontal = m_pxScndryWpnAnimControllerRtoL->GetParametricTimer();

    if (fVertical > fCurrentVertical)
    {
        fVertical = Asura_Maths::Min<float>(fVertical, fCurrentVertical + 0.01f);
    }
    else if (fVertical < fCurrentVertical)
    {
        fVertical = Asura_Maths::Max<float>(fVertical, fCurrentVertical - 0.01f);
    }

    if (fHorizontal > fCurrentHorizontal)
    {
        fHorizontal = Asura_Maths::Min<float>(fHorizontal, fCurrentHorizontal + 0.01f);
    }
    else if (fHorizontal < fCurrentHorizontal)
    {
        fHorizontal = Asura_Maths::Max<float>(fHorizontal, fCurrentHorizontal - 0.01f);
    }

    m_pxScndryWpnAnimControllerDtoU->SetParametricTimer(fVertical, true);
    m_pxScndryWpnAnimControllerRtoL->SetParametricTimer(fHorizontal, true);
}


// match: 0x017CEB90
void Sniper2_Tank_AnimationHandler::UpdateMoveAnim()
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
            Sniper2_ClientVehicle_Tank &xOurTank = static_cast<Sniper2_ClientVehicle_Tank &>(GetOwnerVehicle());

            float fVelocity = xOurTank.GetVelocity();
            float fMaxVelocity = 5.0f;
            float fWeight = fVelocity / fMaxVelocity;
            fWeight = Asura_Maths::ClampToRange<float>(fWeight, 0.0f, 1.0f);
            m_pxMoveAnimController->GetBlendToPreviousController()->SetWeight(fWeight);
        }
    }

}


// match: 0x017CED40
void Sniper2_Tank_AnimationHandler::Render() const
{
    Sniper2_Vehicle_AnimationHandler::Render();
}




// match: 0x017CED90
void Sniper2_Tank_AnimationHandler::RenderDebugInfo()
{
    Sniper2_Vehicle_AnimationHandler::RenderDebugInfo();
}






// match: 0x017CEDE0
Sniper2_Blueprint_ParameterEnumerator_TrackWheels::Sniper2_Blueprint_ParameterEnumerator_TrackWheels(Sniper2_Vehicle_BoneDataModifier_Tracks &xModifier) : m_xModifier(xModifier)
{
}

// match: 0x017CEF40
bool Sniper2_Blueprint_ParameterEnumerator_TrackWheels::Enumerate(const unsigned int uIndex, const unsigned int uNameHash, const Asura_Value &xValue)
{
    if (xValue.GetIntValue() >= 0)
    {
        m_xModifier.AddSingleWheel(xValue.GetIntValue());
    }
    return true;
}
