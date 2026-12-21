#include "Network/Sniper2_Message_Compression.h"
#include "Core/Asura_BitPacker.h"
#include "Network/Asura_NetMsg.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Debugging/Asura_Assert.h"
#include <math.h>
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"

// data: 0x019FD474
const Asura_NetMsg_CompressedPositionSettings Sniper2_NetMsg_CompressedPositionSettings_Normal = { 9, 7, 9, 6 };

// data: 0x01E66E1C
unsigned int Sniper2_Compression::s_uNumDamageTypes;
// data: 0x01E66E20
unsigned int *Sniper2_Compression::s_puHashIDs;
// data: 0x01E66E24
unsigned int Sniper2_Compression::s_uDamageIndexBits;
// data: 0x01E66E28
unsigned int Sniper2_Compression::s_uSkinElementBits;
























// match: 0x0167A6D0
void Sniper2_Compression::Initialise()
{
    if (s_puHashIDs != NULL) return;

    s_uNumDamageTypes = Asura_Blueprint_System::GetNumChildBlueprints(0x9643CB29, 0x2E06D1, false);
    ASURA_ASSERT(s_uNumDamageTypes, "Suspiciously we found no damage blueprints");

    s_puHashIDs = static_cast<unsigned int *>(Asura_Allocate(s_uNumDamageTypes * sizeof(unsigned int), __FILE__, __LINE__, 0));
    Asura_Blueprint *pxBlueprint;

    for (unsigned int u = 0; u < s_uNumDamageTypes; ++u) {

        pxBlueprint = Asura_Blueprint_System::GetChildBlueprint(0x9643CB29, 0x2E06D1, false, u);
        if (pxBlueprint != NULL) s_puHashIDs[u] = pxBlueprint->GetHashID();
    }

    s_uDamageIndexBits = Asura_Maths::GetCeilLog2(s_uNumDamageTypes + 1);


}
// match: 0x0167A8D0
void Sniper2_Compression::Shutdown()
{
    if (s_puHashIDs == NULL) return;
    Asura_Deallocate(s_puHashIDs, __FILE__, __LINE__);
    s_puHashIDs = NULL;
}

// match: 0x0167A950
void Sniper2_Compression::SetDefaultPositionCompression()
{

    Asura_NetMsg_System::SetPositionCompression(Sniper2_NetMsg_CompressedPositionSettings_Normal);

}



// match: 0x0167A9A0
bool Sniper2_Compression::CompressFloat(const float fIn, unsigned int &uOut, unsigned int uBitsX, unsigned int uBitsF, unsigned int uBitsS)
{
    float fMaxInteger = static_cast<float>(1 << uBitsX);
    float fMaxF = static_cast<float>(1 << uBitsF);

    uOut = (0.0f > fIn) ? 1 : 0;
    float fIntegerPart;
    float fFractionalPart = modff(fIn, &fIntegerPart);
    if (uOut != 0) {

        fIntegerPart = -fIntegerPart;
        fFractionalPart = -fFractionalPart;
    }

    ASURA_ASSERT(fFractionalPart >= 0.0f && fFractionalPart < 1.0f, "modff behaved unexpectedly");
    fFractionalPart *= fMaxF;
    uOut |= Asura_Maths::FloatToInt_Chop(fFractionalPart) << uBitsS;

    ASURA_ASSERTF(fIntegerPart < fMaxInteger, "Position %f out of range for NetMsg compression", fIn);

    const float fIntegerClamp = fMaxInteger - 1.0f;
    fIntegerPart = Asura_Maths::Min<float>(fIntegerPart, fIntegerClamp);
    uOut |= Asura_Maths::FloatToInt_Chop(fIntegerPart) << (uBitsS + uBitsF);

    return fMaxInteger > fIntegerPart;
}

// match: 0x0167AD40
void Sniper2_Compression::DecompressFloat(const unsigned int uIn, float &fOut, unsigned int uBitsF, unsigned int uBitsS)
{
    unsigned int uIntegerBits = 32 - (uBitsF + uBitsS);
    float fMaxF = static_cast<float>(1 << uBitsF);

    float fFractionalPart = static_cast<float>((uIn >> uBitsS) & ((1 << uBitsF) - 1));
    fFractionalPart /= fMaxF;

    fOut = static_cast<float>((uIn >> (uBitsS + uBitsF)) & ((1 << uIntegerBits) - 1));
    fOut += fFractionalPart;
    if (uIn & uBitsS) {

        fOut = -fOut;
    }
}


