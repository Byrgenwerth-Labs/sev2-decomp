#include "Animation/IK/Asura_Animation_IK_Chain.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Animation/IK/Asura_Animation_IK_Link.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Interface/Asura_CommandConsole.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_Environment.h"

#include <float.h>

// data: 0x01A435EC
static bool g_bRenderDebugInfo = false;
// data: 0x01A2C48C
static unsigned int g_uNumItr = 5;
// data: 0x01A2C490
static float g_fDefaultMoveLimit = 0.5f;
// data: 0x01A2C494
static float g_fDefaultPosSmoothingSpeed = 2.0f;
// data: 0x01A43608
static float g_fDefaultOriSmoothingSpeed = Asura_Maths::Deg180;











// match: 0x00BCC600
void Asura_Animation_IK_Chain::AddConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Animation.IK.RenderChainDebugInfo", &g_bRenderDebugInfo);
    Asura_CommandConsole::AddVar(L"Animation.IK.NumItr", &g_uNumItr, 0u, 100u);
    Asura_CommandConsole::AddVar(L"Animation.IK.DefaultMoveLimit", &g_fDefaultMoveLimit, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Animation.IK.DefaultPosSmoothingSpeed", &g_fDefaultPosSmoothingSpeed, 0.0f, FLT_MAX);
    Asura_CommandConsole::AddVar(L"Animation.IK.DefaultAngleSmoothingSpeed", &g_fDefaultOriSmoothingSpeed, 0.0f, FLT_MAX);
}







// match: 0x00BCC6F0
Asura_Animation_IK_Chain::Asura_Animation_IK_Chain(const unsigned int uNumBones)
    : m_xElbowHintDir(Asura_Maths::ZeroAVector3)
    , m_xTargetPosition(Asura_Animation_IK_Link::s_xNullVector)
    , m_xAnimPosition(Asura_Maths::ZeroAVector3)
    , m_xTargetOrientationDelta(Asura_Maths::IdentityQuat)
    , m_xChainOri(Asura_Maths::IdentityQuat)
    , m_xAnimOrientation(Asura_Maths::IdentityQuat)
    , m_xAnimInvOrientation(Asura_Maths::IdentityQuat)
    , m_uFrameStamp(0)
    , m_uLerpFrameStamp(0)
    , m_uNumLinks(0)
    , m_iAnimFlagsForLastFrame(0)
    , m_uIKChainFlags(0)
    , m_fLength(0.0f)
    , m_fLerp(1.0f)
    , m_fTargetLerp(1.0f)
    , m_fDistanceFade(1.0f)
    , m_fDistanceFadeStart(15.0f)
    , m_fDistanceFadeEnd(30.0f)
    , m_fDistanceFadeBaseFOV(Asura_Maths::DegToRad(46.7f))
    , m_fGroundOffset(0.0f)
    , m_fMinGroundOffset(-LargeFloat)
    , m_fMaxGroundOffset(LargeFloat)
    , m_fExtendLimit(0.05f)
    , m_fMoveLimit(g_fDefaultMoveLimit)
    , m_fPosSmoothingSpeed(g_fDefaultPosSmoothingSpeed)
    , m_fOriSmoothingSpeed(g_fDefaultOriSmoothingSpeed)
    , m_fBoneCollisionRadius(0.05f)
    , m_pxFirstLink(NULL)
    , m_pxLastLink(NULL)
    , m_pxNextChain(NULL)
    , m_pxFirstChildChain(NULL)
{
    m_xEnvironmentCache.SetFlagsOfPolysToIgnore(32);
    m_xEnvironmentCache.SetFacesOnly(true);

    if (uNumBones > 0) {

        Asura_Animation_IK_Link *pxLink = m_pxFirstLink = m_pxLastLink = new Asura_Animation_IK_Link(-1, -1);
        m_uNumLinks++;

        for (unsigned int u = 1; u != uNumBones; u++) {
            m_pxLastLink = new Asura_Animation_IK_Link(-1, -1);
            pxLink->SetNextLink(m_pxLastLink);
            m_pxLastLink->SetPrevLink(pxLink);
            pxLink = m_pxLastLink;
            m_uNumLinks++;
        }
    }
}
// match: 0x00BCCF60
Asura_Animation_IK_Chain::Asura_Animation_IK_Chain(const int *piBoneIDs, const int *piTwistBoneIDs)
    : m_xElbowHintDir(Asura_Maths::ZeroAVector3)
    , m_xTargetPosition(Asura_Animation_IK_Link::s_xNullVector)
    , m_xAnimPosition(Asura_Maths::ZeroAVector3)
    , m_xTargetOrientationDelta(Asura_Maths::IdentityQuat)
    , m_xChainOri(Asura_Maths::IdentityQuat)
    , m_xAnimOrientation(Asura_Maths::IdentityQuat)
    , m_xAnimInvOrientation(Asura_Maths::IdentityQuat)
    , m_uFrameStamp(0)
    , m_uLerpFrameStamp(0)
    , m_uNumLinks(0)
    , m_iAnimFlagsForLastFrame(0)
    , m_uIKChainFlags(0)
    , m_fLength(0.0f)
    , m_fLerp(1.0f)
    , m_fTargetLerp(1.0f)
    , m_fDistanceFade(1.0f)
    , m_fDistanceFadeStart(15.0f)
    , m_fDistanceFadeEnd(30.0f)
    , m_fDistanceFadeBaseFOV(Asura_Maths::DegToRad(46.7f))
    , m_fGroundOffset(0.0f)
    , m_fMinGroundOffset(-LargeFloat)
    , m_fMaxGroundOffset(LargeFloat)
    , m_fExtendLimit(0.05f)
    , m_fMoveLimit(g_fDefaultMoveLimit)
    , m_fPosSmoothingSpeed(g_fDefaultPosSmoothingSpeed)
    , m_fOriSmoothingSpeed(g_fDefaultOriSmoothingSpeed)
    , m_fBoneCollisionRadius(0.05f)
    , m_pxFirstLink(NULL)
    , m_pxLastLink(NULL)
    , m_pxNextChain(NULL)
    , m_pxFirstChildChain(NULL)
{
    m_xEnvironmentCache.SetFlagsOfPolysToIgnore(32);
    m_xEnvironmentCache.SetFacesOnly(true);

    SetBonesArrays(piBoneIDs, piTwistBoneIDs);
}
// match: 0x00BCD370
Asura_Animation_IK_Chain::~Asura_Animation_IK_Chain()
{
    Shutdown();
}

