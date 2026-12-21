#pragma once

class Asura_Animation_IK_Link {
public:
    Asura_Animation_IK_Link(int iBoneID, int iTwistBoneID);

    // match: 0x00BCEEB0
    const Asura_AVector3 &GetPosition() const { return m_xPos; }
    // match: 0x00BCEEF0
    const Asura_AVector3 &GetAnimPosition() const { return m_xAnimPos; }
    // match: 0x00BD44D0
    const Asura_AVector3 &GetLastPosition() const { return m_xLastPos; }
    // match: 0x00BD4510
    const Asura_AVector3 &GetLastAnimPosition() const { return m_xLastAnimPos; }
    // match: 0x00BD85F0
    const Asura_AVector3 &GetVelocity() const { return m_xVel; }
    // match: 0x00BD2AF0
    const Asura_AVector3 &GetBendAxis() const { return m_xBendAxis; }
    // match: 0x00BD0A50
    const Asura_AVector3 &GetRollAxis() const { return m_xRollAxis; }
    // match: 0x00BCFC60
    const Asura_Quat &GetQuat() const { return m_xQuat; }
    // match: 0x00BCEF30
    const Asura_Quat &GetAnimQuat() const { return m_xAnimQuat; }
    // match: 0x00BD4550
    const Asura_Quat &GetLastQuat() const { return m_xLastQuat; }
    // match: 0x00BD4590
    const Asura_Quat &GetLastAnimQuat() const { return m_xLastAnimQuat; }
    // match: 0x00BD2B30
    float GetLength() const { return m_fLength; }
    // match: 0x00BCEF70
    int GetBoneID() const { return m_iBoneID; }
    // match: 0x00BCFCA0
    int GetTwistBoneID() const { return m_iTwistBoneID; }
    void SetPosition(const Asura_AVector3 &xNewPos, bool bUpdateChain);
    void SetQuat(const Asura_Quat &xNewQuat, bool bUpdateChain);
    void IncQuat(const Asura_Quat &xIncQuat, bool bUpdateChain);

    // match: 0x00BCEFB0
    void SetAnimPosition(const Asura_AVector3 &xAnimPos) { m_xAnimPos = xAnimPos; }
    // match: 0x00BD45D0
    void SetLastAnimPosition(const Asura_AVector3 &xLastAnimPos) { m_xLastAnimPos = xLastAnimPos; }
    // match: 0x00BD10E0
    void SetLastPosition(const Asura_AVector3 &xLastPos) { m_xLastPos = xLastPos; }
    // match: 0x00BD8630
    void SetVelocity(const Asura_AVector3 &xNewVel) { m_xVel = xNewVel; }
    // match: 0x00BCF010
    void SetAnimQuat(const Asura_Quat &xAnimQuat) { m_xAnimQuat = xAnimQuat; }
    // match: 0x00BD4630
    void SetLastQuat(const Asura_Quat &xLastQuat) { m_xLastQuat = xLastQuat; }
    // match: 0x00BD46A0
    void SetLastAnimQuat(const Asura_Quat &xLastAnimQuat) { m_xLastAnimQuat = xLastAnimQuat; }
    // match: 0x00BCF080
    void SetLength(float fLength) { m_fLength = fLength; }
    // match: 0x00BCDC70
    void SetBoneID(int iBoneID) { m_iBoneID = iBoneID; }
    // match: 0x00BCDCC0
    void SetTwistBoneID(int iTwistBoneID) { m_iTwistBoneID = iTwistBoneID; }
    // match: 0x00BD81C0
    // Asura_Animation_IK_Link::IncPosition
    void IncPosition(const Asura_AVector3 &xIncPos) { SetPosition(m_xPos + xIncPos, true); }
    // match: 0x00BD8690
    void IncVelocity(const Asura_AVector3 &xIncVel) { m_xVel += xIncVel; }
    // match: 0x00BD0A90
    void SetAxes(const Asura_AVector3 &xBendAxis, const Asura_AVector3 &xRollAxis) { m_xBendAxis = xBendAxis; m_xRollAxis = xRollAxis; }
    void SetAngularConstraintRange(const Asura_Euler_3 &xMinAngles, const Asura_Euler_3 &xMaxAngles);
    bool SatisfyAngularConstraints();

    // match: 0x00BCF0D0
    Asura_Animation_IK_Link *GetPrevLink() const { return m_pxPrevLink; }
    // match: 0x00BCCE50
    void SetPrevLink(Asura_Animation_IK_Link *xPrevLink) { m_pxPrevLink = xPrevLink; }
    // match: 0x00BCD7E0
    Asura_Animation_IK_Link *GetNextLink() const { return m_pxNextLink; }
    // match: 0x00BCCEA0
    void SetNextLink(Asura_Animation_IK_Link *xNextLink) { m_pxNextLink = xNextLink; }

    static const Asura_AVector3 s_xNullVector;

private:
    Asura_AVector3 m_xPos;
    Asura_AVector3 m_xAnimPos;
    Asura_AVector3 m_xLastPos;
    Asura_AVector3 m_xLastAnimPos;
    Asura_AVector3 m_xVel;
    Asura_AVector3 m_xBendAxis;
    Asura_AVector3 m_xRollAxis;
    Asura_Quat m_xQuat;
    Asura_Quat m_xAnimQuat;
    Asura_Quat m_xLastQuat;
    Asura_Quat m_xLastAnimQuat;
    int m_iBoneID;
    int m_iTwistBoneID;
    float m_fLength;
    Asura_Euler_3 m_xMinAngles;
    Asura_Euler_3 m_xMaxAngles;
    Asura_Animation_IK_Link *m_pxPrevLink;
    Asura_Animation_IK_Link *m_pxNextLink;
};
