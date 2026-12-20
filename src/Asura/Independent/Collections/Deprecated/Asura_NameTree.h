#pragma once

#include "Core/Asura_Handle.h"

class Asura_String;

// pdbx: 0x1466A, 24 bytes
class Asura_NameTree_Node {
public:
    /* 0x0000 */ Asura_String Name;
    /* 0x000C */ int Index;
    /* 0x0010 */ Asura_NameTree_Node *Lower;
    /* 0x0014 */ Asura_NameTree_Node *Higher;
    Asura_NameTree_Node(const char *szName, int iIndex);
    ~Asura_NameTree_Node();
};

// pdbx: 0x1465E, 24 bytes, vtable 0x01921898
class Asura_NameTree {
public:
    Asura_NameTree();
    Asura_NameTree(int);
    virtual ~Asura_NameTree(); // vtable +0x00
    void Reset();
    const Asura_String *FindNodeNameByIndex(int) const;
    bool FindNodeIndexByName(const Asura_String &, bool, int &);
    bool FindNodeIndexByName(const char *szSearchName, bool bAddToTreeIfRequired, int &iIndex);
    bool InsertNode(const Asura_String &, int);
    bool InsertNode(const char *, int);
    bool DeleteNodeByName(const Asura_String &, int &);
    bool DeleteNodeByName(const char *, int &);
    bool DeleteNodeByName(const Asura_String &);
    bool DeleteNodeByName(const char *);
    bool RenameNode(const Asura_String &, const Asura_String &);
    bool RenameNode(const char *, const char *);
    void Traverse(void (__cdecl *function)(const Asura_String &, int)) const;
    void MakeNameList(const Asura_String **) const;
    void MakeNameList(const char **) const;
    void MakeSortedNameList(const char **) const;
    int GetNumberOfNodes() const;
    int GetSizeOfNamesInIntChunks() const;
private:
    void FreeAll();
    void FreeAllRecursive(Asura_NameTree_Node *nodePtr);
    void TraverseRecursive(const Asura_NameTree_Node *nodePtr, void (__cdecl *function)(const Asura_String &, int)) const;
    void MakeNameListRecursive(Asura_NameTree_Node *, const Asura_String **) const;
    void MakeNameListRecursive(Asura_NameTree_Node *, const char **) const;
    void MakeSortedNameListRecursive(Asura_NameTree_Node *, const char **, int &) const;
    Asura_NameTree_Node *FindNodeByIndexRecursive(Asura_NameTree_Node *, int) const;
    const Asura_String *FindNodeNameByIndexRecursive(const Asura_NameTree_Node *, int) const;
    bool DeleteNodeByNameInternal(const char *, int &);
    bool GreaterThan(const Asura_String &xString1, const char *szString2);
    bool LessThan(const Asura_String &xString1, const char *szString2);
    bool Equals(const Asura_String &xString1, const char *szString2);
    int GetSizeOfNamesInIntChunksRecursive(const Asura_NameTree_Node *) const;
    /* 0x0004 */ Asura_NameTree_Node *FirstRoot;
    /* 0x0008 */ Asura_Handle_List *HandleList;
    /* 0x000C */ int NumberOfNodes;
    /* 0x0010 */ int MaximumNodes;
protected:
    /* 0x0014 */ bool m_bIgnoreExtensions;
};

// match: 0x00BC5D90
inline void Asura_NameTree::Reset()
{
    FreeAll();
    NumberOfNodes = 0;
    FirstRoot = NULL;

    if (HandleList != NULL) {
        HandleList->Reset();
    }
}

// match: 0x00BC5F50
inline void Asura_NameTree::Traverse(void (__cdecl *function)(const Asura_String &, int)) const
{
    if (FirstRoot != NULL) {
        TraverseRecursive(FirstRoot, function);
    }
}

// match: 0x00BC5FC0
inline void Asura_NameTree::TraverseRecursive(const Asura_NameTree_Node *nodePtr, void (__cdecl *function)(const Asura_String &, int)) const
{
    if (nodePtr->Lower != NULL) {
        TraverseRecursive(nodePtr->Lower, function);
    }
    if (nodePtr->Higher != NULL) {
        TraverseRecursive(nodePtr->Higher, function);
    }

    function(nodePtr->Name, nodePtr->Index);
}
