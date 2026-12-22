#pragma once

#include "Core/Asura_ClassFactory.h"
#include "Collections/Asura_Collection_Vector.h"

class Asura_Chunk_Stream;
class Asura_AnimationController_Group;
// vtable: 0x019239E0
class Asura_CompoundAnimation {
public:
    typedef Asura_AbstractClassFactory<Asura_CompoundAnimation> ClassFactory;

    virtual unsigned int GetClassHash() const = 0;
    // match: 0x00BE18F0
    virtual Asura_CompoundAnimation *Duplicate() const
    {
        Asura_CompoundAnimation *pxNewClass;
        if (GetClassFactory().Create(*this, pxNewClass, true))
        {
            return pxNewClass;
        }
        else
        {
            return NULL;
        }
    }
    // match: 0x00BE19B0
    static Asura_AbstractClassFactory<Asura_CompoundAnimation> &GetClassFactory()
    {
        static Asura_AbstractClassFactory<Asura_CompoundAnimation> xClassFactory;
        return xClassFactory;
    }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual ~Asura_CompoundAnimation();
    virtual unsigned int FindDefaultAnimationHash() const = 0;
    virtual bool PlayAnimation(Asura_AnimationController_Group &) const = 0;














public:








    // match: 0x00BF7520
    void SetHashID(unsigned int uHashID) { m_uHashID = uHashID; }
    // match: 0x00BE2610
    unsigned int GetHashID() const { return m_uHashID; }


















    // match: 0x00BF7240
    Asura_Collection_Vector<unsigned int> &GetMetaTagReferenceList() { return m_xMetaTagList; }
    // match: 0x00BE2650
    const Asura_Collection_Vector<unsigned int> &GetMetaTagReferenceList() const { return m_xMetaTagList; }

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
