#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData_Animation.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData_OrientationInterpolation.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData_PositionInterpolation.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_Hierarchy.h"
#include "Rendering/Asura_Skin_Instance.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Debugging/Asura_DebugText.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"


























// data: 0x01A2DB3C
static float dbg_fMoveTimeScale = -1.0f;
// data: 0x01A2DB40
static unsigned int dbg_uNumSingularityAxisChecks = 8;
// data: 0x01A2DB44
static float dbg_fSingularityAxisMinAngleThreshold = 0.001f;
// data: 0x01A2DB48
static float dbg_fSingularityAxisMaxAngleThreshold = 3.14f;
// data: 0x01A2DB4C
static float dbg_fMoveDebugRenderPositionAxisSize = 0.375f;
// data: 0x01A2DB50
static float dbg_fMoveDebugRenderPositionCrosshairSize = 0.25f;
// data: 0x01A2DB54
static float dbg_fMoveDebugRenderOrientationArrowSize = 0.5f;
// data: 0x01A2DB58
static bool dbg_bMoveDebugRenderAnimation = true;
// data: 0x01A2DB59
static bool dbg_bMoveDebugRenderOrientationInterpolation = true;
// data: 0x01A2DB5A
static bool dbg_bMoveDebugRenderPositionInterpolation = true;
// data: 0x01A2DB5C
static unsigned int dbg_auMoveDebugRenderGuids[2] = { ASURA_GUID_UNREGISTERED, ASURA_GUID_UNREGISTERED };
// data: 0x01A2DB64
static unsigned int dbg_auMoveDebugRenderDebugTextInitialColumns[2] = { 5, 10 };
// data: 0x01A2DB6C
static unsigned int dbg_auMoveDebugRenderDebugTextInitialRows[2] = { 1, 1 };



































// match: 0x00E576C0
bool Asura_Move::StartAnimation()
{

    if (m_pxAnimationData == NULL) {

        return false;

    } else if (IsReadyToStart(*m_pxAnimationData)) {

        Asura_ClientEntity_PhysicalObject &xOwner = m_xParentSystem.GetOwner();

        Asura_Skin_Instance &xShapeInstance = xOwner.GetSkinInstance();
        Asura_Animation *pxAnimation = xShapeInstance.GetAnimation();

        if (pxAnimation == NULL) {

            ASURA_ASSERT(false, "Cannot find the animation for the owner of this move.");
            return false;

        } else {


            if (m_pxAnimationData->Start(m_bLoopAtEnd, *pxAnimation)) {

                Asura_Quat xLSMOInitialOrientation;
                Asura_AVector3 xLSMOInitialPosition;

                Asura_Quat xLSMOFinalOrientation;
                Asura_AVector3 xLSMOFinalPosition;


                if (!m_pxAnimationData->CalculateMovementOffset(0.0f, &xLSMOInitialPosition, &xLSMOInitialOrientation)) {

                    xLSMOInitialOrientation.Identity();
                    xLSMOInitialPosition.Zero();
                }

                if (!m_pxAnimationData->CalculateMovementOffset(1.0f, &xLSMOFinalPosition, &xLSMOFinalOrientation)) {

                    xLSMOFinalOrientation.Identity();
                    xLSMOFinalPosition.Zero();
                }

                m_xParentSystem.SetLSMOInitialOrientation(xLSMOInitialOrientation);
                m_xParentSystem.SetLSMOInitialPosition(xLSMOInitialPosition);

                m_xParentSystem.SetLSMOFinalOrientation(xLSMOFinalOrientation);
                m_xParentSystem.SetLSMOFinalPosition(xLSMOFinalPosition);
                return true;

            } else {

                Abort();
                return false;
            }
        }

    } else {

        return false;
    }
}










// match: 0x00E57D30
bool Asura_Move::UpdateAnimation(const float fTimeStep)
{

    if (m_pxAnimationData == NULL) {

        return false;

    } else {

        Asura_MoveData::State eCurrentState = m_pxAnimationData->GetState();

        switch (eCurrentState) {

        case Asura_MoveData::WAITING:
        {
            return true;
        }

        case Asura_MoveData::STARTING:
        case Asura_MoveData::UPDATING:
        {
            if (m_pxAnimationData->Update(fTimeStep)) {

                Asura_AVector3 xLSMOPosition;
                Asura_Quat xLSMOOrientation;



                Asura_AVector3 *pxLSMOPosition = (m_pxPositionInterpolationData && m_pxPositionInterpolationData->GetMovementOffsetOperation()) ? &xLSMOPosition : NULL;


                Asura_Quat *pxLSMOOrientation = (m_pxOrientationInterpolationData && m_pxOrientationInterpolationData->GetMovementOffsetOperation()) ? &xLSMOOrientation : NULL;


                if (pxLSMOOrientation || pxLSMOPosition) {

                    const float fParametricTime = m_pxAnimationData->GetParametricTimer();

                    if (m_pxAnimationData->CalculateMovementOffset(fParametricTime, pxLSMOPosition, pxLSMOOrientation)) {

                        if (pxLSMOOrientation) {

                            m_xParentSystem.SetLSMOCurrentOrientation(xLSMOOrientation);
                        }

                        if (pxLSMOPosition) {

                            m_xParentSystem.SetLSMOCurrentPosition(xLSMOPosition);
                        }
                    }
                }

                return true;

            } else {

                return false;
            }
        }

        case Asura_MoveData::FINISHED:
        {
            return false;
        }

        default:
        {
            ASURA_ASSERT(false, "Unexpected state for the animation in this move.");
            return false;
        }
        }
    }
}










