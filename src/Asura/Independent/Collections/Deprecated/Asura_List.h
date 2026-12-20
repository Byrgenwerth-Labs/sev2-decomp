#pragma once

template<class T>
class Asura_List_Node {
public:
    T *m_pxObject;
    Asura_List_Node *m_pxPrev;
    Asura_List_Node *m_pxNext;
};

template<class T>
class Asura_List {
public:
    Asura_List();
    ~Asura_List();
    static unsigned int GetMemoryElementSize();
    static void SetMemorySupplyFunction(void *(__cdecl *)());
    static void SetMemoryReturnFunction(void (__cdecl *)(void *));
    void AddToList(T *, const bool);
    void PushHead(T *);
    void PushTail(T *);
    void InsertInList(T *, int (__cdecl *)(const T &, const T &));
    bool RemoveFromListIfPresent(T *);
    void RemoveFromList(T *);
    T *FindObject(T *);
    const T *GetHeadObject() const;
    T *GetHeadObject();
    const T *GetTailObject() const;
    T *GetTailObject();
    T *PopHeadObject();
    T *PopTailObject();
    void ClearList();
    bool IsEmpty() const;
    int GetNumEntries() const;
    T *GetEntryByIndex(int);
    const T *GetEntryByIndex(int) const;
protected:
    void RemoveNodeFromList(Asura_List_Node<T> *);
    Asura_List_Node<T> *m_pxHead;
    Asura_List_Node<T> *m_pxTail;
    int m_iNumEntries;
    static void *(__cdecl *s_pMemSupplyFuncPtr)();
    static void (__cdecl *s_pMemReturnFuncPtr)(void *);
};





















template<class T> class Asura_List_It;
template<class T> class Asura_List_ConstIt;

// match: 0x0121FE50
template<class T>
inline Asura_List<T>::Asura_List()
    : m_pxHead(NULL), m_pxTail(NULL), m_iNumEntries(0)
{
}
// match: 0x01220050
template<class T>
inline Asura_List<T>::~Asura_List() {
    ClearList();
}
