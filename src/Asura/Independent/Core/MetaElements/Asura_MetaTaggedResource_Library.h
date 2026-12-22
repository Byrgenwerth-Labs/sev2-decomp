#pragma once

#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_GeneralPurposeFunctors.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/MetaElements/Asura_MetaTag_Library.h"
#include "Core/MetaElements/Asura_MetaTag_Query.h"

// vtable: 0x0191EEC8
class Asura_MetaTaggedResource_Library_Base {
public:
    // match: 0x00B90DE0
    Asura_MetaTaggedResource_Library_Base(Asura_MetaTag_Library &xMetaTagLibrary)
        : m_xMetaTagLibrary(xMetaTagLibrary)
    {
    }
    // match: 0x00B90EB0
    virtual ~Asura_MetaTaggedResource_Library_Base() {}

    class MissingTagFinder {
    public:
        // match: 0x00BF8230
        MissingTagFinder(const Asura_MetaTag_Library &xMetaTagLibrary)
            : m_xMetaTagLibrary(xMetaTagLibrary)
        {
        }
        // match: 0x00BF98D0
        bool operator()(unsigned int uTagHash, unsigned int) const
        {
            return m_xMetaTagLibrary.FindMetaTag(uTagHash) == NULL;
        }
    private:
        const Asura_MetaTag_Library &m_xMetaTagLibrary;
    };

protected:
    Asura_MetaTag_Library &m_xMetaTagLibrary;
};
// vtable: 0x0191EEC4
// vtable: 0x01924500
// vtable: 0x01A11D04
template <typename T> class Asura_MetaTaggedResource_Library : public Asura_MetaTaggedResource_Library_Base {
    typedef Asura_MetaTaggedResource_Library_Base PARENT;
public:
    static const unsigned int MAX_META_TAGS = 32;
    typedef const T &TResourceCRef;
    typedef Asura_ConstReferenceWrapper<T> TResourceCRefWrapper;
    typedef Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> > Results;
    // vtable: 0x019244BC
    class NotFoundFunctor_Base {
    public:
        typedef Asura_AbstractClassFactory<NotFoundFunctor_Base> ClassFactory;
        virtual unsigned int GetClassHash() const = 0;
        // match: 0x00BFBF30
        virtual NotFoundFunctor_Base *Duplicate() const
        {
            NotFoundFunctor_Base *pxNewClass;
            if (GetClassFactory().Create(*this, pxNewClass, true))
            {
                return pxNewClass;
            }
            else
            {
                return NULL;
            }
        }
        // match: 0x00BFC1A0
        static Asura_AbstractClassFactory<NotFoundFunctor_Base> &GetClassFactory()
        {
            static Asura_AbstractClassFactory<NotFoundFunctor_Base> xClassFactory;
            return xClassFactory;
        }
        // match: 0x00BFBFF0
        virtual ~NotFoundFunctor_Base() {}
        virtual bool OnResourceNotFound(unsigned int, const Asura_Collection_Vector<unsigned int> &, Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> > &) const = 0;
    };

private:
    Asura_MetaTaggedResource_Library(const Asura_MetaTaggedResource_Library &);
    Asura_MetaTaggedResource_Library &operator=(const Asura_MetaTaggedResource_Library &);

public:
    // match: 0x00BFD210
    Asura_MetaTaggedResource_Library(Asura_MetaTag_Library &xMetaTagLibrary, const unsigned int uHashTableSize)
        : PARENT(xMetaTagLibrary)
        , m_xResourceTable(uHashTableSize)
        , m_xQueryVector(MAX_META_TAGS)
        , m_xOrdering(MAX_META_TAGS)
        , m_xCurrentQuery(MAX_META_TAGS)
        , m_xMetaTagsListToHashVerify(1024u)
    {
    }

    void Clear();
    void Register(const unsigned int uResourceHash, const T &xResource);
    void Unregister(const unsigned int uResourceHash);
    bool FindResources(const Asura_MetaTag_Query &xQuery, NotFoundFunctor_Base &xNotFoundFunctor, Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> > &xResults) const;
    bool FindResources(const Asura_MetaTag_Query &xQuery, Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> > &xResults) const;
    bool FindResourcesForwarded(unsigned int uTagHash, const Asura_Collection_Vector<unsigned int> &xMetaTagList, Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> > &xResults) const;

    typedef Asura_Collection_HashTable<unsigned int, Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> >, Asura_Default_Hash<unsigned int> > MetaTagListToResourceTable;
    typedef Asura_MetaTag_RunTime_Library::MetaTagNode MetaTagNode;
    typedef Asura_MetaTag_RunTime_Library::MetaTagRTData MetaTagData;
    typedef Asura_Collection_Vector<Asura_MetaTag_RunTime_Library::MetaTagNode> MetaTagAncestorsVector;
    typedef Asura_Collection_HashTable<unsigned int, Asura_MetaTag_RunTime_Library::MetaTagRTData, Asura_Default_Hash<unsigned int> > MetaTagsRTTable;














































    struct Ordering {
        unsigned int m_uOrder;
        int m_iIndex;
        // match: 0x00BE9480
        bool operator<(const Ordering &xOther) const { return m_uOrder < xOther.m_uOrder; }
    };
    typedef Asura_Collection_Vector<Ordering> OrderVector;
    class SortingPredicate;

    class MetaTagQueryData {
    public:
        MetaTagQueryData(const Asura_MetaTag_RunTime_Library::MetaTagRTData *pxData, Asura_Metatag_Query_Element::FallBackMode eMode);
        bool Init();
        unsigned int GetCurrent() const;
        void ResetToStart();
        bool Next();
        const MetaTagQueryData &operator=(const MetaTagQueryData &);
        const Asura_Collection_Vector<Asura_MetaTag_RunTime_Library::MetaTagNode> *m_pxMetaTagAncestorsVector;
        Asura_Metatag_Query_Element::FallBackMode m_eMode;
        int m_iStartIndex;
        int m_iMaxIndex;
        int m_iCurrIndex;
    private:
        bool FindValidFrom(int &);
    };
    typedef Asura_Collection_Vector<MetaTagQueryData> MetaTagQueryVector;

private:
    void Sort(Asura_Collection_Vector<unsigned int> &xList) const;
    void Sort(Asura_Collection_Vector<Ordering> &xList) const;
    unsigned int MetaTagsListToHash(Asura_Collection_Vector<unsigned int> &xList) const;
    void UpdateAnimationRegisterForTag(unsigned int uTagHash, bool bRegister);
    int FindAncestorWithAnimations(Asura_Collection_Vector<Asura_MetaTag_RunTime_Library::MetaTagNode> &xAncestors, int iStartIndex);
    void AddMetaTagsListToHash(const char *szContext, unsigned int uHash, const Asura_Collection_Vector<unsigned int> &xList);
    void RemoveMetaTagsListToHash(const char *szContext, unsigned int uHash, const Asura_Collection_Vector<unsigned int> &xList);
    bool VerifyMetaTagsListToHash(const char *szContext, unsigned int uHash, const Asura_Collection_Vector<unsigned int> &xList) const;

    MetaTagListToResourceTable m_xResourceTable;
    mutable MetaTagQueryVector m_xQueryVector;
    mutable OrderVector m_xOrdering;
    mutable Asura_Collection_Vector<unsigned int> m_xCurrentQuery;
    Asura_Collection_HashTable<unsigned int, Asura_Collection_Vector<unsigned int>, Asura_Default_Hash<unsigned int> > m_xMetaTagsListToHashVerify;
};


















































