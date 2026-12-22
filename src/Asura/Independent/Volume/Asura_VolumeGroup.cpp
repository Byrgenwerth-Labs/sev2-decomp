#include "Volume/Asura_VolumeGroup.h"
#include "Volume/Asura_Volume.h"
#include "Volume/Asura_Volume_Cuboid.h"
#include "Volume/Asura_Volume_Sphere.h"
#include "Volume/Asura_Volume_Cylinder.h"
#include "Core/Asura_LBAABB_Tree.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x019B8D84
const unsigned int Asura_VolumeGroup::s_uCHUNKVERSION = 1u;

// data: 0x01E5CAD4
Asura_VolumeGroup_Test_Parameters Asura_VolumeGroup::s_xTestParams;

















// match: 0x013AF3E0
Asura_VolumeGroup::Asura_VolumeGroup() : m_uNumberOfVolumes(0u), m_ppxVolumes(NULL), m_pxLBAABBTree(NULL)
{
}
// match: 0x013AF4C0
Asura_VolumeGroup::~Asura_VolumeGroup()
{
    Clear();
}
// match: 0x013AF520
void Asura_VolumeGroup::Clear()
{
    if (m_ppxVolumes) {
        for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
            if (m_ppxVolumes[i]) {
                delete m_ppxVolumes[i];
            }
        }
        Asura_Deallocate(m_ppxVolumes, __FILE__, __LINE__);
        m_ppxVolumes = NULL;
    }
    m_uNumberOfVolumes = 0u;
    RemoveLBAABBTree();
}
// match: 0x013AF670
void Asura_VolumeGroup::DisplaceVolumes(const Asura_Vector_3 &xOffset)
{
    for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
        if (m_ppxVolumes[i])
            m_ppxVolumes[i]->Displace(xOffset);
    }
}
// match: 0x013AF730
void Asura_VolumeGroup::RotateVolumesAbout(const Asura_Vector_3 &xCentre, const Asura_Matrix_3x3 &xOri)
{
    for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
        if (m_ppxVolumes[i])
            m_ppxVolumes[i]->RotateAbout(xCentre, xOri);
    }
}
// match: 0x013AF7F0
void Asura_VolumeGroup::MoveVolumes(const Asura_Matrix_3x3 &xRotate, const Asura_Vector_3 &xOffset)
{
    Asura_Quat xQuat;
    xQuat.FromMatrix(xRotate);
    for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
        if (m_ppxVolumes[i])
            m_ppxVolumes[i]->MoveVolume(xQuat, xOffset);
    }
}
// match: 0x013AF900
void Asura_VolumeGroup::MoveVolumes(const Asura_Quat &xRotate, const Asura_Vector_3 &xOffset)
{
    for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
        if (m_ppxVolumes[i])
            m_ppxVolumes[i]->MoveVolume(xRotate, xOffset);
    }
}





// match: 0x013AF9C0
void Asura_VolumeGroup::AddToLineSet(const unsigned int uARGB, Asura_DebugLineRender_LineSet &xLineSet) const
{
    for (unsigned int u = 0u; u < m_uNumberOfVolumes; ++u) {
        Asura_Volume *pxVolume = m_ppxVolumes[u];
        if (pxVolume) {
            pxVolume->AddToLineSet(uARGB, xLineSet);
        }
    }
}













// match: 0x013AFA70
bool Asura_VolumeGroup::Contains(const Asura_Vector_3 &xPosition) const
{
    if (m_pxLBAABBTree) {
        s_xTestParams.m_pxGroup = this;
        s_xTestParams.m_pxPosition = &xPosition;
        s_xTestParams.m_bResult = false;
        s_xTestParams.m_pfnCallback = NULL;
        m_pxLBAABBTree->TestTreeWithPoint(xPosition, LBAABBContainsCallback, 0u);
        s_xTestParams.m_pxGroup = NULL;
        return s_xTestParams.m_bResult;
    }
    for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
        if (m_ppxVolumes[i] && m_ppxVolumes[i]->Contains(xPosition)) {
            return true;
        }
    }
    return false;
}

