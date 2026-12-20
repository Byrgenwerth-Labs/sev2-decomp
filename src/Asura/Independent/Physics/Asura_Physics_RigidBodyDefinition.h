#pragma once

#include "Core/Asura_Maths.h"

class Asura_Collision_Object;
class Asura_CollisionMesh;













class Asura_Physics_RigidBody_ObjectEdge {
public:
    const Asura_AVector3 &GetNormal() const;
    unsigned int GetFirstVertexIndex() const;
    unsigned int GetSecondVertexIndex() const;
private:
    friend class Asura_Physics_RigidBody_ObjectMesh;

    Asura_AVector3 m_xNormal;
    unsigned short m_FirstVertexIndex;
    unsigned short m_SecondVertexIndex;
};
























class Asura_Physics_RigidBody_ObjectMesh {
public:
    static Asura_Physics_RigidBody_ObjectMesh *Create();
    static Asura_Physics_RigidBody_ObjectMesh *CreateCuboid(const Asura_Bounding_Box &);
    static Asura_Physics_RigidBody_ObjectMesh *CreateCuboid(float, float, float);
    static Asura_Physics_RigidBody_ObjectMesh *CreateHexahedron(float, float);
    // match: 0x010FB220
    static void Destroy(Asura_Physics_RigidBody_ObjectMesh *pxMesh)
    {
        delete[] pxMesh->m_pxVertexPositions;
        delete[] pxMesh->m_pxVertexNormals;
        delete[] pxMesh->m_pxEdges;
        delete[] pxMesh->m_pxFaceNormals;
        delete[] pxMesh->m_pusFaceVertexIndices;
        delete pxMesh;
    }
    unsigned int GetNumberOfVertices() const;
    const Asura_AVector3 &GetVertexPosition(unsigned int) const;
    const Asura_AVector3 &GetVertexNormal(unsigned int) const;
    unsigned int GetNumberOfEdges() const;
    const Asura_Physics_RigidBody_ObjectEdge &GetEdge(unsigned int) const;
    unsigned int GetNumberOfFaces() const;
    unsigned int GetVertexIndexOnFace(unsigned int, unsigned int) const;
    const Asura_AVector3 &GetFaceNormal(unsigned int) const;
    unsigned int m_uNumberOfVertices;
    Asura_AVector3 *m_pxVertexPositions;
    Asura_AVector3 *m_pxVertexNormals;
    unsigned int m_uNumberOfEdges;
    Asura_Physics_RigidBody_ObjectEdge *m_pxEdges;
    unsigned int m_uNumberOfFaces;
    Asura_AVector3 *m_pxFaceNormals;
    unsigned short *m_pusFaceVertexIndices;
private:
























































    // match: 0x01130110
    Asura_Physics_RigidBody_ObjectMesh() { }
};




class Asura_Physics_RigidBodyDefinition {
public:
    // match: 0x010E5060
    float GetOBBHalfExtentsX() const { return m_fOBBHalfExtentsX; }
    // match: 0x010E50A0
    float GetOBBHalfExtentsY() const { return m_fOBBHalfExtentsY; }
    // match: 0x010E50E0
    float GetOBBHalfExtentsZ() const { return m_fOBBHalfExtentsZ; }
    // match: 0x010E4F70
    float GetMinimumRadius() const
    {
        float fMinRadius = GetOBBHalfExtentsX();
        fMinRadius = Asura_Maths::Min(fMinRadius, GetOBBHalfExtentsY());
        fMinRadius = Asura_Maths::Min(fMinRadius, GetOBBHalfExtentsZ());
        return fMinRadius;
    }
    // match: 0x010E5120
    float GetMaximumRadius() const
    {
        float fMaxRadius = GetOBBHalfExtentsX();
        fMaxRadius = Asura_Maths::Max(fMaxRadius, GetOBBHalfExtentsY());
        fMaxRadius = Asura_Maths::Max(fMaxRadius, GetOBBHalfExtentsZ());
        return fMaxRadius;
    }
    // match: 0x010E5210
    // stop: temp layout: $T wrap (12 slots)
    void GetSphereStackInfo(Asura_AVector3 &xAxis, float &fRadius) const
    {
        if (GetOBBHalfExtentsX() > GetOBBHalfExtentsY()) {
            if (GetOBBHalfExtentsX() > GetOBBHalfExtentsZ()) {
                xAxis = Asura_AVector3(GetOBBHalfExtentsX(), 0.0f, 0.0f);
                fRadius = Asura_Maths::Max(GetOBBHalfExtentsY(), GetOBBHalfExtentsZ());
            } else {
                xAxis = Asura_AVector3(0.0f, 0.0f, GetOBBHalfExtentsZ());
                fRadius = Asura_Maths::Max(GetOBBHalfExtentsX(), GetOBBHalfExtentsY());
            }
            return;
        }
        if (GetOBBHalfExtentsY() > GetOBBHalfExtentsZ()) {
            xAxis = Asura_AVector3(0.0f, GetOBBHalfExtentsY(), 0.0f);
            fRadius = Asura_Maths::Max(GetOBBHalfExtentsX(), GetOBBHalfExtentsZ());
            return;
        }
        xAxis = Asura_AVector3(0.0f, 0.0f, GetOBBHalfExtentsZ());
        fRadius = Asura_Maths::Max(GetOBBHalfExtentsX(), GetOBBHalfExtentsY());
    }
    const Asura_AVector3 &GetOBBCentreOffset() const;
    bool HasCollisionMesh() const;
    // match: 0x010E81A0
    // stop: incomplete: caller in Asura_Physics_CCD.cpp not yet reconstructed
    const Asura_CollisionMesh *GetCollisionMesh() const { return m_pxCollisionMesh; }
    Asura_Physics_RigidBodyDefinition(const Asura_Collision_Object *);
    Asura_Physics_RigidBodyDefinition();
    // match: 0x010FB1C0
    ~Asura_Physics_RigidBodyDefinition()
    {
        Asura_Physics_RigidBody_ObjectMesh::Destroy(m_pxObjectMesh);
    }
    Asura_Physics_RigidBody_ObjectMesh *m_pxObjectMesh;
private:
    float m_fOBBHalfExtentsX;
    float m_fOBBHalfExtentsY;
    float m_fOBBHalfExtentsZ;
    Asura_AVector3 m_xOBBCentreOffset;
    const Asura_CollisionMesh *m_pxCollisionMesh;
    void CalculateOBBHalfExtents(const Asura_Bounding_Box &);
};
