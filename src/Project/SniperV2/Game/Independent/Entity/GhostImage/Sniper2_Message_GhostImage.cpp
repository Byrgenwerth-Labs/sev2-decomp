#include "Entity/GhostImage/Sniper2_Message_GhostImage.h"
#include "Entity/GhostImage/Sniper2_ServerEntity_GhostImage.h"
#include "Network/Asura_NetMsg.h"


























// match: 0x01645E40
// Sniper2_Message_GhostImage_ClientUpdate::FillGhostImage
void Sniper2_Message_GhostImage_ClientUpdate::FillGhostImage(Sniper2_ServerEntity_GhostImage *pxGhostImage)
{
    m_uOwnerGuid = pxGhostImage->GetGhostImageOwnerGuid();
    m_bIsVisible = pxGhostImage->GetIsGhostImageVisible();
    m_xOrientation = pxGhostImage->GetGhostImageOrientation();
    m_xPosition = pxGhostImage->GetGhostImagePosition();
}



// match: 0x01646050
bool Sniper2_Message_GhostImage_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == 152) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");

        unsigned char ucNumFields = Sniper2_Message_GhostImage_ClientUpdate::GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Sniper2_Message_GhostImage_ClientUpdate));
        Sniper2_Message_GhostImage_ClientUpdate::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }
    return false;
}

// match: 0x016461F0
// Sniper2_Message_GhostImage_ClientUpdate::RegisterFields
void Sniper2_Message_GhostImage_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Sniper2_Message_GhostImage_ClientUpdate xDummy;
    // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance for Asura_NetMsg::RegisterField
    pxNetMsg->RegisterField("m_bIsVisible", Asura_FieldType_char, reinterpret_cast<unsigned int>(&xDummy.m_bIsVisible) - reinterpret_cast<unsigned int>(&xDummy), 8u, 1, Asura_Threshold_AnyChange, 0.0f);
    // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance for Asura_NetMsg::RegisterField
    pxNetMsg->RegisterField("m_uOwnerGuid", Asura_FieldType_uint, reinterpret_cast<unsigned int>(&xDummy.m_uOwnerGuid) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f);
    // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance for Asura_NetMsg::RegisterField
    pxNetMsg->RegisterField("m_xOrientation", Asura_FieldType_CompressedQuat, reinterpret_cast<unsigned int>(&xDummy.m_xOrientation) - reinterpret_cast<unsigned int>(&xDummy), 128u, 1, Asura_Threshold_Magnitude, 0.01f);
    // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance for Asura_NetMsg::RegisterField
    pxNetMsg->RegisterField("m_xPosition", Asura_FieldType_CompressedPosition, reinterpret_cast<unsigned int>(&xDummy.m_xPosition) - reinterpret_cast<unsigned int>(&xDummy), 96u, 1, Asura_Threshold_Magnitude, 0.01f);
}
