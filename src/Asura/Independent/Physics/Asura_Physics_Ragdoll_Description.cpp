#include "Physics/Asura_Physics_Ragdoll_Description.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_SortAndSearch.h"
#include "Debugging/Asura_Assert.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"




















// match: 0x0111AEB0
Asura_Physics_Ragdoll_Description::Asura_Physics_Ragdoll_Description()
{
    m_uNumberOfHierarchyNodes = 0u;
    m_pxHierarchyNodes = NULL;

    m_uNumberOfCollisionObjects = 0u;
    m_pxCollisionObjects = NULL;

    m_uNumberOfJoints = 0u;
    m_pxJoints = NULL;
}


































// match: 0x0111AF50
Asura_Physics_Ragdoll_Description::~Asura_Physics_Ragdoll_Description()
{
    delete[] m_pxCollisionObjects;
    delete[] m_pxHierarchyNodes;
    delete[] m_pxJoints;
}

// match: 0x0111B010
const Asura_Physics_Ragdoll_Desc_HierarchyNode &Asura_Physics_Ragdoll_Description::GetHierarchyNode(unsigned int uIndex) const
{
    return m_pxHierarchyNodes[uIndex];
}

// match: 0x0111B060
const Asura_Physics_Ragdoll_Desc_CollisionObject &Asura_Physics_Ragdoll_Description::GetCollisionObject(unsigned int uIndex) const
{
    return m_pxCollisionObjects[uIndex];
}

// match: 0x0111B0B0
const Asura_Physics_Ragdoll_Desc_Joint &Asura_Physics_Ragdoll_Description::GetJoint(unsigned int uIndex) const
{
    return m_pxJoints[uIndex];
}

// match: 0x0111B7C0
static int SortJoints(const void *pData1, const void *pData2)
{
    const Asura_Physics_Ragdoll_Desc_Joint &xData1 = *static_cast<const Asura_Physics_Ragdoll_Desc_Joint *>(pData1);
    const Asura_Physics_Ragdoll_Desc_Joint &xData2 = *static_cast<const Asura_Physics_Ragdoll_Desc_Joint *>(pData2);
    const int iMinObject1 = Asura_Maths::Min<unsigned int>(xData1.GetObjectA(), xData1.GetObjectB());
    const int iMinObject2 = Asura_Maths::Min<unsigned int>(xData2.GetObjectA(), xData2.GetObjectB());
    if (iMinObject1 < iMinObject2) {
        return -1;
    }
    if (iMinObject1 > iMinObject2) {
        return 1;
    }
    return 0;
}

// match: 0x0111B100
void Asura_Physics_Ragdoll_Description::ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion)
{
    if (iVersion < 10)
    {
        ASURA_ASSERT(false, "Old ragdoll description - will skip");
        return;
    }

    xStream >> m_uNumberOfHierarchyNodes;
    m_pxHierarchyNodes = new Asura_Physics_Ragdoll_Desc_HierarchyNode[m_uNumberOfHierarchyNodes];
    for (unsigned int u = 0u; u < m_uNumberOfHierarchyNodes; ++u)
    {
        m_pxHierarchyNodes[u].ReadFromChunkStream(xStream, iVersion);
    }





    xStream >> m_uNumberOfCollisionObjects;
    m_pxCollisionObjects = new Asura_Physics_Ragdoll_Desc_CollisionObject[m_uNumberOfCollisionObjects];
    for (unsigned int u = 0u; u < m_uNumberOfCollisionObjects; ++u)
    {
        m_pxCollisionObjects[u].ReadFromChunkStream(xStream, iVersion);
    }






    xStream >> m_uNumberOfJoints;
    m_pxJoints = new Asura_Physics_Ragdoll_Desc_Joint[m_uNumberOfJoints];
    for (unsigned int u = 0u; u < m_uNumberOfJoints; ++u) {
        m_pxJoints[u].ReadFromChunkStream(xStream, iVersion);
    }

    if (iVersion >= 17) {
        xStream.SkipString();
    }

    if (iVersion >= 18) {
        xStream.SkipString();
    }

    Asura_SortAndSearch::Quicksort<Asura_Physics_Ragdoll_Desc_Joint>(m_pxJoints, m_uNumberOfJoints, SortJoints);
}

// match: 0x0111B8C0
void Asura_Physics_Ragdoll_Description::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << m_uNumberOfHierarchyNodes;
    for (unsigned int u = 0u; u < m_uNumberOfHierarchyNodes; ++u) {
        m_pxHierarchyNodes[u].WriteToChunkStream(xStream);
    }

    xStream << m_uNumberOfCollisionObjects;
    for (unsigned int u = 0u; u < m_uNumberOfCollisionObjects; ++u) {
        m_pxCollisionObjects[u].WriteToChunkStream(xStream);
    }

    xStream << m_uNumberOfJoints;
    for (unsigned int u = 0u; u < m_uNumberOfJoints; ++u) {
        m_pxJoints[u].WriteToChunkStream(xStream);
    }

    xStream << 0x00FFFF00;
    xStream << 0x00FFFF00;
}

// match: 0x0111BA20
void Asura_Physics_Ragdoll_Desc_HierarchyNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion)
{
    xStream >> m_xRelativeOrientation;
    xStream >> m_xRelativePosition;
    xStream >> m_uCollisionObject;
    if (iVersion < 15) {
        m_uOverrideCollisionObject = Asura_Physics_Ragdoll_Description::uINVALID_INDEX;
    } else {
        xStream >> m_uOverrideCollisionObject;
    }
    if (iVersion >= 17) {
        xStream.SkipString();
    }
}

