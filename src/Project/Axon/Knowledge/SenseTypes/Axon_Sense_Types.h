#pragma once

#include "Core/Asura_Enum_Wrapper.h"

enum Axon_Sense_Type {
    AXON_SENSE_TYPE_INVALID = -1,
    AXON_SENSE_TYPE_VISION = 0,
    AXON_SENSE_TYPE_HEARING = 1,
    AXON_SENSE_TYPE_TOUCH = 2,
    AXON_SENSE_TYPE_FIRST_PROJECT_SPECIFIC = 1000
};

extern const char *s_szAXON_SENSE_TYPE_DESCRIPTION;

void Axon_Sense_Type_EnumerateStringValuePairs(Asura_Enum_Wrapper::ValueEnumerator &xEnumerator);
const char *Axon_Sense_Type_GetValueString(Axon_Sense_Type eSenseType);
// guess: the PDB names the value; that this header defines it is inferred from its name
const unsigned int uAXON_SENSE_TYPE_ENUM_HASH = 0x3A133CB4;