// match: 0x017E58B0
template <typename T>
inline Asura_MetaTaggedResource_Library<T>::MetaTagQueryData::MetaTagQueryData(const Asura_MetaTag_RunTime_Library::MetaTagRTData *pxMetaTagData, Asura_Metatag_Query_Element::FallBackMode eMode) : m_pxMetaTagAncestorsVector(&pxMetaTagData->m_xAncestorsVector), m_eMode(eMode), m_iStartIndex(0), m_iMaxIndex(0), m_iCurrIndex(0)
{
}
// match: 0x017E5930
template <typename T>
inline bool Asura_MetaTaggedResource_Library<T>::MetaTagQueryData::Init()
{
    bool bOK = true;
    switch (m_eMode)
    {
    case Asura_Metatag_Query_Element::NUM_FALL_BACK_MODES:
        ASURA_ASSERT(false, "MetaTagQueryData::MetaTagQueryData Unexpected mode");

    case Asura_Metatag_Query_Element::DONT_FALL_BACK:
        m_iMaxIndex = 1;
        bOK = FindValidFrom(m_iStartIndex);
        break;

    case Asura_Metatag_Query_Element::FALL_BACK_TO_ROOT_PARENT_THEN_NO_TAG:
        m_iMaxIndex = m_pxMetaTagAncestorsVector->GetSize();
        bOK = FindValidFrom(m_iStartIndex);
        break;

    case Asura_Metatag_Query_Element::FALL_BACK_TO_ROOT_PARENT:
        m_iMaxIndex = m_pxMetaTagAncestorsVector->GetSize() - 1;
        bOK = FindValidFrom(m_iStartIndex);
        break;

    case Asura_Metatag_Query_Element::FALL_BACK_TO_NO_TAG:
        m_iMaxIndex = 1;
        FindValidFrom(m_iStartIndex);
        bOK = true;
    }


    m_iCurrIndex = m_iStartIndex;

    return bOK;
}

