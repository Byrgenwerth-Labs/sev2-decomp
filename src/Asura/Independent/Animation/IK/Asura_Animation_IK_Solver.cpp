#include "Animation/IK/Asura_Animation_IK_Solver.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Animation/IK/Asura_Animation_IK_Chain.h"
#include "Animation/IK/Asura_Animation_IK_Template.h"
#include "Animation/IK/Asura_Animation_IK_Template_System.h"
#include "Core/Asura_Timers.h"
#include "Interface/Asura_CommandConsole.h"
#include <float.h>

// data: 0x01A2C4D4
static bool g_bEnableIK = true;
// data: 0x01A2C4D8
static float g_fRootBoneOffsetSmoothing = 0.2f;
















// match: 0x00BD9CB0
void Asura_Animation_IK_Solver::AddConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Animation.IK.Enable", &g_bEnableIK);
    Asura_CommandConsole::AddVar(L"Animation.IK.RootBoneOffsetSmoothing", &g_fRootBoneOffsetSmoothing, 0.0f, FLT_MAX);
}







// match: 0x00BD9D30
Asura_Animation_IK_Solver::Asura_Animation_IK_Solver()
    : m_pxFirstChain(NULL), m_eRootBoneLerpState(ROOT_BONE_IN), m_xRootBoneDisplacement(Asura_Maths::ZeroVector3)
    , m_fLerp(1.0f), m_fRootBoneShift(LargeFloat), m_fRootBoneLerp(1.0f), m_fRootBoneLerpTime(0.0f), m_fRootBoneMaxMovement(1.0f)
{
}

// match: 0x00BD9E20
Asura_Animation_IK_Solver::~Asura_Animation_IK_Solver()
{
    Clear();
}
// match: 0x00BD9ED0
void Asura_Animation_IK_Solver::Shutdown()
{
    m_xRootBoneDisplacement = Asura_Maths::ZeroVector3;
    Clear();
}
// match: 0x00BD9F40
Asura_Animation_IK_Solver *Asura_Animation_IK_Solver::CreateFromTemplate(unsigned int uTemplate, Asura_Animation *pxAnim)
{
    const Asura_Animation_IK_Template *pxTemplate = Asura_Animation_IK_Template_System::FindTemplate(uTemplate);
    if (pxTemplate == NULL) {
        return NULL;
    }




    Asura_Animation_IK_Solver *pxSolver = new Asura_Animation_IK_Solver();
    pxTemplate->SetupIKSolver(pxSolver, pxAnim);
    return pxSolver;
}


// match: 0x00BDA020
void Asura_Animation_IK_Solver::AddChain(Asura_Animation_IK_Chain &xNewChain, unsigned int uChainID)
{
    if (m_pxFirstChain == NULL) {
        m_pxFirstChain = &xNewChain;
    } else {
        Asura_Animation_IK_Chain *pxChain = m_pxFirstChain;
        if (pxChain == &xNewChain) {




            ASURA_ASSERT(false, "Chain already added");
            return;
        }
        while (pxChain->GetNextChain()) {
            if (pxChain->GetNextChain() == &xNewChain) {


                ASURA_ASSERT(false, "Chain already added");
                return;
            }
            pxChain = pxChain->GetNextChain();
        }
        pxChain->SetNextChain(&xNewChain);
    }

    if (uChainID != 0) {
        m_xChainCollection.AddNode(uChainID, &xNewChain);
    }
}







// match: 0x00BDA4D0
ChainAndCollection::ChainAndCollection(Asura_Animation_IK_Chain *pxChain, Asura_TemplateHashTree<Asura_Animation_IK_Chain *> &xCollection)
    : m_pxChain(pxChain), m_xCollection(xCollection)
{
}




// match: 0x00BDA210
bool Asura_Animation_IK_Solver::Traverse_RemoveFromCollection(unsigned int uChainID, Asura_Animation_IK_Chain **const ppxChain, void *pUserData)
{
    ChainAndCollection *pxChainAndCollection = static_cast<ChainAndCollection *>(pUserData);
    if (*ppxChain == pxChainAndCollection->m_pxChain) {
        return pxChainAndCollection->m_xCollection.DeleteNode(uChainID);
    }

    return false;
}

