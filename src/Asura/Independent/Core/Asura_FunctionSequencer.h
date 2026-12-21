#pragma once

#include "Collections/Asura_CollectionHelper_Allocation.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_Mempool.h"
#include "Interface/Asura_CommandConsole.h"

template <typename T1, typename T2, typename T3> class Asura_ConstIterator_List;
template <typename T1, typename T2, typename T3> class Asura_Iterator_List;

// pdbx: class template explicit specialisation (1 instance in PDB)
template <typename T> class Asura_FunctionSequencerT;
template <>
// pdbx: 0x26EB, 36 bytes
class Asura_FunctionSequencerT<void> {
public:
    template <typename T> class FunctionNode;
    template <>
    class FunctionNode<void> {
        friend class Asura_FunctionSequencerT<void>;
    public:
        FunctionNode(unsigned int, const Asura_Callback_Base<void> &);
        void SetDebugInfo(const char *, const char *, unsigned int);
        void Execute() const;
        void SetEnabled(bool);
        bool IsEnabled() const;
        const char *GetFunctionString() const;
        const char *GetReadableString() const;
        bool operator==(const Asura_FunctionSequencerT<void>::FunctionNode<void> &) const;
    private:
        /* 0x0000 */ unsigned int m_uHashID;
        /* 0x0004 */ Asura_Callback_Wrapper<void> m_xCallback;
        /* 0x0008 */ const char *m_szFunctionString;
        /* 0x000C */ const char *m_szReadableString;
        /* 0x0010 */ unsigned int m_uProfileID;
        /* 0x0014 */ bool m_bDVSReadOnly;
        /* 0x0015 */ bool m_bEnabled;
    };
    class StaticInitialisation {
    public:
        StaticInitialisation();
        Asura_CollectionHelper_AllocationMemPool &GetMemPoolHelper();
    private:
        /* 0x0000 */ Asura_Mempool m_xFunctionNodePool;
        /* 0x001C */ Asura_CollectionHelper_AllocationMemPool m_xMempoolHelper;
    };
    typedef Asura_FunctionSequencerT<void>::FunctionNode<void> TypedFunctionNode;
    typedef Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> > FunctionNodeCollection;
    typedef Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > FunctionNodeIterator;
    Asura_FunctionSequencerT();
    ~Asura_FunctionSequencerT();
    void AddBefore(unsigned int, const Asura_Callback_Base<void> &, unsigned int, const char *, const char *, unsigned int);
    void AddAfter(unsigned int, const Asura_Callback_Base<void> &, unsigned int, const char *, const char *, unsigned int);
    void AddHead(unsigned int, const Asura_Callback_Base<void> &, const char *, const char *, unsigned int);
    void AddTail(unsigned int, const Asura_Callback_Base<void> &, const char *, const char *, unsigned int);
    void Remove(unsigned int);
    void MoveBefore(unsigned int, unsigned int);
    void MoveAfter(unsigned int, unsigned int);
    void Execute() const;
    void Reset();
    typedef Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > FunctionNodeConstIterator;
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > BeginIteration() const;
    void ExecuteOne(Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > &) const;
    void SetFunctionEnabled(unsigned int, bool);
    bool IsFunctionEnabled(unsigned int);
    void OutputToDebugger();
    void SetDVSPrefix(const wchar_t *);
    void SetDVSEntryReadOnly(unsigned int);
    void RegisterDVSVariables();
    void UnregisterDVSVariables();
protected:
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > FindListNodeByHash(unsigned int);
    /* 0x0000 */ Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> > m_xFunctionSequence;
    /* 0x0020 */ const wchar_t *m_wszDVSPrefix;
public:
protected:
    static Asura_FunctionSequencerT<void>::StaticInitialisation s_xStaticInitialisation;
};