// match: 0x013AFD50
bool Asura_VolumeGroup::Contains(const Asura_Vector_3 &xPosition, void (__cdecl *pfnCallback)(unsigned int)) const
{
    ASURA_ASSERT(pfnCallback, "Must provide a callback");
    if (m_pxLBAABBTree) {
        s_xTestParams.m_pxGroup = this;
        s_xTestParams.m_pxPosition = &xPosition;
        s_xTestParams.m_bResult = false;
        s_xTestParams.m_pfnCallback = pfnCallback;
        m_pxLBAABBTree->TestTreeWithPoint(xPosition, LBAABBContainsCallback, 0u);
        s_xTestParams.m_pxGroup = NULL;
        return s_xTestParams.m_bResult;
    }
    bool bContains = false;
    for (unsigned int u = 0u; u < m_uNumberOfVolumes; ++u) {
        if (m_ppxVolumes[u] && m_ppxVolumes[u]->Contains(xPosition)) {
            pfnCallback(u);
            bContains = true;
        }
    }
    return bContains;
}





// match: 0x013AFF00
bool Asura_VolumeGroup::Overlaps(const Asura_Bounding_Box &xBB) const
{
    if (m_pxLBAABBTree) {
        s_xTestParams.m_pxGroup = this;
        s_xTestParams.m_pxBB = &xBB;
        s_xTestParams.m_pxOBB = NULL;
        s_xTestParams.m_bResult = false;
        m_pxLBAABBTree->TestTreeWithBB(xBB, LBAABBOverlapsCallback, 0u);
        s_xTestParams.m_pxGroup = NULL;
        return s_xTestParams.m_bResult;
    }
    for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
        if (m_ppxVolumes[i] && m_ppxVolumes[i]->Overlaps(xBB)) {
            return true;
        }
    }
    return false;
}

// match: 0x013B0030
bool Asura_VolumeGroup::IntersectsOBB(const Asura_OBB &xOBB) const
{
    if (m_pxLBAABBTree) {
        Asura_Bounding_Box xBB;
        xOBB.CalculateEnclosingAABB(xBB);
        s_xTestParams.m_pxGroup = this;
        s_xTestParams.m_pxBB = &xBB;
        s_xTestParams.m_pxOBB = &xOBB;
        s_xTestParams.m_bResult = false;
        m_pxLBAABBTree->TestTreeWithBB(xBB, LBAABBIntersectsOBBCallback, 0u);
        s_xTestParams.m_pxGroup = NULL;
        return s_xTestParams.m_bResult;
    }
    for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
        if (m_ppxVolumes[i] && m_ppxVolumes[i]->IntersectsOBB(xOBB)) {
            return true;
        }
    }
    return false;
}





// match: 0x013B01B0
bool Asura_VolumeGroup::ReduceSphereRadius(const Asura_Vector_3 &xCentre, float &fRadius) const
{
    ASURA_ASSERT(fRadius >= 0.0f, "Radius must be non-negative.");
    if (m_pxLBAABBTree) {
        s_xTestParams.m_pxGroup = this;
        s_xTestParams.m_pxPosition = &xCentre;
        s_xTestParams.m_pfRadius = &fRadius;
        s_xTestParams.m_bResult = false;
        Asura_Bounding_Box xBB;
        xBB.SetToPoint(xCentre);
        xBB.Grow(fRadius);
        m_pxLBAABBTree->TestTreeWithBB(xBB, LBAABBReduceSphereRadiusCallback, 0u);
        s_xTestParams.m_pxGroup = NULL;
        return s_xTestParams.m_bResult;
    }
    bool bReducedRadius = false;
    for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
        if (m_ppxVolumes[i] && m_ppxVolumes[i]->ReduceSphereRadius(xCentre, fRadius)) {
            bReducedRadius = true;
            if (fRadius == 0.0f) {
                break;
            }
        }
    }
    return bReducedRadius;
}




