// match: 0x00BDA280
void Asura_Animation_IK_Solver::RemoveChain(Asura_Animation_IK_Chain &xChainToRemove)
{
    ASURA_ASSERT(!xChainToRemove.IsOwnedBySolver(), "Not expecting IK chains created by templates to be removed in this way");
    if (&xChainToRemove == m_pxFirstChain) {
        m_pxFirstChain = m_pxFirstChain->GetNextChain();
    } else {
        Asura_Animation_IK_Chain *pxChain = m_pxFirstChain;
        while (pxChain != NULL && pxChain->GetNextChain() != &xChainToRemove) {
            pxChain = pxChain->GetNextChain();
        }





        ASURA_ASSERT(pxChain, "Chain not found in list");
        if (pxChain != NULL) {
            pxChain->SetNextChain(xChainToRemove.GetNextChain());
        }
    }
    xChainToRemove.SetNextChain(NULL);

    ChainAndCollection xUserData(&xChainToRemove, m_xChainCollection);
    m_xChainCollection.Traverse(Traverse_RemoveFromCollection, &xUserData);
}


// match: 0x00BDA520
void Asura_Animation_IK_Solver::RemoveChain(const unsigned int uChainID)
{
    Asura_Animation_IK_Chain **ppxChain = m_xChainCollection.GetDataByHash(uChainID, true);
    if (ppxChain != NULL && *ppxChain != NULL) {
        RemoveChain(**ppxChain);
    }
}

// match: 0x00BDA5A0
void Asura_Animation_IK_Solver::Clear()
{
    Asura_Animation_IK_Chain *pxChain = m_pxFirstChain;
    while (pxChain != NULL) {
        Asura_Animation_IK_Chain *pxNextChain = pxChain->GetNextChain();
        if (pxChain->IsOwnedBySolver()) {
            delete pxChain;
        } else {
            pxChain->Shutdown();
        }
        pxChain = pxNextChain;
    }
    m_pxFirstChain = NULL;
    m_xChainCollection.Reset();
}







// match: 0x00BDA6B0
Asura_Animation_IK_Chain *Asura_Animation_IK_Solver::FindChain(const unsigned int uChainID) const
{
    Asura_Animation_IK_Chain **ppxChain = m_xChainCollection.GetDataByHash(uChainID, true);
    if (ppxChain != NULL && *ppxChain != NULL) {
        return *ppxChain;
    }
    return NULL;
}


// match: 0x00BDA730
bool Asura_Animation_IK_Solver::SetChainEnabled(const unsigned int uChainID, const bool bEnable)
{
    Asura_Animation_IK_Chain **ppxChain = m_xChainCollection.GetDataByHash(uChainID, true);
    if (ppxChain != NULL && *ppxChain != NULL) {
        (*ppxChain)->SetAnimVeto(!bEnable);
        return true;
    }
    return false;
}




// match: 0x00BDA830
bool Asura_Animation_IK_Solver::IsChainActive(const unsigned int uChainID) const
{
    Asura_Animation_IK_Chain **ppxChain = m_xChainCollection.GetDataByHash(uChainID, true);
    if (ppxChain != NULL && *ppxChain != NULL) {
        return (*ppxChain)->IsActive();
    }
    return false;
}


// match: 0x00BDA8B0
void Asura_Animation_IK_Solver::EnableRootBoneMovement(const float fLerpTime)
{
    m_fRootBoneLerpTime = fLerpTime;
    if (m_eRootBoneLerpState != ROOT_BONE_IN) {
        m_eRootBoneLerpState = ROOT_BONE_LERP_IN;
    }
}

// match: 0x00BDA910
void Asura_Animation_IK_Solver::DisableRootBoneMovement(const float fLerpTime)
{
    m_fRootBoneLerpTime = fLerpTime;
    if (m_eRootBoneLerpState != ROOT_BONE_OUT) {
        m_eRootBoneLerpState = ROOT_BONE_LERP_OUT;
    }
}

