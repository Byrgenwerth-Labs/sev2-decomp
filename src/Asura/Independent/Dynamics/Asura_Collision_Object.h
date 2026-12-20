#pragma once

#include "Core/Asura_Maths.h"

class Asura_Collision_Poly;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_CollisionMesh;








































// vtable: 0x01944F6C
class Asura_Collision_Object {
public:
    virtual ~Asura_Collision_Object();
    // match: 0x00B71A00
    const Asura_Bounding_Box &GetBoundingBox() const { return m_xBoundingBox; }
    float GetBoundingRadius() const;
    virtual int FillPolyArray(int, Asura_Collision_Poly *&, const Asura_Vector_3 &, const Asura_Matrix_3x3 *) const;
    virtual bool LOSTest(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_LOS_InputData *, Asura_LOS_OutputData *) const;
    bool LOSTestRotatedBB(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_LOS_InputData *, Asura_LOS_OutputData *) const;
    bool LOSTestSphere(const Asura_Vector_3 &, const Asura_LOS_InputData *, Asura_LOS_OutputData *) const;
    virtual const Asura_CollisionMesh *GetMesh() const;
protected:
    Asura_Collision_Object();
    void ResetBB();
    Asura_Bounding_Box m_xBoundingBox;
    float m_fBoundingRadius;
    unsigned short m_usOverallFlags;
    short m_sOverallMaterial;
    unsigned int m_uOverallMaterialResponse;
};

class Asura_Collision_Box : public Asura_Collision_Object {
public:
    Asura_Collision_Box(const Asura_Bounding_Box &xBB);
    Asura_Collision_Box(float fMinX, float fMaxX, float fMinY, float fMaxY, float fMinZ, float fMaxZ);
    virtual ~Asura_Collision_Box();
    void ChangeBB(const Asura_Bounding_Box &xBB);
protected:
    void CalculateRadius();
};