// match: 0x0167AE70
unsigned int Sniper2_Compression::ConvertDamageHashToIndex(unsigned int uDamageTypeHash)
{
    ASURA_ASSERT(s_puHashIDs, "Initialise not called");
    if (s_puHashIDs == NULL) return 0;
    if (uDamageTypeHash == 0) return s_uNumDamageTypes;
    for (unsigned int u = 0; u < s_uNumDamageTypes; ++u) {

        if (s_puHashIDs[u] == uDamageTypeHash) return u;
    }
    ASURA_ASSERTF(false, "ConvertDamageHashToIndex failed. Damage Type Hash is: 0x%08x", uDamageTypeHash);
    return 0;
}
// match: 0x0167B000
unsigned int Sniper2_Compression::ConvertIndexToDamageHash(unsigned int uDamageIndex)
{
    ASURA_ASSERT(s_puHashIDs, "Initialise not called");
    if (s_puHashIDs == NULL) return 0;
    if (uDamageIndex >= s_uNumDamageTypes) return 0;
    return s_puHashIDs[uDamageIndex];
}



// match: 0x0167B0D0
void Sniper2_Compression::PackVector(Asura_BitPacker &xBitPacker, const Asura_Vector_3 &x)
{
    PackFloat(xBitPacker, x.GetX());
    PackFloat(xBitPacker, x.GetY());
    PackFloat(xBitPacker, x.GetZ());
}
// match: 0x0167B170
void Sniper2_Compression::PackQuat(Asura_BitPacker &xBitPacker, const Asura_Quat &xQuat)
{
    PackFloat(xBitPacker, xQuat.x);
    PackFloat(xBitPacker, xQuat.y);
    PackFloat(xBitPacker, xQuat.z);
    PackFloat(xBitPacker, xQuat.w);
}


