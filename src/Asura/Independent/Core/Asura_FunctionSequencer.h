#pragma once

#include "Collections/Asura_CollectionHelper_Allocation.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_Mempool.h"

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
