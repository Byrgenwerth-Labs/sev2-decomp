#pragma once

template<class T>
class Asura_List_Node {
public:
    T *m_pxObject;
    Asura_List_Node *m_pxPrev;
    Asura_List_Node *m_pxNext;
};

template<class T> class Asura_List_It;
template<class T> class Asura_List_ReverseIt;
template<class T> class Asura_List_ConstIt;
template<class T>
class Asura_List {
    friend class Asura_List_It<T>;
    friend class Asura_List_ReverseIt<T>;
    friend class Asura_List_ConstIt<T>;
public:
















































    // match: 0x013F5300
    Asura_List()
        : m_pxHead(NULL),
          m_pxTail(NULL),
          m_iNumEntries(0)
    {
    }
    // match: 0x013F5360
    ~Asura_List()
    {
        ClearList();
    }
    // match: 0x00CD7AF0
    static unsigned int GetMemoryElementSize() { return sizeof(Asura_List_Node<T>); }
    // match: 0x00CD67D0
    static void SetMemorySupplyFunction(void *(__cdecl *pMemSupplyFuncPtr)()) { s_pMemSupplyFuncPtr = pMemSupplyFuncPtr; }
    // match: 0x00CD6810
    static void SetMemoryReturnFunction(void (__cdecl *pMemReturnFuncPtr)(void *)) { s_pMemReturnFuncPtr = pMemReturnFuncPtr; }



    // match: 0x013F53B0
    void AddToList(T *pxObject, const bool bAddToHead)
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

    // match: 0x00CD69C0
    void PushHead(T *pxObject) { AddToList(pxObject, true); }


    // match: 0x011A7680
    void PushTail(T *pxObject)
    {
        AddToList(pxObject, false);
    }



    // match: 0x00CD6A20
    void InsertInList(T *pxObject, int (__cdecl *pfnComparison)(const T &, const T &))
    {
        ++m_iNumEntries;

        Asura_List_Node<T> *pxNewNode = NULL;
        if (s_pMemSupplyFuncPtr == NULL) {

            pxNewNode = new Asura_List_Node<T>;

        } else {

            pxNewNode = static_cast<Asura_List_Node<T> *>(s_pMemSupplyFuncPtr());
        }

        pxNewNode->m_pxObject = pxObject;
        pxNewNode->m_pxNext = NULL;
        pxNewNode->m_pxPrev = NULL;

        Asura_List_Node<T> *pxNode = m_pxHead;

        while (pxNode != NULL) {

            if (pfnComparison(*pxNewNode->m_pxObject, *pxNode->m_pxObject) <= 0) {
                pxNewNode->m_pxPrev = pxNode->m_pxPrev;
                pxNewNode->m_pxNext = pxNode;
                if (pxNode->m_pxPrev != NULL) {
                    pxNode->m_pxPrev->m_pxNext = pxNewNode;
                }
                pxNode->m_pxPrev = pxNewNode;
                if (pxNode == m_pxHead) {
                    m_pxHead = pxNewNode;
                }
                return;
            } else {
                if (pxNode->m_pxNext == NULL || pfnComparison(*pxNewNode->m_pxObject, *pxNode->m_pxNext->m_pxObject) <= 0) {
                    pxNewNode->m_pxPrev = pxNode;
                    pxNewNode->m_pxNext = pxNode->m_pxNext;
                    if (pxNode->m_pxNext != NULL) {
                        pxNode->m_pxNext->m_pxPrev = pxNewNode;
                    } else {
                        m_pxTail = pxNewNode;
                    }
                    pxNode->m_pxNext = pxNewNode;
                    return;
                }
            }
            pxNode = pxNode->m_pxNext;
        }
        m_pxHead = pxNewNode;
        m_pxTail = pxNewNode;
    }























    // match: 0x00FF3CD0
    bool RemoveFromListIfPresent(T *pxObject)
    {
        Asura_List_Node<T> *pxNode = m_pxHead;

        while (pxNode != NULL) {

            if (pxNode->m_pxObject == pxObject) {

                RemoveNodeFromList(pxNode);
                return true;
            }

            pxNode = pxNode->m_pxNext;
        }

        return false;
    }
    // match: 0x00FF32B0
    void RemoveFromList(T *pxObject)
    {



        bool bFound = RemoveFromListIfPresent(pxObject);

        ASURA_ASSERT(bFound, "Asura_List<T>::RemoveFromList - Node not found");
    }
    // match: 0x00FF3370
    T *FindObject(T *pxObject)
    {
        Asura_List_Node<T> *pxNode = m_pxHead;

        while (pxNode != NULL) {

            if (pxNode->m_pxObject == pxObject) {

                return pxNode->m_pxObject;
            }

            pxNode = pxNode->m_pxNext;
        }

        return NULL;
    }
    // match: 0x013F5520
    T *GetHeadObject() { return m_pxHead == NULL ? NULL : m_pxHead->m_pxObject; }

