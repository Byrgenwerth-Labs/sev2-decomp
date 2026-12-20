#include "Physics/Asura_Physics_Contact.h"
#include "Core/Asura_Mempool.h"












// data: 0x01BD14E0
Asura_ResizingMempool *Asura_Physics_Contact::s_pxContactPool = NULL;

// match: 0x010ED910
void Asura_Physics_Contact::Initialise()
{


    ASURA_ASSERT(s_pxContactPool==0, "Already been initialised?");

    const unsigned int uNumberOfContactsPerPool = 8;
    s_pxContactPool = new Asura_ResizingMempool(uNumberOfContactsPerPool, sizeof(Asura_Physics_Contact), __FILE__, __LINE__);
}
// match: 0x010EDA40
void Asura_Physics_Contact::Reset()
{

    ASURA_ASSERT(s_pxContactPool, "Reset called when not Initialised - crash imminent.");
    s_pxContactPool->Reset();
}
// match: 0x010EDAF0
void Asura_Physics_Contact::Shutdown()
{

    delete s_pxContactPool;
    s_pxContactPool = NULL;
}
// match: 0x010EDB90
// stop: MATCH? repeated ucIgnore statics (tool gap)
Asura_Physics_Contact *Asura_Physics_Contact::Create()
{
    if (s_pxContactPool == NULL)
    {
        ASURA_ASSERT(s_pxContactPool, "Mempool not been initialised?");
        return NULL;
    }

    Asura_Physics_Contact *pxContact = static_cast<Asura_Physics_Contact *>(s_pxContactPool->Allocate());

    if (pxContact == NULL)
    {
        ASURA_ASSERT(pxContact, "Out of memory?");
        return NULL;
    }

    pxContact->m_bBroken = false;
    pxContact->m_pxNext = NULL;
    pxContact->m_pxPrev = NULL;














    return pxContact;
}
// match: 0x010EDCF0
// stop: MATCH? repeated ucIgnore statics (tool gap)
void Asura_Physics_Contact::Destroy(Asura_Physics_Contact *pxContact)
{
    if (s_pxContactPool == NULL)
    {
        ASURA_ASSERT(s_pxContactPool, "Mempool not been initialised?");
        return;
    }
    if (pxContact == NULL)
    {
        ASURA_ASSERT(pxContact, "null Contact pointer");
        return;
    }

    s_pxContactPool->Deallocate(pxContact);
}
