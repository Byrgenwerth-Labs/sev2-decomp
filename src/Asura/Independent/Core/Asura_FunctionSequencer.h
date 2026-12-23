#pragma once

#include "Collections/Asura_CollectionHelper_Allocation.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_Mempool.h"
#include "Interface/Asura_CommandConsole.h"

template <typename T1, typename T2, typename T3> class Asura_ConstIterator_List;
template <typename T1, typename T2, typename T3> class Asura_Iterator_List;
// pdbx: class template (1 instance in PDB)
template <typename T> class Asura_FunctionSequencerT;
template <typename T>
// pdbx: 0x26EB, 36 bytes
class Asura_FunctionSequencerT {
public:
    template <typename T2> class FunctionNode;
    template <typename T2>
    class FunctionNode {
        friend class Asura_FunctionSequencerT<T>;
    public:
        FunctionNode(unsigned int, const Asura_Callback_Base<void> &);
        void SetDebugInfo(const char *, const char *, unsigned int);
        void Execute() const;
        // match: 0x00CB2340
        void SetEnabled(bool bEnabled) { m_bEnabled = bEnabled; }
        bool IsEnabled() const;
        const char *GetFunctionString() const;
        const char *GetReadableString() const;
        bool operator==(const FunctionNode<T> &) const;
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
    typedef FunctionNode<T> TypedFunctionNode;
    typedef Asura_Collection_LinkedList<FunctionNode<T> > FunctionNodeCollection;
    typedef Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > FunctionNodeIterator;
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
    typedef Asura_ConstIterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > FunctionNodeConstIterator;
    Asura_ConstIterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > BeginIteration() const;
    void ExecuteOne(Asura_ConstIterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > &) const;
    void SetFunctionEnabled(unsigned int, bool);
    bool IsFunctionEnabled(unsigned int);
    void OutputToDebugger();
    void SetDVSPrefix(const wchar_t *);
    void SetDVSEntryReadOnly(unsigned int);
    void RegisterDVSVariables();
    void UnregisterDVSVariables();
protected:
    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > FindListNodeByHash(unsigned int);
    /* 0x0000 */ Asura_Collection_LinkedList<FunctionNode<T> > m_xFunctionSequence;
    /* 0x0020 */ const wchar_t *m_wszDVSPrefix;
public:
protected:
    static StaticInitialisation s_xStaticInitialisation;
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
template <typename T> inline typename Asura_FunctionSequencerT<T>::FunctionNodeIterator Asura_FunctionSequencerT<T>::FindListNodeByHash(unsigned int uHash)
{
    Asura_Callback_Void<void> xNullCallback(NULL);
    FunctionNode<T> xNodeToFind(uHash, xNullCallback);
    return m_xFunctionSequence.FindIterator(xNodeToFind);
}












// match: 0x00CB1B80
template <typename T> template <typename T2> inline void Asura_FunctionSequencerT<T>::FunctionNode<T2>::Execute() const { m_xCallback.Execute(); }
// match: 0x00CB1BE0
template <typename T> template <typename T2> inline bool Asura_FunctionSequencerT<T>::FunctionNode<T2>::IsEnabled() const { return m_bEnabled; }

// match: 0x00CB2FB0
template <typename T> template <typename T2> inline const char *Asura_FunctionSequencerT<T>::FunctionNode<T2>::GetReadableString() const { return m_szReadableString; }

// match: 0x00CB2FF0
template <typename T> template <typename T2> inline bool Asura_FunctionSequencerT<T>::FunctionNode<T2>::operator==(const FunctionNode<T> &xOther) const { return m_uHashID == xOther.m_uHashID; }























// match: 0x00CB45A0
template <typename T> inline Asura_FunctionSequencerT<T>::StaticInitialisation::StaticInitialisation()
    : m_xFunctionNodePool(36u, 256u, NULL), m_xMempoolHelper(m_xFunctionNodePool)
{
}
// match: 0x00CB44D0
template <typename T> inline Asura_CollectionHelper_AllocationMemPool &Asura_FunctionSequencerT<T>::StaticInitialisation::GetMemPoolHelper() { return m_xMempoolHelper; }








// static member of a class template: 0x01A48784 for void (match.exe checks a data annotation against the instance name, so it takes none)
template <typename T> typename Asura_FunctionSequencerT<T>::StaticInitialisation Asura_FunctionSequencerT<T>::s_xStaticInitialisation; // data: 0x01A48784



















// match: 0x014E6960
inline void Asura_FunctionSequencer::AddHead(unsigned int uHash, const Asura_Callback_Base<void> &xCallback, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{
    Asura_FunctionSequencerT<void>::AddHead(uHash, xCallback, szFunctionString, szReadableString, uProfileID);
}


























// match: 0x00CB4460
template <typename T> inline Asura_FunctionSequencerT<T>::Asura_FunctionSequencerT()
    : m_xFunctionSequence(&Asura_FunctionSequencerT<T>::s_xStaticInitialisation.GetMemPoolHelper()), m_wszDVSPrefix(NULL)
{
}

// match: 0x00CB4A50
template <typename T> inline Asura_FunctionSequencerT<T>::~Asura_FunctionSequencerT()
{
    UnregisterDVSVariables();
    m_xFunctionSequence.Clear();
}
// match: 0x014FBEF0

template <typename T> inline void Asura_FunctionSequencerT<T>::AddBefore(unsigned int uHash, const Asura_Callback_Base<void> &xCallback, unsigned int uNext, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{
    UnregisterDVSVariables();
    FunctionNode<T> xNodeToAdd(uHash, xCallback);

    ASURA_ASSERTF(!m_xFunctionSequence.Contains( xNodeToAdd ), "Function '%s' already in function sequencer.\n", szReadableString ? szReadableString : "NULL");
    if (m_xFunctionSequence.Contains(xNodeToAdd)) { return; }

    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xNextNode = FindListNodeByHash(uNext);
    ASURA_ASSERT(xNextNode.IsValid(), "Unable to find existing function to add before.\n");
    if (!xNextNode.IsValid()) { return; }

    if (m_xFunctionSequence.Insert(xNextNode, xNodeToAdd)) {

        xNextNode.GetData().SetDebugInfo(szFunctionString, szReadableString, uProfileID);

    } else {

        ASURA_ASSERT(false, "Add failed?");
    }
    RegisterDVSVariables();
}

// match: 0x014FC1D0
template <typename T> inline void Asura_FunctionSequencerT<T>::AddAfter(unsigned int uHash, const Asura_Callback_Base<void> &xCallback, unsigned int uPrev, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{
    UnregisterDVSVariables();
    FunctionNode<T> xNodeToAdd(uHash, xCallback);

    ASURA_ASSERTF(!m_xFunctionSequence.Contains( xNodeToAdd ), "Function '%s' already in function sequencer.\n", szReadableString ? szReadableString : "NULL");
    if (m_xFunctionSequence.Contains(xNodeToAdd)) { return; }

    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xNextNode = FindListNodeByHash(uPrev);
    ASURA_ASSERT(xNextNode.IsValid(), "Unable to find existing function to add after.\n");
    if (!xNextNode.IsValid()) { return; }

    xNextNode.Next();
    if (m_xFunctionSequence.Insert(xNextNode, xNodeToAdd)) {

        xNextNode.GetData().SetDebugInfo(szFunctionString, szReadableString, uProfileID);

    } else {

        ASURA_ASSERT(false, "Add failed?");
    }
    RegisterDVSVariables();
}
// match: 0x00CB1590

template <typename T> inline void Asura_FunctionSequencerT<T>::AddHead(unsigned int uHash, const Asura_Callback_Base<void> &xCallback, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{
    UnregisterDVSVariables();
    FunctionNode<T> xNodeToAdd(uHash, xCallback);
    ASURA_ASSERTF(!m_xFunctionSequence.Contains( xNodeToAdd ), "Function '%s' already in function sequencer.\n", szReadableString ? szReadableString : "NULL");

    if (m_xFunctionSequence.Contains(xNodeToAdd)) { return; }

    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xAddedNode = m_xFunctionSequence.GetBegin();

    if (m_xFunctionSequence.Insert(xAddedNode, xNodeToAdd)) {

        xAddedNode.GetData().SetDebugInfo(szFunctionString, szReadableString, uProfileID);

    } else {

        ASURA_ASSERT(false, "PushFront failed?");
    }
    RegisterDVSVariables();
}

// match: 0x00CB17E0
template <typename T> inline void Asura_FunctionSequencerT<T>::AddTail(unsigned int uHash, const Asura_Callback_Base<void> &xCallback, const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
{
    UnregisterDVSVariables();
    FunctionNode<T> xNodeToAdd(uHash, xCallback);
    ASURA_ASSERTF(!m_xFunctionSequence.Contains( xNodeToAdd ), "Function '%s' already in function sequencer.\n", szReadableString ? szReadableString : "NULL");

    if (m_xFunctionSequence.Contains(xNodeToAdd)) { return; }

    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xAddedNode = m_xFunctionSequence.GetEnd();

    xAddedNode.Next();
    if (m_xFunctionSequence.Insert(xAddedNode, xNodeToAdd)) {

        xAddedNode.GetData().SetDebugInfo(szFunctionString, szReadableString, uProfileID);

    } else {

        ASURA_ASSERT(false, "PushBack failed?");
    }
    RegisterDVSVariables();
}
// match: 0x014FC4C0

template <typename T> inline void Asura_FunctionSequencerT<T>::Remove(unsigned int uHash)
{
    UnregisterDVSVariables();
    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xNodeToRemove = FindListNodeByHash(uHash);
    ASURA_ASSERT(xNodeToRemove.IsValid(), "Function not in list. Unable to remove.\n");
    if (!xNodeToRemove.IsValid()) { return; }

    m_xFunctionSequence.Erase(xNodeToRemove);
    RegisterDVSVariables();
}
















// match: 0x014ED270

template <typename T> inline void Asura_FunctionSequencerT<T>::MoveAfter(unsigned int uMove, unsigned int uPrev)
{
    UnregisterDVSVariables();
    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xEltToMove = FindListNodeByHash(uMove);
    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xEltToMoveAfter = FindListNodeByHash(uPrev);

    ASURA_ASSERT(xEltToMove.IsValid() && xEltToMoveAfter.IsValid(), "Unable to move function, as one or more of the functions specified are not in the list.\n");
    if (!xEltToMove.IsValid() || !xEltToMoveAfter.IsValid()) { return; }

    FunctionNode<T> xToReAdd(xEltToMove.GetData());
    m_xFunctionSequence.Erase(xEltToMove);
    xEltToMoveAfter.Next();
    m_xFunctionSequence.Insert(xEltToMoveAfter, xToReAdd);
    RegisterDVSVariables();
}

// match: 0x00CB1A40
template <typename T> inline void Asura_FunctionSequencerT<T>::Execute() const
{
    Asura_ConstIterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xIt = m_xFunctionSequence.BeginIteration();
    while (!xIt.IsDone()) {

        if (xIt.GetData().IsEnabled()) {



            xIt.GetData().Execute();
        }



        xIt.Next();
    }
}

// match: 0x00CB1CD0
template <typename T> inline void Asura_FunctionSequencerT<T>::Reset()
{
    UnregisterDVSVariables();
    m_xFunctionSequence.Clear();
}





































// match: 0x00CB1D30
template <typename T> inline void Asura_FunctionSequencerT<T>::SetFunctionEnabled(unsigned int uHash, bool bEnable)
{
    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xNode = FindListNodeByHash(uHash);
    if (xNode.IsValid()) {

        xNode.GetData().SetEnabled(bEnable);
    }
}

// match: 0x00D8D240
template <typename T> inline bool Asura_FunctionSequencerT<T>::IsFunctionEnabled(unsigned int uHash)
{
    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xNode = FindListNodeByHash(uHash);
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
template <typename T> inline void Asura_FunctionSequencerT<T>::RegisterDVSVariables()
{
    if (m_wszDVSPrefix == NULL) {
        return;
    }
    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xIt = m_xFunctionSequence.BeginIteration();
    unsigned int uCounter = 1u;
    while (!xIt.IsDone()) {
        Asura_CommandConsole_Restrictions xRestrict(2u);
        FunctionNode<T> &xNode = xIt.GetData();
        wchar_t wszName[256];
        GenerateDVSName(wszName, uCounter++, m_wszDVSPrefix, xNode.GetReadableString());
        Asura_CommandConsole::VarBase &xVar = Asura_CommandConsole::AddVar(wszName, &xNode.m_bEnabled);
        if (xNode.m_bDVSReadOnly) {
            xVar.MakeReadOnly();
        }
        xIt.Next();
    }
}


// match: 0x00CB2860
template <typename T> inline void Asura_FunctionSequencerT<T>::UnregisterDVSVariables()
{
    if (m_wszDVSPrefix == NULL) { return; }
    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xIt = m_xFunctionSequence.BeginIteration();
    unsigned int uCounter = 1u;
    while (!xIt.IsDone()) {

        FunctionNode<T> &xNode = xIt.GetData();
        wchar_t wszName[256];
        GenerateDVSName(wszName, uCounter++, m_wszDVSPrefix, xNode.GetReadableString());
        if (Asura_CommandConsole::VarExists(wszName)) {

            Asura_CommandConsole::RemoveVar(wszName, false);
        }
        xIt.Next();
    }
}

// match: 0x00CB1E60
template <typename T> inline void Asura_FunctionSequencerT<T>::SetDVSEntryReadOnly(unsigned int uHash)
{
    UnregisterDVSVariables();
    Asura_Iterator_List<Asura_Collection_LinkedList<FunctionNode<T> >,FunctionNode<T>,Asura_CollectionNode_DoublyLinkedList_Base<FunctionNode<T> > > xNodeIt = FindListNodeByHash(uHash);
    if (xNodeIt.IsValid()) {

        xNodeIt.GetData().m_bDVSReadOnly = true;

    }
    RegisterDVSVariables();
}
// match: 0x00CB1DF0
template <typename T> inline void Asura_FunctionSequencerT<T>::SetDVSPrefix(const wchar_t *wszDVSPrefix)
{
    UnregisterDVSVariables();
    m_wszDVSPrefix = wszDVSPrefix;
    RegisterDVSVariables();
}



















// match: 0x00CB2E10
template <typename T> template <typename T2> inline Asura_FunctionSequencerT<T>::FunctionNode<T2>::FunctionNode(unsigned int uHashID, const Asura_Callback_Base<void> &xCallback)
    : m_uHashID(uHashID), m_xCallback(xCallback), m_szFunctionString(NULL), m_szReadableString(NULL), m_uProfileID(0u), m_bDVSReadOnly(false), m_bEnabled(true)
{
}


// match: 0x00CB2EB0
template <typename T> template <typename T2> inline void Asura_FunctionSequencerT<T>::FunctionNode<T2>::SetDebugInfo(const char *szFunctionString, const char *szReadableString, unsigned int uProfileID)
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
