#include "Physics/Asura_Physics_ContactCluster.h"
#include "Core/Asura_Mempool.h"



















// data: 0x01BD14EC
static Asura_ResizingMempool g_xContactClusterPool(16, sizeof(Asura_Physics_ContactCluster), __FILE__, __LINE__);


// match: 0x010EDE20
// Asura_Physics_ContactCluster::Create
Asura_Physics_ContactCluster *Asura_Physics_ContactCluster::Create()
{
    Asura_Physics_ContactCluster *pxCluster = static_cast<Asura_Physics_ContactCluster *>(g_xContactClusterPool.Allocate());

    if (pxCluster != NULL)
    {
        pxCluster->m_uNumberOfContacts = 0;
        pxCluster->m_pxNextCluster = NULL;
        pxCluster->m_fPlanePenetrationConstant = -LargeFloat;
    }

    return pxCluster;
}

// match: 0x010EDEB0
// Asura_Physics_ContactCluster::Destroy
void Asura_Physics_ContactCluster::Destroy(Asura_Physics_ContactCluster *pxCluster)
{
    g_xContactClusterPool.Deallocate(pxCluster);
}
