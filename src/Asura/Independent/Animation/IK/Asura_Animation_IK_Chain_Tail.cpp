#include "Animation/IK/Asura_Animation_IK_Chain_Tail.h"
#include "Animation/IK/Asura_Animation_IK_Link.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Interface/Asura_CommandConsole.h"

// data: 0x01A43635
static bool dvs_bRenderDebugInfo = false;



























// match: 0x00BD7860
// Asura_Animation_IK_Chain_Tail::Asura_Animation_IK_Chain_Tail
Asura_Animation_IK_Chain_Tail::Asura_Animation_IK_Chain_Tail(const int *piBoneIDs, const int *piTwistBoneIDs)
    : PARENT(piBoneIDs, piTwistBoneIDs)
{
    m_fAnimAttraction = 0.5f;
    m_fDrag = 0.65f;
    m_fGravity = 0.01f;
    m_fSpringBack = 0.2f;
    m_fSpringShare = 0.5f;
    if (!Asura_CommandConsole::VarExists(L"Animation.IK.Tail.RenderDebugInfo"))
    {
        Asura_CommandConsole::AddVar(L"Animation.IK.Tail.RenderDebugInfo", &dvs_bRenderDebugInfo).SetRemoveType(Asura_CommandConsole::REMOVE_AT_RESET);
    }
}

// match: 0x00BD7AC0
// Asura_Animation_IK_Chain_Tail::~Asura_Animation_IK_Chain_Tail
Asura_Animation_IK_Chain_Tail::~Asura_Animation_IK_Chain_Tail()
{
}

// match: 0x00BD7B20
// Asura_Animation_IK_Chain_Tail::CalculateTarget
bool Asura_Animation_IK_Chain_Tail::CalculateTarget()
{
    return true;
}

// match: 0x00BD7B60
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Animation_IK_Chain_Tail::SolveLoopFunction
bool Asura_Animation_IK_Chain_Tail::SolveLoopFunction()
{
    bool bDoneSomething = false;
    for (Asura_Animation_IK_Link *pxLink = m_pxFirstLink; pxLink != NULL; pxLink = pxLink->GetNextLink())
    {
        if (pxLink->GetPrevLink())
        {
            Asura_AVector3 xGravityEffect(0.0f, m_fGravity, 0.0f);
            if (dvs_bRenderDebugInfo)
            {
                Asura_DebugLineRender::AddLine(pxLink->GetPosition(), pxLink->GetPosition() + xGravityEffect, 0xFFFFFFFF);
            }
            pxLink->IncPosition(xGravityEffect);
        }
        CollideNodes();
        if (pxLink->GetNextLink())
        {
            if (!pxLink->GetQuat().ApproximatelyEquals(pxLink->GetAnimQuat(), 1.0e-6f))
            {
                Asura_Quat xPrevOri;
                if (pxLink->GetPrevLink())
                {
                    xPrevOri = pxLink->GetPrevLink()->GetQuat();
                }
                else
                {
                    xPrevOri = m_xChainOri;
                }
                Asura_Quat xInvPrevOri = xPrevOri;
                xInvPrevOri.Invert();
                Asura_Quat xDeltaOri = pxLink->GetQuat();
                xDeltaOri.Invert();
                xDeltaOri = pxLink->GetAnimQuat() * xDeltaOri;
                xDeltaOri = xInvPrevOri * xDeltaOri * xPrevOri;
                xDeltaOri = xDeltaOri.ScaleRotation(m_fSpringBack);
                xDeltaOri = xPrevOri * xDeltaOri * xInvPrevOri;
                xDeltaOri.Normalise();
                if (dvs_bRenderDebugInfo)
                {
                    Asura_AVector3 xRotVec = xDeltaOri.RotateVector(pxLink->GetNextLink()->GetPosition() - pxLink->GetPosition());
                    xRotVec += pxLink->GetPosition();
                    Asura_DebugLineRender::AddLine(pxLink->GetNextLink()->GetPosition(), xRotVec, 0xFF0000FF);
                }
                pxLink->IncQuat(xDeltaOri, true);
                if (pxLink->GetPrevLink())
                {
                    xDeltaOri.Invert();
                    xDeltaOri = xDeltaOri.ScaleRotation(m_fSpringShare);
                    xDeltaOri.Normalise();
                    if (dvs_bRenderDebugInfo)
                    {
                        Asura_AVector3 xRotVec = xDeltaOri.RotateVector(pxLink->GetPosition() - pxLink->GetPrevLink()->GetPosition());
                        xRotVec += pxLink->GetPrevLink()->GetPosition();
                        Asura_DebugLineRender::AddLine(pxLink->GetPosition(), xRotVec, 0xFFFFFF00);
                    }
                    pxLink->GetPrevLink()->IncQuat(xDeltaOri, true);
                }
                bDoneSomething = true;
            }
        }
    }
    return bDoneSomething;
}

// match: 0x00BD8240
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Animation_IK_Chain_Tail::SolveEndFunction
bool Asura_Animation_IK_Chain_Tail::SolveEndFunction()
{
    for (Asura_Animation_IK_Link *pxLink = m_pxFirstLink ? m_pxFirstLink->GetNextLink() : NULL; pxLink != NULL; pxLink = pxLink->GetNextLink())
    {
        if (pxLink->GetLastPosition().GetX() < 1.0e20f)
        {
            pxLink->IncVelocity((pxLink->GetPosition() - pxLink->GetLastPosition()) * m_fAnimAttraction * Asura_Timers::GetFrameRate());
            pxLink->SetVelocity(pxLink->GetVelocity() * (1.0f - Asura_Maths::ClampToRange(m_fDrag, 0.0f, 1.0f)));
            Asura_AVector3 xNewPos = pxLink->GetLastPosition() + pxLink->GetVelocity() * Asura_Timers::GetGameTimeSlice();
            if (dvs_bRenderDebugInfo)
            {
                Asura_DebugLineRender::AddLine(pxLink->GetPosition(), xNewPos, 0xFFFF0000);
            }
            pxLink->SetPosition(xNewPos, true);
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
