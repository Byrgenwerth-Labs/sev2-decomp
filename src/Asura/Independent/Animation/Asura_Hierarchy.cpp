#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Animation_BoundsData.h"
#include "Animation/Asura_Animation_System.h"
#include "Camera/Asura_Camera.h"
#include "ChunkSystem/Asura_Chunk_Hierarchy.h"
#include "Collections/Deprecated/Asura_NameTree.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Core/MetaElements/Asura_MetaTaggedResource_Library.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Entity/Container/Asura_ContainerState.h" // guess: the PDB has this object's copy of uASURA_MAX_NUM_CONTAINER_INPUTS; which header brought it in is not known
#include "Mesh/Asura_CollisionMesh.h"
#include "Physics/Asura_Physics.h"
#include "Rendering/Asura_Render.h"
#define ASURA_NUM_BONE_LOD_LEVELS 3
#include "Animation/Asura_Hierarchy_Tween.h"

































// match: 0x00BB94E0
Asura_Hierarchy_Section::Asura_Hierarchy_Section()
{
    m_pxLOSMesh = NULL;
}




// match: 0x00BB9530
Asura_Hierarchy_Section::~Asura_Hierarchy_Section()
{
    delete m_pxLOSMesh;
}
// match: 0x00BB95E0
Asura_Hierarchy_Skin::Asura_Hierarchy_Skin()
{
    Initialise();
}
// match: 0x00BB97C0
void Asura_Hierarchy_Skin::Initialise()
{
    VertexData = NULL;
    NormalData = NULL;
    SectionData = NULL;
    ParentBone = NULL;
    m_piMirroredBone = NULL;
    BoneRestPose = NULL;
    m_pxSectionBoundingBoxData = NULL;
    m_pxBoneRestPoseInverseTransforms = NULL;
    m_pxBoneRestPoseTransforms = NULL;

    NumberOfVertices = 0;
    NumberOfBones = 0;

    NumberOfMarkerPoints = 0;
    MarkerPoint = NULL;

    m_pxNextHigherSkin = NULL;
    m_pxNextLowerSkin = NULL;
    m_fMinDistanceForLOD = 0.0f;
    m_fMaxDistanceForSkin = 0.0f;

    m_pxMesh = NULL;
















    BoneTree = new Asura_NameTree;

    m_fBoundingRadius = 0.0f;

    m_pxCollisionObject = NULL;
    m_bHasCollisionMesh = 0;
    m_bHasCollisionBox = 0;
    m_bHasCustomCollisionBox = 0;

    m_iNumberOfSoundDefns = 0;
    m_pxSoundDefns = NULL;

    m_uFlags = 0;
    m_bStreamTextures = 1;

    m_uBoneHierarchyHash = 0;
    m_puBoneIDs = NULL;
}



















// match: 0x00BB9E00
Asura_Hierarchy_Skin::~Asura_Hierarchy_Skin()
{
    Shutdown();
}
// match: 0x00BB9E70
void Asura_Hierarchy_Skin::Shutdown()
{
    delete m_pxNextLowerSkin;

    delete[] VertexData;
    VertexData = NULL;
    delete[] NormalData;
    NormalData = NULL;

    delete BoneTree;

    if (m_pxNextHigherSkin == NULL) {
        delete[] SectionData;
        SectionData = NULL;
        delete[] ParentBone;
        ParentBone = NULL;
        delete[] m_piMirroredBone;
        m_piMirroredBone = NULL;
        delete[] BoneRestPose;
        BoneRestPose = NULL;
        delete[] m_pxSectionBoundingBoxData;
        m_pxSectionBoundingBoxData = NULL;
        delete[] m_pxBoneRestPoseInverseTransforms;
        m_pxBoneRestPoseInverseTransforms = NULL;
        delete[] m_pxBoneRestPoseTransforms;
        m_pxBoneRestPoseTransforms = NULL;

        delete[] MarkerPoint;
        MarkerPoint = NULL;
    }

    delete m_pxCollisionObject;
    m_pxCollisionObject = NULL;

    delete[] m_pxSoundDefns;
    m_pxSoundDefns = NULL;

    delete[] m_puBoneIDs;
    m_puBoneIDs = NULL;
}





































// match: 0x00BBA480
void Asura_Hierarchy_Skin::Reset()
{
    Shutdown();
    Initialise();
}
// match: 0x00BBA4E0
int Asura_Hierarchy_Skin::GetParentBoneIndex(int iBoneIndex) const
{
    if (iBoneIndex > 0 && iBoneIndex < NumberOfBones) {
        return ParentBone[iBoneIndex];
    }
    return -1;
}


