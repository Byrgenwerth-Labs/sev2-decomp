#pragma once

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
    Asura_Metatag_Query_Element() {}

    void SetTagHash(unsigned int uTagHash) { m_uTagHash = uTagHash; }
    void SetFallBackMode(FallBackMode eFallBackMode) { m_eFallBackMode = eFallBackMode; }

    // match: 0x00D16180
    unsigned int GetTagHash() const { return m_uTagHash; }
    // match: 0x00D161C0
    FallBackMode GetFallBackMode() const { return m_eFallBackMode; }
    unsigned int GetHashID() const;

    bool operator<(const Asura_Metatag_Query_Element &) const;
    bool operator==(const Asura_Metatag_Query_Element &) const;
    bool operator!=(const Asura_Metatag_Query_Element &) const;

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

    Asura_MetaTag_Query(const unsigned int);
    Asura_MetaTag_Query();
    bool Reserve(const unsigned int);
    void Clear();
    bool PopBack();
    bool PopFront();
    bool PushFront(const Asura_Metatag_Query_Element &);
    bool EraseIndex(const unsigned int);
    bool Insert(const Asura_Metatag_Query_Element &);
    const Asura_Metatag_Query_Element &operator[](const unsigned int) const;
    Asura_Metatag_Query_Element &operator[](const unsigned int);
    bool ReadFromChunkStream(Asura_Chunk_Stream &);
    bool WriteToChunkStream(Asura_Chunk_Stream &) const;
    unsigned int GetHashID() const;
    bool IsIndexValid(const unsigned int) const;
    unsigned int GetSize() const;
    unsigned int GetCapacity() const;
    bool IsEmpty() const;
    bool Contains(const unsigned int) const;
    const Asura_Metatag_Query_Element *GetPointerToBegin() const;
    Asura_Metatag_Query_Element *GetPointerToBegin();
    const Asura_Metatag_Query_Element *GetPointerToEnd() const;
    Asura_Metatag_Query_Element *GetPointerToEnd();
    ConstIterator GetBegin() const;
    Iterator GetBegin();
    ConstIterator GetEnd() const;
    Iterator GetEnd();
    void WriteTagsToString(Asura_StringBuffer<256> &, const Asura_MetaTag_Library *) const;

private:
    unsigned int m_uNumElements;
    Asura_Metatag_Query_Element m_axElements[ASURA_METATAG_QUERY_MAX_SIZE];
    static const unsigned int s_uChunkVersion = 1;
};
