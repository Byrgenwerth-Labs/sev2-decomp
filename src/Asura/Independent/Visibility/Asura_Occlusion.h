#pragma once

#include "Core/Asura_Maths.h"
#include "Debugging/Asura_Textured_Quad.h"

class Asura_Chunk_Stream;

class Asura_Occ_SSVertex {
public:
    int m_iX;
    int m_iY;
    float m_fX;
    float m_fY;
    float m_fOneOverZ;
};

class Asura_OcclusionMap {
public:
    Asura_OcclusionMap(unsigned int uWidth, unsigned int uHeight);
    ~Asura_OcclusionMap();
    void Clear();
    void Reference_RenderTriangle(const Asura_Occ_SSVertex &, const Asura_Occ_SSVertex &, const Asura_Occ_SSVertex &);
    void Platform_RenderTriangle(const Asura_Occ_SSVertex &, const Asura_Occ_SSVertex &, const Asura_Occ_SSVertex &);
    void FillHierarchicalData();
    bool TestAABB(const Asura_Bounding_Box &, bool) const;
    // match: 0x013A40D0
    float GetHalfWidth() const { return m_fHalfWidth; }
    // match: 0x013A4110
    float GetHalfHeight() const { return m_fHalfHeight; }
    // match: 0x013A4150
    int GetWidth() const { return m_iWidth; }
    // match: 0x013A4190
    int GetHeight() const { return m_iHeight; }
    void DebugRender(unsigned int);
    bool IsBlank() const;

private:
    bool Reference_TestTriangle(const Asura_Occ_SSVertex &, const Asura_Occ_SSVertex &, const Asura_Occ_SSVertex &, unsigned int) const;
    bool Reference_TestQuad(const Asura_Occ_SSVertex &, const Asura_Occ_SSVertex &, const Asura_Occ_SSVertex &, const Asura_Occ_SSVertex &, unsigned int) const;
    bool Platform_TestQuad(const Asura_Occ_SSVertex &, const Asura_Occ_SSVertex &, const Asura_Occ_SSVertex &, const Asura_Occ_SSVertex &, unsigned int) const;

    int m_iWidth;
    int m_iHeight;
    float m_fHalfWidth;
    float m_fHalfHeight;
    unsigned int m_uNumberOfBuffers;
    float **m_ppfDepthBuffer;
    Asura_Matrix_3x3 m_xWorldToView;
    Asura_Vector_3 m_xCameraPosition;
    Asura_Vector_3 m_xCameraDirection;
    float m_fCameraPosDotDirection;
    bool m_bIsBlank;
    Asura_Textured_Quad *m_pxQuad;
};

class Asura_OcclusionMesh {
public:
    Asura_OcclusionMesh();
    ~Asura_OcclusionMesh();
    void Reset();
    void TransformVertices(const Asura_OcclusionMap *) const;
    void Render(Asura_OcclusionMap *) const;
    bool Load(Asura_Chunk_Stream &, int);
    void Save(Asura_Chunk_Stream &);

private:
    unsigned int m_uNumberOfVertices;
    unsigned int m_uNumberOfIndices;
    Asura_AVector3 *m_pxVertices;
    unsigned short *m_pusIndices;
    Asura_AVector3 *m_pxTransformedVertices;
    Asura_Occ_SSVertex *m_pxScreenSpaceVertices;
    unsigned char *m_pucTransformedVertexBitMask;
};
