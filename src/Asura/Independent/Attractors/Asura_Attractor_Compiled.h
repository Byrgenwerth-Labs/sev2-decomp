#pragma once

#include "Attractors/Asura_Attractor_Data.h"
#include "Attractors/Asura_Attractor_Node_Data.h"

// vtable: 0x0192628C
class Asura_Attractor_Compiled : public Asura_Attractor_Data {
public:

    bool Contains(const Asura_Vector_3 &, float, float) const;
    void GetRelativePosition(const Asura_Vector_3 &, float, float *, Asura_Vector_3 *, float *, Asura_Vector_3 *, bool) const;
    float GetAxisLength() const;
    void GetAxisDirection(Asura_Vector_3 &) const;
    bool LOSTest(const Asura_Vector_3 &, const Asura_Vector_3 &, float) const;
    bool CouldIntersect(const Asura_Bounding_Box &) const;
    void SetNormal(const Asura_Vector_3 &);
    virtual void GetNormal(Asura_Vector_3 &xNormal) const;

private:
    friend class Asura_Chunk_Attractors;
    Asura_Attractor_Node_Data m_axNodes[2];
    Asura_Vector_3 m_xNormal;












public:
    // match: 0x00C15950
    Asura_Attractor_Node_Data *GetNode(const int iIndex) { ASURA_ASSERT(( iIndex >= 0 ) && ( iIndex < 2 ), "GetNode index out of range 0-1"); return &m_axNodes[iIndex]; }

    // match: 0x013B56C0
    void SetLinks(unsigned int uNumLinks, unsigned int *puLinks)
    {
        m_uNumLinks = uNumLinks;
        m_puLinks = puLinks;
    }
    // match: 0x017B59E0
    // stop: consecutive one-line functions using __LINE__ (line 37 and line 38; annotation occupies line 38)
    const Asura_Attractor_Node_Data *GetNode(const int iIndex) const { ASURA_ASSERT(( iIndex >= 0 ) && ( iIndex < 2 ), "GetNode index out of range 0-1"); return &m_axNodes[iIndex]; }
};




























// match: 0x00C160C0
inline void Asura_Attractor_Compiled::GetNormal(Asura_Vector_3 &xNormal) const { xNormal = m_xNormal; }
