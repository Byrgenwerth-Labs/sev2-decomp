#pragma once

class Asura_AMatrix3x3;
class Asura_AVector3;
class Asura_Physics_RigidBodyInstance;
class Asura_Vector_3;

// pdbx: 0x1CEAF, 144 bytes
class Asura_Physics_RestFrame {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void UpdateAll();
    static Asura_Physics_RestFrame *Create(const Asura_Physics_RigidBodyInstance *pxParent);
    static void Destroy(Asura_Physics_RestFrame *pxRestFrame);
    void Link();
    void Unlink();
    void SetParent(const Asura_Physics_RigidBodyInstance *pxParent);
    // match: 0x0111C980
    // Asura_Physics_RestFrame::IsValid
    bool IsValid() const { return m_pxParentObject != NULL; }
    // match: 0x0111C9D0
    // Asura_Physics_RestFrame::IsUsed
    bool IsUsed() const { return m_uReferenceCount != 0; }
    void TransformPosition(Asura_AVector3 &xPosition) const;
    void TransformOrientation(Asura_AMatrix3x3 &xOrient) const;
    // match: 0x01110120
    bool IsMoving() const { return !m_xLastPosition.ApproximatelyEquals(m_xPosition); }
    void GetDisplacement(Asura_Vector_3 &xDisplacement) const;
private:
    static Asura_Physics_RestFrame *s_pxHeadOfList;
    // match: 0x0111CBB0
    // Asura_Physics_RestFrame::Asura_Physics_RestFrame
    Asura_Physics_RestFrame() {}
    // match: 0x0111C7D0
    // Asura_Physics_RestFrame::~Asura_Physics_RestFrame
    ~Asura_Physics_RestFrame() {}
    void Update();
    /* 0x0000 */ Asura_AMatrix3x3 m_xLastOrientationTransposed;
    /* 0x0030 */ Asura_AMatrix3x3 m_xOrientation;
    /* 0x0060 */ Asura_AVector3 m_xPosition;
    /* 0x0070 */ Asura_AVector3 m_xLastPosition;
    /* 0x0080 */ const Asura_Physics_RigidBodyInstance *m_pxParentObject;
    /* 0x0084 */ unsigned int m_uReferenceCount;
    /* 0x0088 */ Asura_Physics_RestFrame *m_pxNext;
};
// guess: VelocityContact: read by 1 modules; narrowest common header (4 readers)
// pdbx: 0x1CF30, 48 bytes
class VelocityContact {
public:
    /* 0x0000 */ Asura_AVector3 m_xRel;
    /* 0x0010 */ Asura_AVector3 m_xNormal;
    /* 0x0020 */ float m_fRequiredNormalSpeed;
    /* 0x0024 */ float m_fInvNormalDenom;
};
