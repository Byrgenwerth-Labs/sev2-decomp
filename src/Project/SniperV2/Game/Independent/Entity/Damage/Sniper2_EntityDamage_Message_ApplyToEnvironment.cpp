#include "Entity/Damage/Sniper2_EntityDamage_Message_ApplyToEnvironment.h"
#include "Entity/Damage/Sniper2_EntityDamage_Messages.h"
#include "Core/Sniper2_Game_Core.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "Network/Sniper2_MessageBuffer.h"
#include "Network/Sniper2_Message_Compression.h"
#include "Camera/Asura_Camera.h"
#include "Core/Sniper2_Settings.h"
#include "Visibility/Asura_Visibility_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Entity/Damage/Sniper2_EntityDamage.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"

// match: 0x016066C0
Sniper2_Message_EntityDamage_ApplyToEnvironment::Sniper2_Message_EntityDamage_ApplyToEnvironment(const void *pData)
    : m_xBitPacker(sizeof(Sniper2_EntityDamage_ApplyToEnvironment)),
      m_xBitUnpacker(pData, sizeof(Sniper2_EntityDamage_ApplyToEnvironment))
{
}

// match: 0x016067A0
void Sniper2_Message_EntityDamage_ApplyToEnvironment::Receive(Sniper2_EntityDamage_ApplyToEnvironment &xData, const void *pData)
{
    Sniper2_Message_EntityDamage_ApplyToEnvironment xMessageInstance(pData);
    xMessageInstance.GetDamage(xData, pData);
}

// match: 0x016068B0
void Sniper2_Message_EntityDamage_ApplyToEnvironment::Send(const Sniper2_EntityDamage_ApplyToEnvironment &xData, unsigned int uFrom, unsigned int uTo, float fDelay, unsigned int uPathIndex)
{
    Sniper2_Message_EntityDamage_ApplyToEnvironment xMessageInstance(NULL);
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
    pxMessage->SetToGuid(uTo);

    Sniper2_MessageBuffer::Send(pxMessage, fDelay, uPathIndex);
}

// match: 0x01606A90
unsigned short Sniper2_Message_EntityDamage_ApplyToEnvironment::GetMessageID() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        return 32857;
    } else {
        return 32856;
    }
}

// match: 0x01606B00
unsigned int Sniper2_Message_EntityDamage_ApplyToEnvironment::GetDataSize() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        unsigned int uLen;
        m_xBitPacker.GetResult(uLen);
        return uLen;
    } else {
        return sizeof(Sniper2_EntityDamage_ApplyToEnvironment);
    }
}

// match: 0x01606BB0
const void *Sniper2_Message_EntityDamage_ApplyToEnvironment::GetData() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        unsigned int uLen;
        return m_xBitPacker.GetResult(uLen);
    } else {
        return &m_xData;
    }
}

// match: 0x01606C60
void Sniper2_Message_EntityDamage_ApplyToEnvironment::SetDamage(const Sniper2_EntityDamage_ApplyToEnvironment &xData)
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        Pack(xData);
        return;
    }
    m_xData = xData;
}

// match: 0x01606D80
void Sniper2_Message_EntityDamage_ApplyToEnvironment::GetDamage(Sniper2_EntityDamage_ApplyToEnvironment &xData, const void *pData)
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        Unpack(xData);
        return;
    }
    xData = *static_cast<const Sniper2_EntityDamage_ApplyToEnvironment *>(pData);
}

// match: 0x01606E00
void Sniper2_Message_EntityDamage_ApplyToEnvironment::Pack(const Sniper2_EntityDamage_ApplyToEnvironment &xData)
{
    Sniper2_Compression::PackHashID(m_xBitPacker, xData.m_uMaterialResponseHash);
    Sniper2_Compression::PackUInt(m_xBitPacker, xData.m_usPolyFlags);
    Sniper2_Compression::PackHashID(m_xBitPacker, xData.m_uCollisionTypeHash);
    Sniper2_Compression::PackHashID(m_xBitPacker, xData.m_uShakeHash);

    const Sniper2_EntityDamage_ApplyDirectional &xParent = xData;
    Sniper2_EntityDamage_Messages::Pack(m_xBitPacker, xParent);
}

// match: 0x01606EE0
void Sniper2_Message_EntityDamage_ApplyToEnvironment::Unpack(Sniper2_EntityDamage_ApplyToEnvironment &xData)
{
    Sniper2_Compression::UnpackHashID(m_xBitUnpacker, xData.m_uMaterialResponseHash);
    unsigned int uPolyFlags;
    Sniper2_Compression::UnpackUInt(m_xBitUnpacker, uPolyFlags);
    xData.m_usPolyFlags = static_cast<unsigned short>(uPolyFlags);
    Sniper2_Compression::UnpackHashID(m_xBitUnpacker, xData.m_uCollisionTypeHash);
    Sniper2_Compression::UnpackHashID(m_xBitUnpacker, xData.m_uShakeHash);

    Sniper2_EntityDamage_ApplyDirectional &xParent = xData;
    Sniper2_EntityDamage_Messages::Unpack(m_xBitUnpacker, xParent);
}
