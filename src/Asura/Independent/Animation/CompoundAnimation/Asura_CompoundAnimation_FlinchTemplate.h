#pragma once

#include "Animation/CompoundAnimation/Asura_CompoundAnimation.h"
#include "Collections/Asura_Collection_Vector.h"

class Asura_AnimationController_Group;
class Asura_Chunk_Stream;

// pdbx: 0x22727, 24 bytes
class Asura_CompoundAnimation_FlinchTemplate_SweptAnim {
public:
    typedef Asura_Collection_Vector<unsigned int> HierarchyAnimCollection;
    // match: 0x00BF3EB0
    Asura_CompoundAnimation_FlinchTemplate_SweptAnim()
        : m_fStartAngle(0.0f)
        , m_fEndAngle(0.0f)
    {
    }
    Asura_CompoundAnimation_FlinchTemplate_SweptAnim(const float, const float);
    Asura_CompoundAnimation_FlinchTemplate_SweptAnim(const Asura_CompoundAnimation_FlinchTemplate_SweptAnim &xOther);
    unsigned int FindAnimationHash(const float fAngle) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_Collection_Vector<unsigned int> &GetHierarchyAnimCollection();
    const Asura_Collection_Vector<unsigned int> &GetHierarchyAnimCollection() const;
private:
    /* 0x0000 */ float m_fStartAngle;
    /* 0x0004 */ float m_fEndAngle;
    /* 0x0008 */ Asura_Collection_Vector<unsigned int> m_xHierarchyAnims;
    static const unsigned int s_uChunkVersion;
    Asura_CompoundAnimation_FlinchTemplate_SweptAnim &operator=(const Asura_CompoundAnimation_FlinchTemplate_SweptAnim &);
};

// match: 0x00BF4160
inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_CompoundAnimation_FlinchTemplate_SweptAnim &xSweptAnim)
{
    xSweptAnim.ReadFromChunkStream(xStream);
    return xStream;
}

// match: 0x00BF4220
inline Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_CompoundAnimation_FlinchTemplate_SweptAnim &xSweptAnim)
{
    xSweptAnim.WriteToChunkStream(xStream);
    return xStream;
}

// vtable: 0x01923F80
class Asura_CompoundAnimation_FlinchTemplate : public Asura_CompoundAnimation {
public:
    // match: 0x00BF2E80
    static unsigned int GetStaticClassHash() { return 0xCC998397u; }
    // match: 0x00BF2E30
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    typedef Asura_Collection_Vector<Asura_CompoundAnimation_FlinchTemplate_SweptAnim> SweptAnimCollection;
    // match: 0x00BF56A0
    Asura_CompoundAnimation_FlinchTemplate() {}
    Asura_CompoundAnimation_FlinchTemplate(const Asura_CompoundAnimation_FlinchTemplate &xOther);
    unsigned int FindAnimationHash(const float fAngle) const;
    // match: 0x00BF2EC0
    virtual unsigned int FindDefaultAnimationHash() const { return FindAnimationHash(0.0f); }
    virtual bool PlayAnimation(Asura_AnimationController_Group &xGroup) const;
    Asura_Collection_Vector<Asura_CompoundAnimation_FlinchTemplate_SweptAnim> &GetSweptAnimCollection();
    const Asura_Collection_Vector<Asura_CompoundAnimation_FlinchTemplate_SweptAnim> &GetSweptAnimCollection() const;
    typedef Asura_CompoundAnimation PARENT;
private:
    /* 0x0018 */ Asura_Collection_Vector<Asura_CompoundAnimation_FlinchTemplate_SweptAnim> m_xSweptAnims;
    static const unsigned int s_uChunkVersion;
    Asura_CompoundAnimation_FlinchTemplate &operator=(const Asura_CompoundAnimation_FlinchTemplate &);
};