// match: 0x00BCD430
void Asura_Animation_IK_Chain::Shutdown()
{
    m_xElbowHintDir = Asura_Maths::ZeroAVector3;
    m_xTargetPosition = Asura_Animation_IK_Link::s_xNullVector;
    m_xAnimPosition = Asura_Maths::ZeroAVector3;
    m_xTargetOrientationDelta = Asura_Maths::IdentityQuat;
    m_xChainOri = Asura_Maths::IdentityQuat;
    m_xAnimOrientation = Asura_Maths::IdentityQuat;
    m_xAnimInvOrientation = Asura_Maths::IdentityQuat;
    m_uFrameStamp = 0;
    m_uLerpFrameStamp = 0;
    m_uNumLinks = 0;
    m_iAnimFlagsForLastFrame = 0;
    m_uIKChainFlags = 0;
    m_fLerp = 1.0f;
    m_fTargetLerp = 1.0f;
    m_fGroundOffset = 0.0f;
    m_fMinGroundOffset = -LargeFloat;
    m_fMaxGroundOffset = LargeFloat;
    m_fExtendLimit = 0.05f;
    m_fMoveLimit = g_fDefaultMoveLimit;
    m_fPosSmoothingSpeed = g_fDefaultPosSmoothingSpeed;
    m_fOriSmoothingSpeed = g_fDefaultOriSmoothingSpeed;
    m_fBoneCollisionRadius = 0.05f;

    m_xEnvironmentCache.Reset();
    m_xEnvironmentCache.SetFlagsOfPolysToIgnore(32);
    m_xEnvironmentCache.SetFacesOnly(true);

    Asura_Animation_IK_Link *pxLink = m_pxFirstLink;
    while (pxLink != NULL) {
        Asura_Animation_IK_Link *pxNextLink = pxLink->GetNextLink();
        delete pxLink;
        pxLink = pxNextLink;
    }

    m_uNumLinks = 0;
    m_pxFirstLink = NULL;
    m_pxLastLink = NULL;

    Asura_Animation_IK_Chain *pxChild = m_pxFirstChildChain;
    while (pxChild != NULL) {
        Asura_Animation_IK_Chain *pxNext = pxChild->m_pxNextChain;
        pxChild->Shutdown();
        pxChild = pxNext;
    }

    m_pxFirstChildChain = NULL;
    m_pxNextChain = NULL;
}


// match: 0x00BCD820
void Asura_Animation_IK_Chain::SetBonesArrays(const int *piBonesArray, const int *piTwistBonesArray)
{
    if (m_uNumLinks == 0) {

        ASURA_ASSERT(piBonesArray && *piBonesArray != -1, "No array of bone IDs specified, not filling chain.");
        if (piBonesArray != NULL && *piBonesArray != -1) {
            const int *piItr = piBonesArray;
            const int *piItrTwist = piTwistBonesArray;

            Asura_Animation_IK_Link *pxLink = m_pxFirstLink = m_pxLastLink = new Asura_Animation_IK_Link(*piItr, (piTwistBonesArray != NULL) ? *piItrTwist : -1);
            m_uNumLinks++;
            piItr++;
            piItrTwist++;
            while (*piItr != -1) {

                m_pxLastLink = new Asura_Animation_IK_Link(*piItr, (piTwistBonesArray != NULL) ? *piItrTwist : -1);
                pxLink->SetNextLink(m_pxLastLink);
                m_pxLastLink->SetPrevLink(pxLink);
                pxLink = m_pxLastLink;
                m_uNumLinks++;
                piItr++;
                piItrTwist++;
            }
        }
    } else {
        const int *piItr = piBonesArray;
        const int *piItrTwist = piTwistBonesArray;
        Asura_Animation_IK_Link *pxItrLink = m_pxFirstLink;
        while (*piItr != -1 && pxItrLink != NULL) {
            pxItrLink->SetBoneID(*piItr);
            if (piTwistBonesArray != NULL) {
                pxItrLink->SetTwistBoneID(*piItrTwist);
            }
            piItr++;
            piItrTwist++;
            pxItrLink = pxItrLink->GetNextLink();
        }




        ASURA_ASSERT(!pxItrLink, "Not enough data in array to fill chain.");
        ASURA_ASSERT(*piItr == -1, "Not enough space in chain for data in array.");
    }
}

