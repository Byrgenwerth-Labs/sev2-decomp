#pragma once

#include "Volume/Asura_Volume.h"

// vtable: 0x019B89E8
class Asura_Volume_Cuboid : public Asura_Volume {
public:
    Asura_Volume_Cuboid(const Asura_Bounding_Box &, const Asura_Quat &);
    Asura_Volume_Cuboid();
    virtual ~Asura_Volume_Cuboid();


















    // match: 0x013A8A80
    // Asura_Volume_Cuboid::GetClassification
    virtual Asura_Volume_Classification GetClassification() const { return ASURA_VOLUME_CLASSIFICATION_CUBOID; }
    virtual bool Contains(const Asura_Vector_3 &) const;
    virtual bool Overlaps(const Asura_Bounding_Box &) const;
    virtual bool IntersectsOBB(const Asura_OBB &) const;
    virtual bool ReduceSphereRadius(const Asura_Vector_3 &, float &) const;


    // match: 0x013A8AC0
    // Asura_Volume_Cuboid::GetVolumeOrient
    virtual Asura_Quat *GetVolumeOrient() { return &m_xOrient; }
    // match: 0x013A8B00
    // Asura_Volume_Cuboid::GetVolumeBox
    virtual Asura_Bounding_Box *GetVolumeBox() { return &m_xBox; }
    // match: 0x013A8B40
    // Asura_Volume_Cuboid::SetBoundingBox
    virtual void SetBoundingBox(const Asura_Bounding_Box &xBox) { m_xBox = xBox; }
    // match: 0x011890B0
    // stop: temp layout: $T wrap (2 slots)
    virtual void SetPosition(const Asura_Vector_3 &xPos) { m_xBox.Displace(xPos - m_xBox.CalculateCentre()); }
    // match: 0x013A8BB0
    // Asura_Volume_Cuboid::Displace
    virtual void Displace(const Asura_Vector_3 &xOffset) { m_xBox.Displace(xOffset); }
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
