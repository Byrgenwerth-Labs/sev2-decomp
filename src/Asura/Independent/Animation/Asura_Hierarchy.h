#pragma once
#include "ChunkSystem/Asura_Chunk_Hierarchy.h"
#include "Mesh/Asura_CollisionMesh.h"
#include "Animation/Asura_PlatformHierarchy.h"
#include "Collections/Asura_Collection_Vector.h"
class Asura_AMatrix4x4;
class Asura_Animation;
class Asura_Animation_Flag_Interval;
class Asura_Animation_Sound;
class Asura_Bounding_Box;
class Asura_Cached_KeyFrame;
class Asura_CollisionMesh;
class Asura_Collision_Object;
class Asura_Comp_Quat_Fast;
class Asura_Hierarchy_Bone;
class Asura_Hierarchy_Section;
class Asura_Hierarchy_Skin_Vertex;
class Asura_Hierarchy_Sound;
class Asura_Matrix_3x3;
class Asura_Mesh;
class Asura_NameTree;
class Asura_Quat;
class Asura_String;
class Asura_Vector_3;
// guess: the header of the hierarchy render flags; no line information names it
enum Asura_HierarchyRenderFlags {
    ASURA_HIERARCHY_RENDER_MASK_ENGINE = 0xFFFFFF00,
    ASURA_HIERARCHY_RENDER_MASK_PROJECT = 0xFF,
    ASURA_HIERARCHY_RENDER_LIGHT_FROM_COMPASS = 0x400000,
    ASURA_HIERARCHY_RENDER_UPDATEBONESALWAYS = 0x1000000,
    ASURA_HIERARCHY_RENDER_DONTRENDER = 0x2000000,
    ASURA_HIERARCHY_RENDER_FORCE_AMBIENT_COLOUR_ONLY = 0x4000000,
    ASURA_HIERARCHY_RENDER_BONES_IN_WORLDSPACE = 0x8000000,
    ASURA_HIERARCHY_RENDER_NO_FRUSTUM_TEST = 0x10000000,
    ASURA_HIERARCHY_RENDER_NO_CSM_SHADOW = 0x20000000,
    ASURA_HIERARCHY_RENDER_NO_SHADOW = 0x40000000,
    ASURA_HIERARCHY_RENDER_NO_SOUND = 0x80000000,
};
// pdbx: 0x6626, 20 bytes
class Asura_Hierarchy_Bone_QuatKeyFrame {
public:
    /* 0x0000 */ Asura_Quat Quat;
    /* 0x0010 */ float Time;
};
// pdbx: 0x5F6A, 28 bytes
class Asura_Hierarchy_Bone_RestFrame {
public:
    /* 0x0000 */ Asura_Vector_3 Position;
    /* 0x000C */ Asura_Quat Quat;
};
// pdbx: 0x6646, 48 bytes
class Asura_Hierarchy_Skin_Normal {
public:
    /* 0x0000 */ Asura_Vector_3 VertexNormal[4];
};
// pdbx: 0x6611, 68 bytes
class Asura_Hierarchy_Marker_Point {
public:
    /* 0x0000 */ Asura_Vector_3 Position;
    /* 0x000C */ Asura_Matrix_3x3 Matrix;
    /* 0x0030 */ int BoneIndex;
    /* 0x0034 */ unsigned int uNameHash;









































 // match: 0x00C309E0
    void SetName(const char *szName) { xName = szName; uNameHash = Asura_GetHashID(szName); }
 // match: 0x00B88560
    Asura_String &GetName() { return xName; }
    const Asura_String &GetName() const;
private:
    /* 0x0038 */ Asura_String xName;
};





























// pdbx: 0x6622, 16 bytes
class Asura_Hierarchy_Bone_Anim {
public:


 // match: 0x00BB3CF0
    Asura_Hierarchy_Bone_Anim()
    {
        KeyFrames = NULL;
        Positions = NULL;
        ConstantOffset = false;
        NumberOfKeyFrames = 0;
    }
 // match: 0x00B6F5F0
    ~Asura_Hierarchy_Bone_Anim()
    {
        delete[] KeyFrames;
        KeyFrames = NULL;
        delete[] Positions;
        Positions = NULL;
    }
 // match: 0x00BB37C0
    void Initialise(int numberOfKeyFrames, bool constantOffset)
    {
        ASURA_ASSERT(!KeyFrames && !Positions, "Already initialised");
        NumberOfKeyFrames = numberOfKeyFrames;
        ConstantOffset = constantOffset;
        KeyFrames = (numberOfKeyFrames > 0) ? new Asura_Hierarchy_Bone_QuatKeyFrame[numberOfKeyFrames] : NULL;
        Positions = ConstantOffset ? new Asura_Vector_3[1] : ((numberOfKeyFrames > 0) ? new Asura_Vector_3[numberOfKeyFrames] : NULL);
    }
    void InitialiseForCompressed(int, bool);
    const Asura_Hierarchy_Bone_Anim &operator=(const Asura_Hierarchy_Bone_Anim &xAnim);
















 // match: 0x00BB3E30
    Asura_Vector_3 &Position(int frame) { return ConstantOffset ? Positions[0] : Positions[frame]; }
    Asura_Quat &Quat(int frame) { return KeyFrames[frame].Quat; } // match: 0x00BB3EC0
    float &Time(int frame) { return KeyFrames[frame].Time; } // match: 0x00BB3F10
    /* 0x0000 */ int NumberOfKeyFrames;
    /* 0x0004 */ bool ConstantOffset;
    /* 0x0008 */ Asura_Hierarchy_Bone_QuatKeyFrame *KeyFrames;
    /* 0x000C */ Asura_Vector_3 *Positions;
};
// pdbx: 0x662A, 28 bytes
class Asura_Hierarchy_SectionBoundingBox {
public:
    /* 0x0000 */ Asura_Bounding_Box m_xBB;
    union {
        struct {
            /* 0x0018:0 */ unsigned int m_uValid : 1;
            /* 0x0018:1 */ unsigned int m_uPad : 31;
        };
        /* 0x0018 */ unsigned int m_uFlags;
    };





























 // match: 0x00C30EE0
    Asura_Hierarchy_SectionBoundingBox()
    {

        m_xBB.Reset();
        m_uFlags = 0;
    }
};



























































// pdbx: 0x662E, 8 bytes
class Asura_Hierarchy_Skin_BoneLODLevel {
public:


 // match: 0x00BB9670
    Asura_Hierarchy_Skin_BoneLODLevel() { m_fFOVScaledDistance = 37.5f * Pi; m_iMaxBone = 0x7FFFFFFF; }




    /* 0x0000 */ float m_fFOVScaledDistance;
    /* 0x0004 */ int m_iMaxBone;
};
// vtable: 0x0192182C
// pdbx: 0x5FCA, 176 bytes
class Asura_Hierarchy_Skin {
    friend class Asura_Chunk_Hierarchy_Skin;
public:
    typedef bool __cdecl MaterialMatchesProperyFn(const unsigned int);
    Asura_Hierarchy_Skin();
    virtual ~Asura_Hierarchy_Skin(); // vtable +0x00
    // match: 0x01533F70
    int GetNumberOfBones() const { return NumberOfBones; }
 // match: 0x00B7BEF0
    const char *GetName() const { return Name.GetString(); }
    // match: 0x00B6FD70
    unsigned int GetHashID() const { return m_uNameHashID; }
    // match: 0x00B8BA60
    unsigned int GetBoneHierarchyHash() const { return m_uBoneHierarchyHash; }
    // match: 0x00B8BAA0
    unsigned int GetBoneHashID(int iBoneID) const { return (iBoneID < NumberOfBones) ? (m_puBoneIDs ? m_puBoneIDs[iBoneID] : 0u) : 0u; }

