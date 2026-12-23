#include "Inventory/Sniper2_AmmoStore.h"
#include "Animation/Asura_PlatformHierarchy.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"































// match: 0x0169DFC0
Sniper2_AmmoStore::Sniper2_AmmoStore(Sniper2_Inventory_System &)
    : m_xAmmoTree(16u, NULL)
{
}
// match: 0x0169E020
Sniper2_AmmoStore::~Sniper2_AmmoStore()
{
    ClearAllAmmoTypes();
}

// match: 0x0169E080
void Sniper2_AmmoStore::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;



    ASURA_ASSERT(uVersion <= Sniper2_AmmoStore::CHUNK_VERSION, "Unexpected chunk-version found for AmmoStore.");

    ClearAllAmmoTypes();

    unsigned int uNumTypes = 0u;
    xStream >> uNumTypes;
    for (unsigned int u = 0u; u < uNumTypes; ++u) {



        Sniper2_AmmoType *pxAmmoType = new Sniper2_AmmoType;
        if (pxAmmoType != NULL) {
            pxAmmoType->ReadFromChunkStream(xStream);
            m_xAmmoTree.Insert(pxAmmoType->GetTypeHash(), pxAmmoType);
        }
    }


    ASURA_ASSERT(m_xAmmoTree.GetSize() == uNumTypes, "number of ammo types wrong post load");
}
// match: 0x0169E2D0
void Sniper2_AmmoStore::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<int>(CHUNK_VERSION);
    unsigned int uNumAmmoTypes = m_xAmmoTree.GetSize();
    xStream << uNumAmmoTypes;
    AmmoTree::ConstIterator xIt = m_xAmmoTree.BeginIteration();
    while (!xIt.IsDone()) {
        Sniper2_AmmoType *pxAmmotype = xIt.GetData();
        xIt.Next();





        ASURA_ASSERT(pxAmmotype, "Missing ammo type on chunk save");
        if (pxAmmotype != NULL) {
            pxAmmotype->WriteToChunkStream(xStream);
        }
    }
}

// match: 0x0169E430
void Sniper2_AmmoStore::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    unsigned int uNumAmmoTypes = m_xAmmoTree.GetSize();
    xStream << uNumAmmoTypes;
    AmmoTree::ConstIterator xIt = m_xAmmoTree.BeginIteration();
    while (!xIt.IsDone()) {
        Sniper2_AmmoType *pxAmmotype = xIt.GetData();
        xIt.Next();



        ASURA_ASSERT(pxAmmotype, "Missing ammo type on client create");
        if (pxAmmotype != NULL) {
            pxAmmotype->WriteToClientCreateStream(xStream);
        }
    }
}

// match: 0x0169E580
void Sniper2_AmmoStore::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream)
{
    ClearAllAmmoTypes();
    unsigned int uNumTypes = 0u;
    xStream >> uNumTypes;
    for (unsigned int u = 0u; u < uNumTypes; ++u) {




        Sniper2_AmmoType *pxAmmoType = new Sniper2_AmmoType;
        if (pxAmmoType != NULL) {
            pxAmmoType->ReadFromClientCreateStream(xStream);
            m_xAmmoTree.Insert(pxAmmoType->GetTypeHash(), pxAmmoType);
        }
    }


    ASURA_ASSERT(m_xAmmoTree.GetSize() == uNumTypes, "number of ammo types wrong post client create");
}

// match: 0x0169E750
void Sniper2_AmmoStore::ClearAllAmmoTypes()
{
    AmmoTree::Iterator xIt = m_xAmmoTree.BeginIteration();
    while (!xIt.IsDone()) {
        Sniper2_AmmoType *pxAmmotype = xIt.GetData();
        delete pxAmmotype;
        m_xAmmoTree.Erase(xIt);
    }
}

// match: 0x0169E830
Sniper2_AmmoType *Sniper2_AmmoStore::GetAmmoType(unsigned int uType)
{
    AmmoTree::Iterator xIt = m_xAmmoTree.FindIterator(uType);
    if (!xIt.IsDone()) {
        return xIt.GetData();
    }

    Sniper2_AmmoType *pxAmmoType = Sniper2_AmmoType::CreateAmmoFromBlueprint(uType);
    if (pxAmmoType != NULL) {
        m_xAmmoTree.Insert(uType, pxAmmoType);
    }
    return pxAmmoType;
}


// match: 0x0169E920
const Sniper2_AmmoType *Sniper2_AmmoStore::FindAmmoType(unsigned int uType) const
{
    AmmoTree::ConstIterator xIt = m_xAmmoTree.FindIterator(uType);
    if (!xIt.IsDone()) {
        return xIt.GetData();
    }
    return NULL;
}


