#pragma once








































template <class T>
class Asura_LinkList;

template <class T>
class Asura_ListElt {
    friend class Asura_LinkList<T>;
public:
    Asura_ListElt(const T &xNew, Asura_ListElt<T> *pxNext, Asura_ListElt<T> *pxPrev)
        : m_pxNext(pxNext), m_pxPrev(pxPrev), m_xData(xNew)
    {
        if (m_pxNext) m_pxNext->m_pxPrev = this;
        if (m_pxPrev) m_pxPrev->m_pxNext = this;
    }
    Asura_ListElt<T> *Next() const { return m_pxNext; }
    Asura_ListElt<T> *Prev() const { return m_pxPrev; }

    T &Data() { return m_xData; }
    const T &Data() const { return m_xData; }

    void SetData(const T &xData) { m_xData = xData; }

private:
    ~Asura_ListElt() {}
    Asura_ListElt<T> &operator=(const Asura_ListElt<T> &);




    void SetNext(Asura_ListElt<T> *pxNext)
    {
        m_pxNext = pxNext;
        if (m_pxNext) m_pxNext->m_pxPrev = this;
    }
    void SetPrev(Asura_ListElt<T> *pxPrev)
    {
        m_pxPrev = pxPrev;
        if (m_pxPrev) m_pxPrev->m_pxNext = this;
    }

    Asura_ListElt<T> *m_pxNext;
    Asura_ListElt<T> *m_pxPrev;
    T m_xData;
};

















template <class T>
class Asura_LinkList {
public:
    Asura_LinkList()
        : m_pxFront(0), m_pxBack(0), m_uSize(0)
    {
    }
    Asura_LinkList(const Asura_LinkList<T> &);







    ~Asura_LinkList()
    {
        Clear();
    }
    static unsigned int GetMemoryElementSize() { return sizeof(Asura_ListElt<T>); }
    static void SetMemorySupplyFunction(void *(__cdecl *pMemSupplyFuncPtr)()) { s_pMemSupplyFuncPtr = pMemSupplyFuncPtr; }
    static void SetMemoryReturnFunction(void (__cdecl *pMemReturnFuncPtr)(void *)) { s_pMemReturnFuncPtr = pMemReturnFuncPtr; }





    void Clear()
    {
        Asura_ListElt<T> *pxNextElt;
        for (Asura_ListElt<T> *pxElt = m_pxFront; pxElt; pxElt = pxNextElt)
        {
            pxNextElt = pxElt->m_pxNext;
            s_pMemReturnFuncPtr ? s_pMemReturnFuncPtr(pxElt) : delete pxElt;
        }
        m_pxBack = 0;
        m_pxFront = 0;
        m_uSize = 0;
    }




















    Asura_ListElt<T> *Push_Back(const T &xNew) { return PushBack(xNew); }
    Asura_ListElt<T> *PushBack(const T &xNew)
    {
        m_uSize++;
        if (s_pMemSupplyFuncPtr)
        {
            Asura_ListElt<T> *pxNew = static_cast<Asura_ListElt<T> *>(s_pMemSupplyFuncPtr());
            pxNew->SetPrev(m_pxBack);
            pxNew->SetNext(0);
            pxNew->SetData(xNew);
            m_pxBack = pxNew;
        }
        else
        {
            m_pxBack = new Asura_ListElt<T>(xNew, 0, m_pxBack);
        }
        if (!m_pxFront) m_pxFront = m_pxBack;
        return m_pxBack;
    }

    Asura_ListElt<T> *Front() const { return m_pxFront; }
    Asura_ListElt<T> *Back() const { return m_pxBack; }
    bool Remove(const T &);
    bool Remove(Asura_ListElt<T> *);

    unsigned int Size() const { return m_uSize; }
    Asura_LinkList<T> &operator=(const Asura_LinkList<T> &);

private:
    Asura_ListElt<T> *m_pxFront;
    Asura_ListElt<T> *m_pxBack;
    unsigned int m_uSize;
    static void *(__cdecl *s_pMemSupplyFuncPtr)();
    static void (__cdecl *s_pMemReturnFuncPtr)(void *);
};

template <class T>
void *(__cdecl *Asura_LinkList<T>::s_pMemSupplyFuncPtr)() = 0;

template <class T>
void (__cdecl *Asura_LinkList<T>::s_pMemReturnFuncPtr)(void *) = 0;

template <class T>
class Asura_LinkList_ConstIt {
public:
    Asura_LinkList_ConstIt(const Asura_LinkList<T> *pxList, const Asura_ListElt<T> *pxStart = NULL)
        : m_pxList(pxList)
    {
        if (pxStart == NULL) {
            Restart();
        } else {
            m_pxCurrentNode = pxStart;
        }
    }

    // match: 0x013BB6C0
    Asura_LinkList_ConstIt(const Asura_LinkList<T> &xList, const Asura_ListElt<T> *pxStart = NULL)
        : m_pxList(&xList)
    {
        if (pxStart == NULL) {
            Restart();
        } else {
            m_pxCurrentNode = pxStart;
        }
    }

    // match: 0x013BB740
    const T *GetCurrent() const
    {
        return &m_pxCurrentNode->Data();
    }

    const Asura_ListElt<T> *GetCurrentNode() const
    {
        return m_pxCurrentNode;
    }

    // match: 0x013BB7A0
    // stop: target has unreachable Next() call after break in while loop under -W4 -WX (112 vs 114 bytes)
    void Next()
    {
        if (m_pxCurrentNode == NULL) {
            m_pxCurrentNode = m_pxList->Front();
        } else {
            m_pxCurrentNode = m_pxCurrentNode->Next();
        }
        while (m_pxCurrentNode != NULL) {
            break;
        }
    }

    // match: 0x013BB830
    bool Done() const
    {
        return m_pxCurrentNode == NULL;
    }

    // match: 0x013BBE10
    void Restart()
    {
        m_pxCurrentNode = NULL;
        Next();
    }

private:
    const Asura_LinkList<T> *m_pxList;
    const Asura_ListElt<T> *m_pxCurrentNode;
};
