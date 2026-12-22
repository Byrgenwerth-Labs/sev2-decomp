#include "Animation/IK/Asura_Animation_IK_Chain_LOS.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/IK/Asura_Animation_IK_Link.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_Entity_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"
// data: 0x01922B60
static const float fLAST_LOS_ORIGIN_INITIAL_COMPONENT = 1.0e15f;
// data: 0x01A4361C
static bool g_bRenderDebugInfo = false;















// match: 0x00BD4A00
void Asura_Animation_IK_Chain_LOS::AddConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Animation.IK.RenderLOSDebugInfo", &g_bRenderDebugInfo);
}



















// match: 0x00BD4A60
Asura_Animation_IK_Chain_LOS::Asura_Animation_IK_Chain_LOS(const unsigned int uNumBones, const Asura_AVector3 &xLocalLOSDirection)
    : PARENT(uNumBones)
    , m_xExclusionFunctor(m_xLOSOutputData)
    , m_xLOSDirection(xLocalLOSDirection)
    , m_xLastLOSOrigin(fLAST_LOS_ORIGIN_INITIAL_COMPONENT, fLAST_LOS_ORIGIN_INITIAL_COMPONENT, fLAST_LOS_ORIGIN_INITIAL_COMPONENT)
    , m_xLastAnimPosition(Asura_Maths::ZeroVector3)
    , m_bTestAgainstEverything(false)
    , m_bLosDirectionInObjectSpace(true)
    , m_xLOSInputData(Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, 0, 0.0f, false, 32)
    , m_uLOSDataFrameStamp(0)
    , m_iLockTargetFlag(0)
    , m_fCosMaxAngleOfSurfaceToConsider(-1.0f)
    , m_fLastLOSDistToInt(0.0f)
    , m_pxExternalLOSFunctorWrapper(NULL)
{
    m_xLOSOutputData.Reset(LargeFloat);
}









