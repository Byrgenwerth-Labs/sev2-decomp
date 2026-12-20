#include "Sniper2_EntityDamage_Messages.h"
#include "Entity/Damage/Sniper2_EntityDamage.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/Damage/Sniper2_EntityDamage_RequestVictim.h"
#include "Network/Sniper2_Message_Compression.h"
#include "SpecialFX/PFX/Asura_PFX_Enums.h"
#include "Core/Asura_Mempool.h"
#include "Camera/Asura_Frustum_Planes.h"
#include "Core/Asura_DynamicBVH.h"
#include "Collections/Asura_Collection_BinaryTree.h"
#include "Entity/Asura_Entity_System.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Core/Asura_Classified_List.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Core/Asura_FunctionSequencer.h"
#include "Core/Maths/Asura_Interpolator.h"
#include "Network/Asura_Network.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "Core/Asura_StringBuffer.h"
#include "Input/Asura_Input.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Core/Sniper2_Enums.h"// match: 0x016093F0
void Sniper2_EntityDamage_Messages::Pack(Asura_BitPacker &xBitPacker, const Sniper2_EntityDamage &xData)
{
    Sniper2_Compression::PackDamageHash(xBitPacker, xData.m_uTypeHash);
    Sniper2_Compression::PackHashID(xBitPacker, xData.m_uWeaponBPHash);
    Sniper2_Compression::PackGuid(xBitPacker, xData.m_uAttackerGuid);
    Sniper2_Compression::PackGuid(xBitPacker, xData.m_uParentGuid);
    Sniper2_Compression::PackUInt(xBitPacker, xData.m_uDamageTicket);
    Sniper2_Compression::PackFloat(xBitPacker, xData.m_fInitialDamage);
}





// match: 0x016094C0
void Sniper2_EntityDamage_Messages::Pack(Asura_BitPacker &xBitPacker, const Sniper2_EntityDamage_ApplyDirectional &xData)
{
    Sniper2_Compression::PackVector(xBitPacker, xData.m_xPointOfImpact);
    Sniper2_Compression::PackUnitVector(xBitPacker, xData.m_xDirection);
    Sniper2_Compression::PackUnitVector(xBitPacker, xData.m_xNormal);
    Sniper2_Compression::PackHashID(xBitPacker, xData.m_uCollisionTypeHash);

    const Sniper2_EntityDamage &xParent = xData;
    Pack(xBitPacker, xParent);
}





// match: 0x01609580
void Sniper2_EntityDamage_Messages::Pack(Asura_BitPacker &xBitPacker, const Sniper2_EntityDamage_Request &xData)
{
    Sniper2_Compression::PackHashID(xBitPacker, xData.m_uFromMarkerPointHash);

    const Sniper2_EntityDamage &xParent = xData;
    Pack(xBitPacker, xParent);
}


// match: 0x01609600
void Sniper2_EntityDamage_Messages::Pack(Asura_BitPacker &xBitPacker, const Sniper2_EntityDamage_RequestSpatial &xData)
{
    Sniper2_Compression::PackDamageFloat(xBitPacker, xData.m_fMaxImpulseStrength);
    Sniper2_Compression::PackGuid(xBitPacker, xData.m_uIgnoreGuid);

    const Sniper2_EntityDamage_Request &xParent = xData;
    Pack(xBitPacker, xParent);
}



// match: 0x01609690
void Sniper2_EntityDamage_Messages::Pack(Asura_BitPacker &xBitPacker, const Sniper2_EntityDamage_RequestVictim &xData)
{
    Sniper2_Compression::PackGuid(xBitPacker, xData.m_uEntityToDamage);
    Sniper2_Compression::PackVector(xBitPacker, xData.m_xPointOfImpact);
    Sniper2_Compression::PackUnitVector(xBitPacker, xData.m_xDirection);
    Sniper2_Compression::PackUnitVector(xBitPacker, xData.m_xNormal);
    Sniper2_Compression::PackUnitVector(xBitPacker, xData.m_xDirection);
    Sniper2_Compression::PackFloat(xBitPacker, xData.m_fImpulseStrength);
    Sniper2_Compression::PackHashID(xBitPacker, xData.m_uSurfaceHash);
    Sniper2_Compression::PackHashID(xBitPacker, xData.m_uCollisionType);
    Sniper2_Compression::PackInt(xBitPacker, xData.m_iBoneID);
    Sniper2_Compression::PackInt(xBitPacker, xData.m_iPFXBoneIDOverride);
    Sniper2_Compression::PackAttachmentID(xBitPacker, xData.m_iAttachmentID);
    Sniper2_Compression::PackBool(xBitPacker, xData.m_bSilent);
    Sniper2_Compression::PackBool(xBitPacker, xData.m_bDoNotFlinch);
    Sniper2_Compression::PackBool(xBitPacker, xData.m_bBulletCamDeath);
    Sniper2_Compression::PackBool(xBitPacker, xData.m_bScoped);
    Sniper2_Compression::PackBool(xBitPacker, xData.m_bHeadshot);
    Sniper2_Compression::PackBool(xBitPacker, xData.m_bGutshot);
    Sniper2_Compression::PackFloat(xBitPacker, xData.m_fTimeStamp);

    const Sniper2_EntityDamage_Request &xParent = xData;
    Pack(xBitPacker, xParent);
}













