#pragma once
#include "Physics/Constraints/Asura_Physics_Constraint.h"





















// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_Physics_Constraint_ListNode {
public:
    typedef Asura_Physics_Constraint_ListNode<T> ThisType;
    typedef T DataType;



    // match: 0x0112FD50
    Asura_Physics_Constraint_ListNode(const T &xData) : m_xData(xData), m_pxNext(NULL), m_pxPrev(NULL) {}
    // match: 0x0112EE80
    T &GetData() { return m_xData; }
    Asura_Physics_Constraint_ListNode<T> *GetNext() { return m_pxNext; } // match: 0x0112EEC0
    Asura_Physics_Constraint_ListNode<T> *GetPrev() { return m_pxPrev; } // match: 0x0112FDB0
    // match: 0x0112FDF0
    void SetNext(Asura_Physics_Constraint_ListNode<T> *const pxNext) { m_pxNext = pxNext; }
    void SetPrev(Asura_Physics_Constraint_ListNode<T> *const pxPrev) { m_pxPrev = pxPrev; } // match: 0x0112FE40
private:
    /* 0x0000 */ T m_xData;
    /* 0x00D0 */ Asura_Physics_Constraint_ListNode<T> *m_pxNext;
    /* 0x00D4 */ Asura_Physics_Constraint_ListNode<T> *m_pxPrev;
};





// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_Physics_Constraint_List {
public:
    typedef Asura_Physics_Constraint_ListNode<T> NodeType;
    typedef T DataType;
    Asura_Physics_Constraint_List();
    Asura_Physics_Constraint_List(const Asura_Physics_Constraint_List<T> &);
    ~Asura_Physics_Constraint_List();
    Asura_Physics_Constraint_List<T> &operator=(const Asura_Physics_Constraint_List<T> &);
    // match: 0x01139490
    Asura_Physics_Constraint_ListNode<T> *GetFirstNode() { return m_pxFirstNode; }
    Asura_Physics_Constraint_ListNode<T> *GetLastNode();
    Asura_Physics_Constraint_ListNode<T> *PushFront(const T &);
    Asura_Physics_Constraint_ListNode<T> *PushBack(const T &);
    void Erase(Asura_Physics_Constraint_ListNode<T> *const);
    Asura_Physics_Constraint_ListNode<T> *Find(Asura_Physics_Constraint_ListNode<T> *const);
    bool Contains(Asura_Physics_Constraint_ListNode<T> *const);
    void Clear();






    // match: 0x0112E760
    bool IsEmpty() const { return m_pxFirstNode == NULL; }
private:
    /* 0x0000 */ Asura_Physics_Constraint_ListNode<T> *m_pxFirstNode;
    /* 0x0004 */ Asura_Physics_Constraint_ListNode<T> *m_pxLastNode;
};






// match: 0x0112F8A0
template <typename T>
Asura_Physics_Constraint_List<T>::Asura_Physics_Constraint_List() : m_pxFirstNode(NULL), m_pxLastNode(NULL) {}











// match: 0x0112F8F0
template <typename T>
Asura_Physics_Constraint_List<T>::~Asura_Physics_Constraint_List() {
    Clear();
}
















// match: 0x0112F940
template <typename T>
Asura_Physics_Constraint_ListNode<T> *Asura_Physics_Constraint_List<T>::PushFront(const T &xData) {
    Asura_Physics_Constraint_ListNode<T> *const pxNode = new Asura_Physics_Constraint_ListNode<T>(xData);

    if (pxNode) {

        if (m_pxFirstNode) {

            m_pxFirstNode->SetPrev(pxNode);

        } else {

            m_pxLastNode = pxNode;
        }

        pxNode->SetNext(m_pxFirstNode);
        pxNode->SetPrev(NULL);

        m_pxFirstNode = pxNode;
    }

    return pxNode;
}




























// match: 0x0112FA50
template <typename T>
void Asura_Physics_Constraint_List<T>::Erase(Asura_Physics_Constraint_ListNode<T> *const pxNode) {
    if (pxNode) {

        const bool bIsInList = Contains(pxNode);

        ASURA_ASSERT(bIsInList, "Attempting to erase element that is not in this list");

        if (bIsInList) {

            if (pxNode->GetPrev()) pxNode->GetPrev()->SetNext(pxNode->GetNext());
            if (pxNode->GetNext()) pxNode->GetNext()->SetPrev(pxNode->GetPrev());

            if (pxNode == m_pxFirstNode) {

                m_pxFirstNode = pxNode->GetNext();
            }

            if (pxNode == m_pxLastNode) {

                m_pxLastNode = pxNode->GetPrev();
            }

            delete pxNode;
        }
    }
}
// match: 0x0112FEF0
template <typename T>
Asura_Physics_Constraint_ListNode<T> *Asura_Physics_Constraint_List<T>::Find(Asura_Physics_Constraint_ListNode<T> *const pxNode) {
    Asura_Physics_Constraint_ListNode<T> *pxItr;
    for (pxItr = m_pxFirstNode; pxItr && pxItr != pxNode; pxItr = pxItr->GetNext()) {
    }
    return pxItr;
}



// match: 0x0112FE90
template <typename T>
bool Asura_Physics_Constraint_List<T>::Contains(Asura_Physics_Constraint_ListNode<T> *const pxNode) {
    return Find(pxNode) != NULL;
}

// match: 0x0112FBE0
template <typename T>
void Asura_Physics_Constraint_List<T>::Clear() {

    while (m_pxFirstNode) {

        Asura_Physics_Constraint_ListNode<T> *pxNext = m_pxFirstNode->GetNext();
        delete m_pxFirstNode;
        m_pxFirstNode = pxNext;
    }

    m_pxLastNode = NULL;

    ASURA_ASSERT(!m_pxFirstNode && !m_pxLastNode, "Linked list should be empty");
}
