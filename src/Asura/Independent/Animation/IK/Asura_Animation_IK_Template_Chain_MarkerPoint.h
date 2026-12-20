#pragma once

#include "Animation/IK/Asura_Animation_IK_Template_Chain.h"

// vtable: 0x0192376C
class Asura_Animation_IK_Template_Chain_MarkerPoint : public Asura_Animation_IK_Template_Chain {
    typedef Asura_Animation_IK_Template_Chain PARENT;

public:
    Asura_Animation_IK_Template_Chain_MarkerPoint();

    virtual Asura_Animation_IK_Chain *CreateChainFromTemplate(Asura_Animation *pxAnim) const;
    void SetMarkerPoint(const char *szName);

    // match: 0x00BDED80
    // Asura_Animation_IK_Template_Chain_MarkerPoint::GetType
    virtual Asura_IKChain_Type GetType() const { return ASURA_IKCHAIN_MARKERPOINT; }

    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);

private:
    unsigned int m_uMarkerPointHash;
    union {
        unsigned int m_uMarkerPointFlags;
        struct {
            unsigned int m_bUseOri : 1;
        };
    };
};
