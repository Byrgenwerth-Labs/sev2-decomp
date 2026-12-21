#pragma once
#include "Shadows/Asura_Shadow_System.h"
class Asura_SphericalHarmonics_Order2_RGB;
class Asura_Vector_3;

// pdbx: 0x79B7, 64 bytes
class Asura_Lighting_Solution {
public:
    Asura_Lighting_Solution();
    ~Asura_Lighting_Solution();
    void Reset();
    // match: 0x0116EFD0
    bool IsStaticValid() const { return m_bStaticValid; }
    void SetPosition(const Asura_Vector_3 &xPosition);
    void RecalculateLighting(bool bIncludeStaticLight, bool bIncludeDynamicLight);
    void RecalculateLighting(Asura_SphericalHarmonics_Order2_RGB &xResult, bool bIncludeStaticLight, bool bIncludeDynamicLight);
private:
    /* 0x0000 */ Asura_SphericalHarmonics_Order2_RGB m_xStoredStaticIrradiance;
    /* 0x0030 */ Asura_Vector_3 m_xLightingPosition;
    /* 0x003C:0 */ unsigned int m_bStaticValid : 1;
    /* 0x003C:1 */ unsigned int m_bInSunlight : 1;
    /* 0x003C:2 */ unsigned int m_bInSunlightValid : 1;
};
