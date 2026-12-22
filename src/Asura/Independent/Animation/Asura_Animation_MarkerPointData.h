#pragma once

#include "Collections/Asura_Collection_HashTable.h"

class Asura_Animation;
class Asura_Matrix_3x3;
class Asura_Vector_3;

const unsigned int uASURA_HASHID_MARKER_EYES = 0x002FBC62;

// guess: Asura_Animation_MarkerPointData: out-of-line functions in Asura_Animation_MarkerPointData.cpp (5)
// pdbx: 0x6E2F, 20 bytes
class Asura_Animation_MarkerPointData {
public:
    class MarkerPointData {
    public:
        /* 0x0000 */ Asura_Quat m_xOrientation;
        /* 0x0010 */ Asura_Vector_3 m_xPosition;
        /* 0x001C */ unsigned int m_uUpdateStamp;
        /* 0x0020 */ bool m_bWorldspace;
    };
    Asura_Animation_MarkerPointData();
    void Clear();
    void UpdateMarkerPoint(const Asura_Animation *pxAnim, unsigned int uMarkerHash);
    bool GetMarkerLocation(unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputMatrix, const Asura_Animation *pxAnim, bool bWorldSpace) const;
    typedef Asura_Collection_HashTable<unsigned int,Asura_Animation_MarkerPointData::MarkerPointData,Asura_Default_Hash<unsigned int> > MarkerPointDataStore;
protected:
    bool Get(const Asura_Animation *pxAnim, unsigned int uMarkerHash, Asura_Animation_MarkerPointData::MarkerPointData &xData) const;
    /* 0x0000 */ mutable Asura_Collection_HashTable<unsigned int,Asura_Animation_MarkerPointData::MarkerPointData,Asura_Default_Hash<unsigned int> > m_xData;
};
