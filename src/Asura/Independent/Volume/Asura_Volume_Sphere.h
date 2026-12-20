#pragma once

#include "Volume/Asura_Volume.h"

// vtable: 0x019B8C90
class Asura_Volume_Sphere : public Asura_Volume {
public:
    Asura_Volume_Sphere();
    virtual ~Asura_Volume_Sphere();



















    // match: 0x013ADB90
    // Asura_Volume_Sphere::GetClassification
    virtual Asura_Volume_Classification GetClassification() const { return ASURA_VOLUME_CLASSIFICATION_SPHERE; }
    virtual bool Contains(const Asura_Vector_3 &) const;
    virtual bool Overlaps(const Asura_Bounding_Box &) const;
    virtual bool IntersectsOBB(const Asura_OBB &) const;
    virtual bool ReduceSphereRadius(const Asura_Vector_3 &, float &) const;


    // match: 0x013ADBD0
    // Asura_Volume_Sphere::GetVolumeOrient
    virtual Asura_Quat *GetVolumeOrient() { return &m_xOrient; }
    // match: 0x00E99410
    // Asura_Volume_Sphere::GetPositionPtr
    Asura_Vector_3 *GetPositionPtr() { return &m_xPosition; }
    // match: 0x00E99450
    // Asura_Volume_Sphere::GetRadiusPtr
    float *GetRadiusPtr() { return &m_fRadius; }

    // match: 0x013ADC10
    // Asura_Volume_Sphere::SetPosition
    virtual void SetPosition(const Asura_Vector_3 &xPos) { m_xPosition = xPos; }
    // match: 0x013ADC70
    // Asura_Volume_Sphere::Displace
    virtual void Displace(const Asura_Vector_3 &xOffset) { m_xPosition += xOffset; }
    virtual void RotateAbout(const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    virtual void MoveVolume(const Asura_Quat &, const Asura_Vector_3 &);
    virtual Asura_Volume *Duplicate() const;
    void Copy(const Asura_Volume_Sphere *);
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
private:
    static const unsigned int s_uCHUNKVERSION;
};
