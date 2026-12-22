#include "Entity/PhysicalObject/Lift/Sniper2_ClientEntity_Lift.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Network/Asura_Message.h"
#include "Animation/Asura_Hierarchy.h"
#include "Core/MetaElements/Asura_MetaTag_Query.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"























// data: 0x01E64530
Asura_Hashed_List<Sniper2_ClientEntity_Lift> Sniper2_ClientEntity_Lift::s_xList(4, false);




// match: 0x01590CA0
Sniper2_ClientEntity_Lift::Sniper2_ClientEntity_Lift(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_ClientEntity_PhysicalObject(usClassification), Asura_ClientEntity_Lift(usClassification), Sniper2_ClientEntity_PhysicalObject(usClassification)
{
    s_xList.AddToList(this, true);
}

// match: 0x01590E50
Sniper2_ClientEntity_Lift::~Sniper2_ClientEntity_Lift()
{
    s_xList.RemoveFromList(this);
}

// match: 0x01590F40
Asura_Entity *Sniper2_ClientEntity_Lift::Create(const Asura_Message *pxMsg)
{
    ASURA_ASSERT(pxMsg->GetMsgID() == ASURA_MSG_CLIENTUPDATE, "");
    ASURA_ASSERT(pxMsg->GetEntityClassification() == AsuraEntityClass_Lift, "");

    Sniper2_ClientEntity_Lift *pxLift = new Sniper2_ClientEntity_Lift(AsuraEntityClass_Lift);

    pxLift->HandleMessage(pxMsg);
    pxLift->InitialiseInstancePositionAndOrientation();

    return pxLift;
}

// match: 0x01591150
bool Sniper2_ClientEntity_Lift::HandleMessage(const Asura_Message *pxMsg)
{
    return Asura_ClientEntity_Lift::HandleMessage(pxMsg) || Sniper2_ClientEntity_PhysicalObject::HandleMessage(pxMsg);
}