// pdbx: 0x26CE, 36 bytes
class Asura_FunctionSequencer : public Asura_FunctionSequencerT<void> {
public:
    typedef Asura_FunctionSequencerT<void> PARENT;
    void AddBefore(unsigned int, const Asura_Callback_Base<void> &, unsigned int, const char *, const char *, unsigned int);
    void AddBefore(unsigned int uHash, void (__cdecl *pfnFunctionToAdd)(), unsigned int uNext, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID);
    void AddAfter(unsigned int, const Asura_Callback_Base<void> &, unsigned int, const char *, const char *, unsigned int);
    void AddAfter(unsigned int uHash, void (__cdecl *pfnFunctionToAdd)(), unsigned int uPrev, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID);
    void AddHead(unsigned int uHash, const Asura_Callback_Base<void> &xCallback, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID);
    void AddHead(unsigned int uHash, void (__cdecl *pfnFunctionToAdd)(), const char *szFunctionString, const char *szReadableString, unsigned int uProfileID);
    void AddTail(unsigned int, const Asura_Callback_Base<void> &, const char *, const char *, unsigned int);
    void AddTail(unsigned int uHash, void (__cdecl *pfnFunctionToAdd)(), const char *szFunctionString, const char *szReadableString, unsigned int uProfileID);
    void ExecuteOne(Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > &) const;
};





















// match: 0x00CB1FF0
inline Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > Asura_FunctionSequencerT<void>::FindListNodeByHash(unsigned int uHash)
{
    Asura_Callback_Void<void> xNullCallback(NULL);
    Asura_FunctionSequencerT<void>::FunctionNode<void> xNodeToFind(uHash, xNullCallback);
    return m_xFunctionSequence.FindIterator(xNodeToFind);
}












// match: 0x00CB1B80
inline void Asura_FunctionSequencerT<void>::FunctionNode<void>::Execute() const { m_xCallback.Execute(); }
// match: 0x00CB1BE0
inline bool Asura_FunctionSequencerT<void>::FunctionNode<void>::IsEnabled() const { return m_bEnabled; }

// match: 0x00CB2FB0
inline const char *Asura_FunctionSequencerT<void>::FunctionNode<void>::GetReadableString() const { return m_szReadableString; }

// match: 0x00CB2FF0
inline bool Asura_FunctionSequencerT<void>::FunctionNode<void>::operator==(const Asura_FunctionSequencerT<void>::FunctionNode<void> &xOther) const { return m_uHashID == xOther.m_uHashID; }























// match: 0x00CB45A0
inline Asura_FunctionSequencerT<void>::StaticInitialisation::StaticInitialisation()
    : m_xFunctionNodePool(36u, 256u, NULL), m_xMempoolHelper(m_xFunctionNodePool)
{
}
// match: 0x00CB44D0
inline Asura_CollectionHelper_AllocationMemPool &Asura_FunctionSequencerT<void>::StaticInitialisation::GetMemPoolHelper() { return m_xMempoolHelper; }





























