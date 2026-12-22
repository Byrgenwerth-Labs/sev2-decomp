#include "Vehicle/Sniper2_Vehicle_AnimationHandler.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Animation/Sniper2_Animation_ProjectData.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_LOS.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Skin_Instance.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"


// match: 0x017D3090
Sniper2_Vehicle_AnimationHandler::Sniper2_Vehicle_AnimationHandler(Sniper2_ClientEntity_Vehicle &xOwner)
    : m_xOwnerVehicle(xOwner),
      m_pxAnimation(NULL),
      m_uOwnerGuid(xOwner.GetGuid()),
      m_uSkinHash(0u)
{

}


// match: 0x017D31E0
Sniper2_Vehicle_AnimationHandler::~Sniper2_Vehicle_AnimationHandler()
{

}


// match: 0x017D3220
void Sniper2_Vehicle_AnimationHandler::Initialise()
{
    Asura_Blueprint *pxBlueprint = m_xOwnerVehicle.GetBlueprint();

    if (pxBlueprint == NULL) {

        ASURA_ASSERTF(false, "Cannot find the blueprint for vehicle %d - initialisation failed.", m_uOwnerGuid);

    } else {


        Asura_Value xValue;

        if (pxBlueprint->GetParameterValueByHashID(0x35E57Du, xValue)) {

            m_uSkinHash = xValue.GetHashIDValue();

        } else {

            ASURA_ASSERTF(false, "Cannot find the skin parameter in blueprint for vehicle %d - initialisation failed.", m_uOwnerGuid);
        }

        Asura_Skin_Instance &xShapeInstance = m_xOwnerVehicle.GetSkinInstance();

        m_pxAnimation = new Asura_Animation(m_uSkinHash);
        m_pxAnimation->SetParentEntity(m_xOwnerVehicle.GetGuid());

        const Asura_Hierarchy_Skin *pxNewSkin = Asura_Animation_System::GetSkinByHash(m_uSkinHash);

        if (pxNewSkin != NULL) {

            m_pxAnimation->SetSkin(m_uSkinHash, 0u);
            xShapeInstance.SetAnimationPointer(m_pxAnimation);
            m_xOwnerVehicle.GetAnimProjectData().SetAnimation(m_pxAnimation);
        }
    }
}


// match: 0x017D3580
void Sniper2_Vehicle_AnimationHandler::Shutdown()
{

}


// match: 0x017D35C0
void Sniper2_Vehicle_AnimationHandler::UpdateSkin()
{

}


// match: 0x017D3600
void Sniper2_Vehicle_AnimationHandler::Reset()
{

}


// match: 0x017D3640
void Sniper2_Vehicle_AnimationHandler::Update()
{
    if (m_pxAnimation != NULL) {

        m_pxAnimation->Update(-1.0f, true);
    }
}


// match: 0x017D36B0
void Sniper2_Vehicle_AnimationHandler::Render() const
{

}


