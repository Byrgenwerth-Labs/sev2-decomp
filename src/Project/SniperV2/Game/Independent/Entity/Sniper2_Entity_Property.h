#pragma once

class Asura_Ent_Prop_Enumerator;

// guess: Sniper2_Property_Interface: out-of-line functions in Sniper2_Entity_Property.cpp (1)
// pdbx: 0x1640C, 1 bytes
class Sniper2_Property_Interface {
public:
    static void EnumerateProperties(const unsigned int uGuid, Asura_Ent_Prop_Enumerator &xEnumerator);
};

class Asura_Any_Type;

bool Sniper2_GetEntityProperty(const unsigned int uEntityGuid, const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData);