// match: 0x014E6960
inline void Asura_FunctionSequencer::AddHead(unsigned int uHash, const Asura_Callback_Base<void> &xCallback, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{
    Asura_FunctionSequencerT<void>::AddHead(uHash, xCallback, szFunctionString, szReadableString, uProfileID);
}


























// match: 0x00CB4460
inline Asura_FunctionSequencerT<void>::Asura_FunctionSequencerT()
    : m_xFunctionSequence(&Asura_FunctionSequencerT<void>::s_xStaticInitialisation.GetMemPoolHelper()), m_wszDVSPrefix(NULL)
{
}

// match: 0x00CB4A50
inline Asura_FunctionSequencerT<void>::~Asura_FunctionSequencerT()
{
    UnregisterDVSVariables();
    m_xFunctionSequence.Clear();
}

// match: 0x014FBEF0
// stop: incomplete: lifted draft (SIZE)
inline void Asura_FunctionSequencerT<void>::AddBefore(unsigned int uHash, const Asura_Callback_Base<void> &xCallback, unsigned int uNext, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{
    UnregisterDVSVariables();
    Asura_FunctionSequencerT<void>::FunctionNode<void> xNodeToAdd(uHash, xCallback);
    ASURA_ASSERTF(!m_xFunctionSequence.Contains(xNodeToAdd), "Function '%s' already in function sequencer.\n", szReadableString ? szReadableString : "NULL");
    if (m_xFunctionSequence.Contains(xNodeToAdd)) {
        return;
    }
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > xNextNode = FindListNodeByHash(uNext);
    ASURA_ASSERT(xNextNode.IsValid(), "Unable to find existing function to add before.\n");
    if (!xNextNode.IsValid()) {
        return;
    }
    if (m_xFunctionSequence.Insert(xNextNode, xNodeToAdd)) {
        xNextNode.GetData().SetDebugInfo(szFunctionString, szReadableString, uProfileID);
    } else {
        ASURA_ASSERT(false, "Add failed?");
    }
    RegisterDVSVariables();
} // pdbx: the closing brace's line entry is line 268











// match: 0x00CB1590
// stop: __LINE__ in the asserts is __LINE__Var in ours, a literal in the target: the original is a member of the class template, not an explicit specialisation
inline void Asura_FunctionSequencerT<void>::AddHead(unsigned int uHash, const Asura_Callback_Base<void> &xCallback, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{
    UnregisterDVSVariables();
    Asura_FunctionSequencerT<void>::FunctionNode<void> xNodeToAdd(uHash, xCallback);
    ASURA_ASSERTF(!m_xFunctionSequence.Contains(xNodeToAdd), "Function '%s' already in function sequencer.\n", szReadableString ? szReadableString : "NULL");
    if (m_xFunctionSequence.Contains(xNodeToAdd)) {
        return;
    }
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > xAddedNode = m_xFunctionSequence.GetBegin();
    if (m_xFunctionSequence.Insert(xAddedNode, xNodeToAdd)) {
        xAddedNode.GetData().SetDebugInfo(szFunctionString, szReadableString, uProfileID);
    } else {
        ASURA_ASSERT(false, "PushFront failed?");
    }
    RegisterDVSVariables();
} // pdbx: the closing brace's line entry is line 315












// match: 0x014FC4C0
// stop: incomplete: lifted draft (SIZE)
inline void Asura_FunctionSequencerT<void>::Remove(unsigned int uHash)
{
    UnregisterDVSVariables();
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > xNodeToRemove = FindListNodeByHash(uHash);
    ASURA_ASSERT(xNodeToRemove.IsValid(), "Function not in list. Unable to remove.\n");
    if (!xNodeToRemove.IsValid()) {
        return;
    }
    m_xFunctionSequence.Erase(xNodeToRemove);
    RegisterDVSVariables();
} // pdbx: the closing brace's line entry is line 350















// match: 0x014ED270
// stop: __LINE__ in the asserts is __LINE__Var in ours, a literal in the target: the original is a member of the class template, not an explicit specialisation
inline void Asura_FunctionSequencerT<void>::MoveAfter(unsigned int uMove, unsigned int uPrev)
{
    UnregisterDVSVariables();
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > xEltToMove = FindListNodeByHash(uMove);
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > xEltToMoveAfter = FindListNodeByHash(uPrev);

    ASURA_ASSERT(xEltToMove.IsValid() && xEltToMoveAfter.IsValid(), "Unable to move function, as one or more of the functions specified are not in the list.\n");
    if (xEltToMove.IsValid()) {
        if (!xEltToMoveAfter.IsValid()) {
            return;
        }
        Asura_FunctionSequencerT<void>::FunctionNode<void> xToReAdd(xEltToMove.GetData());
        m_xFunctionSequence.Erase(xEltToMove);
        xEltToMoveAfter.Next();
        m_xFunctionSequence.Insert(xEltToMoveAfter, xToReAdd);
        RegisterDVSVariables();
    }
} // pdbx: the closing brace's line entry is line 383

















// match: 0x00CB1CD0
inline void Asura_FunctionSequencerT<void>::Reset()
{
    UnregisterDVSVariables();
    m_xFunctionSequence.Clear();
}



// match: 0x00CB1A40
inline void Asura_FunctionSequencerT<void>::Execute() const
{
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > xIt = m_xFunctionSequence.BeginIteration();
    while (!xIt.IsDone()) {

        if (xIt.GetData().IsEnabled()) {



            xIt.GetData().Execute();
        }



        xIt.Next();
    }
}
















// match: 0x00CB1D30
inline void Asura_FunctionSequencerT<void>::SetFunctionEnabled(unsigned int uHash, bool bEnable)
{
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > xNode = FindListNodeByHash(uHash);
    if (xNode.IsValid()) {

        xNode.GetData().SetEnabled(bEnable);
    }
}

// match: 0x00D8D240
inline bool Asura_FunctionSequencerT<void>::IsFunctionEnabled(unsigned int uHash)
{
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > xNode = FindListNodeByHash(uHash);
    if (xNode.IsValid()) {

        return xNode.GetData().IsEnabled();
    }

    return false;
}

// match: 0x00CB27E0
static inline void GenerateDVSName(wchar_t *wszDVSName, const unsigned int uNumber, const wchar_t *wszPrefix, const char *szNodeName)
{
    Asura_PrintfToBfr(wszDVSName, L"%s.%02u_%S", 256u, true, wszPrefix, uNumber, szNodeName);
    Asura_StringUtil::ReplaceAllChars(wszDVSName, 32, 95);
}

// match: 0x00CB24A0
inline void Asura_FunctionSequencerT<void>::RegisterDVSVariables()
{
    if (m_wszDVSPrefix == NULL) {
        return;
    }
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > xIt = m_xFunctionSequence.BeginIteration();
    unsigned int uCounter = 1u;
    while (!xIt.IsDone()) {
        Asura_CommandConsole_Restrictions xRestrict(2u);
        Asura_FunctionSequencerT<void>::FunctionNode<void> &xNode = xIt.GetData();
        wchar_t wszName[256];
        GenerateDVSName(wszName, uCounter++, m_wszDVSPrefix, xNode.GetReadableString());
        Asura_CommandConsole::VarBase &xVar = Asura_CommandConsole::AddVar(wszName, &xNode.m_bEnabled);
        if (xNode.m_bDVSReadOnly) {
            xVar.MakeReadOnly();
        }
        xIt.Next();
    }
}

















// match: 0x00CB1E60
inline void Asura_FunctionSequencerT<void>::SetDVSEntryReadOnly(unsigned int uHash)
{
    UnregisterDVSVariables();
    Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > xNodeIt = FindListNodeByHash(uHash);
    if (xNodeIt.IsValid()) {

        xNodeIt.GetData().m_bDVSReadOnly = true;

    }
    RegisterDVSVariables();
} // pdbx: the closing brace's line entry is line 527
// match: 0x00CB1DF0
inline void Asura_FunctionSequencerT<void>::SetDVSPrefix(const wchar_t *wszDVSPrefix)
{
    UnregisterDVSVariables();
    m_wszDVSPrefix = wszDVSPrefix;
    RegisterDVSVariables();
}



















// match: 0x00CB2E10
inline Asura_FunctionSequencerT<void>::FunctionNode<void>::FunctionNode(unsigned int uHashID, const Asura_Callback_Base<void> &xCallback)
    : m_uHashID(uHashID), m_xCallback(xCallback), m_szFunctionString(NULL), m_szReadableString(NULL), m_uProfileID(0u), m_bDVSReadOnly(false), m_bEnabled(true)
{
}


// match: 0x00CB2EB0
inline void Asura_FunctionSequencerT<void>::FunctionNode<void>::SetDebugInfo(const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{

    m_szFunctionString = szFunctionString;
    m_szReadableString = szReadableString;
    m_uProfileID = uProfileID;

}






// match: 0x014F5580
inline void Asura_FunctionSequencer::AddBefore(unsigned int uHash, void (__cdecl *pfnFunctionToAdd)(), unsigned int uNext, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{
    Asura_Callback_Void<void> xCallback(pfnFunctionToAdd);
    Asura_FunctionSequencerT<void>::AddBefore(uHash, xCallback, uNext, szFunctionString, szReadableString, uProfileID);
}
// match: 0x014F5650
inline void Asura_FunctionSequencer::AddAfter(unsigned int uHash, void (__cdecl *pfnFunctionToAdd)(), unsigned int uPrev, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{
    Asura_Callback_Void<void> xCallback(pfnFunctionToAdd);
    Asura_FunctionSequencerT<void>::AddAfter(uHash, xCallback, uPrev, szFunctionString, szReadableString, uProfileID);
}
// match: 0x00CB08A0
inline void Asura_FunctionSequencer::AddHead(unsigned int uHash, void (__cdecl *pfnFunctionToAdd)(), const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{
    Asura_Callback_Void<void> xCallback(pfnFunctionToAdd);
    Asura_FunctionSequencerT<void>::AddHead(uHash, xCallback, szFunctionString, szReadableString, uProfileID);
}
// match: 0x00CB09B0
inline void Asura_FunctionSequencer::AddTail(unsigned int uHash, void (__cdecl *pfnFunctionToAdd)(), const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{
    Asura_Callback_Void<void> xCallback(pfnFunctionToAdd);
    Asura_FunctionSequencerT<void>::AddTail(uHash, xCallback, szFunctionString, szReadableString, uProfileID);
}