// match: 0x0167B220
void Sniper2_Compression::PackPositionVector(Asura_BitPacker &xBitPacker, const Asura_Vector_3 &x)
{

    const Asura_NetMsg_CompressedPositionSettings &xSettings = Asura_NetMsg_System::GetPositionCompression();
    unsigned int uCompressed;

    CompressFloat(x.x, uCompressed, xSettings.m_uBitsX, xSettings.m_uBitsF, 1);
    xBitPacker.Pack(uCompressed, xSettings.m_uBitsX + xSettings.m_uBitsF + 1);
    CompressFloat(x.y, uCompressed, xSettings.m_uBitsY, xSettings.m_uBitsF, 1);
    xBitPacker.Pack(uCompressed, xSettings.m_uBitsY + xSettings.m_uBitsF + 1);
    CompressFloat(x.z, uCompressed, xSettings.m_uBitsZ, xSettings.m_uBitsF, 1);
    xBitPacker.Pack(uCompressed, xSettings.m_uBitsZ + xSettings.m_uBitsF + 1);



}
// match: 0x0167B3B0
void Sniper2_Compression::PackUnitVector(Asura_BitPacker &xBitPacker, const Asura_Vector_3 &x)
{
    ASURA_ASSERT(Asura_Maths::Abs(x.MagnitudeSquared() - 1.0f) < 1e-4f, "PackUnitVector: Vector must be normalised");
    ASURA_ASSERT(Asura_Maths::Abs(x.x) < 1.05f, "PackUnitVector: You have set too large a vector.x in a unit vector, this isn't unit or less.");
    ASURA_ASSERT(Asura_Maths::Abs(x.y) < 1.05f, "PackUnitVector: You have set too large a vector.y in a unit vectore, this isn't unit or less.");
    ASURA_ASSERT(Asura_Maths::Abs(x.z) < 1.05f, "PackUnitVector: You have set too large a vector.z in a unit vector, this isn't unit or less.");
    unsigned int uCompressed;


    CompressFloat(x.x, uCompressed, 1, 6, 1);
    xBitPacker.Pack(uCompressed, 8);
    CompressFloat(x.y, uCompressed, 1, 6, 1);
    xBitPacker.Pack(uCompressed, 8);

    bool bPositive = x.z >= 0.0f;
    if (bPositive) {

        xBitPacker.Pack(1, 1);

    } else {

        xBitPacker.Pack(0, 1);
    }
}
// match: 0x0167B750
void Sniper2_Compression::PackHashID(Asura_BitPacker &xBitPacker, unsigned int uHashID)
{
    if (uHashID == 0) {

        xBitPacker.Pack(0, 1);

        return;
    }
    xBitPacker.Pack(1, 1);

    xBitPacker.Pack(uHashID, 32);


}
// match: 0x0167B7D0
void Sniper2_Compression::PackGuid(Asura_BitPacker &xBitPacker, unsigned int uGuid)
{
    if (uGuid == ASURA_GUID_UNREGISTERED) {

        xBitPacker.Pack(0, 1);

    } else {

        xBitPacker.Pack(1, 1);

        if (uGuid <= 3) {

            xBitPacker.Pack(0, 2);
            xBitPacker.Pack(uGuid, 2);

        } else if (uGuid <= 2047) {

            xBitPacker.Pack(1, 2);
            xBitPacker.Pack(uGuid, 12);

        } else if (uGuid <= 0x3FFFF) {

            xBitPacker.Pack(2, 2);
            xBitPacker.Pack(uGuid, 18);

        } else {

            ASURA_ASSERT(uGuid < (1<<24), "PackGuid out of range");
            xBitPacker.Pack(3, 2);
            xBitPacker.Pack(uGuid, 24);
        }
    }
}
// match: 0x0167B950
void Sniper2_Compression::PackFloat(Asura_BitPacker &xBitPacker, float f)
{
    ASURA_ASSERT(Asura_Maths::Abs(f)<=GetMaxFloat(), "Pack float - float our of range, do we really need to pass this large a value?");
    unsigned int uCompressed;

    float fAbs = Asura_Maths::Abs(f);

    if (1.0f > fAbs) {

        xBitPacker.Pack(0, 2);
        CompressFloat(f, uCompressed, 0, 10, 1);
        xBitPacker.Pack(uCompressed, 11);

    } else if (16.0f > fAbs) {

        xBitPacker.Pack(1, 2);
        CompressFloat(f, uCompressed, 4, 8, 1);
        xBitPacker.Pack(uCompressed, 13);

    } else if (512.0f > fAbs) {

        xBitPacker.Pack(2, 2);
        CompressFloat(f, uCompressed, 9, 6, 1);
        xBitPacker.Pack(uCompressed, 16);

    } else {

        xBitPacker.Pack(3, 2);
        CompressFloat(f, uCompressed, 16, 4, 1);
        xBitPacker.Pack(uCompressed, 21);

    }
}
// match: 0x0167BBF0
void Sniper2_Compression::PackDamageFloat(Asura_BitPacker &xBitPacker, float f)
{
    ASURA_ASSERTF(Asura_Maths::Abs(f)<=GetMaxDamage(), "Too large a damage value set in damage message (%.1f limit).", GetMaxDamage());
    unsigned int uCompressed;
    CompressFloat(f, uCompressed, 10, 5, 1);
    xBitPacker.Pack(uCompressed, 16);
}

