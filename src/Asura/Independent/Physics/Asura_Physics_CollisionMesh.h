#pragma once

class Asura_CollisionMesh;
class Asura_OBB;
class Asura_Physics_Tri;

// pdbx: 0x1CEBC, 12 bytes
class Asura_Physics_CollisionMesh_Iterator {
public:
    Asura_Physics_CollisionMesh_Iterator(const Asura_CollisionMesh *pxCollisionMesh);
    // match: 0x010F7170
    ~Asura_Physics_CollisionMesh_Iterator() {}
    void AccessFirstTri();
    bool GetCurrentTri(Asura_Physics_Tri &xTri) const;
    unsigned short GetFlagsOfCurrentTri() const;
    void AccessNextTri();
private:
    /* 0x0000 */ unsigned int m_uCurrentPoly;
    /* 0x0004 */ bool m_bCurrentTriIsSecondInQuad;
    /* 0x0008 */ const Asura_CollisionMesh *m_pxCollisionMesh;
};

// guess: Asura_Physics_CollisionOBB_Iterator: out-of-line functions in Asura_Physics_CollisionMesh.cpp (4)
// pdbx: 0x1CEC8, 144 bytes
class Asura_Physics_CollisionOBB_Iterator {
public:
    enum Triangles {
        FRONT_TRIANGLE_1 = 0,
        FRONT_TRIANGLE_2 = 1,
        BACK_TRIANGLE_1 = 2,
        BACK_TRIANGLE_2 = 3,
        LEFT_TRIANGLE_1 = 4,
        LEFT_TRIANGLE_2 = 5,
        RIGHT_TRIANGLE_1 = 6,
        RIGHT_TRIANGLE_2 = 7,
        TOP_TRIANGLE_1 = 8,
        TOP_TRIANGLE_2 = 9,
        BOTTOM_TRIANGLE_1 = 10,
        BOTTOM_TRIANGLE_2 = 11,
        MAX_TRIANGLES = 12,
    };
    Asura_Physics_CollisionOBB_Iterator(const Asura_OBB &xOBB);
    ~Asura_Physics_CollisionOBB_Iterator();
    void AccessFirstTri();
    bool GetCurrentTri(Asura_Physics_Tri &xTri) const;
    void AccessNextTri();
private:
    /* 0x0000 */ unsigned int m_uCurrentPoly;
    /* 0x0004 */ const Asura_OBB &m_xOBB;
    /* 0x0010 */ Asura_AVector3 m_xLTF;
    /* 0x0020 */ Asura_AVector3 m_xRTF;
    /* 0x0030 */ Asura_AVector3 m_xRTB;
    /* 0x0040 */ Asura_AVector3 m_xLTB;
    /* 0x0050 */ Asura_AVector3 m_xLBF;
    /* 0x0060 */ Asura_AVector3 m_xRBF;
    /* 0x0070 */ Asura_AVector3 m_xRBB;
    /* 0x0080 */ Asura_AVector3 m_xLBB;
    Asura_Physics_CollisionOBB_Iterator &operator=(const Asura_Physics_CollisionOBB_Iterator &);
};