 // match: 0x00C2FBF0
    void Initialise(int numberOfVertices, int numberOfBones) {
        ASURA_ASSERT(!m_pxBoneRestPoseTransforms && !m_pxBoneRestPoseInverseTransforms, "Already initialised");
        ASURA_ASSERT(!ParentBone && !BoneRestPose, "Already initialised");
        NumberOfVertices = numberOfVertices;
        NumberOfBones = numberOfBones;
        for (unsigned int uItr = 0; uItr < 3; uItr++)
        {
            m_axBoneLODLevels[uItr].m_iMaxBone = Asura_Maths::Min<int>(m_axBoneLODLevels[uItr].m_iMaxBone, numberOfBones - 1);
        }

        if (Asura_PlatformHierarchy_NeedIndependentSkinData() && numberOfVertices != 0)
        {
            VertexData = new Asura_Hierarchy_Skin_Vertex[numberOfVertices];
        }

        ParentBone = (numberOfBones > 0) ? new int[numberOfBones] : NULL;
        BoneRestPose = (NumberOfBones > 0) ? new Asura_Hierarchy_Bone_RestFrame[NumberOfBones] : NULL;

        m_pxBoneRestPoseInverseTransforms = (NumberOfBones > 0) ? new Asura_AMatrix4x4[NumberOfBones] : NULL;
        m_pxBoneRestPoseTransforms = (NumberOfBones > 0) ? new Asura_AMatrix4x4[NumberOfBones] : NULL;
    }
    void Reset();
 // match: 0x00BBB9A0
    bool IsSkinnedModel() const { return NumberOfVertices != 0; }


 // match: 0x00BB96E0
    virtual int GetMirroredBone(int iBone) const { return (m_piMirroredBone != NULL) ? m_piMirroredBone[iBone] : iBone; } // vtable +0x04
    virtual void ApplyMirroring(int iBone, bool bDeltaAnim, Asura_Quat &xQuat, Asura_Vector_3 &xPos) const; // vtable +0x08
private:
    void Initialise();
public:
    /* 0x0004 */ int NumberOfBones;
    /* 0x0008 */ int NumberOfVertices;
    /* 0x000C */ Asura_Hierarchy_Skin_Vertex *VertexData;
    /* 0x0010 */ Asura_Hierarchy_Skin_Normal *NormalData;
    /* 0x0014 */ Asura_Hierarchy_Section *SectionData;
    /* 0x0018 */ Asura_Hierarchy_SectionBoundingBox *m_pxSectionBoundingBoxData;
    void SetupBB();

























 // match: 0x00B79A50
    const Asura_Bounding_Box &GetBB() const { return m_xBB; }
    float GetBoundingRadius() const;
    const Asura_Collision_Object *GetCollisionObject() const;
    const Asura_Bounding_Box &GetCollisionBB() const;
    void SetCollisionBB(const Asura_Bounding_Box &xBB);
    bool HasCollisionBox() const;
    bool HasCustomCollisionBox() const;
    void SetCollisionMesh(Asura_CollisionMesh *pxCollMesh);
    void RenderCollisionMesh(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const unsigned int uColour) const;










 // match: 0x00BBE260
    const Asura_CollisionMesh *GetCollisionMesh() const { return m_bHasCollisionMesh ? static_cast<const Asura_CollisionMesh *>(m_pxCollisionObject) : NULL; }
    Asura_CollisionMesh *GetCollisionMesh();
    bool HasCollisionMesh() const;
    void RenderLOSMesh(const Asura_Animation *pxAnim, const unsigned int uColour) const;









 // match: 0x00CEAF70
    bool GetStreamTextures() const { return m_bStreamTextures; }
    void SetStreamTextures(bool);
    /* 0x001C */ int *ParentBone;
    /* 0x0020 */ Asura_Hierarchy_Bone_RestFrame *BoneRestPose;
    /* 0x0024 */ Asura_AMatrix4x4 *m_pxBoneRestPoseTransforms;
    /* 0x0028 */ Asura_AMatrix4x4 *m_pxBoneRestPoseInverseTransforms;
    /* 0x002C */ int *m_piMirroredBone;
    /* 0x0030 */ Asura_String Name;
    /* 0x003C */ unsigned int m_uNameHashID;
    /* 0x0040 */ int NumberOfMarkerPoints;
    /* 0x0044 */ Asura_Hierarchy_Marker_Point *MarkerPoint;
    /* 0x0048 */ Asura_Hierarchy_Skin *m_pxNextHigherSkin;
    /* 0x004C */ Asura_Hierarchy_Skin *m_pxNextLowerSkin;
    /* 0x0050 */ float m_fMinDistanceForLOD;
    /* 0x0054 */ float m_fMaxDistanceForSkin;
    /* 0x0058 */ int m_iNumberOfSoundDefns;
    /* 0x005C */ Asura_Hierarchy_Sound *m_pxSoundDefns;
    /* 0x0060 */ Asura_NameTree *BoneTree;
    int GetParentBoneIndex(int iBoneIndex) const;
    bool GetBoneIndex(const char *boneName, int &boneIndex);
    bool GetMarkerPointIndex(const char *, int &) const;





























































