#include "Animation/Asura_Hierarchy_Tween.h"



























































// match: 0x00BC8900
// Asura_Hierarchy_Tween::SetNumberOfBones
void Asura_Hierarchy_Tween::SetNumberOfBones(const unsigned int uNumberOfBones)
{
    if (uNumberOfBones != m_uNumberOfBones)
    {

        DeleteTweenStore();


        m_uFlags = 0;

        m_xVelocity.Zero();
        m_xAngularVelocityAxis = Asura_Vector_3(0.0f, 0.0f, 1.0f);
        m_fAngularVelocityAngle = 0.0f;
        m_xMovementOffsetPosition.Zero();
        m_xMovementOffsetQuat.Identity();
        m_pxBoneData = new Asura_Hierarchy_TweenStore_BoneData[uNumberOfBones];

        m_uNumberOfBones = uNumberOfBones;
    }
}
// match: 0x00BC8B10
// Asura_Hierarchy_Tween::DeleteTweenStore
void Asura_Hierarchy_Tween::DeleteTweenStore()
{
    delete[] m_pxBoneData;
    m_pxBoneData = NULL;
    m_uFlags = 0;
    Invalidate();
}
// match: 0x00BC8BA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Hierarchy_Tween::Copy
void Asura_Hierarchy_Tween::Copy(const Asura_Hierarchy_Tween *pxTween) {
    delete[] m_pxBoneData;

    m_pxBoneData = new Asura_Hierarchy_TweenStore_BoneData[pxTween->m_uNumberOfBones];
    m_uFlags = pxTween->m_uFlags;
    Asura_Mem::Copy(m_auBoneDataValid, pxTween->m_auBoneDataValid, sizeof(m_auBoneDataValid));
    Asura_Mem::Copy(m_auBoneDataDelta, pxTween->m_auBoneDataDelta, sizeof(m_auBoneDataDelta));
    m_xVelocity = pxTween->m_xVelocity;
    m_xAngularVelocityAxis = pxTween->m_xAngularVelocityAxis;
    m_fAngularVelocityAngle = pxTween->m_fAngularVelocityAngle;
    m_xMovementOffsetPosition = pxTween->m_xMovementOffsetPosition;
    m_xMovementOffsetQuat = pxTween->m_xMovementOffsetQuat;
    for (unsigned int u = 0; u < m_uNumberOfBones; ++u)
    {
        m_pxBoneData[u] = pxTween->m_pxBoneData[u];
    }
}
