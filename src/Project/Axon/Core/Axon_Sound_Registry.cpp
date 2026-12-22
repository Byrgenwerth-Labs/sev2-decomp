#include "Axon_Sound_Registry.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_Timers.h"

// data: 0x01A3B460
int Axon_Sound_Registry::s_iMempoolPageSize = 18;
// data: 0x01A3B464
float Axon_Sound_Registry::s_fSoundDuration = 2.0f;



























// match: 0x01886AE0
Axon_Sound_Registry::Axon_Sound_Registry()
    : m_pxEntryMempool(NULL), m_pxListEntryMempool(NULL)
{
}
// match: 0x01886B60
void Axon_Sound_Registry::Initialise()
{
    m_pxEntryMempool = new Asura_ResizingMempool(s_iMempoolPageSize, sizeof(SoundEntry), __FILE__, __LINE__);
    ASURA_ASSERT(m_pxEntryMempool, "Axon_Sound_Registry::Initialise - could not allocate entry mempool");



}
// match: 0x01886C90
void Axon_Sound_Registry::Update()
{

    const float fTimeslice = Asura_Timers::GetGameTimeSlice();

    Asura_List_It<SoundEntry> xListIt(&m_xEntryList);
    while (!xListIt.Done()) {

        SoundEntry *pxEntry = xListIt.GetCurrent();

        pxEntry->m_fLifeTime -= fTimeslice;
        if (pxEntry->m_fLifeTime < 0.0f) {

            xListIt.DeleteCurrent();
            m_pxEntryMempool->Deallocate(pxEntry);

        } else {

            xListIt.Next();
        }
    }
}
// match: 0x01886DB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Axon_Sound_Registry::Shutdown() {
    m_xEntryList.ClearList();
    delete m_pxListEntryMempool;
    m_pxListEntryMempool = NULL;
    delete m_pxEntryMempool;
    m_pxListEntryMempool = NULL; // BUG: the original clears the list pool pointer twice.
}
// match: 0x01886EC0
void Axon_Sound_Registry::Clear()
{
    Asura_List_It<SoundEntry> xListIt(&m_xEntryList);

    while (!xListIt.Done()) {

        SoundEntry *pxEntry = xListIt.GetCurrent();

        xListIt.DeleteCurrent();
        m_pxEntryMempool->Deallocate(pxEntry);
    }
}



// match: 0x01886FA0
void Axon_Sound_Registry::RegisterSound(const unsigned int uSourceGuid, const unsigned int uClassification,
    const Asura_Vector_3 &xPosition, const float fRange, const unsigned int uSoundType,
    const unsigned int uProjectData)
{
    SoundEntry *pxEntry = static_cast<SoundEntry *>(m_pxEntryMempool->Allocate());
    if (pxEntry) {

        pxEntry->m_uSourceGuid = uSourceGuid;
        pxEntry->m_uClassification = uClassification;
        pxEntry->m_xPosition = xPosition;
        pxEntry->m_fRange = fRange;
        pxEntry->m_uSoundType = uSoundType;
        pxEntry->m_fLifeTime = s_fSoundDuration;
        pxEntry->m_uProjectData = uProjectData;

        m_xEntryList.AddToList(pxEntry, true);

    } else {

        ASURA_ASSERT(false, "Axon_Sound_Registry::RegisterSound - could not allocate memory");
    }
}
