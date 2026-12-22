#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
class Asura_Hierarchy_Anim;
class Asura_Hierarchy_Skin;
class Asura_Hierarchy_Sound;
class Asura_String;

// guess: Asura_Chunk_Hierarchy_Anim: out-of-line functions in Asura_Chunk_Hierarchy.cpp (2)
// pdbx: 0x22289, 16 bytes
class Asura_Chunk_Hierarchy_Anim : public Asura_Chunk_Header {
public:
    enum ChunkFlags {
        ChunkFlag_HasBoneLengths = 1,
        ChunkFlag_DeltaAnimation = 2,
        ChunkFlag_DontRemoveKeyframes = 4,
        ChunkFlag_HasBoundingBox = 8,
        ChunkFlag_HasMovementData = 16,
        ChunkFlag_DontCompressKeyframes = 32,
        ChunkFlag_HasHierarchyData = 64,
        ChunkFlag_HasSkinExportTransforms = 128,
        ChunkFlag_SharedAnimDeltaPos = 256,
        ChunkFlag_SharedAnimDeltaOrient = 512,
        ChunkFlag_HasBoneRestPose = 1024,
        ChunkFlag_HasBoneDeltaPose = 2048,
        ChunkFlag_HasFacialAnimation = 4096,
        ChunkFlag_HasBoneHashIDs = 8192,
    };
    bool Process(int fileHandle) const;
private:
    bool Process(Asura_Chunk_Stream &xStream, const char *szFilename, Asura_Hierarchy_Anim *pxPreAllocatedAnim) const;
public:
};

// guess: Asura_Chunk_Hierarchy_CompressedAnim: out-of-line functions in Asura_Chunk_Hierarchy.cpp (2)
// pdbx: 0x222E0, 16 bytes
class Asura_Chunk_Hierarchy_CompressedAnim : public Asura_Chunk_Header {
public:
    enum ChunkFlags {
        ChunkFlag_HasBoneLengths = 1,
        ChunkFlag_DeltaAnimation = 2,
        ChunkFlag_HasBoundingBox = 8,
        ChunkFlag_HasMovementData = 16,
        ChunkFlag_CompressedBoneDataStructure = 32,
        ChunkFlag_SharedAnimDeltaPos = 512,
        ChunkFlag_SharedAnimDeltaOrient = 1024,
        ChunkFlag_HasFacialAnimation = 2048,
        ChunkFlag_HasBoneHashIDs = 4096,
    };
    bool Process(int iFileHandle) const;
private:
    bool Process(Asura_Chunk_Stream &xStream) const;
public:
};

// guess: Asura_Chunk_Hierarchy_MarkerPoints: out-of-line functions in Asura_Chunk_Hierarchy.cpp (1)
// pdbx: 0x2227C, 20 bytes
class Asura_Chunk_Hierarchy_MarkerPoints : public Asura_Chunk_Header {
public:
    bool Process(int fileHandle) const;
    /* 0x0010 */ int NumberOfMarkerPoints;
};

// guess: Asura_Chunk_Hierarchy_SectionBBs: out-of-line functions in Asura_Chunk_Hierarchy.cpp (1)
// pdbx: 0x22300, 16 bytes
class Asura_Chunk_Hierarchy_SectionBBs : public Asura_Chunk_Header {
public:
    bool Process(int iFileHandle) const;
};

// guess: Asura_Chunk_Hierarchy_Skin: out-of-line functions in Asura_Chunk_Hierarchy.cpp (2)
// pdbx: 0x22267, 24 bytes
class Asura_Chunk_Hierarchy_Skin : public Asura_Chunk_Header {
public:
    enum ChunkFlags {
        ChunkFlag_HasSectionArray = 1,
        ChunkFlag_HasCollisionBB = 2,
        ChunkFlag_HasCollisionMesh = 4,
        ChunkFlag_ManualLOD = 8,
        ChunkFlag_HasInitialRestPose = 16,
        ChunkFlag_HasBoneSortKey = 32,
        ChunkFlag_NoIndependentSkinData = 64,
        ChunkFlag_HasBoneHashIDs = 128,
    };
    bool Process(int iFileHandle) const;
    Asura_Hierarchy_Skin *Process(Asura_Chunk_Stream &xStream, Asura_Hierarchy_Skin *pxPreAllocatedSkin, bool bConvertMaterialIDs) const;
    /* 0x0010 */ int NumberOfVertices;
    /* 0x0014 */ int NumberOfBones;
};

