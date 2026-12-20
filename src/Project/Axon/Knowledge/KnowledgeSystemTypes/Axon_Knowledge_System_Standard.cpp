#include "Axon_Knowledge_System_Standard.h"
#include "Knowledge/SenseTypes/Axon_Sense_Vision.h"
#include "Knowledge/SenseTypes/Axon_Sense_Hearing.h"
#include "Knowledge/SenseTypes/Axon_Sense_Touch.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





























// match: 0x0188BD50
Axon_Knowledge_System_Standard::Axon_Knowledge_System_Standard()
    : m_pxVision(NULL), m_pxHearing(NULL), m_pxTouch(NULL)
{
}
// match: 0x0188BE90
Axon_Knowledge_System_Standard::~Axon_Knowledge_System_Standard()
{
}
// match: 0x0188BEF0
void Axon_Knowledge_System_Standard::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    if (m_pxVision) { m_pxVision->InitialiseFromBlueprint(xBlueprint); }
    if (m_pxHearing) { m_pxHearing->InitialiseFromBlueprint(xBlueprint); }
    if (m_pxTouch) { m_pxTouch->InitialiseFromBlueprint(xBlueprint); }
}
// match: 0x0188BFE0
void Axon_Knowledge_System_Standard::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iChunkVersion;
    xStream >> iChunkVersion;



    if (iChunkVersion == CURRENT_CHUNK_VERSION) {

        if (m_pxVision) { m_pxVision->ReadFromChunkStream(xStream); }
        if (m_pxHearing) { m_pxHearing->ReadFromChunkStream(xStream); }
        if (m_pxTouch) { m_pxTouch->ReadFromChunkStream(xStream); }
    }
    else if (iChunkVersion == 0) {

        if (m_pxVision) { m_pxVision->Axon_Sense_Vision::ReadFromChunkStream(xStream); }
        if (m_pxHearing) { m_pxHearing->Axon_Sense_Hearing::ReadFromChunkStream(xStream); }
        if (m_pxTouch) { m_pxTouch->Axon_Sense_Touch::ReadFromChunkStream(xStream); }

    } else {

        ASURA_ASSERTF(false, "Axon_Knowledge_System_Standard::ReadFromChunkStream - bad chunk version (%d)", iChunkVersion);
    }
}
// match: 0x0188C210
void Axon_Knowledge_System_Standard::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << CURRENT_CHUNK_VERSION;




    if (m_pxVision) { m_pxVision->WriteToChunkStream(xStream); }
    if (m_pxHearing) { m_pxHearing->WriteToChunkStream(xStream); }
    if (m_pxTouch) { m_pxTouch->WriteToChunkStream(xStream); }
}
// match: 0x0188C300
void Axon_Knowledge_System_Standard::Initialise()
{
    m_pxVision = CreateVisionSense();
    m_pxHearing = CreateHearingSense();
    m_pxTouch = CreateTouchSense();
}
// match: 0x0188C3B0
void Axon_Knowledge_System_Standard::Update(const float fTimeslice)
{
    if (m_pxVision) { m_pxVision->Update(fTimeslice); }
    if (m_pxHearing) { m_pxHearing->Update(fTimeslice); }
    if (m_pxTouch) { m_pxTouch->Update(fTimeslice); }
}
// match: 0x0188C4B0
void Axon_Knowledge_System_Standard::Shutdown()
{
    DestroyVisionSense(m_pxVision);
    DestroyHearingSense(m_pxHearing);
    DestroyTouchSense(m_pxTouch);
}
// match: 0x0188C570
bool Axon_Knowledge_System_Standard::HandleMessage(const Asura_Message *pxMessage)
{
    bool bHandled = false;
    if (m_pxVision) { bHandled |= m_pxVision->HandleMessage(pxMessage); }
    if (m_pxHearing) { bHandled |= m_pxHearing->HandleMessage(pxMessage); }
    if (m_pxTouch) { bHandled |= m_pxTouch->HandleMessage(pxMessage); }
    return bHandled;
}

// match: 0x0188C690
void Axon_Knowledge_System_Standard::RenderDebugInfo()
{
    if (m_pxVision) { m_pxVision->RenderDebugInfo(); }
    if (m_pxHearing) { m_pxHearing->RenderDebugInfo(); }
    if (m_pxTouch) { m_pxTouch->RenderDebugInfo(); }
}







// match: 0x0188C770
Axon_Sense_Vision *Axon_Knowledge_System_Standard::CreateVisionSense()
{
    return new Axon_Sense_Vision(this);
}
// match: 0x0188C820
void Axon_Knowledge_System_Standard::DestroyVisionSense(Axon_Sense_Vision *&pxSense)
{
    delete pxSense;
    pxSense = NULL;
}
// match: 0x0188C8E0
Axon_Sense_Hearing *Axon_Knowledge_System_Standard::CreateHearingSense()
{
    return new Axon_Sense_Hearing(this);
}
// match: 0x0188C990
void Axon_Knowledge_System_Standard::DestroyHearingSense(Axon_Sense_Hearing *&pxSense)
{
    delete pxSense;
    pxSense = NULL;
}
// match: 0x0188CA50
Axon_Sense_Touch *Axon_Knowledge_System_Standard::CreateTouchSense()
{
    return new Axon_Sense_Touch(this);
}
// match: 0x0188CB00
void Axon_Knowledge_System_Standard::DestroyTouchSense(Axon_Sense_Touch *&pxSense)
{
    delete pxSense;
    pxSense = NULL;
}
// match: 0x0188CBC0
void Axon_Knowledge_System_Standard::DestroyAllKnowledge()
{
    if (m_pxVision) {

        m_pxVision->DestroyAllKnowledge();
    }
    if (m_pxHearing) {

        m_pxHearing->DestroyAllKnowledge();
    }
    if (m_pxTouch) {

        m_pxTouch->DestroyAllKnowledge();
    }
}