// match: 0x017E5AE0
template <typename T>
inline unsigned int Asura_MetaTaggedResource_Library<T>::MetaTagQueryData::GetCurrent() const
{
    return m_iCurrIndex >= m_iMaxIndex ? 0u : (*m_pxMetaTagAncestorsVector)[m_iCurrIndex].m_uTag;
}
// match: 0x017E5B70
template <typename T> inline void Asura_MetaTaggedResource_Library<T>::MetaTagQueryData::ResetToStart()
{
    m_iCurrIndex = m_iStartIndex;
}
// match: 0x017E5BC0
template <typename T>
inline bool Asura_MetaTaggedResource_Library<T>::MetaTagQueryData::Next()
{
    if (m_iCurrIndex >= m_iMaxIndex)
    {
        return false;
    }

    switch (m_eMode)
    {
    case Asura_Metatag_Query_Element::NUM_FALL_BACK_MODES:
        ASURA_ASSERT(false, "MetaTagQueryData::MetaTagQueryData Unexpected mode");

    case Asura_Metatag_Query_Element::DONT_FALL_BACK:
        return false;

    case Asura_Metatag_Query_Element::FALL_BACK_TO_ROOT_PARENT_THEN_NO_TAG:
    case Asura_Metatag_Query_Element::FALL_BACK_TO_ROOT_PARENT:

        ++m_iCurrIndex;
        return FindValidFrom(m_iCurrIndex);

    case Asura_Metatag_Query_Element::FALL_BACK_TO_NO_TAG:
        m_iCurrIndex = 1;
        return true;
    }

    return false;
}
// match: 0x017E72F0
template <typename T>
inline bool Asura_MetaTaggedResource_Library<T>::MetaTagQueryData::FindValidFrom(int &iPosition)
{
    for (; iPosition < m_iMaxIndex; ++iPosition)
    {
        if ((*m_pxMetaTagAncestorsVector)[iPosition].m_uTag == 0u || (*m_pxMetaTagAncestorsVector)[iPosition].m_uNumberOfRegistersAnimations > 0u)
        {
            return true;
        }
    }

    return false;
}




