// match: 0x00BCDD10
bool Asura_Animation_IK_Chain::GetBoneDataFromAnim(const Asura_Animation &xAnim, const Asura_Hierarchy_Tween &xTweenStore) {
    m_iAnimFlagsForLastFrame = xAnim.GetFlagsForAllAnimsLastFrame();

    if (!xTweenStore.IsPositionDataValid()) {
        Disable(true);
        return false;
    }

    Enable(false);

    m_xAnimPosition = xAnim.GetPosition();
    m_fLength = 0.0f;
    Asura_AVector3 xLastPos = Asura_Maths::ZeroAVector3;

    m_xAnimInvOrientation = m_xAnimOrientation = xAnim.GetOrientQuat();
    m_xAnimInvOrientation.Invert();

    for (Asura_Animation_IK_Link *pxLink = m_pxFirstLink; pxLink != NULL; pxLink = pxLink->GetNextLink()) {
        Asura_Vector_3 xTempPosition;
        Asura_Quat xQuat;
        xTweenStore.GetBoneData(pxLink->GetBoneID()).GetOrientation(xQuat);
        xTweenStore.GetBoneData(pxLink->GetBoneID()).GetPosition(xTempPosition);

        Asura_AVector3 xPos(xTempPosition);






        ASURA_ASSERTF(xPos.MagnitudeSquared() > 0.0001f, "Link too short for IK: Skin = %s, Guid = %d, BoneID = %d",
                      xAnim.GetSkin(0) ? xAnim.GetSkin(0)->GetName() : "Unset", xAnim.GetParentEntityGUID(), pxLink->GetBoneID());
        if (0.0001f >= xPos.MagnitudeSquared()) {
            Disable(true);
            return false;
        }

        if (!xTweenStore.IsPositionDataInWorldspace()) {
            if (pxLink->GetPrevLink() && pxLink->GetPrevLink()->GetBoneID() == xAnim.GetSkin(0)->ParentBone[pxLink->GetBoneID()]) {
                xPos = pxLink->GetPrevLink()->GetAnimQuat().RotateVector(xPos);
                xPos += pxLink->GetPrevLink()->GetAnimPosition();
                xQuat = pxLink->GetPrevLink()->GetAnimQuat() * xQuat;
            } else {
                Asura_Matrix_3x3 xOri;
                xAnim.GetBoneLocation(pxLink->GetBoneID(), &xTempPosition, &xOri, true);
                xPos = Asura_AVector3(xTempPosition);
                xQuat.FromMatrix(xOri);
            }
        }

        if (g_bRenderDebugInfo) {
            Asura_DebugLineRender::AddLine(xPos - Asura_AVector3(0.0f, 0.0f, 0.03f), xPos + Asura_AVector3(0.0f, 0.0f, 0.03f), 0xFF808080);
            Asura_DebugLineRender::AddLine(xPos - Asura_AVector3(0.0f, 0.03f, 0.0f), xPos + Asura_AVector3(0.0f, 0.03f, 0.0f), 0xFF808080);
            Asura_DebugLineRender::AddLine(xPos - Asura_AVector3(0.03f, 0.0f, 0.0f), xPos + Asura_AVector3(0.03f, 0.0f, 0.0f), 0xFF808080);
            if (pxLink->GetPrevLink()) {
                Asura_DebugLineRender::AddLine(xPos, pxLink->GetPrevLink()->GetAnimPosition(), 0xFF808080);
            }
        }

        pxLink->SetAnimPosition(xPos);
        pxLink->SetAnimQuat(xQuat);
        pxLink->SetPosition(xPos, false);
        pxLink->SetQuat(xQuat, false);

        if (pxLink == m_pxFirstLink) {
            Asura_Matrix_3x3 xOri;
            xAnim.GetBoneLocation(xAnim.GetSkin(0)->ParentBone[pxLink->GetBoneID()], NULL, &xOri, true);
            m_xChainOri.FromMatrix(xOri);
        } else {
            float fLength = (xPos - xLastPos).Magnitude();

















            ASURA_ASSERTF(fLength > 0.0001f, "Link too short for IK: Skin = %s, Guid = %d, BoneID = %d",
                          xAnim.GetSkin(0) ? xAnim.GetSkin(0)->GetName() : "Unset", xAnim.GetParentEntityGUID(), pxLink->GetBoneID());
            pxLink->GetPrevLink()->SetLength(fLength);
            m_fLength += fLength;

            if (pxLink == m_pxLastLink) {
                Asura_AVector3 xEndPosOS = pxLink->GetPosition() - m_xAnimPosition;
                xEndPosOS = m_xAnimInvOrientation.RotateVector(xEndPosOS);
                m_fGroundOffset = -xEndPosOS.GetY();
                m_fGroundOffset = Asura_Maths::ClampToRange(m_fGroundOffset, m_fMinGroundOffset, m_fMaxGroundOffset);
            }
        }

        xLastPos = xPos;
    }

    bool bOK = true;
    for (Asura_Animation_IK_Chain *pxChain = m_pxFirstChildChain; pxChain != NULL; pxChain = pxChain->m_pxNextChain) {
        if (!pxChain->GetBoneDataFromAnim(xAnim, xTweenStore)) {
            bOK = false;
        }
    }

    return bOK;
}


