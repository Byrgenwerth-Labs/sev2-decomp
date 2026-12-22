#pragma once

#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/MetaElements/Asura_MetaTag.h"

class Asura_Chunk_Stream;

class Asura_MetaTag_Library : public Asura_Collection_HashTable<unsigned int, Asura_MetaTag, Asura_Default_Hash<unsigned int> > {
    typedef Asura_Collection_HashTable<unsigned int, Asura_MetaTag, Asura_Default_Hash<unsigned int> > PARENT;
    Asura_MetaTag_Library(const Asura_MetaTag_Library &);
public:
    Asura_MetaTag_Library();
    // match: 0x00BF9940
    const Asura_MetaTag *FindMetaTag(const unsigned int uMetaTagHash) const { return Find(uMetaTagHash); }
    Asura_MetaTag *FindMetaTag(const unsigned int uMetaTagHash) { return Find(uMetaTagHash); }
    unsigned int FindParent(const unsigned int) const;
    bool IsInList(const unsigned int uMetaTagHash, const Asura_Collection_Vector<unsigned int> &xList, const bool bCheckParents) const;
    bool IsAParentOf(const Asura_MetaTag &xParent, const Asura_MetaTag &xChild) const;
    bool MergeReferenceLists(Asura_Collection_Vector<unsigned int> &xInOutList, const Asura_Collection_Vector<unsigned int> &xInList) const;
    bool RemoveReferenceLists(Asura_Collection_Vector<unsigned int> &xInOutList, const Asura_Collection_Vector<unsigned int> &xInList) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
private:
    Asura_MetaTag_Library &operator=(const Asura_MetaTag_Library &);
    bool AddToReferenceList(const unsigned int uMetaTagHash, const Asura_Collection_Vector<unsigned int> &xList, const bool bAddUniqueOnly, Asura_Collection_Vector<unsigned int> &xMergedList) const;
};

class Asura_MetaTag_RunTime_Library {
public:
    struct MetaTagNode {
        unsigned int m_uTag;
        unsigned int m_uNumberOfRegistersAnimations;
        bool operator==(const MetaTagNode &xOther) const { return m_uTag == xOther.m_uTag; } // match: 0x00BC3490
    };
    typedef Asura_Collection_Vector<MetaTagNode> MetaTagAncestorsVector;
    struct MetaTagRTData {
        MetaTagAncestorsVector m_xAncestorsVector;
        unsigned int m_uOrderIndex;
    };
    typedef Asura_Collection_HashTable<unsigned int, MetaTagRTData, Asura_Default_Hash<unsigned int> > MetaTagsRTTable;
    // match: 0x00BBFFD0
    static MetaTagsRTTable &GetTable() { return s_xMetaTagsTable; }
    static void Initialise(const Asura_MetaTag_Library &xMetaTagLibrary);
private:
    static void BuildMetaTagsRunTable(const Asura_MetaTag_Library &xMetaTagLibrary);
    static MetaTagsRTTable s_xMetaTagsTable;
};