    // match: 0x00FF3450
    const T *GetHeadObject() const { return m_pxHead == NULL ? NULL : m_pxHead->m_pxObject; }
    const T *GetTailObject() const;
    // match: 0x00FF34C0
    T *PopHeadObject()
    {
        if (m_pxHead == NULL) {

            return NULL;
        }

        Asura_List_Node<T> *pxNode = m_pxHead;
        T *pxObject = pxNode->m_pxObject;

        if (pxNode->m_pxNext != NULL) {

            pxNode->m_pxNext->m_pxPrev = pxNode->m_pxPrev;
            m_pxHead = pxNode->m_pxNext;

        } else {

            m_pxHead = NULL;
            m_pxTail = NULL;
        }

        if (s_pMemReturnFuncPtr == NULL) {

            delete pxNode;

        } else {

            s_pMemReturnFuncPtr(pxNode);
        }

        --m_iNumEntries;

        return pxObject;
    }
    T *GetTailObject();
    // match: 0x01882640
    T *PopTailObject() {
        if (m_pxTail == NULL) {

            return NULL;
        }

        Asura_List_Node<T> *pxNode = m_pxTail;
        T *pxObject = pxNode->m_pxObject;

        if (pxNode->m_pxPrev != NULL) {

            pxNode->m_pxPrev->m_pxNext = pxNode->m_pxNext;
            m_pxTail = pxNode->m_pxPrev;

        } else {

            m_pxHead = NULL;
            m_pxTail = NULL;
        }

        if (s_pMemReturnFuncPtr == NULL) {

            delete pxNode;

        } else {

            s_pMemReturnFuncPtr(pxNode);
        }

        --m_iNumEntries;

        return pxObject;
    }
    // match: 0x013F5960
    void ClearList()
    {
        Asura_List_Node<T> *pxNode = m_pxHead;

        while (pxNode) {

            Asura_List_Node<T> *pxToDelete = pxNode;

            pxNode = pxNode->m_pxNext;

            if (!s_pMemReturnFuncPtr) {

                delete pxToDelete;

            } else {

                s_pMemReturnFuncPtr(pxToDelete);
            }
        }

        m_pxHead = NULL;
        m_pxTail = NULL;

        m_iNumEntries = 0;
    }
    // match: 0x01419390
    bool IsEmpty() const
    {
        return m_pxHead == NULL;
    }
    // match: 0x013F5590
    int GetNumEntries() const { return m_iNumEntries; }
    // match: 0x00E046F0
    T *GetEntryByIndex(int iIndex) { if (iIndex < 0 || iIndex >= m_iNumEntries) { return NULL; } Asura_List_Node<T> *pxCurNode = m_pxHead; while (iIndex--) { pxCurNode = pxCurNode->m_pxNext; } return pxCurNode->m_pxObject; }
    const T *GetEntryByIndex(int) const;
protected:
    void RemoveNodeFromList(Asura_List_Node<T> *);
    Asura_List_Node<T> *m_pxHead;
    Asura_List_Node<T> *m_pxTail;
    int m_iNumEntries;
    static void *(__cdecl *s_pMemSupplyFuncPtr)();
    static void (__cdecl *s_pMemReturnFuncPtr)(void *);
};
template<class T> void *(__cdecl *Asura_List<T>::s_pMemSupplyFuncPtr)() = NULL; // data: 0x01A489A8, 0x01B7BEC8, 0x01BA2F20, 0x01BA3330, 0x01BACFE4, 0x01BCEDA8, 0x01BE97BC, 0x01BE97C8, 0x01BE97D0, 0x01BF1BBC, 0x01E61074, 0x01E61518, 0x01E617F8, 0x01E61804, 0x01E618B4, 0x01E6191C, 0x01E61BF4, 0x01E61C00, 0x01E61F08, 0x01E64134, 0x01E65EC0, 0x01E6A5C0, 0x01E6A5C8, 0x01E6A5D0, 0x01E6B128, 0x01E6B13C, 0x01E6B2DC
template<class T> void (__cdecl *Asura_List<T>::s_pMemReturnFuncPtr)(void *) = NULL; // data: 0x01A489B0, 0x01B7BECC, 0x01BA2F28, 0x01BA333C, 0x01BACFEC, 0x01BCEDB0, 0x01BE97C4, 0x01BE97CC, 0x01BE97D8, 0x01BF1BC0, 0x01E6107C, 0x01E6151C, 0x01E617FC, 0x01E61800, 0x01E6180C, 0x01E618BC, 0x01E61924, 0x01E61BFC, 0x01E61C04, 0x01E61DE0, 0x01E61F00, 0x01E62684, 0x01E64130, 0x01E65EC8, 0x01E6A5C4, 0x01E6A5CC, 0x01E6B12C, 0x01E6B2E8













