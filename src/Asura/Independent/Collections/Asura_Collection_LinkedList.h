#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Iterator_ListData.h"
#include <new>
#include "Core/Asura_MemoryManagement_DebugOff.h"
// guess: T denotes the stored type in the PDB instantiations.


























































































































































// match: 0x00CB2F10
inline Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >::BeginIteration() { return GetBegin(); }

















// guess: pointer and unsigned int instances pass xData by value, class instances by const reference.
template<class T> struct Asura_ListArgument {
    typedef const T &Type;
};

template<class T> struct Asura_ListArgument<T *> {
    typedef T *const Type;
};

template<> struct Asura_ListArgument<unsigned int> {
    typedef const unsigned int Type;
};


































template<class T>
class Asura_CollectionNode_DoublyLinkedList_Base {
public:
    Asura_CollectionNode_DoublyLinkedList_Base();
    void SetData(const T &);

    // match: 0x010CBFF0
    void SetPrevious(Asura_CollectionNode_DoublyLinkedList_Base *pxNode) { m_pxPrevious = pxNode; }
    // match: 0x010CC040
    void SetNext(Asura_CollectionNode_DoublyLinkedList_Base *pxNode) { m_pxNext = pxNode; }
    const T &GetData() const;
    T &GetData() { return *m_pxData; }
    const T *GetDataPointer() const;
    T *GetDataPointer() { return m_pxData; }
    const Asura_CollectionNode_DoublyLinkedList_Base *GetPrevious() const;
    // match: 0x010CC670
    Asura_CollectionNode_DoublyLinkedList_Base *GetPrevious() { return m_pxPrevious; }
    const Asura_CollectionNode_DoublyLinkedList_Base *GetNext() const;
    // match: 0x01035340
    Asura_CollectionNode_DoublyLinkedList_Base *GetNext() { return m_pxNext; }

    // match: 0x010CCA60
    bool IsSentinel() const { return m_pxData == 0; }

protected:
    T *m_pxData;
    Asura_CollectionNode_DoublyLinkedList_Base *m_pxPrevious;
    Asura_CollectionNode_DoublyLinkedList_Base *m_pxNext;
};

template<class T>
class Asura_CollectionNode_DoublyLinkedList : public Asura_CollectionNode_DoublyLinkedList_Base<T> {
    typedef Asura_CollectionNode_DoublyLinkedList_Base<T> PARENT;

public:
    Asura_CollectionNode_DoublyLinkedList(typename Asura_ListArgument<T>::Type xData);

private:
    Asura_CollectionNode_DoublyLinkedList();
    T m_xData;
};

























// match: 0x00C940C0
// Asura_DLC_Asset_TypeInfo instantiation.
template<class T>
Asura_CollectionNode_DoublyLinkedList_Base<T>::Asura_CollectionNode_DoublyLinkedList_Base()
    : m_pxData(0), m_pxPrevious(0), m_pxNext(0)
{
}
// Asura_DLC_Asset_TypeInfo instantiation.
template<class T>
Asura_CollectionNode_DoublyLinkedList<T>::Asura_CollectionNode_DoublyLinkedList(typename Asura_ListArgument<T>::Type xData)
    : m_xData(xData)
{
    m_pxData = &m_xData;
}

template<class T> struct Asura_Collection_LinkedList_Param { typedef const T &Type; };
template<> struct Asura_Collection_LinkedList_Param<unsigned int> { typedef const unsigned int Type; };
template<class T> struct Asura_Collection_LinkedList_Param<T *> { typedef T *const Type; };
template<class T>
class Asura_Collection_LinkedList : public Asura_Collection {
public:
    typedef Asura_Collection PARENT;
    // match: 0x00C98C30
    // Asura_DLC_Asset_TypeInfo instantiation.
    Asura_Collection_LinkedList(Asura_CollectionHelper_Allocation *pxAllocator = 0)
        : PARENT(pxAllocator),
          m_uSize(0)
    {
        InitialiseSentinels();
    }

    typedef Asura_Collection_LinkedList<T> THIS_CLASS;
    typedef Asura_CollectionNode_DoublyLinkedList_Base<T> NodeBaseType;
    typedef T DataType;
    typedef T SerialisationDataType;
    typedef Asura_CollectionTag_UnsortedData CategoryType;
    typedef Asura_Iterator_List<THIS_CLASS, DataType, NodeBaseType> Iterator;
    typedef Asura_ConstIterator_List<THIS_CLASS, DataType, NodeBaseType> ConstIterator;
    typedef ConstIterator SaveIterator;
    typedef Asura_CollectionNode_DoublyLinkedList<T> NodeType;

