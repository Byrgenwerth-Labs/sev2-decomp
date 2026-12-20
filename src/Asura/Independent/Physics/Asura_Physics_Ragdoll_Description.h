#pragma once

#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"

class Asura_Chunk_Stream;
class Asura_Physics_Ragdoll_Desc_CollisionObject;
class Asura_Physics_Ragdoll_Desc_HierarchyNode;
class Asura_Physics_Ragdoll_Desc_Joint;

const float fASURA_RAGDOLL_ALLOWED_JOINT_SEPERATION_THRESHOLD = 0.001f;
const float fASURA_RAGDOLL_DEFAULT_COLLOBJECT_DRAG = 0.008f;

// pdbx: 0x5C79, 36 bytes
class Asura_Physics_Ragdoll_Description {
public:
    enum {
        CURRENT_CHUNK_VERSION = 19,
    };
    enum {
        uINVALID_INDEX = 2147483647,
    };
    enum {
        uLOCK_RELATIVE_TO_PARENT = 2147483646,
    };
    Asura_Physics_Ragdoll_Description();
    ~Asura_Physics_Ragdoll_Description();
    unsigned int GetNumberOfHierarchyNodes() const;
    unsigned int GetNumberOfCollisionObjects() const;
    unsigned int GetNumberOfJoints() const;
    const Asura_Physics_Ragdoll_Desc_HierarchyNode &GetHierarchyNode(unsigned int uIndex) const;
    const Asura_Physics_Ragdoll_Desc_CollisionObject &GetCollisionObject(unsigned int uIndex) const;
    const Asura_Physics_Ragdoll_Desc_Joint &GetJoint(unsigned int uIndex) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    const Asura_String &GetName() const;
    void SetName(const Asura_String &xName);
private:
    /* 0x0000 */ unsigned int m_uNumberOfHierarchyNodes;
    /* 0x0004 */ Asura_Physics_Ragdoll_Desc_HierarchyNode *m_pxHierarchyNodes;
    /* 0x0008 */ unsigned int m_uNumberOfCollisionObjects;
    /* 0x000C */ Asura_Physics_Ragdoll_Desc_CollisionObject *m_pxCollisionObjects;
    /* 0x0010 */ unsigned int m_uNumberOfJoints;
    /* 0x0014 */ Asura_Physics_Ragdoll_Desc_Joint *m_pxJoints;
    /* 0x0018 */ Asura_String m_xName;
};

// pdbx: 0x5C86, 80 bytes
class Asura_Physics_Ragdoll_Desc_HierarchyNode {
public:
    Asura_Physics_Ragdoll_Desc_HierarchyNode();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    const Asura_AMatrix3x3 &GetRelativeOrientation() const;
    const Asura_AVector3 &GetRelativePosition() const;
    unsigned int GetCollisionObject() const;
private:
    /* 0x0000 */ Asura_AMatrix3x3 m_xRelativeOrientation;
    /* 0x0030 */ Asura_AVector3 m_xRelativePosition;
    /* 0x0040 */ unsigned int m_uCollisionObject;
    /* 0x0044 */ unsigned int m_uOverrideCollisionObject;
};

// pdbx: 0x5C99, 112 bytes
class Asura_Physics_Ragdoll_Desc_CollisionObject {
public:
    enum COLLISION_PROXY {
        COLLISION_SPHERE = 0,
        COLLISION_BOX = 1,
        COLLISION_CAPSULE = 2,
    };
    Asura_Physics_Ragdoll_Desc_CollisionObject();
    Asura_Physics_Ragdoll_Desc_CollisionObject(const Asura_AMatrix3x3 &, const Asura_AVector3 &, const Asura_AVector3 &, unsigned int, Asura_Physics_Ragdoll_Desc_CollisionObject::COLLISION_PROXY);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    const Asura_AMatrix3x3 &GetRelativeOrientation() const;
    const Asura_AVector3 &GetRelativePosition() const;
    const Asura_AVector3 &GetCollisionExtents() const;
    unsigned int GetHierarchyNode() const;
    Asura_Physics_Ragdoll_Desc_CollisionObject::COLLISION_PROXY GetCollisionProxyType() const;
    const Asura_AVector3 &GetInvInertiaTensor() const;
    float GetInvMass() const;
    float GetDrag() const;
    void CalculateInvInertiaTensorDiagonal();
private:
    /* 0x0000 */ Asura_AMatrix3x3 m_xRelativeOrientation;
    /* 0x0030 */ Asura_AVector3 m_xRelativePosition;
    /* 0x0040 */ Asura_AVector3 m_xCollisionExtents;
    /* 0x0050 */ Asura_AVector3 m_xInvInertiaTensorDiagonal;
    /* 0x0060 */ unsigned int m_uHierarchyNode;
    /* 0x0064 */ Asura_Physics_Ragdoll_Desc_CollisionObject::COLLISION_PROXY m_eCollisionProxy;
    /* 0x0068 */ float m_fInvMass;
    /* 0x006C */ float m_fDrag;
};

