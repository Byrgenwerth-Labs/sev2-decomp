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
    Asura_Tracking_Handle_List_Iterator(Asura_Tracking_Handle_List *);
    Asura_Tracking_Handle_List_Iterator();
    void Begin();
    bool End() const;
    void Next();
    int GetCurrentHandle() const;

private:
    Asura_Tracking_Handle_List *m_pxObjectToIterate;
    int m_iIterationIndex;
};

// vtable: 0x019194F0
class Asura_Tracking_Handle_List : public Asura_Handle_List {
public:
    typedef Asura_Tracking_Handle_List_Iterator Iterator;

    Asura_Tracking_Handle_List(int);
    virtual void ReleaseHandle(int);
    Asura_Tracking_Handle_List_Iterator GetIterator();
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