    Asura_Collection_LinkedList(const THIS_CLASS &);
    THIS_CLASS &operator=(const THIS_CLASS &);
    friend class Asura_ConstIterator_List<THIS_CLASS, DataType, NodeBaseType>;
    bool Insert(const DataType &);
    bool Insert(Iterator &xIterator, typename Asura_ListArgument<T>::Type xData)
    {
        NodeBaseType *pxNewNode = InsertReturningNode(xIterator, xData);
        xIterator = Asura_CollectionIterator_Factory<Iterator>::Create(*this, pxNewNode);
        return pxNewNode != NULL;
    }
    Iterator InsertReturningIterator(const DataType &);


    // match: 0x00C98CC0
    // Asura_DLC_Asset_TypeInfo instantiation.
    ~Asura_Collection_LinkedList()
    {
        Clear();
    }

    bool PopBack();
    // PopFront defined below on its PDB line (640)
    bool Erase(Iterator &xIterator)
    {
        NodeBaseType *pxCurrentNode = xIterator.GetCurrentNode();
        xIterator.Next();
        return EraseNode(pxCurrentNode);
    }
    bool FindAndErase(typename Asura_Collection_LinkedList_Param<DataType>::Type);
    DataType *GetBack();
    const DataType *GetBack() const;
    DataType *GetFront() { return m_xFrontSentinel.GetNext()->GetDataPointer(); }
    const DataType *GetFront() const;
    Iterator FindIterator(typename Asura_ListArgument<T>::Type xTarget)
    {
        Iterator xIterator = GetBegin();

        while (xIterator.IsIterating()) {

            if (xIterator.GetData() == xTarget) {
                return xIterator;
            } else {
                xIterator.Next();
            }
        }

        return xIterator;
    }
    ConstIterator FindIterator(const DataType &) const;
    bool Contains(const DataType &) const;
    unsigned int GetSize() const;
    // match: 0x010353F0
    bool IsEmpty() const { return m_uSize == 0; }
    // match: 0x00C923E0
    Iterator GetBegin() { return Asura_CollectionIterator_Factory<Iterator>::Create(*this); }
    ConstIterator GetBegin() const { return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this); }
    Iterator GetEnd() { return Asura_CollectionIterator_Factory<Iterator>::Create(*this, GetBackSentinel()); }
    ConstIterator GetEnd() const;
    Iterator BeginIteration() { return GetBegin(); }
    ConstIterator BeginIteration() const { return GetBegin(); }
    SaveIterator BeginSaveIteration() const;



    // match: 0x010CC710
    void Clear()
    {
        NodeBaseType *pxNode = m_xFrontSentinel.GetNext();

        while (pxNode != &m_xBackSentinel) {

            NodeBaseType *pxNextNode = pxNode->GetNext();

            DeallocateNode(pxNode);
            pxNode = pxNextNode;
        }

        m_uSize = 0;


        InitialiseSentinels();
    }

private:
    mutable NodeBaseType m_xBackSentinel;
    mutable NodeBaseType m_xFrontSentinel;
    unsigned int m_uSize;

    // match: 0x010CC630
    NodeBaseType *GetBackSentinel() const { return &m_xBackSentinel; }
    // match: 0x010354B0
    NodeBaseType *GetFrontSentinel() const { return &m_xFrontSentinel; }
    // match: 0x00C92840
    NodeBaseType *InsertReturningNode(Iterator &xIterator, typename Asura_ListArgument<T>::Type xData)
    {
        NodeBaseType *const pxCurrentNode = xIterator.GetCurrentNode();
        NodeBaseType *pxNewNode = NULL;
        if (pxCurrentNode) {
            pxNewNode = InsertBetweenNodes(pxCurrentNode->GetPrevious(), pxCurrentNode, xData);
        }
        return pxNewNode;
    }
    NodeBaseType *FindNode(const DataType &);
    bool EraseNode(NodeBaseType *pxNode)
    {
        if (!pxNode || pxNode->IsSentinel()) {
            return false;
        } else {
            NodeBaseType *pxPreviousNode = pxNode->GetPrevious();
            NodeBaseType *pxNextNode = pxNode->GetNext();

            pxPreviousNode->SetNext(pxNextNode);
            pxNextNode->SetPrevious(pxPreviousNode);

            DeallocateNode(pxNode);

            --m_uSize;

            return true;
        }
    }

































