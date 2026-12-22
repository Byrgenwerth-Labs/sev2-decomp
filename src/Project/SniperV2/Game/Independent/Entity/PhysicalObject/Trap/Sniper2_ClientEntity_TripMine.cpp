#include "Entity/PhysicalObject/Trap/Sniper2_ClientEntity_TripMine.h"
#include "Animation/Asura_Animation.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Entity/PhysicalObject/Trap/Sniper2_Trap_Messages.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Skin_Instance.h"
#include "SpecialFX/Sniper2_CollisionFX_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"















// data: 0x01E64988
Asura_Hashed_List<Sniper2_ClientEntity_TripMine> Sniper2_ClientEntity_TripMine::s_xList(2, false);



// match: 0x015CF6D0
Sniper2_ClientEntity_TripMine::Sniper2_ClientEntity_TripMine(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED)
    , Asura_ClientEntity_PhysicalObject(usClassification)
    , PARENT(usClassification)
    , m_uWireEndSpikeSkinHash(0u)
    , m_uWireSkinHash(0u)
    , m_pxWireEndSpike(NULL)
    , m_pxWire(NULL)
    , m_pxWireEndModifier(NULL)
    , m_xWireEndSpikePosition(Asura_Maths::ZeroVector3)
    , m_xWireEndSpikeOrientation(Asura_Maths::IdentityQuat)
{
    RemoveFromUpdateableClientList(this);
    s_xList.AddToList(this, true);
}



// match: 0x015CF930
Sniper2_ClientEntity_TripMine::~Sniper2_ClientEntity_TripMine()
{
    delete m_pxWireEndModifier;
    delete m_pxWire;
    delete m_pxWireEndSpike;

    s_xList.RemoveFromList(this);
}


// match: 0x015CFB80
void Sniper2_ClientEntity_TripMine::Render()
{
    PARENT::Render();


    unsigned int uRenderFlags = 0u;

    if (m_pxWireEndSpike != NULL)
    {

        m_pxWireEndSpike->Update(-1.0f, true);
        m_pxWireEndSpike->Render(uRenderFlags, 0xFFFFFFFFu);
    }

    uRenderFlags |= 0x60000000;

    if (m_pxWire != NULL)
    {

        m_pxWire->Update(-1.0f, true);
        m_pxWire->Render(uRenderFlags, 0xFFFFFFFFu);
    }
}
// match: 0x015CFC70
void Sniper2_ClientEntity_TripMine::GetRenderAABB(Asura_Bounding_Box &xAABB) const
{
    PARENT::GetRenderAABB(xAABB);


    if (m_pxWireEndSpike != NULL)
    {
        Asura_Bounding_Box xTempBox;
        m_pxWireEndSpike->GetCoarseBoundingBox(xTempBox);
        xAABB.Set(xTempBox);
    }
}
// match: 0x015CFD50
void Sniper2_ClientEntity_TripMine::GetWireEndPosition(Asura_Vector_3 &xPosition) const
{

    if (m_pxWireEndSpike == NULL || !m_pxWireEndSpike->GetMarkerLocationFromHash(0x37B085, &xPosition, NULL, true, -1))
    {
        xPosition = m_xWireEndSpikePosition;
    }
}