// match: 0x017E2960
template <typename T>
inline void Asura_MetaTaggedResource_Library<T>::Clear()
{
    m_xResourceTable.Clear();
}
// match: 0x00BF7D80
template <typename T>
inline void Asura_MetaTaggedResource_Library<T>::Register(const unsigned int uResourceHash, const T &xResource)
{
    Asura_Collection_Vector<unsigned int> xMetaTagList(xResource.GetMetaTagReferenceList());






    if (!xMetaTagList.IsEmpty() && Asura_CollectionHelper_Algorithms::Find(xMetaTagList.GetBegin(), xMetaTagList.GetEnd(), 0u, MissingTagFinder(m_xMetaTagLibrary)) == xMetaTagList.GetEnd())
    {

        Sort(xMetaTagList);

        unsigned int uMetaTagsListHash = MetaTagsListToHash(xMetaTagList);

        VerifyMetaTagsListToHash("Register", uMetaTagsListHash, xMetaTagList);

        Results *pxResults = m_xResourceTable.Find(uMetaTagsListHash);
        if (pxResults != NULL)
        {
            bool bFound = false;

            for (Asura_Iterator_RandomAccess<Results> xResultsIter = pxResults->GetBegin(); !bFound && xResultsIter.IsIterating();)
            {
                const T &xCurrResource = xResultsIter.GetData();
                if (xCurrResource.GetHashID() == xResource.GetHashID())
                {
                    ASURA_ASSERTF(false, "Asura_MetaTaggedResource_Library::Register - registering Resource that twice 0x%x", uResourceHash);
                    bFound = true;
                }
                else
                {
                    xResultsIter.Next();
                }
            }

            if (!bFound)
            {
                if (pxResults->IsFull())
                {
                    pxResults->Reserve(pxResults->GetSize() << 1);
                }
                pxResults->PushBack(xResource);
                for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xTagIter(xMetaTagList.GetBegin()); xTagIter.IsIterating(); xTagIter.Next())
                {
                    UpdateAnimationRegisterForTag(xTagIter.GetData(), true);
                }
            }
        }
        else
        {
            Results xResults(1u);
            xResults.PushBack(xResource);
            m_xResourceTable.Insert(uMetaTagsListHash, xResults);
            AddMetaTagsListToHash("Register", uMetaTagsListHash, xMetaTagList);

            for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xTagIter(xMetaTagList.GetBegin()); xTagIter.IsIterating(); xTagIter.Next())
            {
                UpdateAnimationRegisterForTag(xTagIter.GetData(), true);
            }
        }
    }




}
// match: 0x00BE2390
template <typename T>
inline void Asura_MetaTaggedResource_Library<T>::Unregister(const unsigned int uResourceHash)
{




    for (Asura_Iterator_HashTable<MetaTagListToResourceTable, Results, Asura_CollectionNode_HashTable<unsigned int, Results> > xTableIter = m_xResourceTable.GetBegin(); xTableIter.IsIterating(); xTableIter.Next())
    {

        for (Asura_Iterator_RandomAccess<Results> xResIter = xTableIter.GetData().GetBegin(); xResIter.IsIterating(); xResIter.Next())
        {
            const T &xResource = xResIter.GetData();
            if (xResource.GetHashID() == uResourceHash)
            {
                const Asura_Collection_Vector<unsigned int> &xMetaTagList = xResource.GetMetaTagReferenceList();

                for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xTagIter = xMetaTagList.GetBegin(); xTagIter.IsIterating(); xTagIter.Next())
                {

                    UpdateAnimationRegisterForTag(xTagIter.GetData(), false);
                }

                if (xTableIter.GetData().GetSize() == 1)
                {
                    Asura_Collection_Vector<unsigned int> xSortedMetaTagList(xMetaTagList);
                    Sort(xSortedMetaTagList);
                    RemoveMetaTagsListToHash("Unregister", xTableIter.GetKey(), xSortedMetaTagList);
                    m_xResourceTable.Erase(xTableIter);
                    return;
                }
                else
                {
                    xTableIter.GetData().Erase(xResIter);
                    return;
                }
            }
        }
    }
}
// match: 0x017E3170
template <typename T>
inline bool Asura_MetaTaggedResource_Library<T>::FindResources(const Asura_MetaTag_Query &xQuery, Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> > &xResults) const
{



    int iQuerySize = xQuery.GetSize();
    m_xQueryVector.Clear();
    m_xQueryVector.Reserve(iQuerySize);
    m_xOrdering.Clear();
    m_xOrdering.Reserve(iQuerySize);
    m_xCurrentQuery.Clear();
    m_xCurrentQuery.Reserve(iQuerySize);



    int iPos = 0;
    for (Asura_ConstIterator_RandomAccess<Asura_MetaTag_Query> xQuryIter = xQuery.GetBegin(); xQuryIter.IsIterating(); xQuryIter.Next())
    {

        MetaTagData *pxMetaTagData = Asura_MetaTag_RunTime_Library::GetTable().Find(xQuryIter.GetData().GetTagHash());
        if (pxMetaTagData == NULL)
        {
            xResults.Clear();

            return false;
        }

        MetaTagQueryData xQueryData(pxMetaTagData, xQuryIter.GetData().GetFallBackMode());
        if (!xQueryData.Init())
        {
            xResults.Clear();

            return false;
        }

        m_xQueryVector.PushBack(xQueryData);

        Ordering xOrdering;
        xOrdering.m_uOrder = pxMetaTagData->m_uOrderIndex;
        xOrdering.m_iIndex = iPos++;

        m_xOrdering.PushBack(xOrdering);
    }


    Sort(m_xOrdering);

    while (true)
    {

        m_xCurrentQuery.Clear();
        for (int i = 0; i < iQuerySize; ++i)
        {
            int iOrder = m_xOrdering[i].m_iIndex;
            if (m_xQueryVector[iOrder].GetCurrent() != 0u)
            {

                m_xCurrentQuery.PushBack(m_xQueryVector[iOrder].GetCurrent());
            }
        }

        unsigned int uCurrentHash = MetaTagsListToHash(m_xCurrentQuery);
        VerifyMetaTagsListToHash("FindResource", uCurrentHash, m_xCurrentQuery);


        const Results *pxResults = m_xResourceTable.Find(uCurrentHash);
        if (pxResults != NULL)
        {
            xResults = *pxResults;

            return true;
        }


        bool bDone = false;
        for (int i = iQuerySize - 1; i >= 0 && !bDone; --i)
        {
            if (m_xQueryVector[i].Next())
            {
                for (int j = i + 1; j < iQuerySize; ++j)
                {
                    m_xQueryVector[j].ResetToStart();
                }

                bDone = true;
            }
        }

        if (!bDone)
        {
            xResults.Clear();

            return false;
        }
    }
}










































































































