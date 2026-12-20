#pragma once

class Asura_BitPacker;
class Asura_BitUnpacker;
struct Asura_NetMsg_CompressedPositionSettings;
class Asura_Quat;
class Asura_Vector_3;
class Sniper2_BulletPathNode;

extern const Asura_NetMsg_CompressedPositionSettings Sniper2_NetMsg_CompressedPositionSettings_Normal;

// pdbx: 0x23775, 1 bytes
class Sniper2_Compression {
public:
    static void Initialise();
    static void Shutdown();
    static void SetDefaultPositionCompression();
    static bool CompressFloat(const float fIn, unsigned int &uOut, unsigned int uBitsX, unsigned int uBitsF, unsigned int uBitsS);
    static void DecompressFloat(const unsigned int uIn, float &fOut, unsigned int uBitsF, unsigned int uBitsS);
    static void RestoreNormal(Asura_Vector_3 &xNormal);
    static void PackHashID(Asura_BitPacker &xBitPacker, unsigned int uHashID);
    static void PackGuid(Asura_BitPacker &xBitPacker, unsigned int uGuid);
    static void PackFloat(Asura_BitPacker &xBitPacker, float f);
    static void PackDamageFloat(Asura_BitPacker &xBitPacker, float f);
    static void PackUInt(Asura_BitPacker &xBitPacker, unsigned int u);
    static void PackBool(Asura_BitPacker &xBitPacker, bool b);
    static void PackVector(Asura_BitPacker &xBitPacker, const Asura_Vector_3 &x);
    static void PackUnitVector(Asura_BitPacker &xBitPacker, const Asura_Vector_3 &x);
    static void PackInt(Asura_BitPacker &xBitPacker, int u);
    static void PackAttachmentID(Asura_BitPacker &xBitPacker, int u);
    static void PackSkinElementFlags(Asura_BitPacker &xBitPacker, unsigned int u);
    static void PackDamageHash(Asura_BitPacker &xBitPacker, unsigned int uDamageHash);
    static void PackParametricFloat(Asura_BitPacker &xBitPacker, float f);
    static void PackParametricFloat2(Asura_BitPacker &xBitPacker, float f);
    static void PackUIntBits(Asura_BitPacker &xBitPacker, unsigned int u, unsigned int uBits);
    static void PackPositionVector(Asura_BitPacker &xBitPacker, const Asura_Vector_3 &x);
    static void PackWeaponIndex(Asura_BitPacker &xBitPacker, unsigned int u);
    static void PackQuat(Asura_BitPacker &xBitPacker, const Asura_Quat &xQuat);
    static void PackBulletPath(Asura_BitPacker &xBitPacker, const Sniper2_BulletPathNode &xPath);
    static void PackAnimControllerPriority(Asura_BitPacker &xBitPacker, unsigned int uPriority);
    static void PackAnimDuration(Asura_BitPacker &xBitPacker, float fDuration);
    static void UnpackHashID(Asura_BitUnpacker &xBitUnpacker, unsigned int &uHashID);
    static void UnpackGuid(Asura_BitUnpacker &xBitUnpacker, unsigned int &uGuid);
    static void UnpackFloat(Asura_BitUnpacker &xBitUnpacker, float &f);
    static void UnpackDamageFloat(Asura_BitUnpacker &xBitUnpacker, float &f);
    static void UnpackUInt(Asura_BitUnpacker &xBitUnpacker, unsigned int &u);
    static void UnpackBool(Asura_BitUnpacker &xBitUnpacker, bool &b);
    static void UnpackVector(Asura_BitUnpacker &xBitUnpacker, Asura_Vector_3 &x);
    static void UnpackUnitVector(Asura_BitUnpacker &xBitUnpacker, Asura_Vector_3 &x);
    static void UnpackInt(Asura_BitUnpacker &xBitUnpacker, int &i);
    static void UnpackAttachmentID(Asura_BitUnpacker &xBitUnpacker, int &i);
    static void UnpackSkinElementFlags(Asura_BitUnpacker &xBitUnpacker, unsigned int &u);
    static void UnpackDamageHash(Asura_BitUnpacker &xBitUnpacker, unsigned int &uDamageHash);
    static void UnpackParametricFloat(Asura_BitUnpacker &xBitUnpacker, float &f);
    static void UnpackParametricFloat2(Asura_BitUnpacker &xBitUnpacker, float &f);
    static void UnpackUIntBits(Asura_BitUnpacker &xBitUnpacker, unsigned int &u, unsigned int uBits);
    static void UnpackPositionVector(Asura_BitUnpacker &xBitUnpacker, Asura_Vector_3 &x);
    static void UnpackWeaponIndex(Asura_BitUnpacker &xBitUnpacker, unsigned int &u);
    static void UnpackQuat(Asura_BitUnpacker &xBitUnpacker, Asura_Quat &xQuat);
    static void UnpackBulletPath(Asura_BitUnpacker &xBitUnpacker, Sniper2_BulletPathNode &xPath);
    static void UnpackAnimControllerPriority(Asura_BitUnpacker &xBitUnpacker, unsigned int &uPriority);
    static void UnpackAnimDuration(Asura_BitUnpacker &xBitUnpacker, float &fDuration);
    static unsigned int GetSkinElementBits();
    static bool IsInsideWorldBounds(const Asura_Vector_3 &xPosition);
    static void ClampLineToWorldBounds(const Asura_Vector_3 &xOrigin, Asura_Vector_3 &xEnd);
    static int GetMaxScore();
    static float GetMaxDamage();
    static float GetMaxFloat();
    static unsigned int ConvertDamageHashToIndex(unsigned int uDamageTypeHash);
    static unsigned int ConvertIndexToDamageHash(unsigned int uDamageIndex);
private:
    static unsigned int s_uNumDamageTypes;
    static unsigned int *s_puHashIDs;
    static unsigned int s_uDamageIndexBits;
    static unsigned int s_uSkinElementBits;
};








































// match: 0x0167C000
inline unsigned int Sniper2_Compression::GetSkinElementBits() { return s_uSkinElementBits; }





// match: 0x01527B60
inline float Sniper2_Compression::GetMaxDamage() { return 1023.0f; }
// match: 0x0167BBB0
inline float Sniper2_Compression::GetMaxFloat() { return 65535.0f; }
