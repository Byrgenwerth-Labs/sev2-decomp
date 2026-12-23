#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Core/Asura_StringBuffer.h"
class Asura_Chunk_Stream;
class Asura_MetaTag_Library;

#define ASURA_METATAG_QUERY_MAX_SIZE 16

class Asura_Metatag_Query_Element {
public:
    enum FallBackMode {
        DONT_FALL_BACK = 0,
        FALL_BACK_TO_ROOT_PARENT_THEN_NO_TAG = 1,
        FALL_BACK_TO_ROOT_PARENT = 2,
        FALL_BACK_TO_NO_TAG = 3,
        NUM_FALL_BACK_MODES = 4
    };

    // match: 0x00D16000
    Asura_Metatag_Query_Element(unsigned int uTagHash, FallBackMode eFallBackMode)
        : m_uTagHash(uTagHash), m_eFallBackMode(eFallBackMode)
    {
    }
    // match: 0x00C17C70
    Asura_Metatag_Query_Element()
        : m_uTagHash(0u), m_eFallBackMode(NUM_FALL_BACK_MODES)
    {
    }

    void SetTagHash(unsigned int uTagHash) { m_uTagHash = uTagHash; }
    void SetFallBackMode(FallBackMode eFallBackMode) { m_eFallBackMode = eFallBackMode; }

    // match: 0x00D16180
    unsigned int GetTagHash() const { return m_uTagHash; }
    // match: 0x00D161C0
    FallBackMode GetFallBackMode() const { return m_eFallBackMode; }
    // match: 0x00C19500
    unsigned int GetHashID() const
    {
        char cFallBackHash = static_cast<char>(m_eFallBackMode);
        return Asura_ConcatenateHashID_Binary(m_uTagHash, &cFallBackHash, sizeof(cFallBackHash));
    }

    bool operator<(const Asura_Metatag_Query_Element &) const;
    bool operator==(const Asura_Metatag_Query_Element &xOther) const { return !operator!=(xOther); } // match: 0x016F0020
    // match: 0x00C18570
    bool operator!=(const Asura_Metatag_Query_Element &xOther) const
    {
        return (m_uTagHash != xOther.m_uTagHash || m_eFallBackMode != xOther.m_eFallBackMode);
    }

private:
    unsigned int m_uTagHash;
    FallBackMode m_eFallBackMode;
};

class Asura_MetaTag_Query {
public:
    typedef unsigned int HashType;
    typedef Asura_Metatag_Query_Element DataType;
    typedef Asura_Iterator_RandomAccess<Asura_MetaTag_Query> Iterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_MetaTag_Query> ConstIterator;
    Asura_MetaTag_Query(const Asura_Collection_Vector<unsigned int> &);
    Asura_MetaTag_Query(const unsigned int);
    // match: 0x00C17C00
    Asura_MetaTag_Query() : m_uNumElements(0u) {}
    bool Reserve(const unsigned int);
    void Clear() { m_uNumElements = 0u; } // match: 0x016F0090
    bool PopBack();
    bool PopFront();
    bool PushFront(const Asura_Metatag_Query_Element &);
    bool EraseIndex(const unsigned int);
    bool Insert(const Asura_Metatag_Query_Element &);
    // match: 0x00C186B0
    const Asura_Metatag_Query_Element &operator[](const unsigned int uIndex) const { return m_axElements[uIndex]; }
    Asura_Metatag_Query_Element &operator[](const unsigned int);
    bool ReadFromChunkStream(Asura_Chunk_Stream &);
    bool WriteToChunkStream(Asura_Chunk_Stream &) const;
    unsigned int GetHashID() const;
    bool IsIndexValid(const unsigned int) const;
    // match: 0x00C18220
    unsigned int GetSize() const { return m_uNumElements; }
    // match: 0x00C18AF0
    unsigned int GetCapacity() const { return ASURA_METATAG_QUERY_MAX_SIZE; }
    // match: 0x00C195B0
    bool IsEmpty() const { return m_uNumElements == 0u; }
    bool Contains(const unsigned int) const;
    // match: 0x00C182D0
    const Asura_Metatag_Query_Element *GetPointerToBegin() const { return m_axElements; }
    Asura_Metatag_Query_Element *GetPointerToBegin() { return m_axElements; } // match: 0x016F0140
    // match: 0x00C18380
    const Asura_Metatag_Query_Element *GetPointerToEnd() const { return &m_axElements[m_uNumElements]; }
    Asura_Metatag_Query_Element *GetPointerToEnd();
    ConstIterator GetBegin() const;
    Iterator GetBegin() { return Asura_CollectionIterator_Factory<Iterator>::Create(*this, GetPointerToBegin()); } // match: 0x016F00D0
    ConstIterator GetEnd() const;
    Iterator GetEnd();
    void WriteTagsToString(Asura_StringBuffer<256> &, const Asura_MetaTag_Library *) const;
    class ExplicitCopyElementWithNoFallBack { public: Asura_Metatag_Query_Element operator()(const unsigned int) const; };
    class Functor_TagMatch { public: bool operator()(const Asura_Metatag_Query_Element &, const unsigned int) const; };
private:
    unsigned int m_uNumElements;
    Asura_Metatag_Query_Element m_axElements[ASURA_METATAG_QUERY_MAX_SIZE];
    static const unsigned int s_uChunkVersion = 1;
};

// match: 0x00C19390
inline unsigned int Asura_MetaTag_Query::GetHashID() const
{
    if (IsEmpty())
    {
        return 0u;
    }

    unsigned int uElementHash = GetBegin().GetData().GetHashID();
    unsigned int uHash = Asura_GetHashID_Binary(&uElementHash, sizeof(uElementHash));

    for (ConstIterator xIterator = GetBegin() + 1u; xIterator.IsIterating(); xIterator.Next())
    {
        uElementHash = xIterator.GetData().GetHashID();
        uHash = Asura_ConcatenateHashID_Binary(uHash, &uElementHash, sizeof(uElementHash));
    }

    return uHash;
}

// match: 0x00C18260
inline Asura_MetaTag_Query::ConstIterator Asura_MetaTag_Query::GetBegin() const
{
    return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this, GetPointerToBegin());
}

// match: 0x00C18310
inline Asura_MetaTag_Query::ConstIterator Asura_MetaTag_Query::GetEnd() const
{
    return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this, GetPointerToEnd());
}












































































// match: 0x017EBC60
inline Asura_MetaTag_Query::Asura_MetaTag_Query(const unsigned int uCapacity) : m_uNumElements(0u)
{
    ASURA_ASSERTF(uCapacity < ASURA_METATAG_QUERY_MAX_SIZE, "ASURA_METATAG_QUERY_MAX_SIZE not big enough for %d elements", uCapacity);
}






// match: 0x0156E1B0
inline bool Asura_MetaTag_Query::Reserve(const unsigned int uCapacity)
{
    ASURA_ASSERTF(uCapacity < ASURA_METATAG_QUERY_MAX_SIZE, "ASURA_METATAG_QUERY_MAX_SIZE not big enough for %d elements", uCapacity);
    return uCapacity < ASURA_METATAG_QUERY_MAX_SIZE;
}






















































// match: 0x0156E280
inline bool Asura_MetaTag_Query::Insert(const Asura_Metatag_Query_Element &xData)
{
    if (m_uNumElements < ASURA_METATAG_QUERY_MAX_SIZE) {

        m_axElements[m_uNumElements++] = xData;
        return true;

    } else {

        ASURA_ASSERT(false, "Meta tag query full, maybe increase value of ASURA_METATAG_QUERY_MAX_SIZE");
        return false;
    }
}