// match: 0x013B03D0
bool Asura_VolumeGroup::RayIntersects(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, float *pfDistance, Asura_Vector_3 *pxHitPosition, bool *pbInside, Asura_Vector_3 *pxNormal) const
{
    bool bInside = false;
    bool bIntersects = false;
    float fMaxDistance = LargeFloat;

    for (unsigned int i = 0u; i < m_uNumberOfVolumes && !bInside; ++i) {
        if (!m_ppxVolumes[i]) {
            continue;
        }
        float fDistance = 0.0f;
        Asura_Vector_3 xNormal;
        if (m_ppxVolumes[i]->RayIntersects(xRayOrigin, xRayDirection, &fDistance, NULL, &bInside, pxNormal ? &xNormal : NULL)) {
            if (fDistance < fMaxDistance) {
                fMaxDistance = fDistance;
                bIntersects = true;
                if (pxNormal) {
                    *pxNormal = xNormal;
                }
            }
        }
    }

    if (bIntersects) {
        if (pfDistance) {
            *pfDistance = fMaxDistance;
        }
        if (pbInside) {
            *pbInside = bInside;
        }
        if (pxHitPosition) {
            *pxHitPosition = xRayOrigin + xRayDirection * fMaxDistance;
        }
    }
    return bIntersects;
}

















// match: 0x013B0620
Asura_Quat *Asura_VolumeGroup::GetVolumeOrient(unsigned int uIndex)
{
    ASURA_ASSERT(uIndex < m_uNumberOfVolumes, "GetVolumeOrient, index out of range");
    ASURA_ASSERT(m_ppxVolumes[uIndex], "GetVolumeOrient, no orient to get");

    if (m_ppxVolumes[uIndex] && uIndex < m_uNumberOfVolumes) {
        return m_ppxVolumes[uIndex]->GetVolumeOrient();
    } else {
        return NULL;
    }
}


// match: 0x013B0790
void Asura_VolumeGroup::SetCapacity(unsigned int uNumberOfVolumes)
{


    ASURA_ASSERT(!m_uNumberOfVolumes, "Asura_VolumeGroup::SetCapactiy can only be called on an empty group");
    ASURA_ASSERT(!m_ppxVolumes, "Asura_VolumeGroup::SetCapacity can only be called on an empty group");

    if (!uNumberOfVolumes || m_uNumberOfVolumes || m_ppxVolumes) return;

    m_ppxVolumes = static_cast<Asura_Volume **>(Asura_Allocate(uNumberOfVolumes * sizeof(Asura_Volume *), __FILE__, __LINE__, 0));
    m_uNumberOfVolumes = uNumberOfVolumes;
    unsigned int i;


    for (i = 0u; i < m_uNumberOfVolumes; ++i) {
        m_ppxVolumes[i] = NULL;
    }
}

// match: 0x013B0930
void Asura_VolumeGroup::AddVolume(Asura_Volume *pxVolume)
{
    ASURA_ASSERT(pxVolume, "Warning: adding a NULL volume");
    for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
        if (!m_ppxVolumes[i]) {
            m_ppxVolumes[i] = pxVolume;
            return;
        }
    }







    unsigned int uNewSize = m_uNumberOfVolumes + 1u;
    Asura_Volume **ppxNewVolumes = static_cast<Asura_Volume **>(Asura_Allocate(uNewSize * sizeof(Asura_Volume *), __FILE__, __LINE__, 0));
    for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
        ppxNewVolumes[i] = m_ppxVolumes[i];
    }




    if (m_ppxVolumes) {
        Asura_Deallocate(m_ppxVolumes, __FILE__, __LINE__);
    }
    m_ppxVolumes = ppxNewVolumes;
    m_ppxVolumes[m_uNumberOfVolumes] = pxVolume;
    ++m_uNumberOfVolumes;
}