// match: 0x015CFDF0
void Sniper2_ClientEntity_TripMine::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
{
    PARENT::ReadFromClientCreateStream(xStream, fServerTime);

    xStream >> m_xWireEndSpikePosition;
    xStream >> m_xWireEndSpikeOrientation;
}
// match: 0x015CFE80
void Sniper2_ClientEntity_TripMine::PostCreateInitialise()
{
    PARENT::PostCreateInitialise();

    if (GetSkinInstance().GetAnimation())
    {
        GetSkinInstance().GetAnimation()->SetPositionAndOrientation(GetCurrentPosition(), GetCurrentOrientation());
    }

    if (m_uWireEndSpikeSkinHash != 0u)
    {
        m_pxWireEndSpike = new Asura_Animation(m_uWireEndSpikeSkinHash);
        if (m_pxWireEndSpike != NULL)
        {
            Asura_Matrix_3x3 xOri;
            m_xWireEndSpikeOrientation.ToMatrix(xOri);
            m_pxWireEndSpike->SetPositionAndOrientation(m_xWireEndSpikePosition, xOri);
        }
    }

    if (m_uWireSkinHash != 0u)
    {
        m_pxWire = new Asura_Animation(m_uWireSkinHash);
        if (m_pxWire != NULL)
        {
            Asura_Vector_3 xPos;
            Asura_Matrix_3x3 xOri;
            if (!GetMarkerLocationFromHash(0x37B085, &xPos, &xOri, true, -1, false))
            {
                xPos = GetCurrentPosition();
                xOri = GetCurrentOrientation();
            }
            Asura_Vector_3 xOffset;

            if (m_pxWireEndSpike == NULL || !m_pxWireEndSpike->GetMarkerLocationFromHash(0x37B085, &xOffset, NULL, true, -1))
            {
                xOffset = m_xWireEndSpikePosition;
            }
            xOffset -= xPos;
            if (xOffset.MagnitudeSquared() >= 0.001f)
            {
                xOffset.Normalise();
                Asura_Maths::OrientationFromDirection(xOri, xOffset);
            }
            m_pxWire->SetPositionAndOrientation(xPos, xOri);
            m_pxWireEndModifier = new Sniper2_TripWire_BoneDataModifier_Entity(m_pxWire, *this);
        }
    }
}
// match: 0x015D0490
Asura_Entity *Sniper2_ClientEntity_TripMine::Create(const Asura_Message *pxMsg)
{
    if (pxMsg != NULL && pxMsg->GetMsgID() == 153)
    {
        Sniper2_ClientEntity_TripMine *pxTrip = new Sniper2_ClientEntity_TripMine(SNIPER2_ENTITYCLASS_TRIPMINE);
        if (pxTrip != NULL)
        {
            pxTrip->HandleMessage(pxMsg);
        }

        return pxTrip;
    }

    return NULL;
}
// match: 0x015D05F0
void Sniper2_ClientEntity_TripMine::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    PARENT::InitialiseFromBlueprint(xBlueprint);


    m_uWireEndSpikeSkinHash = xBlueprint.GetParameterAsHash(0x78D5C653, 0);


    m_uWireSkinHash = xBlueprint.GetParameterAsHash(0xC467CB82, 0);
}
// match: 0x015D0680
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_ClientEntity_TripMine::CreatePlacementEffect() const {
    if (m_uPlacementCFX != 0u)
    {

        unsigned int uSurfaceHash = 0u;

        Asura_Matrix_3x3 xOri;
        m_xWireEndSpikeOrientation.ToMatrix(xOri);

        Asura_Vector_3 xDirection(xOri.e12, xOri.e22, xOri.e32);
        Asura_Vector_3 xStart = m_xWireEndSpikePosition - xDirection * (fPLACEMENT_CFX_LOS_DISTANCE * 0.5f);

        Asura_LOS_InputData xInput(xStart, xDirection, GetGuid(), fPLACEMENT_CFX_LOS_DISTANCE);
        const Asura_LOS_OutputData *pxOutput = Asura_LOS::TestAgainstEnvironment(&xInput);
        if (pxOutput->m_uMaterialResponseHashID != 0u)
        {

            const Asura_MaterialResponse *pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(pxOutput->m_uMaterialResponseHashID, true);
            if (pxMaterial != NULL && pxMaterial->GetSurfaceTypeHash())
            {
                uSurfaceHash = pxMaterial->GetSurfaceTypeHash();
            }
        }

        if (uSurfaceHash != 0u)
        {
            Asura_Vector_3 xHitPos = xStart + xDirection * pxOutput->m_fDistanceToIntersection;

            Sniper2_CollisionFX_System::RegisterEffectFromLOSTest(xHitPos, xDirection, -xDirection, m_uPlacementCFX, uSurfaceHash, GetGuid(), -1);
        }
    }
}



// match: 0x015D0960
Sniper2_TripWire_BoneDataModifier_Entity::Sniper2_TripWire_BoneDataModifier_Entity(Asura_Animation *pxWire, const Sniper2_ClientEntity_TripMine &xOwner)
    : PARENT(pxWire), m_xOwner(xOwner)
{
}
// match: 0x015D0B70
void Sniper2_TripWire_BoneDataModifier_Entity::GetWireEndPosition(Asura_Vector_3 &xPosition) const
{
    m_xOwner.GetWireEndPosition(xPosition);
}