// match: 0x00BF7B20
template <typename T>
inline bool Asura_MetaTaggedResource_Library<T>::FindResourcesForwarded(unsigned int uTagListHashID, const Asura_Collection_Vector<unsigned int> &xSortedTagList, Results &xResults) const
{
    VerifyMetaTagsListToHash("FindResourcesForwarded", uTagListHashID, xSortedTagList);
    const Results *pxResults = m_xResourceTable.Find(uTagListHashID);
    if (pxResults != NULL)
    {
        xResults = *pxResults;
        return true;
    }

    return false;
}


// match: 0x017E4160
template <typename T>
inline void Asura_MetaTaggedResource_Library<T>::Sort(OrderVector &xOrderVector) const
{
    Asura_CollectionHelper_Algorithms::Sort(xOrderVector.GetBegin(), xOrderVector.GetEnd());
}
// match: 0x00BE3C70
template <typename T>
inline void Asura_MetaTaggedResource_Library<T>::Sort(Asura_Collection_Vector<unsigned int> &xTagsVector) const
{
    Asura_Collection_Vector<unsigned int> xOrigTagsVector(xTagsVector);

    m_xOrdering.Clear();
    m_xOrdering.Reserve(xTagsVector.GetSize());

    int iPos = 0;
    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xTagsIter(xTagsVector.GetBegin()); xTagsIter.IsIterating(); xTagsIter.Next())
    {

        MetaTagData *pxMetaTagData = Asura_MetaTag_RunTime_Library::GetTable().Find(xTagsIter.GetData());
        if (pxMetaTagData == NULL)
        {
            ASURA_ASSERTF(false, "Register with unkown tag 0x%x", xTagsIter.GetData());
            return;
        }

        Ordering xOrdering;
        xOrdering.m_uOrder = pxMetaTagData->m_uOrderIndex;
        xOrdering.m_iIndex = iPos++;

        m_xOrdering.PushBack(xOrdering);
    }
    Sort(m_xOrdering);

    int iSize = xTagsVector.GetSize();

    for (int i = 0; i < iSize; ++i)
    {
        int iOrder = m_xOrdering[i].m_iIndex;
        xTagsVector[i] = xOrigTagsVector[iOrder];
    }
}

// match: 0x00BF9530
template <typename T>
inline unsigned int Asura_MetaTaggedResource_Library<T>::MetaTagsListToHash(Asura_Collection_Vector<unsigned int> &xTagsVector) const
{
    unsigned int uSize = xTagsVector.GetSize();
    if (uSize == 0u)
    {
        return 0u;
    }

    unsigned int uTagsHash = Asura_GetHashID_Binary(&xTagsVector[0u], sizeof(unsigned int));
    if (uSize > 1u)
    {
        uTagsHash = Asura_ConcatenateHashID_Binary(uTagsHash, &xTagsVector[1u], (uSize - 1u) * sizeof(unsigned int));
    }

    return uTagsHash;
}


