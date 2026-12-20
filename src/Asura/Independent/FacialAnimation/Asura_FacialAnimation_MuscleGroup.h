#pragma once

class Asura_Animation;
class Asura_AnimationController_Group;
class Asura_Chunk_Stream;

// pdbx: 0x10FEE, 16 bytes
class Asura_FacialAnimation_MuscleGroup {
public:
    enum ControlType {
        CT_SINGLE = 0,
        CT_SINGLE_PAIR = 1,
        CT_BALANCE = 2,
        CT_BALANCE_PAIR = 3,
        MAX_CONTROL_TYPES = 4,
    };
    enum {
        MAX_ANIMATIONS = 2,
    };
    Asura_FacialAnimation_MuscleGroup();
    Asura_FacialAnimation_MuscleGroup(Asura_Chunk_Stream &xStream);
    Asura_FacialAnimation_MuscleGroup(const unsigned int uHash, Asura_Chunk_Stream &xStream);
private:
    Asura_FacialAnimation_MuscleGroup(const Asura_FacialAnimation_MuscleGroup &);
public:
    unsigned int UpdateAnimation(const float fWeight, const float fBalance, Asura_Animation &xAnimation, Asura_AnimationController_Group &xGroup) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void SetNumAnimations(const unsigned int);
    // match: 0x013DC070
    unsigned int GetNumAnimations() const { return m_uNumAnimations; }
    void SetAnimationHash(const unsigned int, const unsigned int);
    // match: 0x013DC0B0
    unsigned int GetAnimationHash(const unsigned int uIndex) const { return m_auAnimationHashes[uIndex]; }
    void SetControlType(const Asura_FacialAnimation_MuscleGroup::ControlType);
    Asura_FacialAnimation_MuscleGroup::ControlType GetControlType() const;
private:
    /* 0x0000 */ Asura_FacialAnimation_MuscleGroup::ControlType m_eControlType;
    /* 0x0004 */ unsigned int m_uNumAnimations;
    /* 0x0008 */ unsigned int m_auAnimationHashes[2];
    static const unsigned int s_uChunkVersion;
    Asura_FacialAnimation_MuscleGroup &operator=(const Asura_FacialAnimation_MuscleGroup &);
};