// match: 0x017D36F0
void Sniper2_Vehicle_AnimationHandler::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {

    case 32885:
        {
            Asura_Blueprint *pxBlueprint = GetOwnerVehicle().GetBlueprint();

            if (pxBlueprint != NULL) {

                unsigned int uStopAnimHash = pxBlueprint->GetParameterAsHash(0x5E6EA47Du, 0u);

                if (uStopAnimHash != 0u) {

                    Asura_AnimationBlend *pxAnimBlend = new Asura_AnimationBlend(1.0f);
                    Asura_AnimationController_Animation *pxStopAnimController = GetAnimation()->CreateControllerAnimation(0x80007u, 1u, uStopAnimHash, pxAnimBlend, NULL);
                    pxStopAnimController->Play();
                }
            }
        }
        break;


    case 32889:
        {
            Asura_Blueprint *pxBlueprint = GetOwnerVehicle().GetBlueprint();

            if (pxBlueprint != NULL) {

                unsigned int uStartAnimHash = pxBlueprint->GetParameterAsHash(0x9F80A41Du, 0u);

                if (uStartAnimHash != 0u) {

                    Asura_AnimationBlend *pxAnimBlend = new Asura_AnimationBlend(1.0f);
                    Asura_AnimationController_Animation *pxStartAnimController = GetAnimation()->CreateControllerAnimation(0x80007u, 1u, uStartAnimHash, pxAnimBlend, NULL);
                    pxStartAnimController->Play();
                }
            }
        }
        break;
    default: break;
    }
}
// data: 0x01A3ACE0
static float dbg_fWheelModifierMaxRange = 1.0f;
// data: 0x01A3ACE4
static float dbg_fWheelModifierFadeDistance = 30.0f;
// match: 0x017D3990
void Sniper2_Vehicle_AnimationHandler::RenderDebugInfo() {

}
// data: 0x01A3ACE8
static float dbg_fWheelModifierFadeBaseFOV = 53.0f;
// data: 0x01A3ACEC
static float dbg_fWheelModifierRateOfCompression = 2.5f;
// data: 0x01A3ACF0
static float dbg_fWheelModifierRateOfExtension = 1.0f;
// data: 0x01A3ACF4
static float dbg_fTrailingWheelDelayTime = 0.15f;
// data: 0x01A3ACF8
static float dbg_fEarlyExtremeChangeAmount = 0.1f;
// data: 0x01E6AC76
static bool dbg_bInstantWheelMovement = false;
// match: 0x017D39D0
Sniper2_Vehicle_BoneDataModifier::Sniper2_Vehicle_BoneDataModifier(const Sniper2_ClientEntity_Vehicle &xOwnerVehicle, Asura_Animation *pxAnimation)
    : Asura_Animation_BoneDataModifier(pxAnimation, 4096u, 4096u), m_xOwnerVehicle(xOwnerVehicle), m_fCompressionLimit(dbg_fWheelModifierMaxRange * 0.5f), m_fExtensionLimit(dbg_fWheelModifierMaxRange * 0.5f), m_fResultOffset(0.0f)
{
}
// match: 0x017D3B60
bool Sniper2_Vehicle_BoneDataModifier::DoBoneLOSTest(int iSourceBone, float &fYChange) const
{
    if (m_pxAnimation == NULL) { return false; }

    Asura_Vector_3 xWSBonePos;
    if (!m_pxAnimation->GetBoneLocation(iSourceBone, &xWSBonePos, NULL, true)) { return false; }

    return DoLOSTest(xWSBonePos, fYChange);
}
// match: 0x017D3C40
bool Sniper2_Vehicle_BoneDataModifier::DoMarkerLOSTest(unsigned int uSourceMarker, float &fYChange) const
{
    if (m_pxAnimation == NULL) { return false; }

    Asura_Vector_3 xWSMarkerPos;
    if (!m_pxAnimation->GetMarkerLocationFromHash(uSourceMarker, &xWSMarkerPos, NULL, true, -1)) { return false; }

    return DoLOSTest(xWSMarkerPos, fYChange);
}
// match: 0x017D3D30
bool Sniper2_Vehicle_BoneDataModifier::DoLOSTest(const Asura_Vector_3 &xWSOrigin, float &fYChange) const
{

    const float fOffsetSquared = (xWSOrigin - *Asura_Camera::GetPosition()).MagnitudeSquared();

    const float fModifiedFadeDistance = (dbg_fWheelModifierFadeDistance * dbg_fWheelModifierFadeBaseFOV) / Asura_Camera::GetVerticalFieldOfView();
    if (fOffsetSquared >= fModifiedFadeDistance) {

        fYChange = 0.0f;
        return true;
    }





    const Asura_Matrix_3x3 &xVehicleOri = m_xOwnerVehicle.GetCurrentOrientation();
    Asura_Vector_3 xVehicleDown(xVehicleOri.e12, xVehicleOri.e22, xVehicleOri.e32);

    const float fWheelOffset = xVehicleDown * (m_xOwnerVehicle.GetCurrentPosition() - xWSOrigin);

    Asura_Vector_3 xTestOrigin(xWSOrigin);
    xTestOrigin.y -= fWheelOffset;


    Asura_LOS_InputData xInput(xTestOrigin, Asura_Vector_3(0.0f, 1.0f, 0.0f), m_xOwnerVehicle.GetGuid(), fWheelOffset * 2.0f + dbg_fWheelModifierMaxRange, 0u, 32u);

    const unsigned short usActorClassification = 32769;
    const Asura_LOS_OutputData *pxOutput = Sniper2_LOS::TestAgainstAlmostEverything(&xInput, 1u, &usActorClassification, 0u, NULL);




    fYChange = Asura_Maths::ClampToRange<float>(pxOutput->m_fDistanceToIntersection - fWheelOffset * 2.0f, -m_fCompressionLimit, m_fExtensionLimit);

    return true;
}

