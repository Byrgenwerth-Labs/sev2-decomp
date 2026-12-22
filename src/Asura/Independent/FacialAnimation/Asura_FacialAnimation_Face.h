#pragma once
#include "FacialAnimation/Asura_FacialAnimation_MuscleGroup.h"
#include "Collections/Deprecated/Asura_List.h"
class Asura_Animation;
class Asura_AnimationController_Group;
class Asura_Chunk_Stream;
class Asura_FacialAnimation_MuscleGroup;
// guess: Asura_FacialAnimation_Face_EyeBone: read by 2 modules; narrowest common header (14 readers)
// pdbx: 0x11012, 24 bytes
struct Asura_FacialAnimation_Face_EyeBone {
    /* 0x0000 */ int m_iBoneIndex;
    /* 0x0004 */ float m_fRotSquint;
    /* 0x0008 */ float m_fRotClose;
    /* 0x000C */ float m_fAngMin;
    /* 0x0010 */ float m_fAngMax;
    union {
        /* 0x0014 */ unsigned int m_uFlags;
        struct {
            /* 0x0014:0 */ unsigned int m_bEye : 1;
            /* 0x0014:1 */ unsigned int m_bRight : 1;
        };
    };
};

// guess: Asura_FacialAnimation_Face_EyeValues: out-of-line functions in Asura_FacialAnimation_Face.cpp (1)
// pdbx: 0x11016, 32 bytes
struct Asura_FacialAnimation_Face_EyeValues {
    void SetDefaults();
    /* 0x0000 */ float m_fInLimit;
    /* 0x0004 */ float m_fOutLimit;
    /* 0x0008 */ float m_fUpLimit;
    /* 0x000C */ float m_fDownLimit;
    /* 0x0010 */ float m_fUpSideLimit;
    /* 0x0014 */ float m_fDownSideLimit;
    /* 0x0018 */ float m_fLeftRightScale;
    /* 0x001C */ float m_fUpDownScale;
};

// pdbx: 0x11010, 48 bytes
class Asura_FacialAnimation_Face {
public:
    Asura_FacialAnimation_Face();
    Asura_FacialAnimation_Face(const unsigned int uHash, Asura_Chunk_Stream &xStream);
private:
    Asura_FacialAnimation_Face(const Asura_FacialAnimation_Face &);
public:
    ~Asura_FacialAnimation_Face();
    Asura_AnimationController_Group *CreateAnimationGroup(const char *szGroupName, const unsigned int uGroupPriority, const unsigned int uParentGroupHash, Asura_Animation &xAnimation) const;
    unsigned int UpdateAnimation(const float *pfMuscleGroupWeights, const float *pfMuscleGroupBalances, Asura_Animation &xAnimation, Asura_AnimationController_Group &xGroup) const;
    unsigned int CalculateTotalNumMuscleGroupAnimations() const;
    Asura_FacialAnimation_MuscleGroup *CreateMuscleGroups(const unsigned int uNumMuscleGroups);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetNumMuscleGroups() const;
    const Asura_FacialAnimation_MuscleGroup *GetMuscleGroup(unsigned int) const;
    // match: 0x013DAEC0
    float GetEyeInLimit() { return m_xEyeValues.m_fInLimit; }
    // match: 0x013DAF00
    float GetEyeOutLimit() { return m_xEyeValues.m_fOutLimit; }
    // match: 0x013DAF40
    float GetEyeUpLimit() { return m_xEyeValues.m_fUpLimit; }
    // match: 0x013DAF80
    float GetEyeDownLimit() { return m_xEyeValues.m_fDownLimit; }
    // match: 0x013DAFC0
    float GetEyeUpSideLimit() { return m_xEyeValues.m_fUpSideLimit; }
    // match: 0x013DB000
    float GetEyeDownSideLimit() { return m_xEyeValues.m_fDownSideLimit; }
    // match: 0x013DB040
    float GetEyeLeftRightScale() { return m_xEyeValues.m_fLeftRightScale; }
    // match: 0x013DB080
    float GetEyeUpDownScale() { return m_xEyeValues.m_fUpDownScale; }
    // match: 0x013D6D00
    unsigned int GetNumEyeBones() const { return m_uNumEyeBones; }
    const Asura_FacialAnimation_Face_EyeBone *GetEyeBone(unsigned int uIndex) const;
private:
    /* 0x0000 */ unsigned int m_uNumMuscleGroups;
    /* 0x0004 */ Asura_FacialAnimation_MuscleGroup *m_pxMuscleGroups;
    /* 0x0008 */ unsigned int m_uNumEyeBones;
    /* 0x000C */ Asura_FacialAnimation_Face_EyeBone *m_pxEyeBones;
    /* 0x0010 */ Asura_FacialAnimation_Face_EyeValues m_xEyeValues;
    static const unsigned int s_uChunkVersion;
    Asura_FacialAnimation_Face &operator=(const Asura_FacialAnimation_Face &);
};
