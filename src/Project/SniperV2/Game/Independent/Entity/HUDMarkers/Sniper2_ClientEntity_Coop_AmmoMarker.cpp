#include "Entity/HUDMarkers/Sniper2_ClientEntity_Coop_AmmoMarker.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Core/Asura_Graph.h"
#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_Modifier.h"
#include "GUIMenu/Asura_GUIMenu_Root.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"









// data: 0x01E66204
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (20/21 functions MATCH, target Sniper2_ClientEntity_Coop_AmmoMarker.obj has no .rtc contributions)
Asura_Hashed_List<Sniper2_ClientEntity_AmmoMarker> Sniper2_ClientEntity_AmmoMarker::s_xList(4);

// match: 0x0164B050
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (20/21 functions MATCH, target Sniper2_ClientEntity_Coop_AmmoMarker.obj has no .rtc contributions)
Sniper2_ClientEntity_AmmoMarker::Sniper2_ClientEntity_AmmoMarker(unsigned short usClassification)
    : Asura_Entity(usClassification, 999)
    , Asura_Entity_Renderable(usClassification)
    , m_xPosition(0.0f, 0.0f, 0.0f)
{
    s_xList.AddToList(this, true);
}

// match: 0x0164B210
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (20/21 functions MATCH, target Sniper2_ClientEntity_Coop_AmmoMarker.obj has no .rtc contributions)
Sniper2_ClientEntity_AmmoMarker::~Sniper2_ClientEntity_AmmoMarker()
{
    s_xList.RemoveFromList(this);
}
// match: 0x0164B2C0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (20/21 functions MATCH, target Sniper2_ClientEntity_Coop_AmmoMarker.obj has no .rtc contributions)
Asura_Entity *Sniper2_ClientEntity_AmmoMarker::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message to create from!");
    if (pxMessage == NULL) {
        return NULL;
    }

    ASURA_ASSERT(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "can only create from create message");
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE) {
        return NULL;
    }

    Sniper2_ClientEntity_AmmoMarker *pxAmmoMarker = new Sniper2_ClientEntity_AmmoMarker(SNIPER2_ENTITYCLASS_AMMOMARKER);
    if (pxAmmoMarker != NULL) {
        pxAmmoMarker->SetInvisibleFlag(true);
        pxAmmoMarker->HandleMessage(pxMessage);
        pxAmmoMarker->OnCreate();
    }

    return pxAmmoMarker;
}




// match: 0x0164B510
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (20/21 functions MATCH, target Sniper2_ClientEntity_Coop_AmmoMarker.obj has no .rtc contributions)
void Sniper2_ClientEntity_AmmoMarker::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float /*fServerTime*/)
{
    xStream >> m_xPosition;
}

// match: 0x0164B570
// stop: EXTRA .rtc$IMZ/.rtc$TMZ and relocation CRC (bytes exact, target Sniper2_ClientEntity_Coop_AmmoMarker.obj has no .rtc contributions)
bool Sniper2_ClientEntity_AmmoMarker::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL)
        switch (pxMessage->GetMsgID()) {
        case ASURA_MSG_CLIENTCREATE:
        {
            Asura_Chunk_Memory_Stream xStream(pxMessage->GetDataSize(), pxMessage->GetData());
            ReadFromClientCreateStream(xStream, pxMessage->GetSentTime());






            const int iBytesRemaining = xStream.GetMemorySize() - xStream.GetPosition();
            ASURA_ASSERTF(!iBytesRemaining, "Failed to read all data in client creation chunk for entity %d, %d bytes unread, this is bad, call a coder", GetGuid(), iBytesRemaining);
            return true;
        }
        default:
            break;
        }
    return Asura_Entity::HandleMessage(pxMessage);
}

// match: 0x0164B770
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (20/21 functions MATCH, target Sniper2_ClientEntity_Coop_AmmoMarker.obj has no .rtc contributions)
void Sniper2_ClientEntity_AmmoMarker::OnCreate()
{
}
