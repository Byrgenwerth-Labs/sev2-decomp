#include "Animation/IK/Asura_Animation_IK_Link.h"

















// data: 0x01A43640
const Asura_AVector3 Asura_Animation_IK_Link::s_xNullVector(LargeFloat, LargeFloat, LargeFloat);





// match: 0x00BD89D0
Asura_Animation_IK_Link::Asura_Animation_IK_Link(int iBoneID, int iTwistBoneID)
    : m_xPos(s_xNullVector)
    , m_xAnimPos(s_xNullVector)
    , m_xLastPos(s_xNullVector)
    , m_xLastAnimPos(s_xNullVector)
    , m_xVel(Asura_Maths::ZeroAVector3)
    , m_xBendAxis(0.0f, 1.0f, 0.0f)
    , m_xRollAxis(1.0f, 0.0f, 0.0f)
    , m_xQuat(Asura_Maths::IdentityQuat)
    , m_xAnimQuat(Asura_Maths::IdentityQuat)
    , m_xLastQuat(Asura_Maths::IdentityQuat)
    , m_xLastAnimQuat(Asura_Maths::IdentityQuat)
    , m_iBoneID(iBoneID)
    , m_iTwistBoneID(iTwistBoneID)
    , m_fLength(0.0f)
    , m_xMinAngles(-LargeFloat, -LargeFloat, -LargeFloat)
    , m_xMaxAngles(LargeFloat, LargeFloat, LargeFloat)
    , m_pxPrevLink(NULL)
    , m_pxNextLink(NULL)
{
}

// match: 0x00BD8D30
void Asura_Animation_IK_Link::SetPosition(const Asura_AVector3 &xNewPos, bool bUpdateChain)
{
    if (bUpdateChain && m_pxPrevLink != NULL)
    {
        Asura_AVector3 xOldDir = m_xPos - m_pxPrevLink->m_xPos;
        xOldDir.Normalise();
        Asura_AVector3 xNewDir = xNewPos - m_pxPrevLink->m_xPos;
        xNewDir.Normalise();
        Asura_Quat xDeltaOri;
        xDeltaOri.RotationFromAToB(xOldDir, xNewDir);
        m_pxPrevLink->IncQuat(xDeltaOri, true);
    }
    else
    {
        m_xPos = xNewPos;
    }
}

// match: 0x00BD8EA0
void Asura_Animation_IK_Link::SetQuat(const Asura_Quat &xNewQuat, bool bUpdateChain)
{
    if (bUpdateChain)
    {
        Asura_Quat xInvQuat = m_xQuat;
        xInvQuat.Invert();
        IncQuat(xNewQuat * xInvQuat, true);
    }
    else
    {
        m_xQuat = xNewQuat;
    }
}
// match: 0x00BD8FB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Animation_IK_Link::IncQuat(const Asura_Quat &xIncQuat, bool bUpdateChain)
{
    m_xQuat = xIncQuat * m_xQuat;
    m_xQuat.Normalise();
    if (bUpdateChain)
    {
        for (Asura_Animation_IK_Link *pxLink = m_pxNextLink; pxLink != NULL; pxLink = pxLink->m_pxNextLink)
        {
            Asura_AVector3 xDir = pxLink->m_xPos - m_xPos;
            xDir = xIncQuat.RotateVector(xDir);
            pxLink->m_xPos = m_xPos + xDir;
            pxLink->m_xQuat = xIncQuat * pxLink->m_xQuat;
        }
    }
}

// match: 0x00BD9160
bool Asura_Animation_IK_Link::SatisfyAngularConstraints()
{
    bool bRet = false;
    Asura_Euler_3 xEuler;
    m_xQuat.ToEuler(xEuler);
    if (xEuler.x < m_xMinAngles.x)
    {
        xEuler.x = m_xMinAngles.x;
        bRet = true;
    }
    else if (xEuler.x > m_xMaxAngles.x)
    {
        xEuler.x = m_xMaxAngles.x;
        bRet = true;
    }
    if (xEuler.y < m_xMinAngles.y)
    {
        xEuler.y = m_xMinAngles.y;
        bRet = true;
    }
    else if (xEuler.y > m_xMaxAngles.y)
    {
        xEuler.y = m_xMaxAngles.y;
        bRet = true;
    }
    if (xEuler.z < m_xMinAngles.z)
    {
        xEuler.z = m_xMinAngles.z;
        bRet = true;
    }
    else if (xEuler.z > m_xMaxAngles.z)
    {
        xEuler.z = m_xMaxAngles.z;
        bRet = true;
    }
    if (bRet)
    {
        Asura_Quat xQuat;
        xQuat.FromEuler(xEuler);
        SetQuat(xQuat, true);
    }
    return bRet;
}