// match: 0x00BCF220
// stop: temp layout ($T wrap, 15 slots) and relocation CRC ($LN base +1: $LN21..$LN31 -> $LN22..$LN32); line table exact (49/49), no other build has code in L429..431/L433..436 gaps
bool Asura_Animation_IK_Chain::PushBoneDataToAnim(const Asura_Animation &xAnim, Asura_Hierarchy_Tween &xTweenStore, const float fSolverLerp)
{
    if (IsActive())
    {
        for (Asura_Animation_IK_Link *pxLink = m_pxFirstLink; pxLink != NULL; pxLink = pxLink->GetNextLink())
        {

            {
                Asura_AVector3 xPos = pxLink->GetPosition();
                if (g_bRenderDebugInfo)
                {
                    Asura_DebugLineRender::AddLine(xPos - Asura_AVector3(0.0f, 0.0f, 0.03f), xPos + Asura_AVector3(0.0f, 0.0f, 0.03f), 0xFF800080);
                    Asura_DebugLineRender::AddLine(xPos - Asura_AVector3(0.0f, 0.03f, 0.0f), xPos + Asura_AVector3(0.0f, 0.03f, 0.0f), 0xFF800080);
                    Asura_DebugLineRender::AddLine(xPos - Asura_AVector3(0.03f, 0.0f, 0.0f), xPos + Asura_AVector3(0.03f, 0.0f, 0.0f), 0xFF800080);

                    if (pxLink->GetPrevLink())
                    {
                        Asura_DebugLineRender::AddLine(xPos, pxLink->GetPrevLink()->GetPosition(), 0xFF800080);
                    }
                }


            }
            Asura_Quat xBoneQuat;
            xTweenStore.GetBoneData(pxLink->GetBoneID()).GetOrientation(xBoneQuat);
            Asura_Quat xInvOldQuat = xBoneQuat;
            xInvOldQuat.Invert();
            Asura_Quat xNewQuat;
            if (!xTweenStore.IsPositionDataInWorldspace())
            {
                if (pxLink->GetPrevLink())
                {
                    xNewQuat = pxLink->GetPrevLink()->GetQuat();
                }
                else
                {
                    xNewQuat = m_xChainOri;
                }
                xNewQuat.Invert();
                xNewQuat = xNewQuat * pxLink->GetQuat();
            }
            else
            {
                xNewQuat = pxLink->GetQuat();
            }
            xBoneQuat.Slerp(xNewQuat, GetCurrentLerp() * fSolverLerp);
            xTweenStore.GetBoneData(pxLink->GetBoneID()).SetOrientation(xBoneQuat);
            int iTwistBoneID = pxLink->GetTwistBoneID();
            if (iTwistBoneID != -1)
            {
                Asura_Quat xTwistBoneQuat;
                xTweenStore.GetBoneData(iTwistBoneID).GetOrientation(xTwistBoneQuat);
                xTwistBoneQuat = xBoneQuat * xInvOldQuat * xTwistBoneQuat;
                xTweenStore.GetBoneData(iTwistBoneID).SetOrientation(xTwistBoneQuat);
            }


            if (g_bRenderDebugInfo)
            {
                Asura_Vector_3 xPos;
                Asura_Vector_3 xTwistPos;
                Asura_Matrix_3x3 xOri;
                Asura_Matrix_3x3 xTwistOri;
                xAnim.GetBoneLocation(pxLink->GetBoneID(), &xPos, &xOri, true);



                if (pxLink->GetTwistBoneID() != -1) xAnim.GetBoneLocation(pxLink->GetTwistBoneID(), &xTwistPos, &xTwistOri, true);



            }

        }

        bool bOK = true;
        for (Asura_Animation_IK_Chain *pxChain = m_pxFirstChildChain; pxChain != NULL; pxChain = pxChain->m_pxNextChain)
        {
            if (!pxChain->PushBoneDataToAnim(xAnim, xTweenStore, fSolverLerp))
            {
                bOK = false;
            }
        }
        return bOK;
    }
    else
    {
        return false;
    }
}
// match: 0x00BCFCE0
const Asura_AVector3 &Asura_Animation_IK_Chain::GetBasePosition() const
{
    return (m_pxFirstLink != NULL) ? m_pxFirstLink->GetPosition() : Asura_Maths::ZeroAVector3;
}
// match: 0x00BCFD80
const Asura_AVector3 &Asura_Animation_IK_Chain::GetEndPosition() const
{
    return m_pxLastLink->GetPosition();
}
// match: 0x00BCFDE0
void Asura_Animation_IK_Chain::SetTargetLerp(float fLerp, bool bNow)
{
    ASURA_ASSERT(fLerp >= 0.0f && fLerp <= 1.0f, "Invalid weight for lerp");
    UpdateLerpTimer();
    m_fTargetLerp = fLerp;
    if (bNow) {
        m_fLerp = fLerp;
    }
}
// match: 0x00BCFEE0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Animation_IK_Chain::MoveEverything(const Asura_AVector3 &xPosDelta, const Asura_Quat &xRotQuat, const Asura_AVector3 &xRotCentre)
{
    if (xRotQuat.ApproximatelyEquals(Asura_Maths::IdentityQuat, 0.01f)) {
        m_xAnimPosition += xPosDelta;
        for (Asura_Animation_IK_Link *pxLink = m_pxFirstLink; pxLink != NULL; pxLink = pxLink->GetNextLink()) {
            pxLink->SetPosition(pxLink->GetPosition() + xPosDelta, false);
            pxLink->SetAnimPosition(pxLink->GetAnimPosition() + xPosDelta);
        }
    } else {
        m_xChainOri = xRotQuat * m_xChainOri;
        m_xAnimPosition += xPosDelta - xRotCentre;
        m_xAnimPosition = xRotQuat.RotateVector(m_xAnimPosition);
        m_xAnimPosition += xRotCentre;

        for (Asura_Animation_IK_Link *pxLink = m_pxFirstLink; pxLink != NULL; pxLink = pxLink->GetNextLink()) {
            Asura_AVector3 xNewPos = pxLink->GetPosition() + xPosDelta - xRotCentre;
            xNewPos = xRotQuat.RotateVector(xNewPos);
            xNewPos += xRotCentre;
            pxLink->SetPosition(xNewPos, false);
            pxLink->SetQuat(xRotQuat * pxLink->GetQuat(), false);

            xNewPos = pxLink->GetAnimPosition() + xPosDelta - xRotCentre;
            xNewPos = xRotQuat.RotateVector(xNewPos);
            xNewPos += xRotCentre;
            pxLink->SetAnimPosition(xNewPos);
            pxLink->SetAnimQuat(xRotQuat * pxLink->GetAnimQuat());
        }
    }

    SetNeedsTargetUpdate();

    for (Asura_Animation_IK_Chain *pxChain = m_pxFirstChildChain; pxChain != NULL; pxChain = pxChain->m_pxNextChain) {
        pxChain->MoveEverything(xPosDelta, xRotQuat, xRotCentre);
    }
}



// match: 0x00BD0450
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Animation_IK_Chain::SetAxesFromRestPose(Asura_Hierarchy_Bone_RestFrame *pxRestPose)
{
    ASURA_ASSERT(pxRestPose != NULL, "No rest pose");
    if (pxRestPose != NULL) {
        Asura_AVector3 xBendAxis;
        Asura_AVector3 xRollAxis;
        Asura_AVector3 xPrevRollAxis;
        Asura_AVector3 xRotRollAxis;
        Asura_Quat xBendQuat;
        float fBendAngle;

        for (Asura_Animation_IK_Link *pxLink = m_pxFirstLink; pxLink != NULL; pxLink = pxLink->GetNextLink()) {
            if (pxLink->GetNextLink()) {
                xRollAxis = pxRestPose[pxLink->GetNextLink()->GetBoneID()].Position;
                xRollAxis.Normalise();

                if (pxLink->GetPrevLink()) {
                    xRotRollAxis = pxRestPose[pxLink->GetBoneID()].Quat.RotateVector(xRollAxis);
                    xBendQuat.RotationFromAToB(pxLink->GetPrevLink()->GetRollAxis(), xRotRollAxis);
                    fBendAngle = xBendQuat.ToRotation(xBendAxis);
                    xBendAxis.Normalise();
                    if (-0.001f > fBendAngle) {
                        xBendAxis *= -1.0f;
                    } else if (0.001f > fBendAngle) {





                        ASURA_ASSERTF(false, "This bone (ID: %d) is not bent enough relative to the parent bone to calculate the bend axis.", pxLink->GetBoneID());
                        xBendAxis = Asura_Vector_3(0.0f, 1.0f, 0.0f);
                    }
                } else {
                    xBendAxis = Asura_Vector_3(0.0f, 1.0f, 0.0f);
                }
            } else {
                xRollAxis = Asura_AVector3(1.0f, 0.0f, 0.0f);
                xBendAxis = Asura_Vector_3(0.0f, 1.0f, 0.0f);
            }

            pxLink->SetAxes(xBendAxis, xRollAxis);
        }
    }
}