// match: 0x013B0B10
void Asura_VolumeGroup::RemoveAndDestroyVolume(Asura_Volume *pxVolume)
{
    ASURA_ASSERT(m_uNumberOfVolumes, "Trying to remove a volume from a volume group, but none currently exist!");
    ASURA_ASSERT(pxVolume, "Trying to remove a NULL volume, thats kind of pointless");

    if (!pxVolume)
        return;

    for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
        if (m_ppxVolumes[i] == pxVolume) {
            RemoveAndDestroyVolume(i);
            return;
        }
    }

    ASURA_ASSERT(0, "RemoveAndDestroyVolue: Volume not found");
}
// match: 0x013B0CD0
void Asura_VolumeGroup::RemoveAndDestroyVolume(unsigned int uIndex)
{
    ASURA_ASSERT(uIndex < m_uNumberOfVolumes, "");

    delete m_ppxVolumes[uIndex];
    m_ppxVolumes[uIndex] = NULL;



    unsigned int uNewSize = m_uNumberOfVolumes - 1u;
    Asura_Volume **ppxNewVolumes = static_cast<Asura_Volume **>(Asura_Allocate(uNewSize * sizeof(Asura_Volume *), __FILE__, __LINE__, 0));
    for (unsigned int i = 0u; i < uIndex; ++i) {
        ppxNewVolumes[i] = m_ppxVolumes[i];
    }




    for (unsigned int i = uIndex; i < uNewSize; ++i) {
        ppxNewVolumes[i] = m_ppxVolumes[i + 1u];
    }



    Asura_Deallocate(m_ppxVolumes, __FILE__, __LINE__);
    m_ppxVolumes = ppxNewVolumes;
    --m_uNumberOfVolumes;
}




// match: 0x013B0EF0
void Asura_VolumeGroup::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Clear();

    unsigned int uVersion;

    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= s_uCHUNKVERSION, "Unknown chunk version loading Asura_VolumeGroup");
    if (uVersion > s_uCHUNKVERSION) {
        return;
    }

    unsigned int uChunkFlags = 0u;
    if (uVersion >= 1u) {
        xStream >> uChunkFlags;
    }

    unsigned int uNumberOfVolumes;
    xStream >> uNumberOfVolumes;
    SetCapacity(uNumberOfVolumes);








    for (unsigned int i = 0u; i < uNumberOfVolumes; ++i) {
        int iClassification;
        xStream >> iClassification;
        ASURA_ASSERT((iClassification >= 0) && (iClassification < ASURA_VOLUME_CLASSIFICATION_NUMBEROFCLASSES), "Asura_VolumeGroup::Read from Chunk Stream, unknown volume type");
        if (iClassification < 0 || iClassification >= ASURA_VOLUME_CLASSIFICATION_NUMBEROFCLASSES) {
            return;
        }
        m_ppxVolumes[i] = NULL;

        switch (iClassification) {
        case ASURA_VOLUME_CLASSIFICATION_CUBOID:
            m_ppxVolumes[i] = new Asura_Volume_Cuboid;
            break;
        case ASURA_VOLUME_CLASSIFICATION_SPHERE:
            m_ppxVolumes[i] = new Asura_Volume_Sphere;
            break;
        case ASURA_VOLUME_CLASSIFICATION_CYLINDER:
            m_ppxVolumes[i] = new Asura_Volume_Cylinder;
            break;


        default:
            ASURA_ASSERT(0, "Bad volume classifiction, did you set it in your constructor?");
            break;
        }
        if (m_ppxVolumes[i]) {
            m_ppxVolumes[i]->ReadFromChunkStream(xStream);
        }
    }


    if (uChunkFlags & s_uCHUNK_FLAG_HAS_LBAABB) {
        m_pxLBAABBTree = new Asura_LBAABB_Tree;
        m_pxLBAABBTree->ReadTreeAndNodesFromChunkStream(xStream);
    }
}
// match: 0x013B1420
void Asura_VolumeGroup::WriteToChunkStream(Asura_Chunk_Stream &xStream, bool bAddLBAABBTree, void (__cdecl *pfnReorderCallback)(const unsigned int *)) const
{











    ASURA_ASSERT(!bAddLBAABBTree, "Cannot add LBAABB tree to volume group outside tools");
    xStream << s_uCHUNKVERSION;
    const unsigned int uChunkFlags = m_pxLBAABBTree ? s_uCHUNK_FLAG_HAS_LBAABB : 0u;
    xStream << uChunkFlags;
    xStream << m_uNumberOfVolumes;
    for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
        if (m_ppxVolumes[i]) {
            xStream << static_cast<int>(m_ppxVolumes[i]->GetClassification());
            m_ppxVolumes[i]->WriteToChunkStream(xStream);
        } else {
            xStream << static_cast<int>(ASURA_VOLUME_CLASSIFICATION_NULL);
        }
    }
    if (m_pxLBAABBTree) {
        m_pxLBAABBTree->WriteTreeAndNodesToChunkStream(xStream, Asura_Maths::ZeroVector3);
    }
}









