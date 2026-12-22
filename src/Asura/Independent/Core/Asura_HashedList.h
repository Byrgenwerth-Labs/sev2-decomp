#pragma once

template<typename T>
class Asura_Hashed_Node {
public:
    T *m_pxObject;
    Asura_Hashed_Node<T> *m_pxNext;
    bool m_bDeleted;
};

template<typename T>
class Asura_Hashed_List_Deleter_It;
template<typename T>
class Asura_Hashed_List_It;

template<typename T>
class Asura_Hashed_List {
    friend class Asura_Hashed_List_Deleter_It<T>;
    friend class Asura_Hashed_List_It<T>;
public:
    Asura_Hashed_List(const unsigned int uLog2NumBins, bool bTreatAsuraGuidUnregisteredAsANormalID = false);
    ~Asura_Hashed_List();
    void Clear();
    bool AddToList(T *, bool);
    bool RemoveFromListIfPresent(const T *);
    bool RemoveFromList(const T *);
    T *FindObject(const unsigned int, const bool) const;


    bool IsEmpty() const;
    int GetNumEntries() const;
    void FlushDeletedNodes() const;
    void StartIteration() const;
    void FinishIteration() const;
    const Asura_Hashed_Node<T> *GetHeadOfList(unsigned int) const;
    unsigned int GetHashSize() const;












