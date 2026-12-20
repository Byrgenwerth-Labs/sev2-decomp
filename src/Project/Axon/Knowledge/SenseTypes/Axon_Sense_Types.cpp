#include "Knowledge/SenseTypes/Axon_Sense_Types.h"

// data: 0x01A3B4C0
const char *s_szAXON_SENSE_TYPE_DESCRIPTION = "Axon Sense Type";




















// match: 0x01890E00
void Axon_Sense_Type_EnumerateStringValuePairs(Asura_Enum_Wrapper::ValueEnumerator &xEnumerator)
{
    xEnumerator.Enumerate(AXON_SENSE_TYPE_INVALID, Axon_Sense_Type_GetValueString(AXON_SENSE_TYPE_INVALID));
    xEnumerator.Enumerate(AXON_SENSE_TYPE_VISION, Axon_Sense_Type_GetValueString(AXON_SENSE_TYPE_VISION));
    xEnumerator.Enumerate(AXON_SENSE_TYPE_HEARING, Axon_Sense_Type_GetValueString(AXON_SENSE_TYPE_HEARING));
    xEnumerator.Enumerate(AXON_SENSE_TYPE_TOUCH, Axon_Sense_Type_GetValueString(AXON_SENSE_TYPE_TOUCH));
}

// match: 0x01890F80
const char *Axon_Sense_Type_GetValueString(Axon_Sense_Type eSenseType)
{
    switch (eSenseType)
    {
    case AXON_SENSE_TYPE_INVALID: return "Invalid";
    case AXON_SENSE_TYPE_VISION: return "Vision";
    case AXON_SENSE_TYPE_HEARING: return "Hearing";
    case AXON_SENSE_TYPE_TOUCH: return "Touch";
    default: return "unhandled value";
    }
}