// match: 0x017D41E0
Sniper2_Vehicle_BoneDataModifier_Tracks::Sniper2_Vehicle_BoneDataModifier_Tracks(const Sniper2_ClientEntity_Vehicle &xOwnerVehicle, Asura_Animation *pxAnimation)
    : Sniper2_Vehicle_BoneDataModifier(xOwnerVehicle, pxAnimation),
      m_xElementList(NULL),
      m_iLeastBoneIndex(0x7FFFFFFF),
      m_iGreatestBoneIndex(-1)
{
}
// match: 0x017D42F0
Sniper2_Vehicle_BoneDataModifier_Tracks::~Sniper2_Vehicle_BoneDataModifier_Tracks()
{

    Asura_Collection_LinkedList<Sniper2_Vehicle_BoneDataModifier_TracksElement *>::Iterator xIterator = m_xElementList.GetBegin();
    while (!xIterator.IsDone()) {

        Sniper2_Vehicle_BoneDataModifier_TracksElement *pxElement = xIterator.GetData();
        m_xElementList.Erase(xIterator);
        delete pxElement;
    }
}
// match: 0x017D4450
void Sniper2_Vehicle_BoneDataModifier_Tracks::AddSingleWheel(int iWheelBone)
{

    Sniper2_Vehicle_BoneDataModifier_TracksSingleWheel *pxElement = new Sniper2_Vehicle_BoneDataModifier_TracksSingleWheel(*this, m_pxAnimation, iWheelBone);

    if (pxElement != NULL) {

        m_xElementList.PushBack(pxElement);

        m_iLeastBoneIndex = Asura_Maths::Min<int>(m_iLeastBoneIndex, iWheelBone);
        m_iGreatestBoneIndex = Asura_Maths::Max<int>(m_iGreatestBoneIndex, iWheelBone);
    }
}

// match: 0x017D4570
void Sniper2_Vehicle_BoneDataModifier_Tracks::AddPairedWheel(int iLinkBone, int iFrontWheelBone, int iBackWheelBone, bool bRightSideTrack)
{

    Sniper2_Vehicle_BoneDataModifier_TracksPairedWheel *pxElement = new Sniper2_Vehicle_BoneDataModifier_TracksPairedWheel(
        *this, m_pxAnimation,
        iLinkBone, iFrontWheelBone, iBackWheelBone, bRightSideTrack);

    if (pxElement != NULL) {

        m_xElementList.PushBack(pxElement);

        m_iLeastBoneIndex = Asura_Maths::Min<int>(m_iLeastBoneIndex, iFrontWheelBone);
        m_iLeastBoneIndex = Asura_Maths::Min<int>(m_iLeastBoneIndex, iBackWheelBone);
        m_iGreatestBoneIndex = Asura_Maths::Max<int>(m_iGreatestBoneIndex, iFrontWheelBone);
        m_iGreatestBoneIndex = Asura_Maths::Max<int>(m_iGreatestBoneIndex, iBackWheelBone);
    }
}
// match: 0x017D46E0
void Sniper2_Vehicle_BoneDataModifier_Tracks::UpdateBoneData(const int iFirstBone, const int iLastBone)
{
    ASURA_CPU_PROFILE_START(41, "Vehicle \"IK\" Update");
    Asura_Animation_BoneDataModifier::UpdateBoneData(iFirstBone, iLastBone);

    if (iFirstBone <= m_iGreatestBoneIndex && m_iLeastBoneIndex <= iLastBone) {


        Asura_Collection_LinkedList<Sniper2_Vehicle_BoneDataModifier_TracksElement *>::Iterator xIterator = m_xElementList.GetBegin();
        unsigned int uCurrentIndex = 0u;
        while (!xIterator.IsDone()) {

            Sniper2_Vehicle_BoneDataModifier_TracksElement *pxElement = xIterator.GetData();
            xIterator.Next();

            if (pxElement != NULL) {

                pxElement->UpdateGroundPosition((uCurrentIndex & 1) == (Asura_Timers::GetFrameNumber() & 1));
            }
            uCurrentIndex++;
        }

        xIterator = m_xElementList.GetBegin();
        Sniper2_Vehicle_BoneDataModifier_TracksElement *pxPrevious = NULL;
        Sniper2_Vehicle_BoneDataModifier_TracksElement *pxNext = NULL;
        while (!xIterator.IsDone()) {

            Sniper2_Vehicle_BoneDataModifier_TracksElement *pxElement = xIterator.GetData();
            xIterator.Next();
            pxNext = xIterator.IsValid() ? xIterator.GetData() : NULL;
            if (pxElement != NULL) {

                pxElement->UpdateWheelPositions(pxPrevious, pxNext);
            }
            pxPrevious = pxElement;
        }


        xIterator = m_xElementList.GetBegin();
        while (!xIterator.IsDone()) {

            Sniper2_Vehicle_BoneDataModifier_TracksElement *pxElement = xIterator.GetData();
            xIterator.Next();
            if (pxElement != NULL) {

                pxElement->ModifyBones(iFirstBone, iLastBone);
            }
        }
    }
    Asura_CPUProfile_Renderer::StopProfile(41);
}


