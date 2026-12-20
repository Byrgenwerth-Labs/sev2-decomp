#pragma once

#include "Decals/Asura_Decal_System.h"



















// vtable: 0x019BA950
class Asura_DecalBuffer_Trilist : public Asura_DecalBuffer {
public:
    Asura_DecalBuffer_Trilist(const Asura_Decal_Template &xDecalTemplate, const unsigned int uVertexBudgetPerDecal,
                              Asura_DecalBuffer_Trilist *pxNext);
    virtual ~Asura_DecalBuffer_Trilist();

    // match: 0x013C6C90
    Asura_DecalBuffer_Trilist *GetNextDecalBuffer() { return m_pxNextDecalBuffer; }
    Asura_DecalBuffer_Trilist *GetBufferForMaterial(int iDecalMaterialIndex);

    class Trilist {
    public:
        unsigned int m_uFirstIndex;
        int m_uNumIndices;
        float m_fCreationTime;
    };

protected:
    void RemoveFadedDecals();
    void RemoveOldestStrip();
    void AddStrip_Internal(const unsigned int uStripLength);
    void CalculateTangentSpace(const Asura_Decal_Vertex *pxStripVertices, Asura_Vector_3 &xNormal,
                               Asura_Vector_3 &xBinormal, Asura_Vector_3 &xTangent);
    unsigned int GetFirstIndex() const;

    unsigned int m_uMaxDecals;
    int m_iDecalMaterialIndex;
    unsigned int m_uNextVertex;
    unsigned int m_uMaxVertices;
    unsigned int m_uNumVertices;
    unsigned int m_uMaxIndices;
    unsigned short *m_pusIndices;
    unsigned int m_uFirstDecal;
    unsigned int m_uNumDecals;
    unsigned int m_uNumTris;
    Asura_DecalBuffer_Trilist *m_pxNextDecalBuffer;

private:
    unsigned int GetNextIndex(const unsigned int uStripLength, const unsigned int uNumNewIndices);
    void AddTrilist(unsigned int uFirstIndex, const unsigned int uStripLength, const unsigned int uNumNewIndices);

    Trilist *m_pxDecalInfo;
};