    // match: 0x014F9F90
    T *FindEntity(const unsigned int uGuid, const bool bIgnoreDestroyedEntities = true) const
    {
        return FindObject(uGuid, bIgnoreDestroyedEntities);
    }
    // match: 0x014FBC20
    int GetHashIndex(const unsigned int uGuid) const
    {
        return m_uHashSize - 1 & uGuid;
    }
protected:
    Asura_Hashed_Node<T> **m_ppxHeadOfList;
    unsigned int m_uHashSize;
    mutable unsigned int m_uNumIterationsInProgress;
    mutable int m_iNumEntries;
    bool m_bTreatAsuraGuidUnregisteredAsANormalID;
};
// match: 0x00D764C0
template<typename T>
Asura_Hashed_List<T>::Asura_Hashed_List(const unsigned int uLog2NumBins, bool bTreatAsuraGuidUnregisteredAsANormalID) : m_bTreatAsuraGuidUnregisteredAsANormalID(bTreatAsuraGuidUnregisteredAsANormalID)
{
    ASURA_ASSERT(uLog2NumBins <= 15, "Unexpected hash size (actual size == 1<<hashSize)");
    m_uHashSize = 1 << uLog2NumBins;

    m_ppxHeadOfList = new Asura_Hashed_Node<T> *[m_uHashSize];
    for (unsigned int i = 0; i < m_uHashSize; ++i) {

        m_ppxHeadOfList[i] = 0;
    }

    m_iNumEntries = 0;
    m_uNumIterationsInProgress = 0;
}
// match: 0x01612A50
template<typename T> Asura_Hashed_List<T>::~Asura_Hashed_List()
{
    ASURA_ASSERT((m_uNumIterationsInProgress == 0), "Destroying list with iterator still active. There's a fair chance this will cause a crash.");

    if (m_ppxHeadOfList)
    {
        for (unsigned int u = 0; u < m_uHashSize; ++u)
        {
            ASURA_ASSERT(!m_ppxHeadOfList[u], "Destroying hashed list with items still in it, if this is intended you must clear it first.");
        }
    }

    Clear();
    delete[] m_ppxHeadOfList;
}
// match: 0x01612BB0
template<typename T> void Asura_Hashed_List<T>::Clear()
{
    ASURA_ASSERT((m_uNumIterationsInProgress == 0), "Trying to clear the list while iterations are still in progress!");
    if (!m_ppxHeadOfList) return;

    for (unsigned int u = 0; u < m_uHashSize; ++u)
    {
        Asura_Hashed_Node<T> *pxNode = m_ppxHeadOfList[u];
        Asura_Hashed_Node<T> *pxNext;
        while (pxNode)
        {
            pxNext = pxNode->m_pxNext;
            delete pxNode;
            pxNode = pxNext;
        }
        m_ppxHeadOfList[u] = NULL;
    }

    m_iNumEntries = 0;
}
// match: 0x00C16C80
template<typename T> bool Asura_Hashed_List<T>::AddToList(T *pxObject, bool bCheckForDuplicates)
{
    if (!bCheckForDuplicates || !FindObject(pxObject->GetGuid(), true))
    {
        int iIndex = GetHashIndex(pxObject->GetGuid());

        Asura_Hashed_Node<T> *pxNewNode = new Asura_Hashed_Node<T>;

        pxNewNode->m_pxObject = pxObject;
        pxNewNode->m_pxNext = m_ppxHeadOfList[iIndex];
        pxNewNode->m_bDeleted = false;

        m_ppxHeadOfList[iIndex] = pxNewNode;
        ++m_iNumEntries;
        return true;
    }
    else
    {
        ASURA_ASSERTF(false, "Object (GUID %u) already exists in hashed list", pxObject->GetGuid());
        return false;
    }
}
// match: 0x00D49220
template<typename T> bool Asura_Hashed_List<T>::RemoveFromListIfPresent(const T *pxObject)
{
    int iIndex = GetHashIndex(pxObject->GetGuid());

    Asura_Hashed_Node<T> *pxNode = m_ppxHeadOfList[iIndex];
    Asura_Hashed_Node<T> *pxPrev = NULL;

    while (pxNode)
    {
        if (pxNode->m_pxObject == pxObject)
        {


            if (m_uNumIterationsInProgress > 0)
            {
                pxNode->m_bDeleted = true;
            }
            else
            {
                if (pxPrev)
                {
                    pxPrev->m_pxNext = pxNode->m_pxNext;
                }
                else
                {
                    m_ppxHeadOfList[iIndex] = pxNode->m_pxNext;
                }


                delete pxNode;
                --m_iNumEntries;
            }
            return true;
        }

        pxPrev = pxNode;
        pxNode = pxNode->m_pxNext;
    }

    return false;
}
// match: 0x00D49030
template<typename T> bool Asura_Hashed_List<T>::RemoveFromList(const T *pxObject)
{
    const bool bFound = RemoveFromListIfPresent(pxObject);
    ASURA_ASSERT(bFound, "Asura_HashedList< T >::RemoveFromList - node not found");
    return bFound;
}
// match: 0x00C16E50
template<typename T> T *Asura_Hashed_List<T>::FindObject(const unsigned int uGuid, const bool bIgnoreDestroyedEntities) const
{

    if (uGuid == 999u && !m_bTreatAsuraGuidUnregisteredAsANormalID)
    {
        return NULL;
    }

    const int iIndex = GetHashIndex(uGuid);
    Asura_Hashed_Node<T> *pxNode = m_ppxHeadOfList[iIndex];
    while (pxNode)
    {
        if (!pxNode->m_bDeleted && pxNode->m_pxObject->GetGuid() == uGuid)
        {
            if (bIgnoreDestroyedEntities && pxNode->m_pxObject->IsDestroyed())
            { // RULE-EXCEPTION: R17, the target jumps over the else from this empty branch (its line 210)

            }
            else
            {
                return pxNode->m_pxObject;
            }
        }
        pxNode = pxNode->m_pxNext;
    }

    return NULL;
}
// match: 0x00DD9E90
template <typename T> T *Asura_Hashed_List<T>::FindEntity(const unsigned int uGuid, const bool bIgnoreDestroyedEntities) const
{
    return FindObject(uGuid, bIgnoreDestroyedEntities);
}
// match: 0x00C16FD0
template<typename T> int Asura_Hashed_List<T>::GetHashIndex(const unsigned int uGuid) const
{
    return uGuid & (m_uHashSize - 1);
}