// match: 0x017D49C0
Sniper2_Vehicle_BoneDataModifier_TracksElement::Sniper2_Vehicle_BoneDataModifier_TracksElement(const Sniper2_Vehicle_BoneDataModifier_Tracks &xOwner, Asura_Animation *pxAnimation)
    : m_xOwner(xOwner),
      m_pxAnimation(pxAnimation)
{
}


// match: 0x017D4AD0
Sniper2_Vehicle_BoneDataModifier_TracksSingleWheel::Sniper2_Vehicle_BoneDataModifier_TracksSingleWheel(const Sniper2_Vehicle_BoneDataModifier_Tracks &xOwner, Asura_Animation *pxAnimation, int iWheelBone)
    : Sniper2_Vehicle_BoneDataModifier_TracksElement(xOwner, pxAnimation),
      m_iWheelBone(iWheelBone),
      m_fTargetYOffset(0.0f),
      m_fCurrentYOffset(0.0f),
      m_fWorldspaceYPos(LargeFloat)
{
}
// match: 0x017D4CD0
void Sniper2_Vehicle_BoneDataModifier_TracksSingleWheel::UpdateGroundPosition(bool bLOSPermitted)
{
    Asura_Vector_3 xBonePos;
    if (m_pxAnimation->GetBoneLocation(m_iWheelBone, &xBonePos, NULL, true)) {

        if (m_fWorldspaceYPos != LargeFloat) {

            const float fChange = xBonePos.y - m_fWorldspaceYPos;
            const float fCompressionLimit = m_xOwner.GetCompressionLimit();
            const float fExtensionLimit = m_xOwner.GetExtensionLimit();

            m_fTargetYOffset = Asura_Maths::ClampToRange<float>(m_fTargetYOffset - fChange, -fCompressionLimit, fExtensionLimit);

            m_fCurrentYOffset = Asura_Maths::ClampToRange<float>(m_fCurrentYOffset - fChange, -fCompressionLimit, fExtensionLimit);
        }
        m_fWorldspaceYPos = xBonePos.y;
    }


    if (bLOSPermitted) {

        if (!m_xOwner.DoBoneLOSTest(m_iWheelBone, m_fTargetYOffset)) {

            m_fTargetYOffset = 0.0f;

        } else {

            m_fTargetYOffset += m_xOwner.GetResultOffset();
        }
    }
}






