#include "Entity/Damage/Sniper2_EntityDamage_Message_Trail.h"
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















// match: 0x016088C0
Sniper2_EntityDamage_Message_Trail::Sniper2_EntityDamage_Message_Trail(const void *pData)
    : m_xBitPacker(sizeof(Sniper2_BulletTrail_Data)),
      m_xBitUnpacker(pData, sizeof(Sniper2_BulletTrail_Data))
{
}

// match: 0x016089C0
void Sniper2_EntityDamage_Message_Trail::Receive(Sniper2_BulletTrail_Data &xData, const void *pData)
{
    Sniper2_EntityDamage_Message_Trail xMessageInstance(pData);
    xMessageInstance.GetDamage(xData, pData);
}

// match: 0x01608AE0
void Sniper2_EntityDamage_Message_Trail::Send(const Sniper2_BulletTrail_Data &xData, unsigned int uFrom, float fDelay)
{
    Sniper2_EntityDamage_Message_Trail xMessageInstance(NULL);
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

    if (Asura_Network::IsServer()) {
        pxMessage->SetToGuid(9);
    } else {
        pxMessage->SetToGuid(0);
    }

    Sniper2_MessageBuffer::Send(pxMessage, fDelay, 0);
}

// match: 0x01608D00
unsigned short Sniper2_EntityDamage_Message_Trail::GetMessageID() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        return 32861;
    } else {
        return 32860;
    }
}

// match: 0x01608D70
unsigned int Sniper2_EntityDamage_Message_Trail::GetDataSize() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        unsigned int uLen;
        m_xBitPacker.GetResult(uLen);
        return uLen;
    } else {
        return sizeof(Sniper2_BulletTrail_Data);
    }
}

// match: 0x01608E20
const void *Sniper2_EntityDamage_Message_Trail::GetData() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        unsigned int uLen;
        return m_xBitPacker.GetResult(uLen);
    } else {
        return &m_xData;
    }
}

// match: 0x01608ED0
void Sniper2_EntityDamage_Message_Trail::SetDamage(const Sniper2_BulletTrail_Data &xData)
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        Pack(xData);
        return;
    }
    m_xData = xData;
}

// match: 0x01609050
void Sniper2_EntityDamage_Message_Trail::GetDamage(Sniper2_BulletTrail_Data &xData, const void *pData)
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        Unpack(xData);
        return;
    }
    xData = *static_cast<const Sniper2_BulletTrail_Data *>(pData);
}

// match: 0x016090D0
void Sniper2_EntityDamage_Message_Trail::Pack(const Sniper2_BulletTrail_Data &xData)
{
    Sniper2_Compression::PackUIntBits(m_xBitPacker, xData.m_uPoints, 5);
    Sniper2_Compression::PackUIntBits(m_xBitPacker, xData.m_uRicochet, 5);
    Sniper2_Compression::PackVector(m_xBitPacker, xData.m_xDirection);

    for (unsigned int u = 0; u < xData.m_uPoints; ++u) {
        if (u == 0) {
            Sniper2_Compression::PackPositionVector(m_xBitPacker, xData.m_axPos[0]);
        } else {
            Sniper2_Compression::PackPositionVector(m_xBitPacker, xData.m_axPos[u] - xData.m_axPos[u - 1]);
        }
    }

    Sniper2_Compression::PackHashID(m_xBitPacker, xData.m_uPFXHash);
    Sniper2_Compression::PackHashID(m_xBitPacker, xData.m_uRicochetPFXHash);
}

// match: 0x01609260
void Sniper2_EntityDamage_Message_Trail::Unpack(Sniper2_BulletTrail_Data &xData)
{
    Sniper2_Compression::UnpackUIntBits(m_xBitUnpacker, xData.m_uPoints, 5);
    Sniper2_Compression::UnpackUIntBits(m_xBitUnpacker, xData.m_uRicochet, 5);
    Sniper2_Compression::UnpackVector(m_xBitUnpacker, xData.m_xDirection);

    for (unsigned int u = 0; u < xData.m_uPoints; ++u) {
        if (u == 0) {
            Sniper2_Compression::UnpackPositionVector(m_xBitUnpacker, xData.m_axPos[0]);
        } else {
            Sniper2_Compression::UnpackPositionVector(m_xBitUnpacker, xData.m_axPos[u]);
            xData.m_axPos[u] += xData.m_axPos[u - 1];
        }
    }

    Sniper2_Compression::UnpackHashID(m_xBitUnpacker, xData.m_uPFXHash);
    Sniper2_Compression::UnpackHashID(m_xBitUnpacker, xData.m_uRicochetPFXHash);
}
