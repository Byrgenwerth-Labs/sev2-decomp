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
    // match: 0x013A8340
    // Asura_OcclusionMap::Asura_OcclusionMap
    Asura_OcclusionMap(unsigned int uWidth, unsigned int uHeight)
        : m_iWidth(uWidth), m_iHeight(uHeight), m_fHalfWidth(static_cast<float>(uWidth >> 1)), m_fHalfHeight(static_cast<float>(uHeight >> 1))
    {
        m_pxQuad = NULL;
        m_uNumberOfBuffers = 4;
        m_ppfDepthBuffer = new float *[m_uNumberOfBuffers];


        for (unsigned int u = 0; u < m_uNumberOfBuffers; ++u) {
            m_ppfDepthBuffer[u] = static_cast<float *>(Asura_AllocateAlign(uWidth * uHeight * sizeof(float), ASURA_ALIGN_128_BYTE, __FILE__, __LINE__, 0));
            uWidth >>= 1;
            uHeight >>= 1;
        }
        m_xWorldToView.Identity();
        m_xCameraPosition.Zero();
        m_xCameraDirection.Zero();
        m_fCameraPosDotDirection = 0.0f;
        m_bIsBlank = true;
    }


    // match: 0x013A7DE0
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
    // Asura_OcclusionMap::~Asura_OcclusionMap
    ~Asura_OcclusionMap()
    {
        delete m_pxQuad;
        for (unsigned int u = 0; u < m_uNumberOfBuffers; ++u) {
            Asura_DeallocateAlign(m_ppfDepthBuffer[u], __FILE__, __LINE__);
        }
        delete[] m_ppfDepthBuffer;
    }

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
    // match: 0x013A8790
    // Asura_OcclusionMesh::Asura_OcclusionMesh
    Asura_OcclusionMesh()
    {
        m_uNumberOfVertices = 0;
        m_uNumberOfIndices = 0;
        m_pxVertices = NULL;
        m_pusIndices = NULL;
        m_pxTransformedVertices = NULL;
        m_pxScreenSpaceVertices = NULL;
        m_pucTransformedVertexBitMask = NULL;
    }

    // match: 0x013A7D20
    // Asura_OcclusionMesh::~Asura_OcclusionMesh
    ~Asura_OcclusionMesh()
    {
        Reset();
    }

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
