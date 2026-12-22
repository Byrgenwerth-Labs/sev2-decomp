#pragma once

#include "Animation/IK/Asura_Animation_IK_Chain.h"

// vtable: 0x01922E84
class Asura_Animation_IK_Chain_MarkerPoint : public Asura_Animation_IK_Chain {
public:
    Asura_Animation_IK_Chain_MarkerPoint(const int *piBoneArray, const int *piTwistBoneArray, const unsigned int uMarkerPointHash, Asura_Animation *pxAnim, bool bUseOri = false);
    Asura_Animation_IK_Chain_MarkerPoint(const unsigned int uNumLinks, const unsigned int uMarkerPointHash, Asura_Animation *pxAnim, bool bUseOri = false);
    virtual ~Asura_Animation_IK_Chain_MarkerPoint();
    void SetMarkerPointHash(const unsigned int uHash);
    // match: 0x0175B330
    void SetAnim(Asura_Animation *pxAnim) { m_pxAnim = pxAnim; }
    void SetUseOri(bool bUseOri);
    void SetMatrixOffset(const Asura_Matrix_3x3 &mOffset);
    // match: 0x0175AE40
    void SetAttachmentID(int iAttachID) { m_iAttachmentID = iAttachID; }
    static void AddConsoleVars();
protected:
    virtual bool CalculateTarget();

    unsigned int m_uMarkerPointHash;
    Asura_Animation *m_pxAnim;
    bool m_bUseOri;
    int m_iAttachmentID;
    bool m_bAddOriOffset;
    Asura_Matrix_3x3 m_xOriOffset;

    typedef Asura_Animation_IK_Chain PARENT;
};
