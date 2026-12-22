#pragma once

#include "Core/Asura_HashedList.h"
#include "Core/Asura_ClassifiedList_System.h"
#include "Debugging/Asura_Assert.h"

template <typename T> class Asura_Classified_List;
template <typename T> class Asura_Classified_List_It;

template <typename T>
class Asura_Classified_List_Node {
public:
    /* 0x0000 */ T *m_pxObject;
    /* 0x0004 */ unsigned short m_usClassification;
    /* 0x0006 */ unsigned short m_usIsDeleted;
    /* 0x0008 */ Asura_Classified_List_Node<T> *m_pxPrev;
    /* 0x000C */ Asura_Classified_List_Node<T> *m_pxNext;
};

template <typename T>
class Asura_Classified_List_ClassMarker {
public:
    /* 0x0000 */ Asura_Classified_List_Node<T> *m_pxFirstNode;
    /* 0x0004 */ Asura_Classified_List_Node<T> *m_pxLastNode;
    /* 0x0008 */ unsigned short m_usClassification;
    // match: 0x00D75B00
    unsigned int GetGuid() const { return m_usClassification; }
    // match: 0x00D75B40
    bool IsDestroyed() const { return false; }
};
template <typename T>
class Asura_Classified_List {
    friend class Asura_Classified_List_It<T>;
public:
    Asura_Classified_List(const unsigned int uLog2NumBins);
    ~Asura_Classified_List();
    bool AddToList(T *pxObject, bool bCheckForDuplicates);
    bool RemoveFromList(const T *pxObject);
    T *FindObject(unsigned int uGuid, bool bIgnoreDestroyedEntities) const;
    void Reset();
    void DestroyAllObjects();
    void OutputToDebugger(const char *szPrefix) const;
    // match: 0x00D8A830
    unsigned int GetNumEntries() const { return m_xHashedObjects.GetNumEntries(); }
private:
    void StartIteration() const;
    void FinishIteration() const;
    void FlushDeletedNodes() const;
    void DeleteObject(const T *pxObject);
    void DeleteNode(Asura_Classified_List_Node<T> *pxNode, Asura_Classified_List_ClassMarker<T> *&pxMarker) const;
    /* 0x0000 */ Asura_Hashed_List<T> m_xHashedObjects;
    /* 0x0014 */ mutable Asura_Hashed_List<Asura_Classified_List_ClassMarker<T> > m_xClassMarkers;
    /* 0x0028 */ mutable Asura_Classified_List_Node<T> *m_pxClassifiedList;
    /* 0x002C */ mutable unsigned int m_uNumIterationsInProgress;
    union {
        /* 0x0030 */ unsigned int m_uControlFlags;
        struct {
            /* 0x0030:0 */ unsigned int m_bDestroyingAllObjects : 1;
            /* 0x0030:1 */ unsigned int m_bObjectsRequireFlushing : 1;
        };
    };
};
// match: 0x00D76420
template <typename T>
Asura_Classified_List<T>::Asura_Classified_List(const unsigned int uLog2NumBins)
    : m_xHashedObjects(uLog2NumBins, false)
    , m_xClassMarkers(7u, false)
    , m_pxClassifiedList(NULL)
    , m_uNumIterationsInProgress(0u)
    , m_uControlFlags(0u)
{
}
// match: 0x00D76AE0
template <typename T>
Asura_Classified_List<T>::~Asura_Classified_List()
{





    ASURA_ASSERT(( m_uNumIterationsInProgress == 0 ), "Asura_Classified_List::~Asura_Classified_List - iterators still active");
    Reset();
}
// match: 0x00D74100
template <typename T>
bool Asura_Classified_List<T>::AddToList(T *pxObject, bool bCheckForDuplicates)
{
    if (m_xHashedObjects.AddToList(pxObject, bCheckForDuplicates)) {
        const unsigned short usClassification = pxObject->GetClassification();
        Asura_Classified_List_Node<T> *pxNewNode = static_cast<Asura_Classified_List_Node<T> *>(Asura_ClassifiedList_System::AllocateNode());
        pxNewNode->m_pxObject = pxObject;
        pxNewNode->m_usClassification = usClassification;
        pxNewNode->m_usIsDeleted = 0;

        Asura_Classified_List_ClassMarker<T> *pxMarker = m_xClassMarkers.FindObject(usClassification, true);
        if (pxMarker != NULL) {




            ASURA_ASSERT(pxMarker->m_pxFirstNode, "Asura_Classified_List::AddToList - algorithm error");
            pxNewNode->m_pxPrev = pxMarker->m_pxLastNode;
            pxNewNode->m_pxNext = pxMarker->m_pxLastNode->m_pxNext;
            pxNewNode->m_pxPrev->m_pxNext = pxNewNode;
            if (pxNewNode->m_pxNext != NULL) {
                pxNewNode->m_pxNext->m_pxPrev = pxNewNode;
            }
            pxMarker->m_pxLastNode = pxNewNode;
        } else {
            pxMarker = static_cast<Asura_Classified_List_ClassMarker<T> *>(Asura_ClassifiedList_System::AllocateClassMarker());
            pxMarker->m_usClassification = usClassification;
            m_xClassMarkers.AddToList(pxMarker, true);
            pxNewNode->m_pxPrev = NULL;
            pxNewNode->m_pxNext = m_pxClassifiedList;
            if (pxNewNode->m_pxNext != NULL) {
                pxNewNode->m_pxNext->m_pxPrev = pxNewNode;
            }
            m_pxClassifiedList = pxNewNode;
            pxMarker->m_pxFirstNode = pxNewNode;
            pxMarker->m_pxLastNode = pxNewNode;
        }
        return true;
    } else {
        return false;
    }
}
// match: 0x00D74310
template <typename T>
bool Asura_Classified_List<T>::RemoveFromList(const T *pxObject)
{
    if (m_xHashedObjects.RemoveFromList(pxObject)) {
        if (m_bDestroyingAllObjects) { // RULE-EXCEPTION: R17, empty if-branch emits the target's je/jmp over DeleteObject
        } else {
            DeleteObject(pxObject);
        }
        return true;
    } else {






















        ASURA_ASSERT(false, "Asura_Classified_List::RemoveFromList - object not in list");
        return false;
    }
}
template <typename T>
T *Asura_Classified_List<T>::FindObject(unsigned int uGuid, bool bIgnoreDestroyedEntities) const
{
    return m_xHashedObjects.FindObject(uGuid, bIgnoreDestroyedEntities); // match: 0x00C26EB0
}
template <typename T>
void Asura_Classified_List<T>::Reset()
{
    m_xHashedObjects.Clear(); // match: 0x00D76BA0
    for (Asura_Hashed_List_It<Asura_Classified_List_ClassMarker<T> > xCMIter(m_xClassMarkers, true); !xCMIter.Done(); xCMIter.Next()) {
        Asura_ClassifiedList_System::FreeClassMarker(xCMIter.GetCurrent());
    }
    m_xClassMarkers.Clear();
    Asura_Classified_List_Node<T> *pxNode = m_pxClassifiedList;
    while (pxNode != NULL) {
        Asura_Classified_List_Node<T> *pxToDelete = pxNode;
        pxNode = pxNode->m_pxNext;
        Asura_ClassifiedList_System::FreeNode(pxToDelete);
    }
    m_pxClassifiedList = NULL;
}




