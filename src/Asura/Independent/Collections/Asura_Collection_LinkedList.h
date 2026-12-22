#pragma once

#include "Collections/Asura_Collection.h"
#include "Collections/Asura_Iterator_ListData.h"
#include <new>
#include "Core/Asura_MemoryManagement_DebugOff.h"
// guess: T denotes the stored type in the PDB instantiations.


























































































































































































































template<class T>
class Asura_CollectionNode_DoublyLinkedList_Base {
public:
    Asura_CollectionNode_DoublyLinkedList_Base();
    void SetData(typename Asura_Collection_Param<T>::Type);
    const T &GetData() const;
    const T *GetDataPointer() const;
    // match: 0x010CBFF0
    void SetPrevious(Asura_CollectionNode_DoublyLinkedList_Base *pxNode) { m_pxPrevious = pxNode; }
    // match: 0x010CC040
    void SetNext(Asura_CollectionNode_DoublyLinkedList_Base *pxNode) { m_pxNext = pxNode; }
    // match: 0x00B4BDE0
    T &GetData() { return *m_pxData; }
    // match: 0x00C79EF0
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
    Asura_CollectionNode_DoublyLinkedList(typename Asura_Collection_Param<T>::Type xData);

private:
    Asura_CollectionNode_DoublyLinkedList();
    T m_xData;
};


























// match: 0x00C940C0
template<class T>
Asura_CollectionNode_DoublyLinkedList_Base<T>::Asura_CollectionNode_DoublyLinkedList_Base()
    : m_pxData(0), m_pxPrevious(0), m_pxNext(0)
{
}

// match: 0x00C94040
template<class T>
Asura_CollectionNode_DoublyLinkedList<T>::Asura_CollectionNode_DoublyLinkedList(typename Asura_Collection_Param<T>::Type xData)
    : m_xData(xData)
{
    m_pxData = &m_xData;
}



template<class T>
class Asura_Collection_LinkedList : public Asura_Collection {
public:
    typedef Asura_Collection PARENT;

    // match: 0x00C98C30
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

    friend class Asura_ConstIterator_List<THIS_CLASS, DataType, NodeBaseType>;

    // match: 0x01294310
    bool Insert(typename Asura_Collection_Param<T>::Type xData) { return PushBack(xData); }
    // match: 0x00C92340
    bool Insert(Iterator &xIterator, typename Asura_Collection_Param<T>::Type xData)
    {
        NodeBaseType *pxNewNode = InsertReturningNode(xIterator, xData);
        xIterator = Asura_CollectionIterator_Factory<Iterator>::Create(*this, pxNewNode);
        return pxNewNode != NULL;
    }

    // match: 0x00C79E40
    DataType *GetBack() { return m_xBackSentinel.GetPrevious()->GetDataPointer(); }
    // match: 0x00C98CC0
    ~Asura_Collection_LinkedList()
    {
        Clear();
    }


    // match: 0x00C98E60
    bool Erase(Iterator &xIterator)
    {
        NodeBaseType *pxCurrentNode = xIterator.GetCurrentNode();
        xIterator.Next();
        return EraseNode(pxCurrentNode);
    }
    // match: 0x01536900
    const DataType *GetBack() const { return m_xBackSentinel.GetPrevious()->GetDataPointer(); }
    // match: 0x00C97B60
    DataType *GetFront() { return m_xFrontSentinel.GetNext()->GetDataPointer(); }
    // match: 0x01536960
    const DataType *GetFront() const { return m_xFrontSentinel.GetNext()->GetDataPointer(); }
    // match: 0x018100A0
    Iterator FindIterator(typename Asura_Collection_Param<T>::Type xTarget)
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


