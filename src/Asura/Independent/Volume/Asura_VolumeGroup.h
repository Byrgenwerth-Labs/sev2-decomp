#pragma once

class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_DebugLineRender_LineSet;
class Asura_LBAABB_Tree;
class Asura_Matrix_3x3;
class Asura_OBB;
class Asura_Quat;
class Asura_Vector_3;
class Asura_Volume;
class Asura_VolumeGroup;

// pdbx: 0xE23D, 28 bytes
struct Asura_VolumeGroup_Test_Parameters {
    /* 0x0000 */ const Asura_VolumeGroup *m_pxGroup;
    /* 0x0004 */ const Asura_Vector_3 *m_pxPosition;
    /* 0x0008 */ const Asura_Bounding_Box *m_pxBB;
    /* 0x000C */ const Asura_OBB *m_pxOBB;
    /* 0x0010 */ float *m_pfRadius;
    /* 0x0014 */ bool m_bResult;
    /* 0x0018 */ void (__cdecl *m_pfnCallback)(unsigned int);
};

// vtable: 0x019B8D90
// pdbx: 0xDFB1, 16 bytes
class Asura_VolumeGroup {
public:
    Asura_VolumeGroup();
    virtual ~Asura_VolumeGroup(); // vtable +0x00
    void Clear();
    // match: 0x00E06610
    unsigned int GetNumberOfVolumes() const { return m_uNumberOfVolumes; }
    // match: 0x00E760E0
    Asura_Volume *GetVolume(unsigned int uIndex) { return m_ppxVolumes[uIndex]; }
    // match: 0x011868F0
    const Asura_Volume *GetVolume(unsigned int uIndex) const { return m_ppxVolumes[uIndex]; }
    void AddVolume(Asura_Volume *pxVolume);
    void RemoveAndDestroyVolume(Asura_Volume *pxVolume);
    void RemoveAndDestroyVolume(unsigned int uIndex);
    bool Contains(const Asura_Vector_3 &xPosition) const;
    bool Contains(const Asura_Vector_3 &xPosition, void (__cdecl *pfnCallback)(unsigned int)) const;
    Asura_Quat *GetVolumeOrient(unsigned int uIndex);
    void DisplaceVolumes(const Asura_Vector_3 &xOffset);
    void RotateVolumesAbout(const Asura_Vector_3 &xCentre, const Asura_Matrix_3x3 &xOri);
    void MoveVolumes(const Asura_Matrix_3x3 &xRotate, const Asura_Vector_3 &xOffset);
    void MoveVolumes(const Asura_Quat &xRotate, const Asura_Vector_3 &xOffset);
    void UpdateVolumePosAndOri(const Asura_Vector_3 &xLastPos, const Asura_Vector_3 &xNewPos, const Asura_Matrix_3x3 &xLastOri, const Asura_Matrix_3x3 &xNewOri);
    void Copy(const Asura_VolumeGroup *pxFrom);
    bool Overlaps(const Asura_Bounding_Box &xBB) const;
    bool IntersectsOBB(const Asura_OBB &xOBB) const;
    bool OverlapsSphere(const Asura_Vector_3 &, float) const;
    bool ReduceSphereRadius(const Asura_Vector_3 &xCentre, float &fRadius) const;
    bool RayIntersects(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, float *pfDistance, Asura_Vector_3 *pxHitPosition, bool *pbInside, Asura_Vector_3 *pxNormal) const;
    void GetEncompassingAABB(Asura_Bounding_Box &xEncompassingBB) const;
    float DistanceFrom(const Asura_Vector_3 &xPosition) const;
    virtual void AddToLineSet(const unsigned int uARGB, Asura_DebugLineRender_LineSet &xLineSet) const; // vtable +0x04
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, bool bAddLBAABBTree, void (__cdecl *pfnReorderCallback)(const unsigned int *)) const;
    void ReadOrientedVolumeArrayFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uNumberOfVolumes);
    static void LBAABBContainsCallback(const unsigned int uIndex);
    static void LBAABBOverlapsCallback(const unsigned int uIndex);
    static void LBAABBIntersectsOBBCallback(const unsigned int uIndex);
    static void LBAABBReduceSphereRadiusCallback(const unsigned int uIndex);
    void RemoveLBAABBTree();
protected:
    /* 0x0004 */ unsigned int m_uNumberOfVolumes;
    /* 0x0008 */ Asura_Volume **m_ppxVolumes;
    /* 0x000C */ Asura_LBAABB_Tree *m_pxLBAABBTree;
private:
    void SetCapacity(unsigned int uNumberOfVolumes);
    static const unsigned int s_uCHUNKVERSION;
    static const unsigned int s_uCHUNK_FLAG_HAS_LBAABB = 1u;
    static Asura_VolumeGroup_Test_Parameters s_xTestParams;
};

// match: 0x00E760E0
inline Asura_Volume *Asura_VolumeGroup::GetVolume(unsigned int uIndex)
{
    return m_ppxVolumes[uIndex];
}