// match: 0x013B15F0
void Asura_VolumeGroup::ReadOrientedVolumeArrayFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uNumberOfVolumes)
{
    SetCapacity(uNumberOfVolumes);
    for (unsigned int i = 0u; i < uNumberOfVolumes; ++i) {
        Asura_Bounding_Box xBox;
        Asura_Quat xOrient;
        xStream >> xBox;
        xStream >> xOrient;






        m_ppxVolumes[i] = new Asura_Volume_Cuboid(xBox, xOrient);
    }
}


// match: 0x013B1770
void Asura_VolumeGroup::Copy(const Asura_VolumeGroup *pxFrom)
{
    if (m_ppxVolumes) {
        for (unsigned int i = 0u; i < m_uNumberOfVolumes; ++i) {
            if (m_ppxVolumes[i])
                delete m_ppxVolumes[i];

        }

        Asura_Deallocate(m_ppxVolumes, __FILE__, __LINE__);
    }
    m_ppxVolumes = NULL;
    m_uNumberOfVolumes = 0u;
    SetCapacity(pxFrom->GetNumberOfVolumes());
    for (unsigned int i = 0u; i < pxFrom->GetNumberOfVolumes(); ++i) {
        if (pxFrom->m_ppxVolumes[i]) {
            m_ppxVolumes[i] = pxFrom->m_ppxVolumes[i]->Duplicate();








            ASURA_ASSERT(m_ppxVolumes[i]->GetClassification() == pxFrom->m_ppxVolumes[i]->GetClassification(), "Copying volumes, classification mis-match, check code");
        }
    }
}


// match: 0x013B1A20
void Asura_VolumeGroup::LBAABBContainsCallback(const unsigned int uIndex)
{
    if (s_xTestParams.m_bResult && !s_xTestParams.m_pfnCallback) {
        return; }
    ASURA_ASSERT(s_xTestParams.m_pxGroup && s_xTestParams.m_pxPosition, "");
    const Asura_Volume *pxVolume = s_xTestParams.m_pxGroup->GetVolume(uIndex);
    if (pxVolume->Contains(*s_xTestParams.m_pxPosition)) {
        if (s_xTestParams.m_pfnCallback) {
            s_xTestParams.m_pfnCallback(uIndex);
        }
        s_xTestParams.m_bResult = true;
    }
}