// match: 0x017E4290
template <typename T>
inline void Asura_MetaTaggedResource_Library<T>::UpdateAnimationRegisterForTag(unsigned int uTag, bool bRegister)
{
    MetaTagNode xMetaTagNode;
    xMetaTagNode.m_uTag = uTag;

    for (Asura_Iterator_HashTable<MetaTagsRTTable, MetaTagData, Asura_CollectionNode_HashTable<unsigned int, MetaTagData> > xTableIter = Asura_MetaTag_RunTime_Library::GetTable().GetBegin(); xTableIter.IsIterating(); xTableIter.Next())
    {
        MetaTagData &xMetaTagData = xTableIter.GetData();
        Asura_Iterator_RandomAccess<MetaTagAncestorsVector> xTagInfoIter = Asura_CollectionHelper_Algorithms::Find(xMetaTagData.m_xAncestorsVector.GetBegin(), xMetaTagData.m_xAncestorsVector.GetEnd(), xMetaTagNode);
        if (xTagInfoIter.IsValid())
        {
            MetaTagNode &xTagNode = xTagInfoIter.GetData();
            if (bRegister)
            {
                ++xTagNode.m_uNumberOfRegistersAnimations;
            }
            else
            {
                ASURA_ASSERTF(xTagNode.m_uNumberOfRegistersAnimations > 0, "UpdateAnimationRegisterForTag mismatch for 0x%x", uTag);
                if (xTagNode.m_uNumberOfRegistersAnimations > 0u)
                {
                    --xTagNode.m_uNumberOfRegistersAnimations;
                }
            }
        }
    }
}









































































































































































// match: 0x00BF95F0
template <typename T>
inline void Asura_MetaTaggedResource_Library<T>::AddMetaTagsListToHash(const char *pcaText, unsigned int uTagListHash, const Asura_Collection_Vector<unsigned int> &xTagList)
{
    if (VerifyMetaTagsListToHash(pcaText, uTagListHash, xTagList))
    {
        m_xMetaTagsListToHashVerify.Insert(uTagListHash, xTagList);
    }
}
// match: 0x00BE4170
template <typename T>
inline void Asura_MetaTaggedResource_Library<T>::RemoveMetaTagsListToHash(const char *pcaText, unsigned int uTagListHash, const Asura_Collection_Vector<unsigned int> &xTagList)
{
    if (VerifyMetaTagsListToHash(pcaText, uTagListHash, xTagList))
    {
        m_xMetaTagsListToHashVerify.Erase(uTagListHash);
    }
}
// match: 0x00BE53C0
// stop: relocation CRC: the CRC is exact with one more scope in each of the two loops' ifs; no PDB block or line entry shows whose
template <typename T> inline bool Asura_MetaTaggedResource_Library<T>::VerifyMetaTagsListToHash(const char *pcaText, unsigned int uTagListHash, const Asura_Collection_Vector<unsigned int> &xTagList) const
{
    const Asura_Collection_Vector<unsigned int> *pxFoundTagsList = m_xMetaTagsListToHashVerify.Find(uTagListHash);
    if (pxFoundTagsList == NULL)
    {
        return true;
    }

    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xFoundIter = pxFoundTagsList->GetBegin();
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xOtherIter = xTagList.GetBegin();

    bool bMatched = true;

    while (bMatched && xFoundIter.IsIterating() && xOtherIter.IsIterating())
    {

        while (xOtherIter.IsIterating() && xOtherIter.GetData() == 0u)
        {
            xOtherIter.Next();
        }

        if (!xOtherIter.IsIterating())
        {
            bMatched = false;
            break;
        }





        if (xFoundIter.GetData() != xOtherIter.GetData())
        {
            bMatched = false;
            break;
        }

        xFoundIter.Next();
        xOtherIter.Next();
    }

    if (bMatched)
    {
        return true;
    }

    Asura_StringBuffer<2048> xErrorString;

    if (pcaText != NULL)
    {
        xErrorString += pcaText;
    }

    xErrorString += " : The Two meta tag lists <<";

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIter = xTagList.GetBegin(); xIter.IsIterating(); xIter.Next())
    {














        xErrorString.CatPrint("< 0x%08X >", xIter.GetData());

    }

    xErrorString += ">> and <<";

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIter = pxFoundTagsList->GetBegin(); xIter.IsIterating(); xIter.Next())
    {














        xErrorString.CatPrint("0x%08X >", xIter.GetData());

    }

    xErrorString += "Have the same hash value. Change one of the tags names.";

    ASURA_ASSERT(false, xErrorString.GetString());

    return false;
}
