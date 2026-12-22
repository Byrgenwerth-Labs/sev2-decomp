#pragma once
#include "Core/Asura_HashedList.h"
class Asura_ResizingMempool;

// guess: Asura_ClassifiedList_System: out-of-line functions in Asura_ClassifiedList_System.cpp (7)
// pdbx: 0x350A, 1 bytes
class Asura_ClassifiedList_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void *AllocateClassMarker();
    static void FreeClassMarker(void *pClassMarker);
    static void *AllocateNode();
    static void FreeNode(void *pNode);
private:
    static Asura_ResizingMempool *s_pxClassMarkerPool;
    static Asura_ResizingMempool *s_pxNodePool;
};
