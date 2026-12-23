#pragma once





































template <class T>
class Asura_LinkList;
template <class T>
class Asura_ListElt {
    friend class Asura_LinkList<T>;
public:
    // match: 0x00B69D30
    Asura_ListElt(const T &xNew, Asura_ListElt<T> *pxNext, Asura_ListElt<T> *pxPrev) : m_pxNext(pxNext), m_pxPrev(pxPrev), m_xData(xNew)
    {
        if (m_pxNext) m_pxNext->m_pxPrev = this;
        if (m_pxPrev) m_pxPrev->m_pxNext = this;
    }
    Asura_ListElt();
    // match: 0x00B69780
    Asura_ListElt<T> *Next() const { return m_pxNext; }
    // match: 0x00B697C0
    Asura_ListElt<T> *Prev() const { return m_pxPrev; }
    // match: 0x00B696E0
    T &Data() { return m_xData; }
    // match: 0x00B69840
    const T &Data() const { return m_xData; }
    // match: 0x00B69E20
    void SetData(const T &xData) { m_xData = xData; }
private:
    // match: 0x00B69E80
    ~Asura_ListElt() {}
    Asura_ListElt<T> &operator=(const Asura_ListElt<T> &);
    // match: 0x00B69EE0
    void SetNext(Asura_ListElt<T> *pxNext)
    {
        m_pxNext = pxNext;
        if (m_pxNext) m_pxNext->m_pxPrev = this;
    }
    // match: 0x00B69F40
    void SetPrev(Asura_ListElt<T> *pxPrev) {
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

    // match: 0x00B6C2B0
    Asura_LinkList()
        : m_pxFront(0), m_pxBack(0), m_uSize(0)
    {
    }


    // match: 0x00DE3E50
    Asura_LinkList(const Asura_LinkList<T> &xRHS)
        : m_pxFront(0), m_pxBack(0), m_uSize(0)
    {
        operator=(xRHS);
    }
    // match: 0x00B6C310
    ~Asura_LinkList()
    {
        Clear();
    }




    // match: 0x00B68C70
    static unsigned int GetMemoryElementSize() { return sizeof(Asura_ListElt<T>); }
    static void SetMemorySupplyFunction(void *(__cdecl *pMemSupplyFuncPtr)()) { s_pMemSupplyFuncPtr = pMemSupplyFuncPtr; } // match: 0x00B68CB0
    static void SetMemoryReturnFunction(void (__cdecl *pMemReturnFuncPtr)(void *)) { s_pMemReturnFuncPtr = pMemReturnFuncPtr; } // match: 0x00B68CF0
    // match: 0x00B68970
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
    // match: 0x00DE4030
    Asura_ListElt<T> *Push_Front(const T &xNew) { return PushFront(xNew); }
    // match: 0x00B68D30
    Asura_ListElt<T> *PushFront(const T &xNew) {

        m_uSize++;
        if (s_pMemSupplyFuncPtr)
        {
            Asura_ListElt<T> *pxNew = static_cast<Asura_ListElt<T> *>(s_pMemSupplyFuncPtr());
            pxNew->SetPrev(0);
            pxNew->SetNext(m_pxFront);
            pxNew->SetData(xNew);
            m_pxFront = pxNew;
        }
        else
        {
            m_pxFront = new Asura_ListElt<T>(xNew, m_pxFront, 0);
        }
        if (!m_pxBack) m_pxBack = m_pxFront;
        return m_pxFront;
    }
    // match: 0x00DE4090
    Asura_ListElt<T> *Push_Back(const T &xNew) { return PushBack(xNew); }
    // match: 0x00B68E80
    Asura_ListElt<T> *PushBack(const T &xNew) {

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
    // match: 0x00B68FD0
    Asura_ListElt<T> *Front() const { return m_pxFront; }
    // match: 0x012EAA50
    void PopFront() { Remove(Front()); }
    // match: 0x00B68C10
    void PopBack() { Remove(Back()); }
    Asura_ListElt<T> *Back() const { return m_pxBack; } // match: 0x00B68BD0
    // match: 0x013BCBC0
    Asura_ListElt<T> *Find(const T &xToFind) const {

        for (Asura_ListElt<T> *pxElt = m_pxFront; pxElt != NULL; pxElt = pxElt->Next())
        {
            if (pxElt->Data() == xToFind)
            {
                return pxElt;
            }
        }
        return NULL;
    }


    // match: 0x00EBDBC0
    Asura_ListElt<T> *FindByGuid(const unsigned int uGuid) const {
        for (Asura_ListElt<T> *pxElt = m_pxFront; pxElt != NULL; pxElt = pxElt->Next())
        {
            if (pxElt->Data().GetGuid() == uGuid)
            {
                return pxElt;
            }
        }
        return NULL;
    }




    // match: 0x0168CD30
    Asura_ListElt<T> *FindByGuidPtrT(const unsigned int uGuid) const {
        for (Asura_ListElt<T> *pxElt = m_pxFront; pxElt; pxElt = pxElt->Next())
        {
            if (pxElt->Data()->GetGuid() == uGuid)
            {
                return pxElt;
            }
        }
        return NULL;
    }

    // match: 0x0180F8E0
    Asura_ListElt<T> *operator[](unsigned int u) const
    {
        for (Asura_ListElt<T> *pxElt = m_pxFront; pxElt != NULL; pxElt = pxElt->Next(), --u)
        {
            if (u == 0)
            {
                return pxElt;
            }
        }
        return NULL;
    }
    // match: 0x013BC960
    bool Remove(const T &xToRemove)
    {
        return Remove(Find(xToRemove));
    }
    // match: 0x013BC9D0
    bool Remove(Asura_ListElt<T> *pxToRemove)
    {
        if (pxToRemove != NULL)
        {
            --m_uSize;
            if (pxToRemove->m_pxNext != NULL)
            {
                pxToRemove->m_pxNext->m_pxPrev = pxToRemove->m_pxPrev;
            }
            else
            {
                m_pxBack = pxToRemove->m_pxPrev;
            }

            if (pxToRemove->m_pxPrev != NULL)
            {
                pxToRemove->m_pxPrev->m_pxNext = pxToRemove->m_pxNext;
            }
            else
            {
                m_pxFront = pxToRemove->m_pxNext;
            }

            s_pMemReturnFuncPtr ? s_pMemReturnFuncPtr(pxToRemove) : delete pxToRemove;

            return true;
        }
        else
        {
            return false;
        }
    }

    // match: 0x00FA1F70
    Asura_ListElt<T> *Insert(const T &xNew, int (__cdecl *pfnComparison)(const T &, const T &))
    {
        Asura_ListElt<T> *pxNode = Front();
        while (pxNode)
        {
            if (pfnComparison(xNew, pxNode->Data()) <= 0)
            {
                return InsertBefore(pxNode, xNew);
            }

            pxNode = pxNode->Next();
        }


        return PushBack(xNew);
    }
    // match: 0x012EAC60
    Asura_ListElt<T> *Insert_After(Asura_ListElt<T> *pxElt, const T &xNew) { return InsertAfter(pxElt, xNew); }
    // match: 0x00B69190
    Asura_ListElt<T> *InsertAfter(Asura_ListElt<T> *pxElt, const T &xNew) {
        if (pxElt)
        {
            m_uSize++;
            if (s_pMemSupplyFuncPtr)
            {
                Asura_ListElt<T> *pxNew = static_cast<Asura_ListElt<T> *>(s_pMemSupplyFuncPtr());
                pxNew->SetData(xNew);
                pxNew->SetNext(pxElt->Next());
                pxElt->SetNext(pxNew);
            }
            else
            {
                pxElt->m_pxNext = new Asura_ListElt<T>(xNew, pxElt->m_pxNext, pxElt);
            }

            if (pxElt->m_pxNext && !pxElt->m_pxNext->m_pxNext)
            {

                m_pxBack = pxElt->m_pxNext;
            }
            return pxElt->m_pxNext;
        }
        else
        {
            return PushBack(xNew);
        }
    }
    // match: 0x012EACC0
    Asura_ListElt<T> *Insert_Before(Asura_ListElt<T> *pxElt, const T &xNew) { return InsertBefore(pxElt, xNew); }
    // match: 0x00FBEC60
    Asura_ListElt<T> *InsertBefore(Asura_ListElt<T> *pxElt, const T &xNew) {
        if (pxElt)
        {
            m_uSize++;
            if (s_pMemSupplyFuncPtr)
            {
                Asura_ListElt<T> *pxNew = static_cast<Asura_ListElt<T> *>(s_pMemSupplyFuncPtr());
                pxNew->SetData(xNew);
                pxNew->SetPrev(pxElt->Prev());
                pxElt->SetPrev(pxNew);
            }
            else
            {
                pxElt->m_pxPrev = new Asura_ListElt<T>(xNew, pxElt, pxElt->m_pxPrev);
            }

            if (pxElt->m_pxPrev && !pxElt->m_pxPrev->m_pxPrev)
            {

                m_pxFront = pxElt->m_pxPrev;
            }
            return pxElt->m_pxPrev;
        }
        else
        {
            return PushFront(xNew);
        }
    }
    // match: 0x00B69480
    unsigned int Size() const { return m_uSize; }
    // match: 0x0180F970
    Asura_LinkList<T> &operator=(const Asura_LinkList<T> &xList)
    {
        if (this != &xList)
        {
            Clear();
            for (const Asura_ListElt<T> *pxIt = xList.m_pxFront; pxIt != NULL; pxIt = pxIt->Next())
            {
                PushBack(pxIt->Data());
            }
        }
        return *this;
    }

private:
    Asura_ListElt<T> *m_pxFront;
    Asura_ListElt<T> *m_pxBack;
    unsigned int m_uSize;
    static void *(__cdecl *s_pMemSupplyFuncPtr)();
    static void (__cdecl *s_pMemReturnFuncPtr)(void *);
};

template <class T>
void *(__cdecl *Asura_LinkList<T>::s_pMemSupplyFuncPtr)() = 0; // data: 0x01A3D880, 0x01A3D888, 0x01A3D978, 0x01A3D97C, 0x01BA2D6C, 0x01BA4708, 0x01BA4980, 0x01BAA934, 0x01BAA950, 0x01BAACB0, 0x01BAADBC, 0x01BACECC, 0x01BCE760, 0x01BF1BD0, 0x01E59EA8, 0x01E5CC68, 0x01E5CC6C, 0x01E66F80, 0x01E67468, 0x01E6B00C

template <class T>
void (__cdecl *Asura_LinkList<T>::s_pMemReturnFuncPtr)(void *) = 0; // data: 0x01A3D884, 0x01A3D88C, 0x01A3D974, 0x01A3D980, 0x01BA2D64, 0x01BA4700, 0x01BA497C, 0x01BAA92C, 0x01BAA94C, 0x01BAACAC, 0x01BAADC0, 0x01BACEC8, 0x01BCE75C, 0x01BF1BCC, 0x01E59E9C, 0x01E5CC64, 0x01E5CC84, 0x01E66F7C, 0x01E67460, 0x01E6B008

template <typename T>
class Asura_LinkList_It {
public:





    // match: 0x00B69520
    Asura_LinkList_It(Asura_LinkList<T> &xList, Asura_ListElt<T> *pxListElt = NULL)
    {
        m_pxList = &xList;
        if (pxListElt == NULL)
        {
            Restart();
        }
        else
        {
            m_pxCurrentNode = pxListElt;
        }
    }
    // match: 0x00B69880
    Asura_LinkList_It(Asura_LinkList<T> *pxList, Asura_ListElt<T> *pxListElt = NULL)
    {
        ASURA_ASSERT(pxList, "");
        m_pxList = pxList;
        if (pxListElt == NULL)
        {
            Restart();
        }
        else
        {
            m_pxCurrentNode = pxListElt;
        }
    }

    // match: 0x00B695A0
    T *GetCurrent() const
    {
        return &m_pxCurrentNode->Data();
    }
    // match: 0x00B69950
    Asura_ListElt<T> *GetCurrentNode() const
    {
        return m_pxCurrentNode;
    }

    T *GetNext() const;












    // match: 0x0107D2B0
    void DeleteCurrent()
    {
        if (m_pxCurrentNode != NULL)
        {
            Asura_ListElt<T> *pxToDelete = m_pxCurrentNode;
            Next();
            m_pxList->Remove(pxToDelete);
        }
    }

    // match: 0x00B69600
    void Next()
    {

        if (m_pxCurrentNode != NULL)
        {
            goto ReEnterLoop;
        }

        m_pxCurrentNode = m_pxList->Front();

        while (m_pxCurrentNode != NULL)
        {

            return;

        ReEnterLoop:
            m_pxCurrentNode = m_pxCurrentNode->Next();
        }
    }

    // match: 0x00B69690
    bool Done() const
    {
        return m_pxCurrentNode == NULL;
    }

    // match: 0x00B69CD0
    void Restart()
    {
        m_pxCurrentNode = NULL;
        Next();
    }

private:
    Asura_LinkList<T> *m_pxList;
    Asura_ListElt<T> *m_pxCurrentNode;
};

template <class T>
class Asura_LinkList_ConstIt {
public:







    // match: 0x013BB6C0
    Asura_LinkList_ConstIt(const Asura_LinkList<T> &xList, const Asura_ListElt<T> *pxListElt = NULL)
    {
        m_pxList = &xList;
        if (pxListElt == NULL)
        {
            Restart();
        }
        else
        {
            m_pxCurrentNode = pxListElt;
        }
    }

    Asura_LinkList_ConstIt(const Asura_LinkList<T> *pxList, const Asura_ListElt<T> *pxListElt = NULL);













    // match: 0x013BB740
    const T *GetCurrent() const
    {
        return &m_pxCurrentNode->Data();
    }
    // match: 0x0180FB50
    const Asura_ListElt<T> *GetCurrentNode() const
    {
        return m_pxCurrentNode;
    }

    // match: 0x013BB7A0
    void Next()
    {

        if (m_pxCurrentNode != NULL)
        {
            goto ReEnterLoop;
        }

        m_pxCurrentNode = m_pxList->Front();

        while (m_pxCurrentNode != NULL)
        {

            return;

        ReEnterLoop:
            m_pxCurrentNode = m_pxCurrentNode->Next();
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


template <typename T>
class Asura_LinkList_ReverseIt {
public:
    Asura_LinkList_ReverseIt(Asura_LinkList<T> *pxList);






    // match: 0x00FBE480
    Asura_LinkList_ReverseIt(Asura_LinkList<T> &xList)
    {
        m_pxList = &xList;
        Restart();
    }








    // match: 0x00FBE4E0
    T *GetCurrent() const
    {
        return &m_pxCurrentNode->Data();
    }

    const Asura_ListElt<T> *GetCurrentNode() const;
    void DeleteCurrent();














    // match: 0x00FBE540
    void Next()
    {

        if (m_pxCurrentNode != NULL)
        {
            goto ReEnterLoop;
        }

        m_pxCurrentNode = m_pxList->Back();

        while (m_pxCurrentNode != NULL)
        {

            return;

        ReEnterLoop:
            m_pxCurrentNode = m_pxCurrentNode->Prev();
        }
    }

    // match: 0x00FBE5D0
    bool Done() const
    {
        return m_pxCurrentNode == NULL;
    }

    // match: 0x00FBF000
    void Restart()
    {
        m_pxCurrentNode = NULL;
        Next();
    }
private:
    Asura_LinkList<T> *m_pxList;
    Asura_ListElt<T> *m_pxCurrentNode;
};