// match: 0x00E58210
void Asura_Move::FinishAnimation()
{
    if (m_pxAnimationData) {

        Asura_AVector3 xLSMOPosition;
        Asura_Quat xLSMOOrientation;



        Asura_AVector3 *pxLSMOPosition = (m_pxPositionInterpolationData && m_pxPositionInterpolationData->GetMovementOffsetOperation()) ? &xLSMOPosition : NULL;


        Asura_Quat *pxLSMOOrientation = (m_pxOrientationInterpolationData && m_pxOrientationInterpolationData->GetMovementOffsetOperation()) ? &xLSMOOrientation : NULL;

        m_pxAnimationData->Finish();

        if (pxLSMOOrientation) {

            m_xParentSystem.GetLSMOFinalOrientation(xLSMOOrientation);
            m_xParentSystem.SetLSMOCurrentOrientation(xLSMOOrientation);
        }

        if (pxLSMOPosition) {

            m_xParentSystem.GetLSMOFinalPosition(xLSMOPosition);
            m_xParentSystem.SetLSMOCurrentPosition(xLSMOPosition);
        }
    }
}









// match: 0x00E58450
void Asura_Move::ResetAnimation()
{
    if (m_pxAnimationData) {

        m_pxAnimationData->Reset();
        m_pxAnimationData = NULL;
    }
}









// match: 0x00E584D0
bool Asura_Move::StartOrientationInterpolation()
{
    if (m_pxOrientationInterpolationData == NULL) {

        return false;

    } else if (IsReadyToStart(*m_pxOrientationInterpolationData)) {

        Asura_Quat xCurrentOrientation;

        m_xParentSystem.GetCurrentMoveOrientation(xCurrentOrientation);
        return m_pxOrientationInterpolationData->Start(xCurrentOrientation, *this);

    } else {

        return false;
    }
}










// match: 0x00E58630
bool Asura_Move::UpdateOrientationInterpolation(const float fTimeStep)
{
    if (m_pxOrientationInterpolationData == NULL) {

        if (m_pxAnimationData) {

            Asura_AVector3 xAxis;
            float fAngle;

            if (m_pxAnimationData->CalculateAngularVelocity(xAxis, fAngle)) {

                m_xParentSystem.UpdateMoveOrientationFromAngularVelocity(fTimeStep, xAxis, fAngle, false);
            }
        }

        return false;

    } else {

        Asura_MoveData::State eCurrentState = m_pxOrientationInterpolationData->GetState();

        switch (eCurrentState) {

        case Asura_MoveData::WAITING:
        {
            return true;
        }

        case Asura_MoveData::STARTING:
        case Asura_MoveData::UPDATING:
        case Asura_MoveData::FINISHED:
        {

            Asura_Quat xCurrentOrientation;

            const bool bUpdating = CalculateOrientation(fTimeStep, xCurrentOrientation);

            m_xParentSystem.SetCurrentMoveOrientation(xCurrentOrientation);
            return bUpdating;
        }

        default:
        {
            ASURA_ASSERT(false, "Unexpected state for the orientation-interpolation in this move.");
            return false;
        }
        }
    }
}










// match: 0x00E58900
void Asura_Move::FinishOrientationInterpolation()
{
    if (m_pxOrientationInterpolationData) {

        m_pxOrientationInterpolationData->Finish();
    }
}









// match: 0x00E58960
void Asura_Move::ResetOrientationInterpolation()
{
    if (m_pxOrientationInterpolationData) {

        SetOrientationUsage(ORIENTATION_NOT_USED);
        m_pxOrientationInterpolationData->Reset();
        m_pxOrientationInterpolationData = NULL;
    }
}









// match: 0x00E58A50
bool Asura_Move::StartPositionInterpolation()
{
    if (m_pxPositionInterpolationData == NULL) {

        return false;

    } else if (IsReadyToStart(*m_pxPositionInterpolationData)) {

        Asura_AVector3 xCurrentPosition;

        m_xParentSystem.GetCurrentMovePosition(xCurrentPosition);
        return m_pxPositionInterpolationData->Start(xCurrentPosition);

    } else {

        return false;
    }
}










// match: 0x00E58CC0
bool Asura_Move::UpdatePositionInterpolation(const float fTimeStep)
{
    if (m_pxPositionInterpolationData == NULL) {


        Asura_AVector3 xCurrentVelocity;

        const bool bUpdating = CalculateVelocity(fTimeStep, xCurrentVelocity);

        m_xParentSystem.UpdateMovePositionFromVelocity(fTimeStep, xCurrentVelocity, true);
        return bUpdating;

    } else {

        Asura_MoveData::State eCurrentState = m_pxPositionInterpolationData->GetState();

        switch (eCurrentState) {

        case Asura_MoveData::WAITING:
        {
            return true;
        }

        case Asura_MoveData::STARTING:
        case Asura_MoveData::UPDATING:
        case Asura_MoveData::FINISHED:
        {
            if (GetPositionUsage() == POSITION_SET_FROM_VELOCITY) {

                Asura_AVector3 xCurrentVelocity;

                const bool bUpdating = CalculateVelocity(fTimeStep, xCurrentVelocity);

                m_xParentSystem.UpdateMovePositionFromVelocity(fTimeStep, xCurrentVelocity, true);
                return bUpdating;

            } else {

                Asura_AVector3 xCurrentPosition;

                const bool bUpdating = CalculatePosition(fTimeStep, xCurrentPosition);

                m_xParentSystem.UpdateMoveVelocityFromPosition(fTimeStep, xCurrentPosition, true);
                return bUpdating;
            }
        }

        default:
        {
            ASURA_ASSERT(false, "Unexpected state for the position-interpolation in this move.");
            return false;
        }
        }
    }
}










// match: 0x00E58FA0
void Asura_Move::FinishPositionInterpolation()
{
    if (m_pxPositionInterpolationData && m_pxPositionInterpolationData->IsUpdating()) {

        m_pxPositionInterpolationData->Finish();
    }
}









// match: 0x00E590B0
void Asura_Move::ResetPositionInterpolation()
{
    if (m_pxPositionInterpolationData) {

        SetPositionUsage(POSITION_NOT_USED);
        m_pxPositionInterpolationData->Reset();
        m_pxPositionInterpolationData = NULL;
    }
}



// match: 0x00E591A0
void Asura_Move::SetParentSystemLSMOFinalOrientation(const Asura_Quat &xLSMOFinalOri)
{
    m_xParentSystem.SetLSMOFinalOrientation(xLSMOFinalOri);
}
// match: 0x00E59200
void Asura_Move::SetParentSystemLSMOFinalPosition(const Asura_AVector3 &xLSMOFinalPos)
{
    m_xParentSystem.SetLSMOFinalPosition(xLSMOFinalPos);
}