// match: 0x00DD85D0
template <typename T> int Asura_Hashed_List<T>::GetNumEntries() const { return m_iNumEntries; }
// match: 0x00CADFC0
template <typename T> void Asura_Hashed_List<T>::FlushDeletedNodes() const
{
    Asura_Hashed_Node<T> *pxCurrentNode = NULL;

    for (unsigned int uHashIndex = 0; uHashIndex < m_uHashSize; ++uHashIndex)
    {
        pxCurrentNode = m_ppxHeadOfList[uHashIndex];
        Asura_Hashed_Node<T> *pxPreviousNode = NULL;

        while (pxCurrentNode)
        {
            if (pxCurrentNode->m_bDeleted)
            {
                if (pxPreviousNode)
                {
                    pxPreviousNode->m_pxNext = pxCurrentNode->m_pxNext;
                }
                else
                {
                    m_ppxHeadOfList[uHashIndex] = pxCurrentNode->m_pxNext;
                }

                Asura_Hashed_Node<T> *pxTempNode = pxCurrentNode;
                pxCurrentNode = pxCurrentNode->m_pxNext;

                delete pxTempNode;
                --m_iNumEntries;
            }
            else
            {

                pxPreviousNode = pxCurrentNode;
                pxCurrentNode = pxCurrentNode->m_pxNext;
            }
        }
    }
}
// match: 0x00CADCD0
template <typename T> void Asura_Hashed_List<T>::StartIteration() const
{
    ++m_uNumIterationsInProgress;
}
// match: 0x00CADD20
template <typename T> void Asura_Hashed_List<T>::FinishIteration() const
{
    ASURA_ASSERT((m_uNumIterationsInProgress > 0), "Asura_HashedList< T >::FinishIteration - there's no iteration in progress?");

    --m_uNumIterationsInProgress;
    if (m_uNumIterationsInProgress == 0)
    {

        FlushDeletedNodes();
    }
}

template <typename T>
class Asura_Hashed_List_It {
    Asura_Hashed_List_It(const Asura_Hashed_List_It &);
    Asura_Hashed_List_It &operator=(const Asura_Hashed_List_It &);
public:
    Asura_Hashed_List_It(const Asura_Hashed_List<T> *, const bool = true);
    Asura_Hashed_List_It(const Asura_Hashed_List<T> &, const bool = true);
    ~Asura_Hashed_List_It();
    T *GetCurrent() const;
    T *operator()() const;
    void Next();
    bool Done() const;
    void Restart();
private:
    const Asura_Hashed_List<T> *m_pxList;
    unsigned int m_uHashIndex;
    const Asura_Hashed_Node<T> *m_pxCurrentNode;
    bool m_bIgnoreDestroyedEntities;
};
// match: 0x00CAD7A0
template <typename T> Asura_Hashed_List_It<T>::Asura_Hashed_List_It(const Asura_Hashed_List<T> *pxList, const bool bIgnoreDestroyedEntities)
{

    ASURA_ASSERT(pxList, "");
    m_pxList = pxList;
    m_pxList->StartIteration();

    m_bIgnoreDestroyedEntities = bIgnoreDestroyedEntities;

    Restart();
}
// match: 0x00D77220
template <typename T> Asura_Hashed_List_It<T>::Asura_Hashed_List_It(const Asura_Hashed_List<T> &xList, const bool bIgnoreDestroyedEntities) {

    m_pxList = &xList;
    m_pxList->StartIteration();

    m_bIgnoreDestroyedEntities = bIgnoreDestroyedEntities;

    Restart();
}
// match: 0x00CAD870
template <typename T> Asura_Hashed_List_It<T>::~Asura_Hashed_List_It()
{
    m_pxList->FinishIteration();
}

// match: 0x00CAD8D0
template <typename T> T *Asura_Hashed_List_It<T>::GetCurrent() const
{
    ASURA_ASSERT(m_pxCurrentNode, "");
    return m_pxCurrentNode->m_pxObject;
}
// match: 0x00D8B980
template <typename T> T *Asura_Hashed_List_It<T>::operator()() const { return GetCurrent(); }

// match: 0x00CAD980
template <typename T> void Asura_Hashed_List_It<T>::Next()
{

    if (m_pxCurrentNode) goto ReEnterLoop; // RULE-EXCEPTION: R14, the PDB records ReEnterLoop at the step to m_pxNext.

    for (; m_uHashIndex < m_pxList->m_uHashSize; ++m_uHashIndex)
    {
        m_pxCurrentNode = m_pxList->m_ppxHeadOfList[m_uHashIndex];

        while (m_pxCurrentNode)
        {
            if (!m_pxCurrentNode->m_bDeleted && (!m_bIgnoreDestroyedEntities || !m_pxCurrentNode->m_pxObject->IsDestroyed()))
            {
                return;
            }


        ReEnterLoop:
            m_pxCurrentNode = m_pxCurrentNode->m_pxNext;
        }
    }
}