// match: 0x0169E9E0
bool Sniper2_AmmoStore::AddAmmoQuantity(unsigned int uQuantity, unsigned int uTypeHash)
{
    Sniper2_AmmoType *pxAmmoType = GetAmmoType(uTypeHash);
    if (pxAmmoType != NULL) {
        unsigned int uCurrent = pxAmmoType->GetAmmoQuantity();
        unsigned int uNew = Asura_Maths::Min<unsigned int>(uCurrent + uQuantity, pxAmmoType->GetMaxQuantity());
        pxAmmoType->SetAmmoQuantity(uNew);
        return uNew > uCurrent;
    }
    return false;
}

// match: 0x0169EAF0
void Sniper2_AmmoStore::AddUnlimitedAmmo(unsigned int uTypeHash)
{
    Sniper2_AmmoType *pxAmmoType = GetAmmoType(uTypeHash);
    if (pxAmmoType != NULL) {
        pxAmmoType->SetUnlimited(true);
    }
}


// match: 0x0169EBB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_AmmoType *Sniper2_AmmoType::CreateAmmoFromBlueprint(unsigned int uHash)
{
    Sniper2_AmmoType *pxAmmo = new Sniper2_AmmoType(uHash);
    if (pxAmmo->InitFromBlueprint()) {
        return pxAmmo;
    }
    delete pxAmmo;
    return NULL;
}



// match: 0x0169EC90
bool Sniper2_AmmoType::InitFromBlueprint()
{
    Asura_Blueprint *pxAmmoBP = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, m_uTypeHash);
    if (pxAmmoBP != NULL) {
        SetAmmoQuantity(0u);
        SetMaxQuantity(Asura_Maths::FloatToInt(pxAmmoBP->GetParameterAsFloat(0x28B065EF, 0.0f)));
        SetImpactDamageTypeHash(pxAmmoBP->GetParameterAsHash(0xFF85A8EF, 0u));
        SetCollisionTypeHash(pxAmmoBP->GetParameterAsHash(0x627EED6C, 0u));
        SetRicochetCollisionTypeHash(pxAmmoBP->GetParameterAsHash(0x65254B95, 0u));
        SetExitCollisionTypeHash(pxAmmoBP->GetParameterAsHash(0x2561750E, 0u));
        SetTrailPFXHash(pxAmmoBP->GetParameterAsHash(0x4C0F397C, 0u));
        SetTrailRicochetPFXHash(pxAmmoBP->GetParameterAsHash(0xEEDDACE5, 0u));
        SetWhizzBySoundHash(pxAmmoBP->GetParameterAsHash(0x06426847, 0u));
        SetMuzzleFlashHash(pxAmmoBP->GetParameterAsHash(0xBBD6D0B3, 0u));
        SetShellCasingHash(pxAmmoBP->GetParameterAsHash(0x0D4A151A, 0u));
        SetBulletGravity(pxAmmoBP->GetParameterAsFloat(0x5390C70C, 10.0f));
        SetWindDrift(pxAmmoBP->GetParameterAsFloat(0xE089C9DF, 0.0f));
        SetDamageModifier(pxAmmoBP->GetParameterAsFloat(0xEF6FAF46, 1.0f));
        SetDamageRadius(pxAmmoBP->GetParameterAsFloat(0x0FBC68C1, 1.0f));
        SetWhizzByModifier(pxAmmoBP->GetParameterAsFloat(0x63FAC278, 1.0f));
        SetMaxSpreadModifier(pxAmmoBP->GetParameterAsFloat(0x409C37AE, 1.0f));
        SetMinSpreadModifier(pxAmmoBP->GetParameterAsFloat(0xCA99001C, 1.0f));
        SetSpreadHeatUpModifier(pxAmmoBP->GetParameterAsFloat(0x92C15495, 1.0f));
        SetRecoilModifier(pxAmmoBP->GetParameterAsFloat(0xD1A00C19, 1.0f));
        SetPenetrationModifier(pxAmmoBP->GetParameterAsFloat(0xE6544F22, 1.0f));
        SetSurfaceTypeRicochetModifier(pxAmmoBP->GetParameterAsFloat(0xE9DE5E75, 1.0f));
        SetImpulseStrength(pxAmmoBP->GetParameterAsFloat(0x5B2F3036, 0.0f));
        return true;
    }
    return false;
}



// match: 0x0169F790
void Sniper2_AmmoType::OverrideEffects(Sniper2_RangedWeapon_ClientEffectsHandler *pxClientEffectsHandler)
{
    unsigned int uWhizzByModifier = GetWhizzBySoundHash();
    if (uWhizzByModifier != 0u) {
        pxClientEffectsHandler->m_pxClientData->m_uBulletBySoundHash = uWhizzByModifier;
    }
    unsigned int uMuzzleFlash = GetMuzzleFlashHash();
    if (uMuzzleFlash != 0u) {
        pxClientEffectsHandler->m_pxClientData->m_uMuzzleFlashPFXHash = uMuzzleFlash;
    }
}








