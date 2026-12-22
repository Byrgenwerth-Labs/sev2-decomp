#include "Sniper2_EntityDamage_Message_ApplyToEntity.h"
#include "Entity/Damage/Sniper2_EntityDamage_Messages.h"
#include "Core/Sniper2_Game_Core.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_Message_Compression.h"
#include "Network/Sniper2_MessageBuffer.h"
#include "Animation/Asura_PlatformHierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"






// match: 0x01605200
Sniper2_Message_EntityDamage_ApplyToEntity::Sniper2_Message_EntityDamage_ApplyToEntity(const void *pData)
    : m_xBitPacker(sizeof(Sniper2_EntityDamage_ApplyToEntity))
    , m_xBitUnpacker(pData, sizeof(Sniper2_EntityDamage_ApplyToEntity))
{
}
// match: 0x01605290
void Sniper2_Message_EntityDamage_ApplyToEntity::Receive(Sniper2_EntityDamage_ApplyToEntity &xData, const void *pData)
{
    Sniper2_Message_EntityDamage_ApplyToEntity xMessageInstance(pData);
    xMessageInstance.GetDamage(xData, pData);
}
// match: 0x016053C0
void Sniper2_Message_EntityDamage_ApplyToEntity::Send(const Sniper2_EntityDamage_ApplyToEntity &xData, unsigned int uFrom, unsigned int uTo)
{
    Sniper2_Message_EntityDamage_ApplyToEntity xMessageInstance(NULL);
    xMessageInstance.SetDamage(xData);
    Asura_Message *pxMessage = Asura_Network::CreateMessage(xMessageInstance.GetMessageID(), xMessageInstance.GetDataSize(), 0, xMessageInstance.GetData());

    if (pxMessage == NULL) {






        ASURA_ASSERT(false, "Failed to create network message");
        return;
    }

    pxMessage->SetFromGuid(uFrom);
    pxMessage->SetToGuid(uTo);
    Asura_Network::Send(pxMessage, true, true);
}
// match: 0x01605580
unsigned short Sniper2_Message_EntityDamage_ApplyToEntity::GetMessageID() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        return 32855;
    } else {
        return 32854;
    }
}



// match: 0x016055F0
unsigned int Sniper2_Message_EntityDamage_ApplyToEntity::GetDataSize() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        unsigned int uLen;
        m_xBitPacker.GetResult(uLen);
        return uLen;
    } else {
        return sizeof(Sniper2_EntityDamage_ApplyToEntity);
    }
}



// match: 0x016056A0
const void *Sniper2_Message_EntityDamage_ApplyToEntity::GetData() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        unsigned int uLen;
        return m_xBitPacker.GetResult(uLen);
    } else {
        return &m_xData;
    }
}




// match: 0x01605750
void Sniper2_Message_EntityDamage_ApplyToEntity::SetDamage(const Sniper2_EntityDamage_ApplyToEntity &xData)
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        Pack(xData);
        return;
    }
    m_xData = xData;
}



// match: 0x01605A40
void Sniper2_Message_EntityDamage_ApplyToEntity::GetDamage(Sniper2_EntityDamage_ApplyToEntity &xData, const void *pData)
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        Unpack(xData);
        return;
    }
    xData = *static_cast<const Sniper2_EntityDamage_ApplyToEntity *>(pData);
}



// match: 0x01605AC0
void Sniper2_Message_EntityDamage_ApplyToEntity::Pack(const Sniper2_EntityDamage_ApplyToEntity &xData)
{
    Sniper2_Compression::PackGuid(m_xBitPacker, xData.m_uHitGuid);
    Sniper2_Compression::PackDamageFloat(m_xBitPacker, xData.m_fHealth);
    Sniper2_Compression::PackDamageFloat(m_xBitPacker, xData.m_fAmount);
    Sniper2_Compression::PackFloat(m_xBitPacker, xData.m_fImpulseStrength);
    Sniper2_Compression::PackInt(m_xBitPacker, xData.m_iBoneID);
    Sniper2_Compression::PackInt(m_xBitPacker, xData.m_iPFXAttachBoneID);
    Sniper2_Compression::PackSkinElementFlags(m_xBitPacker, xData.m_uNewDestroyedSkinElementFlags);
    Sniper2_Compression::PackSkinElementFlags(m_xBitPacker, xData.m_uGibbedSkinElementFlags);
    Sniper2_Compression::PackAttachmentID(m_xBitPacker, xData.m_iAttachmentID);
    Sniper2_Compression::PackBool(m_xBitPacker, xData.m_bSilent);
    Sniper2_Compression::PackBool(m_xBitPacker, xData.m_bScoped);
    Sniper2_Compression::PackBool(m_xBitPacker, xData.m_bHeadshot);
    Sniper2_Compression::PackFloat(m_xBitPacker, xData.m_fTimeStamp);

    const Sniper2_EntityDamage_ApplyDirectional &xParent = xData;
    Sniper2_EntityDamage_Messages::Pack(m_xBitPacker, xParent);
}
















