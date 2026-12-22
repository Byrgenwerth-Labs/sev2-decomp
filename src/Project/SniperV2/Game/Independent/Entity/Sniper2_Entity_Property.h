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

// guess: the PDB names the value; that this header defines it is inferred from its name
const unsigned int SNIPER2_ENT_PROP_AI_CURRENT_SNIPERPOINT = 0x9C9A3590;
// guess: placement: Sniper2_ServerEntity_PhysicalObject.obj reads sniper2_entity_property.h
const unsigned int SNIPER2_ENT_PROP_ALLEGIANCE = 0xEAC16301;
const unsigned int SNIPER2_ENT_PROP_IS_PLAYER = 0x811D042A;
const unsigned int SNIPER2_ENT_PROP_AI_ALERT_STATE = 0x2423AA43;
const unsigned int SNIPER2_ENT_PROP_AI_FORCED_TARGET = 0xDE3B92CC;
