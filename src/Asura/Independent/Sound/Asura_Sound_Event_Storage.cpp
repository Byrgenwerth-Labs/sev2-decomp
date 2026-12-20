#include "Sound/Asura_Sound_Event_Storage.h"
#include "Core/Resources/Asura_ResourceSet.h"
#include "Sound/Asura_Sound_Event.h"


































// data: 0x01BE98E8
Asura_ResourceSet<Asura_Sound_Sample, unsigned int, 10> Asura_Sound_Event_Storage::s_xSampleContainer("Sound Samples");
// data: 0x01BEA900
Asura_ResourceSet<Asura_Sound_Event_Mapping, unsigned int, 10> Asura_Sound_Event_Storage::s_xEventMappingContainer("Sound Events");

// match: 0x011BAC60
// Asura_Sound_Event_Storage::Shutdown
void Asura_Sound_Event_Storage::Shutdown()
{
    s_xEventMappingContainer.Reset();
    s_xSampleContainer.Reset();
}

// match: 0x011BACC0
// Asura_Sound_Event_Storage::Reset
void Asura_Sound_Event_Storage::Reset()
{
}

// match: 0x011BACF0
// Asura_Sound_Event_Storage::FindEvent
const Asura_Sound_Event *Asura_Sound_Event_Storage::FindEvent(unsigned int uHashID)
{
    Asura_Sound_Event_Mapping *pxResult = s_xEventMappingContainer.GetResource(uHashID);
    if (pxResult) {
        return pxResult->m_pxEvent;
    }
    return NULL;
}

// match: 0x011BAD60
// Asura_Sound_Event_Storage::FindSample
const Asura_Sound_Sample *Asura_Sound_Event_Storage::FindSample(unsigned int uHashID)
{
    return s_xSampleContainer.GetResource(uHashID);
}









































































































































// match: 0x011BADB0
// Asura_Sound_Event_Storage::CreateSample
Asura_Sound_Sample *Asura_Sound_Event_Storage::CreateSample(const char *szName, bool &bAlreadyExists)
{
    unsigned int uSampleHash = Asura_GetHashID(szName);
    Asura_Sound_Sample *pxSample = s_xSampleContainer.GetResource(uSampleHash);
    if (pxSample) {

        bAlreadyExists = true;

        s_xSampleContainer.AddResource(uSampleHash, *pxSample, false);
    }
    else {


        bAlreadyExists = false;


        pxSample = new Asura_Sound_Sample(szName);
        s_xSampleContainer.AddResource(uSampleHash, *pxSample, true);
    }
    return pxSample;
}
// match: 0x011BAED0
Asura_Sound_Event *Asura_Sound_Event_Storage::CreateEventA(const char *szName, bool &bAlreadyExists, unsigned int uEventHash)
{
    if (uEventHash == 0) {
        uEventHash = Asura_GetHashID(szName);
    }
    Asura_Sound_Event_Mapping *pxMapping = s_xEventMappingContainer.GetResource(uEventHash);
    if (pxMapping) {
        bAlreadyExists = true;
        s_xEventMappingContainer.AddResource(uEventHash, *pxMapping, false);
    }
    else {
        bAlreadyExists = false;



        pxMapping = new Asura_Sound_Event_Mapping;
        pxMapping->m_pxEvent = new Asura_Sound_Event(szName, uEventHash);
        pxMapping->m_pxEvent->m_uMappingCount++;
        s_xEventMappingContainer.AddResource(uEventHash, *pxMapping, true);
    }
    return pxMapping->m_pxEvent;
}

// match: 0x011BB090
void Asura_Sound_Event_Storage::AddEventMapping(unsigned int uNewHashID, unsigned int uExistingHashID)
{
    Asura_Sound_Event *pxEvent = const_cast<Asura_Sound_Event *>(FindEvent(uExistingHashID));
    if (!pxEvent) {


        ASURA_ASSERT(0, "Failed to find target event for sound event mapping");
        return;
    }
    Asura_Sound_Event_Mapping *pxMapping = s_xEventMappingContainer.GetResource(uNewHashID);
    if (pxMapping) {
        s_xEventMappingContainer.AddResource(uNewHashID, *pxMapping, false);
        return;
    }






    pxMapping = new Asura_Sound_Event_Mapping;
    pxMapping->m_pxEvent = pxEvent;
    pxMapping->m_pxEvent->m_uMappingCount++;
    s_xEventMappingContainer.AddResource(uNewHashID, *pxMapping, true);
}

// match: 0x011BB230
// Asura_Sound_Event_Mapping::~Asura_Sound_Event_Mapping
Asura_Sound_Event_Mapping::~Asura_Sound_Event_Mapping()
{
    m_pxEvent->m_uMappingCount--;
    if (m_pxEvent->m_uMappingCount == 0) {
        delete m_pxEvent;
    }
}
