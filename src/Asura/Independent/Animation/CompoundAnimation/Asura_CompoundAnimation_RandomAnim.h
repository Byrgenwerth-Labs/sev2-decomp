#pragma once

#include "Animation/CompoundAnimation/Asura_CompoundAnimation.h"

// vtable: 0x019241A8
class Asura_CompoundAnimation_RandomAnim : public Asura_CompoundAnimation {
public:
    typedef Asura_CompoundAnimation PARENT;
    typedef Asura_Collection_Vector<unsigned int> HierarchyAnimCollection;

    // match: 0x00BF6420
    static unsigned int GetStaticClassHash() { return 0xA68E0AFAu; }
    // match: 0x00BF63D0
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }

    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &) const;

    Asura_CompoundAnimation_RandomAnim(const Asura_CompoundAnimation_RandomAnim &);
    // match: 0x00BF6D00
    Asura_CompoundAnimation_RandomAnim() : m_fDirectionBlendTweenTime(0.0f) {}

    unsigned int FindAnimationHash(int * = NULL) const;
    // match: 0x00BF6460
    virtual unsigned int FindDefaultAnimationHash() const { return FindAnimationHash(NULL); }
    virtual bool PlayAnimation(Asura_AnimationController_Group &) const;

    const Asura_Collection_Vector<unsigned int> &GetHierarchyAnimCollection() const { return m_xHierarchyAnims; }
    Asura_Collection_Vector<unsigned int> &GetHierarchyAnimCollection() { return m_xHierarchyAnims; }

private:
    Asura_Collection_Vector<unsigned int> m_xHierarchyAnims;
    float m_fDirectionBlendTweenTime;
    static const unsigned int s_uChunkVersion;
    Asura_CompoundAnimation_RandomAnim &operator=(const Asura_CompoundAnimation_RandomAnim &);
};
