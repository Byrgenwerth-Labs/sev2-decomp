#pragma once

#define ASURA_INVALID_HANDLE -1

class Asura_Tracking_Handle_List;














// vtable: 0x019194FC
class Asura_Handle_List {
public:
    // match: 0x00B3B480
    Asura_Handle_List(int size)
    {

        List = new int[size];
        Position = 0;
        Size = size;

        for (int i = 0; i < size; i++) {

            List[i] = i;
        }
    }
    // match: 0x00B3B660
    virtual ~Asura_Handle_List() {
        delete[] List;
    }

    // match: 0x00BC5E10
    void Reset()
    {
        Position = 0;

        for (int i = 0; i < Size; ++i) {

            List[i] = i;
        }
    }
    // match: 0x00B3A680
    bool GetNewHandle(int &handle)
    {
        if (Position < Size) {

            handle = List[Position++];
            return true;
        }

        handle = ASURA_INVALID_HANDLE;

        return false;
    }
    // match: 0x00B3B570
    virtual void ReleaseHandle(int handle)
    {
        if (Position > 0 && handle != ASURA_INVALID_HANDLE) {

            List[--Position] = handle;
        }
    }
    // match: 0x00C3D060
    int GetNumberOfActiveHandles() const
    {
        return Position;
    }
    // match: 0x00C3D1D0
    int GetTotalNumberOfHandles() const
    {
        return Size;
    }
    // match: 0x00B3A8A0
    bool IsValidHandle(int iHandle) const
    {
        return (iHandle >= 0 && iHandle < Size);
    }

protected:
    int *List;
    int Size;
    int Position;
};

class Asura_Tracking_Handle_List_Iterator {
public:
    Asura_Tracking_Handle_List_Iterator(const Asura_Tracking_Handle_List_Iterator &);

    // match: 0x00B36DA0
    Asura_Tracking_Handle_List_Iterator()
    {

        m_pxObjectToIterate = NULL;
        m_iIterationIndex = 0;
    }
    // match: 0x00B367E0
    Asura_Tracking_Handle_List_Iterator(Asura_Tracking_Handle_List *pxObjectToIterate) {

        m_pxObjectToIterate = pxObjectToIterate;
        m_iIterationIndex = 0;
    }

    void Begin();




    // match: 0x00B36730
    bool End() const
    {
        return m_iIterationIndex < 0;
    }
    // match: 0x00B36AE0
    void Next() {
        m_iIterationIndex--;
    }
    int GetCurrentHandle() const;

private:
    Asura_Tracking_Handle_List *m_pxObjectToIterate;
    int m_iIterationIndex;
};


// vtable: 0x019194F0
class Asura_Tracking_Handle_List : public Asura_Handle_List {
    friend class Asura_Tracking_Handle_List_Iterator;
public:
    typedef Asura_Tracking_Handle_List_Iterator Iterator;

    // match: 0x00B3B410
    Asura_Tracking_Handle_List(int size) : Asura_Handle_List(size)
    {
    }
    // match: 0x00B3B6E0
    virtual void ReleaseHandle(int handle)
    {
        for (int i = 0; i < Position; i++) {

            if (List[i] == handle) {

                List[i] = List[--Position];
                List[Position] = handle;
                return;
            }
        }
        ASURA_ASSERT(0, "Handle not found in active list");
    }
    // match: 0x00B36780
    Asura_Tracking_Handle_List_Iterator GetIterator()
    {
        return Asura_Tracking_Handle_List_Iterator(this);
    }

    void Traverse(void (__cdecl *)(int));







    // match: 0x00B3A910
    bool IsActiveHandle(int iHandle) const
    {
        for (int i = 0; i < Position; i++) {
            if (List[i] == iHandle)
                return true;
        }
        return false;
    }

};

// match: 0x00B36840
inline void Asura_Tracking_Handle_List_Iterator::Begin()
{
    m_iIterationIndex = m_pxObjectToIterate->Position - 1;
}
// match: 0x00B36890
inline int Asura_Tracking_Handle_List_Iterator::GetCurrentHandle() const
{
    ASURA_ASSERT(m_iIterationIndex >= 0, "Bad iteration handle");
    return m_pxObjectToIterate->List[m_iIterationIndex];
}

// match: 0x011C2850
// Asura_Tracking_Handle_List::Traverse
inline void Asura_Tracking_Handle_List::Traverse(void (__cdecl *function)(int))
{
    Asura_Tracking_Handle_List_Iterator xTraversePosition = GetIterator();
    for (xTraversePosition.Begin(); !xTraversePosition.End(); xTraversePosition.Next()) {
        function(xTraversePosition.GetCurrentHandle());
    }
}