// match: 0x00E59260
void Asura_Move::InitialiseAnimation(Asura_MoveData_Animation &xAnimationData, Asura_AVector3 *pxSingularityAxis)
{

    m_pxAnimationData = &xAnimationData;
    xAnimationData.SetParentMove(this);


    if (pxSingularityAxis) {

        const Asura_Hierarchy_Anim *pxHierarchyAnim = xAnimationData.GetHierarchyAnim();

        if (pxHierarchyAnim == NULL) {

            ASURA_ASSERT(false, "Cannot find animation to calculate hint-axis for.");

        } else {

            const int iMovementBoneIndex = pxHierarchyAnim->GetMovementBoneIndex();
            float fParamtericDifference = 0.5f;
            float fParametricTime = 1.0f;
            float fAngle;

            Asura_Quat xInitialOrientation;
            Asura_Quat xInverseInitialOrientation;


            pxHierarchyAnim->GetRelativeBonePosition(iMovementBoneIndex, 0.0f, NULL, &xInitialOrientation, NULL);

            xInverseInitialOrientation = xInitialOrientation;
            xInverseInitialOrientation.Invert();


            for (unsigned int u = 0; u < dbg_uNumSingularityAxisChecks; ++u, fParamtericDifference *= 0.5f) {

                Asura_Quat xCurrentOrientation;
                Asura_Quat xOrientationDifference;


                pxHierarchyAnim->GetRelativeBonePosition(iMovementBoneIndex, fParametricTime, NULL, &xCurrentOrientation, NULL);

                xOrientationDifference = xCurrentOrientation * xInverseInitialOrientation;
                fAngle = xOrientationDifference.ToRotation(*pxSingularityAxis);

                if (Asura_Maths::Abs(fAngle) <= dbg_fSingularityAxisMinAngleThreshold) {

                    fParametricTime += fParamtericDifference;

                } else if (Asura_Maths::Abs(fAngle) >= dbg_fSingularityAxisMaxAngleThreshold) {

                    fParametricTime -= fParamtericDifference;

                } else {


                    return;
                }
            }


            ASURA_ASSERT(false, "Cannot calculate a singularity-axis for this animation - initialising to zero.");
            pxSingularityAxis->Zero();
        }
    }
}










// match: 0x00E59730
void Asura_Move::InitialiseOrientationInterpolation(Asura_MoveData_OrientationInterpolation &xOrientationInterpolationData)
{

    m_pxOrientationInterpolationData = &xOrientationInterpolationData;
    xOrientationInterpolationData.SetParentMove(this);

    SetOrientationUsage(ORIENTATION_SET_DIRECTLY);
}










// match: 0x00E597A0
void Asura_Move::InitialisePositionInterpolation(Asura_MoveData_PositionInterpolation &xPositionInterpolationData)
{

    m_pxPositionInterpolationData = &xPositionInterpolationData;
    xPositionInterpolationData.SetParentMove(this);

    SetPositionUsage(POSITION_SET_DIRECTLY);
}










// match: 0x00E59810
void Asura_Move::CheckStatesToStart()
{

    StartAnimation();
    StartOrientationInterpolation();
    StartPositionInterpolation();
}










// match: 0x00E59890
void Asura_Move::UpdateStates(const float fTimeStep)
{



    if (!UpdateAnimation(fTimeStep)) {

        FinishAnimation();
    }

    if (!UpdateOrientationInterpolation(fTimeStep)) {

        FinishOrientationInterpolation();
    }

    if (!UpdatePositionInterpolation(fTimeStep)) {

        FinishPositionInterpolation();
    }
}










// match: 0x00E59990
void Asura_Move::Reset()
{

    ResetAnimation();

    ResetOrientationInterpolation();

    ResetPositionInterpolation();
}










// match: 0x00E59A00
bool Asura_Move::Start(const Asura_Msg_Move *pxStartMsg)
{

    m_bFinished = false;

    Asura_ClientEntity_PhysicalObject &xOwner = m_xParentSystem.GetOwner();


    m_xParentSystem.SetLSMOInitialOrientation(Asura_Maths::IdentityQuat);
    m_xParentSystem.SetLSMOFinalOrientation(Asura_Maths::IdentityQuat);

    m_xParentSystem.SetLSMOInitialPosition(Asura_Maths::ZeroAVector3);
    m_xParentSystem.SetLSMOFinalPosition(Asura_Maths::ZeroAVector3);


    m_pxPrevMove = m_xParentSystem.GetCurrentMove();


    if (m_pxPrevMove) {

        if (m_pxPrevMove->ShouldNextMoveIgnoreMovePos()) {

            const Asura_Vector_3 &xCurrentPosition = xOwner.GetCurrentPosition();
            Asura_Vector_3 xCurrentVelocity;
            xOwner.GetCurrentVelocity(xCurrentVelocity);

            m_xParentSystem.SetCurrentMovePosition(xCurrentPosition);
            m_xParentSystem.SetCurrentMoveVelocity(xCurrentVelocity);

            m_xParentSystem.SetInitialMovePosition(xCurrentPosition);
            m_xParentSystem.SetInitialMoveVelocity(xCurrentVelocity);
        }

        if (m_pxPrevMove->ShouldNextMoveIgnoreMoveOri()) {

            const Asura_Matrix_3x3 &xCurrentOrientation = xOwner.GetCurrentOrientation();

            m_xParentSystem.SetCurrentMoveOrientation(xCurrentOrientation);
            m_xParentSystem.SetInitialMoveOrientation(xCurrentOrientation);
        }

    } else {

        const Asura_Matrix_3x3 &xCurrentOrientation = xOwner.GetCurrentOrientation();
        const Asura_Vector_3 &xCurrentPosition = xOwner.GetCurrentPosition();

        Asura_Vector_3 xCurrentVelocity;


        xOwner.GetCurrentVelocity(xCurrentVelocity);

        m_xParentSystem.SetCurrentMoveOrientation(xCurrentOrientation);
        m_xParentSystem.SetCurrentMovePosition(xCurrentPosition);
        m_xParentSystem.SetCurrentMoveVelocity(xCurrentVelocity);

        m_xParentSystem.SetInitialMoveOrientation(xCurrentOrientation);
        m_xParentSystem.SetInitialMovePosition(xCurrentPosition);
        m_xParentSystem.SetInitialMoveVelocity(xCurrentVelocity);
    }

    UpdateFrameStamp();
    return true;
}












