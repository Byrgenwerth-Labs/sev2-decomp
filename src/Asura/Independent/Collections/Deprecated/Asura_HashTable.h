#pragma once


template <typename T> class Asura_HashTable_Node;
template <typename T> class Asura_HashTable_It;
template <typename T> class Asura_HashTable_ConstIt;

// guess: Asura_HashTable_Node: read by 5 modules; narrowest common header (426 readers)
// pdbx: class template (6 instances in PDB)
template <typename T>
class Asura_HashTable_Node {
public:
    /* 0x0000 */ T *m_pxObject;
    /* 0x0004 */ Asura_HashTable_Node<T> *m_pxPrev;
    /* 0x0008 */ Asura_HashTable_Node<T> *m_pxNext;
};

// pdbx: class template (6 instances in PDB)
template <typename T>
class Asura_HashTable {
    friend class Asura_HashTable_It<T>;
    friend class Asura_HashTable_ConstIt<T>;
public:
    typedef Asura_HashTable_Node<T> Node;
private:
    Asura_HashTable(const Asura_HashTable<T> &);
    Asura_HashTable<T> &operator=(const Asura_HashTable<T> &);
public:
    const T *FindObject(const T &) const;
    T *FindObjectByHashID(const unsigned int);
    T *RemoveObjectByHashID(const unsigned int);
protected:
    Asura_HashTable_Node<T> *FindNodeByHashID(const unsigned int) const;
public:





















































    // match: 0x011D9EF0
    Asura_HashTable(unsigned int uTableSize, void *pvHeadPtrArray = NULL)
        : m_ppxHead(NULL), m_uTableMask(uTableSize - 1), m_iNumEntries(0)
    {

        ASURA_ASSERT(uTableSize == (1u << Asura_Maths::GetCeilLog2(uTableSize)), "Table size is not power of two!");

        if (pvHeadPtrArray != NULL) {

            m_ppxHead = static_cast<Asura_HashTable_Node<T> **>(pvHeadPtrArray);
            m_bAllocatedHeadPtrArray = false;

        } else {

            m_ppxHead = new Asura_HashTable_Node<T> *[uTableSize];
            m_bAllocatedHeadPtrArray = true;
        }

        for (unsigned int u = 0; u < uTableSize; ++u) {

            m_ppxHead[u] = NULL;
        }
    }

    // match: 0x011DB180
    ~Asura_HashTable()
    {
        Clear();

        if (m_bAllocatedHeadPtrArray) {

            delete[] m_ppxHead;
        }
    }

    // match: 0x011DB0F0
    static unsigned int GetMemoryElementSize() { return sizeof(Asura_HashTable_Node<T>); }
    // match: 0x011DA0E0
    static void SetMemorySupplyFunction(void *(__cdecl *pfnMemSupplyFuncPtr)()) {
        s_pMemSupplyFuncPtr = pfnMemSupplyFuncPtr;
    }
    // match: 0x011DA120
    static void SetMemoryReturnFunction(void (__cdecl *pfnMemReturnFuncPtr)(void *)) {
        s_pMemReturnFuncPtr = pfnMemReturnFuncPtr;
    }



    // match: 0x011DA160
    void AddObject(T *pxObject)
    {
        ASURA_ASSERT(pxObject, "Null pointer added");
        if (pxObject == NULL) { return; }

        Asura_HashTable_Node<T> *pxNewNode = NULL;
        if (s_pMemSupplyFuncPtr == NULL) {

            pxNewNode = new Asura_HashTable_Node<T>;

        } else {

            pxNewNode = static_cast<Asura_HashTable_Node<T> *>(s_pMemSupplyFuncPtr());
        }

        const unsigned int uRow = GetRow(pxObject);

        pxNewNode->m_pxObject = pxObject;
        pxNewNode->m_pxNext = m_ppxHead[uRow];
        pxNewNode->m_pxPrev = NULL;

        if (pxNewNode->m_pxNext != NULL) {

            pxNewNode->m_pxNext->m_pxPrev = pxNewNode;
        }

        m_ppxHead[uRow] = pxNewNode;

        ++m_iNumEntries;
    }




    // match: 0x00E23A90
    T *AddUniqueObject(T *pxObject, bool bAssertAboutDuplicates)
    {
        ASURA_ASSERT(pxObject, "Null pointer inserted");
        if (pxObject != NULL)
        {
            Asura_HashTable_Node<T> *pxNode = FindNode(*pxObject);
            if (pxNode != NULL)
            {
                ASURA_ASSERT(!bAssertAboutDuplicates, "Duplicate entry!");
                return pxNode->m_pxObject;
            }

            AddObject(pxObject);
        }

        return pxObject;
    }