// match: 0x00BBA550
bool Asura_Hierarchy_Skin::GetBoneIndex(const char *boneName, int &boneIndex)
{
    return BoneTree->FindNodeIndexByName(boneName, false, boneIndex);
}
// match: 0x00BBB020
bool Asura_Hierarchy_Skin::GetMarkerPositionInRestPose(unsigned int uMarkerHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientation) const
{
    int iIndex = -1;
    if (GetMarkerPointIndex(uMarkerHash, iIndex)) {
        const int iBoneIndex = MarkerPoint[iIndex].BoneIndex;
        if (iBoneIndex == -1) {
            if (pxPosition != NULL) {
                *pxPosition = MarkerPoint[iIndex].Position;
            }
            if (pxOrientation != NULL) {
                *pxOrientation = MarkerPoint[iIndex].Matrix;
            }
        } else {
            if (pxPosition != NULL) {
                Asura_AVector4 xPosition(MarkerPoint[iIndex].Position, 1.0f);
                xPosition = xPosition * m_pxBoneRestPoseTransforms[iBoneIndex];
                pxPosition->SetX(xPosition.GetX());
                pxPosition->SetY(xPosition.GetY());
                pxPosition->SetZ(xPosition.GetZ());
            }
            if (pxOrientation != NULL) {
                Asura_Matrix_3x3 xBoneOri;
                m_pxBoneRestPoseTransforms[iBoneIndex].ToMatrix(xBoneOri);
                *pxOrientation = xBoneOri * MarkerPoint[iIndex].Matrix;
            }
        }
        return true;
    }
    return false;
}




























// match: 0x00BBB320
void Asura_Hierarchy_Skin::CalcRestPoseBone(const int iBone, const Asura_AMatrix4x4 &xTransform)
{
    Asura_AMatrix4x4 xBoneTransform(BoneRestPose[iBone].Quat, BoneRestPose[iBone].Position);
    xTransform.Apply(xBoneTransform, xBoneTransform);
    m_pxBoneRestPoseTransforms[iBone] = xBoneTransform;
    m_pxBoneRestPoseTransforms[iBone].InvertOrthogonal(m_pxBoneRestPoseInverseTransforms[iBone]);
    for (int i = 1; i < NumberOfBones; ++i) {
        if (ParentBone[i] == iBone) {
            CalcRestPoseBone(i, xBoneTransform);
        }
    }
}







// match: 0x00BBB480
void Asura_Hierarchy_Skin::CalculateRestPose()
{
    CalcRestPoseBone(0, Asura_Maths::IdentityAMatrix4x4);
}












































































































































































// match: 0x00BBB4E0
void Asura_Hierarchy_Skin::SetupBB()
{
    if (m_pxSectionBoundingBoxData == NULL) {

        ASURA_ASSERT(false, "Shouldn't be calling SetupBB() if section BB data hasn't been loaded/generated."); return;
    }

    m_xBB.Reset();
    bool bBoxSet = false;
    bool bNoPolys = true;
    Asura_Bounding_Box xTmpBB;


    for (int i = IsSkinnedModel() ? 1 : 0; i < NumberOfBones; ++i) {

        const Asura_Hierarchy_SectionBoundingBox &xNextSectionBB = m_pxSectionBoundingBoxData[i];
        if (!xNextSectionBB.m_uValid) { continue; }


        if (bNoPolys)
        {
            if (IsSkinnedModel())
            {
                bNoPolys = false;

            } else {

                if (SectionData[i].m_pxLOSMesh != NULL && SectionData[i].m_pxLOSMesh->GetNumberOfPolys() > 0)
                {
                    bNoPolys = false;
                }
            }
        }

        Asura_Matrix_3x3 xOrientation;
        Asura_Vector_3 xPosition;


        m_pxBoneRestPoseTransforms[i].ToMatrix(xOrientation);
        xPosition = m_pxBoneRestPoseTransforms[i].GetTranslation();

        xTmpBB.FromOBB(xNextSectionBB.m_xBB, xOrientation, false);
        xTmpBB.Displace(xPosition);

        bBoxSet = true;
        m_xBB.Set(xTmpBB);
    }



    if (!bBoxSet && bNoPolys) {

        m_xBB.Zero();
        bBoxSet = true;
    }

    ASURA_ASSERTF(bBoxSet, "No valid section bounding boxes found in skin %s. Using zero-size box.", Name.GetString());

    if (!bBoxSet) {

        m_xBB.Zero();
    }

    m_fBoundingRadius = m_xBB.CalculateExtents().Magnitude() * 0.5f;


    if (m_pxCollisionObject == NULL) {

        m_bHasCollisionBox = 1;
        m_pxCollisionObject = new Asura_Collision_Box(m_xBB);
    }
    else if (m_bHasCollisionBox && !m_bHasCustomCollisionBox)
    {

        static_cast<Asura_Collision_Box *>(m_pxCollisionObject)->ChangeBB(m_xBB);
    }
}

