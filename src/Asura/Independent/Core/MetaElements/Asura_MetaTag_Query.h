#pragma once

class Asura_Chunk_Stream;
template <typename T> class Asura_Collection_Vector;
template <typename T> class Asura_ConstIterator_RandomAccess;
template <typename T> class Asura_Iterator_RandomAccess;
class Asura_MetaTag_Library;
template <int N> class Asura_StringBuffer;

// pdbx: 0x24596, 8 bytes
class Asura_Metatag_Query_Element {
public:
    enum FallBackMode {
        DONT_FALL_BACK = 0,
        FALL_BACK_TO_ROOT_PARENT_THEN_NO_TAG = 1,
        FALL_BACK_TO_ROOT_PARENT = 2,
        FALL_BACK_TO_NO_TAG = 3,
        NUM_FALL_BACK_MODES = 4,
    };
    Asura_Metatag_Query_Element();
    Asura_Metatag_Query_Element(unsigned int uHash, Asura_Metatag_Query_Element::FallBackMode eFallBack);
    void SetTagHash(unsigned int);
    void SetFallBackMode(Asura_Metatag_Query_Element::FallBackMode);
    unsigned int GetTagHash() const;
    Asura_Metatag_Query_Element::FallBackMode GetFallBackMode() const;
    unsigned int GetHashID() const;
    bool operator<(const Asura_Metatag_Query_Element &) const;
    bool operator==(const Asura_Metatag_Query_Element &xOther) const;
    bool operator!=(const Asura_Metatag_Query_Element &xOther) const;
private:
    /* 0x0000 */ unsigned int m_uTagHash;
    /* 0x0004 */ Asura_Metatag_Query_Element::FallBackMode m_eFallBackMode;
};

// pdbx: 0x245A2, 132 bytes
class Asura_MetaTag_Query {
public:
    class ExplicitCopyElementWithNoFallBack;
    class Functor_TagMatch;
    class ExplicitCopyElementWithNoFallBack {
    public:
        Asura_Metatag_Query_Element operator()(const unsigned int) const;
    };
    class Functor_TagMatch {
    public:
        bool operator()(const Asura_Metatag_Query_Element &, const unsigned int) const;
    };
    typedef unsigned int HashType;
    typedef Asura_Metatag_Query_Element DataType;
    typedef Asura_Iterator_RandomAccess<Asura_MetaTag_Query> Iterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_MetaTag_Query> ConstIterator;
    Asura_MetaTag_Query();
    Asura_MetaTag_Query(const unsigned int uCapacity);
    Asura_MetaTag_Query(const Asura_Collection_Vector<unsigned int> &);
    bool Reserve(const unsigned int uCapacity);
    void Clear();
    bool PopBack();
    bool PopFront();
    bool PushFront(const Asura_Metatag_Query_Element &);
    bool EraseIndex(const unsigned int);
    bool Insert(const Asura_Metatag_Query_Element &xData);
    Asura_Metatag_Query_Element &operator[](const unsigned int);
    const Asura_Metatag_Query_Element &operator[](const unsigned int uIndex) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetHashID() const;
    bool IsIndexValid(const unsigned int) const;
    unsigned int GetSize() const;
    unsigned int GetCapacity() const;
    bool IsEmpty() const;
    bool Contains(const unsigned int) const;
    Asura_Metatag_Query_Element *GetPointerToBegin();
    const Asura_Metatag_Query_Element *GetPointerToBegin() const;
    Asura_Metatag_Query_Element *GetPointerToEnd();
    const Asura_Metatag_Query_Element *GetPointerToEnd() const;
    Asura_Iterator_RandomAccess<Asura_MetaTag_Query> GetBegin();
    Asura_ConstIterator_RandomAccess<Asura_MetaTag_Query> GetBegin() const;
    Asura_Iterator_RandomAccess<Asura_MetaTag_Query> GetEnd();
    Asura_ConstIterator_RandomAccess<Asura_MetaTag_Query> GetEnd() const;
    void WriteTagsToString(Asura_StringBuffer<256> &xStringBuffer, const Asura_MetaTag_Library *pxLib) const;
private:
    /* 0x0000 */ unsigned int m_uNumElements;
    /* 0x0004 */ Asura_Metatag_Query_Element m_axElements[16];
    static const unsigned int s_uChunkVersion;
};