// match: 0x0111BAE0
void Asura_Physics_Ragdoll_Desc_HierarchyNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << m_xRelativeOrientation;
    xStream << m_xRelativePosition;
    xStream << m_uCollisionObject;
    xStream << m_uOverrideCollisionObject;

    xStream << 0x00FFFF00;
}

// match: 0x0111BB80
void Asura_Physics_Ragdoll_Desc_CollisionObject::ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion)
{
    xStream >> m_xRelativeOrientation;
    xStream >> m_xRelativePosition;
    xStream >> m_xCollisionExtents;
    xStream >> m_uHierarchyNode;

    int iDummy;
    xStream >> iDummy;
    m_eCollisionProxy = static_cast<COLLISION_PROXY>(iDummy);

    if (iVersion < 14) {
        m_fInvMass = 1.0f;
    } else {
        xStream >> m_fInvMass;
    }

    if (iVersion < 19) {
        m_fDrag = fASURA_RAGDOLL_DEFAULT_COLLOBJECT_DRAG;
    } else {
        xStream >> m_fDrag;
    }

    if (iVersion >= 16) {
        xStream.SkipString();
    }

    CalculateInvInertiaTensorDiagonal();
}

// match: 0x0111BCE0
void Asura_Physics_Ragdoll_Desc_CollisionObject::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << m_xRelativeOrientation;
    xStream << m_xRelativePosition;
    xStream << m_xCollisionExtents;
    xStream << m_uHierarchyNode;
    xStream << static_cast<int>(m_eCollisionProxy);

    xStream << m_fInvMass;
    xStream << m_fDrag;

    xStream << 0x00FFFF00;
}
// match: 0x0111BDC0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Physics_Ragdoll_Desc_CollisionObject::CalculateInvInertiaTensorDiagonal()
{
    const float fMIN_EXTENT = 0.01f;
    float fInvMass = GetInvMass();

    switch (m_eCollisionProxy) {
    case COLLISION_SPHERE:
    {
        const float fSphereRadius = Asura_Maths::Max<float>(m_xCollisionExtents.GetX(), fMIN_EXTENT);
        const float fSphereRadiusSquared = fSphereRadius * fSphereRadius;
        const float fInvInertia = 2.5f * fInvMass / fSphereRadiusSquared;
        m_xInvInertiaTensorDiagonal = Asura_AVector3(fInvInertia, fInvInertia, fInvInertia);
        break;
    }
    default:
    {
        const float fMin = fMIN_EXTENT;
        const float fX = Asura_Maths::Max<float>(m_xCollisionExtents.GetX(), fMin);
        const float fY = Asura_Maths::Max<float>(m_xCollisionExtents.GetY(), fMin);
        const float fZ = Asura_Maths::Max<float>(m_xCollisionExtents.GetZ(), fMin);
        const float fXSquared = fX * fX;
        const float fYSquared = fY * fY;
        const float fZSquared = fZ * fZ;

        float fMassConst = 3.0f * fInvMass;

        float fInvIX = fMassConst / (fYSquared + fZSquared);
        float fInvIY = fMassConst / (fXSquared + fZSquared);
        float fInvIZ = fMassConst / (fXSquared + fYSquared);

        m_xInvInertiaTensorDiagonal = Asura_AVector3(fInvIX, fInvIY, fInvIZ);
        break;
    }
    }
}

// match: 0x0111C170
void Asura_Physics_Ragdoll_Desc_Joint::ReadFromChunkStream(Asura_Chunk_Stream &xStream, int iVersion)
{
    if (iVersion < 12) {
        m_xJointOrientation.Identity();
    } else {
        xStream >> m_xJointOrientation;
    }

    if (iVersion < 13) {
        m_xOriginalJointOrientation = m_xJointOrientation;
    } else {
        xStream >> m_xOriginalJointOrientation;
    }

    xStream >> m_xJointPosRelativeToA;
    xStream >> m_xJointPosRelativeToB;

    xStream >> m_uObjectA;
    xStream >> m_uObjectB;

    xStream >> m_uHierarchyNode;

    if (iVersion < 11) {
        m_xJointSpaceRelativeToA.Identity();
        m_xJointSpaceRelativeToB.Identity();

        m_bUseAngularConstraint = true;
        m_fTwistLimit = 0.0f;
        m_fSwingLimitX = 0.0f;
        m_fSwingLimitY = 0.0f;
    } else {
        xStream >> m_xJointSpaceRelativeToA;
        xStream >> m_xJointSpaceRelativeToB;

        xStream >> m_bUseAngularConstraint;
        xStream >> m_fTwistLimit;
        xStream >> m_fSwingLimitX;
        xStream >> m_fSwingLimitY;
    }

    if (iVersion >= 16) {
        xStream.SkipString();
    }
}

// match: 0x0111C380
void Asura_Physics_Ragdoll_Desc_Joint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << m_xJointOrientation;
    xStream << m_xOriginalJointOrientation;
    xStream << m_xJointPosRelativeToA;
    xStream << m_xJointPosRelativeToB;
    xStream << m_uObjectA;
    xStream << m_uObjectB;

    xStream << m_uHierarchyNode;

    xStream << m_xJointSpaceRelativeToA;
    xStream << m_xJointSpaceRelativeToB;

    xStream << m_bUseAngularConstraint;
    xStream << m_fTwistLimit;
    xStream << m_fSwingLimitX;
    xStream << m_fSwingLimitY;

    xStream << 0x00FFFF00;
}