// match: 0x00BBBA90
Asura_Hierarchy_Skin *Asura_Hierarchy_Skin::GetDetailSkinFromDistance(float fDistance)
{
    if (Asura_Render::IsHiResScreenshotModeEnabled()) {
        return this;
    } else {
        fDistance = Asura_Camera::GetLODMetric(Asura_Camera::GetCameraIndex()) * fDistance;

        if (m_fMaxDistanceForSkin > 0.0f && fDistance > m_fMaxDistanceForSkin) {
            return NULL;
        }

        Asura_Hierarchy_Skin *pxSkin = this;
        while (pxSkin->m_pxNextLowerSkin != NULL) {
            if (pxSkin->m_pxNextLowerSkin->m_fMinDistanceForLOD > fDistance) {
                break;
            }
            pxSkin = pxSkin->m_pxNextLowerSkin;
        }
        return pxSkin;
    }
}






// match: 0x00BBBC40
const Asura_Hierarchy_Skin *Asura_Hierarchy_Skin::GetDetailSkinFromDistance(float fDistance) const
{
    if (Asura_Render::IsHiResScreenshotModeEnabled()) {
        return this;
    } else {
        fDistance = Asura_Camera::GetLODMetric(Asura_Camera::GetCameraIndex()) * fDistance;

        if (m_fMaxDistanceForSkin > 0.0f && fDistance > m_fMaxDistanceForSkin) {
            return NULL;
        }

        const Asura_Hierarchy_Skin *pxSkin = this;
        while (pxSkin->m_pxNextLowerSkin != NULL) {
            if (pxSkin->m_pxNextLowerSkin->m_fMinDistanceForLOD > fDistance) {
                break;
            }
            pxSkin = pxSkin->m_pxNextLowerSkin;
        }
        return pxSkin;
    }
}






// match: 0x00BBBD20
const Asura_Hierarchy_Skin *Asura_Hierarchy_Skin::GetRelativeDetailSkin(unsigned int uLevels) const
{
    const Asura_Hierarchy_Skin *pxSkin = this;
    while (pxSkin->m_pxNextLowerSkin != NULL && uLevels > 0) {
        pxSkin = pxSkin->m_pxNextLowerSkin;
        --uLevels;
    }
    return pxSkin;
}

// match: 0x00BBBD90
void Asura_Hierarchy_Skin::CopyFromRootSkin(const Asura_Hierarchy_Skin *pxRootSkin)
{
    NumberOfBones = pxRootSkin->NumberOfBones;
    ParentBone = pxRootSkin->ParentBone;
    m_piMirroredBone = pxRootSkin->m_piMirroredBone;
    BoneRestPose = pxRootSkin->BoneRestPose;
    m_pxBoneRestPoseInverseTransforms = pxRootSkin->m_pxBoneRestPoseInverseTransforms;
    m_pxBoneRestPoseTransforms = pxRootSkin->m_pxBoneRestPoseTransforms;

    NumberOfMarkerPoints = pxRootSkin->NumberOfMarkerPoints;
    MarkerPoint = pxRootSkin->MarkerPoint;

    SectionData = pxRootSkin->SectionData;

    m_bStreamTextures = pxRootSkin->m_bStreamTextures;
    m_fMaxDistanceForSkin = pxRootSkin->m_fMaxDistanceForSkin;
}




























// match: 0x00BBBE90
const Asura_Hierarchy_Bone_Anim &Asura_Hierarchy_Bone_Anim::operator=(const Asura_Hierarchy_Bone_Anim &xAnim)
{
    if (this != &xAnim) {
        delete[] KeyFrames;
        delete[] Positions;
        KeyFrames = NULL;
        Positions = NULL;
        Initialise(xAnim.NumberOfKeyFrames, xAnim.ConstantOffset);

        for (int i = 0; i < NumberOfKeyFrames; ++i) {
            KeyFrames[i] = xAnim.KeyFrames[i];
            if (i == 0 || !ConstantOffset) {
                Positions[i] = xAnim.Positions[i];
            }
        }
    }
    return *this;
}