// match: 0x00E5A220
void Asura_Move::SendStartMsg()
{
    if (!m_bSuppressStartMessage) {

        Asura_Message *pxMessage = CreateStartMsg();
        if (pxMessage) {

            WriteToStartMsg(pxMessage);

            const unsigned int uOwnerGuid = m_xParentSystem.GetOwnerGuid();
            pxMessage->SetToGuid(uOwnerGuid);
            pxMessage->SetFromGuid(uOwnerGuid);
            pxMessage->UseGuaranteedDelivery();

            Asura_Network::Send(pxMessage, true, true);
        }
    }
}













// match: 0x00E5A310
Asura_Message *Asura_Move::CreateStartMsg() const
{
    return Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Asura_Msg_Move), 0, NULL);
}













// match: 0x00E5A370
void Asura_Move::WriteToStartMsg(Asura_Message *pxMessage) const
{
    Asura_Msg_Move *pxData = static_cast<Asura_Msg_Move *>(pxMessage->GetData());
    if (pxData) {

        pxData->ClearFlags();
        pxData->SetMoveID(m_uHash);
        pxData->SetIgnoredByOwner(true);
    }
}












// match: 0x00E5A4A0
Asura_Move *Asura_Move::Update()
{
    const float fTimeStep = Asura_Timers::GetGameTimeSlice();



    if (dbg_fMoveTimeScale >= 0.0f) {

        Asura_Timers::SetGameTimeScale(dbg_fMoveTimeScale);
    }



    CheckStatesToStart();
    UpdateStates(fTimeStep);

    bool bHasFinished = HasFinished();


    Asura_Move *pxNextMove = GetInterruptingInitialMove();
    if (m_bAlwaysCheckNextMoves || bHasFinished || pxNextMove) {

        if (pxNextMove == NULL) { pxNextMove = GetNextMove(); }




        if (!m_bFinished && bHasFinished) {

            Finish();
        }


        if (pxNextMove == NULL) {

            if (m_bLoopAtEnd || (m_bAlwaysCheckNextMoves && !bHasFinished)) {


                return this;

            } else {


                return NULL;
            }

        } else {

            if (m_bLoopAtEnd) {



                Abort();

            } else if (!bHasFinished) {


                Finish();
            }


            if (pxNextMove->Start(NULL)) {

                pxNextMove->SendStartMsg();
                return pxNextMove;

            } else {

                return NULL;
            }
        }

    } else {


        if (m_fStationaryTimer > 0.0f) {

            Asura_AVector3 xPreviousPosition;
            Asura_AVector3 xCurrentPosition;
            Asura_AVector3 xCurrentVelocity;

            m_xParentSystem.GetCurrentMoveVelocity(xCurrentVelocity);
            m_xParentSystem.GetCurrentMovePosition(xCurrentPosition);
            m_xParentSystem.GetPreviousMovePosition(xPreviousPosition);

            if (xCurrentPosition.ApproximatelyEquals(xPreviousPosition, m_fStationaryEpsilon) && !xCurrentVelocity.ApproximatelyEquals(Asura_Maths::ZeroAVector3)) {

                if (m_xParentSystem.UpdateStationaryTimer(fTimeStep, m_fStationaryTimer)) {

                    return this;

                } else {

                    Abort();
                    return NULL;
                }

            } else {

                m_xParentSystem.ResetStationaryTimer();
                return this;
            }

        } else {

            return this;
        }
    }
}






// match: 0x00E5AB20
void Asura_Move::SetDebugRenderGuid(unsigned int uGuid, int iIndex)
{

    dbg_auMoveDebugRenderGuids[iIndex] = uGuid;

}








