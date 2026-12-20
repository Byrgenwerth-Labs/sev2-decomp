#pragma once

#include "Animation/CompoundAnimation/Asura_CompoundAnimation.h"
#include "Collections/Asura_Collection_Vector.h"

class Asura_Chunk_Stream;

class Asura_CompoundAnimation_BlendTemplate_SweptAnim {
public:
    Asura_CompoundAnimation_BlendTemplate_SweptAnim();
    Asura_CompoundAnimation_BlendTemplate_SweptAnim(const Asura_CompoundAnimation_BlendTemplate_SweptAnim &);
    Asura_CompoundAnimation_BlendTemplate_SweptAnim &operator=(const Asura_CompoundAnimation_BlendTemplate_SweptAnim &);
    bool ReadFromChunkStream(Asura_Chunk_Stream &);
    bool WriteToChunkStream(Asura_Chunk_Stream &) const;

    // match: 0x00BED830
    float GetAngle() const { return m_xAngle; }

    // match: 0x00BED870
    unsigned int GetAnimHash() const { return m_uAnimHash; }

private:
    float m_xAngle;
    unsigned int m_uAnimHash;
    static const unsigned int s_uChunkVersion;
};

class Asura_CompoundAnimation_BlendTemplate_Region {
public:
    typedef Asura_Collection_Vector<Asura_CompoundAnimation_BlendTemplate_SweptAnim> SweptAnimCollection;

    Asura_CompoundAnimation_BlendTemplate_Region();
    Asura_CompoundAnimation_BlendTemplate_Region(const float, const float);
    Asura_CompoundAnimation_BlendTemplate_Region(const Asura_CompoundAnimation_BlendTemplate_Region &);
    Asura_CompoundAnimation_BlendTemplate_Region &operator=(const Asura_CompoundAnimation_BlendTemplate_Region &);
    unsigned int FindAnimationHash(const unsigned int) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &);
    bool WriteToChunkStream(Asura_Chunk_Stream &) const;
    float GetTweenAngleAnticlockwise() const;
    float GetTweenAngleClockwise() const;
    Asura_Collection_Vector<Asura_CompoundAnimation_BlendTemplate_SweptAnim> &GetSweptAnimCollection();

    // match: 0x00BED8B0
    const Asura_Collection_Vector<Asura_CompoundAnimation_BlendTemplate_SweptAnim> &GetSweptAnimCollection() const { return m_xSweptAnims; }

private:
    float m_fTweenAngleAnticlockwise;
    float m_fTweenAngleClockwise;
    Asura_Collection_Vector<Asura_CompoundAnimation_BlendTemplate_SweptAnim> m_xSweptAnims;
    static const unsigned int s_uChunkVersion;
};

// vtable: 0x01923E10
class Asura_CompoundAnimation_BlendTemplate : public Asura_CompoundAnimation {
public:
    typedef Asura_Collection_Vector<Asura_CompoundAnimation_BlendTemplate_Region> RegionCollection;
    typedef Asura_CompoundAnimation PARENT;

    // match: 0x00BED520
    static unsigned int GetStaticClassHash() { return 0x44f3e7f8u; }

    // match: 0x00BED4D0
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }

    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &) const;

    Asura_CompoundAnimation_BlendTemplate();
    Asura_CompoundAnimation_BlendTemplate(const Asura_CompoundAnimation_BlendTemplate &);
    Asura_CompoundAnimation_BlendTemplate &operator=(const Asura_CompoundAnimation_BlendTemplate &);
    unsigned int FindAnimationHash(const float) const;
    virtual unsigned int FindDefaultAnimationHash() const;
    virtual bool PlayAnimation(Asura_AnimationController_Group &) const;
    bool IsEmpty() const;
    float GetDirectionBlendTweenTime() const;
    Asura_Collection_Vector<Asura_CompoundAnimation_BlendTemplate_Region> &GetRegionCollection();
    const Asura_Collection_Vector<Asura_CompoundAnimation_BlendTemplate_Region> &GetRegionCollection() const;

private:
    Asura_Collection_Vector<Asura_CompoundAnimation_BlendTemplate_Region> m_xRegions;
    float m_fDirectionBlendTweenTime;
    static const unsigned int s_uChunkVersion;
};

// match: 0x00BEF6A0
// stop: incomplete: needs inline Asura_CollectionHelper_Serialisation.h to instantiate
inline Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_CompoundAnimation_BlendTemplate_SweptAnim &xSweptAnim)
{
    xSweptAnim.WriteToChunkStream(xStream);
    return xStream;
}

// match: 0x00BEF5E0
// stop: incomplete: needs inline Asura_CollectionHelper_Serialisation.h to instantiate
inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_CompoundAnimation_BlendTemplate_SweptAnim &xSweptAnim)
{
    xSweptAnim.ReadFromChunkStream(xStream);
    return xStream;
}

// match: 0x00BEF860
// stop: incomplete: needs inline Asura_CollectionHelper_Serialisation.h to instantiate
inline Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_CompoundAnimation_BlendTemplate_Region &xRegion)
{
    xRegion.WriteToChunkStream(xStream);
    return xStream;
}

// match: 0x00BEF7A0
// stop: incomplete: needs inline Asura_CollectionHelper_Serialisation.h to instantiate
inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_CompoundAnimation_BlendTemplate_Region &xRegion)
{
    xRegion.ReadFromChunkStream(xStream);
    return xStream;
}