// match: 0x00BBC010
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Hierarchy_Anim::SetBB(const Asura_Bounding_Box *pxBB)
{
    if (pxBB != NULL) {
        if (m_pxBB == NULL) {
            m_pxBB = new Asura_Bounding_Box;
        }
        *m_pxBB = *pxBB;
        m_fBoundingRadius = m_pxBB->CalculateExtents().Magnitude() * 0.5f;
    } else if (m_pxBB != NULL) {
        delete m_pxBB;
        m_pxBB = NULL;
        m_fBoundingRadius = 0.0f;
    }
}
























































































































































































































































































































// match: 0x00BBC160
void Asura_Hierarchy_Anim::Initialise()
{
    NumberOfBones = 1;
    Duration = 0.0f;

    BoneAnims = NULL;
    BoneLengths = NULL;
    m_iBoneForMovementScale = 0;

    NumberOfAnimationFlags = 0;
    AnimationFlags = NULL;

    Speed = 0.0f;
    Direction = 0.0f;

    IsDeltaAnimation = 0;
    m_bSharedAnimDeltaPos = 0;
    m_bSharedAnimDeltaOrient = 0;
    m_bHasFacialAnimation = 0;

    m_pxCompressedQuatKeyFrames = NULL;
    m_pxCompressedTimeKeyFrames = NULL;
    m_pxCompressedBoneData = NULL;
    m_pxCompressedBoneOffsets = NULL;
    m_uTotalNumberOfCompressedKeyFrames = 0;
    m_uTotalNumberOfCompressedBoneOffsets = 0;

    m_pxBB = NULL;
    m_fBoundingRadius = 0.0f;

    m_fLoopPoint = 0.0f;

    m_iNumberOfAnimationSounds = 0;
    m_pxAnimationSounds = NULL;

    m_iNumberOfSoundDefns = 0;
    m_pxSoundDefns = NULL;

    m_bHasMovementData = false;

    m_uBoneHierarchyHash = 0;
    m_puBoneIDs = NULL;

    m_uHashID = 0;
}




























// match: 0x00BBC350
Asura_Hierarchy_Anim::~Asura_Hierarchy_Anim()
{
    if (m_uHashID != 0) {
        if (Asura_Animation_System::GetShouldRegisterHierarchyAnimsWithMetaTagLibrary()) {
            Asura_Animation_System::GetMetaTaggedResourceLibrary().Unregister(m_uHashID);
        }
    }
    Shutdown();
} // match: 0x00BBC470
void Asura_Hierarchy_Anim::Shutdown()
{
    delete[] BoneAnims;
    BoneAnims = NULL;
    delete[] BoneLengths;
    BoneLengths = NULL;
    delete[] AnimationFlags;
    AnimationFlags = NULL;
    delete[] m_pxCompressedQuatKeyFrames;
    m_pxCompressedQuatKeyFrames = NULL;
    delete[] m_pxCompressedTimeKeyFrames;
    m_pxCompressedTimeKeyFrames = NULL;
    delete[] m_pxCompressedBoneData;
    m_pxCompressedBoneData = NULL;
    delete[] m_pxCompressedBoneOffsets;
    m_pxCompressedBoneOffsets = NULL;
    if (m_pxBB != NULL) {
        delete m_pxBB;
    }
    delete[] m_pxAnimationSounds;
    m_pxAnimationSounds = NULL;
    delete[] m_pxSoundDefns;
    m_pxSoundDefns = NULL;
    delete[] m_puBoneIDs;
    m_puBoneIDs = NULL;
}




