// match: 0x00D8A570
template <typename T>
void Asura_Classified_List<T>::DestroyAllObjects() {
    m_bDestroyingAllObjects = true;


    for (Asura_Classified_List_It<T> xIt(this, false); !xIt.Done(); xIt.Next())
    {
        xIt.GetCurrent()->PreDestructionShutdown();
    }



    Asura_Classified_List_Node<T> *pxCurrNode = m_pxClassifiedList;
    while (pxCurrNode != NULL)
    {
        delete pxCurrNode->m_pxObject;
        pxCurrNode = pxCurrNode->m_pxNext;
    }


    pxCurrNode = m_pxClassifiedList;
    while (pxCurrNode != NULL)
    {
        Asura_Classified_List_Node<T> *pxNextNode = pxCurrNode->m_pxNext;
        Asura_ClassifiedList_System::FreeNode(pxCurrNode);
        pxCurrNode = pxNextNode;
    }
    m_pxClassifiedList = NULL;


    for (Asura_Hashed_List_It<Asura_Classified_List_ClassMarker<T> > xClassMarkerIter(m_xClassMarkers, true); !xClassMarkerIter.Done(); xClassMarkerIter.Next())
    {
        Asura_ClassifiedList_System::FreeClassMarker(xClassMarkerIter.GetCurrent());
    }
    m_xClassMarkers.Clear();

    ASURA_ASSERT(( GetNumEntries() == 0 ), "Asura_Classified_List::DestroyAllObjects - not all entries have been removed during destruction.");

    m_bDestroyingAllObjects = false;
}






















