#pragma once

#include "Attractors/Asura_Attractor_Compiled.h"

// vtable: 0x019B9528
class Asura_Attractor_EntityRelative : public Asura_Attractor_Compiled {
public:
    Asura_Attractor_EntityRelative();
    bool UpdatePosition();
    virtual void GetNormal(Asura_Vector_3 &) const;

private:
    friend class Asura_Chunk_Attractors;
    unsigned int m_uParentGuid;
    Asura_Vector_3 m_axRelativePosition[2];
    unsigned int m_uFrameStamp;
    bool m_bPositionValid;
};