// match: 0x00E5AB60
void Asura_Move::Render() const
{

    Asura_ClientEntity_PhysicalObject &xOwner = m_xParentSystem.GetOwner();

    const unsigned int uOwnerGuid = m_xParentSystem.GetOwnerGuid();
    int iDebugGuidToRenderIndex = -1;

    for (int i = 0; i < 2; ++i) {

        if (uOwnerGuid == dbg_auMoveDebugRenderGuids[i]) {

            iDebugGuidToRenderIndex = i;
        }
    }

    if (iDebugGuidToRenderIndex >= 0) {


        unsigned int uRow = dbg_auMoveDebugRenderDebugTextInitialRows[iDebugGuidToRenderIndex];
        unsigned int uColumn = dbg_auMoveDebugRenderDebugTextInitialColumns[iDebugGuidToRenderIndex];


        Asura_Vector_3 xWSInitialPosition;
        Asura_Vector_3 xWSCurrentPosition;
        Asura_Vector_3 xWSFinalPosition;
        Asura_Vector_3 xWSMOCurrentPosition;
        Asura_Vector_3 xWSMOFinalPosition;
        Asura_Vector_3 xWSActualPosition;

        Asura_Matrix_3x3 xWSInitialOrientation;
        Asura_Matrix_3x3 xWSCurrentOrientation;
        Asura_Matrix_3x3 xWSFinalOrientation;
        Asura_Matrix_3x3 xWSMOCurrentOrientation;
        Asura_Matrix_3x3 xWSMOFinalOrientation;
        Asura_Matrix_3x3 xWSActualOrientation;



        Asura_DebugText::AddTextBlock(uRow, uColumn, 0xFFFFFFFF, 0, "GUID: %d, move: \"%s\"", m_xParentSystem.GetOwnerGuid(), GetName());
        uColumn++;



        if (dbg_bMoveDebugRenderAnimation && m_pxAnimationData) {


            const Asura_AnimationController_Animation *pxAnimationController = m_pxAnimationData->GetAnimationController();

            if (pxAnimationController) {

                Asura_MoveData::State eState = m_pxAnimationData->GetState();
                const float fDuration = pxAnimationController->GetDuration();
                const float fParametricTimer = pxAnimationController->GetParametricTimer();
                const float fTimer = fParametricTimer * fDuration;

                Asura_DebugText::AddTextBlock(uRow, uColumn++, 0x80FFFFFF, 0, "-> Anm: State = %d, Timer = %.3f/%.3fs (%.3f)", eState, fTimer, fDuration, fParametricTimer);
            }
        }



        if (m_pxPositionInterpolationData == NULL) {

            xWSInitialPosition = xOwner.GetCurrentPosition();
            xWSCurrentPosition = xWSInitialPosition;
            xWSFinalPosition = xWSInitialPosition;

            xWSMOCurrentPosition = xWSInitialPosition;
            xWSMOFinalPosition = xWSInitialPosition;

            xWSActualPosition = xWSInitialPosition;

        } else {

            xWSInitialPosition = m_pxPositionInterpolationData->GetInitial();
            xWSCurrentPosition = m_pxPositionInterpolationData->GetCurrent();
            xWSFinalPosition = m_pxPositionInterpolationData->GetFinal();

            xWSMOCurrentPosition = m_pxPositionInterpolationData->GetMovementOffsetCurrent();
            xWSMOFinalPosition = m_pxPositionInterpolationData->GetMovementOffsetFinal();

            xWSActualPosition = m_pxPositionInterpolationData->GetActual();
        }


        if (m_pxOrientationInterpolationData == NULL) {

            xWSInitialOrientation = xOwner.GetCurrentOrientation();
            xWSCurrentOrientation = xWSInitialOrientation;
            xWSFinalOrientation = xWSInitialOrientation;

            xWSMOCurrentOrientation = xWSInitialOrientation;
            xWSMOFinalOrientation = xWSInitialOrientation;

            xWSActualOrientation = xWSInitialOrientation;

        } else {

            m_pxOrientationInterpolationData->GetInitial().ToMatrix(xWSInitialOrientation);
            m_pxOrientationInterpolationData->GetCurrent().ToMatrix(xWSCurrentOrientation);
            m_pxOrientationInterpolationData->GetFinal().ToMatrix(xWSFinalOrientation);

            m_pxOrientationInterpolationData->GetMovementOffsetCurrent().ToMatrix(xWSMOCurrentOrientation);
            m_pxOrientationInterpolationData->GetMovementOffsetFinal().ToMatrix(xWSMOFinalOrientation);

            m_pxOrientationInterpolationData->GetActual().ToMatrix(xWSActualOrientation);
        }


        if (dbg_bMoveDebugRenderPositionInterpolation && m_pxPositionInterpolationData) {


            Asura_MoveData::State eState = m_pxPositionInterpolationData->GetState();


            Asura_DebugLineRender::AddArrow(xWSInitialPosition, xWSFinalPosition, 0x40FFFF00, 0.125f, 0.0f);
            Asura_DebugLineRender::AddAxis(xWSInitialPosition, xWSInitialOrientation, dbg_fMoveDebugRenderPositionAxisSize, 0.25f);
            Asura_DebugLineRender::AddCross(xWSInitialPosition, 0x80FF0000, dbg_fMoveDebugRenderPositionCrosshairSize);
            Asura_DebugLineRender::AddAxis(xWSCurrentPosition, xWSCurrentOrientation, dbg_fMoveDebugRenderPositionAxisSize, 0.5f);
            Asura_DebugLineRender::AddCross(xWSCurrentPosition, 0x80FFFF00, dbg_fMoveDebugRenderPositionCrosshairSize);
            Asura_DebugLineRender::AddAxis(xWSFinalPosition, xWSFinalOrientation, dbg_fMoveDebugRenderPositionAxisSize, 0.25f);
            Asura_DebugLineRender::AddCross(xWSFinalPosition, 0x8000FF00, dbg_fMoveDebugRenderPositionCrosshairSize);

            if (m_pxPositionInterpolationData->GetMovementOffsetOperation()) {

                Asura_DebugLineRender::AddArrow(xWSInitialPosition, xWSMOFinalPosition, 0x40FF00FF, 0.125f, 0.0f);
                Asura_DebugLineRender::AddAxis(xWSMOCurrentPosition, xWSMOCurrentOrientation, dbg_fMoveDebugRenderPositionAxisSize, 0.5f);
                Asura_DebugLineRender::AddCross(xWSMOCurrentPosition, 0x80FF00FF, dbg_fMoveDebugRenderPositionCrosshairSize);
                Asura_DebugLineRender::AddAxis(xWSMOFinalPosition, xWSMOFinalOrientation, dbg_fMoveDebugRenderPositionAxisSize, 0.25f);
                Asura_DebugLineRender::AddCross(xWSMOFinalPosition, 0x800000FF, dbg_fMoveDebugRenderPositionCrosshairSize);
            }


            if (m_pxPositionInterpolationData->IsDurationBased()) {

                const float fTimer = m_pxPositionInterpolationData->GetTimer();
                const float fDuration = m_pxPositionInterpolationData->GetDuration();
                const float fParametricTimer = m_pxPositionInterpolationData->GetParametricTimer();

                Asura_DebugText::AddTextBlock(uRow, uColumn++, 0x80FFFFFF, 0, "-> Pos: State = %d, Timer = %.3f/%.3fs (%.3f)", eState, fTimer, fDuration, fParametricTimer);

            } else if (m_pxPositionInterpolationData->IsSpeedBased()) {

                const float fSpeed = m_pxPositionInterpolationData->GetSpeed();

                Asura_DebugText::AddTextBlock(uRow, uColumn++, 0x80FFFFFF, 0, "-> Pos: State = %d, Speed = %.3f", eState, fSpeed);
            }
        }



        if (dbg_bMoveDebugRenderOrientationInterpolation && m_pxOrientationInterpolationData) {


            Asura_MoveData::State eState = m_pxOrientationInterpolationData->GetState();

            Asura_Vector_3 xWSInitialDirection(xWSInitialOrientation.e13, xWSInitialOrientation.e23, xWSInitialOrientation.e33);
            Asura_Vector_3 xWSCurrentDirection(xWSCurrentOrientation.e13, xWSCurrentOrientation.e23, xWSCurrentOrientation.e33);
            Asura_Vector_3 xWSFinalDirection(xWSFinalOrientation.e13, xWSFinalOrientation.e23, xWSFinalOrientation.e33);

            Asura_DebugLineRender::AddArrow(xWSInitialPosition, xWSInitialPosition + xWSInitialDirection * dbg_fMoveDebugRenderOrientationArrowSize, 0x80FF0000, 0.125f, 0.0f);
            Asura_DebugLineRender::AddArrow(xWSCurrentPosition, xWSCurrentPosition + xWSCurrentDirection * dbg_fMoveDebugRenderOrientationArrowSize, 0x80FFFF00, 0.125f, 0.0f);
            Asura_DebugLineRender::AddArrow(xWSFinalPosition, xWSFinalPosition + xWSFinalDirection * dbg_fMoveDebugRenderOrientationArrowSize, 0x8000FF00, 0.125f, 0.0f);

            if (m_pxOrientationInterpolationData->GetMovementOffsetOperation()) {

                Asura_Vector_3 xWSMOCurrentDirection(xWSMOCurrentOrientation.e13, xWSMOCurrentOrientation.e23, xWSMOCurrentOrientation.e33);
                Asura_Vector_3 xWSMOFinalDirection(xWSMOFinalOrientation.e13, xWSMOFinalOrientation.e23, xWSMOFinalOrientation.e33);

                Asura_DebugLineRender::AddArrow(xWSMOCurrentPosition, xWSMOCurrentPosition + xWSMOCurrentDirection * dbg_fMoveDebugRenderOrientationArrowSize, 0x80FF00FF, 0.125f, 0.0f);
                Asura_DebugLineRender::AddArrow(xWSMOFinalPosition, xWSMOFinalPosition + xWSMOFinalDirection * dbg_fMoveDebugRenderOrientationArrowSize, 0x800000FF, 0.125f, 0.0f);
            }


            if (m_pxOrientationInterpolationData->IsDurationBased()) {

                const float fTimer = m_pxOrientationInterpolationData->GetTimer();
                const float fDuration = m_pxOrientationInterpolationData->GetDuration();
                const float fParametricTimer = m_pxOrientationInterpolationData->GetParametricTimer();

                Asura_DebugText::AddTextBlock(uRow, uColumn++, 0x80FFFFFF, 0, "-> Ori: State = %d, Timer = %.3f/%.3fs (%.3f)", eState, fTimer, fDuration, fParametricTimer);
            }
        }



        Asura_DebugLineRender::AddAxis(xWSActualPosition, xWSActualOrientation, dbg_fMoveDebugRenderPositionAxisSize, 1.0f);
    }

}










