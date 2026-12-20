#pragma once

#include "Volume/Asura_Volume.h"

class Asura_Volume_Cylinder : public Asura_Volume {
public:
    Asura_Volume_Cylinder(const Asura_Vector_3 &, const Asura_Quat &, const float, const float);
    Asura_Volume_Cylinder();
    virtual ~Asura_Volume_Cylinder();
    virtual Asura_Volume_Classification GetClassification() const;
    virtual bool Contains(const Asura_Vector_3 &) const;
    virtual bool Overlaps(const Asura_Bounding_Box &) const;
    virtual bool IntersectsOBB(const Asura_OBB &) const;
    virtual bool ReduceSphereRadius(const Asura_Vector_3 &, float &) const;
    virtual Asura_Quat *GetVolumeOrient();























    // match: 0x00E99490
    // Asura_Volume_Cylinder::GetPositionPtr
    Asura_Vector_3 *GetPositionPtr() { return &m_xPosition; }
    // match: 0x00E994D0
    // Asura_Volume_Cylinder::GetRadiusPtr
    float *GetRadiusPtr() { return &m_fRadius; }
    // match: 0x00E99510
    // Asura_Volume_Cylinder::GetHeightPtr
    float *GetHeightPtr() { return &m_fHeight; }

    virtual void SetPosition(const Asura_Vector_3 &);
    virtual void Displace(const Asura_Vector_3 &);
    virtual void RotateAbout(const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    virtual void MoveVolume(const Asura_Quat &, const Asura_Vector_3 &);
    virtual Asura_Volume *Duplicate() const;
    void Copy(const Asura_Volume_Cylinder *);
    virtual void Contract(const float);
    virtual float GetDistanceToPoint(const Asura_Vector_3 &) const;
    virtual bool RayIntersects(const Asura_Vector_3 &, const Asura_Vector_3 &, float *, Asura_Vector_3 *, bool *, Asura_Vector_3 *) const;
    virtual void GetAABB(Asura_Bounding_Box &) const;
    virtual void AddToLineSet(const unsigned int, Asura_DebugLineRender_LineSet &) const;
    virtual void DebugRender(const unsigned int);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
protected:
    Asura_Quat m_xOrient;
    Asura_Vector_3 m_xPosition;
    float m_fRadius;
    float m_fHeight;
private:
    static const unsigned int s_uCHUNKVERSION;
};