// match: 0x00BD0B00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Animation_IK_Chain::GetTarget(Asura_AVector3 *pxPos, Asura_Quat *pxQuatDelta, const bool bForceUpdate)
{
    const float fAdjustedStartDist = m_fDistanceFadeStart * m_fDistanceFadeBaseFOV / Asura_Camera::GetVerticalFieldOfView();
    const float fAdjustedEndDist = m_fDistanceFadeEnd * m_fDistanceFadeBaseFOV / Asura_Camera::GetVerticalFieldOfView();
    m_fDistanceFade = (1.0e20f > GetBasePosition().GetX())
        ? Asura_Maths::ClampToRange(1.0f - ((GetBasePosition() - Asura_AVector3(*Asura_Camera::GetPosition())).Magnitude() - fAdjustedStartDist) / (fAdjustedEndDist - fAdjustedStartDist), 0.0f, 1.0f)
        : 0.0f;

    if (0.0f >= m_fDistanceFade) {
        return false;
    }

    if (m_uFrameStamp != Asura_Timers::GetFrameNumber() || bForceUpdate) {
        m_bTargetOK = CalculateTarget();
        m_uFrameStamp = Asura_Timers::GetFrameNumber();
    }

    if (pxPos != NULL) {
        *pxPos = m_xTargetPosition;
    }
    if (pxQuatDelta != NULL) {
        *pxQuatDelta = m_xTargetOrientationDelta;
    }

    return m_bTargetOK;
}




// match: 0x00BD0DF0
bool Asura_Animation_IK_Chain::Solve()
{
    if (IsActive()) {
        if (m_uNumLinks >= 3) {
            bool bOK = true;
            if (!SolveInitFunction()) {
                bOK = false;
            }

            bool bDoneSomething = true;
            unsigned int uItr = 0;
            while (bDoneSomething && uItr < g_uNumItr) {
                uItr++;
                bDoneSomething = false;
                if (!SolveChain()) {
                    bOK = false;
                }
                if (SolveLoopFunction()) {
                    bDoneSomething = true;
                }
                if (CollideNodes()) {
                    bDoneSomething = true;
                }
                if (SatisfyAngularConstraints()) {
                    bDoneSomething = true;
                }
                if (SatisfyLinearConstraints()) {
                    bDoneSomething = true;
                }
            }

            SolveChildChains();
            if (!SolveEndFunction()) {
                bOK = false;
            }
            SatisfyLinearConstraints();

            if (g_bRenderDebugInfo) {
                Asura_DebugLineRender::AddSphere(Asura_Vector_3(m_xTargetPosition), 0.03f, bOK ? 0xFF00FF00 : 0xFFFF0000, 4, 2);
            }
            return bOK;
        } else {















            ASURA_ASSERT(false, "Don't be silly, you can't do IK with less than 3 nodes");
            return false;
        }
    } else {
        for (Asura_Animation_IK_Link *pxLink = m_pxFirstLink; pxLink != NULL; pxLink = pxLink->GetNextLink()) {
            pxLink->SetPosition(Asura_Animation_IK_Link::s_xNullVector, false);
            pxLink->SetLastPosition(Asura_Animation_IK_Link::s_xNullVector);
        }
        return false;
    }
}




