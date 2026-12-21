#pragma once

class Asura_Vector_3;
class Asura_Bounding_Box;
class Asura_OBB;
class Asura_Quat;
class Asura_Matrix_3x3;
class Asura_DebugLineRender_LineSet;
class Asura_Chunk_Stream;

enum Asura_Volume_Classification {
    ASURA_VOLUME_CLASSIFICATION_NULL = 0,
    ASURA_VOLUME_CLASSIFICATION_CUBOID = 1,
    ASURA_VOLUME_CLASSIFICATION_SPHERE = 2,
    ASURA_VOLUME_CLASSIFICATION_CYLINDER = 3,
    ASURA_VOLUME_CLASSIFICATION_NUMBEROFCLASSES = 4,
};
// vtable: 0x019B8978
// vtable 0x019B8978 (unclaimed: match.exe --gate splices wrong __purecall thunk at +0x4; per-unit MATCH)
class Asura_Volume {
public:
    virtual ~Asura_Volume();
    virtual Asura_Volume_Classification GetClassification() const = 0;
    virtual bool Contains(const Asura_Vector_3 &) const = 0;
    virtual bool Overlaps(const Asura_Bounding_Box &) const = 0;
    virtual bool IntersectsOBB(const Asura_OBB &) const = 0;
    virtual bool ReduceSphereRadius(const Asura_Vector_3 &, float &) const = 0;
    virtual Asura_Quat *GetVolumeOrient() = 0;
    virtual void SetPosition(const Asura_Vector_3 &) = 0;
    virtual void Displace(const Asura_Vector_3 &) = 0;
    virtual void RotateAbout(const Asura_Vector_3 &, const Asura_Matrix_3x3 &) = 0;
    virtual void MoveVolume(const Asura_Quat &, const Asura_Vector_3 &) = 0;
    virtual Asura_Volume *Duplicate() const = 0;
    virtual void Contract(const float) = 0;
    virtual float GetDistanceToPoint(const Asura_Vector_3 &) const = 0;
    virtual bool RayIntersects(const Asura_Vector_3 &, const Asura_Vector_3 &, float *, Asura_Vector_3 *, bool *, Asura_Vector_3 *) const = 0;
    virtual void AddToLineSet(const unsigned int, Asura_DebugLineRender_LineSet &) const = 0;
    virtual void DebugRender(const unsigned int) = 0;
    virtual void GetAABB(Asura_Bounding_Box &) const = 0;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &) = 0;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const = 0;
};
