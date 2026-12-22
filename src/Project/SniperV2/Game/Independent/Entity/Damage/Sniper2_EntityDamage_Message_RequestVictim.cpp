#include "Sniper2_EntityDamage_Message_RequestVictim.h"
#include "Entity/Damage/Sniper2_EntityDamage_Messages.h"
#include "Core/Sniper2_Game_Core.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Network/Sniper2_MessageBuffer.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
// data: 0x01E64F20
unsigned int Sniper2_Message_EntityDamage_RequestVictim::s_uCacheIndex = 0;

// data: 0x01E64F38
Sniper2_Message_EntityDamage_RequestVictim_Cache_Entry Sniper2_Message_EntityDamage_RequestVictim::s_axRequestVictimCache[10];


















// match: 0x01607A50
Sniper2_Message_EntityDamage_RequestVictim::Sniper2_Message_EntityDamage_RequestVictim(const void *pData)
    : m_xBitPacker(sizeof(Sniper2_EntityDamage_RequestVictim))
    , m_xBitUnpacker(pData, sizeof(Sniper2_EntityDamage_RequestVictim))
{
}
// match: 0x01607AD0
void Sniper2_Message_EntityDamage_RequestVictim::Receive(Sniper2_EntityDamage_RequestVictim &xData, const void *pData)
{
    Sniper2_Message_EntityDamage_RequestVictim xMessageInstance(pData);
    xMessageInstance.GetDamage(xData, pData);
}
// match: 0x01607BF0
void Sniper2_Message_EntityDamage_RequestVictim::Send(const Sniper2_EntityDamage_RequestVictim &xData, unsigned int uFrom, unsigned int uTo, float fDelay, const bool bImmediate, const unsigned int uPathIndex)
{
    Sniper2_Message_EntityDamage_RequestVictim xMessageInstance(NULL);
    xMessageInstance.SetDamage(xData);

    if (bImmediate) {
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
    } else {
        if (s_uCacheIndex < 10) {
            s_axRequestVictimCache[s_uCacheIndex].m_xRequestVictimData = xData;
            s_axRequestVictimCache[s_uCacheIndex].m_uFromGuid = uFrom;
            s_axRequestVictimCache[s_uCacheIndex].m_uToGuid = uTo;
            s_axRequestVictimCache[s_uCacheIndex].m_bSent = false;
            ++s_uCacheIndex;
        }
    }
}






// match: 0x01607FE0
void Sniper2_Message_EntityDamage_RequestVictim::FlushCachedVictimMessage(const unsigned int uVictimGuid)
{
    for (unsigned int uCacheIndex = 0; uCacheIndex < s_uCacheIndex; ++uCacheIndex) {
        if (!s_axRequestVictimCache[uCacheIndex].m_bSent && s_axRequestVictimCache[uCacheIndex].m_xRequestVictimData.GetEntityToDamage() == uVictimGuid) {
            Sniper2_Message_EntityDamage_RequestVictim xMessageInstance(NULL);
            xMessageInstance.SetDamage(s_axRequestVictimCache[uCacheIndex].m_xRequestVictimData);
            Asura_Message *pxMessage = Asura_Network::CreateMessage(xMessageInstance.GetMessageID(), xMessageInstance.GetDataSize(), 0, xMessageInstance.GetData());
            if (pxMessage == NULL) {






                ASURA_ASSERT(false, "Failed to create network message");
                return;
            }
            pxMessage->SetFromGuid(s_axRequestVictimCache[uCacheIndex].m_uFromGuid);
            pxMessage->SetToGuid(s_axRequestVictimCache[uCacheIndex].m_uToGuid);
            Asura_Network::Send(pxMessage, true, true);
            s_axRequestVictimCache[uCacheIndex].m_bSent = true;
        }
    }
}


// match: 0x01608230
void Sniper2_Message_EntityDamage_RequestVictim::FlushAllCachedVictimMessages()
{
    for (unsigned int uCacheIndex = 0; uCacheIndex < s_uCacheIndex; ++uCacheIndex) {
        if (!s_axRequestVictimCache[uCacheIndex].m_bSent) {
            Sniper2_Message_EntityDamage_RequestVictim xMessageInstance(NULL);
            xMessageInstance.SetDamage(s_axRequestVictimCache[uCacheIndex].m_xRequestVictimData);
            Asura_Message *pxMessage = Asura_Network::CreateMessage(xMessageInstance.GetMessageID(), xMessageInstance.GetDataSize(), 0, xMessageInstance.GetData());
            if (pxMessage == NULL) {






                ASURA_ASSERT(false, "Failed to create network message");
                return;
            }
            pxMessage->SetFromGuid(s_axRequestVictimCache[uCacheIndex].m_uFromGuid);
            pxMessage->SetToGuid(s_axRequestVictimCache[uCacheIndex].m_uToGuid);
            Asura_Network::Send(pxMessage, true, true);
            s_axRequestVictimCache[uCacheIndex].m_bSent = true;
        }
    }
    s_uCacheIndex = 0;
}




// match: 0x01608470
unsigned short Sniper2_Message_EntityDamage_RequestVictim::GetMessageID() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        return 32853;
    } else {
        return 32852;
    }
}



// match: 0x016084E0
unsigned int Sniper2_Message_EntityDamage_RequestVictim::GetDataSize() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        unsigned int uLen;
        m_xBitPacker.GetResult(uLen);
        return uLen;
    } else {
        return sizeof(Sniper2_EntityDamage_RequestVictim);
    }
}



// match: 0x01608590
const void *Sniper2_Message_EntityDamage_RequestVictim::GetData() const
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        unsigned int uLen;
        return m_xBitPacker.GetResult(uLen);
    } else {
        return &m_xData;
    }
}




// match: 0x01608640
void Sniper2_Message_EntityDamage_RequestVictim::SetDamage(const Sniper2_EntityDamage_RequestVictim &xData)
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        Pack(xData);
        return;
    }
    m_xData = xData;
}



// match: 0x016086C0
void Sniper2_Message_EntityDamage_RequestVictim::GetDamage(Sniper2_EntityDamage_RequestVictim &xData, const void *pData)
{
    if (Sniper2_Game_Core::ShouldCompressDamageMessages()) {
        Unpack(xData);
        return;
    }
    xData = *static_cast<const Sniper2_EntityDamage_RequestVictim *>(pData);
}



// match: 0x01608740
void Sniper2_Message_EntityDamage_RequestVictim::Pack(const Sniper2_EntityDamage_RequestVictim &xData)
{
    Sniper2_EntityDamage_Messages::Pack(m_xBitPacker, xData);
}
// match: 0x016087A0
void Sniper2_Message_EntityDamage_RequestVictim::Unpack(Sniper2_EntityDamage_RequestVictim &xData)
{
    Sniper2_EntityDamage_Messages::Unpack(m_xBitUnpacker, xData);
}