// match: 0x00BBC6E0
void Asura_Hierarchy_Anim::MakeCompressedKeyFrames()
{
    ASURA_ASSERT(!HasCompressedKeyFrames(), "already has compressed keyframes - will cause memory leak");

    m_uTotalNumberOfCompressedKeyFrames = 0;
    m_uTotalNumberOfCompressedBoneOffsets = 0;
    int iBoneArraySize = GetBoneArraySize();
    for (int u = 0; u < iBoneArraySize; ++u) {
        m_uTotalNumberOfCompressedKeyFrames += BoneAnims[u].NumberOfKeyFrames;
        m_uTotalNumberOfCompressedBoneOffsets += BoneAnims[u].ConstantOffset ? 1 : BoneAnims[u].NumberOfKeyFrames;
    }



    m_pxCompressedQuatKeyFrames = (m_uTotalNumberOfCompressedKeyFrames > 0) ? new Asura_Comp_Quat_Fast[m_uTotalNumberOfCompressedKeyFrames] : NULL;
    m_pxCompressedTimeKeyFrames = (m_uTotalNumberOfCompressedKeyFrames > 0) ? new unsigned short[m_uTotalNumberOfCompressedKeyFrames] : NULL;
    m_pxCompressedBoneOffsets = (m_uTotalNumberOfCompressedBoneOffsets > 0) ? new Asura_Vector_3[m_uTotalNumberOfCompressedBoneOffsets] : NULL;
    m_pxCompressedBoneData = (iBoneArraySize > 0) ? new Asura_Hierarchy_Bone[iBoneArraySize] : NULL;

    unsigned int w = 0;
    unsigned int x = 0;

    for (int u = 0; u < iBoneArraySize; ++u) {
        ASURA_ASSERT(BoneAnims[u].NumberOfKeyFrames < 65536, "too many keyframes");
        m_pxCompressedBoneData[u].m_usNumberOfKeyFrames = static_cast<unsigned short>(BoneAnims[u].NumberOfKeyFrames);
        if (m_pxCompressedBoneData[u].m_usNumberOfKeyFrames != 0) {



            ASURA_ASSERTF(w < 65536 && x < 65536, "too many anim frames in anim '%s'", GetName());
            m_pxCompressedBoneData[u].m_usFirstKeyFrameIndex = static_cast<unsigned short>(w);
            m_pxCompressedBoneData[u].m_usFirstBoneOffsetIndex = static_cast<unsigned short>(x);
            for (int v = 0; v < BoneAnims[u].NumberOfKeyFrames; ++v) {
                m_pxCompressedQuatKeyFrames[w].FromQuat(BoneAnims[u].KeyFrames[v].Quat);
                m_pxCompressedTimeKeyFrames[w] = static_cast<unsigned short>(BoneAnims[u].KeyFrames[v].Time * 65535.0f);
                ++w;
            }
            if (BoneAnims[u].ConstantOffset) {
                m_pxCompressedBoneData[u].m_usNumberOfBoneOffsets = 1;
                m_pxCompressedBoneOffsets[x] = BoneAnims[u].Positions[0];
                ++x;
            } else {
                m_pxCompressedBoneData[u].m_usNumberOfBoneOffsets = static_cast<unsigned short>(BoneAnims[u].NumberOfKeyFrames);
                Asura_Mem::Copy(&m_pxCompressedBoneOffsets[x], BoneAnims[u].Positions, BoneAnims[u].NumberOfKeyFrames * sizeof(Asura_Vector_3));
                x += BoneAnims[u].NumberOfKeyFrames;
            }
        }
    }
}