// match: 0x017D5000
void Sniper2_Vehicle_BoneDataModifier_TracksSingleWheel::UpdateWheelPositions(const Sniper2_Vehicle_BoneDataModifier_TracksElement *pxForwardElement, const Sniper2_Vehicle_BoneDataModifier_TracksElement *pxBackwardElement)
{
    float fFinalTarget = 0.0f;

    if (pxForwardElement != NULL) {

        fFinalTarget += pxForwardElement->GetBackRawTargetYOffset();
    }
    if (pxBackwardElement != NULL) {

        fFinalTarget += pxBackwardElement->GetFrontRawTargetYOffset();
    }
    fFinalTarget /= 2.0f;

    if (Asura_Maths::Abs(fFinalTarget) < Asura_Maths::Abs(m_fTargetYOffset)) {

        fFinalTarget = m_fTargetYOffset;
    }

    const float fMaxCompress = Asura_Timers::GetGameTimeSlice() * dbg_fWheelModifierRateOfCompression;
    const float fMaxExtend = Asura_Timers::GetGameTimeSlice() * dbg_fWheelModifierRateOfExtension;
    const float fTargetChange = fFinalTarget - m_fCurrentYOffset;
    const float fMaxChange = (fTargetChange > 0.0f) ? fMaxExtend : fMaxCompress;
    if (dbg_bInstantWheelMovement || Asura_Maths::Abs(fTargetChange) < fMaxChange) {

        m_fCurrentYOffset = fFinalTarget;

    } else {

        m_fCurrentYOffset += Asura_Maths::Sign(fTargetChange) * fMaxChange;
    }
}
// match: 0x017D52D0
void Sniper2_Vehicle_BoneDataModifier_TracksSingleWheel::ModifyBones(int iFirstBone, int iLastBone)
{
    if (iFirstBone <= m_iWheelBone && m_iWheelBone <= iLastBone && m_pxAnimation->GetSkin(0u)) {

        Asura_Vector_3 xBonePos;
        if (m_pxAnimation->GetBoneLocation(m_iWheelBone, &xBonePos, NULL, false)) {

            xBonePos.y += m_fCurrentYOffset;
            int iParentBone = m_pxAnimation->GetSkin(0u)->GetParentBoneIndex(m_iWheelBone);
            Asura_Quat xDummyQuat = Asura_Maths::IdentityQuat;

            m_pxAnimation->GetBoneRelativePositionAndOrientation(xBonePos, xDummyQuat, iParentBone, xBonePos, xDummyQuat);

            m_pxAnimation->GetTweenStore()->GetBoneData(m_iWheelBone).SetPosition(xBonePos);
        }
    }
}





// match: 0x017D54B0
Sniper2_Vehicle_BoneDataModifier_TracksPairedWheel::Sniper2_Vehicle_BoneDataModifier_TracksPairedWheel(const Sniper2_Vehicle_BoneDataModifier_Tracks &xOwner, Asura_Animation *pxAnimation, int iLinkBone, int iFrontWheelBone, int iBackWheelBone, bool bRightSideTrack)
    : Sniper2_Vehicle_BoneDataModifier_TracksElement(xOwner, pxAnimation),
      m_iLinkBone(iLinkBone),
      m_iFrontWheelBone(iFrontWheelBone),
      m_iBackWheelBone(iBackWheelBone),
      m_fFrontWheelTargetYOffset(0.0f),
      m_fBackWheelTargetYOffset(0.0f),
      m_fFrontWheelCurrentYOffset(0.0f),
      m_fBackWheelCurrentYOffset(0.0f),
      m_fLastExtremeTargetYOffset(0.0f),
      m_fTrailingWheelChangeDelay(0.0f),
      m_fLinkBoneWorldspaceYPos(LargeFloat),
      m_bWasTravellingForwards(true),
      m_bRightSideTrack(bRightSideTrack)
{
}