    // match: 0x011DA2F0
    T *FindObject(const T &xTestObject)
    {
        const Asura_HashTable_Node<T> *pxNode = FindNode(xTestObject);
        return (pxNode != NULL) ? pxNode->m_pxObject : NULL;
    }










    // match: 0x00E23CF0
    const T *FindObjectByHashID(const unsigned int uHashID) const
    {
        const Asura_HashTable_Node<T> *pxNode = FindNodeByHashID(uHashID);
        return (pxNode != NULL) ? pxNode->m_pxObject : NULL;
    }





    // match: 0x011DA380
    T *RemoveObject(const T &xTestObject)
    {
        Asura_HashTable_Node<T> *pxNode = FindNode(xTestObject);
        if (pxNode != NULL) {

            T *const pxObject = pxNode->m_pxObject;
            RemoveNodeFromRow(pxNode, GetRow(pxObject));
            return pxObject;
        }

        return NULL;
    }













    // match: 0x011DA420
    void Clear()
    {
        for (unsigned int u = 0; u <= m_uTableMask; ++u) {

            ClearRow(u);
        }

        ASURA_ASSERT(m_iNumEntries == 0, "Unexpected number of entries");
        m_iNumEntries = 0;
    }
    // match: 0x00E23E20
    bool IsEmpty() const { return m_iNumEntries == 0; }
    // match: 0x011DA510
    int GetNumEntries() const { return m_iNumEntries; }
    // match: 0x011DAA40
    unsigned int GetTableSize() const { return m_uTableMask + 1; }

protected:

    // match: 0x011DAE50
    unsigned int GetRowForHashID(const unsigned int uHashID) const
    {
        return uHashID & m_uTableMask;
    }


    // match: 0x011DAA80
    unsigned int GetRow(const T *pxObject) const
    {
        return GetRowForHashID(pxObject->GetHashID());
    }


    // match: 0x011DAB30
    void ClearRow(const unsigned int uRow)
    {
        Asura_HashTable_Node<T> *pxNode = m_ppxHead[uRow];
        while (pxNode != NULL) {

            Asura_HashTable_Node<T> *pxToDelete = pxNode;

            pxNode = pxNode->m_pxNext;

            FreeNode(pxToDelete);
            --m_iNumEntries;
        }

        m_ppxHead[uRow] = NULL;
    }


    // match: 0x011DAEA0
    void FreeNode(Asura_HashTable_Node<T> *pxToDelete)
    {
        if (s_pMemReturnFuncPtr == NULL) {

            delete pxToDelete;

        } else {

            s_pMemReturnFuncPtr(pxToDelete);
        }
    }




    // match: 0x011DABE0
    void RemoveNodeFromRow(Asura_HashTable_Node<T> *pxNode, unsigned int uRow)
    {
        if (pxNode != NULL) {
            if (pxNode->m_pxNext != NULL) {
                pxNode->m_pxNext->m_pxPrev = pxNode->m_pxPrev;
            }
            if (pxNode->m_pxPrev != NULL) {
                pxNode->m_pxPrev->m_pxNext = pxNode->m_pxNext;
            } else {
                ASURA_ASSERT(m_ppxHead[uRow] == pxNode, "Error: Inconsistent head node pointer.");
                m_ppxHead[uRow] = pxNode->m_pxNext;
            }

            FreeNode(pxNode);
            --m_iNumEntries;
        }
    }


    // match: 0x011DAD10
    Asura_HashTable_Node<T> *FindNode(const T &xTestObject) const
    {
        const unsigned int uRow = GetRow(&xTestObject);
        Asura_HashTable_Node<T> *pxNode = m_ppxHead[uRow];

        while (pxNode != NULL) {

            if (*pxNode->m_pxObject == xTestObject) {

                return pxNode;
            }

            pxNode = pxNode->m_pxNext;
        }

        return NULL;
    }

protected:
    /* 0x0000 */ Asura_HashTable_Node<T> **m_ppxHead;
    /* 0x0004 */ bool m_bAllocatedHeadPtrArray;
    /* 0x0008 */ unsigned int m_uTableMask;
    /* 0x000C */ int m_iNumEntries;
    static void *(__cdecl *s_pMemSupplyFuncPtr)();
    static void (__cdecl *s_pMemReturnFuncPtr)(void *);
};

template <typename T>
void *(__cdecl *Asura_HashTable<T>::s_pMemSupplyFuncPtr)() = NULL; // data: 0x01B9FB0C, 0x01BA3150, 0x01BA3158, 0x01BA6204, 0x01BEC2E0, 0x01E67A4C

template <typename T>
void (__cdecl *Asura_HashTable<T>::s_pMemReturnFuncPtr)(void *) = NULL; // data: 0x01B9FB10, 0x01BA3160, 0x01BA3164, 0x01BA620C, 0x01BEC2E4, 0x01E67A54

























