#pragma once

class Asura_Chunk_File_Stream;

template <class T>
class Asura_HeapArray {
public:
    Asura_HeapArray();
private:
    Asura_HeapArray(const Asura_HeapArray<T> &);
public:
    ~Asura_HeapArray();

    void Clear();
    void SetSize(const unsigned int uSize);
    void Shrink(const unsigned int uSize);
    unsigned int Size() const;
    const T &operator[](const unsigned int uIndex) const;
    T &operator[](const unsigned int uIndex);
    bool Process(Asura_Chunk_File_Stream &);
    void RemoveElement(const unsigned int);

private:
    Asura_HeapArray<T> &operator=(const Asura_HeapArray<T> &);
    unsigned int m_uArraySize;
    T *m_ptArray;
};



































































// match: 0x00C23340
template <class T>
inline T &Asura_HeapArray<T>::operator[](const unsigned int uIndex)
{
    ASURA_ASSERT(NULL != this->m_ptArray, "Array has not be allocated.");
    ASURA_ASSERTF(uIndex < this->m_uArraySize, "Trying to access array item %d. The Array only has %d items.", uIndex, this->m_uArraySize);

    T &xData = this->m_ptArray[uIndex];

    return xData;
}
// match: 0x00E6C160
template <class T>
inline const T &Asura_HeapArray<T>::operator[](const unsigned int uIndex) const
{
    ASURA_ASSERT(NULL != this->m_ptArray, "Array has not be allocated.");
    ASURA_ASSERTF(uIndex < this->m_uArraySize, "Trying to access array item %d. The Array only has %d items.", uIndex, this->m_uArraySize);

    const T &xData = this->m_ptArray[uIndex];

    return xData;
}
// match: 0x00C23290
template <class T>
inline unsigned int Asura_HeapArray<T>::Size() const
{

    ASURA_ASSERT(NULL != this->m_ptArray || 0 == this->m_uArraySize, "Asura_HeapArray Mismatch in the data pointer and the size.");

    return this->m_uArraySize;
}


// match: 0x00C5BAD0
template <class T>
inline void Asura_HeapArray<T>::Clear()
{
    delete[] this->m_ptArray;
    this->m_ptArray = NULL;
    this->m_uArraySize = 0;
}

// match: 0x00C23000
template <class T>
inline void Asura_HeapArray<T>::SetSize(const unsigned int uSize)
{
    ASURA_ASSERTF(NULL == this->m_ptArray, "Asura_HeapArray already has data in it. Please clear() it first.");
    ASURA_ASSERTF(0 == this->m_uArraySize, "Asura_HeapArray already has data in it. Please clear() it first.");
    if (0 == uSize)
    {
        return;
    }
    this->m_uArraySize = uSize;


    this->m_ptArray = new T[uSize];

    ASURA_ASSERTF(NULL != this->m_ptArray, "Asura_HeapArray failed to allocate array of size %d items. (%d bytes)", uSize, uSize * sizeof(T));
}
// match: 0x00C5B7C0
template <class T>
inline void Asura_HeapArray<T>::Shrink(const unsigned int uSize)
{
    ASURA_ASSERTF(NULL != this->m_ptArray, "Asura_HeapArray does not have any data in it!");
    ASURA_ASSERTF(0 < this->m_uArraySize, "Asura_HeapArray does not have any data in it!");
    ASURA_ASSERTF(uSize <= this->m_uArraySize, "Asura_HeapArray does not have enought data in it to shink it by this amount!");

    if (this->m_uArraySize <= uSize)
    {
        return;
    }

    this->m_uArraySize = uSize;

    if (0 == uSize)
    {
        this->Clear();
    }
}
// match: 0x00C90130
template <class T>
inline Asura_HeapArray<T>::Asura_HeapArray()
{
    this->m_ptArray = NULL;
    this->m_uArraySize = 0;
}
// match: 0x00C90180
template <class T>
inline Asura_HeapArray<T>::~Asura_HeapArray()
{
    this->Clear();
}