// match: 0x017D5720
void Sniper2_Vehicle_BoneDataModifier_TracksPairedWheel::UpdateGroundPosition(bool bLOSPermitted)
{
    Asura_Vector_3 xLinkBonePos;
    if (m_pxAnimation->GetBoneLocation(m_iLinkBone, &xLinkBonePos, NULL, true)) {

        if (m_fLinkBoneWorldspaceYPos != LargeFloat) {

            const float fChange = xLinkBonePos.y - m_fLinkBoneWorldspaceYPos;
            const float fCompressionLimit = m_xOwner.GetCompressionLimit();
            const float fExtensionLimit = m_xOwner.GetExtensionLimit();

            m_fFrontWheelTargetYOffset = Asura_Maths::ClampToRange<float>(m_fFrontWheelTargetYOffset - fChange, -fCompressionLimit, fExtensionLimit);

            m_fFrontWheelCurrentYOffset = Asura_Maths::ClampToRange<float>(m_fFrontWheelCurrentYOffset - fChange, -fCompressionLimit, fExtensionLimit);

            m_fBackWheelTargetYOffset = Asura_Maths::ClampToRange<float>(m_fBackWheelTargetYOffset - fChange, -fCompressionLimit, fExtensionLimit);

            m_fBackWheelCurrentYOffset = Asura_Maths::ClampToRange<float>(m_fBackWheelCurrentYOffset - fChange, -fCompressionLimit, fExtensionLimit);

            m_fLastExtremeTargetYOffset = Asura_Maths::ClampToRange<float>(m_fLastExtremeTargetYOffset - fChange, -fCompressionLimit, fExtensionLimit);
        }
        m_fLinkBoneWorldspaceYPos = xLinkBonePos.y;
    }

    const float fForwardVelocity = GetVelocity();
    const bool bForwardMovement = fForwardVelocity > 0.0f;

    int iBoneToTest = m_iLinkBone;
    if (fForwardVelocity != 0.0f) {

        iBoneToTest = bForwardMovement ? m_iFrontWheelBone : m_iBackWheelBone;
    }

    float fLinkBoneOffset = 0.0f;
    if (bLOSPermitted) {

        m_xOwner.DoBoneLOSTest(iBoneToTest, fLinkBoneOffset);
        fLinkBoneOffset += m_xOwner.GetResultOffset();

    } else {

        fLinkBoneOffset = bForwardMovement ? m_fFrontWheelTargetYOffset : m_fBackWheelTargetYOffset;
    }

    if (fForwardVelocity == 0.0f) {


        m_fFrontWheelTargetYOffset = fLinkBoneOffset;
        m_fBackWheelTargetYOffset = fLinkBoneOffset;
        m_fLastExtremeTargetYOffset = fLinkBoneOffset;
        m_fTrailingWheelChangeDelay = 0.0f;
        m_bWasTravellingForwards = true;

    } else {

        if (bForwardMovement != m_bWasTravellingForwards) {


            m_fFrontWheelTargetYOffset = fLinkBoneOffset;
            m_fBackWheelTargetYOffset = fLinkBoneOffset;
            m_fLastExtremeTargetYOffset = fLinkBoneOffset;
            m_fTrailingWheelChangeDelay = 0.0f;
            m_bWasTravellingForwards = bForwardMovement;

        } else {

            float fDelay = dbg_fTrailingWheelDelayTime;

            Asura_Vector_3 xFrontBonePos;
            Asura_Vector_3 xBackBonePos;

            if (m_pxAnimation->GetBoneLocation(m_iFrontWheelBone, &xFrontBonePos, NULL, false) && m_pxAnimation->GetBoneLocation(m_iBackWheelBone, &xBackBonePos, NULL, false)) {

                const float fForwardOffset = xFrontBonePos.z - xBackBonePos.z;
                if (fForwardOffset > 0.001f) {

                    fDelay = Asura_Maths::Abs(fForwardVelocity / fForwardOffset);
                }
            }


            float &fLeadingTarget = bForwardMovement ? m_fFrontWheelTargetYOffset : m_fBackWheelTargetYOffset;

            float &fTrailingTarget = bForwardMovement ? m_fBackWheelTargetYOffset : m_fFrontWheelTargetYOffset;

            if (m_fTrailingWheelChangeDelay <= 0.0f && Asura_Maths::Abs(fLeadingTarget - fLinkBoneOffset) > 0.001f) {

                m_fLastExtremeTargetYOffset = fLinkBoneOffset;
                m_fTrailingWheelChangeDelay = fDelay;

            } else
            if ((m_fLastExtremeTargetYOffset - fLinkBoneOffset) * Asura_Maths::Sign(m_fLastExtremeTargetYOffset) > dbg_fEarlyExtremeChangeAmount) {

                fTrailingTarget = m_fLastExtremeTargetYOffset;
                m_fLastExtremeTargetYOffset = fLinkBoneOffset;
                m_fTrailingWheelChangeDelay = fDelay;

            } else {

                if (Asura_Maths::Abs(m_fLastExtremeTargetYOffset) < Asura_Maths::Abs(fLinkBoneOffset)) {

                    m_fLastExtremeTargetYOffset = fLinkBoneOffset;
                }

                m_fTrailingWheelChangeDelay -= Asura_Timers::GetGameTimeSlice();
                if (m_fTrailingWheelChangeDelay <= 0.0f) {

                    fTrailingTarget = m_fLastExtremeTargetYOffset;
                    m_fTrailingWheelChangeDelay = 0.0f;
                }
            }

            fLeadingTarget = fLinkBoneOffset;
        }
    }
}


