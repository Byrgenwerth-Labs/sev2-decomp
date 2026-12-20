#pragma once

template<typename T>
class Asura_Hashed_Node;

template<typename T>
class Asura_Hashed_List {
public:
    Asura_Hashed_List(const unsigned int uLog2NumBins, bool bTreatAsuraGuidUnregisteredAsANormalID = false);
    ~Asura_Hashed_List();
    void Clear();
    bool AddToList(T *, bool);
    bool RemoveFromListIfPresent(const T *);
    bool RemoveFromList(const T *);
    T *FindObject(const unsigned int, const bool) const;
    T *FindEntity(const unsigned int, const bool) const;
    int GetHashIndex(const unsigned int) const;
    bool IsEmpty() const;
    int GetNumEntries() const;
    void FlushDeletedNodes() const;
    void StartIteration() const;
    void FinishIteration() const;
    const Asura_Hashed_Node<T> *GetHeadOfList(unsigned int) const;
    unsigned int GetHashSize() const;

protected:
    Asura_Hashed_Node<T> **m_ppxHeadOfList;
    unsigned int m_uHashSize;
    unsigned int m_uNumIterationsInProgress;
    int m_iNumEntries;
    bool m_bTreatAsuraGuidUnregisteredAsANormalID;
};


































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
template<typename T>
Asura_Hashed_List<T>::~Asura_Hashed_List()
{
    ASURA_ASSERT((m_uNumIterationsInProgress == 0), "Destroying list with iterator still active. There's a fair chance this will cause a crash.");

    if (m_ppxHeadOfList) {

        for (unsigned int u = 0; u < m_uHashSize; ++u) {

            ASURA_ASSERT(!m_ppxHeadOfList[u], "Destroying hashed list with items still in it, if this is intended you must clear it first.");
        }
    }

    Clear();
    delete[] m_ppxHeadOfList;
}