// match: 0x00D74D90
template <typename T>
void Asura_Classified_List<T>::StartIteration() const
{
    ++m_uNumIterationsInProgress;
}
// match: 0x00D74DE0
template <typename T>
void Asura_Classified_List<T>::FinishIteration() const
{

    ASURA_ASSERT(( m_uNumIterationsInProgress > 0 ), "Asura_Classified_List::FinishIteration - no iterations in progress");
    --m_uNumIterationsInProgress;
    if (m_uNumIterationsInProgress == 0u && m_bObjectsRequireFlushing) {
        FlushDeletedNodes();
        const_cast<Asura_Classified_List<T> *>(this)->m_bObjectsRequireFlushing = 0;
    }
}
// match: 0x00D756A0
template <typename T>
void Asura_Classified_List<T>::FlushDeletedNodes() const
{
    Asura_Classified_List_Node<T> *pxCurrNode = m_pxClassifiedList;
    Asura_Classified_List_ClassMarker<T> *pxCurrMarker = NULL;
    while (pxCurrNode != NULL) {
        if ((pxCurrMarker == NULL) || (pxCurrMarker->m_usClassification != pxCurrNode->m_usClassification)) {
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




// match: 0x00D74A10
template <typename T>
void Asura_Classified_List<T>::DeleteObject(const T *pxObject)
{
    const unsigned int uClassification = pxObject->GetClassification();
    Asura_Classified_List_ClassMarker<T> *pxMarker = m_xClassMarkers.FindObject(uClassification, true);
    ASURA_ASSERT(pxMarker, "Asura_Classified_List::DeleteObject - algorithm error");
    if (pxMarker != NULL) {
        Asura_Classified_List_Node<T> *pxNodeToDelete = pxMarker->m_pxFirstNode;
        while ((pxNodeToDelete != pxMarker->m_pxLastNode->m_pxNext) && (pxNodeToDelete->m_pxObject != pxObject)) {
            pxNodeToDelete = pxNodeToDelete->m_pxNext;
        }



        ASURA_ASSERT(pxNodeToDelete, "Asura_Classified_List::DeleteObject - algorithm error");
        if (m_uNumIterationsInProgress > 0u) {
            pxNodeToDelete->m_usIsDeleted = 1;
            m_bObjectsRequireFlushing = 1;
        } else {
            DeleteNode(pxNodeToDelete, pxMarker);
        }
    }
}







// match: 0x00D75830
template <typename T>
void Asura_Classified_List<T>::DeleteNode(Asura_Classified_List_Node<T> *pxNode, Asura_Classified_List_ClassMarker<T> *&pxMarker) const
{
    if (pxNode->m_pxPrev != NULL) {
        pxNode->m_pxPrev->m_pxNext = pxNode->m_pxNext;
    } else {
        m_pxClassifiedList = pxNode->m_pxNext;
    }
    if (pxNode->m_pxNext != NULL) {
        pxNode->m_pxNext->m_pxPrev = pxNode->m_pxPrev;
    }
    if (pxMarker->m_pxFirstNode == pxMarker->m_pxLastNode) {
        m_xClassMarkers.RemoveFromList(pxMarker);
        Asura_ClassifiedList_System::FreeClassMarker(pxMarker);
        pxMarker = NULL;
    } else if (pxNode == pxMarker->m_pxFirstNode) {
        pxMarker->m_pxFirstNode = pxNode->m_pxNext;
    } else if (pxNode == pxMarker->m_pxLastNode) {
        pxMarker->m_pxLastNode = pxNode->m_pxPrev;
    }
    Asura_ClassifiedList_System::FreeNode(pxNode);
}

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




















// match: 0x00D74710
template <typename T>
Asura_Classified_List_It<T>::Asura_Classified_List_It(const Asura_Classified_List<T> *pxList, const bool bIgnoreDestroyedEntities)
{
    pxList->StartIteration();
    m_pxList = pxList;
    m_pxNode = NULL;
    m_bIgnoreDestroyedEntities = bIgnoreDestroyedEntities;
    Restart();
}





// match: 0x00D74790
template <typename T>
Asura_Classified_List_It<T>::~Asura_Classified_List_It()
{
    m_pxList->FinishIteration();
}
// match: 0x00D747F0
template <typename T>
T *Asura_Classified_List_It<T>::GetCurrent() const
{
    ASURA_ASSERT(m_pxNode, "Asura_Classified_List_It::GetCurrent - you must check Done() before calling this");
    return m_pxNode->m_pxObject;
}

// match: 0x00D748A0
template <typename T>
void Asura_Classified_List_It<T>::Next()
{
    ASURA_ASSERT(m_pxNode, "Asura_Classified_List_It::Next - you must check Done() before calling this");
    do {
        m_pxNode = m_pxNode->m_pxNext;
    } while ((m_pxNode != NULL) && (m_pxNode->m_usIsDeleted || (m_bIgnoreDestroyedEntities && m_pxNode->m_pxObject->IsDestroyed())));
}

// match: 0x00D749C0
template <typename T>
bool Asura_Classified_List_It<T>::Done() const
{
    return m_pxNode == NULL;
}
// match: 0x00D755C0
template <typename T>
void Asura_Classified_List_It<T>::Restart()
{
    m_pxNode = m_pxList->m_pxClassifiedList;
    while ((m_pxNode != NULL) && (m_pxNode->m_usIsDeleted || (m_bIgnoreDestroyedEntities && m_pxNode->m_pxObject->IsDestroyed()))) {
        m_pxNode = m_pxNode->m_pxNext;
    }
}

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

// match: 0x00D8BE20
template <typename T> Asura_Classified_List_Const_It<T>::Asura_Classified_List_Const_It(const Asura_Classified_List<T> *pxList, const bool bIgnoreDestroyedEntities) : Asura_Classified_List_It<T>(pxList, bIgnoreDestroyedEntities)
{ }




// match: 0x00D8BE80
template <typename T> const T *Asura_Classified_List_Const_It<T>::GetCurrent() const { return Asura_Classified_List_It<T>::GetCurrent(); }
