#pragma once

#include "Core/Asura_ClassFactory.h"
#include "Collections/Asura_Collection_Vector.h"

class Asura_Chunk_Stream;
class Asura_AnimationController_Group;

class Asura_CompoundAnimation {
public:
    typedef Asura_AbstractClassFactory<Asura_CompoundAnimation> ClassFactory;

    virtual unsigned int GetClassHash() const = 0;
    virtual Asura_CompoundAnimation *Duplicate() const;
    static Asura_AbstractClassFactory<Asura_CompoundAnimation> &GetClassFactory();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual ~Asura_CompoundAnimation();
    virtual unsigned int FindDefaultAnimationHash() const = 0;
    virtual bool PlayAnimation(Asura_AnimationController_Group &) const = 0;

    void SetHashID(unsigned int);
    unsigned int GetHashID() const;
    const Asura_Collection_Vector<unsigned int> &GetMetaTagReferenceList() const;
    Asura_Collection_Vector<unsigned int> &GetMetaTagReferenceList();

protected:
    Asura_CompoundAnimation(const Asura_CompoundAnimation &);
    // match: 0x00BED460
    Asura_CompoundAnimation() : m_uHashID(0) {}

private:
    Asura_Collection_Vector<unsigned int> m_xMetaTagList;
    unsigned int m_uHashID;
    static const unsigned int s_uChunkVersion;
    Asura_CompoundAnimation &operator=(const Asura_CompoundAnimation &);
};