// match: 0x00BD1140
void Asura_Animation_IK_Chain::AddChildChain(Asura_Animation_IK_Chain &xNewChildChain)
{
    if (m_pxFirstChildChain == NULL) {
        m_pxFirstChildChain = &xNewChildChain;
    } else {
        Asura_Animation_IK_Chain *pxChain = m_pxFirstChildChain;
        if (pxChain == &xNewChildChain) {




            ASURA_ASSERT(false, "Chain already added");
            return;
        }

        while (pxChain->m_pxNextChain != NULL) {
            if (pxChain->m_pxNextChain == &xNewChildChain) {

                ASURA_ASSERT(false, "Chain already added");
                return;
            }
            pxChain = pxChain->m_pxNextChain;
        }
        pxChain->m_pxNextChain = &xNewChildChain;
    }
}
// match: 0x00BD12D0
void Asura_Animation_IK_Chain::RemoveChildChain(Asura_Animation_IK_Chain &xChildChainToRemove)
{
    if (&xChildChainToRemove == m_pxFirstChildChain) {
        m_pxFirstChildChain = m_pxFirstChildChain->m_pxNextChain;
    } else {
        Asura_Animation_IK_Chain *pxChain = m_pxFirstChildChain;
        while (pxChain != NULL && pxChain->m_pxNextChain != &xChildChainToRemove) {
            pxChain = pxChain->m_pxNextChain;
        }




        ASURA_ASSERT(pxChain, "Chain not found in list");
        if (pxChain != NULL) {
            pxChain->m_pxNextChain = xChildChainToRemove.m_pxNextChain;
        }
    }

    xChildChainToRemove.SetNextChain(NULL);
}
// match: 0x00BD1460
int Asura_Animation_IK_Chain::GetFirstLinkBoneID() const
{
    return (m_pxFirstLink != NULL) ? m_pxFirstLink->GetBoneID() : -1;
}
// match: 0x00BD14F0
bool Asura_Animation_IK_Chain::SolveChildChains()
{
    if (m_pxFirstChildChain == NULL) {
        return true;
    }

    bool bOK = true;
    Asura_AVector3 xPosDelta = m_pxLastLink->GetPosition() - m_pxLastLink->GetAnimPosition();
    Asura_Quat xOriDelta = m_pxLastLink->GetAnimQuat();
    xOriDelta.Invert();
    xOriDelta = m_pxLastLink->GetQuat() * xOriDelta;

    for (Asura_Animation_IK_Chain *pxChain = m_pxFirstChildChain; pxChain != NULL; pxChain = pxChain->m_pxNextChain) {
        pxChain->MoveEverything(xPosDelta, xOriDelta, m_pxLastLink->GetPosition());
        if (!pxChain->Solve()) {
            bOK = false;
        }
    }
    return bOK;
}
// match: 0x00BD16D0
// stop: VC9 -ZI temp layout ($T wrap, 39 slots); also relocation CRC: ucIgnore scope 60 vs ours 54 (+6) and $LN base +2; 95/95 line entries 1:1, 0 &&/||/?:, all ifs braced, 0 raw logs, and remastered/avp/rw builds show same 90- and 73-line gaps with no executable code
bool Asura_Animation_IK_Chain::SolveChain()
{
    if (m_uNumLinks == 3) {
        bool bOK = true;
        Asura_Animation_IK_Link *pxMiddleLink = m_pxFirstLink->GetNextLink();
        Asura_AVector3 xBasePos = m_pxFirstLink->GetPosition();

        Asura_AVector3 xTargetPos;
        Asura_Quat xTargetOriDelta;
        if (!GetTarget(&xTargetPos, &xTargetOriDelta, false)) {
            bOK = false;
            Disable(false);
        }

        if (!xTargetPos.ApproximatelyEquals(m_pxLastLink->GetPosition(), 1e-10f)) {
            Asura_AVector3 xDir = xTargetPos - m_pxLastLink->GetAnimPosition();
            float fLength = xDir.NormaliseReturningMagnitude();
            fLength = Asura_Maths::ClampToRange(fLength, -m_fMoveLimit, m_fMoveLimit);
            xTargetPos = xDir * fLength + m_pxLastLink->GetAnimPosition();

            xDir = xTargetPos - xBasePos;
            if (g_bRenderDebugInfo) {
                Asura_DebugLineRender::AddLine(xBasePos, xTargetPos, 0xFF0000FF);
            }

            fLength = xDir.NormaliseReturningMagnitude();
            float fLinkLen1 = pxMiddleLink->GetLength();
            float fLinkLen2 = m_pxFirstLink->GetLength();

            if (fLength == 0.0f) {
                return false;
            }

            float fMaxLengthLimit = fLinkLen1 + fLinkLen2 - m_fExtendLimit;
            float fMaxLengthSq = Asura_Maths::Max((m_pxLastLink->GetAnimPosition() - xBasePos).MagnitudeSquared(), fMaxLengthLimit * fMaxLengthLimit);
            if (fLength * fLength > fMaxLengthSq) {
                bOK = false;
                fLength = Asura_Maths::Sqrt(fMaxLengthSq);
                if (g_bRenderDebugInfo) {
                    Asura_DebugLineRender::AddSphere(Asura_Vector_3(xBasePos + xDir * fLength), 0.03f, 0xFF800000, 4, 2);
                }
            }

            Asura_AVector3 xElbowAnimVec = pxMiddleLink->GetPosition() - m_pxFirstLink->GetPosition();
            xElbowAnimVec.Normalise();

            Asura_AVector3 xElbowHintDir;
            if (m_xElbowHintDir != Asura_Maths::ZeroAVector3) {
                xElbowHintDir = m_xAnimOrientation.RotateVector(m_xElbowHintDir);
            } else {
                Asura_AVector3 xEndAnimVec = m_pxLastLink->GetPosition() - m_pxFirstLink->GetPosition();
                xEndAnimVec.Normalise();
                Asura_AVector3 xElbowPllelVec = xEndAnimVec * (xEndAnimVec * xElbowAnimVec);
                xElbowHintDir = xElbowAnimVec - xElbowPllelVec;
                xElbowHintDir.Normalise();
                if (g_bRenderDebugInfo) {
                    Asura_DebugLineRender::AddLine(pxMiddleLink->GetPosition(), pxMiddleLink->GetPosition() + xElbowHintDir * 0.05f, 0xFFFF00FF);
                }

                Asura_AVector3 xAxis = xEndAnimVec ^ xDir;
                if (xAxis.NormaliseReturningMagnitude() == 0.0f) {
                    float fCosAng = Asura_Maths::ClampToRange(xDir * xEndAnimVec, -1.0f, 1.0f);
                    if (0.0f > fCosAng) {
                        xElbowHintDir *= -1.0f;
                    }
                } else {
                    float fCosAng = Asura_Maths::ClampToRange(xDir * xEndAnimVec, -1.0f, 1.0f);
                    float fRot = Asura_Maths::ArcCosine(fCosAng);
                    Asura_Quat xRot;
                    xRot.FromRotation(fRot, xAxis);
                    xElbowHintDir = xRot.RotateVector(xElbowHintDir);
                }
            }

            if (g_bRenderDebugInfo) {
                Asura_DebugLineRender::AddLine(pxMiddleLink->GetPosition(), pxMiddleLink->GetPosition() + xElbowHintDir * 0.05f, 0xFFFFFF00);
            }

            Asura_Quat xBaseQuat;
            xBaseQuat.RotationFromAToB(m_pxFirstLink->GetRollAxis(), xDir);

            float fCosKinkAngle = Asura_Maths::ClampToRange((fLinkLen2 * fLinkLen2 + fLength * fLength - fLinkLen1 * fLinkLen1) / (2.0f * fLinkLen2 * fLength), -1.0f, 1.0f);
            float fKinkAngle = Asura_Maths::ArcCosine(fCosKinkAngle);
            Asura_Quat xKinkQuat;
            xKinkQuat.FromRotation(-fKinkAngle, pxMiddleLink->GetBendAxis());

            Asura_AVector3 xElbowDir = m_pxFirstLink->GetRollAxis() ^ pxMiddleLink->GetBendAxis();
            xElbowDir = xBaseQuat.RotateVector(xElbowDir);

            if (g_bRenderDebugInfo) {
                Asura_DebugLineRender::AddLine(pxMiddleLink->GetPosition(), pxMiddleLink->GetPosition() + xElbowDir * 0.3f, 0xFFFF0000);
            }

            Asura_AVector3 xElbowHintPerpDir = xElbowHintDir - xDir * (xDir * xElbowHintDir);
            xElbowHintPerpDir.Normalise();
            if (g_bRenderDebugInfo) {
                Asura_DebugLineRender::AddLine(pxMiddleLink->GetPosition(), pxMiddleLink->GetPosition() + xElbowHintPerpDir * 0.3f, 0xFF00FF00);
            }

            Asura_Quat xRollQuat;
            xRollQuat.RotationFromAToB(xElbowDir, xElbowHintPerpDir);
            Asura_AVector3 xRollAxis;
            float fRollAngle = xRollQuat.ToRotation(xRollAxis);
            if (0.0f > xRollAxis * xDir) {
                fRollAngle *= -1.0f;
            }
            xRollQuat.FromRotation(fRollAngle, m_pxFirstLink->GetRollAxis());

            xBaseQuat = xBaseQuat * xRollQuat;
            xBaseQuat = xBaseQuat * xKinkQuat;
            m_pxFirstLink->SetQuat(xBaseQuat, true);

            float fCosElbowAngle = Asura_Maths::ClampToRange(-(fLinkLen1 * fLinkLen1 + fLinkLen2 * fLinkLen2 - fLength * fLength) / (2.0f * fLinkLen1 * fLinkLen2), -1.0f, 1.0f);
            float fElbowAngle = Asura_Maths::ArcCosine(fCosElbowAngle);
            Asura_Quat xFixQuat;
            xFixQuat.RotationFromAToB(pxMiddleLink->GetRollAxis(), m_pxFirstLink->GetRollAxis());

            Asura_Quat xElbowQuat;
            xElbowQuat.FromRotation(fElbowAngle, pxMiddleLink->GetBendAxis());

            xElbowQuat = xElbowQuat * xFixQuat;
            pxMiddleLink->SetQuat(xBaseQuat * xElbowQuat, true);
        }

        Asura_Quat xEndQuat = xTargetOriDelta * m_pxLastLink->GetAnimQuat();
        m_pxLastLink->SetQuat(xEndQuat, true);
        return bOK;
    } else {
































































































































































































































        ASURA_ASSERT(false, "Default IK implementation of SolveChain only works for 3 bones!");
        return false;
    }
}
// match: 0x00BD2B70
bool Asura_Animation_IK_Chain::SatisfyLinearConstraints()
{
    bool bDoneSomething = false;
    if (m_bDoJointConstraints) {
        for (Asura_Animation_IK_Link *pxLink = m_pxFirstLink; pxLink != NULL && pxLink->GetNextLink(); pxLink = pxLink->GetNextLink()) {
            Asura_AVector3 xDisp = pxLink->GetNextLink()->GetPosition() - pxLink->GetPosition();
            float fMag = xDisp.NormaliseReturningMagnitude();



            ASURA_ASSERT(fMag > 0.0001f, "IK chain has nodes with same position");
            float fLength = pxLink->GetLength();
            if (Asura_Maths::Abs(fLength - fMag) > 0.0001f) {
                if (g_bRenderDebugInfo) {
                    Asura_DebugLineRender::AddLine(pxLink->GetNextLink()->GetPosition(), pxLink->GetPosition() + xDisp * fLength, 0xFFFFFF00);
                }
                pxLink->GetNextLink()->SetPosition(pxLink->GetPosition() + xDisp * fLength, true);
                bDoneSomething = true;
            }
        }
    }
    return bDoneSomething;
}




