#pragma once

class Asura_Animation;
class Asura_Animation_IK_Chain;
class Asura_Chunk_Stream;

enum Asura_IKChain_Type {
    ASURA_IKCHAIN_LOS = 0,
    ASURA_IKCHAIN_MARKERPOINT = 1,
    ASURA_IKCHAIN_TAIL = 2,
    ASURA_IKCHAIN_NUMTYPES = 3
};
// vtable: 0x019235D4
class Asura_Animation_IK_Template_Chain {
public:
    Asura_Animation_IK_Template_Chain();
    virtual ~Asura_Animation_IK_Template_Chain();

    virtual Asura_Animation_IK_Chain *CreateChainFromTemplate(Asura_Animation *pxAnim) const = 0;

    // match: 0x00BDE790
    // Asura_Animation_IK_Template_Chain::GetBoneArray
    const int *GetBoneArray() const { return m_piBoneArray; }

    // match: 0x00BDE7D0
    // Asura_Animation_IK_Template_Chain::GetTwistBoneArray
    const int *GetTwistBoneArray() const { return m_piTwistBoneArray; }

    virtual Asura_IKChain_Type GetType() const = 0;

    // match: 0x00BDD3C0
    // Asura_Animation_IK_Template_Chain::GetHashID
    unsigned int GetHashID() const { return m_uHashID; }

    // match: 0x00BDE360
    // Asura_Animation_IK_Template_Chain::GetNumBones
    unsigned int GetNumBones() const { return m_uBoneArraySize - 1; }

    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);

protected:
    virtual void SetupChain(Asura_Animation_IK_Chain *pxChain) const;

    union {
        unsigned int m_uFlags;
        struct {
            unsigned int m_bRootBoneMover : 1;
            unsigned int m_bUsePosSmoothing : 1;
            unsigned int m_bUseOriSmoothing : 1;
            unsigned int m_bHasTwistBones : 1;
        };
    };

private:
    unsigned int m_uBoneArraySize;
    int *m_piBoneArray;
    int *m_piTwistBoneArray;
    float m_fPosSmoothingSpeed;
    float m_fOriSmoothingSpeed;
    float m_fDistanceFadeStart;
    float m_fDistanceFadeEnd;
    float m_fDistanceFadeBaseFOVDeg;
    float m_fExtendLimit;
    float m_fMoveLimit;
    unsigned int m_uHashID;
};
