#pragma once

class Asura_Chunk_File_Stream;

// pdbx: class template (11 instances in PDB)
template <typename T>
class Asura_HeapArray {
public:
    Asura_HeapArray();
private:
    Asura_HeapArray(const Asura_HeapArray<T> &);
public:
    ~Asura_HeapArray();
    void Clear();
    void SetSize(const unsigned int);
    void Shrink(const unsigned int);
    unsigned int Size() const;
    const T &operator[](const unsigned int) const;
    T &operator[](const unsigned int);
    bool Process(Asura_Chunk_File_Stream &);
    void RemoveElement(const unsigned int);
private:
    Asura_HeapArray<T> &operator=(const Asura_HeapArray<T> &);
    /* 0x0000 */ unsigned int m_uArraySize;
    /* 0x0004 */ T *m_ptArray;
};