// match: 0x0167BD50
void Sniper2_Compression::PackUInt(Asura_BitPacker &xBitPacker, unsigned int u)
{
    ASURA_ASSERT(u < 65536, "UInt too large");
    xBitPacker.Pack(u, 16);
}
// match: 0x0167BE00
void Sniper2_Compression::PackInt(Asura_BitPacker &xBitPacker, int u)
{
    u = u + 1;
    ASURA_ASSERT(u < 65536, "Int too large");
    xBitPacker.Pack(u, 16);
}
// match: 0x0167BEC0
void Sniper2_Compression::PackBool(Asura_BitPacker &xBitPacker, bool b)
{
    unsigned int u = (static_cast<unsigned int>(b) > 0);
    xBitPacker.Pack(u, 1);
}
// match: 0x0167BF30
void Sniper2_Compression::PackSkinElementFlags(Asura_BitPacker &xBitPacker, unsigned int u)
{
    unsigned int uBitsRequired = GetSkinElementBits();
    ASURA_ASSERT(u < (u_int)(1<<uBitsRequired), "Skin element flags too large");
    xBitPacker.Pack(u, uBitsRequired);
}
// match: 0x0167C040
void Sniper2_Compression::PackWeaponIndex(Asura_BitPacker &xBitPacker, unsigned int u)
{
    ASURA_ASSERT(u < (1<<3), "Weapon pack error");
    xBitPacker.Pack(u, 3);
}
// match: 0x0167C0F0
void Sniper2_Compression::PackDamageHash(Asura_BitPacker &xBitPacker, unsigned int uDamageHash)
{
    unsigned int u = ConvertDamageHashToIndex(uDamageHash);
    xBitPacker.Pack(u, s_uDamageIndexBits);
}
// match: 0x0167C160
void Sniper2_Compression::PackParametricFloat(Asura_BitPacker &xBitPacker, float f)
{
    unsigned int uCompressed;
    CompressFloat(f, uCompressed, 1, 6, 1);
    xBitPacker.Pack(uCompressed, 8);
}
// match: 0x0167C210
void Sniper2_Compression::PackParametricFloat2(Asura_BitPacker &xBitPacker, float f)
{
    unsigned int uCompressed;
    CompressFloat(f, uCompressed, 2, 5, 1);
    xBitPacker.Pack(uCompressed, 8);
}
// match: 0x0167C2C0
void Sniper2_Compression::PackUIntBits(Asura_BitPacker &xBitPacker, unsigned int u, unsigned int uBits)
{
    xBitPacker.Pack(u, uBits);
}
// match: 0x0167C320
void Sniper2_Compression::PackAttachmentID(Asura_BitPacker &xBitPacker, int u)
{
    if (u == -1) {

        xBitPacker.Pack(0, 1);

        return;
    }
    xBitPacker.Pack(1, 1);
    xBitPacker.Pack(u, 32);

}























// data: 0x019FD488
static const unsigned int auANIM_CONTROLLER_PRIORITY_MAP[26] = {
    0x00000080, 0x00000100, 0x00000180, 0x00000300, 0x00000400,
    0x00002000, 0x00002800, 0x00003000, 0x00003200, 0x00003300,
    0x00003400, 0x00003800, 0x00005000, 0x00006000, 0x00007000,
    0x00008000, 0x0000C000, 0x0000D000, 0x00010000, 0x00014000,
    0x00020000, 0x00028000, 0x0002C000, 0x00030000, 0x00030001,
    0x10000000
};

