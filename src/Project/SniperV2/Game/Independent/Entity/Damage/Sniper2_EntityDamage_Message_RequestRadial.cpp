#include "Entity/Damage/Sniper2_EntityDamage_Message_RequestRadial.h"

#include "Camera/Asura_Camera.h"
#include "Core/Sniper2_Game_Core.h"

#include "Entity/Damage/Sniper2_EntityDamage_Messages.h"
#include "Entity/Sniper2_Messages.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_MessageBuffer.h"
#include "Network/Sniper2_Message_Compression.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_Iterator_BinaryTreeData.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_Mempool.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Damage/Sniper2_EntityDamage.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Stats.h"
#include "Inventory/Items/Sniper2_InventoryItem_Weapon.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"

#include "Visibility/Asura_Visibility_System.h"
#include "Network/Online/Asura_Lobby_Types.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"




// match: 0x01607000
Sniper2_Message_EntityDamage_RequestRadial::Sniper2_Message_EntityDamage_RequestRadial(const void *pData)
    : m_xBitPacker(sizeof(Sniper2_EntityDamage_RequestRadial)), m_xBitUnpacker(pData, sizeof(Sniper2_EntityDamage_RequestRadial))
{}
// match: 0x01607150
void Sniper2_Message_EntityDamage_RequestRadial::Receive(Sniper2_EntityDamage_RequestRadial &xData, const void *pData)
{
    Sniper2_Message_EntityDamage_RequestRadial xMessageInstance(pData);
    xMessageInstance.GetDamage(xData, pData); }
// match: 0x01607260
void Sniper2_Message_EntityDamage_RequestRadial::Send(const Sniper2_EntityDamage_RequestRadial &xData, unsigned int uFrom, float fDelay, unsigned int uPathIndex)
{


    Sniper2_Message_EntityDamage_RequestRadial xMessageInstance(NULL);

    xMessageInstance.SetDamage(xData);

    Asura_Message *pxMessage = Asura_Network::CreateMessage(xMessageInstance.GetMessageID(), xMessageInstance.GetDataSize(), 0, NULL);

    if (!pxMessage) {

        ASURA_ASSERT(false, "Failed to create network message");
        return;
    }

    if (pxMessage->GetData()) {

        Asura_Mem::Copy(pxMessage->GetData(), xMessageInstance.GetData(), xMessageInstance.GetDataSize());
    }

    pxMessage->SetFromGuid(uFrom);
    pxMessage->SetToGuid(0);
    Sniper2_MessageBuffer::Send(pxMessage, fDelay, uPathIndex);
}
// match: 0x01607420
unsigned short Sniper2_Message_EntityDamage_RequestRadial::GetMessageID() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {

        return SNIPER2_MSGID_ENTITYDAMAGE_REQUEST_RADIAL_COMPRESSED;

    } else {

        return SNIPER2_MSGID_ENTITYDAMAGE_REQUEST_RADIAL;
    }
}
// match: 0x01607490
unsigned int Sniper2_Message_EntityDamage_RequestRadial::GetDataSize() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {

        unsigned int uLen;
        m_xBitPacker.GetResult(uLen);
        return uLen;

    } else {

        return sizeof(Sniper2_EntityDamage_RequestRadial);
    }
}
// match: 0x01607540
const void *Sniper2_Message_EntityDamage_RequestRadial::GetData() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {

        unsigned int uLen;
        return m_xBitPacker.GetResult(uLen);

    } else {

        return &m_xData;
    }
}

// match: 0x016075F0
void Sniper2_Message_EntityDamage_RequestRadial::SetDamage(const Sniper2_EntityDamage_RequestRadial &xData)
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {

        Pack(xData);

    } else {

        m_xData = xData;
    }
}
// match: 0x01607810
void Sniper2_Message_EntityDamage_RequestRadial::GetDamage(Sniper2_EntityDamage_RequestRadial &xData, const void *pData)
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {

        Unpack(xData);

    } else {

        xData = *static_cast<const Sniper2_EntityDamage_RequestRadial *>(pData);
    }
}
// match: 0x01607890
void Sniper2_Message_EntityDamage_RequestRadial::Pack(const Sniper2_EntityDamage_RequestRadial &xData)
{






    Sniper2_Compression::PackFloat(m_xBitPacker, xData.m_fRadiusFor100PercentDamage);
    Sniper2_Compression::PackFloat(m_xBitPacker, xData.m_fRadiusFor0PercentDamage);
    Sniper2_Compression::PackBool(m_xBitPacker, xData.m_bPerformLOSTest);
    Sniper2_Compression::PackPositionVector(m_xBitPacker, xData.m_xOrigin);

    const Sniper2_EntityDamage_RequestSpatial &xParent = xData;
    Sniper2_EntityDamage_Messages::Pack(m_xBitPacker, xParent);

}
// match: 0x01607970
void Sniper2_Message_EntityDamage_RequestRadial::Unpack(Sniper2_EntityDamage_RequestRadial &xData)
{

    Sniper2_Compression::UnpackFloat(m_xBitUnpacker, xData.m_fRadiusFor100PercentDamage);
    Sniper2_Compression::UnpackFloat(m_xBitUnpacker, xData.m_fRadiusFor0PercentDamage);
    Sniper2_Compression::UnpackBool(m_xBitUnpacker, xData.m_bPerformLOSTest);
    Sniper2_Compression::UnpackPositionVector(m_xBitUnpacker, xData.m_xOrigin);

    Sniper2_EntityDamage_RequestSpatial &xParent = xData;
    Sniper2_EntityDamage_Messages::Unpack(m_xBitUnpacker, xParent);

}
