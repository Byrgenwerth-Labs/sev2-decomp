#include "Entity/Affectors/Sniper2_Wind_Messages.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Network/Asura_NetMsg.h"

// data: 0x01A367B4
static float dbg_fWindVelocityChangeThreshold = 0.01f;






















// match: 0x0162D760
// Sniper2_Message_Wind_ClientCreate::RegisterFields
bool Sniper2_Message_Wind_ClientCreate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == 153) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");
        ASURA_ASSERT(usEntityClassification == SNIPER2_ENTITYCLASS_AFFECTOR_WIND, "unexpected classification");

        unsigned char ucNumFields = Sniper2_Message_Wind_ClientCreate::GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_Wind_ClientUpdate));
        Sniper2_Message_Wind_ClientCreate::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }
    return false;
}

// match: 0x0162D960
void Sniper2_Message_Wind_ClientCreate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_Wind_ClientCreate xDummy;
    pxNetMsg->RegisterFloatFieldBits("m_xVelocity.x", Asura_FieldType_CompressedFloat, reinterpret_cast<unsigned int>(&xDummy.m_xVelocity.x) - reinterpret_cast<unsigned int>(&xDummy), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterFloatFieldBits("m_xVelocity.y", Asura_FieldType_CompressedFloat, reinterpret_cast<unsigned int>(&xDummy.m_xVelocity.y) - reinterpret_cast<unsigned int>(&xDummy), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterFloatFieldBits("m_xVelocity.z", Asura_FieldType_CompressedFloat, reinterpret_cast<unsigned int>(&xDummy.m_xVelocity.z) - reinterpret_cast<unsigned int>(&xDummy), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterFloatFieldBits("m_fMaxWindSpeed", Asura_FieldType_CompressedFloat, reinterpret_cast<unsigned int>(&xDummy.m_fMaxWindSpeed) - reinterpret_cast<unsigned int>(&xDummy), 32u, 8u, -1.0f, 1.0f, 1, Asura_Threshold_AnyChange, 0.01f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_uBlueprintHashID", Asura_FieldType_uint, reinterpret_cast<unsigned int>(&xDummy.m_uBlueprintHashID) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
}



// match: 0x0162DB90
bool Sniper2_Message_Wind_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == 152) {


        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");
        ASURA_ASSERT(usEntityClassification == SNIPER2_ENTITYCLASS_AFFECTOR_WIND, "unexpected classification");

        unsigned char ucNumFields = Sniper2_Message_Wind_ClientUpdate::GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_Wind_ClientUpdate));
        Sniper2_Message_Wind_ClientUpdate::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }
    return false;
}

// match: 0x0162DD90
// Sniper2_Message_Wind_ClientUpdate::RegisterFields
void Sniper2_Message_Wind_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_Wind_ClientUpdate xDummy;
    // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance for Asura_NetMsg::RegisterField
    pxNetMsg->RegisterField("m_xVelocity", Asura_FieldType_vector3, reinterpret_cast<unsigned int>(&xDummy.m_xVelocity) - reinterpret_cast<unsigned int>(&xDummy), 96u, 1, Asura_Threshold_Magnitude, dbg_fWindVelocityChangeThreshold);
}
