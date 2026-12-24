#pragma once

#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Core/Asura_Handle.h"
#include "Debugging/Asura_Assert.h"


















// pdbx: 0x1132, 16 bytes
class Asura_HashTree_Node {
public:
    /* 0x0000 */ unsigned int m_uHash;
    /* 0x0004 */ int m_iIndex;
    /* 0x0008 */ Asura_HashTree_Node *m_pxLower;
    /* 0x000C */ Asura_HashTree_Node *m_pxHigher;



    // match: 0x0106A360
    Asura_HashTree_Node(const unsigned int uHash, int iIndex)
    {
        m_pxLower = NULL;
        m_pxHigher = NULL;

        m_uHash = uHash;
        m_iIndex = iIndex;
    }
    unsigned int GetDepth() const;
};











// pdbx: 0x1152, 16 bytes
class Asura_HashTree {
public:
    Asura_HashTree(int);

    // match: 0x01069450
    Asura_HashTree()
    {
        m_iNumberOfNodes = 0;
        m_pxFirstRoot = NULL;
        m_iMaximumNodes = 0x7FFFFFFF;

        m_puHandleList = NULL;
    }









    // match: 0x010696C0
    ~Asura_HashTree()
    {
        FreeAll();

        if (m_puHandleList) delete m_puHandleList;
    }

    // match: 0x01069B70
    void Reset()
    {
        FreeAll();
        m_iNumberOfNodes = 0;
        m_pxFirstRoot = NULL;

        if (m_puHandleList)
        {
            m_puHandleList->Reset();
        }
    }
    unsigned int FindHashIDByIndex(int) const;
    bool FindNodeIndexByName(const char *, bool, int &);






















    // match: 0x0106A030
    bool FindNodeIndexByHash(unsigned int uSearchHash, bool bAddToTreeIfRequired, int &iIndex)
    {
        if (m_pxFirstRoot == NULL)
        {
            if (bAddToTreeIfRequired)
            {
                m_pxFirstRoot = new Asura_HashTree_Node(uSearchHash, m_iNumberOfNodes++);

                if (m_puHandleList)
                {



                    bool bSuccess = m_puHandleList->GetNewHandle(m_pxFirstRoot->m_iIndex);

                    ASURA_ASSERT(bSuccess, "No more space!");
                }
                iIndex = m_pxFirstRoot->m_iIndex;
            }
            return false;
        }

        Asura_HashTree_Node **ppxNode = &m_pxFirstRoot;
        while (*ppxNode)
        {
            if ((*ppxNode)->m_uHash == uSearchHash)
            {
                iIndex = (*ppxNode)->m_iIndex;
                return true;
            }
            else if (uSearchHash < (*ppxNode)->m_uHash)
            {
                ppxNode = &(*ppxNode)->m_pxLower;
            }
            else
            {
                ppxNode = &(*ppxNode)->m_pxHigher;
            }
        }

        if (bAddToTreeIfRequired)
        {
            *ppxNode = new Asura_HashTree_Node(uSearchHash, m_iNumberOfNodes++);

            if (m_puHandleList)
            {



                bool bSuccess = m_puHandleList->GetNewHandle((*ppxNode)->m_iIndex);
                ASURA_ASSERT(bSuccess, "No more space!");
            }
            iIndex = (*ppxNode)->m_iIndex;
        }
        return false;
    }





    // match: 0x0106A540
    bool DeleteNodeByHash(unsigned int uSearchHash, int &iOutputIndex)
    {
        if (!DeleteNodeByHashInternal(uSearchHash, iOutputIndex)) return false;


        if (m_pxFirstRoot)
        {
            Asura_HashTree_Node *pxNode = FindNodeByIndexRecursive(m_pxFirstRoot, m_iNumberOfNodes);
            if (pxNode)
            {
                pxNode->m_iIndex = iOutputIndex;
            }
        }

        return true;
    }
    bool DeleteNodeByHash(unsigned int);
    bool ReplaceHash(unsigned int, unsigned int);
    void MakeHashList(unsigned int *) const;
    int GetNumberOfNodes() const;
    int GetDepth() const;









































































private:
    // match: 0x01069780
    void FreeAll()
    {
        if (m_pxFirstRoot) FreeAllRecursive(m_pxFirstRoot);
    }
    // match: 0x010697E0
    void FreeAllRecursive(Asura_HashTree_Node *pxNode)
    {
        if (pxNode->m_pxLower)
        {
            FreeAllRecursive(pxNode->m_pxLower);
        }
        if (pxNode->m_pxHigher)
        {
            FreeAllRecursive(pxNode->m_pxHigher);
        }

        delete pxNode;
    }
    void MakeHashListRecursive(Asura_HashTree_Node *, unsigned int *) const;