 // match: 0x00B71A40
    bool GetMarkerPointIndex(unsigned int uMarkerHash, int &iMarkerIndex) const
    {
        for (int i = 0; i < NumberOfMarkerPoints; i++)
        {
            if (MarkerPoint[i].uNameHash == uMarkerHash)
            {
                iMarkerIndex = i;
                return true;
            }
        }
        return false;
    }
 // match: 0x00B71AD0
    unsigned int GetMarkerPointHashID(int iMarkerIndex) const
    {
        if (iMarkerIndex < 0 || iMarkerIndex >= NumberOfMarkerPoints) { return 0; }

        return MarkerPoint[iMarkerIndex].uNameHash;
    }
    bool GetMarkerPositionInRestPose(unsigned int uMarkerHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientation) const;
    void CopyFromRootSkin(const Asura_Hierarchy_Skin *pxRootSkin);
    Asura_Hierarchy_Skin *GetDetailSkinFromDistance(float fDistance);
    const Asura_Hierarchy_Skin *GetDetailSkinFromDistance(float fDistance) const;
    const Asura_Hierarchy_Skin *GetRelativeDetailSkin(unsigned int uLevels) const;
    void CalculateSkinNormalData();
    void CalculateRestPose();
    void CalcRestPoseBone(const int iBone, const Asura_AMatrix4x4 &xTransform);
    unsigned int GetMaterials(const unsigned int uMaterialsArraySize, unsigned int *puMaterialsArray, bool bGetMaterialsFromAllLODs) const;
    bool HasAnyTransparentMaterials(bool bRespectMaterialOverrides) const;
    bool HasTextureAnimations(bool bRespectMaterialOverrides) const;
    int Platform_GetTextureIndex() const;
    const Asura_Hierarchy_Sound *GetSoundPropertiesFromAnimSoundID(int iAnimSoundID) const;
    const Asura_Hierarchy_Skin *GetRootSkin() const;
    Asura_Hierarchy_Skin_BoneLODLevel &GetBoneLODLevel(unsigned int uLODIndex);
    void SetBoneLODLevel(unsigned int uLODIndex, const Asura_Hierarchy_Skin_BoneLODLevel &xBoneLOD);
    int GetMaxLODBoneForScale(float fLODScale);
private:
    void Shutdown();
    unsigned int Platform_GetMaterials(const unsigned int uMaxMaterials, unsigned int *puMaterials) const;
    bool Platform_AnyMaterialMatchesProperty(bool (__cdecl *pfnMatch)(const unsigned int)) const;
    /* 0x0064 */ float m_fBoundingRadius;
    /* 0x0068 */ Asura_Bounding_Box m_xBB;
    /* 0x0080 */ Asura_Collision_Object *m_pxCollisionObject;
    union {
        /* 0x0084 */ unsigned int m_uFlags;
        /* 0x0084:0 */ unsigned int m_bStreamTextures : 1;
    };
    /* 0x0088:0 */ unsigned int m_bHasCollisionBox : 1;
    /* 0x0088:1 */ unsigned int m_bHasCollisionMesh : 1;
    /* 0x0088:2 */ unsigned int m_bHasCustomCollisionBox : 1;
    /* 0x008C */ unsigned int m_uBoneHierarchyHash;
    /* 0x0090 */ unsigned int *m_puBoneIDs;
    /* 0x0094 */ Asura_Mesh *m_pxMesh;
    /* 0x0098 */ Asura_Hierarchy_Skin_BoneLODLevel m_axBoneLODLevels[3];
};

































































// pdbx: 0x668F, 136 bytes
class Asura_Hierarchy_Anim {
    friend class Asura_Chunk_Hierarchy_CompressedAnim;
public:

 // match: 0x00B8B670
    Asura_Hierarchy_Anim()
    {
        Initialise();
    }
    ~Asura_Hierarchy_Anim();


