#pragma once

template <typename T> class Asura_ConstIterator_RandomAccess;

// pdbx: class template (57 instances in PDB); trait-varying methods omitted
template <typename T>
class Asura_Iterator_RandomAccess : public Asura_ConstIterator_RandomAccess<T> {
public:
    typedef Asura_Iterator_RandomAccess<T> THIS_CLASS;
    typedef Asura_ConstIterator_RandomAccess<T> PARENT;
    typedef T CollectionType;
    Asura_Iterator_RandomAccess(const Asura_Iterator_RandomAccess<T> &);
protected:
    Asura_Iterator_RandomAccess(const bool, T &);
private:
    Asura_Iterator_RandomAccess();
public:
    Asura_Iterator_RandomAccess<T> &operator=(const Asura_Iterator_RandomAccess<T> &);
    int operator-(const Asura_Iterator_RandomAccess<T> &) const;
    Asura_Iterator_RandomAccess<T> operator-(const unsigned int) const;
    const Asura_Iterator_RandomAccess<T> &operator+=(const unsigned int);
    const Asura_Iterator_RandomAccess<T> &operator-=(const unsigned int);
    Asura_Iterator_RandomAccess<T> operator+(const unsigned int) const;
    const Asura_Iterator_RandomAccess<T> &operator++();
    Asura_Iterator_RandomAccess<T> operator++(int);
    const Asura_Iterator_RandomAccess<T> &operator--();
    Asura_Iterator_RandomAccess<T> operator--(int);
    const T *GetCollection() const;
    T *GetCollection();
    // pdbx: omitted 3 method(s) with varying/trait-dependent signatures
};

// pdbx: class templates owned here that were not generalised:
//   Asura_ConstIterator_RandomAccess (71 instances: contains overlapping data members (anonymous union))
