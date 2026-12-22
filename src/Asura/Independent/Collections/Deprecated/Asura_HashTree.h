#pragma once

#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Core/Asura_Handle.h"
class Asura_Handle_List;

// pdbx: 0x1132, 16 bytes
class Asura_HashTree_Node {
public:
    /* 0x0000 */ unsigned int m_uHash;
    /* 0x0004 */ int m_iIndex;
    /* 0x0008 */ Asura_HashTree_Node *m_pxLower;
    /* 0x000C */ Asura_HashTree_Node *m_pxHigher;
    Asura_HashTree_Node(const unsigned int uHash, int iIndex);
    unsigned int GetDepth() const;
};

// pdbx: 0x1152, 16 bytes
class Asura_HashTree {
public:
    Asura_HashTree();
    Asura_HashTree(int);
    ~Asura_HashTree();
    void Reset();
    unsigned int FindHashIDByIndex(int) const;
    bool FindNodeIndexByName(const char *, bool, int &);
    bool FindNodeIndexByHash(unsigned int uSearchHash, bool bAddToTreeIfRequired, int &iIndex);
    bool DeleteNodeByHash(unsigned int uSearchHash, int &iOutputIndex);
    bool DeleteNodeByHash(unsigned int);
    bool ReplaceHash(unsigned int, unsigned int);
    void MakeHashList(unsigned int *) const;
    int GetNumberOfNodes() const;
    int GetDepth() const;
private:
    void FreeAll();
    void FreeAllRecursive(Asura_HashTree_Node *pxNode);
    void MakeHashListRecursive(Asura_HashTree_Node *, unsigned int *) const;
    Asura_HashTree_Node *FindNodeByIndexRecursive(Asura_HashTree_Node *pxNode, int iIndex) const;
    bool DeleteNodeByHashInternal(unsigned int uSearchHash, int &iOutputIndex);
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
    DATA *GetDataByName(const char *szName) const { return PARENT::GetData(Asura_GetHashID(szName), true); }
    // match: 0x00E4C500
    DATA *GetDataByHash(const unsigned int uSearchHash, const bool bSearchParentTree = true) const { return PARENT::GetData(uSearchHash, bSearchParentTree); }
    // match: 0x00BDFDF0
    bool DeleteNodeByHash(const unsigned int uSearchHash) { return PARENT::DeleteNode(uSearchHash); }
    bool ReplaceHash(const unsigned int uOldHash, const unsigned int uNewHash) { return PARENT::Replace(uOldHash, uNewHash); } // match: 0x00D46380
    // match: 0x00FF36D0
    unsigned int *MakeHashList() const { return PARENT::MakeKeyList(); }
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
template <typename T>
class Asura_TemplateHashTree_Iterator : public Asura_TemplateTree_Iterator<unsigned int, T, Asura_TemplateTree_DefaultCompareFunction> {
public:
    typedef Asura_TemplateTree_Iterator<unsigned int, T, Asura_TemplateTree_DefaultCompareFunction> PARENT;
    // match: 0x00CEDB30
    Asura_TemplateHashTree_Iterator(Asura_TemplateHashTree<T> &xHashTree) : PARENT(xHashTree) { }
    // match: 0x016B1740
    unsigned int GetCurrentHash() const { return PARENT::GetCurrentKey(); }
};
