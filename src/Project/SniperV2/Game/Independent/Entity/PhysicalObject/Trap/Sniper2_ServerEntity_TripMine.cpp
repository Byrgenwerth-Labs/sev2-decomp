#include "Entity/PhysicalObject/Trap/Sniper2_ServerEntity_TripMine.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Maths.h"
#include "Entity/PhysicalObject/Trap/Sniper2_Trap_Messages.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Inventory/Items/Sniper2_InventoryItem_Trap.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"







// data: 0x01A3594C
float dbg_fTripMineTriggerBoxGrowAmount = 0.025f;
// data: 0x01A35950
float dbg_fTripMineTriggerBoxOffGroundDistance = 0.2f;





// data: 0x01E649F4
Asura_Hashed_List<Sniper2_ServerEntity_TripMine> Sniper2_ServerEntity_TripMine::s_xList(2, false);


// match: 0x015D4760
// Sniper2_ServerEntity_TripMine::Sniper2_ServerEntity_TripMine
Sniper2_ServerEntity_TripMine::Sniper2_ServerEntity_TripMine(unsigned int uGuid, unsigned int uOwnerGuid, unsigned short usClassification)
    : Asura_Entity_Server(usClassification, uGuid)
    , Asura_ServerEntity_PhysicalObject(usClassification, ASURA_GUID_UNREGISTERED)
    , PARENT(usClassification, uGuid, uOwnerGuid)
    , m_xWireEndPosition(Asura_Maths::ZeroVector3)
{
    s_xList.AddToList(this, true);
}

// match: 0x015D4910
// Sniper2_ServerEntity_TripMine::~Sniper2_ServerEntity_TripMine
Sniper2_ServerEntity_TripMine::~Sniper2_ServerEntity_TripMine()
{
    s_xList.RemoveFromList(this);
}


// match: 0x015D4A30
// Sniper2_ServerEntity_TripMine::WriteToChunkStream
void Sniper2_ServerEntity_TripMine::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xWireEndPosition;
    xStream << m_xWireEndOrientation;
}
// match: 0x015D4AC0
void Sniper2_ServerEntity_TripMine::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION, ~0u);

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0, m_xWireEndPosition);
    xReadHelper.Read(0, m_xWireEndOrientation);
}
// match: 0x015D4BB0
void Sniper2_ServerEntity_TripMine::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    PARENT::WriteToClientCreateStream(xStream);

    xStream << m_xWireEndPosition;
    xStream << m_xWireEndOrientation;
}

// match: 0x015D4C30
void Sniper2_ServerEntity_TripMine::HandleCreateMessage(const Sniper2_Message_CreateTrap &xData)
{
    PARENT::HandleCreateMessage(xData);

    const Sniper2_Message_CreateTripMine &xTripData = static_cast<const Sniper2_Message_CreateTripMine &>(xData);
    m_xWireEndPosition = xTripData.GetWireEndPosition();
    m_xWireEndOrientation = xTripData.GetWireEndOrientation();
}

// match: 0x015D4D60
Sniper2_ServerEntity_TripMine *Sniper2_ServerEntity_TripMine::Create(const Asura_Message *pxMsg)
{
    if (pxMsg != NULL)
    {
        return Create(static_cast<const Sniper2_Message_CreateTrap *>(pxMsg->GetData()), pxMsg->GetFromGuid());
    }
    else
    {
        return NULL;
    }
}

// match: 0x015D4DD0
Sniper2_ServerEntity_TripMine *Sniper2_ServerEntity_TripMine::Create(const Sniper2_Message_CreateTrap *pxData, const unsigned int uOwnerGuid)
{
    Sniper2_ServerEntity_Trap *pxServer = Sniper2_InventoryItem_Trap::CreateTrapFromMessage(pxData, uOwnerGuid);



    pxServer->InitFromBlueprint();
    Asura_Matrix_3x3 xOri;
    pxData->GetOrientation().ToMatrix(xOri);
    pxServer->TeleportTo(pxData->GetPosition(), xOri, false);

    pxServer->MakeCreateMessage(ASURA_GUID_UNREGISTERED, true);

    return static_cast<Sniper2_ServerEntity_TripMine *>(pxServer);
}
// match: 0x015D4F30
Asura_Entity *Sniper2_ServerEntity_TripMine::CreateForChunkRead(unsigned int uGuid)
{
    return new Sniper2_ServerEntity_TripMine(uGuid, ASURA_GUID_UNREGISTERED, SNIPER2_ENTITYCLASS_TRIPMINE);
}



// match: 0x015D5040
// stop: relocation CRC 0x6943399B vs 0xDB5D7D78 (data CRC and all instructions/referents identical; ucIgnore scope numbering)
void Sniper2_ServerEntity_TripMine::GetTriggerOBB(Asura_OBB &xOBB) const
{
    Asura_Vector_3 xOffset = m_xWireEndPosition - GetPosition();
    ASURA_ASSERT(!xOffset.ApproximatelyEquals(Asura_Maths::ZeroVector3), "Trip mine with no wire length.");

    Asura_Vector_3 xForward(0.0f, 0.0f, xOffset.Normalise());

    Asura_Bounding_Box xBB;
    xBB.SetToPoint(Asura_Maths::ZeroVector3);
    xBB.Set(xForward);
    xBB.Grow(dbg_fTripMineTriggerBoxGrowAmount);

    Asura_Matrix_3x3 xOri;
    Asura_Maths::OrientationFromDirection(xOri, xOffset);

    xOBB.SetHalfExtents(xBB);
    xOBB.SetOrientation(Asura_AMatrix3x3(xOri));
    Asura_Vector_3 xCentre = xBB.CalculateCentre();
    xCentre = xCentre * xOri;
    xCentre += GetPosition();
    xCentre.y -= dbg_fTripMineTriggerBoxOffGroundDistance;
    xOBB.SetCentre(Asura_AVector3(xCentre));
}
