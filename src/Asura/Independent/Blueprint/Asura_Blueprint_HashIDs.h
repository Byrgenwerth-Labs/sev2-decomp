#pragma once

// guess: the PDB records these constants without a header; this one is inferred from its name
const unsigned int uASURA_BLUEPRINT_TYPE_PICKUPS = 0xDD8C4577u;
const unsigned int uASURA_BLUEPRINT_PICKUPTYPE_SKIN = 0x0035E57Du;
const unsigned int uASURA_BLUEPRINT_PICKUPTYPE_CONTAINER = 0xE7814C81u;
const unsigned int uASURA_BLUEPRINT_PICKUPTYPE_ANIMATION = 0x42AB1B84u;
const unsigned int uASURA_BLUEPRINT_PICKUPTYPE_REMOVAL_TIME_WHEN_DROPPED = 0xFCC5F4EDu;
const unsigned int uASURA_BLUEPRINT_PICKUPTYPE_RESPAWN_TIME = 0x98A44BF5u;
const unsigned int uASURA_BLUEPRINT_PICKUPTYPE_QUANTITY = 0xB368648Bu;
const unsigned int uASURA_BLUEPRINT_PICKUPTYPE_MAX_TO_SPAWN = 0x9F05FBFCu;

// guess: the PDB names these constants without a header; Asura_Shake_System.obj, which uses them, reads this one
const unsigned int uASURA_BLUEPRINT_TYPE_SHAKES = 0xCA24922D;

const unsigned int uASURA_BP_PARAM_DISTANCE_MAX = 0xC50717EB;
const unsigned int uASURA_BP_PARAM_DISTANCE_FALLOFF = 0xC7D1371B;
const unsigned int uASURA_BP_PARAM_AMPLITUDE_CAMERA = 0x9573C8FA;
const unsigned int uASURA_BP_PARAM_AMPLITUDE_MOTOR1 = 0x40B1FD2E;
const unsigned int uASURA_BP_PARAM_AMPLITUDE_MOTOR2 = 0xD596AFEF;
const unsigned int uASURA_BP_PARAM_DURATION_CAMERA = 0xF6FF363D;
const unsigned int uASURA_BP_PARAM_DURATION_MOTOR1 = 0x25CFAB89;
const unsigned int uASURA_BP_PARAM_DURATION_MOTOR2 = 0x1A191CA8;
const unsigned int uASURA_BP_PARAM_FREQUENCY_CAMERA = 0x4575B1D3;
const unsigned int uASURA_BP_PARAM_FLAG_ONLYPLAYFORSOURCEPLAYER = 0x9B06C0A3;
const unsigned int uASURA_BP_PARAM_FLAG_SOURCEIGNORESDISTANCE = 0xBBCEC559;
const unsigned int uASURA_BP_PARAM_FLAG_LOOPING = 0xD7F1823C;
const unsigned int uASURA_BP_PARAM_FLAG_NORANDOM_Y = 0x1921E18E;
const unsigned int uASURA_BP_PARAM_FLAG_NORANDOM_Z = 0x4E081CCF;
const unsigned int uASURA_BP_PARAM_FLAG_USESCALEDTIME = 0x37134BEC;
