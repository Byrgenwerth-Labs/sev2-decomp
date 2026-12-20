#pragma once

template <typename T> class Asura_ListElt;

// pdbx: class template (21 instances in PDB)
template <typename T>
class Asura_LinkList {
public:
    Asura_LinkList();
    Asura_LinkList(const Asura_LinkList<T> &);
    ~Asura_LinkList();
    static unsigned int GetMemoryElementSize();
    static void SetMemorySupplyFunction(void *(__cdecl *)());
    static void SetMemoryReturnFunction(void (__cdecl *)(void *));
    void Clear();
    Asura_ListElt<T> *Push_Front(const T &);
    Asura_ListElt<T> *PushFront(const T &);
    Asura_ListElt<T> *Push_Back(const T &);
    Asura_ListElt<T> *PushBack(const T &);
    Asura_ListElt<T> *Front() const;
    Asura_ListElt<T> *Back() const;
    void PopFront();
    void PopBack();
    Asura_ListElt<T> *Find(const T &) const;
    Asura_ListElt<T> *FindByGuid(const unsigned int) const;
    Asura_ListElt<T> *FindByGuidPtrT(const unsigned int) const;
    Asura_ListElt<T> *operator[](unsigned int) const;
    bool Remove(const T &);
    bool Remove(Asura_ListElt<T> *);
    Asura_ListElt<T> *Insert(const T &, int (__cdecl *)(const T &, const T &));
    Asura_ListElt<T> *Insert_After(Asura_ListElt<T> *, const T &);
    Asura_ListElt<T> *InsertAfter(Asura_ListElt<T> *, const T &);
    Asura_ListElt<T> *Insert_Before(Asura_ListElt<T> *, const T &);
    Asura_ListElt<T> *InsertBefore(Asura_ListElt<T> *, const T &);
    unsigned int Size() const;
    Asura_LinkList<T> &operator=(const Asura_LinkList<T> &);
private:
    /* 0x0000 */ Asura_ListElt<T> *m_pxFront;
    /* 0x0004 */ Asura_ListElt<T> *m_pxBack;
    /* 0x0008 */ unsigned int m_uSize;
    static void *(__cdecl *s_pMemSupplyFuncPtr)();
    static void (__cdecl *s_pMemReturnFuncPtr)(void *);
};

// pdbx: class template (6 instances in PDB)
template <typename T>
class Asura_LinkList_ConstIt {
public:
    Asura_LinkList_ConstIt(const Asura_LinkList<T> &, const Asura_ListElt<T> *);
    Asura_LinkList_ConstIt(const Asura_LinkList<T> *, const Asura_ListElt<T> *);
    const T *GetCurrent() const;
    const Asura_ListElt<T> *GetCurrentNode() const;
    void Next();
    bool Done() const;
    void Restart();
private:
    /* 0x0000 */ const Asura_LinkList<T> *m_pxList;
    /* 0x0004 */ const Asura_ListElt<T> *m_pxCurrentNode;
};

// pdbx: class template (8 instances in PDB)
template <typename T>
class Asura_LinkList_It {
public:
    Asura_LinkList_It(Asura_LinkList<T> &, Asura_ListElt<T> *);
    Asura_LinkList_It(Asura_LinkList<T> *, Asura_ListElt<T> *);
    T *GetCurrent() const;
    Asura_ListElt<T> *GetCurrentNode() const;
    T *GetNext() const;
    void DeleteCurrent();
    void Next();
    bool Done() const;
    void Restart();
private:
    /* 0x0000 */ Asura_LinkList<T> *m_pxList;
    /* 0x0004 */ Asura_ListElt<T> *m_pxCurrentNode;
};

// pdbx: class template (21 instances in PDB)
template <typename T>
class Asura_ListElt {
public:
    Asura_ListElt();
    Asura_ListElt(const T &, Asura_ListElt<T> *, Asura_ListElt<T> *);
    Asura_ListElt<T> *Next() const;
    Asura_ListElt<T> *Prev() const;
    T &Data();
    const T &Data() const;
    void SetData(const T &);
private:
    ~Asura_ListElt();
    Asura_ListElt<T> &operator=(const Asura_ListElt<T> &);
    void SetNext(Asura_ListElt<T> *);
    void SetPrev(Asura_ListElt<T> *);
    /* 0x0000 */ Asura_ListElt<T> *m_pxNext;
    /* 0x0004 */ Asura_ListElt<T> *m_pxPrev;
    /* 0x0008 */ T m_xData;
};

// pdbx: class templates owned here that were not generalised:
//   Asura_LinkList_ReverseIt (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
