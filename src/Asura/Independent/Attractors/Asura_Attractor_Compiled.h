#pragma once

#include "Attractors/Asura_Attractor_Data.h"
#include "Attractors/Asura_Attractor_Node_Data.h"

// vtable: 0x0192628C
class Asura_Attractor_Compiled : public Asura_Attractor_Data {
public:
    const Asura_Attractor_Node_Data *GetNode(const int) const;
    Asura_Attractor_Node_Data *GetNode(const int);
    void SetLinks(unsigned int, unsigned int *);
    bool Contains(const Asura_Vector_3 &, float, float) const;
    void GetRelativePosition(const Asura_Vector_3 &, float, float *, Asura_Vector_3 *, float *, Asura_Vector_3 *, bool) const;
    float GetAxisLength() const;
    void GetAxisDirection(Asura_Vector_3 &) const;
    bool LOSTest(const Asura_Vector_3 &, const Asura_Vector_3 &, float) const;
    bool CouldIntersect(const Asura_Bounding_Box &) const;
    void SetNormal(const Asura_Vector_3 &);
    virtual void GetNormal(Asura_Vector_3 &) const;

private:
    Asura_Attractor_Node_Data m_axNodes[2];
    Asura_Vector_3 m_xNormal;
};