// match: 0x00E5C1E0
void Asura_Move::Abort()
{

    if (!m_bSuppressAbortMessage && m_xParentSystem.IsControlledByLocalPlayer()) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_ABORT, sizeof(Asura_Msg_Move), 0, NULL);

        if (pxMessage) {

            Asura_Msg_Move *pxData = static_cast<Asura_Msg_Move *>(pxMessage->GetData());
            const unsigned int uOwnerGuid = m_xParentSystem.GetOwnerGuid();

            if (pxData) {

                pxData->ClearFlags();
                pxData->SetMoveID(m_uHash);
                pxData->SetIgnoredByOwner(true);
            }

            pxMessage->SetToGuid(uOwnerGuid);
            pxMessage->SetFromGuid(uOwnerGuid);
            pxMessage->UseGuaranteedDelivery();

            Asura_Network::Send(pxMessage, true, true);
        }
    }

    if (m_pxAnimationData) {

        m_pxAnimationData->StopLoopedAnims();
    }


    Reset();
}










// match: 0x00E5C3D0
void Asura_Move::Finish()
{
    m_bFinished = true;


    if (!m_bSuppressFinishMessage && m_xParentSystem.IsControlledByLocalPlayer()) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_FINISHED, sizeof(Asura_Msg_Move), 0, NULL);

        if (pxMessage) {

            Asura_Msg_Move *pxData = static_cast<Asura_Msg_Move *>(pxMessage->GetData());
            const unsigned int uOwnerGuid = m_xParentSystem.GetOwnerGuid();

            if (pxData) {

                pxData->ClearFlags();
                pxData->SetMoveID(m_uHash);
                pxData->SetIgnoredByOwner(true);
            }

            pxMessage->SetToGuid(uOwnerGuid);
            pxMessage->SetFromGuid(uOwnerGuid);
            pxMessage->UseGuaranteedDelivery();

            Asura_Network::Send(pxMessage, true, true);
        }
    }

    if (m_pxAnimationData) {

        m_pxAnimationData->StopLoopedAnims();
    }


    Reset();
}











// match: 0x00E5C560
bool Asura_Move::CalculateOrientation(const float fTimeStep, Asura_Quat &xOrientation) const
{
    bool bUpdating;

    if (m_pxAnimationData == NULL || !m_pxOrientationInterpolationData->GetMovementOffsetOperation()) {


        bUpdating = m_pxOrientationInterpolationData->Update(fTimeStep);

    } else {

        Asura_Quat xWSCurrentOrientation;
        Asura_Quat xWSFinalOrientation;

        Asura_Quat xLSMOCurrentOrientation;
        Asura_Quat xLSMOFinalOrientation;


        m_xParentSystem.GetLSMOCurrentOrientation(xLSMOCurrentOrientation);
        m_xParentSystem.GetLSMOFinalOrientation(xLSMOFinalOrientation);


        bUpdating = m_pxOrientationInterpolationData->Update(fTimeStep, xLSMOCurrentOrientation, xLSMOFinalOrientation);
    }

    xOrientation = m_pxOrientationInterpolationData->GetActual();
    return bUpdating;
}