// match: 0x0169F8B0
Sniper2_AmmoType::Sniper2_AmmoType()
{
    Reset();
}
// match: 0x0169F910
Sniper2_AmmoType::Sniper2_AmmoType(unsigned int uTypeHash)
{
    Reset();
    m_uTypeHash = uTypeHash;
}
// match: 0x0169F970
void Sniper2_AmmoType::Reset()
{
    m_uTypeHash = 0u;
    m_uImpactTypeHash = 0u;
    m_uCollisionTypeHash = 0u;
    m_uRicochetCollisionTypeHash = 0u;
    m_uExitCollisionTypeHash = 0u;
    m_uTrailPFXHash = 0u;
    m_uTrailRicochetPFXHash = 0u;
    m_uWhizzBySoundHashModifier = 0u;
    m_uMuzzleFlashPFX = 0u;
    m_uQuantity = 0u;
    m_uMaxQuantity = 0u;
    m_bUnlimited = false;
    m_fBulletGravity = 10.0f;
    m_fBulletWindDrift = 0.0f;
    m_fDamageModifier = 1.0f;
    m_fDamageRadius = 0.0f;
    m_fWhizzByRadiusModifier = 1.0f;
    m_fMaxSpreadModifier = 1.0f;
    m_fMinSpreadModifier = 1.0f;
    m_fSpreadHeatUpModifier = 1.0f;
    m_fRecoilModifier = 1.0f;
    m_fPenetrationModifier = 1.0f;
    m_fSurfaceTypeRicochetModifier = 1.0f;
    m_fImpulseStrength = 0.0f;
}

// match: 0x0169FB30
unsigned int Sniper2_AmmoType::GetAmmoQuantity() const
{
    if (m_bUnlimited) {
        return m_uMaxQuantity;
    }
    return m_uQuantity;
}

// match: 0x0169FB90
void Sniper2_AmmoType::SetAmmoQuantity(unsigned int uAmmo)
{
    if (!m_bUnlimited) {
        m_uQuantity = uAmmo;
    }
}

// match: 0x0169FBE0
void Sniper2_AmmoType::AddAmmoQuantity(unsigned int uAmmo)
{
    if (GetAmmoQuantity() + uAmmo < GetMaxQuantity()) {
        SetAmmoQuantity(GetAmmoQuantity() + uAmmo);
    } else {
        SetAmmoQuantity(GetAmmoQuantity());
    }
}



// match: 0x0169FC80
void Sniper2_AmmoType::ReduceAmmoQuantity(unsigned int uAmmo)
{
    if (GetAmmoQuantity() > uAmmo) {
        SetAmmoQuantity(GetAmmoQuantity() - uAmmo);
    } else {
        SetAmmoQuantity(0u);
    }
}




// match: 0x0169FD00
void Sniper2_AmmoType::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION, 0xFFFFFFFFu)) {
        return;
    }
    xHelper.SkipOld(4u, 14u, 4u);
    xHelper.SkipOld(3u, 8u, 4u);
    xHelper.SkipOld(3u, 8u, 4u);
    xHelper.SkipOld(3u, 8u, 4u);
    xHelper.SkipOld(3u, 8u, 4u);
    xHelper.SkipOld(3u, 8u, 4u);
    xHelper.Read<unsigned int>(0u, m_uTypeHash);
    InitFromBlueprint();
    xHelper.SkipOld(0u, 14u, 4u);
    xHelper.SkipOld(9u, 14u, 4u);
    xHelper.SkipOld(13u, 14u, 4u);
    xHelper.SkipOld(9u, 14u, 4u);
    xHelper.SkipOld(0u, 5u, 4u);
    xHelper.SkipOld(5u, 14u, 4u);
    xHelper.SkipOld(0u, 5u, 4u);
    xHelper.Read<unsigned int>(5u, m_uQuantity);
    xHelper.SkipOld(1u, 5u, 4u);
    xHelper.SkipOld(5u, 14u, 4u);
    xHelper.Read<bool>(6u, m_bUnlimited);
    xHelper.SkipOld(2u, 8u, 4u);
    xHelper.SkipOld(8u, 14u, 4u);
    xHelper.SkipOld(2u, 14u, 4u);
    xHelper.SkipOld(2u, 14u, 4u);
    xHelper.SkipOld(7u, 14u, 4u);
    xHelper.SkipOld(11u, 14u, 4u);
    xHelper.SkipOld(11u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
    xHelper.SkipOld(12u, 14u, 4u);
}









// match: 0x016A00A0
void Sniper2_AmmoType::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_uTypeHash;
    xStream << m_uQuantity;
    xStream << m_bUnlimited;
}


// match: 0x016A0130
void Sniper2_AmmoType::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream)
{
    xStream >> m_uTypeHash;
    InitFromBlueprint();
    xStream >> m_uQuantity;
    xStream >> m_bUnlimited;
}
// match: 0x016A01C0
void Sniper2_AmmoType::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    xStream << m_uTypeHash;
    xStream << m_uQuantity;
    xStream << m_bUnlimited;
}
