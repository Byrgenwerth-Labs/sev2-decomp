#pragma once

class Asura_Animation;

// vtable: 0x0191DD70
class Asura_Animation_BoneDataModifier {
public:
    struct CompareUpdateTimersPriority;
    struct CompareUpdateBoneDataPriority;
    struct CompareUpdateTimersPriority {
        int operator()(const Asura_Animation_BoneDataModifier &, const Asura_Animation_BoneDataModifier &);
    };
    struct CompareUpdateBoneDataPriority {
        int operator()(const Asura_Animation_BoneDataModifier &, const Asura_Animation_BoneDataModifier &);
    };
    Asura_Animation_BoneDataModifier(Asura_Animation *pxAnimation, unsigned int uUpdateTimersPriority, unsigned int uUpdateBoneDataPriority);
    virtual ~Asura_Animation_BoneDataModifier(); // vtable +0x00
    virtual void UpdateTimers(const float fTime); // vtable +0x04
    virtual void UpdateBoneData(const int iFirstBone, const int iLastBone); // vtable +0x08
    virtual void OnAnimationDestruction(); // vtable +0x0C
protected:
    /* 0x0004 */ Asura_Animation *m_pxAnimation;
private:
    /* 0x0008 */ unsigned int m_uUpdateTimersPriority;
    /* 0x000C */ unsigned int m_uUpdateBoneDataPriority;
};













// match: 0x00B802D0
inline void Asura_Animation_BoneDataModifier::UpdateTimers(const float fTime) {}

// match: 0x00B80310
inline void Asura_Animation_BoneDataModifier::UpdateBoneData(const int iFirstBone, const int iLastBone) {}