// match: 0x018874E0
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


// match: 0x0166ABC0
template<class T>
inline const T *Asura_List<T>::GetEntryByIndex(int iIndex) const
{
    if (iIndex < 0 || iIndex >= m_iNumEntries) {
        return NULL;
    }
    const Asura_List_Node<T> *pxCurNode = m_pxHead;
    while (iIndex--) {
        pxCurNode = pxCurNode->m_pxNext;
    }
    return pxCurNode->m_pxObject;
}




template<class T>
class Asura_List_It {
public:
    // match: 0x014120C0
    Asura_List_It(Asura_List<T> &xList)
    {

        m_pxList = &xList;
        Restart();
    }
    // match: 0x013F57B0
    Asura_List_It(Asura_List<T> *pxList) {

        ASURA_ASSERT(pxList, "");
        m_pxList = pxList;
        Restart();
    }

    // match: 0x013F5870
    T *GetCurrent() const
    {
        return m_pxCurrentNode->m_pxObject;
    }

    // match: 0x018873B0
    void DeleteCurrent()
    {
        if (m_pxCurrentNode) {

            Asura_List_Node<T> *pxToDelete = m_pxCurrentNode;
            Next();


            m_pxList->RemoveNodeFromList(pxToDelete);
        }
    }

    // match: 0x013F58B0
    void Next()
    {
        if (m_pxCurrentNode) {

            m_pxCurrentNode = m_pxCurrentNode->m_pxNext;
        }
    }

    // match: 0x013F5910
    bool Done() const
    {
        return m_pxCurrentNode == NULL;
    }

    // match: 0x013F5A40
    void Restart()
    {
        m_pxCurrentNode = m_pxList->m_pxHead;
    }

private:
    Asura_List<T> *m_pxList;
    Asura_List_Node<T> *m_pxCurrentNode;
};





template<class T>
class Asura_List_ConstIt {
public:
    // match: 0x01412210
    Asura_List_ConstIt(const Asura_List<T> &xList)
    {

        m_pxList = &xList;
        Restart();
    }

    // match: 0x00CD6FF0
    Asura_List_ConstIt(const Asura_List<T> *pxList)
    {

        ASURA_ASSERT(pxList, "");
        m_pxList = pxList;
        Restart();
    }

    // match: 0x01412270
    const T *GetCurrent() const
    {
        return m_pxCurrentNode->m_pxObject;
    }

    // match: 0x014122B0
    void Next()
    {
        if (m_pxCurrentNode) {

            m_pxCurrentNode = m_pxCurrentNode->m_pxNext;
        }
    }

    // match: 0x01412310
    bool Done() const
    {
        return m_pxCurrentNode == NULL;
    }

    // match: 0x01412820
    void Restart()
    {
        m_pxCurrentNode = m_pxList->m_pxHead;
    }

private:
    const Asura_List<T> *m_pxList;
    const Asura_List_Node<T> *m_pxCurrentNode;
};








template<class T>
class Asura_List_ReverseIt {
public:
    // match: 0x0140A360
    Asura_List_ReverseIt(Asura_List<T> &xList)
    {

        m_pxList = &xList;
        Restart();
    }
    // match: 0x013F55D0
    Asura_List_ReverseIt(Asura_List<T> *pxList) {

        ASURA_ASSERT(pxList, "");
        m_pxList = pxList;
        Restart();
    }

    // match: 0x013F5690
    T *GetCurrent() const
    {
        return m_pxCurrentNode->m_pxObject;
    }

    // match: 0x0140A400
    void DeleteCurrent()
    {
        if (m_pxCurrentNode) {

            Asura_List_Node<T> *pxToDelete = m_pxCurrentNode;
            Next();


            m_pxList->RemoveNodeFromList(pxToDelete);
        }
    }

    // match: 0x013F56D0
    void Next()
    {
        // RULE-EXCEPTION: R14, the PDB records ReEnterLoop at the step to m_pxPrev.
        if (m_pxCurrentNode) {
            goto ReEnterLoop;
        }


        m_pxCurrentNode = m_pxList->m_pxTail;

        while (m_pxCurrentNode) {
            break;



        ReEnterLoop:
            m_pxCurrentNode = m_pxCurrentNode->m_pxPrev;
        }
    }

    // match: 0x0140A500
    bool Done() const
    {
        return m_pxCurrentNode == NULL;
    }

    // match: 0x013F5750
    void Restart()
    {
        m_pxCurrentNode = NULL;
        Next();
    }

private:
    Asura_List<T> *m_pxList;
    Asura_List_Node<T> *m_pxCurrentNode;
};