// match: 0x00E5C750
bool Asura_Move::CalculatePosition(const float fTimeStep, Asura_AVector3 &xPosition) const
{
    bool bUpdating;

    if (m_pxAnimationData == NULL || !m_pxPositionInterpolationData->GetMovementOffsetOperation()) {


        bUpdating = m_pxPositionInterpolationData->Update(fTimeStep);

    } else {

        Asura_Quat xWSCurrentOrientation;
        Asura_Quat xWSFinalOrientation;

        Asura_AVector3 xLSMOCurrentPosition;
        Asura_AVector3 xLSMOFinalPosition;


        m_xParentSystem.GetLSMOCurrentPosition(xLSMOCurrentPosition);
        m_xParentSystem.GetLSMOFinalPosition(xLSMOFinalPosition);

        if (m_pxOrientationInterpolationData == NULL) {

            m_xParentSystem.GetCurrentMoveOrientation(xWSCurrentOrientation);

            xWSFinalOrientation = xWSCurrentOrientation;

        } else {


            if (m_pxOrientationInterpolationData->GetMovementOffsetOperation() == Asura_MoveData_OrientationInterpolation::SUBTRACT_MOVEMENT_OFFSET) {

                xWSCurrentOrientation = m_pxOrientationInterpolationData->GetMovementOffsetCurrent();
                xWSFinalOrientation = m_pxOrientationInterpolationData->GetMovementOffsetFinal();

            } else {

                xWSCurrentOrientation = m_pxOrientationInterpolationData->GetCurrent();
                xWSFinalOrientation = m_pxOrientationInterpolationData->GetFinal();
            }
        }


        bUpdating = m_pxPositionInterpolationData->Update(fTimeStep, xLSMOCurrentPosition, xLSMOFinalPosition, xWSCurrentOrientation, xWSFinalOrientation);
    }

    xPosition = m_pxPositionInterpolationData->GetActual();
    return bUpdating;
}












// match: 0x00E5CAA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Move::CalculateVelocity(const float fTimeStep, Asura_AVector3 &xVelocity) const
{
    bool bUpdating;

    xVelocity.Zero();


    if (m_pxPositionInterpolationData == NULL) {

        if (m_pxAnimationData) {

            if (m_pxAnimationData->CalculateVelocity(xVelocity)) {


                Asura_Quat xOrientation;
                if (m_pxAnimationData->CalculateMovementOffset(NULL, &xOrientation)) {

                    xOrientation.Invert();
                    xVelocity = xOrientation.RotateVector(xVelocity);
                }


                xVelocity = xVelocity * m_xParentSystem.GetOwner().GetCurrentOrientation();
            }
        }

        return false;
    }

    if (m_pxAnimationData == NULL) {


        bUpdating = m_pxPositionInterpolationData->UpdateUsingVelocity(fTimeStep, Asura_Maths::ZeroAVector3);

    } else if (!m_pxPositionInterpolationData->GetMovementOffsetOperation()) {


        if (m_pxPositionInterpolationData->GetVelocityOperation() && m_pxAnimationData->CalculateVelocity(xVelocity)) {


            Asura_Quat xOrientation;
            if (m_pxAnimationData->CalculateMovementOffset(NULL, &xOrientation)) {

                xOrientation.Invert();
                xVelocity = xOrientation.RotateVector(xVelocity);
            }


            xVelocity = xVelocity * m_xParentSystem.GetOwner().GetCurrentOrientation();

            bUpdating = m_pxPositionInterpolationData->UpdateUsingVelocity(fTimeStep, xVelocity);

        } else {


            ASURA_ASSERT(m_pxPositionInterpolationData->GetDuration() > 0.0f, "Cannot work out a velocity without a duration");
            if (m_pxPositionInterpolationData->GetDuration() > 0.0001f) {

                if (!m_pxPositionInterpolationData->IsFinished()) {

                    xVelocity = m_pxPositionInterpolationData->GetFinal() - m_pxPositionInterpolationData->GetInitial();
                    xVelocity /= m_pxPositionInterpolationData->GetDuration();
                }

                bUpdating = m_pxPositionInterpolationData->UpdateUsingVelocity(fTimeStep, xVelocity);

            } else {

                bUpdating = m_pxPositionInterpolationData->UpdateUsingVelocity(fTimeStep, Asura_Maths::ZeroAVector3);
            }
        }

    } else {

        ASURA_ASSERT(false, "Unexpected movement-offset interpolation operation when calculating the velocity for a move.");
        bUpdating = false;
    }

    return bUpdating;
}










// match: 0x00E5D4A0
bool Asura_Move::IsReadyToStart(const Asura_MoveData &xMoveData) const
{
    if (xMoveData.IsWaiting()) {

        const Asura_MoveData::StartType eStartType = xMoveData.GetStartType();

        switch (eStartType) {

        case Asura_MoveData::START_IMMEDIATLY:
        {
            return true;
        }

        case Asura_MoveData::START_WHEN_ORIENTATION_COMPLETES:
        {
            return !m_pxOrientationInterpolationData || m_pxOrientationInterpolationData->IsFinished();
        }

        case Asura_MoveData::START_WHEN_POSITION_COMPLETES:
        {
            return !m_pxPositionInterpolationData || m_pxPositionInterpolationData->IsFinished();
        }

        case Asura_MoveData::START_WHEN_ANIMATION_COMPLETES:
        {
            return !m_pxAnimationData || m_pxAnimationData->IsFinished();
        }

        default:
        {
            ASURA_ASSERT(false, "Unexpected start-type for this move.");
            return false;
        }
        }

    } else {

        return false;
    }
}














// match: 0x00E5D730
Asura_Move::Asura_Move(Asura_Movement_System &xParentSystem, const unsigned int uHash)
    : m_xParentSystem(xParentSystem),
      m_uHash(uHash),
      m_pxPrevMove(NULL),
      m_pxAnimationData(NULL),
      m_pxPositionInterpolationData(NULL),
      m_pxOrientationInterpolationData(NULL),
      m_fStationaryTimer(0.0f),
      m_fStationaryEpsilon(0.000001f),
      m_uFrameStamp(0),
      m_uFlags(0)

