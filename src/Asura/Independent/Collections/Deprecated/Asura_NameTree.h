#pragma once

#include "Core/Asura_Handle.h"

class Asura_String;















class Asura_NameTree_Node {
public:
    /* 0x0000 */ Asura_String Name;
    /* 0x000C */ int Index;
    /* 0x0010 */ Asura_NameTree_Node *Lower;
    /* 0x0014 */ Asura_NameTree_Node *Higher;


    // match: 0x00BBAAA0
    Asura_NameTree_Node(const char *szName, int iIndex)
    {
        Lower = NULL;
        Higher = NULL;

        Name = szName;
        Index = iIndex;
    } // match: 0x00BB9DB0
    // match: 0x00BB9DB0
    ~Asura_NameTree_Node() {
    }
};
// vtable: 0x01921898
class Asura_NameTree {
public:

    // match: 0x00BB9A40
    Asura_NameTree()
    {
        NumberOfNodes = 0;
        FirstRoot = NULL;
        MaximumNodes = 0x7FFFFFFF;
        m_bIgnoreExtensions = true;

        HandleList = NULL;
    }
    Asura_NameTree(int);










    // match: 0x00BB9B30
    virtual ~Asura_NameTree() { // vtable +0x00
        FreeAll();

        if (HandleList != NULL) delete HandleList;
    }



    // match: 0x00BC5D90
    void Reset() {
        FreeAll();
        NumberOfNodes = 0;
        FirstRoot = NULL;

        if (HandleList != NULL) {
            HandleList->Reset();
        }

    }
    const Asura_String *FindNodeNameByIndex(int) const;
    bool FindNodeIndexByName(const Asura_String &, bool, int &);




















    // match: 0x00BBA5C0
    bool FindNodeIndexByName(const char *szSearchName, bool bAddToTreeIfRequired, int &iIndex) {
        if (FirstRoot == NULL)
        {
            if (bAddToTreeIfRequired)
            {
                FirstRoot = new Asura_NameTree_Node(szSearchName, NumberOfNodes++);

                if (HandleList != NULL)
                {



                    bool success = HandleList->GetNewHandle(FirstRoot->Index);

                    ASURA_ASSERT(success, "No more space!");
                }

                iIndex = FirstRoot->Index;
            }
            return false;
        }

        Asura_NameTree_Node *nodePtr = FirstRoot;
        while (!Equals(nodePtr->Name, szSearchName))
        {
            while (LessThan(nodePtr->Name, szSearchName))
            {
                if (nodePtr->Higher != NULL)
                {
                    nodePtr = nodePtr->Higher; continue;
                }
                else
                if (bAddToTreeIfRequired)
                {
                    nodePtr->Higher = new Asura_NameTree_Node(szSearchName, NumberOfNodes++);

                    if (HandleList != NULL)
                    {



                        bool success = HandleList->GetNewHandle(nodePtr->Higher->Index);

                        ASURA_ASSERT(success, "No more space!");
                    }
                    iIndex = nodePtr->Higher->Index;
                }
                return false;
            }

            while (GreaterThan(nodePtr->Name, szSearchName))
            {
                if (nodePtr->Lower != NULL)
                {
                    nodePtr = nodePtr->Lower; continue;
                }
                else
                if (bAddToTreeIfRequired)
                {
                    nodePtr->Lower = new Asura_NameTree_Node(szSearchName, NumberOfNodes++);

                    if (HandleList != NULL)
                    {



                        bool success = HandleList->GetNewHandle(nodePtr->Lower->Index);

                        ASURA_ASSERT(success, "No more space!");
                    }
                    iIndex = nodePtr->Lower->Index;
                }
                return false;
            }
        }

        iIndex = nodePtr->Index;
        return true;
    }
    bool InsertNode(const Asura_String &, int);
    bool InsertNode(const char *, int);
    bool DeleteNodeByName(const Asura_String &, int &);
    bool DeleteNodeByName(const char *, int &);
    bool DeleteNodeByName(const Asura_String &);
    bool DeleteNodeByName(const char *);
    bool RenameNode(const Asura_String &, const Asura_String &);
    bool RenameNode(const char *, const char *);












































































































    // match: 0x00BC5F50
    void Traverse(void (__cdecl *function)(const Asura_String &, int)) const
    {
        if (FirstRoot != NULL) TraverseRecursive(FirstRoot, function);
    }
    void MakeNameList(const Asura_String **) const;
    void MakeNameList(const char **) const;
    void MakeSortedNameList(const char **) const;
    int GetNumberOfNodes() const;
    int GetSizeOfNamesInIntChunks() const;
private:






















    // match: 0x00BB9C00
    void FreeAll() {
        if (FirstRoot != NULL) FreeAllRecursive(FirstRoot);
    }
    // match: 0x00BB9C70
    void FreeAllRecursive(Asura_NameTree_Node *nodePtr)
    {
        if (nodePtr->Lower != NULL)
        {
            FreeAllRecursive(nodePtr->Lower);
        }
        if (nodePtr->Higher != NULL)
        {
            FreeAllRecursive(nodePtr->Higher);
        }

        delete nodePtr;
    }
    // match: 0x00BC5FC0
    void TraverseRecursive(const Asura_NameTree_Node *nodePtr, void (__cdecl *function)(const Asura_String &, int)) const
    {
        if (nodePtr->Lower != NULL) {
            TraverseRecursive(nodePtr->Lower, function);
        }
        if (nodePtr->Higher != NULL) {
            TraverseRecursive(nodePtr->Higher, function);
        }

        function(nodePtr->Name, nodePtr->Index);



    }
    void MakeNameListRecursive(Asura_NameTree_Node *, const Asura_String **) const;
    void MakeNameListRecursive(Asura_NameTree_Node *, const char **) const;
    void MakeSortedNameListRecursive(Asura_NameTree_Node *, const char **, int &) const;
    Asura_NameTree_Node *FindNodeByIndexRecursive(Asura_NameTree_Node *, int) const;
    const Asura_String *FindNodeNameByIndexRecursive(const Asura_NameTree_Node *, int) const;
    bool DeleteNodeByNameInternal(const char *, int &);







































































































































































    // match: 0x00BBAB30
    bool GreaterThan(const Asura_String &xString1, const char *szString2)
    {
        if (m_bIgnoreExtensions)
        {
            return xString1.GreaterThanIgnoringExtension(szString2);
        } else
        {
            return xString1.Compare(szString2) > 0;
        }
    }
    // match: 0x00BBABC0
    bool LessThan(const Asura_String &xString1, const char *szString2)
    {
        if (m_bIgnoreExtensions)
        {
            return xString1.LessThanIgnoringExtension(szString2);
        } else
        {
            return xString1.Compare(szString2) < 0;
        }
    }
    // match: 0x00BBAC50
    bool Equals(const Asura_String &xString1, const char *szString2)
    {
        if (m_bIgnoreExtensions)
        {
            return xString1.EqualsIgnoringExtension(szString2);
        } else
        {
            return xString1.Compare(szString2) == 0;
        }
    }
    int GetSizeOfNamesInIntChunksRecursive(const Asura_NameTree_Node *) const;
    /* 0x0004 */ Asura_NameTree_Node *FirstRoot;
    /* 0x0008 */ Asura_Handle_List *HandleList;
    /* 0x000C */ int NumberOfNodes;
    /* 0x0010 */ int MaximumNodes;
protected:
    /* 0x0014 */ bool m_bIgnoreExtensions;
};
