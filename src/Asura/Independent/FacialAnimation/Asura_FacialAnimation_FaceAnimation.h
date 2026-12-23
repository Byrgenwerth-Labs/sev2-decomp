#pragma once
#include "FacialAnimation/Asura_FacialAnimation_MuscleGroupAnimation.h"
class Asura_Chunk_Stream;
class Asura_FacialAnimation_EyeParamAnimation;
class Asura_FacialAnimation_MuscleGroupAnimation;

// pdbx: 0x11040, 20 bytes
class Asura_FacialAnimation_FaceAnimation {
public:
    Asura_FacialAnimation_FaceAnimation();
    Asura_FacialAnimation_FaceAnimation(const unsigned int uHash, Asura_Chunk_Stream &xStream);
private:
    Asura_FacialAnimation_FaceAnimation(const Asura_FacialAnimation_FaceAnimation &);
public:
    ~Asura_FacialAnimation_FaceAnimation();
    bool Update(const float fTime, float *pfWeights, float *pfBalances, float *pfEyeValues) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetFaceTypeHash() const;
    // match: 0x013D7EA0
    float GetDuration() const { return m_fDuration; }
protected:
    Asura_FacialAnimation_MuscleGroupAnimation *CreateMuscleGroupAnimations(const unsigned int uNumMuscleGroups);
private:
    /* 0x0000 */ unsigned int m_uFaceTypeHash;
    /* 0x0004 */ float m_fDuration;
    /* 0x0008 */ unsigned int m_uNumMuscleGroups;
    /* 0x000C */ Asura_FacialAnimation_MuscleGroupAnimation *m_pxMuscleGroupAnimations;
    /* 0x0010 */ Asura_FacialAnimation_EyeParamAnimation *m_pxEyeParamAnimations;
    static const unsigned int s_uChunkVersion;
    Asura_FacialAnimation_FaceAnimation &operator=(const Asura_FacialAnimation_FaceAnimation &);
};
