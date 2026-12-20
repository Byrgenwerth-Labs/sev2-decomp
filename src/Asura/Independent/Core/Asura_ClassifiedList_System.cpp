#include "Core/Asura_ClassifiedList_System.h"
#include "Core/Asura_Mempool.h"





























// data: 0x01A450EC
Asura_ResizingMempool *Asura_ClassifiedList_System::s_pxClassMarkerPool = NULL;
// data: 0x01A450F0
Asura_ResizingMempool *Asura_ClassifiedList_System::s_pxNodePool = NULL;



// match: 0x00C8DF40
void Asura_ClassifiedList_System::Initialise()
{

    s_pxNodePool = new Asura_ResizingMempool(1024,
                                             16,
                                             __FILE__, __LINE__);

    s_pxClassMarkerPool = new Asura_ResizingMempool(50,
                                                    12,
                                                    __FILE__, __LINE__);
}
// match: 0x00C8E080
void Asura_ClassifiedList_System::Shutdown()
{
    delete s_pxNodePool;
    s_pxNodePool = NULL;

    delete s_pxClassMarkerPool;
    s_pxClassMarkerPool = NULL;
}
// match: 0x00C8E180
void Asura_ClassifiedList_System::Reset()
{
    s_pxNodePool->Reset();
    s_pxClassMarkerPool->Reset();
}
// match: 0x00C8E1E0
void *Asura_ClassifiedList_System::AllocateClassMarker()
{



    return s_pxClassMarkerPool->Allocate();
}
// match: 0x00C8E230
void Asura_ClassifiedList_System::FreeClassMarker(void *pClassMarker)
{



    s_pxClassMarkerPool->Deallocate(pClassMarker);
}
// match: 0x00C8E290
void *Asura_ClassifiedList_System::AllocateNode()
{



    return s_pxNodePool->Allocate();
}
// match: 0x00C8E2E0
void Asura_ClassifiedList_System::FreeNode(void *pNode)
{



    s_pxNodePool->Deallocate(pNode);
}