// match: 0x00BD2E00
bool Asura_Animation_IK_Chain::SatisfyAngularConstraints()
{
    bool bDoneSomething = false;
    if (m_bDoJointConstraints) {
        for (Asura_Animation_IK_Link *pxLink = m_pxFirstLink; pxLink != NULL && pxLink->GetNextLink(); pxLink = pxLink->GetNextLink()) {
            if (pxLink->SatisfyAngularConstraints()) {
                bDoneSomething = true;
            }
        }
    }
    return bDoneSomething;
}


// match: 0x00BD2EC0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Animation_IK_Chain::CollideNodes()
{
    bool bDoneSomething = false;
    if (m_bDoCollisionConstraints) {
        Asura_Bounding_Box xChainBB;
        xChainBB.Reset();
        for (Asura_Animation_IK_Link *pxLink = m_pxFirstLink; pxLink != NULL; pxLink = pxLink->GetNextLink()) {
            xChainBB.Set(Asura_Vector_3(pxLink->GetPosition()));
        }
        xChainBB.Grow(m_fBoneCollisionRadius);
        m_xEnvironmentCache.Update(xChainBB, 0.1f);

        const Asura_Physics_EnvironmentCache_Face *pxFace = m_xEnvironmentCache.GetFaceList();
        while (pxFace != NULL) {
            float fDistance;
            bool bFacingTowards;
            const Asura_AVector3 &xV0 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 0);
            const Asura_AVector3 &xV1 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 1);
            const Asura_AVector3 &xV2 = Asura_Physics_Environment::GetFaceVertex(pxFace->m_uFaceID, 2);
            const unsigned short uFaceFlags = static_cast<unsigned short>(Asura_Physics_Environment::GetFaceFlags(pxFace->m_uFaceID));
            const bool bDoubleSided = (uFaceFlags & 1);

            Asura_AVector3 xNormal = (xV1 - xV0) ^ (xV2 - xV0);
            xNormal.Normalise();
            if (bDoubleSided) {
                if (0.0f > xNormal * (m_pxFirstLink->GetPosition() - xV0)) {
                    xNormal = -xNormal;
                }
            }

            for (Asura_Animation_IK_Link *pxLink = (m_pxFirstLink != NULL) ? m_pxFirstLink->GetNextLink() : NULL; pxLink != NULL; pxLink = pxLink->GetNextLink()) {
                Asura_AVector3 xEnd = pxLink->GetPosition() - xNormal * m_fBoneCollisionRadius;
                const float fPenetration = (xV0 - xEnd) * xNormal;
                if (fPenetration > 0.0f) {
                    bool bIntersect = Asura_Physics_System::RayIntersectsTri(xEnd, xNormal, xV0, xV1, xV2, bFacingTowards, fDistance);
                    if (bIntersect) {
                        if (!bFacingTowards || bDoubleSided) {
                            Asura_AVector3 xContactPoint = pxLink->GetPosition() + xNormal * fDistance;
                            if (g_bRenderDebugInfo) {
                                Asura_DebugLineRender::AddLine(pxLink->GetPosition(), xContactPoint, 0xFF00FF00);
                            }
                            pxLink->SetPosition(xContactPoint, true);
                            bDoneSomething = true;
                        }
                    }
                }
            }

            pxFace = pxFace->m_pxNext;
        }
    }
    return bDoneSomething;
}

















