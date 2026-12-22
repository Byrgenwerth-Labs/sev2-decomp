#pragma once

#include "Core/Asura_Maths.h"

class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_CollisionMesh;

class Asura_Collision_Poly {
public:
    Asura_Vector_3 Vertex[3];
    Asura_Vector_3 Normal;
};







































// vtable: 0x01944F6C
class Asura_Collision_Object {
public:
    // match: 0x00D6BEB0
    virtual ~Asura_Collision_Object() {}
    // match: 0x00B71A00
    const Asura_Bounding_Box &GetBoundingBox() const { return m_xBoundingBox; }
    // match: 0x00EA4730
    float GetBoundingRadius() const { return m_fBoundingRadius; }
    virtual int FillPolyArray(int, Asura_Collision_Poly *&, const Asura_Vector_3 &, const Asura_Matrix_3x3 *) const;
    // match: 0x00D6BD90
    virtual bool LOSTest(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
    {
        return LOSTestRotatedBB(xPosition, xOrient, pxInput, pxOutput);
    }
    bool LOSTestRotatedBB(const Asura_Vector_3 &, const Asura_Matrix_3x3 &, const Asura_LOS_InputData *, Asura_LOS_OutputData *) const;
    bool LOSTestSphere(const Asura_Vector_3 &, const Asura_LOS_InputData *, Asura_LOS_OutputData *) const;
    // match: 0x00D6BE00
    virtual const Asura_CollisionMesh *GetMesh() const { return NULL; }
protected:
    Asura_Collision_Object();
    void ResetBB();
    Asura_Bounding_Box m_xBoundingBox;
    float m_fBoundingRadius;
    unsigned short m_usOverallFlags;
    short m_sOverallMaterial;
    unsigned int m_uOverallMaterialResponse;
};

// vtable: 0x01944F80
class Asura_Collision_Box : public Asura_Collision_Object {
public:
    Asura_Collision_Box(const Asura_Bounding_Box &xBB);
    Asura_Collision_Box(float fMinX, float fMaxX, float fMinY, float fMaxY, float fMinZ, float fMaxZ);
    // match: 0x00D6CAC0
    virtual ~Asura_Collision_Box() {}
    void ChangeBB(const Asura_Bounding_Box &xBB);
protected:
    void CalculateRadius();
};

// vtable: 0x01944F94
class Asura_Collision_HeightBox : public Asura_Collision_Box {
public:
    Asura_Collision_HeightBox(float fMinX, float fMaxX, float fMinY, float fMaxY, float fMinZ, float fMaxZ);
    // match: 0x00D6CE80
    virtual ~Asura_Collision_HeightBox() {}
    void SetHeight(float fHeight);
};

// vtable: 0x0194502C
class Asura_Collision_Pane : public Asura_Collision_Box {
public:
    Asura_Collision_Pane(float fSizeX, float fSizeY);
    // match: 0x00D6D0F0
    virtual ~Asura_Collision_Pane() {}
    bool SetSize(float fSizeX, float fSizeY);
};
