#pragma once

#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Physics/Asura_Physics_Contact.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_MempoolFactory_Template.h"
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















    // match: 0x0110C820
    unsigned int GetNumberOfHierarchyNodes() const { return m_uNumberOfHierarchyNodes; }
    unsigned int GetNumberOfCollisionObjects() const { return m_uNumberOfCollisionObjects; } // match: 0x0110DE50
    unsigned int GetNumberOfJoints() const { return m_uNumberOfJoints; } // match: 0x0110F0B0
    const Asura_Physics_Ragdoll_Desc_HierarchyNode &GetHierarchyNode(unsigned int uIndex) const;
    const Asura_Physics_Ragdoll_Desc_CollisionObject &GetCollisionObject(unsigned int uIndex) const;
    const Asura_Physics_Ragdoll_Desc_Joint &GetJoint(unsigned int uIndex) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;

    const Asura_String &GetName() const;

    // match: 0x0110C610
    void SetName(const Asura_String &xName) { m_xName = xName; }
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


    // match: 0x0111B510
    Asura_Physics_Ragdoll_Desc_HierarchyNode()
    {

        m_uCollisionObject = Asura_Physics_Ragdoll_Description::uINVALID_INDEX;
        m_uOverrideCollisionObject = Asura_Physics_Ragdoll_Description::uINVALID_INDEX;
    }

    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;

    // match: 0x0110FE50
    const Asura_AMatrix3x3 &GetRelativeOrientation() const { return m_xRelativeOrientation; }
    const Asura_AVector3 &GetRelativePosition() const { return m_xRelativePosition; } // match: 0x0110FE90
    unsigned int GetCollisionObject() const { return m_uCollisionObject; } // match: 0x0110DE90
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







    // match: 0x0111B590
    Asura_Physics_Ragdoll_Desc_CollisionObject()
        : m_xRelativeOrientation(Asura_Maths::IdentityAMatrix3x3)
        , m_xRelativePosition(Asura_Maths::ZeroAVector3)
        , m_xCollisionExtents(Asura_Maths::ZeroAVector3)
        , m_uHierarchyNode(0u)
        , m_eCollisionProxy(COLLISION_SPHERE)
        , m_fInvMass(1.0f)
        , m_fDrag(fASURA_RAGDOLL_DEFAULT_COLLOBJECT_DRAG) {}
    Asura_Physics_Ragdoll_Desc_CollisionObject(const Asura_AMatrix3x3 &, const Asura_AVector3 &, const Asura_AVector3 &, unsigned int, Asura_Physics_Ragdoll_Desc_CollisionObject::COLLISION_PROXY);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;















    // match: 0x0110DED0
    const Asura_AMatrix3x3 &GetRelativeOrientation() const { return m_xRelativeOrientation; }
    const Asura_AVector3 &GetRelativePosition() const { return m_xRelativePosition; } // match: 0x0110DF10
    // match: 0x011106D0
    const Asura_AVector3 &GetCollisionExtents() const { return m_xCollisionExtents; }
    // match: 0x0110DF50
    unsigned int GetHierarchyNode() const { return m_uHierarchyNode; }
    // match: 0x01110710
    Asura_Physics_Ragdoll_Desc_CollisionObject::COLLISION_PROXY GetCollisionProxyType() const { return m_eCollisionProxy; }
    // match: 0x01112A90
    const Asura_AVector3 &GetInvInertiaTensor() const { return m_xInvInertiaTensorDiagonal; }
    // match: 0x01110C40
    float GetInvMass() const { return m_fInvMass; }
    // match: 0x0110DF90
    float GetDrag() const { return m_fDrag; }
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


    // match: 0x0111B6A0
    Asura_Physics_Ragdoll_Desc_Joint()
        : m_xJointPosRelativeToA(Asura_Maths::ZeroAVector3)
        , m_xJointPosRelativeToB(Asura_Maths::ZeroAVector3)
        , m_uObjectA(Asura_Physics_Ragdoll_Description::uINVALID_INDEX)
        , m_uObjectB(Asura_Physics_Ragdoll_Description::uINVALID_INDEX)
        , m_uHierarchyNode(Asura_Physics_Ragdoll_Description::uINVALID_INDEX)
    {}
    Asura_Physics_Ragdoll_Desc_Joint(const Asura_AVector3 &, const Asura_AVector3 &, unsigned int, unsigned int, unsigned int);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;



















    // match: 0x011192A0
    bool IsValid() const
    {
        return m_uObjectA != Asura_Physics_Ragdoll_Description::uINVALID_INDEX && m_uObjectB != Asura_Physics_Ragdoll_Description::uINVALID_INDEX;
    }

    // match: 0x0110F0F0
    unsigned int GetObjectA() const { return m_uObjectA; }
    unsigned int GetObjectB() const { return m_uObjectB; } // match: 0x0110F130

    // match: 0x01119320
    const Asura_AVector3 &GetPositionRelativeToA() const { return m_xJointPosRelativeToA; }
    const Asura_AVector3 &GetPositionRelativeToB() const { return m_xJointPosRelativeToB; } // match: 0x01119360

    // match: 0x011193A0
    const Asura_AMatrix3x3 &GetJointSpaceRelativeToA() const { return m_xJointSpaceRelativeToA; }
    const Asura_AMatrix3x3 &GetJointSpaceRelativeToB() const { return m_xJointSpaceRelativeToB; } // match: 0x011193E0

    unsigned int GetHierarchyNode() const;

    // match: 0x01119420
    float GetSwingLimitX() const { return m_fSwingLimitX; }
    float GetSwingLimitY() const { return m_fSwingLimitY; } // match: 0x01119460
    float GetTwistLimit() const { return m_fTwistLimit; } // match: 0x011194A0
    // match: 0x011194E0
    float GetSeparationLimit() const { return fASURA_RAGDOLL_ALLOWED_JOINT_SEPERATION_THRESHOLD; }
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