// match: 0x01605CA0
void Sniper2_Message_EntityDamage_ApplyToEntity::Unpack(Sniper2_EntityDamage_ApplyToEntity &xData)
{
    Sniper2_Compression::UnpackGuid(m_xBitUnpacker, xData.m_uHitGuid);
    Sniper2_Compression::UnpackDamageFloat(m_xBitUnpacker, xData.m_fHealth);
    Sniper2_Compression::UnpackDamageFloat(m_xBitUnpacker, xData.m_fAmount);
    Sniper2_Compression::UnpackFloat(m_xBitUnpacker, xData.m_fImpulseStrength);
    Sniper2_Compression::UnpackInt(m_xBitUnpacker, xData.m_iBoneID);
    Sniper2_Compression::UnpackInt(m_xBitUnpacker, xData.m_iPFXAttachBoneID);
    Sniper2_Compression::UnpackSkinElementFlags(m_xBitUnpacker, xData.m_uNewDestroyedSkinElementFlags);
    Sniper2_Compression::UnpackSkinElementFlags(m_xBitUnpacker, xData.m_uGibbedSkinElementFlags);
    Sniper2_Compression::UnpackAttachmentID(m_xBitUnpacker, xData.m_iAttachmentID);
    Sniper2_Compression::UnpackBool(m_xBitUnpacker, xData.m_bSilent);
    Sniper2_Compression::UnpackBool(m_xBitUnpacker, xData.m_bScoped);
    Sniper2_Compression::UnpackBool(m_xBitUnpacker, xData.m_bHeadshot);
    Sniper2_Compression::UnpackFloat(m_xBitUnpacker, xData.m_fTimeStamp);

    Sniper2_EntityDamage_ApplyDirectional &xParent = xData;
    Sniper2_EntityDamage_Messages::Unpack(m_xBitUnpacker, xParent);
}






// match: 0x01605EA0
Sniper2_Message_EntityDamage_ApplyExit_ToEntity::Sniper2_Message_EntityDamage_ApplyExit_ToEntity(const void *pxData)
    : m_xBitPacker(sizeof(Sniper2_EntityDamage_ApplyToEntity))
    , m_xBitUnpacker(pxData, sizeof(Sniper2_EntityDamage_ApplyToEntity))
{
}
// match: 0x01605F30
void Sniper2_Message_EntityDamage_ApplyExit_ToEntity::SetDamage(const Sniper2_EntityDamage_ApplyExit_ToEntity &xData)
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        Pack(xData);
        return;
    }
    m_xData = xData;
}



// match: 0x01606030
void Sniper2_Message_EntityDamage_ApplyExit_ToEntity::GetDamage(Sniper2_EntityDamage_ApplyExit_ToEntity &xData, const void *pData)
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        Unpack(xData);
        return;
    }
    xData = *static_cast<const Sniper2_EntityDamage_ApplyExit_ToEntity *>(pData);
}



// match: 0x016060B0
unsigned short Sniper2_Message_EntityDamage_ApplyExit_ToEntity::GetMessageID() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        return 32873;
    } else {
        return 32874;
    }
}



// match: 0x01606120
unsigned int Sniper2_Message_EntityDamage_ApplyExit_ToEntity::GetDataSize() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        unsigned int uLen;
        m_xBitPacker.GetResult(uLen);
        return uLen;
    } else {
        return sizeof(Sniper2_EntityDamage_ApplyExit_ToEntity);
    }
}



// match: 0x016061D0
const void *Sniper2_Message_EntityDamage_ApplyExit_ToEntity::GetData() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        unsigned int uLen;
        return m_xBitPacker.GetResult(uLen);
    } else {
        return &m_xData;
    }
}



// match: 0x01606280
void Sniper2_Message_EntityDamage_ApplyExit_ToEntity::Pack(const Sniper2_EntityDamage_ApplyExit_ToEntity &xData)
{
    Sniper2_Compression::PackGuid(m_xBitPacker, xData.m_uHitGuid);
    Sniper2_Compression::PackHashID(m_xBitPacker, xData.m_uSurfaceHash);

    const Sniper2_EntityDamage_ApplyDirectional &xParent = xData;
    Sniper2_EntityDamage_Messages::Pack(m_xBitPacker, xParent);
}
// match: 0x01606320
void Sniper2_Message_EntityDamage_ApplyExit_ToEntity::Unpack(Sniper2_EntityDamage_ApplyExit_ToEntity &xData)
{
    Sniper2_Compression::UnpackGuid(m_xBitUnpacker, xData.m_uHitGuid);
    Sniper2_Compression::UnpackHashID(m_xBitUnpacker, xData.m_uSurfaceHash);

    Sniper2_EntityDamage_ApplyDirectional &xParent = xData;
    Sniper2_EntityDamage_Messages::Unpack(m_xBitUnpacker, xParent);
}
// match: 0x016063C0
void Sniper2_Message_EntityDamage_ApplyExit_ToEntity::Receive(Sniper2_EntityDamage_ApplyExit_ToEntity &xData, const void *pxData)
{
    Sniper2_Message_EntityDamage_ApplyExit_ToEntity xMessageInstance(pxData);
    xMessageInstance.GetDamage(xData, pxData);
}


// match: 0x016064E0
void Sniper2_Message_EntityDamage_ApplyExit_ToEntity::Send(const Sniper2_EntityDamage_ApplyExit_ToEntity &xData, unsigned int uFrom, unsigned int uTo, float fDelay, unsigned int uPathIndex)
{
    Sniper2_Message_EntityDamage_ApplyExit_ToEntity xMessageInstance(NULL);
    xMessageInstance.SetDamage(xData);
    Asura_Message *pxMessage = Asura_Network::CreateMessage(xMessageInstance.GetMessageID(), xMessageInstance.GetDataSize(), 0, NULL);
    if (pxMessage == NULL) {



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
