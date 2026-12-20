#pragma once

#define ASURA_INVALID_HANDLE -1

class Asura_Tracking_Handle_List;

// vtable: 0x019194FC
class Asura_Handle_List {
public:
    Asura_Handle_List(int);
    virtual ~Asura_Handle_List();
    void Reset();
    bool GetNewHandle(int &);
    virtual void ReleaseHandle(int);
    int GetNumberOfActiveHandles() const;
    int GetTotalNumberOfHandles() const;
    bool IsValidHandle(int) const;

protected:
    int *List;
    int Size;
    int Position;
};

class Asura_Tracking_Handle_List_Iterator {
public:
    Asura_Tracking_Handle_List_Iterator(const Asura_Tracking_Handle_List_Iterator &);
    // match: 0x00B367E0
    Asura_Tracking_Handle_List_Iterator(Asura_Tracking_Handle_List *pxObjectToIterate)
    {
        m_pxObjectToIterate = pxObjectToIterate;
        m_iIterationIndex = 0;
    }
    // match: 0x00B36DA0
    Asura_Tracking_Handle_List_Iterator()
    {
        m_pxObjectToIterate = NULL;
        m_iIterationIndex = 0;
    }
    void Begin();
    // match: 0x00B36730
    bool End() const { return m_iIterationIndex < 0; }
    // match: 0x00B36AE0
    void Next() { m_iIterationIndex--; }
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

    Asura_Tracking_Handle_List(int);
    virtual void ReleaseHandle(int);
    // match: 0x00B36780
    Asura_Tracking_Handle_List_Iterator GetIterator() { return Asura_Tracking_Handle_List_Iterator(this); }
    void Traverse(void (__cdecl *)(int));
    bool IsActiveHandle(int) const;
};























// match: 0x00BC5E10
inline void Asura_Handle_List::Reset()
{
    Position = 0;

    for (int i = 0; i < Size; ++i) {
        List[i] = i;
    }
}

// match: 0x00C3D060
inline int Asura_Handle_List::GetNumberOfActiveHandles() const
{
    return Position;
}
// match: 0x00C3D1D0
inline int Asura_Handle_List::GetTotalNumberOfHandles() const
{
    return Size;
}








































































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