// match: 0x016098B0
void Sniper2_EntityDamage_Messages::Unpack(Asura_BitUnpacker &xBitUnpacker, Sniper2_EntityDamage &xData)
{
    Sniper2_Compression::UnpackDamageHash(xBitUnpacker, xData.m_uTypeHash);
    Sniper2_Compression::UnpackHashID(xBitUnpacker, xData.m_uWeaponBPHash);
    Sniper2_Compression::UnpackGuid(xBitUnpacker, xData.m_uAttackerGuid);
    Sniper2_Compression::UnpackGuid(xBitUnpacker, xData.m_uParentGuid);
    Sniper2_Compression::UnpackUInt(xBitUnpacker, xData.m_uDamageTicket);
    Sniper2_Compression::UnpackFloat(xBitUnpacker, xData.m_fInitialDamage);
}
// match: 0x01609980
void Sniper2_EntityDamage_Messages::Unpack(Asura_BitUnpacker &xBitUnpacker, Sniper2_EntityDamage_ApplyDirectional &xData)
{
    Sniper2_Compression::UnpackVector(xBitUnpacker, xData.m_xPointOfImpact);
    Sniper2_Compression::UnpackUnitVector(xBitUnpacker, xData.m_xDirection);
    Sniper2_Compression::UnpackUnitVector(xBitUnpacker, xData.m_xNormal);
    Sniper2_Compression::UnpackHashID(xBitUnpacker, xData.m_uCollisionTypeHash);

    Sniper2_EntityDamage &xParent = xData;
    Unpack(xBitUnpacker, xParent);
}


// match: 0x01609A40
void Sniper2_EntityDamage_Messages::Unpack(Asura_BitUnpacker &xBitUnpacker, Sniper2_EntityDamage_Request &xData)
{
    Sniper2_Compression::UnpackHashID(xBitUnpacker, xData.m_uFromMarkerPointHash);

    Sniper2_EntityDamage &xParent = xData;
    Unpack(xBitUnpacker, xParent);
}
// match: 0x01609AC0
void Sniper2_EntityDamage_Messages::Unpack(Asura_BitUnpacker &xBitUnpacker, Sniper2_EntityDamage_RequestSpatial &xData)
{
    Sniper2_Compression::UnpackDamageFloat(xBitUnpacker, xData.m_fMaxImpulseStrength);
    Sniper2_Compression::UnpackGuid(xBitUnpacker, xData.m_uIgnoreGuid);

    Sniper2_EntityDamage_Request &xParent = xData;
    Unpack(xBitUnpacker, xParent);
}
// match: 0x01609B50
void Sniper2_EntityDamage_Messages::Unpack(Asura_BitUnpacker &xBitUnpacker, Sniper2_EntityDamage_RequestVictim &xData)
{
    Sniper2_Compression::UnpackGuid(xBitUnpacker, xData.m_uEntityToDamage);
    Sniper2_Compression::UnpackVector(xBitUnpacker, xData.m_xPointOfImpact);
    Sniper2_Compression::UnpackUnitVector(xBitUnpacker, xData.m_xDirection);
    Sniper2_Compression::UnpackUnitVector(xBitUnpacker, xData.m_xNormal);
    Sniper2_Compression::UnpackUnitVector(xBitUnpacker, xData.m_xDirection);
    Sniper2_Compression::UnpackFloat(xBitUnpacker, xData.m_fImpulseStrength);
    Sniper2_Compression::UnpackHashID(xBitUnpacker, xData.m_uSurfaceHash);
    Sniper2_Compression::UnpackHashID(xBitUnpacker, xData.m_uCollisionType);
    Sniper2_Compression::UnpackInt(xBitUnpacker, xData.m_iBoneID);
    Sniper2_Compression::UnpackInt(xBitUnpacker, xData.m_iPFXBoneIDOverride);
    Sniper2_Compression::UnpackAttachmentID(xBitUnpacker, xData.m_iAttachmentID);
    Sniper2_Compression::UnpackBool(xBitUnpacker, xData.m_bSilent);
    Sniper2_Compression::UnpackBool(xBitUnpacker, xData.m_bDoNotFlinch);
    Sniper2_Compression::UnpackBool(xBitUnpacker, xData.m_bBulletCamDeath);
    Sniper2_Compression::UnpackBool(xBitUnpacker, xData.m_bScoped);
    Sniper2_Compression::UnpackBool(xBitUnpacker, xData.m_bHeadshot);
    Sniper2_Compression::UnpackBool(xBitUnpacker, xData.m_bGutshot);
    Sniper2_Compression::UnpackFloat(xBitUnpacker, xData.m_fTimeStamp);

    Sniper2_EntityDamage_Request &xParent = xData;
    Unpack(xBitUnpacker, xParent);
}