// pdbx: 0x5CAF, 256 bytes
class Asura_Physics_Ragdoll_Desc_Joint {
public:
    Asura_Physics_Ragdoll_Desc_Joint();
    Asura_Physics_Ragdoll_Desc_Joint(const Asura_AVector3 &, const Asura_AVector3 &, unsigned int, unsigned int, unsigned int);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool IsValid() const;
    unsigned int GetObjectA() const;
    unsigned int GetObjectB() const;
    const Asura_AVector3 &GetPositionRelativeToA() const;
    const Asura_AVector3 &GetPositionRelativeToB() const;
    const Asura_AMatrix3x3 &GetJointSpaceRelativeToA() const;
    const Asura_AMatrix3x3 &GetJointSpaceRelativeToB() const;
    unsigned int GetHierarchyNode() const;
    float GetSwingLimitX() const;
    float GetSwingLimitY() const;
    float GetTwistLimit() const;
    float GetSeparationLimit() const;
    bool UseAngularConstraint() const;
    void SetObjectA(unsigned int);
    void SetObjectB(unsigned int);
    void SetPositionRelativeToA(const Asura_AVector3 &);
    void SetPositionRelativeToB(const Asura_AVector3 &);
    void SetJointSpaceRelativeToA(const Asura_AMatrix3x3 &);
    void SetJointSpaceRelativeToB(const Asura_AMatrix3x3 &);
    void Tools_SetTwistLimit(float);
    void Tools_SetSwingLimitX(float);
    void Tools_SetSwingLimitY(float);
    const Asura_AMatrix3x3 &GetJointOrientation() const;
    void SetJointOrientation(const Asura_AMatrix3x3 &);
    const Asura_AMatrix3x3 &GetOriginalJointOrientation() const;
    void SetOriginalJointOrientation(const Asura_AMatrix3x3 &);
private:
    /* 0x0000 */ Asura_AMatrix3x3 m_xJointOrientation;
    /* 0x0030 */ Asura_AMatrix3x3 m_xOriginalJointOrientation;
    /* 0x0060 */ Asura_AMatrix3x3 m_xJointSpaceRelativeToA;
    /* 0x0090 */ Asura_AMatrix3x3 m_xJointSpaceRelativeToB;
    /* 0x00C0 */ Asura_AVector3 m_xJointPosRelativeToA;
    /* 0x00D0 */ Asura_AVector3 m_xJointPosRelativeToB;
    /* 0x00E0 */ unsigned int m_uObjectA;
    /* 0x00E4 */ unsigned int m_uObjectB;
    /* 0x00E8 */ unsigned int m_uHierarchyNode;
    /* 0x00EC */ float m_fTwistLimit;
    /* 0x00F0 */ float m_fSwingLimitX;
    /* 0x00F4 */ float m_fSwingLimitY;
    /* 0x00F8 */ bool m_bUseAngularConstraint;
};

// match: 0x0111B510
inline Asura_Physics_Ragdoll_Desc_HierarchyNode::Asura_Physics_Ragdoll_Desc_HierarchyNode()
{
    m_uCollisionObject = Asura_Physics_Ragdoll_Description::uINVALID_INDEX;
    m_uOverrideCollisionObject = Asura_Physics_Ragdoll_Description::uINVALID_INDEX;
}






























// match: 0x0111B590
inline Asura_Physics_Ragdoll_Desc_CollisionObject::Asura_Physics_Ragdoll_Desc_CollisionObject()
    : m_xRelativeOrientation(Asura_Maths::IdentityAMatrix3x3),
      m_xRelativePosition(Asura_Maths::ZeroAVector3),
      m_xCollisionExtents(Asura_Maths::ZeroAVector3)
{
    m_uHierarchyNode = 0u;
    m_eCollisionProxy = COLLISION_SPHERE;
    m_fInvMass = 1.0f;
    m_fDrag = fASURA_RAGDOLL_DEFAULT_COLLOBJECT_DRAG;
}


















// match: 0x01110C40
inline float Asura_Physics_Ragdoll_Desc_CollisionObject::GetInvMass() const
{
    return m_fInvMass;
}









































































// match: 0x0111B6A0
inline Asura_Physics_Ragdoll_Desc_Joint::Asura_Physics_Ragdoll_Desc_Joint()
    : m_xJointPosRelativeToA(Asura_Maths::ZeroAVector3),
      m_xJointPosRelativeToB(Asura_Maths::ZeroAVector3),
      m_uObjectA(Asura_Physics_Ragdoll_Description::uINVALID_INDEX),
      m_uObjectB(Asura_Physics_Ragdoll_Description::uINVALID_INDEX),
      m_uHierarchyNode(Asura_Physics_Ragdoll_Description::uINVALID_INDEX)
{
}





















// match: 0x0110F0F0
inline unsigned int Asura_Physics_Ragdoll_Desc_Joint::GetObjectA() const { return m_uObjectA; }
// match: 0x0110F130
inline unsigned int Asura_Physics_Ragdoll_Desc_Joint::GetObjectB() const { return m_uObjectB; }