// match: 0x00BBD4D0
void Asura_Hierarchy_Anim::RemakeCompressedKeyFrames()
{
    ASURA_ASSERT(HasCompressedKeyFrames(), "Should have called MakeCompressedKeyFrames before this");
    if (!HasCompressedKeyFrames()) {
        return;
    }

    int iBoneArraySize = GetBoneArraySize();
    unsigned int uTotalNumberOfCompressedKeyFrames = 0;
    unsigned int uTotalNumberOfCompressedBoneOffsets = 0;
    for (int u = 0; u < iBoneArraySize; ++u) {
        uTotalNumberOfCompressedKeyFrames += BoneAnims[u].NumberOfKeyFrames;
        uTotalNumberOfCompressedBoneOffsets += BoneAnims[u].ConstantOffset ? 1 : BoneAnims[u].NumberOfKeyFrames;
    }



    ASURA_ASSERT(m_uTotalNumberOfCompressedKeyFrames == uTotalNumberOfCompressedKeyFrames, "Error - RemakeCompressedKeyFrames only works if the number of key frames hasn't changed");
    ASURA_ASSERT(m_uTotalNumberOfCompressedBoneOffsets == uTotalNumberOfCompressedBoneOffsets, "Error - RemakeCompressedKeyFrames only works if the number of bone offsets hasn't changed");

    if (m_uTotalNumberOfCompressedKeyFrames != uTotalNumberOfCompressedKeyFrames || m_uTotalNumberOfCompressedBoneOffsets != uTotalNumberOfCompressedBoneOffsets) {
        return;
    }

    unsigned int w = 0;
    unsigned int x = 0;


    for (int u = 0; u < iBoneArraySize; ++u) {
        ASURA_ASSERT(BoneAnims[u].NumberOfKeyFrames < 65536, "too many keyframes");
        m_pxCompressedBoneData[u].m_usNumberOfKeyFrames = static_cast<unsigned short>(BoneAnims[u].NumberOfKeyFrames);
        if (m_pxCompressedBoneData[u].m_usNumberOfKeyFrames != 0) {



            ASURA_ASSERTF(w < 65536 && x < 65536, "too many anim frames in anim '%s'", GetName());
            m_pxCompressedBoneData[u].m_usFirstKeyFrameIndex = static_cast<unsigned short>(w);
            m_pxCompressedBoneData[u].m_usFirstBoneOffsetIndex = static_cast<unsigned short>(x);
            for (int v = 0; v < BoneAnims[u].NumberOfKeyFrames; ++v) {
                m_pxCompressedQuatKeyFrames[w].FromQuat(BoneAnims[u].KeyFrames[v].Quat);
                m_pxCompressedTimeKeyFrames[w] = static_cast<unsigned short>(BoneAnims[u].KeyFrames[v].Time * 65535.0f);
                ++w;
            }
            if (BoneAnims[u].ConstantOffset) {
                m_pxCompressedBoneData[u].m_usNumberOfBoneOffsets = 1;
                m_pxCompressedBoneOffsets[x] = BoneAnims[u].Positions[0];
                ++x;
            } else {
                m_pxCompressedBoneData[u].m_usNumberOfBoneOffsets = static_cast<unsigned short>(BoneAnims[u].NumberOfKeyFrames);
                Asura_Mem::Copy(&m_pxCompressedBoneOffsets[x], BoneAnims[u].Positions, BoneAnims[u].NumberOfKeyFrames * sizeof(Asura_Vector_3));
                x += BoneAnims[u].NumberOfKeyFrames;
            }
        }
    }
}









// match: 0x00BBDA80
void Asura_Hierarchy_Anim::DetermineMovementScaleBone()
{
    m_iBoneForMovementScale = 0;
    if (BoneLengths == NULL) {
        return;
    }
    if (NumberOfBones < 2) {
        return;
    }
    if (BoneLengths[0] < 0.1f && BoneLengths[1] > BoneLengths[0]) {
        m_iBoneForMovementScale = 1;
    }
}



// match: 0x00BBDB20
float Asura_Hierarchy_Anim::GetMovementScale(const Asura_Hierarchy_Skin *pxSkin) const
{
    if (pxSkin != NULL && BoneLengths != NULL) {
        if (BoneLengths[m_iBoneForMovementScale] > 0.01f && m_iBoneForMovementScale < pxSkin->NumberOfBones) {
            return pxSkin->BoneRestPose[m_iBoneForMovementScale].Position.Magnitude() / BoneLengths[m_iBoneForMovementScale];
        }
    }
    return 1.0f;
}


// match: 0x00BBDBE0
bool Asura_Hierarchy_Anim::GetPositionOfFlagStart(int iFlag, float &fParametricPosition) const
{
    const Asura_Animation_Flag_Interval *pxInterval = AnimationFlags;
    const Asura_Animation_Flag_Interval *pxIntervalEnd = pxInterval + NumberOfAnimationFlags;
    for (; pxInterval < pxIntervalEnd; ++pxInterval) {
        if (pxInterval->Flag & iFlag) {
            fParametricPosition = pxInterval->StartTime;
            return true;
        }
    }
    return false;
}





// match: 0x00BBDC80
bool Asura_Hierarchy_Anim::GetPositionOfFlagEnd(int iFlag, float &fParametricPosition) const
{
    const Asura_Animation_Flag_Interval *pxInterval = AnimationFlags;
    const Asura_Animation_Flag_Interval *pxIntervalEnd = pxInterval + NumberOfAnimationFlags;
    for (; pxInterval < pxIntervalEnd; ++pxInterval) {
        if (pxInterval->Flag & iFlag) {
            fParametricPosition = pxInterval->EndTime;
            return true;
        }
    }
    return false;
}





// match: 0x00BBDD20
const Asura_Collision_Object *Asura_Hierarchy_Skin::GetCollisionObject() const
{
    return m_pxCollisionObject;
}










// match: 0x00BBDD60
const Asura_Bounding_Box &Asura_Hierarchy_Skin::GetCollisionBB() const
{
    return (m_pxCollisionObject != NULL) ? m_pxCollisionObject->GetBoundingBox() : m_xBB;
}










