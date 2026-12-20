#pragma once

template <typename T> class Asura_Classified_List;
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

// pdbx: class template (4 instances in PDB)
template <typename T>
class Asura_Classified_List_It {
public:
    Asura_Classified_List_It(const Asura_Classified_List<T> *, const bool);
    Asura_Classified_List_It(const Asura_Classified_List<T> &, const bool);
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

// pdbx: class templates owned here that were not generalised:
//   Asura_Classified_List (4 instances: contains overlapping data members (anonymous union))