// guess: Asura_Chunk_Hierarchy_SkinLOD: out-of-line functions in Asura_Chunk_Hierarchy.cpp (2)
// pdbx: 0x22274, 16 bytes
class Asura_Chunk_Hierarchy_SkinLOD : public Asura_Chunk_Header {
public:
    enum ChunkFlags {
        ChunkFlag_NoIndependentSkinData = 1,
    };
    bool Process(int iFileHandle) const;
    bool Process(Asura_Chunk_Stream &xStream, Asura_Hierarchy_Skin *pxPreAllocatedSkin = NULL, Asura_String *pxOutputRootSkinName = NULL) const;
};

// guess: Asura_Chunk_Hierarchy_Sounds: out-of-line functions in Asura_Chunk_Hierarchy.cpp (2)
// pdbx: 0x2232E, 20 bytes
class Asura_Chunk_Hierarchy_Sounds : public Asura_Chunk_Header {
public:
    enum ChunkFlags {
        ChunkFlag_AnimSounds = 1,
    };
    bool Process(int iFileHandle) const;
private:
    bool Process(Asura_Chunk_Stream &xStream, bool bApplyToSkinOrAnim, int *piNumberOfSoundDefns, Asura_Hierarchy_Sound **ppxSoundDefns, Asura_String *pxName) const;
public:
private:
    /* 0x0010 */ int m_iNumberOfSoundDefns;
};

// guess: Asura_Chunk_MetaTaggedResource_QueryCache_HierarchyAnim: out-of-line functions in Asura_Chunk_Hierarchy.cpp (2)
// pdbx: 0x2229F, 16 bytes
class Asura_Chunk_MetaTaggedResource_QueryCache_HierarchyAnim : public Asura_Chunk_Header {
public:
    class ResourceFindFunctor {
    public:
        const Asura_Hierarchy_Anim *FindResourceA(const unsigned int uResourceHash) const;
    };
    bool Process(Asura_Chunk_Stream &xStream) const;
private:
    static const int s_iChunkVersion;
public:
    typedef Asura_Chunk_Header PARENT;
};

// guess: Asura_Hierarchy_Bone: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x66A0, 8 bytes
class Asura_Hierarchy_Bone {
public:
    /* 0x0000 */ unsigned short m_usNumberOfKeyFrames;
    /* 0x0002 */ unsigned short m_usFirstKeyFrameIndex;
    /* 0x0004 */ unsigned short m_usNumberOfBoneOffsets;
    /* 0x0006 */ unsigned short m_usFirstBoneOffsetIndex;
};

// guess: Asura_Hierarchy_Bone_OldVersion: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x224F4, 16 bytes
class Asura_Hierarchy_Bone_OldVersion {
public:
    /* 0x0000 */ unsigned int m_uNumberOfKeyFrames;
    /* 0x0004 */ unsigned int m_uFirstKeyFrameIndex;
    /* 0x0008 */ unsigned int m_uNumberOfBoneOffsets;
    /* 0x000C */ unsigned int m_uFirstBoneOffsetIndex;
};

// guess: Asura_Hierarchy_Skin_Vertex: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x663B, 72 bytes
class Asura_Hierarchy_Skin_Vertex {
public:
    /* 0x0000 */ Asura_Vector_3 Offset[4];
    /* 0x0030 */ short BoneID[4];
    /* 0x0038 */ float Weight[4];
};
