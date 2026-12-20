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
    template<class U> friend class Asura_List_It;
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

template<class T>
void *(__cdecl *Asura_List<T>::s_pMemSupplyFuncPtr)() = NULL;

template<class T>
void (__cdecl *Asura_List<T>::s_pMemReturnFuncPtr)(void *) = NULL;


















template<class T>
inline Asura_List<T>::Asura_List()
    : m_pxHead(NULL), m_pxTail(NULL), m_iNumEntries(0)
{
}














template<class T>
inline void Asura_List<T>::AddToList(T *pxObject, const bool bAddToHead)
{
    Asura_List_Node<T> *pxNewNode = NULL;
    if (!s_pMemSupplyFuncPtr) {

        pxNewNode = new Asura_List_Node<T>;

    } else {

        pxNewNode = static_cast<Asura_List_Node<T> *>(s_pMemSupplyFuncPtr());
    }

    pxNewNode->m_pxObject = pxObject;

    if (bAddToHead) {

        pxNewNode->m_pxNext = m_pxHead;
        pxNewNode->m_pxPrev = NULL;

        if (pxNewNode->m_pxNext) {

            pxNewNode->m_pxNext->m_pxPrev = pxNewNode;

        } else {

            m_pxTail = pxNewNode;
        }

        m_pxHead = pxNewNode;

    } else {

        pxNewNode->m_pxNext = NULL;
        pxNewNode->m_pxPrev = m_pxTail;

        if (pxNewNode->m_pxPrev) {

            pxNewNode->m_pxPrev->m_pxNext = pxNewNode;

        } else {

            m_pxHead = pxNewNode;
        }

        m_pxTail = pxNewNode;
    }

    ++m_iNumEntries;
}













































































































































































































































































template<class T>
inline void Asura_List<T>::RemoveNodeFromList(Asura_List_Node<T> *pxNode)
{
    if (pxNode) {

        if (pxNode->m_pxNext) {

            pxNode->m_pxNext->m_pxPrev = pxNode->m_pxPrev;

        } else {

            m_pxTail = pxNode->m_pxPrev;
        }
        if (pxNode->m_pxPrev) {

            pxNode->m_pxPrev->m_pxNext = pxNode->m_pxNext;

        } else {

            m_pxHead = pxNode->m_pxNext;
        }

        if (!s_pMemReturnFuncPtr) {

            delete pxNode;

        } else {

            s_pMemReturnFuncPtr(pxNode);
        }

        --m_iNumEntries;
    }
}

template<class T>
class Asura_List_It {
public:
    Asura_List_It(Asura_List<T> *);
    Asura_List_It(Asura_List<T> &);
    T *GetCurrent() const;
    void DeleteCurrent();
    void Next();
    bool Done() const;
    void Restart();
private:
    Asura_List<T> *m_pxList;
    Asura_List_Node<T> *m_pxCurrentNode;
};













template<class T>
inline Asura_List_It<T>::Asura_List_It(Asura_List<T> *pxList)
{

    ASURA_ASSERT(pxList, "");
    m_pxList = pxList;
    Restart();
}

template<class T>
inline T *Asura_List_It<T>::GetCurrent() const
{
    return m_pxCurrentNode->m_pxObject;
}

template<class T>
inline void Asura_List_It<T>::DeleteCurrent()
{
    if (m_pxCurrentNode) {

        Asura_List_Node<T> *pxToDelete = m_pxCurrentNode;
        Next();


        m_pxList->RemoveNodeFromList(pxToDelete);
    }
}

template<class T>
inline void Asura_List_It<T>::Next()
{
    if (m_pxCurrentNode) {

        m_pxCurrentNode = m_pxCurrentNode->m_pxNext;
    }
}

template<class T>
inline bool Asura_List_It<T>::Done() const
{
    return m_pxCurrentNode == NULL;
}

template<class T>
inline void Asura_List_It<T>::Restart()
{
    m_pxCurrentNode = m_pxList->m_pxHead;
}