// match: 0x00BBDE00
void Asura_Hierarchy_Skin::SetCollisionBB(const Asura_Bounding_Box &xBB)
{
    if (m_bHasCollisionBox) delete m_pxCollisionObject;
    if (m_bHasCollisionMesh) delete m_pxCollisionObject;
    m_bHasCollisionBox = 1;
    m_bHasCustomCollisionBox = 1;
    m_bHasCollisionMesh = 0;


    m_pxCollisionObject = new Asura_Collision_Box(xBB);
}














// match: 0x00BBE000
void Asura_Hierarchy_Skin::SetCollisionMesh(Asura_CollisionMesh *pxCollMesh)
{
    if (m_bHasCollisionBox) {
        delete m_pxCollisionObject;
    }
    if (m_bHasCollisionMesh) {
        delete m_pxCollisionObject;
    }
    m_bHasCollisionBox = 0;
    m_bHasCustomCollisionBox = 0;
    m_bHasCollisionMesh = 1;
    m_pxCollisionObject = pxCollMesh;
}
// match: 0x00BBE1A0
void Asura_Hierarchy_Skin::RenderCollisionMesh(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const unsigned int uColour) const
{
    const Asura_CollisionMesh *pxCollisionMesh = GetCollisionMesh();
    if (pxCollisionMesh == NULL) {


        ASURA_ASSERT(false, "No collision-mesh for this skin.");
    }
}







// match: 0x00BBE2E0
void Asura_Hierarchy_Skin::RenderLOSMesh(const Asura_Animation *pxAnim, const unsigned int uColour) const
{
}























































































// match: 0x00BBE3A0
static const Asura_Hierarchy_Sound *GetSoundPropertiesFromAnimSoundIDMain(int iNumberOfSounds, const Asura_Hierarchy_Sound *pxSounds, int iAnimSoundID)
{
    if (iNumberOfSounds != 0) {
        int iMax = iNumberOfSounds;
        int iMin = 0;
        int iCurrent = (iMin + iMax) / 2;
        do {
            if (pxSounds[iCurrent].m_iAnimSoundID == iAnimSoundID) {
                break;
            }
            if (pxSounds[iCurrent].m_iAnimSoundID > iAnimSoundID) {
                iMax = iCurrent;
            } else {
                iMin = iCurrent;
            }
            iCurrent = (iMin + iMax) / 2;
        } while (iCurrent != iMin);

        if (pxSounds[iCurrent].m_iAnimSoundID == iAnimSoundID) {
            int iFirst = iCurrent;
            while (iFirst > 0 && pxSounds[iFirst - 1].m_iAnimSoundID == iAnimSoundID) {
                --iFirst;
            }
            int iLast = iCurrent;
            while (iLast < iNumberOfSounds - 1 && pxSounds[iLast + 1].m_iAnimSoundID == iAnimSoundID) {
                ++iLast;
            }
            if (iFirst != iLast) {
                iCurrent = iFirst + (Asura_Random::GetIntU() % (iLast + 1 - iFirst));
            }
            return &pxSounds[iCurrent];
        }
    }
    return NULL;
}















// match: 0x00BBE320
const Asura_Hierarchy_Sound *Asura_Hierarchy_Skin::GetSoundPropertiesFromAnimSoundID(int iAnimSoundID) const
{
    if (m_iNumberOfSoundDefns != 0) {
        return GetSoundPropertiesFromAnimSoundIDMain(m_iNumberOfSoundDefns, m_pxSoundDefns, iAnimSoundID);
    }
    return NULL;
}

// match: 0x00BBE6F0
const Asura_Hierarchy_Sound *Asura_Hierarchy_Anim::GetSoundPropertiesFromAnimSoundID(int iAnimSoundID) const
{
    if (m_iNumberOfSoundDefns != 0) {
        return GetSoundPropertiesFromAnimSoundIDMain(m_iNumberOfSoundDefns, m_pxSoundDefns, iAnimSoundID);
    }
    return NULL;
}



























































































// match: 0x00BBE770
void Asura_Hierarchy_Skin::ApplyMirroring(int iBone, bool bDeltaAnim, Asura_Quat &xQuat, Asura_Vector_3 &xPos) const
{
    if (m_piMirroredBone != NULL && m_piMirroredBone[iBone] == iBone) {
        int iParent = ParentBone[iBone];
        while (iParent != 0) {
            if (iParent != m_piMirroredBone[iParent]) {
                return;
            }
            iParent = ParentBone[iParent];
        }
    }
    xQuat.y = -xQuat.y;
    xQuat.z = -xQuat.z;
    xPos.x = -xPos.x;
}