    // match: 0x0106A5F0
    Asura_HashTree_Node *FindNodeByIndexRecursive(Asura_HashTree_Node *pxNode, int iIndex) const
    {
        if (pxNode->m_iIndex == iIndex)
        {
            return pxNode;
        }
        else
        {
            Asura_HashTree_Node *pxRetVal = NULL;

            if (pxNode->m_pxLower)
            {
                pxRetVal = FindNodeByIndexRecursive(pxNode->m_pxLower, iIndex);
            }

            if (pxRetVal == NULL && pxNode->m_pxHigher)
            {
                pxRetVal = FindNodeByIndexRecursive(pxNode->m_pxHigher, iIndex);
            }

            return pxRetVal;
        }
    }
    // match: 0x0106A6B0
    bool DeleteNodeByHashInternal(unsigned int uSearchHash, int &iOutputIndex)
    {
        if (m_pxFirstRoot == NULL) return false;

        Asura_HashTree_Node **ppxNode = &m_pxFirstRoot;

        while (*ppxNode)
        {
            if ((*ppxNode)->m_uHash == uSearchHash) break;


            else
            {
                if (uSearchHash < (*ppxNode)->m_uHash)
                {
                    ppxNode = &(*ppxNode)->m_pxLower;
                }
                else
                {
                    ppxNode = &(*ppxNode)->m_pxHigher;
                }
            }
        }
        if (*ppxNode == NULL) return false;

        Asura_HashTree_Node *pxNodeToDelete = *ppxNode;

        if (pxNodeToDelete->m_pxLower && pxNodeToDelete->m_pxHigher)
        {
            Asura_HashTree_Node *pxNodeToTransfer;


            if (m_iNumberOfNodes % 2)
            {
                *ppxNode = pxNodeToDelete->m_pxLower;
                pxNodeToTransfer = pxNodeToDelete->m_pxHigher;
            }
            else
            {
                *ppxNode = pxNodeToDelete->m_pxHigher;
                pxNodeToTransfer = pxNodeToDelete->m_pxLower;
            }
            Asura_HashTree_Node *pxNode = *ppxNode;



        TryNextNode:
            if (pxNode->m_uHash < pxNodeToTransfer->m_uHash)
            {
                if (pxNode->m_pxHigher)
                {
                    pxNode = pxNode->m_pxHigher;
                    goto TryNextNode;
                }
                else
                {
                    pxNode->m_pxHigher = pxNodeToTransfer;
                }
            }
            else
            {
                if (pxNode->m_pxLower)
                {
                    pxNode = pxNode->m_pxLower;
                    goto TryNextNode;
                }
                else
                {
                    pxNode->m_pxLower = pxNodeToTransfer;
            } } }
        else
        {
            if (pxNodeToDelete->m_pxLower)
            {
                *ppxNode = pxNodeToDelete->m_pxLower;
            }
            else
            {
                *ppxNode = pxNodeToDelete->m_pxHigher;
            }
        }
        iOutputIndex = pxNodeToDelete->m_iIndex;



        m_iNumberOfNodes--;
        delete pxNodeToDelete;

        return true;
    }
    /* 0x0000 */ Asura_HashTree_Node *m_pxFirstRoot;
    /* 0x0004 */ Asura_Handle_List *m_puHandleList;
    /* 0x0008 */ int m_iNumberOfNodes;
    /* 0x000C */ int m_iMaximumNodes;
};
















































































































































































































































































































































































































































// pdbx: class template (47 instances in PDB)
template <class DATA>
class Asura_TemplateHashTree : public Asura_TemplateTree<unsigned int, DATA, Asura_TemplateTree_DefaultCompareFunction> {
public:
    typedef Asura_TemplateTree<unsigned int, DATA, Asura_TemplateTree_DefaultCompareFunction> PARENT;
    // match: 0x00BDB560
    Asura_TemplateHashTree() : PARENT() { }
    DATA *GetDataByName(const char *szSearchName) const { return PARENT::GetData(Asura_GetHashID(szSearchName), true); } // match: 0x01033CD0
    // match: 0x00E4C500
    DATA *GetDataByHash(const unsigned int uSearchHash, const bool bSearchParentTree = true) const { return PARENT::GetData(uSearchHash, bSearchParentTree); }
    // match: 0x00BDFDF0
    bool DeleteNodeByHash(const unsigned int uSearchHash) { return PARENT::DeleteNode(uSearchHash); }
    bool ReplaceHash(const unsigned int uOldHash, const unsigned int uNewHash) { return PARENT::Replace(uOldHash, uNewHash); } // match: 0x00D46380
    // match: 0x00FF36D0
    unsigned int *MakeHashList() const { return PARENT::MakeKeyList(); }
};
















































template <typename T>
class Asura_TemplateHashTree_Iterator : public Asura_TemplateTree_Iterator<unsigned int, T, Asura_TemplateTree_DefaultCompareFunction> {
public:
    typedef Asura_TemplateTree_Iterator<unsigned int, T, Asura_TemplateTree_DefaultCompareFunction> PARENT;
    // match: 0x00CEDB30
    Asura_TemplateHashTree_Iterator(Asura_TemplateHashTree<T> &xHashTree) : PARENT(xHashTree) { }
    // match: 0x016B1740
    unsigned int GetCurrentHash() const { return PARENT::GetCurrentKey(); }
};



// pdbx: class template (3 instances in PDB)
template <typename T>
class Asura_TemplateHashTree_ConstIterator : public Asura_TemplateTree_ConstIterator<unsigned int, T, Asura_TemplateTree_DefaultCompareFunction> {
public:
    typedef Asura_TemplateTree_ConstIterator<unsigned int, T, Asura_TemplateTree_DefaultCompareFunction> PARENT;
    // match: 0x016B1910
    Asura_TemplateHashTree_ConstIterator(const Asura_TemplateHashTree<T> &xHashTree) : PARENT(xHashTree) { }
    // match: 0x016A6E90
    unsigned int GetCurrentHash() const { return PARENT::GetCurrentKey(); }
};