 // match: 0x00BB2790
    const char *GetName() const { return Name.GetString(); }
    // match: 0x00B73550
    unsigned int GetHashID() const { return m_uHashID; }
    int GetNumberOfBones() const { return NumberOfBones; } // match: 0x00BA84F0
    // match: 0x00E4A2B0
    float GetDuration() const { return Duration; }
    float GetSpeed() const;
    // match: 0x00B8BB50
    unsigned int GetBoneHierarchyHash() const { return m_uBoneHierarchyHash; }
 // match: 0x00B8BB90
    int GetBoneIDFromHash(unsigned int uBoneHash) const
    {
        if (m_puBoneIDs == NULL) { return -1; }
        for (int i = 0; i < NumberOfBones; ++i)
        {
            if (m_puBoneIDs[i] == uBoneHash) { return i; }
        }
        return -1;
    }
    unsigned int GetBoneHashID(int) const;
    void Initialise();
    void Shutdown();
    void Reset();






 // match: 0x00BB3B20
    void Initialise(int bones, float duration, bool bHasMovementData)
    {
        ASURA_ASSERT(!BoneAnims, "Already initialised");
        NumberOfBones = bones;
        Duration = duration;
        m_bHasMovementData = bHasMovementData;
        BoneAnims = (GetBoneArraySize() > 0) ? new Asura_Hierarchy_Bone_Anim[GetBoneArraySize()] : NULL;
    }


 // match: 0x00BB3D60
    void AddBoneKeyFrame(const Asura_Vector_3 &position, const Asura_Quat &quat, float t, int f, int boneIndex)
    {
        BoneAnims[boneIndex].Position(f) = position;
        BoneAnims[boneIndex].Quat(f) = quat;
        BoneAnims[boneIndex].Time(f) = t;
    }
 // match: 0x00BBCE80
    bool HasCompressedKeyFrames() const
    {
        return m_uTotalNumberOfCompressedKeyFrames != 0;
    }
 // match: 0x00BA99A0
    int GetNumberOfKeyFrames(const unsigned int uBone) const
    {










        return m_pxCompressedBoneData[uBone].m_usNumberOfKeyFrames;

    }
 // match: 0x00BA99F0
    void GetKeyFrameQuat(Asura_Quat &xQuat, const unsigned int uBone, const unsigned int uFrameNumber) const
    {





















        unsigned int u = m_pxCompressedBoneData[uBone].m_usFirstKeyFrameIndex + uFrameNumber;
        m_pxCompressedQuatKeyFrames[u].ToQuat(xQuat);

    }



 // match: 0x00BC7590
    void SlowGetKeyFrameQuat(Asura_Quat &xQuat, const unsigned int uBone, const unsigned int uFrameNumber) const
    {
        if (BoneAnims != NULL)
        {
            ASURA_ASSERT(BoneAnims[uBone].KeyFrames, "no keyframes");
            xQuat = BoneAnims[uBone].KeyFrames[uFrameNumber].Quat;
        }
        else
        {
            GetKeyFrameQuat(xQuat, uBone, uFrameNumber);
        }
    }
    float GetKeyFrameTime(const unsigned int, const unsigned int) const;
















 // match: 0x00BC76B0
    unsigned int GetBoneFirstKeyframeIndex(const unsigned int uBone) const
    {
        return m_pxCompressedBoneData[uBone].m_usFirstKeyFrameIndex;
    }
 // match: 0x00BC7700
    const unsigned short *GetCompressedTimeKeyFrames() const
    {
        return m_pxCompressedTimeKeyFrames;
    }
 // match: 0x00BC7740
    static float FastGetCompressedKeyFrameTime(const unsigned short *usCompressedTimeKeyFrames, const unsigned int uBoneFirstKeyframeIndex, const unsigned int uFrameNumber)
    {
        unsigned int u = uFrameNumber + uBoneFirstKeyframeIndex;
        int iCompressedTime = usCompressedTimeKeyFrames[u];
        return (iCompressedTime == 65535) ? 1.0f : ((float)iCompressedTime / 65535.0f);
    }
 // match: 0x00BA9A70
    const Asura_Vector_3 &GetKeyFramePosition(const unsigned int uBone, const unsigned int uFrameNumber) const
    {
        unsigned int u;




















        if (m_pxCompressedBoneData[uBone].m_usNumberOfBoneOffsets == 1)
        {
            u = m_pxCompressedBoneData[uBone].m_usFirstBoneOffsetIndex;

        }
        else
        {
            u = m_pxCompressedBoneData[uBone].m_usFirstBoneOffsetIndex + uFrameNumber;
        }
        return m_pxCompressedBoneOffsets[u];

    }
 // match: 0x00BB3F60
    int GetBoneArraySize() const
    {


        return m_bHasMovementData ? NumberOfBones + 1 : NumberOfBones;
    }
 // match: 0x017EF870
    bool HasMovementData() const { return m_bHasMovementData; }