// match: 0x00BDA970
// stop: VC9 -ZI temp layout ($T id mod 1024) only; relocation CRC exact after splitting IsActive && IsRootBoneMover into nested ifs per line table (+0x017C L282)
void Asura_Animation_IK_Solver::UpdateBones(const Asura_Animation &xAnim, Asura_Hierarchy_Tween &xTweenStore) {
    UpdateRootBoneLerp();

    if (m_fLerp > 0.0f && g_bEnableIK) {
        for (Asura_Animation_IK_Chain *pxChain = m_pxFirstChain; pxChain != NULL; pxChain = pxChain->GetNextChain()) {
            pxChain->GetBoneDataFromAnim(xAnim, xTweenStore);
        }

        float fMaxDist = -LargeFloat;
        if (m_fRootBoneShift != LargeFloat) {
            fMaxDist = m_fRootBoneShift;






            ASURA_ASSERT(m_eRootBoneLerpState != ROOT_BONE_LERP_OUT && m_eRootBoneLerpState != ROOT_BONE_OUT, "Root bone shift is enabled but root bone movement is disabled!");
        } else {
            for (Asura_Animation_IK_Chain *pxChain = m_pxFirstChain; pxChain != NULL; pxChain = pxChain->GetNextChain()) {
                Asura_AVector3 xTargetPos;
                if (pxChain->GetTarget(&xTargetPos, NULL, true)) {
                    if (pxChain->IsActive()) {
                        if (pxChain->IsRootBoneMover()) {
                            float fDist = xTargetPos.GetY() - pxChain->GetEndPosition().GetY();
                            if (fDist > fMaxDist) {
                                fMaxDist = fDist;
                            }
                        }
                    }
                } else {
                    pxChain->Disable(false);
                }
            }
        }

        if (m_xRootBoneDisplacement.MagnitudeSquared() > 1e-10f || (fMaxDist > 0.01f && 2.0f * m_fRootBoneMaxMovement > fMaxDist)) {
            if (fMaxDist > m_fRootBoneMaxMovement) {
                fMaxDist = 2.0f * m_fRootBoneMaxMovement - fMaxDist;
            }
            fMaxDist = Asura_Maths::Max(fMaxDist, 0.0f);

            Asura_Vector_3 xPositionDelta = Asura_Vector_3(0.0f, 1.0f, 0.0f) * fMaxDist * m_fLerp * m_fRootBoneLerp;
            m_xRootBoneDisplacement.Lerp(xPositionDelta, Asura_Maths::ClampToRange(Asura_Timers::GetGameTimeScale() * g_fRootBoneOffsetSmoothing, 0.0f, 1.0f));

            Asura_Vector_3 xRootBonePos;
            xTweenStore.GetBoneData(0).GetPosition(xRootBonePos);
            xRootBonePos += m_xRootBoneDisplacement;
            xTweenStore.GetBoneData(0).SetPosition(xRootBonePos);

            xAnim.UpdateAttachmentLocations();

            for (Asura_Animation_IK_Chain *pxChain = m_pxFirstChain; pxChain != NULL; pxChain = pxChain->GetNextChain()) {
                Asura_AVector3 xWSPosDelta(m_xRootBoneDisplacement);
                xWSPosDelta = xAnim.GetOrientQuat().RotateVector(xWSPosDelta);
                pxChain->Enable(false);
                pxChain->MoveEverything(xWSPosDelta, Asura_Maths::IdentityQuat, Asura_Maths::ZeroAVector3);
            }
        }

        for (Asura_Animation_IK_Chain *pxChain = m_pxFirstChain; pxChain != NULL; pxChain = pxChain->GetNextChain()) {
            if (pxChain->GetTarget(NULL, NULL, false)) {
                if (pxChain->IsActive()) {
                    pxChain->Solve();
                    pxChain->PushBoneDataToAnim(xAnim, xTweenStore, m_fLerp);
                }
            } else {
                pxChain->Disable(false);
            }
        }
    } else {
        m_xRootBoneDisplacement.Zero();
    }
}


























// match: 0x00BDB3D0
void Asura_Animation_IK_Solver::UpdateRootBoneLerp()
{
    switch (m_eRootBoneLerpState) {
    case ROOT_BONE_LERP_IN:
        if (m_fRootBoneLerpTime > 0.0f) {
            m_fRootBoneLerp += Asura_Timers::GetGameTimeSlice() / m_fRootBoneLerpTime;
            if (m_fRootBoneLerp > 1.0f) {
                m_eRootBoneLerpState = ROOT_BONE_IN;
                m_fRootBoneLerp = 1.0f;
            }
        } else {
            m_eRootBoneLerpState = ROOT_BONE_IN;
            m_fRootBoneLerp = 1.0f;
        }
        break;

    case ROOT_BONE_LERP_OUT:
        if (m_fRootBoneLerpTime > 0.0f) {
            m_fRootBoneLerp -= Asura_Timers::GetGameTimeSlice() / m_fRootBoneLerpTime;
            if (0.0f > m_fRootBoneLerp) {
                m_eRootBoneLerpState = ROOT_BONE_OUT;
                m_fRootBoneLerp = 0.0f;
            }
        } else {
            m_eRootBoneLerpState = ROOT_BONE_OUT;
            m_fRootBoneLerp = 0.0f;
        }
        break;

    default:
        break;
    }
}
