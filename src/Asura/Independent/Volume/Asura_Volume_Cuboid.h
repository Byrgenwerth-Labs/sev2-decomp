#pragma once

#include "Volume/Asura_Volume.h"

class Asura_Volume_Cuboid : public Asura_Volume {
public:
    Asura_Volume_Cuboid(const Asura_Bounding_Box &, const Asura_Quat &);
    Asura_Volume_Cuboid();
    virtual ~Asura_Volume_Cuboid();
    virtual Asura_Volume_Classification GetClassification() const;
    virtual bool Contains(const Asura_Vector_3 &) const;
    virtual bool Overlaps(const Asura_Bounding_Box &) const;
    virtual bool IntersectsOBB(const Asura_OBB &) const;
    virtual bool ReduceSphereRadius(const Asura_Vector_3 &, float &) const;
    virtual Asura_Quat *GetVolumeOrient();
    virtual Asura_Bounding_Box *GetVolumeBox();
    virtual void SetBoundingBox(const Asura_Bounding_Box &);
    virtual void SetPosition(const Asura_Vector_3 &);
    virtual void Displace(const Asura_Vector_3 &);
    virtual void RotateAbout(const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    virtual void MoveVolume(const Asura_Quat &, const Asura_Vector_3 &);
    virtual void Contract(const float);
    virtual float GetDistanceToPoint(const Asura_Vector_3 &) const;
    virtual bool RayIntersects(const Asura_Vector_3 &, const Asura_Vector_3 &, float *, Asura_Vector_3 *, bool *, Asura_Vector_3 *) const;
    virtual Asura_Volume *Duplicate() const;
    void Copy(const Asura_Volume_Cuboid *);
    virtual void GetAABB(Asura_Bounding_Box &) const;
    virtual void AddToLineSet(const unsigned int, Asura_DebugLineRender_LineSet &) const;
    virtual void DebugRender(const unsigned int);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    Asura_Vector_3 CalculateCentre() const;
    float GetSqdMinDistFromPoint(const Asura_Vector_3 &) const;
    void CalcMinVectorIntoVolume(const Asura_Vector_3 &, Asura_Vector_3 &) const;
protected:
    Asura_Quat m_xOrient;
    Asura_Bounding_Box m_xBox;
private:
    static const unsigned int s_uCHUNKVERSION;
};