// match: 0x00BBE870
unsigned int Asura_Hierarchy_Skin::GetMaterials(const unsigned int uMaterialsArraySize, unsigned int *puMaterialsArray, bool bGetMaterialsFromAllLODs) const
{
    const Asura_Hierarchy_Skin *pxHierarchy = this;
    unsigned int uNumMaterialsOutput = 0;
    do {
        uNumMaterialsOutput += Platform_GetMaterials(uMaterialsArraySize - uNumMaterialsOutput, puMaterialsArray + uNumMaterialsOutput);
        pxHierarchy = pxHierarchy->m_pxNextLowerSkin;
    } while (bGetMaterialsFromAllLODs && pxHierarchy != NULL && uNumMaterialsOutput < uMaterialsArraySize);
    return uNumMaterialsOutput;
}






// match: 0x00BBF150
template <bool bRespectMaterialOverrides>
static bool IsMaterialTransparent(const unsigned int uMaterialHash)
{
    const Asura_MaterialResponse *pxMaterialResponse = Asura_MaterialResponse_System::GetMaterialByHashID(uMaterialHash, bRespectMaterialOverrides);


    if (pxMaterialResponse == NULL)
    {
        return false;
    }
    else
    {
        return pxMaterialResponse->IsTransparent();
    }
}
// match: 0x00BBE920
bool Asura_Hierarchy_Skin::HasAnyTransparentMaterials(bool bRespectMaterialOverrides) const
{
    if (bRespectMaterialOverrides) {
        return Platform_AnyMaterialMatchesProperty(IsMaterialTransparent<true>);
    } else {
        return Platform_AnyMaterialMatchesProperty(IsMaterialTransparent<false>);
    }
}

// match: 0x00BBF350
template <bool bRespectMaterialOverrides>
static bool MaterialHasTextureAnimation(const unsigned int uMaterialHash)
{
    const Asura_MaterialResponse *pxMaterialResponse = Asura_MaterialResponse_System::GetMaterialByHashID(uMaterialHash, bRespectMaterialOverrides);

    if (pxMaterialResponse == NULL)
    {
        return false;
    }
    else
    {
        const unsigned int uTextureAnim = pxMaterialResponse->GetTextureAnim();


        return uTextureAnim != 0u;
    }
}
// match: 0x00BBE9A0
bool Asura_Hierarchy_Skin::HasTextureAnimations(bool bRespectMaterialOverrides) const
{
    if (bRespectMaterialOverrides) return Platform_AnyMaterialMatchesProperty(MaterialHasTextureAnimation<true>);
    else return Platform_AnyMaterialMatchesProperty(MaterialHasTextureAnimation<false>);
}


// match: 0x00BBEA20
Asura_Hierarchy_Skin_BoneLODLevel &Asura_Hierarchy_Skin::GetBoneLODLevel(unsigned int uLODIndex)
{
    ASURA_ASSERTF(uLODIndex < ASURA_NUM_BONE_LOD_LEVELS, "Invalid LOD index %d", uLODIndex);
    return m_axBoneLODLevels[(uLODIndex < ASURA_NUM_BONE_LOD_LEVELS) ? uLODIndex : 0];
}

// match: 0x00BBEB00
void Asura_Hierarchy_Skin::SetBoneLODLevel(unsigned int uLODIndex, const Asura_Hierarchy_Skin_BoneLODLevel &xBoneLOD)
{
    ASURA_ASSERTF(uLODIndex < ASURA_NUM_BONE_LOD_LEVELS, "Invalid LOD index %d", uLODIndex);
    if (uLODIndex < ASURA_NUM_BONE_LOD_LEVELS) {
        m_axBoneLODLevels[uLODIndex] = xBoneLOD;
    }
}

// match: 0x00BBEBF0
int Asura_Hierarchy_Skin::GetMaxLODBoneForScale(float fLODScale)
{
    int iMaxBone = 0x7FFFFFFF;
    for (unsigned int uItr = 0; uItr < ASURA_NUM_BONE_LOD_LEVELS; ++uItr) {
        if (m_axBoneLODLevels[uItr].m_fFOVScaledDistance > fLODScale) {
            return iMaxBone;
        }
        iMaxBone = m_axBoneLODLevels[uItr].m_iMaxBone;
    }
    return iMaxBone;
}
