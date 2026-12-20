#pragma once

// guess: C4100 is off in every unit. Under -W4 -WX, with no -wd option on any command line, functions of many
// modules keep named parameters their bodies never read: empty bodies whose braces sit on adjacent lines
// (Asura_Message_TimelineTrigger_SetTriggerTime::Initialise, Asura_LAN_Chat_System::API_AddPlayer,
// Asura_NetTransport_System::Project_FillOutExtraConnectData) and the header inline
// Asura_StaticMessage_Base::GetDataSize. The PCH build read Asura\PC-CLI\Core\Compiler.h and
// Asura\PC\Core\Compiler.h, a likely original home of this line.
#pragma warning(disable : 4100)

// guess: C4127 is off in every unit too: assertions on literal conditions (ASURA_ASSERT(false, ...) in
// Asura_Chunk_AnimationTable.cpp) compile under -W4 -WX with no -wd option on any command line.
#pragma warning(disable : 4127)

// guess: C4201 (nameless struct or union) and C4324 (padding for an alignment specifier) are off in every unit:
// the PDB's maths and move classes overlay named components on arrays and __m128 members (Asura_AVector3,
// Asura_Bounding_Box, Asura_MoveData), which compile under -W4 -WX with no -wd option.
// C4512 (assignment operator could not be generated) too: classes with reference or const members
// (Asura_Affector_Global) compile under -W4 -WX.
// guess: C4355 too. Asura_PC_SteamworksLobby passes this to its CCallback member's constructor
// in the initializer list, before the first body statement, under -W4 -WX.
#pragma warning(disable : 4201 4324 4355 4512)

// guess: CRT deprecation warnings are suppressed in the PCH; units such as Asura_Platform_Time_System.cpp
// call gmtime under -W4 -WX with no -D_CRT_SECURE_NO_WARNINGS on the command line.
#define _CRT_SECURE_NO_WARNINGS

// guess: Asura_String.cpp uses the POSIX comparison names under -W4 -WX.
#define _CRT_NONSTDC_NO_WARNINGS
