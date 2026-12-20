#pragma once

class Asura_Blueprint;

// guess: Sniper2_Blueprint_Helpers: out-of-line functions in Sniper2_Blueprint.cpp (5)
// pdbx: 0x11945, 1 bytes
class Sniper2_Blueprint_Helpers {
public:
    static float GetParameterAsFloat(const Asura_Blueprint *pxBP, const unsigned int uParamHash, const float fDefaultValue);
    static unsigned int GetParameterAsHash(const Asura_Blueprint *pxBP, const unsigned int uParamHash, const unsigned int uDefaultValue);
    static int GetParameterAsInt(const Asura_Blueprint *pxBP, const unsigned int uParamHash, const int iDefaultValue);
    static unsigned int GetParameterAsUInt(const Asura_Blueprint *pxBP, const unsigned int uParamHash, const unsigned int uDefaultValue);
    static bool GetParameterAsBool(const Asura_Blueprint *pxBP, const unsigned int uParamHash, const bool bDefaultValue);
};