 // match: 0x00BC7B00
    int GetMovementBoneIndex() const { return m_bHasMovementData ? NumberOfBones : -1; }
    bool GetMovementOffset(const Asura_Hierarchy_Skin *pxSkin, float fTimer, Asura_Vector_3 *pxOutput, bool bMirrored) const;
    bool GetMovementOffset(const Asura_Hierarchy_Skin *pxSkin, float fTimer, Asura_Vector_3 *pxOutputPos, Asura_Quat *pxOutputQuat, bool bMirrored) const;
    bool GetVelocity(const Asura_Hierarchy_Skin *pxSkin, float fTimer, float fDuration, Asura_Vector_3 *pxOutput, bool bMirrored, bool bReversed) const;
    bool GetAngularVelocity(float fTimer, float fDuration, Asura_Vector_3 *pxOutputAxis, float *pfOutputAngle, bool bMirrored, bool bReversed) const;
    void GetRelativeBonePosition(int iBone, float fTimer, Asura_Vector_3 *pxOutputPos, Asura_Quat *pxOutputQuat, Asura_Cached_KeyFrame *pxCachedKeyFrame) const;
    float GetMovementScale(const Asura_Hierarchy_Skin *pxSkin) const;


























 // match: 0x00BA9380
    const Asura_Bounding_Box *GetBB() const { return m_pxBB; }
    void SetBB(const Asura_Bounding_Box *pxBB);
    float GetBoundingRadius() const;
 // match: 0x00C32C30
    void SetLoopPoint(float fLoopPoint) { m_fLoopPoint = Asura_Maths::ClampToRange<float>(fLoopPoint, 0.0f, 1.0f); }
    float GetLoopPoint() const;
    void MakeCompressedKeyFrames();
    void RemakeCompressedKeyFrames();
    void DeleteCompressedKeyFrames();
    const Asura_Hierarchy_Sound *GetSoundPropertiesFromAnimSoundID(int iAnimSoundID) const;
    void DetermineMovementScaleBone();




































