#pragma once

class Asura_Bounding_Box;
class Asura_OBB;

// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_Physics_SpatialHash_Entry {
public:
    Asura_Physics_SpatialHash_Entry(T *const, const unsigned int, Asura_Physics_SpatialHash_Entry<T> *const);
    ~Asura_Physics_SpatialHash_Entry();
    T *GetData() const;
    bool Contains(const T *const) const;
    Asura_OBB CreateOBB() const;
    const Asura_Bounding_Box &GetBroadphaseAABB() const;
    bool IsIgnore() const;
    bool IsExternallyControlled() const;
    bool HasHandle(const int) const;
    unsigned int GetHashID() const;
    Asura_Physics_SpatialHash_Entry<T> *GetNext() const;
private:
    /* 0x0000 */ T *m_pxData;
    /* 0x0004 */ unsigned int m_uHash;
    /* 0x0008 */ Asura_Physics_SpatialHash_Entry<T> *m_pxNextEntry;
};

// pdbx: class templates owned here that were not generalised:
//   Asura_Physics_SpatialHash (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