{

    m_xParentSystem.AddMove(this);
}










// match: 0x00E5DA70
void Asura_Move::AddNextMove(Asura_Move *pxNext)
{
    Asura_Move **ppxNewNode = m_xNextMoveTree.AddNode(pxNext->GetHash());

    if (ppxNewNode) {

        *ppxNewNode = pxNext;

    } else {

        ASURA_ASSERTF(false, "Failed to add next move with ID '%x' to move '%x'.", pxNext->GetHash(), GetHash());
    }
}










// match: 0x00E5DB80
void Asura_Move::AddNextMove(const unsigned int uHash)
{
    Asura_Move *pxMove = m_xParentSystem.GetMove(uHash);

    if (pxMove == NULL) {

        ASURA_ASSERTF(false, "Failed to find move with hash '%08X'.", uHash);

    } else {

        Asura_Move **ppxNewNode = m_xNextMoveTree.AddNode(uHash);

        if (ppxNewNode == NULL) {

            ASURA_ASSERTF(false, "Failed to add next move with ID '%08X' to move '%08X'.", uHash, m_uHash);

        } else {

            *ppxNewNode = pxMove;
        }
    }
}












// match: 0x00E5DD20
bool Asura_Move::Traverse_GetNextMove(unsigned int uMoveHashID, Asura_Move **ppxMove, void *pUserData)
{
    Asura_Move **ppxNextMove = static_cast<Asura_Move **>(pUserData);
    Asura_Move *pxMove = ppxMove == NULL ? NULL : *ppxMove;


    if (pxMove && pxMove->ShouldStart()) {


        *ppxNextMove = pxMove;
        return false;

    } else {


        return true;
    }
}











// match: 0x00E5DDE0
Asura_Move *Asura_Move::GetNextMove()
{
    Asura_Move *pxNextMove = NULL;

    m_xNextMoveTree.Traverse(Asura_Move::Traverse_GetNextMove, &pxNextMove);

    return pxNextMove;
}



// match: 0x00E5DE90
Asura_Move *Asura_Move::GetInterruptingInitialMove()
{
    Asura_Move *pxNextMove = NULL;
    if (ShouldCheckInitialMovesForInterrupt()) {

        for (Asura_List_It<Asura_Move> xIt(&GetParentSystem().m_xInitialMoveList);
             !xIt.Done() && pxNextMove == NULL;
             xIt.Next()) {

            Asura_Move *pxMove = xIt.GetCurrent();
            if (pxMove->ShouldStart()) {

                pxNextMove = pxMove;
            }
        }
    }
    return pxNextMove;
}






// match: 0x00E5E000
void __cdecl Asura_Move::SetNextMoves(unsigned int uCount, ...)
{
    if (!m_xNextMoveTree.GetNumberOfNodes()) {

        if (uCount > 0) {

            va_list xArgs;
            va_start(xArgs, uCount);
            for (unsigned int u = 0; u < uCount; ++u) {

                Asura_Move *pxMove = va_arg(xArgs, Asura_Move *);
                ASURA_ASSERT(pxMove, "");
                ASURA_ASSERT(pxMove != this, "Re-entrant moves not currently supported.");
                AddNextMove(pxMove);
            }
            va_end(xArgs);
        }

    } else {

        ASURA_ASSERT(false, "You should manually clear the next move list if you're intending to create a new one.");
    }
}










// match: 0x00E5E1F0
void __cdecl Asura_Move::SetNextMovesByHash(unsigned int uCount, ...)
{
    if (!m_xNextMoveTree.GetNumberOfNodes()) {

        if (uCount > 0) {

            va_list xArgs;
            va_start(xArgs, uCount);
            for (unsigned int u = 0; u < uCount; ++u) {

                unsigned int uMoveHashID = va_arg(xArgs, unsigned int);
                Asura_Move *pxMove = m_xParentSystem.GetMove(uMoveHashID);
                ASURA_ASSERTF(pxMove, "Failed to find move with hash 0x%08X.", uMoveHashID);
                ASURA_ASSERT(pxMove != this, "Re-entrant moves not currently supported.");
                AddNextMove(pxMove);
            }
            va_end(xArgs);
        }

    } else {

        ASURA_ASSERT(false, "You should manually clear the next move list if you're intending to create a new one.");
    }
}









// match: 0x00E5E410
void Asura_Move::ResetNextMoves()
{
    m_xNextMoveTree.Reset();
}

// match: 0x00E5E470
bool Asura_Move::IsNextMove(unsigned int uHash) const
{
    return m_xNextMoveTree.GetDataByHash(uHash) != NULL;
}







// match: 0x00E5E4E0
bool Asura_Move::HasFinished() const
{
    if (m_bFinished) {

        return true;

    } else {

        const bool bAnimationFinished = !m_pxAnimationData || m_pxAnimationData->IsFinished();
        const bool bOrientationInterpolationFinished = !m_pxOrientationInterpolationData || m_pxOrientationInterpolationData->IsFinished();
        const bool bPositionInterpolationFinished = !m_pxPositionInterpolationData || m_pxPositionInterpolationData->IsFinished();

        return bAnimationFinished && bOrientationInterpolationFinished && bPositionInterpolationFinished;
    }
}









// match: 0x00E5E650
unsigned int Asura_Move::GetAnimFlagsForLastFrame() const
{
    if (m_pxAnimationData) {

        Asura_AnimationController_Animation *pxAnimController = m_pxAnimationData->GetAnimationController();
        if (pxAnimController) {

            return pxAnimController->GetFlagsForLastFrame();
        }
    }
    return 0;
}







// match: 0x00E5E700
bool Asura_Move::IsPlayingAnimation() const
{
    return m_pxAnimationData && m_pxAnimationData->IsUpdating();
}









// match: 0x00E5E790
float Asura_Move::GetAnimationParametricTimer() const
{
    if (m_pxAnimationData) {

        return m_pxAnimationData->GetParametricTimer();
    }

    return 0.0f;
}
