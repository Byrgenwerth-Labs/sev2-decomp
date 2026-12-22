#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity_Event.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Blueprint/Asura_Blueprint.h"


























// data: 0x01BA45A0
Asura_Hashed_List<Asura_ServerEntity_Trigger> Asura_ServerEntity_Trigger::s_xList(7, false);

// match: 0x00E8F680
// Asura_ServerEntity_Trigger::Asura_ServerEntity_Trigger
Asura_ServerEntity_Trigger::Asura_ServerEntity_Trigger(unsigned short usClassification, bool initiallyActive)
    : Asura_ServerEntity_Activatable(usClassification, initiallyActive)
{
    s_xList.AddToList(this, true);
    SetNeverUpdateClient();
}

// match: 0x00E8F780
// Asura_ServerEntity_Trigger::Asura_ServerEntity_Trigger
Asura_ServerEntity_Trigger::Asura_ServerEntity_Trigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Activatable(usClassification, uGuid)
{
    s_xList.AddToList(this, true);
    SetNeverUpdateClient();
}
// match: 0x00E8F810
// Asura_ServerEntity_Trigger::~Asura_ServerEntity_Trigger
Asura_ServerEntity_Trigger::~Asura_ServerEntity_Trigger()
{
    s_xList.RemoveFromList(this);
}
// match: 0x00E8F880
// Asura_ServerEntity_Trigger::Update
void Asura_ServerEntity_Trigger::Update()
{
    if (IsDestroyed()) {
        return;
    }

    if (IsActive()) {
        if (ShouldTrigger()) {
            OnTrigger();
        } else if (ShouldUnTrigger()) {
            OnUnTrigger();
        }
    }
}








// match: 0x00E8F990
// Asura_ServerEntity_Trigger::GetProperty
bool Asura_ServerEntity_Trigger::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty) {
    case 0x6D018FFD:
        xValue = IsTriggered();
        return true;
    default:
        break;
    }

    return Asura_Entity::GetProperty(uProperty, xValue, xAdditionalData);
}



// match: 0x00E8FA50
// Asura_ServerEntity_Trigger::EnumerateProperties
void Asura_ServerEntity_Trigger::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Asura_Entity::EnumerateProperties(xEnumerator);
    xEnumerator.Enumerate(0x6D018FFD, IsTriggered(), 3u, 1u, "Is Triggered", "Whether this object has been triggered or not.");
}

// match: 0x00E8FB80
// Asura_ServerEntity_Trigger::OnActivation
void Asura_ServerEntity_Trigger::OnActivation()
{
    Asura_ServerEntity_Activatable::OnActivation();
    Reset();
}

// match: 0x00E8FBF0
// Asura_ServerEntity_Trigger::OnDeactivation
void Asura_ServerEntity_Trigger::OnDeactivation()
{
    Asura_ServerEntity_Activatable::OnDeactivation();
}

// match: 0x00E8FC40
// Asura_ServerEntity_Trigger::OnTrigger
void Asura_ServerEntity_Trigger::OnTrigger()
{
    Asura_ServerEntity_Activatable::OnTrigger();
    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONBEINGTRIGGERED);
}

// match: 0x00E8FCA0
// Asura_ServerEntity_Trigger::OnDestruction
void Asura_ServerEntity_Trigger::OnDestruction()
{
    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONDESTRUCTION);
    Asura_ServerEntity_Activatable::OnDestruction();
}

// match: 0x00E8FD00
// Asura_ServerEntity_Trigger::OnUnTrigger
void Asura_ServerEntity_Trigger::OnUnTrigger()
{
    Asura_ServerEntity_Activatable::OnUnTrigger();
    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONUNTRIGGER);
}

// match: 0x00E8FD60
// Asura_ServerEntity_Trigger::WriteToChunkStream
void Asura_ServerEntity_Trigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const int version = 6;
    Asura_ServerEntity_Activatable::WriteToChunkStream(xStream);
    xStream << version;
    xStream.Write4BytePadding();
}


// match: 0x00E8FDE0
// Asura_ServerEntity_Trigger::ReadFromChunkStream
void Asura_ServerEntity_Trigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Activatable::ReadFromChunkStream(xStream);

    int iVersion;
    xStream >> iVersion;
    if (iVersion < 6) {
        for (int i = 0; i < 5; ++i) {

























            ASURA_ASSERT(0, "This level contains old trigger entities. They won't work correctly until the level has been re-exported.");
            Asura_Entity_StaticMessageBlock::SkipInChunkStream(xStream, iVersion < 5);
        }
    }

    xStream.Skip4BytePadding();
}




// match: 0x00E8FF30
// Asura_ServerEntity_Trigger::WriteToClientCreateStream
void Asura_ServerEntity_Trigger::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    int iNumberOfEvents = GetNumEvents();
    const Asura_EventAndMessage *pxEvent = GetEvents();
    xStream << iNumberOfEvents;
    for (int i = 0; i < iNumberOfEvents; ++i, ++pxEvent) {
        xStream << pxEvent->m_usEventID;
        pxEvent->m_xMessageBlock.WriteToChunkStream(xStream);
    }
}
