#pragma once

#include "Animation/CompoundAnimation/Asura_CompoundAnimation.h"

// vtable: 0x01923FD4
class Asura_CompoundAnimation_HierarchyAnim : public Asura_CompoundAnimation {
public:
    typedef Asura_CompoundAnimation PARENT;

    // match: 0x00BF5A50
    static unsigned int GetStaticClassHash() { return 0x97AC8DF3u; }
    // match: 0x00BF5A00
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }

    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &) const;

    Asura_CompoundAnimation_HierarchyAnim(const Asura_CompoundAnimation_HierarchyAnim &);
    // match: 0x00BF7280
    Asura_CompoundAnimation_HierarchyAnim(const unsigned int uAnimHash) : m_uAnimHash(uAnimHash) {}
    // match: 0x00BF60E0
    Asura_CompoundAnimation_HierarchyAnim() : m_uAnimHash(0), m_fDirectionBlendTweenTime(0.0f) {}

    unsigned int FindAnimationHash() const;
    // match: 0x00BF5A90
    virtual unsigned int FindDefaultAnimationHash() const { return m_uAnimHash; }
    virtual bool PlayAnimation(Asura_AnimationController_Group &) const;

private:
    unsigned int m_uAnimHash;
    float m_fDirectionBlendTweenTime;
    static const unsigned int s_uChunkVersion;
    Asura_CompoundAnimation_HierarchyAnim &operator=(const Asura_CompoundAnimation_HierarchyAnim &);
};
