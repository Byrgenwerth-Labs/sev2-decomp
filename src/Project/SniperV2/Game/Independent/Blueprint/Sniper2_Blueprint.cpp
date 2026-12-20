#include "Blueprint/Sniper2_Blueprint.h"
#include "Blueprint/Asura_Blueprint.h"




















// match: 0x014E14C0
float Sniper2_Blueprint_Helpers::GetParameterAsFloat(const Asura_Blueprint *pxBP, const unsigned int uParamHash, const float fDefaultValue)
{
    if (pxBP != NULL) {

        return pxBP->GetParameterAsFloat(uParamHash, fDefaultValue);
    }
    return fDefaultValue;
}
// match: 0x014E1530
unsigned int Sniper2_Blueprint_Helpers::GetParameterAsHash(const Asura_Blueprint *pxBP, const unsigned int uParamHash, const unsigned int uDefaultValue)
{
    if (pxBP != NULL) {

        return pxBP->GetParameterAsHash(uParamHash, uDefaultValue);
    }
    return uDefaultValue;
}
// match: 0x014E1590
int Sniper2_Blueprint_Helpers::GetParameterAsInt(const Asura_Blueprint *pxBP, const unsigned int uParamHash, const int iDefaultValue)
{
    if (pxBP != NULL) {

        return pxBP->GetParameterAsInt(uParamHash, iDefaultValue);
    }
    return iDefaultValue;
}
// match: 0x014E15F0
unsigned int Sniper2_Blueprint_Helpers::GetParameterAsUInt(const Asura_Blueprint *pxBP, const unsigned int uParamHash, const unsigned int uDefaultValue)
{
    if (pxBP != NULL) {

        return pxBP->GetParameterAsUInt(uParamHash, uDefaultValue);
    }
    return uDefaultValue;
}
// match: 0x014E1650
bool Sniper2_Blueprint_Helpers::GetParameterAsBool(const Asura_Blueprint *pxBP, const unsigned int uParamHash, const bool bDefaultValue)
{
    if (pxBP != NULL) {

        return pxBP->GetParameterAsBool(uParamHash, bDefaultValue);
    }
    return bDefaultValue;
}
