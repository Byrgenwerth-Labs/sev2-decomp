#pragma once

template <typename T> class Asura_Physics_Constraint_ListNode;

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
    bool IsEmpty() const;
private:
    /* 0x0000 */ Asura_Physics_Constraint_ListNode<T> *m_pxFirstNode;
    /* 0x0004 */ Asura_Physics_Constraint_ListNode<T> *m_pxLastNode;
};

// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_Physics_Constraint_ListNode {
public:
    typedef Asura_Physics_Constraint_ListNode<T> ThisType;
    typedef T DataType;
    Asura_Physics_Constraint_ListNode(const T &);
    T &GetData();
    Asura_Physics_Constraint_ListNode<T> *GetNext();
    Asura_Physics_Constraint_ListNode<T> *GetPrev();
    void SetNext(Asura_Physics_Constraint_ListNode<T> *const);
    void SetPrev(Asura_Physics_Constraint_ListNode<T> *const);
private:
    /* 0x0000 */ T m_xData;
    /* 0x00D0 */ Asura_Physics_Constraint_ListNode<T> *m_pxNext;
    /* 0x00D4 */ Asura_Physics_Constraint_ListNode<T> *m_pxPrev;
};