// pdbx: class template (5 instances in PDB)
template <typename T>
class Asura_HashTable_It {
public:
    Asura_HashTable_It(Asura_HashTable<T> &);
    unsigned int GetCurrentHashID() const;
    void Restart();
    // match: 0x011DA550
    Asura_HashTable_It(Asura_HashTable<T> *pxTable)
        : m_pxTable(pxTable), m_pxCurrentNode(NULL), m_uCurrentRow(0)
    {
        ASURA_ASSERT(pxTable, "Null table pointer");
        Next();
    }









    // match: 0x011DA620
    T *GetCurrent() const
    {
        return m_pxCurrentNode->m_pxObject;
    }







    // match: 0x011DA660
    void DeleteCurrent()
    {
        if (m_pxCurrentNode != NULL) {

            Asura_HashTable_Node<T> *pxToDelete = m_pxCurrentNode;
            const unsigned int uRow = m_uCurrentRow;
            Next();

            m_pxTable->RemoveNodeFromRow(pxToDelete, uRow);
        }
    }


    // match: 0x011DA6F0
    void Next()
    {

        if (m_pxCurrentNode != NULL) { goto ReEnterLoop; }

        for (; m_uCurrentRow < m_pxTable->GetTableSize(); ++m_uCurrentRow) {

            m_pxCurrentNode = m_pxTable->m_ppxHead[m_uCurrentRow];

            while (m_pxCurrentNode != NULL) {

                return;




            ReEnterLoop:
                m_pxCurrentNode = m_pxCurrentNode->m_pxNext;
            }
        }
    }


    // match: 0x011DA7C0
    bool Done() const
    {
        return m_pxCurrentNode == NULL;
    }

private:
    /* 0x0000 */ Asura_HashTable<T> *m_pxTable;
    /* 0x0004 */ Asura_HashTable_Node<T> *m_pxCurrentNode;
    /* 0x0008 */ unsigned int m_uCurrentRow;
};






template <typename T>
class Asura_HashTable_ConstIt {
public:
    unsigned int GetCurrentHashID() const;
    void Restart();
    // match: 0x011DA810
    Asura_HashTable_ConstIt(const Asura_HashTable<T> *pxTable)
        : m_pxTable(pxTable), m_pxCurrentNode(NULL), m_uCurrentRow(0)
    {
        ASURA_ASSERT(pxTable, "Null table pointer");
        Next();
    }


    // match: 0x011DA8E0
    const T *GetCurrent() const
    {
        return m_pxCurrentNode->m_pxObject;
    }








    // match: 0x011DA920
    void Next()
    {

        if (m_pxCurrentNode != NULL) { goto ReEnterLoop; }

        for (; m_uCurrentRow < m_pxTable->GetTableSize(); ++m_uCurrentRow) {

            m_pxCurrentNode = m_pxTable->m_ppxHead[m_uCurrentRow];

            while (m_pxCurrentNode != NULL) {

                return;




            ReEnterLoop:
                m_pxCurrentNode = m_pxCurrentNode->m_pxNext;
            }
        }
    }


    // match: 0x011DA9F0
    bool Done() const
    {
        return m_pxCurrentNode == NULL;
    }

private:
    /* 0x0000 */ const Asura_HashTable<T> *m_pxTable;
    /* 0x0004 */ const Asura_HashTable_Node<T> *m_pxCurrentNode;
    /* 0x0008 */ unsigned int m_uCurrentRow;
};

// match: 0x00D63810
template <typename T>
inline T *Asura_HashTable<T>::FindObjectByHashID(const unsigned int uHashID)
{
    const Asura_HashTable_Node<T> *pxNode = FindNodeByHashID(uHashID);
    return (pxNode != NULL) ? pxNode->m_pxObject : NULL;
}

// match: 0x00D638A0
template <typename T>
inline T *Asura_HashTable<T>::RemoveObjectByHashID(const unsigned int uHashID)
{
    Asura_HashTable_Node<T> *pxNode = FindNodeByHashID(uHashID);
    if (pxNode != NULL) {
        T *const pxObject = pxNode->m_pxObject;
        RemoveNodeFromRow(pxNode, GetRow(pxObject));
        return pxObject;
    }
    return NULL;
}

// match: 0x00D63F60
template <typename T>
inline Asura_HashTable_Node<T> *Asura_HashTable<T>::FindNodeByHashID(const unsigned int uHashID) const
{
    const unsigned int uRow = GetRowForHashID(uHashID);
    Asura_HashTable_Node<T> *pxNode = m_ppxHead[uRow];
    while (pxNode != NULL) {
        if (pxNode->m_pxObject->GetHashID() == uHashID) {
            return pxNode;
        }
        pxNode = pxNode->m_pxNext;
    }
    return NULL;
}