// match: 0x00CB2C30
inline bool Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >::Contains(const Asura_FunctionSequencerT<void>::FunctionNode<void> &xTarget) const
{
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > xIterator = FindIterator(xTarget);

    return xIterator.IsIterating();
}






    // match: 0x010CBEE0
    NodeBaseType *InsertBetweenNodes(NodeBaseType *pxPreviousNode, NodeBaseType *pxNextNode, typename Asura_ListArgument<T>::Type xData)
    {
        ASURA_ASSERT(pxPreviousNode != pxNextNode, "Previous and Next node pointers should be different");

        NodeBaseType *pxNewNode = AllocateNode(xData);


        if (pxNewNode) {


            pxNewNode->SetPrevious(pxPreviousNode);
            pxNewNode->SetNext(pxNextNode);

            pxPreviousNode->SetNext(pxNewNode);
            pxNextNode->SetPrevious(pxNewNode);

            ++m_uSize;
        }

        return pxNewNode;
    }

























// match: 0x00CB29E0
inline bool Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >::Insert(Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > &xIterator, const Asura_FunctionSequencerT<void>::FunctionNode<void> &xData)
{
    Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > *pxNewNode;
    pxNewNode = InsertReturningNode(xIterator, xData);


    xIterator = Asura_CollectionIterator_Factory<Asura_Iterator_List<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_FunctionSequencerT<void>::FunctionNode<void>,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > > >::Create<Asura_Collection_LinkedList<Asura_FunctionSequencerT<void>::FunctionNode<void> >,Asura_CollectionNode_DoublyLinkedList_Base<Asura_FunctionSequencerT<void>::FunctionNode<void> > >(*this, pxNewNode);

    return pxNewNode != NULL;
}

public:
    bool PushBack(typename Asura_ListArgument<T>::Type xData)
    {
        NodeBaseType *pxNewNode = InsertBetweenNodes(m_xBackSentinel.GetPrevious(), &m_xBackSentinel, xData);

        return pxNewNode != NULL;
    }

    // match: 0x010CBE60
    bool PushFront(const DataType &xData)
    {
        NodeBaseType *pxNewNode = InsertBetweenNodes(&m_xFrontSentinel, m_xFrontSentinel.GetNext(), xData);

        return pxNewNode != 0;
    }






























































    // match: 0x0119E550
    bool PopFront()
    {
        return EraseNode(m_xFrontSentinel.GetNext());
    }
private:




    // match: 0x010CC090
    NodeBaseType *AllocateNode(typename Asura_ListArgument<T>::Type xData)
    {
        NodeType *pxNewNode;


        if (!m_pxAllocator) {

            pxNewNode = new (__FILE__, __LINE__, 0) NodeType(xData);

        } else {

            m_pxAllocator->Allocate(pxNewNode);


            if (pxNewNode) {


                new (pxNewNode) NodeType(xData);
            }
        }


        return pxNewNode;
    }


    // match: 0x010CC7C0
    void DeallocateNode(NodeBaseType *pxNode)
    {
        if (pxNode) {

            ASURA_ASSERT(!pxNode->IsSentinel(), "Should not attempt to deallocate sentinel nodes");


            NodeType *pxDataNode = static_cast<NodeType *>(pxNode);


            if (!m_pxAllocator) {


                delete pxDataNode;

            } else {


                pxDataNode->~NodeType();


                m_pxAllocator->Deallocate(pxDataNode);
            }
        }
    }


    // match: 0x010CC440
    void InitialiseSentinels()
    {
        ASURA_ASSERT(IsEmpty(), "Calling this function on a list that isn't empty will cause memory leaks as allocated nodes will be lost");


        m_xBackSentinel.SetNext(&m_xBackSentinel);
        m_xFrontSentinel.SetPrevious(&m_xFrontSentinel);


        m_xBackSentinel.SetPrevious(&m_xFrontSentinel);
        m_xFrontSentinel.SetNext(&m_xBackSentinel);

        ASURA_ASSERT(GetFrontSentinel()->GetPrevious() == GetFrontSentinel(), "Front sentinel's previous pointer should reference self");
        ASURA_ASSERT(GetBackSentinel()->GetNext() == GetBackSentinel(), "Back sentinel's next pointer should reference self");
    }
};

#include "Core/Asura_MemoryManagement_DebugOn.h"