// match: 0x0167C3A0
void Sniper2_Compression::PackAnimControllerPriority(Asura_BitPacker &xBitPacker, unsigned int uPriority)
{
    unsigned int uIndex;
    for (uIndex = 0;
         uIndex < 25; ++uIndex) {

        if (uPriority <= auANIM_CONTROLLER_PRIORITY_MAP[uIndex]) {

            break;
        }
    }
    PackUIntBits(xBitPacker, uIndex, 5);
}
// match: 0x0167C430
void Sniper2_Compression::PackAnimDuration(Asura_BitPacker &xBitPacker, float fDuration)
{

    if (0.0f >= fDuration) {

        PackBool(xBitPacker, false);

        return;
    }
    PackBool(xBitPacker, true);


    PackFloat(xBitPacker, fDuration);

}
// match: 0x0167C4C0
void Sniper2_Compression::PackBulletPath(Asura_BitPacker &xBitPacker, const Sniper2_BulletPathNode &xPath)
{
    PackPositionVector(xBitPacker, xPath.m_xPos);
    unsigned int uTemp = xPath.m_eType;
    PackUIntBits(xBitPacker, uTemp, 3);
    uTemp = xPath.m_uHitBoneID;
    PackUIntBits(xBitPacker, uTemp, 7);
    PackBool(xBitPacker, xPath.m_bBCFatalHit != 0);
    PackBool(xBitPacker, xPath.m_bActorKill != 0);

    if (xPath.m_eType == Sniper2_BulletPathNode::HITENT || xPath.m_eType == Sniper2_BulletPathNode::EXITENT) {

        PackGuid(xBitPacker, xPath.m_uEntity);
        bool bHasDetailedHit = xPath.m_pxDetailedEntityHit != NULL;
        PackBool(xBitPacker, bHasDetailedHit);
        if (bHasDetailedHit) {

            PackPositionVector(xBitPacker, xPath.m_pxDetailedEntityHit->m_xPredictedEntityPos);
            PackHashID(xBitPacker, xPath.m_pxDetailedEntityHit->m_uImpactSurface);
            PackHashID(xBitPacker, xPath.m_pxDetailedEntityHit->m_uExitSurface);
            PackHashID(xBitPacker, xPath.m_pxDetailedEntityHit->m_uImpactCollisionType);
            PackHashID(xBitPacker, xPath.m_pxDetailedEntityHit->m_uExitCollisionType);

            unsigned int uTempHash = xPath.m_pxDetailedEntityHit->m_iImpactAttachID;
            PackHashID(xBitPacker, uTempHash);
            uTempHash = xPath.m_pxDetailedEntityHit->m_iExitAttachID;
            PackHashID(xBitPacker, uTempHash);

            xPath.m_pxDetailedEntityHit->PackBoneIntersections(xBitPacker);


        }
    } else if (xPath.m_eType == Sniper2_BulletPathNode::HITENV || xPath.m_eType == Sniper2_BulletPathNode::RICOCHET) {

        PackHashID(xBitPacker, xPath.m_uEnvMaterialHash);
    }
}
// match: 0x0167C750
void Sniper2_Compression::UnpackBulletPath(Asura_BitUnpacker &xBitUnpacker, Sniper2_BulletPathNode &xPath)
{
    UnpackPositionVector(xBitUnpacker, xPath.m_xPos);
    unsigned int uTemp;
    UnpackUIntBits(xBitUnpacker, uTemp, 3);
    xPath.m_eType = uTemp;
    UnpackUIntBits(xBitUnpacker, uTemp, 7);
    xPath.m_uHitBoneID = uTemp;
    bool bTemp;
    UnpackBool(xBitUnpacker, bTemp);
    xPath.m_bBCFatalHit = bTemp ? 1 : 0;
    UnpackBool(xBitUnpacker, bTemp);
    xPath.m_bActorKill = bTemp ? 1 : 0;

    if (xPath.m_eType == Sniper2_BulletPathNode::HITENT || xPath.m_eType == Sniper2_BulletPathNode::EXITENT) {

        UnpackGuid(xBitUnpacker, xPath.m_uEntity);
        bool bHasDetailedHit;
        UnpackBool(xBitUnpacker, bHasDetailedHit);
        if (bHasDetailedHit) {

            xPath.m_pxDetailedEntityHit = new Sniper2_BulletPathNode_DetailedEntityHit;

            UnpackPositionVector(xBitUnpacker, xPath.m_pxDetailedEntityHit->m_xPredictedEntityPos);
            UnpackHashID(xBitUnpacker, xPath.m_pxDetailedEntityHit->m_uImpactSurface);
            UnpackHashID(xBitUnpacker, xPath.m_pxDetailedEntityHit->m_uExitSurface);
            UnpackHashID(xBitUnpacker, xPath.m_pxDetailedEntityHit->m_uImpactCollisionType);
            UnpackHashID(xBitUnpacker, xPath.m_pxDetailedEntityHit->m_uExitCollisionType);
            unsigned int uTempHash;

            UnpackHashID(xBitUnpacker, uTempHash);
            xPath.m_pxDetailedEntityHit->m_iImpactAttachID = uTempHash;
            UnpackHashID(xBitUnpacker, uTempHash);
            xPath.m_pxDetailedEntityHit->m_iExitAttachID = uTempHash;

            xPath.m_pxDetailedEntityHit->UnpackBoneIntersections(xBitUnpacker);


        }
    } else if (xPath.m_eType == Sniper2_BulletPathNode::HITENV || xPath.m_eType == Sniper2_BulletPathNode::RICOCHET) {

        UnpackHashID(xBitUnpacker, xPath.m_uEnvMaterialHash);
    }
}

