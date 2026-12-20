#pragma once

template <typename T> class Asura_HashTable_Node;

// pdbx: class template (6 instances in PDB)
template <typename T>
class Asura_HashTable {
public:
    typedef Asura_HashTable_Node<T> Node;
    Asura_HashTable(unsigned int, void *);
private:
    Asura_HashTable(const Asura_HashTable<T> &);
public:
    ~Asura_HashTable();
    static unsigned int GetMemoryElementSize();
    static void SetMemorySupplyFunction(void *(__cdecl *)());
    static void SetMemoryReturnFunction(void (__cdecl *)(void *));
    void AddObject(T *);
    T *AddUniqueObject(T *, bool);
    T *FindObject(const T &);
    const T *FindObject(const T &) const;
    T *FindObjectByHashID(const unsigned int);
    const T *FindObjectByHashID(const unsigned int) const;
    T *RemoveObject(const T &);
    T *RemoveObjectByHashID(const unsigned int);
    void Clear();
    bool IsEmpty() const;
    int GetNumEntries() const;
    unsigned int GetTableSize() const;
protected:
    unsigned int GetRowForHashID(const unsigned int) const;
    unsigned int GetRow(const T *) const;
    void ClearRow(const unsigned int);
    void FreeNode(Asura_HashTable_Node<T> *);
    void RemoveNodeFromRow(Asura_HashTable_Node<T> *, unsigned int);
    Asura_HashTable_Node<T> *FindNode(const T &) const;
    Asura_HashTable_Node<T> *FindNodeByHashID(const unsigned int) const;
private:
    Asura_HashTable<T> &operator=(const Asura_HashTable<T> &);
protected:
    /* 0x0000 */ Asura_HashTable_Node<T> **m_ppxHead;
    /* 0x0004 */ bool m_bAllocatedHeadPtrArray;
    /* 0x0008 */ unsigned int m_uTableMask;
    /* 0x000C */ int m_iNumEntries;
    static void *(__cdecl *s_pMemSupplyFuncPtr)();
    static void (__cdecl *s_pMemReturnFuncPtr)(void *);
};

// pdbx: class template (5 instances in PDB)
template <typename T>
class Asura_HashTable_It {
public:
    Asura_HashTable_It(Asura_HashTable<T> *);
    Asura_HashTable_It(Asura_HashTable<T> &);
    T *GetCurrent() const;
    unsigned int GetCurrentHashID() const;
    void DeleteCurrent();
    void Next();
    bool Done() const;
    void Restart();
private:
    /* 0x0000 */ Asura_HashTable<T> *m_pxTable;
    /* 0x0004 */ Asura_HashTable_Node<T> *m_pxCurrentNode;
    /* 0x0008 */ unsigned int m_uCurrentRow;
};

// guess: Asura_HashTable_Node: read by 5 modules; narrowest common header (426 readers)
// pdbx: class template (6 instances in PDB)
template <typename T>
class Asura_HashTable_Node {
public:
    /* 0x0000 */ T *m_pxObject;
    /* 0x0004 */ Asura_HashTable_Node<T> *m_pxPrev;
    /* 0x0008 */ Asura_HashTable_Node<T> *m_pxNext;
};

// pdbx: class templates owned here that were not generalised:
//   Asura_HashTable_ConstIt (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
