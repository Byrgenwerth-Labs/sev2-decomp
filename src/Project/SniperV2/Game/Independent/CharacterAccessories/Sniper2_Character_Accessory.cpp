#include "Sniper2_Character_Accessory.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"

















// match: 0x017B6EE0
// Sniper2_Character_Accessory::Sniper2_Character_Accessory
Sniper2_Character_Accessory::Sniper2_Character_Accessory(unsigned int uBlueprintHash)
    : m_uDLCPackBlueprintHash(uBlueprintHash)
    , m_uAttachmentHash(0u)
{
}

// match: 0x017B6FF0
// Sniper2_Character_Accessory::AttachAccessory
void Sniper2_Character_Accessory::AttachAccessory(Sniper2_ClientEntity_Actor &xClient)
{
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = xClient.GetAttachmentManager();
    if (pxAttachmentManager != NULL) {
        const Asura_Blueprint *pxAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(m_uDLCPackBlueprintHash, m_uAttachmentHash);
        if (pxAttachBP != NULL) {
            pxAttachmentManager->AddAttachment(pxAttachBP, 0u, 0u, 0u);
            pxAttachmentManager->ChangeAttachmentState(m_uAttachmentHash, Asura_ContainerState::GetOnStateHash(), 0u);
        }
    }
}

// match: 0x017B70D0
// Sniper2_Character_Accessory::DetachAccessory
void Sniper2_Character_Accessory::DetachAccessory(Sniper2_ClientEntity_Actor &xClient)
{
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = xClient.GetAttachmentManager();
    if (pxAttachmentManager != NULL) {
        pxAttachmentManager->DetachAttachment(m_uAttachmentHash, Asura_Vector_3(0.0f, 0.0f, 0.0f));
    }
}

// match: 0x017B7180
// Sniper2_Character_Accessory::DestroyAccessory
void Sniper2_Character_Accessory::DestroyAccessory(Sniper2_ClientEntity_Actor &xClient)
{
    Asura_PhysicalObject_AttachmentManager *pxAttachmentManager = xClient.GetAttachmentManager();
    if (pxAttachmentManager != NULL) {
        if (pxAttachmentManager->DoesAttachmentExist(m_uAttachmentHash)) {
            pxAttachmentManager->DestroyAttachment(m_uAttachmentHash);
        } else if (Asura_Network::IsServer()) {
            unsigned int uAttachmentGuid = pxAttachmentManager->GetGuidOfSpawnedEntity(m_uAttachmentHash);
            if (uAttachmentGuid != ASURA_GUID_UNREGISTERED) {
                Asura_Message *pxMessage = Asura_Network::CreateMessage(2, 0u, 0, NULL);
                if (pxMessage != NULL) {
                    pxMessage->SetToGuid(uAttachmentGuid);
                    pxMessage->SetFromGuid(xClient.GetGuid());
                    pxMessage->UseGuaranteedDelivery();
                    Asura_Network::Send(pxMessage, true, true);
                }
            }
        }
    }
}





// match: 0x017B72D0
// Sniper2_Character_Accessory::InitFromBlueprint
void Sniper2_Character_Accessory::InitFromBlueprint(unsigned int uRootHash, unsigned int uBlueprintHash)
{
    Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uRootHash, uBlueprintHash);
    if (pxBlueprint != NULL) {
        m_uAttachmentHash = pxBlueprint->GetParameterAsHash(0x8AF75923, 0u);
    }
}