// match: 0x0167CB10
void Sniper2_Compression::UnpackHashID(Asura_BitUnpacker &xBitUnpacker, unsigned int &uHashID)
{
    unsigned int u = 0;
    u = xBitUnpacker.Unpack(1);
    if (u == 0) {

        uHashID = 0;

        return;
    }
    uHashID = xBitUnpacker.Unpack(32);


}
// match: 0x0167CB90
void Sniper2_Compression::UnpackGuid(Asura_BitUnpacker &xBitUnpacker, unsigned int &uGuid)
{
    unsigned int u = 0;
    u = xBitUnpacker.Unpack(1);
    if (u == 0) {

        uGuid = ASURA_GUID_UNREGISTERED;

    } else {

        u = xBitUnpacker.Unpack(2);
        switch (u) {
        case 0:
            {

                uGuid = xBitUnpacker.Unpack(2);
                break;
            }
        case 1:
            {
                uGuid = xBitUnpacker.Unpack(12);
                break;
            }
        case 2:
            {
                uGuid = xBitUnpacker.Unpack(18);
                break;
            }
        case 3:
            {
                uGuid = xBitUnpacker.Unpack(24);
                break;
            }
        default:
            {
                ASURA_ASSERT(false, "UnpackGuid error");
                break;
            }
        }
    }

}
// match: 0x0167CD10
void Sniper2_Compression::UnpackFloat(Asura_BitUnpacker &xBitUnpacker, float &f)
{
    unsigned int u = xBitUnpacker.Unpack(2);
    unsigned int uCompressed;


    switch (u) {
    case 0:
        {

            uCompressed = xBitUnpacker.Unpack(11);
            DecompressFloat(uCompressed, f, 10, 1);
            break;
        }
    case 1:
        {
            uCompressed = xBitUnpacker.Unpack(13);
            DecompressFloat(uCompressed, f, 8, 1);
            break;
        }
    case 2:
        {
            uCompressed = xBitUnpacker.Unpack(16);
            DecompressFloat(uCompressed, f, 6, 1);
            break;
        }
    case 3:
        {
            uCompressed = xBitUnpacker.Unpack(21);
            DecompressFloat(uCompressed, f, 4, 1);
            break;
        }
    default:
        {
            ASURA_ASSERT(false, "UnpackFloat error");
            break;
        }
    }
}
// match: 0x0167CEC0
void Sniper2_Compression::UnpackDamageFloat(Asura_BitUnpacker &xBitUnpacker, float &f)
{

    unsigned int uCompressed = xBitUnpacker.Unpack(16);
    DecompressFloat(uCompressed, f, 5, 1);
}

// match: 0x0167CF30
void Sniper2_Compression::UnpackUInt(Asura_BitUnpacker &xBitUnpacker, unsigned int &u)
{
    u = xBitUnpacker.Unpack(16);
}
// match: 0x0167CF90
void Sniper2_Compression::UnpackInt(Asura_BitUnpacker &xBitUnpacker, int &i)
{
    unsigned int u = xBitUnpacker.Unpack(16);
    i = u;
    i = i - 1;
}
// match: 0x0167D000
void Sniper2_Compression::UnpackBool(Asura_BitUnpacker &xBitUnpacker, bool &b)
{
    unsigned int u = xBitUnpacker.Unpack(1);
    b = (u != 0);
}
// match: 0x0167D060
void Sniper2_Compression::UnpackAttachmentID(Asura_BitUnpacker &xBitUnpacker, int &i)
{
    unsigned int u = xBitUnpacker.Unpack(1);
    if (u == 0) {

        i = -1;
        return;

    } else {

        i = xBitUnpacker.Unpack(32);
    }
}
// match: 0x0167D0E0
void Sniper2_Compression::UnpackSkinElementFlags(Asura_BitUnpacker &xBitUnpacker, unsigned int &u)
{
    unsigned int uBitsRequired = GetSkinElementBits();
    u = xBitUnpacker.Unpack(uBitsRequired);
}

