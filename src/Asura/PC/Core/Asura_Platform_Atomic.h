#pragma once

class Asura_Atomic {
public:
    static int CompareAndSwap(volatile int &, const int, const int);
    static unsigned int CompareAndSwap(volatile unsigned int &, const unsigned int, const unsigned int);
    // match: 0x010D8630
    template <typename T>
    static T *CompareAndSwapPointer(T *volatile &ptPointer, T *pxCompare, T *pxSet)
    {
        void **ppPointer = (void **)&ptPointer; // RULE-EXCEPTION: R4, the PDB's local is void **ppPointer
        void *pSet = pxSet;
        void *pCompare = pxCompare;
        void *pOriginal = InterlockedCompareExchangePointer(ppPointer, pSet, pCompare);
        T *ptOriginal = static_cast<T *>(pOriginal);
        return ptOriginal;
    }

    // match: 0x00CFA0C0
    // Asura_Atomic::Increment
    static int Increment(volatile unsigned int &uVariable)
    {
        long *piVariable = (long *)&uVariable;
        return InterlockedIncrement(piVariable);
    }
    static int Increment(volatile int &);
    static unsigned int Increment(volatile unsigned int &, const unsigned int);
    // match: 0x012CBF20
    // Asura_Atomic::Decrement
    static int Decrement(volatile unsigned int &uVariable)
    {
        long *piVariable = (long *)&uVariable;
        return InterlockedDecrement(piVariable);
    }
    static int Decrement(volatile int &);
};
