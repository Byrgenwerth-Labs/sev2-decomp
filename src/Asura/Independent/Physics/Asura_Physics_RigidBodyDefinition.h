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
    static void Destroy(Asura_Physics_RigidBody_ObjectMesh *);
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
    float GetOBBHalfExtentsX() const;
    float GetOBBHalfExtentsY() const;
    float GetOBBHalfExtentsZ() const;
    float GetMinimumRadius() const;
    float GetMaximumRadius() const;
    void GetSphereStackInfo(Asura_AVector3 &, float &) const;
    const Asura_AVector3 &GetOBBCentreOffset() const;
    bool HasCollisionMesh() const;
    const Asura_CollisionMesh *GetCollisionMesh() const;
    Asura_Physics_RigidBodyDefinition(const Asura_Collision_Object *);
    Asura_Physics_RigidBodyDefinition();
    ~Asura_Physics_RigidBodyDefinition();
    Asura_Physics_RigidBody_ObjectMesh *m_pxObjectMesh;
private:
    float m_fOBBHalfExtentsX;
    float m_fOBBHalfExtentsY;
    float m_fOBBHalfExtentsZ;
    Asura_AVector3 m_xOBBCentreOffset;
    const Asura_CollisionMesh *m_pxCollisionMesh;
    void CalculateOBBHalfExtents(const Asura_Bounding_Box &);
};