// match: 0x0167D140
void Sniper2_Compression::UnpackDamageHash(Asura_BitUnpacker &xBitUnpacker, unsigned int &uDamageHash)
{
    unsigned int u = xBitUnpacker.Unpack(s_uDamageIndexBits);
    uDamageHash = ConvertIndexToDamageHash(u);
}
// match: 0x0167D1B0
void Sniper2_Compression::UnpackWeaponIndex(Asura_BitUnpacker &xBitUnpacker, unsigned int &u)
{
    u = xBitUnpacker.Unpack(3);
}
// match: 0x0167D210
void Sniper2_Compression::UnpackVector(Asura_BitUnpacker &xBitUnpacker, Asura_Vector_3 &x)
{
    UnpackFloat(xBitUnpacker, x.x);
    UnpackFloat(xBitUnpacker, x.y);
    UnpackFloat(xBitUnpacker, x.z);
}
// match: 0x0167D2A0
void Sniper2_Compression::UnpackQuat(Asura_BitUnpacker &xBitUnpacker, Asura_Quat &xQuat)
{
    UnpackFloat(xBitUnpacker, xQuat.x);
    UnpackFloat(xBitUnpacker, xQuat.y);
    UnpackFloat(xBitUnpacker, xQuat.z);
    UnpackFloat(xBitUnpacker, xQuat.w);
    xQuat.Normalise();
}
// match: 0x0167D3F0
void Sniper2_Compression::UnpackUnitVector(Asura_BitUnpacker &xBitUnpacker, Asura_Vector_3 &x)
{


    unsigned int uCompressed = xBitUnpacker.Unpack(8);
    DecompressFloat(uCompressed, x.x, 6, 1);
    uCompressed = xBitUnpacker.Unpack(8);
    DecompressFloat(uCompressed, x.y, 6, 1);
    uCompressed = xBitUnpacker.Unpack(1);

    if (uCompressed != 0) {

        x.z = 1.0f;

    } else {

        x.z = -1.0f;

    }
    RestoreNormal(x);
}
// match: 0x0167D4E0
void Sniper2_Compression::UnpackParametricFloat(Asura_BitUnpacker &xBitUnpacker, float &f)
{

    unsigned int uCompressed = xBitUnpacker.Unpack(8);
    DecompressFloat(uCompressed, f, 6, 1);
}
// match: 0x0167D550
void Sniper2_Compression::UnpackParametricFloat2(Asura_BitUnpacker &xBitUnpacker, float &f)
{

    unsigned int uCompressed = xBitUnpacker.Unpack(8);
    DecompressFloat(uCompressed, f, 5, 1);
}
// match: 0x0167D5C0
void Sniper2_Compression::UnpackUIntBits(Asura_BitUnpacker &xBitUnpacker, unsigned int &u, unsigned int uBits)
{
    u = xBitUnpacker.Unpack(uBits);
}

// match: 0x0167D620
void Sniper2_Compression::UnpackPositionVector(Asura_BitUnpacker &xBitUnpacker, Asura_Vector_3 &x)
{

    const Asura_NetMsg_CompressedPositionSettings &xSettings = Asura_NetMsg_System::GetPositionCompression();

    unsigned int uCompressed = xBitUnpacker.Unpack(xSettings.m_uBitsX + xSettings.m_uBitsF + 1);
    DecompressFloat(uCompressed, x.x, xSettings.m_uBitsF, 1);
    uCompressed = xBitUnpacker.Unpack(xSettings.m_uBitsY + xSettings.m_uBitsF + 1);
    DecompressFloat(uCompressed, x.y, xSettings.m_uBitsF, 1);
    uCompressed = xBitUnpacker.Unpack(xSettings.m_uBitsZ + xSettings.m_uBitsF + 1);
    DecompressFloat(uCompressed, x.z, xSettings.m_uBitsF, 1);



}
// match: 0x0167D740
void Sniper2_Compression::UnpackAnimControllerPriority(Asura_BitUnpacker &xBitUnpacker, unsigned int &uPriority)
{
    unsigned int uIndex;

    UnpackUIntBits(xBitUnpacker, uIndex, 5);
    uPriority = auANIM_CONTROLLER_PRIORITY_MAP[uIndex];
}
// match: 0x0167D7E0
void Sniper2_Compression::UnpackAnimDuration(Asura_BitUnpacker &xBitUnpacker, float &fDuration)
{
    bool bHasOverride;
    UnpackBool(xBitUnpacker, bHasOverride);
    if (bHasOverride) {

        UnpackFloat(xBitUnpacker, fDuration);
    }
}