    // match: 0x00B4A630
    unsigned int GetSize() const { return m_uSize; }
    // match: 0x010353F0
    bool IsEmpty() const { return m_uSize == 0; }
    // match: 0x00C923E0
    Iterator GetBegin() { return Asura_CollectionIterator_Factory<Iterator>::Create(*this); }
    // match: 0x00B6AD00
    ConstIterator GetBegin() const { return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this); }
    // match: 0x00B7DA90
    Iterator GetEnd() { return Asura_CollectionIterator_Factory<Iterator>::Create(*this, GetBackSentinel()); }
    // match: 0x017923D0
    ConstIterator GetEnd() const { return Asura_CollectionIterator_Factory<ConstIterator>::Create(*this, GetBackSentinel()); }
    // match: 0x00B7CD20
    Iterator BeginIteration() { return GetBegin(); }
    // match: 0x00B694C0
    ConstIterator BeginIteration() const { return GetBegin(); }
    // match: 0x012B73B0
    SaveIterator BeginSaveIteration() const {
        return Asura_CollectionIterator_Factory<SaveIterator>::Create(*this);
    }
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
    NodeBaseType *InsertReturningNode(Iterator &xIterator, typename Asura_Collection_Param<T>::Type xData)
    {
        NodeBaseType *const pxCurrentNode = xIterator.GetCurrentNode();
        NodeBaseType *pxNewNode = NULL;
        if (pxCurrentNode) {
            pxNewNode = InsertBetweenNodes(pxCurrentNode->GetPrevious(), pxCurrentNode, xData);
        }
        return pxNewNode;
    }

    // match: 0x00C99940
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










    // match: 0x01810510
    NodeBaseType *FindNode(typename Asura_Collection_Param<T>::Type xTarget)
    {
        for (Iterator xIterator = GetBegin(); xIterator.IsIterating(); xIterator.Next()) {

            if (xIterator.GetData() == xTarget) {

                return xIterator.GetCurrentNode();
            }
        }

        return NULL;
    }
public:
    // match: 0x00CB2C30
    bool Contains(typename Asura_Collection_Param<T>::Type xTarget) const {
        ConstIterator xIterator = FindIterator(xTarget);

        return xIterator.IsIterating();
    }
private:






    // match: 0x010CBEE0
    NodeBaseType *InsertBetweenNodes(NodeBaseType *pxPreviousNode, NodeBaseType *pxNextNode, typename Asura_Collection_Param<T>::Type xData)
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
public:
    // match: 0x00CB32F0
    ConstIterator FindIterator(typename Asura_Collection_Param<T>::Type xTarget) const
    {
        ConstIterator xIterator = GetBegin();
        while (xIterator.IsIterating()) {
            if (xIterator.GetData() == xTarget) {
                return xIterator;
            } else {
                xIterator.Next();
            }
        }
        return xIterator;
    }

public:
    // match: 0x00D97630
    Iterator InsertReturningIterator(typename Asura_Collection_Param<T>::Type xData)
    {
        NodeBaseType *pxNewNode = InsertBetweenNodes(m_xBackSentinel.GetPrevious(), GetBackSentinel(), xData);
        return Asura_CollectionIterator_Factory<Iterator>::Create(*this, pxNewNode);
    }

private:












public:
    // match: 0x00C98D20
    bool PushBack(typename Asura_Collection_Param<T>::Type xData)
    {
        NodeBaseType *pxNewNode = InsertBetweenNodes(m_xBackSentinel.GetPrevious(), &m_xBackSentinel, xData);

        return pxNewNode != NULL;
    }

    // match: 0x010CBE60
    bool PushFront(typename Asura_Collection_Param<T>::Type xData)
    {
        NodeBaseType *pxNewNode = InsertBetweenNodes(&m_xFrontSentinel, m_xFrontSentinel.GetNext(), xData);

        return pxNewNode != 0;
    }


    // match: 0x01296020
    Asura_Collection_LinkedList(const THIS_CLASS &xOther)
        : PARENT(xOther),
          m_uSize(0)
    {
        InitialiseSentinels();


        for (ConstIterator xIterator = xOther.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {

            typename Asura_Collection_Param<T>::Type xData = xIterator.GetData();

            PushBack(xData);
        }
    }

    // match: 0x01296140
    THIS_CLASS &operator=(const THIS_CLASS &xOther)
    {

        if (this != &xOther) {


            PARENT::operator=(xOther);


            Clear();


            for (ConstIterator xIterator = xOther.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {

                typename Asura_Collection_Param<T>::Type xData = xIterator.GetData();

                PushBack(xData);
            }
        }

        return *this;
    }

    // match: 0x01810020
    bool FindAndErase(typename Asura_Collection_Param<T>::Type xTarget)
    {
        NodeBaseType *pxCurrentNode = FindNode(xTarget);

        if (!pxCurrentNode) {

            return false;

        } else {

            return EraseNode(pxCurrentNode);
        }
    }


    // match: 0x00C7A190
    bool PopBack() {
        return EraseNode(m_xBackSentinel.GetPrevious());
    }
    // match: 0x0119E550
    bool PopFront()
    {
        return EraseNode(m_xFrontSentinel.GetNext());
    }
private:




    // match: 0x010CC090
    NodeBaseType *AllocateNode(typename Asura_Collection_Param<T>::Type xData)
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