// match: 0x013B1B60
void Asura_VolumeGroup::LBAABBOverlapsCallback(const unsigned int uIndex)
{
    if (s_xTestParams.m_bResult) {
        return; }
    ASURA_ASSERT(s_xTestParams.m_pxGroup && s_xTestParams.m_pxBB, "");
    const Asura_Volume *pxVolume = s_xTestParams.m_pxGroup->GetVolume(uIndex);
    s_xTestParams.m_bResult = pxVolume->Overlaps(*s_xTestParams.m_pxBB);
}
// match: 0x013B1C60
void Asura_VolumeGroup::LBAABBIntersectsOBBCallback(const unsigned int uIndex)
{
    if (s_xTestParams.m_bResult) { return; }
    ASURA_ASSERT(s_xTestParams.m_pxGroup && s_xTestParams.m_pxOBB, "");
    const Asura_Volume *pxVolume = s_xTestParams.m_pxGroup->GetVolume(uIndex);
    s_xTestParams.m_bResult = pxVolume->IntersectsOBB(*s_xTestParams.m_pxOBB);
}
// match: 0x013B1D60
void Asura_VolumeGroup::LBAABBReduceSphereRadiusCallback(const unsigned int uIndex)
{
    ASURA_ASSERT(s_xTestParams.m_pxGroup && s_xTestParams.m_pxPosition && s_xTestParams.m_pfRadius, "Null pointer");
    if (*s_xTestParams.m_pfRadius <= 0.0f) {
        return;
    }
    const Asura_Volume *pxVolume = s_xTestParams.m_pxGroup->GetVolume(uIndex);
    if (pxVolume->ReduceSphereRadius(*s_xTestParams.m_pxPosition, *s_xTestParams.m_pfRadius)) {
        s_xTestParams.m_bResult = true;
    }
}















































// match: 0x013B1E90
void Asura_VolumeGroup::RemoveLBAABBTree()
{
    if (m_pxLBAABBTree) {
        m_pxLBAABBTree->DeleteNodes();
    }
    delete m_pxLBAABBTree;
    m_pxLBAABBTree = NULL;
}

// match: 0x013B1F20
void Asura_VolumeGroup::GetEncompassingAABB(Asura_Bounding_Box &xEncompassingBB) const
{
    xEncompassingBB.Reset();
    Asura_Bounding_Box xTempBB;
    for (unsigned int u = 0u; u < m_uNumberOfVolumes; ++u) {
        xTempBB.Reset();
        m_ppxVolumes[u]->GetAABB(xTempBB);
        xEncompassingBB.Set(xTempBB);
    }
}

// match: 0x013B2030
float Asura_VolumeGroup::DistanceFrom(const Asura_Vector_3 &xPosition) const
{
    if (Contains(xPosition)) {
        float fFurthestDistance = 0.0f;
        for (unsigned int u = 0u; u < m_uNumberOfVolumes; ++u) {
            if (m_ppxVolumes[u]->Contains(xPosition)) {
                float fDistance = m_ppxVolumes[u]->GetDistanceToPoint(xPosition);
                if (fDistance > fFurthestDistance) {
                    fFurthestDistance = fDistance;
                }
            }
        }
        return -fFurthestDistance;
    } else {
        float fClosestDistance = LargeFloat;
        for (unsigned int u = 0u; u < m_uNumberOfVolumes; ++u) {
            float fDistance = m_ppxVolumes[u]->GetDistanceToPoint(xPosition);
            if (fDistance < fClosestDistance) {
                fClosestDistance = fDistance;
            }
        }
        return fClosestDistance;
    }
}

// match: 0x013B2210
void Asura_VolumeGroup::UpdateVolumePosAndOri(const Asura_Vector_3 &xLastPos, const Asura_Vector_3 &xNewPos, const Asura_Matrix_3x3 &xLastOri, const Asura_Matrix_3x3 &xNewOri)
{
    Asura_Vector_3 xOffset = xNewPos - xLastPos;
    DisplaceVolumes(xOffset);
    Asura_Matrix_3x3 xInverseLastOri(xLastOri);
    xInverseLastOri.Transpose();
    RotateVolumesAbout(xNewPos, xInverseLastOri);
    RotateVolumesAbout(xNewPos, xNewOri);
}