// match: 0x0167D890
void Sniper2_Compression::RestoreNormal(Asura_Vector_3 &xNormal)
{
    float fSquared = 1.0f - xNormal.x * xNormal.x - xNormal.y * xNormal.y;
    fSquared = Asura_Maths::Max<float>(0.0f, fSquared);
    xNormal.z = Asura_Maths::Sqrt(fSquared) * xNormal.z;
}
// match: 0x0167D9A0
bool Sniper2_Compression::IsInsideWorldBounds(const Asura_Vector_3 &xPosition)
{

    const Asura_NetMsg_CompressedPositionSettings &xSettings = Asura_NetMsg_System::GetPositionCompression();
    float fXExtent = static_cast<float>(1 << xSettings.m_uBitsX);
    float fYExtent = static_cast<float>(1 << xSettings.m_uBitsY);
    float fZExtent = static_cast<float>(1 << xSettings.m_uBitsZ);
    if (Asura_Maths::Abs(xPosition.GetX()) >= fXExtent) return false;
    if (Asura_Maths::Abs(xPosition.GetY()) >= fYExtent) return false;
    if (Asura_Maths::Abs(xPosition.GetZ()) >= fZExtent) return false;

    return true;
}
// match: 0x0167DAC0
void Sniper2_Compression::ClampLineToWorldBounds(const Asura_Vector_3 &xOrigin, Asura_Vector_3 &xEnd)
{

    const Asura_NetMsg_CompressedPositionSettings &xSettings = Asura_NetMsg_System::GetPositionCompression();

    float fXExtent = static_cast<float>(1 << xSettings.m_uBitsX) - 0.1f;
    float fYExtent = static_cast<float>(1 << xSettings.m_uBitsY) - 0.1f;
    float fZExtent = static_cast<float>(1 << xSettings.m_uBitsZ) - 0.1f;





    float fRatio = 1.0f;

    if (xEnd.x > fXExtent) {

        float fLen = xEnd.x - xOrigin.x;
        if (fLen == 0.0f) {

            ASURA_ASSERT(false, "Couldn't calculate a legal look at position, are we outside the world?");
            return;
        }
        float fDesiredLen = fXExtent - xOrigin.x;
        fRatio = fDesiredLen / fLen;


    } else if (-fXExtent > xEnd.x) {

        float fLen = xEnd.x - xOrigin.x;
        if (fLen == 0.0f) {

            ASURA_ASSERT(false, "Couldn't calculate a legal look at position, are we outside the world?");
            return;
        }
        float fDesiredLen = -fXExtent - xOrigin.x;
        fRatio = fDesiredLen / fLen;
    }

    if (xEnd.y > fYExtent) {

        float fLen = xEnd.y - xOrigin.y;
        if (fLen == 0.0f) {

            ASURA_ASSERT(false, "Couldn't calculate a legal look at position, are we outside the world?");
            return;
        }
        float fDesiredLen = fYExtent - xOrigin.y;
        fRatio = Asura_Maths::Min<float>(fRatio, fDesiredLen / fLen);


    } else if (-fYExtent > xEnd.y) {

        float fLen = xEnd.y - xOrigin.y;
        if (fLen == 0.0f) {

            ASURA_ASSERT(false, "Couldn't calculate a legal look at position, are we outside the world?");
            return;
        }
        float fDesiredLen = -fYExtent - xOrigin.y;
        fRatio = Asura_Maths::Min<float>(fRatio, fDesiredLen / fLen);
    }


    if (xEnd.z > fZExtent) {

        float fLen = xEnd.z - xOrigin.z;
        if (fLen == 0.0f) {

            ASURA_ASSERT(false, "Couldn't calculate a legal look at position, are we outside the world?");
            return;
        }
        float fDesiredLen = fZExtent - xOrigin.z;
        fRatio = Asura_Maths::Min<float>(fRatio, fDesiredLen / fLen);


    } else if (-fZExtent > xEnd.z) {

        float fLen = xEnd.z - xOrigin.z;
        if (fLen == 0.0f) {

            ASURA_ASSERT(false, "Couldn't calculate a legal look at position, are we outside the world?");
            return;
        }
        float fDesiredLen = -fZExtent - xOrigin.z;
        fRatio = Asura_Maths::Min<float>(fRatio, fDesiredLen / fLen);
    }

    if (fRatio == 1.0f) return;

    xEnd = xOrigin + (xEnd - xOrigin) * fRatio;
}