// match: 0x00BD3AB0
void Asura_Animation_IK_Chain::UpdateLerpTimer()
{
    if (m_uLerpFrameStamp != Asura_Timers::GetFrameNumber()) {
        float fTargetLerp = m_bAnimVeto ? 0.0f : m_fTargetLerp;
        if (Asura_Maths::Abs(m_fLerp - fTargetLerp) > 0.0f) {
            float fDeltaLerp = fTargetLerp - m_fLerp;
            m_fLerp += (Asura_Maths::Sign(fDeltaLerp) * 10.0f) * Asura_Timers::GetGameTimeSlice();
            if (0.0f > (fTargetLerp - m_fLerp) * fDeltaLerp) {
                m_fLerp = fTargetLerp;
            }
        }
        m_uLerpFrameStamp = Asura_Timers::GetFrameNumber();
    }





    ASURA_ASSERT(m_fLerp >= 0.0f && m_fLerp <= 1.0f, "Invalid weight for lerp lerp");
}
// match: 0x00BD3D40
bool Asura_Animation_IK_Chain::SolveInitFunction()
{
    for (Asura_Animation_IK_Link *pxLink = m_pxFirstLink; pxLink != NULL; pxLink = pxLink->GetNextLink()) {
        pxLink->SetPosition(pxLink->GetAnimPosition(), false);
        pxLink->SetQuat(pxLink->GetAnimQuat(), false);
    }
    return true;
}
// match: 0x00BD3DE0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Animation_IK_Chain::SolveEndFunction()
{
    for (Asura_Animation_IK_Link *pxLink = (m_pxFirstLink != NULL) ? m_pxFirstLink->GetNextLink() : NULL; pxLink != NULL; pxLink = pxLink->GetNextLink()) {
        if (1.0e20f > pxLink->GetLastPosition().GetX()) {
            if (!m_bNoPosSmoothing) {
                const float fMaxDeltaPos = Asura_Timers::GetGameTimeSlice() * m_fPosSmoothingSpeed;
                Asura_AVector3 xNewPos;
                Asura_AVector3 xOldPos = pxLink->GetAnimPosition() + pxLink->GetLastPosition() - pxLink->GetLastAnimPosition();
                Asura_AVector3 xDeltaPos = pxLink->GetPosition() - xOldPos;
                if (xDeltaPos.MagnitudeSquared() <= fMaxDeltaPos * fMaxDeltaPos) {
                    xNewPos = pxLink->GetPosition();
                } else {
                    xDeltaPos.Normalise();
                    xNewPos = xOldPos + xDeltaPos * fMaxDeltaPos;
                }
                pxLink->SetPosition(xNewPos, true);
                if (g_bRenderDebugInfo) {
                    Asura_DebugLineRender::AddLine(pxLink->GetPosition(), xNewPos, 0xFFFF0000);
                }
            }

            if (!m_bNoOriSmoothing && pxLink == m_pxLastLink) {
                const float fMaxDeltaAngle = Asura_Timers::GetGameTimeSlice() * m_fOriSmoothingSpeed;
                Asura_Quat xNewQuat;
                Asura_Quat xInvOldAnimQuat = m_pxLastLink->GetLastAnimQuat();
                xInvOldAnimQuat.Invert();
                Asura_Quat xOldQuat = m_pxLastLink->GetAnimQuat() * xInvOldAnimQuat * m_pxLastLink->GetLastQuat();
                Asura_Quat xDeltaOri = xOldQuat;
                xDeltaOri.Invert();
                xDeltaOri = pxLink->GetQuat() * xDeltaOri;

                Asura_AVector3 xAxis;
                float fAngle = xDeltaOri.ToRotation(xAxis);
                if (0.0f > fAngle) {
                    fAngle *= -1.0f;
                    xAxis *= -1.0f;
                }
                if (fMaxDeltaAngle >= fAngle) {
                    xNewQuat = pxLink->GetQuat();
                } else {
                    xDeltaOri.FromRotation(fMaxDeltaAngle, xAxis);
                    xNewQuat = xDeltaOri * xOldQuat;
                }
                m_pxLastLink->SetQuat(xNewQuat, true);
            }
        }

        pxLink->SetLastPosition(pxLink->GetPosition());
        pxLink->SetLastAnimPosition(pxLink->GetAnimPosition());
        pxLink->SetLastQuat(pxLink->GetQuat());
        pxLink->SetLastAnimQuat(pxLink->GetAnimQuat());
    }

    m_pxFirstLink->SetLastPosition(m_pxFirstLink->GetPosition());
    m_pxFirstLink->SetLastAnimPosition(m_pxFirstLink->GetAnimPosition());
    m_pxFirstLink->SetLastQuat(m_pxFirstLink->GetQuat());
    m_pxFirstLink->SetLastAnimQuat(m_pxFirstLink->GetAnimQuat());

    return true;
}