// match: 0x017D5FA0
void Sniper2_Vehicle_BoneDataModifier_TracksPairedWheel::UpdateWheelPositions(const Sniper2_Vehicle_BoneDataModifier_TracksElement *pxForwardElement, const Sniper2_Vehicle_BoneDataModifier_TracksElement *pxBackwardElement)
{
    float fFrontFinalTarget = 0.0f;
    fFrontFinalTarget += m_fBackWheelTargetYOffset;
    if (pxForwardElement != NULL) {

        fFrontFinalTarget += pxForwardElement->GetBackRawTargetYOffset();
    }
    fFrontFinalTarget /= 2.0f;

    if (Asura_Maths::Abs(fFrontFinalTarget) < Asura_Maths::Abs(m_fFrontWheelTargetYOffset)) {

        fFrontFinalTarget = m_fFrontWheelTargetYOffset;
    }

    const float fMaxCompress = Asura_Timers::GetGameTimeSlice() * dbg_fWheelModifierRateOfCompression;
    const float fMaxExtend = Asura_Timers::GetGameTimeSlice() * dbg_fWheelModifierRateOfExtension;
    const float fFrontTargetChange = fFrontFinalTarget - m_fFrontWheelCurrentYOffset;
    float fMaxChange = (fFrontTargetChange > 0.0f) ? fMaxExtend : fMaxCompress;
    if (dbg_bInstantWheelMovement || Asura_Maths::Abs(fFrontTargetChange) < fMaxChange) {

        m_fFrontWheelCurrentYOffset = fFrontFinalTarget;

    } else {

        m_fFrontWheelCurrentYOffset += Asura_Maths::Sign(fFrontTargetChange) * fMaxChange;
    }

    float fBackFinalTarget = 0.0f;
    fBackFinalTarget += m_fFrontWheelTargetYOffset;
    if (pxBackwardElement != NULL) {

        fBackFinalTarget += pxBackwardElement->GetFrontRawTargetYOffset();
    }
    fBackFinalTarget /= 2.0f;

    if (Asura_Maths::Abs(fBackFinalTarget) < Asura_Maths::Abs(m_fBackWheelTargetYOffset)) {

        fBackFinalTarget = m_fBackWheelTargetYOffset;
    }

    const float fBackTargetChange = fBackFinalTarget - m_fBackWheelCurrentYOffset;
    fMaxChange = (fBackTargetChange > 0.0f) ? fMaxExtend : fMaxCompress;
    if (dbg_bInstantWheelMovement || Asura_Maths::Abs(fBackTargetChange) < fMaxChange) {

        m_fBackWheelCurrentYOffset = fBackFinalTarget;

    } else {

        m_fBackWheelCurrentYOffset += Asura_Maths::Sign(fBackTargetChange) * fMaxChange;
    }
}
// match: 0x017D6300
void Sniper2_Vehicle_BoneDataModifier_TracksPairedWheel::ModifyBones(int iFirstBone, int iLastBone)
{
    if (m_pxAnimation->GetSkin(0u)) {

        if (iFirstBone <= m_iFrontWheelBone && m_iFrontWheelBone <= iLastBone) {

            Asura_Vector_3 xBonePos;
            if (m_pxAnimation->GetBoneLocation(m_iFrontWheelBone, &xBonePos, NULL, false)) {

                xBonePos.y += m_fFrontWheelCurrentYOffset;
                int iParentBone = m_pxAnimation->GetSkin(0u)->GetParentBoneIndex(m_iFrontWheelBone);
                Asura_Quat xDummyQuat = Asura_Maths::IdentityQuat;

                m_pxAnimation->GetBoneRelativePositionAndOrientation(xBonePos, xDummyQuat, iParentBone, xBonePos, xDummyQuat);

                m_pxAnimation->GetTweenStore()->GetBoneData(m_iFrontWheelBone).SetPosition(xBonePos);
            }
        }

        if (iFirstBone <= m_iBackWheelBone && m_iBackWheelBone <= iLastBone) {

            Asura_Vector_3 xBonePos;
            if (m_pxAnimation->GetBoneLocation(m_iBackWheelBone, &xBonePos, NULL, false)) {

                xBonePos.y += m_fBackWheelCurrentYOffset;
                int iParentBone = m_pxAnimation->GetSkin(0u)->GetParentBoneIndex(m_iBackWheelBone);
                Asura_Quat xDummyQuat = Asura_Maths::IdentityQuat;

                m_pxAnimation->GetBoneRelativePositionAndOrientation(xBonePos, xDummyQuat, iParentBone, xBonePos, xDummyQuat);

                m_pxAnimation->GetTweenStore()->GetBoneData(m_iBackWheelBone).SetPosition(xBonePos);
            }
        }
    }
}
// match: 0x017D6620
float Sniper2_Vehicle_BoneDataModifier_TracksPairedWheel::GetVelocity() const
{

    return m_bRightSideTrack ? m_xOwner.GetOwnerVehicle().GetRightSideVelocity() : m_xOwner.GetOwnerVehicle().GetLeftSideVelocity();
}
