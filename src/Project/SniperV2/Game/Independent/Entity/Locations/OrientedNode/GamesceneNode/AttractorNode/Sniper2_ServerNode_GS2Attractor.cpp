#include "Entity/Locations/OrientedNode/GamesceneNode/AttractorNode/Sniper2_ServerNode_GS2Attractor.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"














// data: 0x01E65E08
Asura_Hashed_List<Sniper2_ServerNode_GS2Attractor> Sniper2_ServerNode_GS2Attractor::s_xList(5);





// match: 0x0161A8A0
Sniper2_ServerNode_GS2Attractor::Sniper2_ServerNode_GS2Attractor(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerNode_GS2Node(usClassification, uGuid), PARENT(usClassification, uGuid), PARENT_ASURA(usClassification, uGuid) {
    s_xList.AddToList(this, true);
}


// match: 0x0161A9D0
Sniper2_ServerNode_GS2Attractor::~Sniper2_ServerNode_GS2Attractor()
{
    s_xList.RemoveFromList(this);
}


// match: 0x0161AA90
void Sniper2_ServerNode_GS2Attractor::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;


    PARENT_ASURA::ReadFromChunkStream(xStream);
    PARENT::ReadFromChunkStream(xStream);


    if (iVersion == CURRENT_CHUNK_VERSION)
    { // RULE-EXCEPTION: R17, target emits an empty branch here (line 60 holds only its jump)
    }
    else
    {
        ASURA_ASSERTF(iVersion <= CURRENT_CHUNK_VERSION, "Sniper2_ServerNode_GS2Attractor::ReadFromChunkStream - unhandled chunk version (%d)", iVersion);
    }
}


// match: 0x0161ABD0
void Sniper2_ServerNode_GS2Attractor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << static_cast<int>(CURRENT_CHUNK_VERSION);


    PARENT_ASURA::WriteToChunkStream(xStream);
    PARENT::WriteToChunkStream(xStream);


}


// match: 0x0161AC50
bool Sniper2_ServerNode_GS2Attractor::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == AsuraEntityClass_GS2Attractor) {

        return true;
    }

    return PARENT::IsBaseOrDerivativeOf(usClassification) || PARENT_ASURA::IsBaseOrDerivativeOf(usClassification);
}


// match: 0x0161AD00
bool Sniper2_ServerNode_GS2Attractor::HandleMessage(const Asura_Message *pxMessage)
{
    bool bRet = false;

    bRet |= PARENT::HandleMessage(pxMessage);
    bRet |= PARENT_ASURA::HandleMessage(pxMessage);

    return bRet;
}





















// match: 0x0161ADA0
Asura_Entity *Sniper2_ServerNode_GS2Attractor::Create(unsigned int uGuid)
{
    return new Sniper2_ServerNode_GS2Attractor(AsuraEntityClass_GS2Attractor, uGuid);
}


// match: 0x0161AEA0
void Sniper2_ServerNode_GS2Attractor::SendAttractionPulse()
{
    PARENT_ASURA::SendAttractionPulse();

    if (GetAttractType() == 1 && !IsAttractingSomething() &&


        GetSpecificGuid() != 999u) {















        const Sniper2_ServerEntity_Actor *pxPuppet = Sniper2_ServerEntity_Actor::FindEntity(GetSpecificGuid());
        if (pxPuppet != NULL && pxPuppet->IsEntityActive() && !pxPuppet->IsDead()) {

            if (GetAttractRange() == 0.0f || (pxPuppet->GetPosition() - GetPosition()).MagnitudeSquared() < GetAttractRange() * GetAttractRange()) {

                SendAttractionPulseToEntity(pxPuppet);
            }
        }
    }

}