// match: 0x00BD4E30
Asura_Animation_IK_Chain_LOS::Asura_Animation_IK_Chain_LOS(const int *piBoneIDs, const int *piTwistBoneIDs, const Asura_AVector3 &xLocalLOSDirection)
    : PARENT(piBoneIDs, piTwistBoneIDs)
    , m_xExclusionFunctor(m_xLOSOutputData)
    , m_xLOSDirection(xLocalLOSDirection)
    , m_xLastLOSOrigin(fLAST_LOS_ORIGIN_INITIAL_COMPONENT, fLAST_LOS_ORIGIN_INITIAL_COMPONENT, fLAST_LOS_ORIGIN_INITIAL_COMPONENT)
    , m_xLastAnimPosition(Asura_Maths::ZeroVector3)
    , m_bTestAgainstEverything(false)
    , m_bLosDirectionInObjectSpace(true)
    , m_xLOSInputData(Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, 0, 0.0f, false, 32)
    , m_uLOSDataFrameStamp(0)
    , m_iLockTargetFlag(0)
    , m_fCosMaxAngleOfSurfaceToConsider(-1.0f)
    , m_fLastLOSDistToInt(0.0f)
    , m_pxExternalLOSFunctorWrapper(NULL)
{
    m_xLOSOutputData.Reset(LargeFloat);
}
// match: 0x00BD5010
Asura_Animation_IK_Chain_LOS::~Asura_Animation_IK_Chain_LOS()
{
    delete m_pxExternalLOSFunctorWrapper;
}
// match: 0x00BD50E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Animation_IK_Chain_LOS::CalculateTarget() {
    Asura_AVector3 xEndPos = m_pxLastLink->GetPosition();
    if (xEndPos.GetX() > 1.0e20f) {
        xEndPos = m_pxLastLink->GetAnimPosition();
        if (xEndPos.GetX() > 1.0e20f) {
            return false;
        }
    }

    m_uLOSDataFrameStamp = Asura_Timers::GetFrameNumber();

    if (!(m_iAnimFlagsForLastFrame & m_iLockTargetFlag) || m_xLOSInputData.m_xDirection == Asura_Maths::ZeroVector3) {
        Asura_AVector3 xWSLOSDirection = m_xLOSDirection;
        if (m_bLosDirectionInObjectSpace) {
            xWSLOSDirection = m_xAnimOrientation.RotateVector(xWSLOSDirection);
        }

        const float fLOSRange = 3.0f + m_fGroundOffset;
        m_xLOSInputData.m_xOrigin = Asura_Vector_3(xEndPos - xWSLOSDirection);
        m_xLOSInputData.m_xDirection = Asura_Vector_3(xWSLOSDirection);
        m_xLOSInputData.m_fInitialMaximumRange = fLOSRange;
    }

    if (m_xLOSInputData.m_xOrigin.ApproximatelyEquals(m_xLastLOSOrigin, 0.001f)) {
        Asura_Vector_3 xOriginDisplacement = m_xLOSInputData.m_xOrigin - m_xLastLOSOrigin;
        const float fNegHeightOfDispAbovePlane = xOriginDisplacement * m_xLOSOutputData.m_xNormal;
        const float fNegCosAng = m_xLOSInputData.m_xDirection * m_xLOSOutputData.m_xNormal;
        m_xLOSOutputData.m_fDistanceToIntersection = m_fLastLOSDistToInt - fNegHeightOfDispAbovePlane / fNegCosAng;
        m_xLOSOutputData.m_fDistanceToIntersection -= (m_xLastAnimPosition - Asura_Vector_3(m_xAnimPosition)) * m_xLOSInputData.m_xDirection;
    } else {
        m_xLastAnimPosition = Asura_Vector_3(m_xAnimPosition);
        m_xLastLOSOrigin = m_xLOSInputData.m_xOrigin;
        m_xLOSOutputData.Reset(m_xLOSInputData.m_fInitialMaximumRange);
        m_xLOSOutputData = *Asura_LOS::TestAgainstEnvironment(&m_xLOSInputData);
        if (m_bTestAgainstEverything) {
            if (m_pxExternalLOSFunctorWrapper != NULL) {
                m_pxExternalLOSFunctorWrapper->TestEntitiesWithLOSFunctor(m_xLOSInputData, m_xLOSOutputData);
            } else {
                Asura_Entity_System::TestEntitiesWithLOSFunctor(&m_xLOSInputData, m_xExclusionFunctor);
            }

            if (m_xLOSOutputData.m_uHitEntity != 0) {
                m_xLOSOutputData.m_bHitEnvironment = false;
            }
        }
        m_fLastLOSDistToInt = m_xLOSOutputData.m_fDistanceToIntersection;
    }

    if (g_bRenderDebugInfo) {
        Asura_DebugLineRender::AddLine(
            m_xLOSInputData.m_xOrigin,
            m_xLOSInputData.m_xOrigin + m_xLOSInputData.m_xDirection * (3.0f + m_fGroundOffset),
            m_xLOSOutputData.m_bHitEnvironment ? 0xFF00FF00 : (m_xLOSOutputData.m_uHitEntity != 0 ? 0xFF0000FF : 0xFFFF0000));
        Asura_DebugLineRender::AddLine(
            m_xLOSInputData.m_xOrigin + m_xLOSInputData.m_xDirection - Asura_Vector_3(0.1f, 0.0f, 0.0f),
            m_xLOSInputData.m_xOrigin + m_xLOSInputData.m_xDirection + Asura_Vector_3(0.1f, 0.0f, 0.0f),
            0xFFFFFFFF);
        Asura_DebugLineRender::AddLine(
            m_xLOSInputData.m_xOrigin + m_xLOSInputData.m_xDirection - Asura_Vector_3(0.0f, 0.0f, 0.1f),
            m_xLOSInputData.m_xOrigin + m_xLOSInputData.m_xDirection + Asura_Vector_3(0.0f, 0.0f, 0.1f),
            0xFFFFFFFF);
    }

    if ((m_xLOSOutputData.m_bHitEnvironment || m_xLOSOutputData.m_uHitEntity != 0) &&
        (m_xLOSOutputData.m_xNormal * -m_xLOSInputData.m_xDirection) > m_fCosMaxAngleOfSurfaceToConsider) {
        Asura_AVector3 xLOSOrigin(m_xLOSInputData.m_xOrigin);
        Asura_AVector3 xWSNormal(m_xLOSOutputData.m_xNormal);
        Asura_AVector3 xWSLOSDirection(m_xLOSInputData.m_xDirection);






















        ASURA_ASSERT(Asura_Maths::Abs( xWSNormal.MagnitudeSquared() - 1.0f ) < 2.0e-4f, "Normal not normalised");
        ASURA_ASSERT(Asura_Maths::Abs( xWSLOSDirection.MagnitudeSquared() - 1.0f ) < 2.0e-4f, "LOS direction not normalised");

        Asura_AVector3 xLocalUp = m_xAnimOrientation.RotateVector(Asura_AVector3(0.0f, -1.0f, 0.0f));
        m_xTargetOrientationDelta.RotationFromAToB(xLocalUp, xWSNormal);

        Asura_AVector3 xLocalNormal = m_xAnimInvOrientation.RotateVector(xWSNormal);
        float fOffset = m_fGroundOffset / Asura_Maths::Max(0.5f, -xLocalNormal.GetY());
        m_xTargetPosition = xLOSOrigin + xWSLOSDirection * (m_xLOSOutputData.m_fDistanceToIntersection - fOffset);

        if (g_bRenderDebugInfo) {
            Asura_DebugLineRender::AddLine(
                m_xTargetPosition - Asura_AVector3(0.1f, 0.0f, 0.0f),
                m_xTargetPosition + Asura_AVector3(0.1f, 0.0f, 0.0f),
                m_xLOSOutputData.m_bHitEnvironment ? 0xFF00FF00 : 0xFF0000FF);
            Asura_DebugLineRender::AddLine(
                m_xTargetPosition - Asura_AVector3(0.0f, 0.0f, 0.1f),
                m_xTargetPosition + Asura_AVector3(0.0f, 0.0f, 0.1f),
                m_xLOSOutputData.m_bHitEnvironment ? 0xFF00FF00 : 0xFF0000FF);
        }

        return true;
    } else {
        return false;
    }
}

// match: 0x00BD6140
bool Asura_Animation_IK_Chain_LOS::ExceptionFunctor::ShouldIgnore(const unsigned int uGuid, const Asura_Entity_Renderable &xEntity) const
{
    return uGuid == xEntity.GetGuid();
}

// match: 0x00BD61B0
bool Asura_Animation_IK_Chain_LOS::ExceptionFunctor::TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData)
{
    bool bDoTest = true;

    if (m_ausClassification != NULL) {
        for (unsigned int uClassificationItr = 0; uClassificationItr < m_uNumClassificationExceptions && bDoTest; ++uClassificationItr) {
            if (xEntity.GetClassification() == m_ausClassification[uClassificationItr]) {
                bDoTest = false;
            }
        }
    }

    if (m_auGuid != NULL && bDoTest) {
        for (unsigned int uGuidItr = 0; uGuidItr < m_uNumGuidExceptions && bDoTest; ++uGuidItr) {
            if (xEntity.GetGuid() == m_auGuid[uGuidItr]) {
                bDoTest = false;
            }
        }
    }

    if (bDoTest) {
        return xEntity.LOSTest(&xInputData, &m_rxOutData);
    }

    return false;
}
