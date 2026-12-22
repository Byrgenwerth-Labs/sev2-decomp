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
// guess: the PDB names these values (Axon_Project_Brain::GetProperty and SetProperty read them); this header is inferred
const unsigned int SNIPER2_ENT_PROP_AI_CURRENT_THREAT = 0xAD3C592B;
const unsigned int SNIPER2_ENT_PROP_AI_CURRENT_TACTICAL_NODE = 0xD8E16D2D;
const unsigned int uAXON_PROP_CTK_POSITION = 0x4E9D5816;
const unsigned int uAXON_PROP_CTK_SENSE_TYPE = 0x1E4CF8D8;
const unsigned int SNIPER2_ENT_PROP_AI_CTK_SOUND_TYPE = 0xD1C0A53A;
const unsigned int SNIPER2_ENT_PROP_AI_CTK_VISION_TYPE = 0x99ADE261;
const unsigned int SNIPER2_ENT_PROP_AI_CTK_TOUCH_TYPE = 0x86F8ED0A;
const unsigned int SNIPER2_ENT_PROP_AI_KNOWLEDGE_STATE = 0x44B2F565;
const unsigned int SNIPER2_ENT_PROP_AI_CTK_ID = 0xBA73B1EB;
const unsigned int SNIPER2_ENT_PROP_AI_KNOWLEDGE_HEARD_RICOCHET = 0x6AD66ECC;
const unsigned int SNIPER2_ENT_PROP_AI_KNOWLEDGE_RICOCHET_AGE = 0xE13C00A3;
const unsigned int SNIPER2_ENT_PROP_AI_KNOWLEDGE_RICOCHET_POSITION = 0x75AF3805;
const unsigned int SNIPER2_ENT_PROP_AI_CTKPOS_IN_ANCHOR = 0x79C4D9D5;
const unsigned int SNIPER2_ENT_PROP_AI_LAST_INTERESTING_SOUND_POS = 0xB5EC943F;
const unsigned int SNIPER2_ENT_PROP_AI_HAS_GRENADE = 0x8D377AFE;
const unsigned int SNIPER2_ENT_PROP_AI_GRENADE_IMPACT_POS = 0x56A54F77;
const unsigned int SNIPER2_ENT_PROP_AI_REACTING_TO_GRENADE = 0x63578C9B;
const unsigned int SNIPER2_ENT_PROP_AI_CURRENT_ROLE = 0x175A5BC7;
const unsigned int SNIPER2_ENT_PROP_AI_CURRENT_SQUAD_TARGET = 0x29E3E387;
const unsigned int SNIPER2_ENT_PROP_AI_CURRENT_SQUAD_TARGET_POS = 0x06D5A99C;
const unsigned int SNIPER2_ENT_PROP_AI_DESIRED_ROLE = 0xDDAC0746;
const unsigned int SNIPER2_ENT_PROP_AI_DESIRED_SQUAD_TARGET = 0x534DA006;
const unsigned int SNIPER2_ENT_PROP_AI_DESIRED_SQUAD_TARGET_POS = 0xB3FF0E9B;
const unsigned int SNIPER2_ENT_PROP_AI_GET_RESCUE_POSITION = 0x181C9CC1;
const unsigned int SNIPER2_ENT_PROP_AI_GET_RESCUE_APPROACH_POSITION = 0xD5F35748;
const unsigned int SNIPER2_ENT_PROP_AI_USE_RESCUE_BEHAVIOUR = 0xD31CDA14;
const unsigned int SNIPER2_ENT_PROP_AI_RESUSCITATE_ON_THE_SPOT = 0xE3841848;
const unsigned int SNIPER2_ENT_PROP_AI_TURRET_TO_MOUNT_POS = 0x2E021CAE;
const unsigned int SNIPER2_ENT_PROP_AI_TURRET_TO_MOUNT_APPROACH_POS = 0x96568023;
const unsigned int SNIPER2_ENT_PROP_AI_SHOULD_DISMOUNT_TURRET = 0xA5729363;
const unsigned int SNIPER2_ENT_PROP_AI_USE_TURRET_BEHAVIOUR = 0x8A12F531;
const unsigned int SNIPER2_ENT_PROP_AI_FORCED_TO_MOUNT_TURRET = 0x5071203F;
const unsigned int SNIPER2_ENT_PROP_AI_TURRET_TO_USE = 0xE6AD1907;
const unsigned int SNIPER2_ENT_PROP_AI_TURRET_IDLE_AIM_POS = 0x90294B33;
const unsigned int SNIPER2_ENT_PROP_AI_DESIRED_COVERPOINT = 0x36A3E709;
const unsigned int SNIPER2_ENT_PROP_AI_CURRENT_COVERPOINT = 0x294716CA;
const unsigned int SNIPER2_ENT_PROP_AI_RETURN_TO_COVER_ANIM = 0xBA36FA59;
const unsigned int SNIPER2_ENT_PROP_AI_DESIRED_SNIPERPOINT = 0x3AD76D31;
const unsigned int SNIPER2_ENT_PROP_AI_IS_AT_SNIPERPOINT = 0xA0B7B63F;
const unsigned int SNIPER2_ENT_PROP_AI_IS_INITIALLY_ALERTED = 0x3F5C3A03;
const unsigned int SNIPER2_ENT_PROP_AI_NUM_RECENT_SHOTS_HEARD = 0x62914930;
const unsigned int SNIPER2_ENT_PROP_AI_CONTENT_WITH_ROLE = 0x482D5A9E;
const unsigned int SNIPER2_ENT_PROP_AI_IS_INDOORS = 0x74C39176;
const unsigned int SNIPER2_ENT_PROP_AI_CHANCE_TO_EXIT_INITIALALERT = 0x89E571D5;
const unsigned int SNIPER2_ENT_PROP_AI_MAX_NUM_INITIALALERT_SHOTS = 0x707E09F1;
const unsigned int SNIPER2_ENT_PROP_AI_INITIALALERT_EXIT_DISTANCE = 0x300AE79A;
const unsigned int SNIPER2_ENT_PROP_AI_WEAPON_TYPE = 0x30F4E5D2;
const unsigned int SNIPER2_ENT_PROP_SQUAD_SEARCHED_NODE = 0x8C737B49;
const unsigned int SNIPER2_ENT_PROP_AI_ACTIVELY_AVOIDING = 0x85359C8E;
const unsigned int SNIPER2_ENT_PROP_AI_IS_PLAYING_FLINCH = 0x1C3F9D8B;
const unsigned int SNIPER2_ENT_PROP_AI_PATH_LENGTH_REMAINING = 0x655D70CC;
