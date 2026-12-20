#pragma once

#include "Core/Asura_HashedList.h"

template <typename T> class Asura_Classified_List;
template <typename T> class Asura_Classified_List_It;
template <typename T> class Asura_Classified_List_Node;

// pdbx: class template (4 instances in PDB)
template <typename T>
class Asura_Classified_List_ClassMarker {
public:
    /* 0x0000 */ Asura_Classified_List_Node<T> *m_pxFirstNode;
    /* 0x0004 */ Asura_Classified_List_Node<T> *m_pxLastNode;
    /* 0x0008 */ unsigned short m_usClassification;
    unsigned int GetGuid() const;
    bool IsDestroyed() const;
};

template <typename T>
class Asura_Classified_List {
    friend class Asura_Classified_List_It<T>;
public:
    Asura_Classified_List(const unsigned int uHashTableSize);
    ~Asura_Classified_List();
    bool AddToList(T *pxObject, bool bIgnoreDuplicates);
    bool RemoveFromList(const T *pxObject);
    T *FindObject(unsigned int uGUID, bool bIgnoreDestroyedEntities) const;
    void Reset();
    void DestroyAllObjects();
    void OutputToDebugger(const char *szName) const;
    unsigned int GetNumEntries() const;
private:
    void StartIteration() const;
    void FinishIteration() const;
    void FlushDeletedNodes() const;
    void DeleteObject(const T *pxObject);
    void DeleteNode(Asura_Classified_List_Node<T> *pxNode, Asura_Classified_List_ClassMarker<T> *&pxMarker) const;
    /* 0x0000 */ Asura_Hashed_List<T> m_xHashedObjects;
    /* 0x0014 */ Asura_Hashed_List<Asura_Classified_List_ClassMarker<T> > m_xClassMarkers;
    /* 0x0028 */ Asura_Classified_List_Node<T> *m_pxClassifiedList;
    /* 0x002C */ mutable unsigned int m_uNumIterationsInProgress;
    union {
        /* 0x0030 */ mutable unsigned int m_uControlFlags;
        struct {
            /* 0x0030:0 */ mutable unsigned int m_bDestroyingAllObjects : 1;
            /* 0x0030:1 */ mutable unsigned int m_bObjectsRequireFlushing : 1;
        };
    };
};

// pdbx: class template (4 instances in PDB)
template <typename T>
class Asura_Classified_List_It {
public:
    Asura_Classified_List_It(const Asura_Classified_List<T> *pxList, const bool bIgnoreDestroyedEntities);
    Asura_Classified_List_It(const Asura_Classified_List<T> &xList, const bool bIgnoreDestroyedEntities);
private:
    Asura_Classified_List_It(const Asura_Classified_List_It<T> &);
public:
    ~Asura_Classified_List_It();
    T *GetCurrent() const;
    T *operator()() const;
    void Next();
    bool Done() const;
    void Restart();
protected:
    /* 0x0000 */ const Asura_Classified_List<T> *m_pxList;
    /* 0x0004 */ const Asura_Classified_List_Node<T> *m_pxNode;
    /* 0x0008 */ bool m_bIgnoreDestroyedEntities;
private:
    Asura_Classified_List_It<T> &operator=(const Asura_Classified_List_It<T> &);
};

// pdbx: class template (3 instances in PDB)
template <typename T>
class Asura_Classified_List_Const_It : public Asura_Classified_List_It<T> {
public:
    Asura_Classified_List_Const_It(const Asura_Classified_List<T> *, const bool);
    Asura_Classified_List_Const_It(const Asura_Classified_List<T> &, const bool);
private:
    Asura_Classified_List_Const_It(const Asura_Classified_List_Const_It<T> &);
public:
    const T *GetCurrent() const;
    const T *operator()() const;
private:
    Asura_Classified_List_Const_It<T> &operator=(const Asura_Classified_List_Const_It<T> &);
};






































































































































































// match: 0x01746CF0
template <typename T>
void Asura_Classified_List<T>::StartIteration() const
{ m_uNumIterationsInProgress++; }

// match: 0x01746D40
template <typename T>
void Asura_Classified_List<T>::FinishIteration() const
{
    ASURA_ASSERT(( m_uNumIterationsInProgress > 0 ), "Asura_Classified_List::FinishIteration - no iterations in progress");
    m_uNumIterationsInProgress--;
    if (m_uNumIterationsInProgress == 0 && m_bObjectsRequireFlushing) {
        FlushDeletedNodes();
        m_bObjectsRequireFlushing = false;
    }
}

// match: 0x01746F10
template <typename T>
void Asura_Classified_List<T>::FlushDeletedNodes() const
{
    Asura_Classified_List_Node<T> *pxCurrNode = m_pxClassifiedList;
    Asura_Classified_List_ClassMarker<T> *pxCurrMarker = NULL;

    while (pxCurrNode) {
        if (!pxCurrMarker || pxCurrMarker->m_usClassification != pxCurrNode->m_usClassification) {
            pxCurrMarker = m_xClassMarkers.FindEntity(pxCurrNode->m_usClassification, true);


            ASURA_ASSERT(pxCurrMarker, "Asura_Classified_List::FlushDeletedNodes - algorithm error");
        }

        if (pxCurrNode->m_usIsDeleted) {
            Asura_Classified_List_Node<T> *pxNextNode = pxCurrNode->m_pxNext;
            DeleteNode(pxCurrNode, pxCurrMarker);
            pxCurrNode = pxNextNode;
        } else {
            pxCurrNode = pxCurrNode->m_pxNext;
        }
    }
}
































































































// match: 0x01746120
template <typename T>
Asura_Classified_List_It<T>::Asura_Classified_List_It(const Asura_Classified_List<T> *pxList, const bool bIgnoreDestroyedEntities)
{
    pxList->StartIteration();

    m_pxList = pxList;
    m_pxNode = NULL;
    m_bIgnoreDestroyedEntities = bIgnoreDestroyedEntities;
    Restart();
}







// match: 0x017461A0
template <typename T>
Asura_Classified_List_It<T>::~Asura_Classified_List_It()
{
    m_pxList->FinishIteration();
}
// match: 0x01746200
template <typename T>
T *Asura_Classified_List_It<T>::GetCurrent() const
{
    ASURA_ASSERT(m_pxNode, "Asura_Classified_List_It::GetCurrent - you must check Done() before calling this");
    return m_pxNode->m_pxObject;
}

// match: 0x017462B0
template <typename T>
void Asura_Classified_List_It<T>::Next()
{
    ASURA_ASSERT(m_pxNode, "Asura_Classified_List_It::Next - you must check Done() before calling this");

    do {
        m_pxNode = m_pxNode->m_pxNext;
    } while (m_pxNode && (m_pxNode->m_usIsDeleted || (m_bIgnoreDestroyedEntities && m_pxNode->m_pxObject->IsDestroyed())));
}
// match: 0x017463D0
template <typename T>
bool Asura_Classified_List_It<T>::Done() const
{
    return (m_pxNode == NULL);
}
// match: 0x01746E30
template <typename T>
void Asura_Classified_List_It<T>::Restart()
{
    m_pxNode = m_pxList->m_pxClassifiedList;
    while (m_pxNode && (m_pxNode->m_usIsDeleted || (m_bIgnoreDestroyedEntities && m_pxNode->m_pxObject->IsDestroyed()))) {
        m_pxNode = m_pxNode->m_pxNext;
    }
}
