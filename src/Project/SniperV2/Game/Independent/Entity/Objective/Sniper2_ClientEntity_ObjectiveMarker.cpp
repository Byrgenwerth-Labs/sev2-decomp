#include "Entity/Objective/Sniper2_ClientEntity_ObjectiveMarker.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Entity/Asura_Entity_Classification.h"

// data: 0x01E66244
void (__cdecl *Sniper2_ClientEntity_ObjectiveMarker::s_pfnPositionUpdateCallback)(Sniper2_ClientEntity_ObjectiveMarker &) = NULL;
// data: 0x01E6624C
Asura_Hashed_List<Sniper2_ClientEntity_ObjectiveMarker> Sniper2_ClientEntity_ObjectiveMarker::s_xList(2);

// match: 0x0164CF90
Sniper2_ClientEntity_ObjectiveMarker::Sniper2_ClientEntity_ObjectiveMarker(unsigned short usClassification)
    : Asura_Entity(usClassification, 999)
    , Asura_ClientEntity_ObjectiveMarker(usClassification)
    , m_eMarkerType(MARKER_DEFAULT)
{
    s_xList.AddToList(this, true);
}

// match: 0x0164D0A0
Sniper2_ClientEntity_ObjectiveMarker::~Sniper2_ClientEntity_ObjectiveMarker()
{
    s_xList.RemoveFromList(this);
}





// match: 0x0164D150
Asura_Entity *Sniper2_ClientEntity_ObjectiveMarker::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message to create from!");
    if (pxMessage == NULL) {
        return NULL;
    }

    ASURA_ASSERT(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "can only create from create message");
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE) {
        return NULL;
    }


    Sniper2_ClientEntity_ObjectiveMarker *pxObjectiveMarker = new Sniper2_ClientEntity_ObjectiveMarker(AsuraEntityClass_ObjectiveMarker);
    if (pxObjectiveMarker != NULL) {
        pxObjectiveMarker->SetInvisibleFlag(true);
        pxObjectiveMarker->HandleMessage(pxMessage);
        pxObjectiveMarker->OnCreate();
    }

    return pxObjectiveMarker;
}

// match: 0x0164D3A0
void Sniper2_ClientEntity_ObjectiveMarker::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
{
    Asura_ClientEntity_ObjectiveMarker::ReadFromClientCreateStream(xStream, fServerTime);
    int iMarkerID = 0;
    xStream >> iMarkerID;
    m_eMarkerType = static_cast<MARKER_TYPE>(iMarkerID);
}