// match: 0x00CADAB0
template <typename T> bool Asura_Hashed_List_It<T>::Done() const { return m_pxCurrentNode == NULL; }

// match: 0x00CADDF0
template <typename T> void Asura_Hashed_List_It<T>::Restart()
{

    m_uHashIndex = 0u;
    m_pxCurrentNode = NULL;

    Next();
}
















template <typename T>
class Asura_Hashed_List_ConstIt : public Asura_Hashed_List_It<T> {
    Asura_Hashed_List_ConstIt(const Asura_Hashed_List_ConstIt &);
    Asura_Hashed_List_ConstIt &operator=(const Asura_Hashed_List_ConstIt &);
public:


    // match: 0x00D46990
    Asura_Hashed_List_ConstIt(const Asura_Hashed_List<T> *pxList, const bool bIgnoreDestroyedEntities = true) : Asura_Hashed_List_It<T>(pxList, bIgnoreDestroyedEntities) {
    }

    // match: 0x01644F70
    Asura_Hashed_List_ConstIt(const Asura_Hashed_List<T> &xList, const bool bIgnoreDestroyedEntities = true) : Asura_Hashed_List_It<T>(xList, bIgnoreDestroyedEntities) {
    }
    // match: 0x00D469F0
    const T *GetCurrent() const { return Asura_Hashed_List_It<T>::GetCurrent(); }
    const T *operator()() const { return GetCurrent(); }
};
template<typename T> class Asura_Hashed_List_Deleter_It {
    Asura_Hashed_List_Deleter_It(const Asura_Hashed_List_Deleter_It<T> &);
public:
    Asura_Hashed_List_Deleter_It(Asura_Hashed_List<T> *);
    Asura_Hashed_List_Deleter_It(Asura_Hashed_List<T> &);
    T *GetCurrent() const;
    void DeleteCurrent();
    void Next();
    bool Done() const;
    void Restart();
private:
    Asura_Hashed_List_Deleter_It<T> &operator=(const Asura_Hashed_List_Deleter_It<T> &);
    Asura_Hashed_List<T> *m_pxList;
    unsigned int m_uHashIndex;
    Asura_Hashed_Node<T> *m_pxCurrentNode;
};
// match: 0x0113A0F0
template<typename T> Asura_Hashed_List_Deleter_It<T>::Asura_Hashed_List_Deleter_It(Asura_Hashed_List<T> *pxList) {

    ASURA_ASSERT(pxList, "");
    m_pxList = pxList;
    Restart();
}






// match: 0x0113A1B0
template<typename T>
T *Asura_Hashed_List_Deleter_It<T>::GetCurrent() const
{
    ASURA_ASSERT(m_pxCurrentNode, "");
    return m_pxCurrentNode->m_pxObject;
}
// match: 0x01890380
template<typename T>
void Asura_Hashed_List_Deleter_It<T>::DeleteCurrent()
{
    ASURA_ASSERT(m_pxCurrentNode, "");
    Asura_Hashed_Node<T> *pxToDelete = m_pxCurrentNode;
    Next();
    m_pxList->RemoveFromList(pxToDelete->m_pxObject);
}
// match: 0x0113A260
template<typename T>
void Asura_Hashed_List_Deleter_It<T>::Next()
{

    if (m_pxCurrentNode) goto ReEnterLoop; // RULE-EXCEPTION: R14, the PDB records ReEnterLoop at the step to m_pxNext.

    for (; m_uHashIndex < m_pxList->m_uHashSize; ++m_uHashIndex) {

        m_pxCurrentNode = m_pxList->m_ppxHeadOfList[m_uHashIndex];

        while (m_pxCurrentNode) {
            return;



        ReEnterLoop:
            m_pxCurrentNode = m_pxCurrentNode->m_pxNext;
        }
    }
}
// match: 0x0113A310
template<typename T>
bool Asura_Hashed_List_Deleter_It<T>::Done() const { return m_pxCurrentNode == NULL; }
// match: 0x0113A5D0
template<typename T>
void Asura_Hashed_List_Deleter_It<T>::Restart()
{

    m_uHashIndex = 0u;
    m_pxCurrentNode = NULL;

    Next();
}