 // match: 0x00D311D0
    bool HasFacialAnimation() const { return m_bHasFacialAnimation; }
    bool GetPositionOfFlagStart(int iFlag, float &fParametricPosition) const;
    bool GetPositionOfFlagEnd(int iFlag, float &fParametricPosition) const;
    const Asura_Collection_Vector<unsigned int> &GetMetaTagReferenceList() const { return m_xMetaTagReferenceList; } // match: 0x00BBEF10
    /* 0x0000 */ Asura_String Name;
    /* 0x000C */ unsigned int m_uHashID;
    /* 0x0010 */ int NumberOfBones;
    /* 0x0014 */ float Duration;
    /* 0x0018 */ float Speed;
    /* 0x001C */ float Direction;
    /* 0x0020:0 */ unsigned int IsDeltaAnimation : 1;
    /* 0x0020:1 */ unsigned int m_bSharedAnimDeltaPos : 1;
    /* 0x0020:2 */ unsigned int m_bSharedAnimDeltaOrient : 1;
    /* 0x0020:3 */ unsigned int m_bHasFacialAnimation : 1;
    /* 0x0024 */ Asura_Hierarchy_Bone_Anim *BoneAnims;
    /* 0x0028 */ float *BoneLengths;
    /* 0x002C */ int m_iBoneForMovementScale;
    /* 0x0030 */ int NumberOfAnimationFlags;
    /* 0x0034 */ Asura_Animation_Flag_Interval *AnimationFlags;
    /* 0x0038 */ int m_iNumberOfAnimationSounds;
    /* 0x003C */ Asura_Animation_Sound *m_pxAnimationSounds;
    /* 0x0040 */ int m_iNumberOfSoundDefns;
    /* 0x0044 */ Asura_Hierarchy_Sound *m_pxSoundDefns;
 // match: 0x00C32CD0
    Asura_Collection_Vector<unsigned int> &GetMetaTagReferenceList() { return m_xMetaTagReferenceList; }
    /* 0x0048 */ bool m_bHasMovementData;
    /* 0x004C */ Asura_Hierarchy_Bone *m_pxCompressedBoneData;
    /* 0x0050 */ unsigned int m_uTotalNumberOfCompressedKeyFrames;
    /* 0x0054 */ unsigned int m_uTotalNumberOfCompressedBoneOffsets;
    /* 0x0058 */ Asura_Comp_Quat_Fast *m_pxCompressedQuatKeyFrames;
    /* 0x005C */ unsigned short *m_pxCompressedTimeKeyFrames;
    /* 0x0060 */ Asura_Vector_3 *m_pxCompressedBoneOffsets;
private:
    /* 0x0064 */ Asura_Bounding_Box *m_pxBB;
    /* 0x0068 */ float m_fBoundingRadius;
    /* 0x006C */ float m_fLoopPoint;
    /* 0x0070 */ unsigned int m_uBoneHierarchyHash;
    /* 0x0074 */ unsigned int *m_puBoneIDs;
    /* 0x0078 */ Asura_Collection_Vector<unsigned int> m_xMetaTagReferenceList;
};
































































































































































// pdbx: 0x66B1, 1 bytes
class Asura_Hierarchy_System {
    friend struct Asura_SortedRenderItem_Animation;
public:
    static Asura_Hierarchy_Skin *Project_AllocateSkin();
    static void Platform_RenderHierarchy(const Asura_Animation *pxAnim, unsigned int uCamVisFlags, unsigned int uRenderFlags);
    static void Project_RenderHierarchy(const Asura_Animation *pxAnim, unsigned int uCamVisFlags, unsigned int uRenderFlags);
    static void Platform_RenderSkin(const Asura_Animation *pxAnim, float fAlpha, unsigned int uCamVisFlags, unsigned int uRenderFlags);
    static void Project_RenderSkin(const Asura_Animation *pxAnim, unsigned int uCamVisFlags, unsigned int uRenderFlags);
 // match: 0x00F80C20
    static void SetNoCullingFlag(bool bOn) { s_bNoCulling = bOn; }
    static void SetJustRenderForCurCamFlag(bool);
    static void EnableBoneUpdates(bool);
 // match: 0x00F80C60
    static bool ShouldCull() { return !s_bNoCulling; }
    // match: 0x01170580
    static bool ShouldJustRenderForCurCam() { return s_bJustRenderForCurCam; }
    static bool AreBoneUpdatesEnabled();
 // match: 0x0116FC10
    static bool IsInstancingEnabled() { return s_bHierarchyInstancingEnabled; }
    static int GetMultipleStripInstancingThreshold();
    static void Platform_RenderInstanceHierarchyDecal(const Asura_Animation *pxAnim, unsigned int uCamVisFlags);
private:
    friend class Asura_Animation_System; friend class Asura_Animation;
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static void Project_Initialise();
    static void Project_Shutdown();
    static void Project_Reset();
    static void SnapshotTweenData(int);
    static void Render(Asura_Animation *pxAnimation, unsigned int uCamVisFlags, unsigned int uRenderFlags);
    static bool s_bNoCulling;
    static bool s_bJustRenderForCurCam;
    static bool s_bBoneUpdatesEnabled;
    static bool s_bHierarchyInstancingEnabled;
    static int s_iMultipleStripInstancingThreshold;
};
// guess: Asura_Hierarchy_Section: out-of-line functions in Asura_Hierarchy.cpp (2)
// pdbx: 0x664C, 4 bytes
class Asura_Hierarchy_Section {
public:
    Asura_Hierarchy_Section();
    ~Asura_Hierarchy_Section();
    /* 0x0000 */ Asura_CollisionMesh *m_pxLOSMesh;
};
