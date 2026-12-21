#include "Actor/Sniper2_Actor_HUDPromptHandler.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Profile/Sniper2_PlayerProfile_Game.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_ClientEntity_Pickup.h"
#include "Network/Asura_Message.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Core/Asura_Maths.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_Assert.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Asura_Timers.h"
#include "Rendering/Asura_Render.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "Core/Sniper2_Game.h"
#pragma warning(disable:4702)

// data: 0x01A07510
static const unsigned int auSNIPER2_BLUEPRINT_NAME_PROMPTS[64] = {
    0xACE432A5, 0x24AF86CA, 0x8F3063F9, 0x11D7B5A9, 0x039E4849, 0x4C4D2029, 0xAAFD5DBF, 0x1FC2B30A,
    0x2D16FD5F, 0xD783777C, 0x96E95D82, 0xD4A3CC2A, 0x66A58A3C, 0xCD98D852, 0xA20B2811, 0x13645DD0,
    0x48AD8A2E, 0xD826AF04, 0x0BA35D92, 0x4B05B6EC, 0xBD456B99, 0x5E62EC1A, 0x7C971BEB, 0x7A869234,
    0xFD05149D, 0xBA30BB2E, 0x17F9EAC0, 0x266D4BD4, 0x86C5BC27, 0xF2F23464, 0x2A225C53, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0xDBA3B156, 0xF61DD282, 0x3104A329, 0x3EF4CD24, 0x572ADCA9, 0x2E60FD6A, 0x8230C13D, 0xAF0DA928,
    0xBDEC685D, 0x5708C3F9, 0xAA5B200A, 0x5094C2A0, 0x3A4AA014, 0x3A4AA014, 0x3A4AA014, 0x3A4AA014,
    0x3A4AA014, 0xE216845A,
};
// data: 0x01A07614
static const unsigned int auSNIPER2_CODE_CONTROLED_PROMPT_STRINGS[9] = {
    0x26700571, 0xED1B826C, 0x359BEA9D, 0x1903E642, 0x42CCA81A, 0x6C863EA7, 0, 0, 0,
};
// data: 0x01A3949C
static SNIPER2_HUD_PROMPT_ID g_uPreviousItemPromptID = HP_ID_NUM_PROMPT_IDS;
// data: 0x01E67DC8
Sniper2_Actor_HUDPromptHandler *Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler;
// data: 0x01E67DCC
bool Sniper2_Actor_HUDPromptHandler::s_bDisplayPriorityPrompt;

























// match: 0x01708870
// Sniper2_Actor_HUDPromptHandler::Sniper2_Actor_HUDPromptHandler
Sniper2_Actor_HUDPromptHandler::Sniper2_Actor_HUDPromptHandler()
    : m_uActionPromptCount(0u), m_uInfoPromptCount(0u), m_uMaxActionPromptCount(0u)
{
    m_fAmmoPromptDisplayTime = 0.0f;
    m_fSkipCutsceneDisplayTime = 0.0f;
    m_fTutorialPromptDisplayTime = 0.0f;
    m_pxHeadOfActionPromptList = NULL;
    m_pxTailOfActionPromptList = NULL;
    m_pxHeadOfInfoPromptList = NULL;
    m_pxTailOfInfoPromptList = NULL;
    m_pxCurrentTutorialPrompt = NULL;
    m_pxCurrentPriorityTutorialPrompt = NULL;
} // pdbx: the closing brace's line entry is line 75
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::~Sniper2_Actor_HUDPromptHandler is line 78, but line 83 is the first free one
// match: 0x01708960
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
Sniper2_Actor_HUDPromptHandler::~Sniper2_Actor_HUDPromptHandler()
{
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxNextPrompt;
    pxCurrentPrompt = m_pxHeadOfActionPromptList;
    pxNextPrompt = NULL;
    while (pxCurrentPrompt != NULL) {
        pxNextPrompt = pxCurrentPrompt->m_pxNextPrompt;
        operator delete(pxCurrentPrompt);
        pxCurrentPrompt = pxNextPrompt;
    }
    m_pxHeadOfActionPromptList = NULL;
    m_pxTailOfActionPromptList = NULL;
    pxCurrentPrompt = m_pxHeadOfInfoPromptList;
    pxNextPrompt = NULL;
    while (pxCurrentPrompt != NULL) {
        pxNextPrompt = pxCurrentPrompt->m_pxNextPrompt;
        operator delete(pxCurrentPrompt);
        pxCurrentPrompt = pxNextPrompt;
    }
    m_pxHeadOfInfoPromptList = NULL;
    m_pxTailOfInfoPromptList = NULL;

    if (m_pxCurrentTutorialPrompt != NULL) {

        operator delete(m_pxCurrentTutorialPrompt);
        m_pxCurrentTutorialPrompt = NULL;
    }

    if (m_pxCurrentPriorityTutorialPrompt != NULL) {

        operator delete(m_pxCurrentPriorityTutorialPrompt);
        m_pxCurrentPriorityTutorialPrompt = NULL;
    }
}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::Create is line 124, but line 121 is the first free one
// match: 0x01708AF0
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
Sniper2_Actor_HUDPromptHandler &Sniper2_Actor_HUDPromptHandler::Create()
{
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler == NULL) {
        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler = new Sniper2_Actor_HUDPromptHandler;
        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->InitialseFromBlueprint();


        Sniper2_Actor_HUDPromptHandler::Reset();
    }

    return *Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler;
}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddVars is line 139, but line 136 is the first free one
// match: 0x01708BC0
// Sniper2_Actor_HUDPromptHandler::AddVars
void Sniper2_Actor_HUDPromptHandler::AddVars()
{
    Asura_CommandConsole::AddVar(L"Sniper2.HUDPrompt.DisplayPriorityTutorialPrompt", &Sniper2_Actor_HUDPromptHandler::s_bDisplayPriorityPrompt);
} // pdbx: the closing brace's line entry is line 141
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddCmds is line 144, but line 143 is the first free one
// match: 0x01708C20
// Sniper2_Actor_HUDPromptHandler::AddCmds
void Sniper2_Actor_HUDPromptHandler::AddCmds()
{
    Asura_CommandConsole::AddCmd(L"Sniper2.HUDPrompt.RenderActionPrompt", Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderActionPrompt);
    Asura_CommandConsole::AddCmd(L"Sniper2.HUDPrompt.RenderInfoPrompt", Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderInfoPrompt);
    Asura_CommandConsole::AddCmd(L"Sniper2.HUDPrompt.RenderTutorialPrompt", Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderTutorialPrompt);
    Asura_CommandConsole::AddCmd(L"Sniper2.HUDPrompt.RenderPriorityTutorialPrompt", Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderPriorityTutorialPrompt);
} // pdbx: the closing brace's line entry is line 149
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::GetWeaponNameFromWeaponPrompt is line 152, but line 153 is the first free one
// match: 0x01708CC0
// Sniper2_Actor_HUDPromptHandler::GetWeaponNameFromWeaponPrompt
const wchar_t *Sniper2_Actor_HUDPromptHandler::GetWeaponNameFromWeaponPrompt(const Sniper2_Actor_HUDPromptHandler::HUD_Weapon_Prompt &xWeaponPrompt)
{
    return Sniper2_Actor_HUDPromptHandler::GetStringFromBlueprint(0x9372777F, xWeaponPrompt.m_uWeaponsHash);
} // pdbx: the closing brace's line entry is line 154
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::GetItemNameFromItemPrompt is line 157, but line 160 is the first free one
// match: 0x01708D20
// Sniper2_Actor_HUDPromptHandler::GetItemNameFromItemPrompt
const wchar_t *Sniper2_Actor_HUDPromptHandler::GetItemNameFromItemPrompt(const Sniper2_Actor_HUDPromptHandler::HUD_Ammo_Prompt &xAmmoPrompt)
{
    return Sniper2_Actor_HUDPromptHandler::GetStringFromBlueprint(0x2D6282F8, xAmmoPrompt.m_uWeaponsHash);
} // pdbx: the closing brace's line entry is line 159
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::GetStringFromBlueprint is line 162, but line 167 is the first free one
// match: 0x01708D80
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
const wchar_t *Sniper2_Actor_HUDPromptHandler::GetStringFromBlueprint(unsigned int uBlueprintType, unsigned int uBlueprintId)
{
    const Asura_Blueprint *pxBlueprint;
    const wchar_t *szName;
    unsigned int uVisibleName;
    unsigned int uStringTable;
    szName = NULL;
    pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uBlueprintType, uBlueprintId);
    if (pxBlueprint != NULL) {
        Asura_String xStringTable = pxBlueprint->GetParameterAsString(0xA7193E5D, NULL);
        uStringTable = xStringTable.GetHash();
        uVisibleName = pxBlueprint->GetParameterAsHash(0x7D3E1FD, 0u);
        if (Asura_HashedLocalisedText::IsValidString(uStringTable, uVisibleName)) {
            szName = Asura_HashedLocalisedText::GetString(uStringTable, uVisibleName);
        }
        if (szName != NULL) {
            return szName;
        } else {
            ASURA_ASSERT(0, "Failed to located string from weapon prompt");
        }
    } else {
        ASURA_ASSERT(0, "Failed to located weapon blueprint for weapon prompt");
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 191
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderTutorialPrompt is line 194, but line 195 is the first free one
// match: 0x01708FA0
// Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderTutorialPrompt
bool Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderTutorialPrompt(int iValue, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        return true;
    }
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_szString != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID < HP_ID_NUM_PROMPT_IDS) {
        Asura_CommandConsole::PrintRaw(Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_szString);
        return true;
    }
    Asura_CommandConsole::PrintRaw(L"");
    return false;
} // pdbx: the closing brace's line entry is line 208
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderPriorityTutorialPrompt is line 211, but line 210 is the first free one
// match: 0x01709060
// Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderPriorityTutorialPrompt
bool Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderPriorityTutorialPrompt(int iValue, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        return true;
    }
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_szString != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID < HP_ID_NUM_PROMPT_IDS) {
        Asura_CommandConsole::PrintRaw(Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_szString);
        return true;
    }
    Asura_CommandConsole::PrintRaw(L"");
    return false;
}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderActionPrompt is line 228, but line 225 is the first free one
// match: 0x01709120
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
bool Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderActionPrompt(int iValue, bool bInterrogate, bool bHelp)
{
    // pdbx: partial lift (2 of 97 instructions unrecognised)
    const Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentPrompt;
    int i;
    const wchar_t *szWeaponName;
    const Sniper2_Actor_HUDPromptHandler::HUD_Weapon_Prompt *pxAmmoPrompt;
    if (!bInterrogate) {
        if (bHelp) {
            return true;
        }
        pxCurrentPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfActionPromptList;
        if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
            pxCurrentPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfActionPromptList;
            if (pxCurrentPrompt != NULL) {
                i = 0;
                while (pxCurrentPrompt != NULL) {
                    if (i >= iValue) {
                        while (pxCurrentPrompt->m_eID >= HP_ID_NUM_PROMPT_IDS) {
                            if (pxCurrentPrompt->m_eID < HP_ID_NUM_PROMPT_IDS) {
                                i = i + 1;
                            }
                            pxCurrentPrompt = pxCurrentPrompt->m_pxNextPrompt;
                        }
                        if (pxCurrentPrompt != NULL) {
                            if (pxCurrentPrompt->m_eID != HP_ID_PICKUP_WEAPON) {
                                if (pxCurrentPrompt->m_eID != HP_ID_USE_CRATE) {
                                    // unrec +0x00BA: jmp 0x1709244
                                    pxAmmoPrompt = static_cast<const HUD_Weapon_Prompt *>(pxCurrentPrompt);
                                    szWeaponName = Sniper2_Actor_HUDPromptHandler::GetWeaponNameFromWeaponPrompt(*pxAmmoPrompt);
                                    if (szWeaponName != NULL) {
                                        Asura_CommandConsole::Printf(pxAmmoPrompt->m_szString, szWeaponName);
                                        return true;
                                    }

                                } else {



                                    pxAmmoPrompt = static_cast<const HUD_Weapon_Prompt *>(pxCurrentPrompt);

                                    szWeaponName = Sniper2_Actor_HUDPromptHandler::GetWeaponNameFromWeaponPrompt(*pxAmmoPrompt);
                                    if (szWeaponName != NULL) {

                                        Asura_CommandConsole::Printf(pxAmmoPrompt->m_szString, szWeaponName);
                                        return true;
                                    }

                                    // unrec +0x0122: jmp 0x1709278



                                    Asura_CommandConsole::PrintRaw(L"");
                                    return true;
                                }



                            }
                        }
                    }
                }
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 291
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderInfoPrompt is line 296, but line 298 is the first free one
// match: 0x017092F0
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
bool Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderInfoPrompt(bool bHelp)
{
    // pdbx: partial lift (4 of 124 instructions unrecognised)
    const Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentPrompt;
    const wchar_t *szWeaponName;
    const Sniper2_Actor_HUDPromptHandler::HUD_Ammo_Prompt *pxAmmoPrompt;
    if (bHelp) {
        return true;
    }
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        pxCurrentPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfInfoPromptList;
        if (pxCurrentPrompt != NULL && pxCurrentPrompt != NULL && pxCurrentPrompt->m_eID >= HP_ID_NUM_PROMPT_IDS) {
            pxCurrentPrompt = pxCurrentPrompt->m_pxNextPrompt;
            // unrec +0x0063: jmp 0x170933b
        }
        if (pxCurrentPrompt != NULL) {
            if (!Sniper2_Actor_HUDHandler::IsDisplayingWeaponsAndAmmo()) {
                Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
            }
            if (pxCurrentPrompt->m_eID - 55 <= HP_ID_EXIT_COVER) {
                // unrec +0x00AE: jmp dword ptr [eax*4 + 0x17094bc]
                pxAmmoPrompt = static_cast<const HUD_Ammo_Prompt *>(pxCurrentPrompt);

                szWeaponName = Sniper2_Actor_HUDPromptHandler::GetWeaponNameFromWeaponPrompt(*pxAmmoPrompt);
                if (szWeaponName != NULL) {

                    Asura_CommandConsole::Printf(pxAmmoPrompt->m_szString, pxAmmoPrompt->m_uAmmoQuantity, szWeaponName);
                    return true;
                }

                // unrec +0x00F1: jmp 0x1709496



                pxAmmoPrompt = static_cast<const HUD_Ammo_Prompt *>(pxCurrentPrompt);

                szWeaponName = Sniper2_Actor_HUDPromptHandler::GetWeaponNameFromWeaponPrompt(*pxAmmoPrompt);
                if (szWeaponName != NULL) {

                    Asura_CommandConsole::Printf(pxAmmoPrompt->m_szString, szWeaponName);
                    return true;
                }

                // unrec +0x012B: jmp 0x1709496








                pxAmmoPrompt = static_cast<const HUD_Ammo_Prompt *>(pxCurrentPrompt);

                if (g_uPreviousItemPromptID != pxAmmoPrompt->m_eID) {

                    g_uPreviousItemPromptID = pxAmmoPrompt->m_eID;
                    Asura_CommandConsole::PrintRaw(L"");
                    return true;
                }

                szWeaponName = Sniper2_Actor_HUDPromptHandler::GetItemNameFromItemPrompt(*pxAmmoPrompt);
                if (szWeaponName != NULL) {

                    Asura_CommandConsole::Printf(pxAmmoPrompt->m_szString, pxAmmoPrompt->m_uAmmoQuantity, szWeaponName);
                    return true;
                }

            } else {



                Asura_CommandConsole::PrintRaw(pxCurrentPrompt->m_szString);
                return true;
            }
        }
    }


    Asura_CommandConsole::Printf(L"");
    return false;
}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::InitialseFromBlueprint is line 386, but line 383 is the first free one
// match: 0x017095B0
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::InitialseFromBlueprint()
{
    const Asura_Blueprint *pxHUDBP;
    static unsigned char ucIgnore;
    pxHUDBP = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, 0x94FD5E8F);
    ASURA_ASSERT(pxHUDBP, "Cannot access HUD BP when HUDHandler is contructed.");
    if (pxHUDBP != NULL) {
        m_fAmmoPromptDisplayTime = pxHUDBP->GetParameterAsFloat(0x44D38D30, 3.0f);
        m_fTutorialPromptDisplayTime = pxHUDBP->GetParameterAsFloat(0xC59536A0, 3.0f);
        m_fSkipCutsceneDisplayTime = pxHUDBP->GetParameterAsFloat(0x71CB239, 3.0f);
        m_uMaxActionPromptCount = pxHUDBP->GetParameterAsUInt(0xF19A8EBF, 3u);
    }
} // pdbx: the closing brace's line entry is line 396
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::CanRenderPromptForMove is line 399, but line 399 is the first free one
// match: 0x01709700
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
bool Sniper2_Actor_HUDPromptHandler::CanRenderPromptForMove(unsigned int uMoveType)
{
    // pdbx: partial lift (6 of 27 instructions unrecognised)
    Sniper2_Actor_InputHandler::INPUT_MAPPINGS uMapping;
    uMapping = Sniper2_Actor_InputHandler::NUM_INPUT_MAPPINGS;
    if (uMoveType - 1 <= 27u) {
        // unrec +0x004C: movzx eax, byte ptr [edx + 0x17097c4]
        // unrec +0x0053: jmp dword ptr [eax*4 + 0x17097ac]


        uMapping = Sniper2_Actor_InputHandler::CONTEXT_MOVES;
        // unrec +0x0061: jmp 0x170978b





        uMapping = Sniper2_Actor_InputHandler::ENTER_EXIT_COVER;
        // unrec +0x006A: jmp 0x170978b



        uMapping = Sniper2_Actor_InputHandler::ADS_OR_SCOPE;
        // unrec +0x0073: jmp 0x170978b



        uMapping = Sniper2_Actor_InputHandler::INTERACT;
        // unrec +0x007C: jmp 0x170978b





        uMapping = Sniper2_Actor_InputHandler::CARRY_CORPSE;

    } else {



        return false;
    }


    return Sniper2_Actor_HUDPromptHandler::IsControlEnabled(uMapping);
}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::GetPromptIDFromMove is line 451, but line 448 is the first free one
// match: 0x01709820
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
SNIPER2_HUD_PROMPT_ID Sniper2_Actor_HUDPromptHandler::GetPromptIDFromMove(unsigned int uMoveType)
{
    // pdbx: partial lift (2 of 35 instructions unrecognised)
    if (uMoveType - 1 <= 27u) {
        // unrec +0x0045: movzx eax, byte ptr [edx + 0x1709904]
        // unrec +0x004C: jmp dword ptr [eax*4 + 0x17098d0]
        return HP_ID_VAULT;


        return HP_ID_MANTLE;





        return HP_ID_CLIMB;



        return HP_ID_DROP_BODY;



        return HP_ID_PICKUP_BODY;



        return HP_ID_STEALTH_KILL;



        return HP_ID_USE_TURRET;



        return HP_ID_DISMOUNT_TURRET;



        return HP_ID_RESUSCITATE_BUDDY;



        return HP_ID_EXIT_COVER;



        return HP_ID_EMERGE_COVER;



        return HP_ID_COVER;
    }


    return HP_ID_NUM_PROMPT_IDS;


}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::CanRenderPromptForButtonPress is line 513, but line 510 is the first free one
// match: 0x01709960
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
bool Sniper2_Actor_HUDPromptHandler::CanRenderPromptForButtonPress(unsigned int uKeyID)
{
    // pdbx: partial lift (2 of 16 instructions unrecognised)
    if (uKeyID - 12 <= 50u) {
        // unrec +0x0045: movzx eax, byte ptr [edx + 0x17099e0]
        // unrec +0x004C: jmp dword ptr [eax*4 + 0x17099d8]







        return Sniper2_Actor_HUDPromptHandler::IsControlEnabled(uKeyID);
    }


    return false;


}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::Reset is line 537, but line 534 is the first free one
// match: 0x01709A40
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::Reset()
{
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->ClearActionPromptList();
        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->ClearInfoPromptList();
        if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL) {

            operator delete(Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt);
            Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt = NULL;
        }

        if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL) {

            operator delete(Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt);
            Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt = NULL;
        }
    }

    Sniper2_Actor_HUDPromptHandler::s_bDisplayPriorityPrompt = false;
}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::Shutdown is line 560, but line 557 is the first free one
// match: 0x01709B30
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::Shutdown()
{
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler = NULL;
    }
} // pdbx: the closing brace's line entry is line 566
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::Update is line 569, but line 569 is the first free one
// match: 0x01709C50
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::Update()
{
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentInfoPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Tutorial_Prompt *pxCurrentTutorialPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Tutorial_Prompt *pxCurrentPriorityTutorialPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Timed_Prompt *pxAmmoPrompt;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        pxCurrentTutorialPrompt = static_cast<Sniper2_Actor_HUDPromptHandler::HUD_Tutorial_Prompt *>(Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt);
        pxCurrentPriorityTutorialPrompt = static_cast<Sniper2_Actor_HUDPromptHandler::HUD_Tutorial_Prompt *>(Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt);
        pxCurrentInfoPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfInfoPromptList;
        while (pxCurrentInfoPrompt != NULL && pxCurrentInfoPrompt->m_eID >= HP_ID_NUM_PROMPT_IDS) {
            pxCurrentInfoPrompt = pxCurrentInfoPrompt->m_pxNextPrompt;
        }
        if (pxCurrentInfoPrompt != NULL) {

            if (pxCurrentInfoPrompt->m_eID >= HP_ID_START_OF_AMMO_PICKUP_SLOTS) {
                if (pxCurrentInfoPrompt->m_eID > HP_ID_PICKUP_AMMO_INCOMPATIBLE) {
                    if (pxCurrentInfoPrompt->m_eID >= HP_ID_PICKUP_ITEM_1) {
                        if (pxCurrentInfoPrompt->m_eID > HP_ID_PICKUP_ITEM_5 && pxCurrentInfoPrompt->m_eID != HP_ID_FAILED_CORPSE_SEARCH) {
                            if (pxCurrentInfoPrompt->m_eID == HP_ID_SKIP_CUTSCENE) {
                                pxAmmoPrompt = static_cast<Sniper2_Actor_HUDPromptHandler::HUD_Timed_Prompt *>(pxCurrentInfoPrompt);
                                pxAmmoPrompt->m_fDisplayTimer = pxAmmoPrompt->m_fDisplayTimer - Asura_Timers::GetGameTimeSlice();
                            }
                            if (pxCurrentTutorialPrompt != NULL && pxCurrentTutorialPrompt->m_fDisplayTimer >= 0.0f) {

                                pxCurrentTutorialPrompt->m_fDisplayTimer = pxCurrentTutorialPrompt->m_fDisplayTimer - Asura_Timers::GetGameTimeSlice();

                                if (0.0f > pxCurrentTutorialPrompt->m_fDisplayTimer) {

                                    Sniper2_Actor_HUDPromptHandler::RemovePrompt(pxCurrentTutorialPrompt->m_eID, 999u);
                                }
                            }

                            if (pxCurrentPriorityTutorialPrompt != NULL && pxCurrentPriorityTutorialPrompt->m_fDisplayTimer >= 0.0f) {

                                pxCurrentPriorityTutorialPrompt->m_fDisplayTimer = pxCurrentPriorityTutorialPrompt->m_fDisplayTimer - Asura_Timers::GetGameTimeSlice();

                                if (0.0f > pxCurrentPriorityTutorialPrompt->m_fDisplayTimer) {

                                    Sniper2_Actor_HUDPromptHandler::RemovePrompt(pxCurrentPriorityTutorialPrompt->m_eID, 999u);


                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 616
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddInfoPromptForAmmo is line 619, but line 623 is the first free one
// match: 0x01709E10
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::AddInfoPromptForAmmo(unsigned int uAmmoQuantity, unsigned int xWeaponBPHash, SNIPER2_HUD_PROMPT_ID eAmmoPromptID, const wchar_t *szString)
{
    const Asura_Blueprint *pxWeaponBP;
    Sniper2_Actor_HUDPromptHandler::HUD_Ammo_Prompt *pxPrompt;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (!Sniper2_Actor_HUDPromptHandler::IsPromptActive(eAmmoPromptID)) {
            pxPrompt = new HUD_Ammo_Prompt;
            Sniper2_Actor_HUDPromptHandler::InitDefaultPromptData(*pxPrompt, HP_TYPE_INFO, eAmmoPromptID);
            if (szString != NULL) {
                pxPrompt->m_szString = szString;
            }
            pxPrompt->m_uAssociatedEntity = 999u;
            pxPrompt->m_uAmmoQuantity = uAmmoQuantity;
            pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, xWeaponBPHash);
            if (pxWeaponBP != NULL) {
                pxPrompt->m_uWeaponsHash = pxWeaponBP->GetHashID();
            }
            pxPrompt->m_fDisplayTimer = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_fAmmoPromptDisplayTime;
            Sniper2_Actor_HUDPromptHandler::AddPrompt_Internal(*pxPrompt);
        }
    }
} // pdbx: the closing brace's line entry is line 646
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddInfoPromptForIncompatibleAmmo is line 649, but line 648 is the first free one
// match: 0x01709F50
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::AddInfoPromptForIncompatibleAmmo(const Sniper2_ClientEntity_Pickup *pxAmmoPickup, const wchar_t *szString)
{
    Sniper2_Actor_HUDPromptHandler::HUD_Ammo_Prompt *pxPrompt;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (!Sniper2_Actor_HUDPromptHandler::IsPromptActive(HP_ID_PICKUP_AMMO_INCOMPATIBLE)) {
            pxPrompt = new HUD_Ammo_Prompt;
            Sniper2_Actor_HUDPromptHandler::InitDefaultPromptData(*pxPrompt, HP_TYPE_INFO, HP_ID_PICKUP_AMMO_INCOMPATIBLE);
            if (szString != NULL) {

                pxPrompt->m_szString = szString;
            } else {
                if (pxAmmoPickup != NULL) {

                    if (Asura_HashedLocalisedText::IsValidString(pxAmmoPickup->GetInfoPromptTextPage(), pxAmmoPickup->GetInfoPromptTextID())) {

                        pxPrompt->m_szString = Asura_HashedLocalisedText::GetString(pxAmmoPickup->GetInfoPromptTextPage(), pxAmmoPickup->GetInfoPromptTextID());
                    }
                }
            }
            pxPrompt->m_uAssociatedEntity = 999u;
            pxPrompt->m_fDisplayTimer = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_fAmmoPromptDisplayTime;

            Sniper2_Actor_HUDPromptHandler::AddPrompt_Internal(*pxPrompt);
        }
    }
} // pdbx: the closing brace's line entry is line 676
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddInfoPromptForItem is line 679, but line 677 is the first free one
// match: 0x0170A120
// Sniper2_Actor_HUDPromptHandler::AddInfoPromptForItem
void Sniper2_Actor_HUDPromptHandler::AddInfoPromptForItem(unsigned int uQuantity, unsigned int xItemBPHash, const wchar_t *szString)
{
    SNIPER2_HUD_PROMPT_ID uItemPromptCount;
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxPrompt;
    uItemPromptCount = HP_ID_PICKUP_ITEM_1;
    pxPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfInfoPromptList;
    while (pxPrompt != NULL) {
        if (pxPrompt->m_eID >= HP_ID_PICKUP_ITEM_1 && pxPrompt->m_eID <= HP_ID_PICKUP_ITEM_5) {
            uItemPromptCount = static_cast<SNIPER2_HUD_PROMPT_ID>(pxPrompt->m_eID + 1);
        }
        pxPrompt = pxPrompt->m_pxNextPrompt;
    }

    if (uItemPromptCount >= HP_ID_PICKUP_ITEM_1 && uItemPromptCount <= HP_ID_PICKUP_ITEM_5) {

        Sniper2_Actor_HUDPromptHandler::AddInfoPromptForItem(uQuantity, uItemPromptCount, xItemBPHash, szString);
    }
}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddInfoPromptForItem is line 701, but line 698 is the first free one
// match: 0x0170A1E0
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::AddInfoPromptForItem(unsigned int uQuantity, SNIPER2_HUD_PROMPT_ID uPromptID, unsigned int xItemBPHash, const wchar_t *szString)
{
    const Asura_Blueprint *pxItemBP;
    Sniper2_Actor_HUDPromptHandler::HUD_Ammo_Prompt *pxPrompt;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (!Sniper2_Actor_HUDPromptHandler::IsPromptActive(uPromptID)) {
            pxPrompt = new HUD_Ammo_Prompt;
            Sniper2_Actor_HUDPromptHandler::InitDefaultPromptData(*pxPrompt, HP_TYPE_INFO, uPromptID);
            if (szString != NULL) {
                pxPrompt->m_szString = szString;
            }

            pxPrompt->m_uAssociatedEntity = 999u;


            pxPrompt->m_uAmmoQuantity = uQuantity;
            pxItemBP = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, xItemBPHash);
            if (pxItemBP != NULL) {

                pxPrompt->m_uWeaponsHash = pxItemBP->GetHashID();
            }

            pxPrompt->m_fDisplayTimer = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_fAmmoPromptDisplayTime;

            Sniper2_Actor_HUDPromptHandler::AddPrompt_Internal(*pxPrompt);
        }
    }
} // pdbx: the closing brace's line entry is line 728
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddInfoPromptForFailedCorpseSearch is line 731, but line 729 is the first free one
// match: 0x0170A320
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::AddInfoPromptForFailedCorpseSearch(const wchar_t *szString)
{
    Sniper2_Actor_HUDPromptHandler::HUD_Timed_Prompt *pxPrompt;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (!Sniper2_Actor_HUDPromptHandler::IsPromptActive(HP_ID_FAILED_CORPSE_SEARCH)) {
            pxPrompt = new HUD_Timed_Prompt;
            Sniper2_Actor_HUDPromptHandler::InitDefaultPromptData(*pxPrompt, HP_TYPE_INFO, HP_ID_FAILED_CORPSE_SEARCH);
            if (szString != NULL) {
                pxPrompt->m_szString = szString;
            }

            pxPrompt->m_uAssociatedEntity = 999u;

            pxPrompt->m_fDisplayTimer = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_fAmmoPromptDisplayTime;

            Sniper2_Actor_HUDPromptHandler::AddPrompt_Internal(*pxPrompt);
        }
    }
} // pdbx: the closing brace's line entry is line 750
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddActionPromptForWeaponPickup is line 753, but line 751 is the first free one
// match: 0x0170A410
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::AddActionPromptForWeaponPickup(unsigned int xWeaponBPHash, unsigned int uAssociatedEntity)
{
    const Asura_Blueprint *pxWeaponBP;
    Sniper2_Actor_HUDPromptHandler::HUD_Weapon_Prompt *pxPrompt;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (!Sniper2_Actor_HUDPromptHandler::IsPromptActive(HP_ID_PICKUP_WEAPON)) {
            if (Sniper2_Actor_HUDPromptHandler::IsControlEnabled(50u)) {
                pxPrompt = new HUD_Weapon_Prompt;
                Sniper2_Actor_HUDPromptHandler::InitDefaultPromptData(*pxPrompt, HP_TYPE_ACTION, HP_ID_PICKUP_WEAPON);
                pxPrompt->m_uAssociatedEntity = 999u;
                pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, xWeaponBPHash);
                if (pxWeaponBP != NULL) {
                    pxPrompt->m_uWeaponsHash = pxWeaponBP->GetHashID();
                }
                Sniper2_Actor_HUDPromptHandler::AddPrompt_Internal(*pxPrompt);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 771
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddInfoPromptForSkipCutscene is line 774, but line 773 is the first free one
// match: 0x0170A530
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::AddInfoPromptForSkipCutscene()
{
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentInfoPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Timed_Prompt *pxPrompt;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        pxCurrentInfoPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfInfoPromptList;
        if (pxCurrentInfoPrompt != NULL) {
            if (pxCurrentInfoPrompt->m_eID >= HP_ID_NUM_PROMPT_IDS) {
                pxPrompt = new HUD_Timed_Prompt;
                Sniper2_Actor_HUDPromptHandler::InitDefaultPromptData(*pxPrompt, HP_TYPE_INFO, HP_ID_SKIP_CUTSCENE);
                pxPrompt->m_uAssociatedEntity = 999u;
                pxPrompt->m_fDisplayTimer = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_fSkipCutsceneDisplayTime;
                Sniper2_Actor_HUDPromptHandler::AddPrompt_Internal(*pxPrompt);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 791
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddActionPromptForMove is line 794, but line 793 is the first free one
// match: 0x0170A610
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::AddActionPromptForMove(unsigned int uMoveType, const wchar_t *szString, unsigned int uAssociatedEntity)
{
    // pdbx: partial lift (1 of 79 instructions unrecognised)
    SNIPER2_HUD_PROMPT_ID eNewID;
    static unsigned char ucIgnore;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (Sniper2_Actor_HUDPromptHandler::CanRenderPromptForMove(uMoveType)) {
            eNewID = Sniper2_Actor_HUDPromptHandler::GetPromptIDFromMove(uMoveType);
            AsuraAssert_CheckForInitialise();
            if (ucIgnore != g_ucAssertIgnoreCounter && eNewID == HP_ID_NUM_PROMPT_IDS) {
                const bool bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\sniper2_actor_hudprompthandler.cpp", 794 + 5, "eNewID != HP_ID_NUM_PROMPT_IDS", &ucIgnore);
                if (bSetupOK) {
                    if (Asura_AssertfFired("This move type (%u) doesn't have valid HUD prompt. You should really be checking it is valid before trying to add it.", uMoveType)) {
                        __debugbreak();
                    }
                }
            }
            if (eNewID < HP_ID_MAX_CODE_CONTROLLED_PROMPTS) {
                Sniper2_Actor_HUDPromptHandler::AddCodeControlledTutorialPrompt(eNewID, uAssociatedEntity);
            }
            if (eNewID != HP_ID_NUM_PROMPT_IDS) {
                if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID == eNewID && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL) {
                    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID != eNewID && eNewID != HP_ID_EXIT_COVER) {
                        Sniper2_Actor_HUDPromptHandler::AddPrompt(HP_TYPE_ACTION, eNewID, szString, uAssociatedEntity);
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 815
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddActionPromptForAmmoCrate is line 818, but line 827 is the first free one
// match: 0x0170A7A0
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::AddActionPromptForAmmoCrate(unsigned int xWeaponBPHash, const wchar_t *szString)
{
    const Asura_Blueprint *pxWeaponBP;
    Sniper2_Actor_HUDPromptHandler::HUD_Ammo_Prompt *pxPrompt;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (!Sniper2_Actor_HUDPromptHandler::IsPromptActive(HP_ID_USE_CRATE)) {
            if (Sniper2_Actor_HUDPromptHandler::IsControlEnabled(50u)) {
                pxPrompt = new HUD_Ammo_Prompt;
                Sniper2_Actor_HUDPromptHandler::InitDefaultPromptData(*pxPrompt, HP_TYPE_ACTION, HP_ID_USE_CRATE);
                if (szString != NULL) {
                    pxPrompt->m_szString = szString;
                }
                pxPrompt->m_uAssociatedEntity = 999u;
                pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, xWeaponBPHash);
                if (pxWeaponBP != NULL) {
                    pxPrompt->m_uWeaponsHash = pxWeaponBP->GetHashID();
                }
                pxPrompt->m_uAmmoQuantity = 0u;
                pxPrompt->m_fDisplayTimer = 0.0f;
                Sniper2_Actor_HUDPromptHandler::AddPrompt_Internal(*pxPrompt);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 846
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddMessageControlledTutorialPrompt is line 849, but line 854 is the first free one
// match: 0x0170A8F0
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::AddMessageControlledTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID, const bool bIsHighPriorityPrompt, const bool bUseTimer, const wchar_t *szString, unsigned int uAssociatedEntity)
{
    // pdbx: partial lift (1 of 90 instructions unrecognised)
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxPrompt;
    static unsigned char ucIgnore;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (!Sniper2_Actor_HUDPromptHandler::IsPromptActive(eID)) {
            if (Sniper2_Settings::GetPlayerProfile().TutorialsEnabled()) {
                if (eID >= HP_ID_START_OF_CUSTOM_SLOTS && eID <= HP_ID_CUSTOM_15 && szString == NULL) {
                    AsuraAssert_CheckForInitialise();
                    if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
                        const bool bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\sniper2_actor_hudprompthandler.cpp", 849 + 8, "0", &ucIgnore);
                        if (bSetupOK) {
                            if (Asura_AssertfFired("Trying to add a custom prompt 'Custom_%u' from a message without any text override.  This prompt will not be added.", eID - 30)) {
                                __debugbreak();
                            }
                        }
                    }
                    return;
                }
                pxPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt;
                if (pxPrompt != NULL && pxPrompt->m_eID < HP_ID_MAX_CODE_CONTROLLED_PROMPTS) {
                    Sniper2_Settings::GetPlayerProfile().SetTutorialDisplayed(pxPrompt->m_eID, false);
                    pxPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                }
                Sniper2_Actor_HUDPromptHandler::AddTutorialPrompt(eID, bIsHighPriorityPrompt, bUseTimer, szString, uAssociatedEntity);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 875
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddCodeControlledTutorialPrompt is line 878, but line 891 is the first free one
// match: 0x0170AB70
// Sniper2_Actor_HUDPromptHandler::AddCodeControlledTutorialPrompt
void Sniper2_Actor_HUDPromptHandler::AddCodeControlledTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID, unsigned int uAssociatedEntity)
{
    const wchar_t *szString;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (Sniper2_Actor_HUDPromptHandler::CanAddCodeControlledTutorialPrompt(eID)) {
            szString = NULL;
            if (Asura_HashedLocalisedText::IsValidString(0x33155F, auSNIPER2_CODE_CONTROLED_PROMPT_STRINGS[eID])) {
                szString = Asura_HashedLocalisedText::GetString(0x33155F, auSNIPER2_CODE_CONTROLED_PROMPT_STRINGS[eID]);
            }
            Sniper2_Settings::GetPlayerProfile().SetTutorialDisplayed(eID, true);
            Sniper2_Actor_HUDPromptHandler::AddTutorialPrompt(eID, false, true, szString, uAssociatedEntity);
        }
    }
} // pdbx: the closing brace's line entry is line 894
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddTutorialPrompt is line 897, but line 908 is the first free one
// match: 0x0170AC60
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::AddTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID, const bool bIsHighPriorityPrompt, const bool bUseTimer, const wchar_t *szString, unsigned int uAssociatedEntity)
{
    Sniper2_Actor_HUDPromptHandler::HUD_Tutorial_Prompt *pxPrompt;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (!Sniper2_Actor_HUDPromptHandler::IsPromptActive(eID)) {
            pxPrompt = new HUD_Tutorial_Prompt;
            Sniper2_Actor_HUDPromptHandler::InitDefaultPromptData(*pxPrompt, HP_TYPE_TUTORIAL, eID);
            if (szString != NULL) {
                pxPrompt->m_szString = szString;
            }
            pxPrompt->m_uAssociatedEntity = uAssociatedEntity;
            pxPrompt->m_bHighPriorityPrompt = bIsHighPriorityPrompt;
            pxPrompt->m_fDisplayTimer = -1.0f;
            Sniper2_Actor_HUDPromptHandler::AddPrompt_Internal(*pxPrompt);
            if (bIsHighPriorityPrompt) {
                Sniper2_Actor_HUDPromptHandler::s_bDisplayPriorityPrompt = true;
            }
        }
    }
} // pdbx: the closing brace's line entry is line 922
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::CanAddTutorialPrompt is line 925, but line 934 is the first free one
// match: 0x0170ADB0
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
bool Sniper2_Actor_HUDPromptHandler::CanAddTutorialPrompt(const bool bIsHighPriorityPrompt)
{
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (bIsHighPriorityPrompt) {
            if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL) {
                return Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID == HP_ID_NUM_PROMPT_IDS;
            }
        } else {
            if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL) {
                return Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID == HP_ID_NUM_PROMPT_IDS;
            }
        }
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 948







// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::IsControlEnabled is line 951, but line 953 is the first free one
// match: 0x0170AE50
// Sniper2_Actor_HUDPromptHandler::IsControlEnabled
bool Sniper2_Actor_HUDPromptHandler::IsControlEnabled(const unsigned int uControl)
{
    const Sniper2_ClientEntity_Actor *pxPlayer;
    if (uControl < 64u) {
        pxPlayer = Sniper2_Game_Core::GetPlayerActor();
        if (pxPlayer != NULL) {
            if (pxPlayer->GetInputHandler()) {
                return pxPlayer->GetInputHandler()->GetIsControlDisabled(uControl) == 0;
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 963
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddPrompt is line 966, but line 969 is the first free one
// match: 0x0170AEE0
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::AddPrompt(SNIPER2_HUD_PROMPT_TYPE eType, SNIPER2_HUD_PROMPT_ID eID, const wchar_t *szString, unsigned int uAssociatedEntity)
{
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxPrompt;
    if (!Sniper2_Actor_HUDPromptHandler::IsPromptActive(eID)) {
        pxPrompt = new HUD_Prompt;
        Sniper2_Actor_HUDPromptHandler::InitDefaultPromptData(*pxPrompt, eType, eID);
        if (szString != NULL) {
            pxPrompt->m_szString = szString;
        }
        pxPrompt->m_uAssociatedEntity = uAssociatedEntity;
        Sniper2_Actor_HUDPromptHandler::AddPrompt_Internal(*pxPrompt);
    }
} // pdbx: the closing brace's line entry is line 984




// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::AddPrompt_Internal is line 987, but line 985 is the first free one
// match: 0x0170AFB0
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::AddPrompt_Internal(Sniper2_Actor_HUDPromptHandler::HUD_Prompt &xNewPrompt)
{
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxPreviousPrompt;
    static unsigned char ucIgnore;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (xNewPrompt.m_eType != HP_TYPE_ACTION) {
            if (xNewPrompt.m_eType != HP_TYPE_INFO) {
                if (xNewPrompt.m_eType == HP_TYPE_TUTORIAL) {
                    const Sniper2_Actor_HUDPromptHandler::HUD_Tutorial_Prompt &xNewTutorialPrompt = static_cast<const Sniper2_Actor_HUDPromptHandler::HUD_Tutorial_Prompt &>(xNewPrompt);
                    if (xNewTutorialPrompt.m_bHighPriorityPrompt) {
                        if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL) {
                            operator delete(Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt);
                            Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt = NULL;
                        }
                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt = &xNewPrompt;

                    } else {

                        if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL) {

                            operator delete(Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt);
                            Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt = NULL;
                        }

                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt = &xNewPrompt;
                    }

                    return;



                    Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->CleanActionPromptList();

                    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfActionPromptList != NULL) {


                        if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_uActionPromptCount == Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_uMaxActionPromptCount) {


                            pxCurrentPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfActionPromptList;
                            pxPreviousPrompt = NULL;

                            while (pxCurrentPrompt != NULL && pxCurrentPrompt != Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxTailOfActionPromptList) {

                                pxPreviousPrompt = pxCurrentPrompt;
                                pxCurrentPrompt = pxCurrentPrompt->m_pxNextPrompt;
                            }


                            operator delete(pxCurrentPrompt);
                            Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxTailOfActionPromptList = pxPreviousPrompt;
                            Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxTailOfActionPromptList->m_pxNextPrompt = NULL;
                            Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_uActionPromptCount = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_uActionPromptCount - 1;
                        }


                        xNewPrompt.m_pxNextPrompt = NULL;
                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxTailOfActionPromptList->m_pxNextPrompt = &xNewPrompt;
                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxTailOfActionPromptList = &xNewPrompt;



                    } else {

                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfActionPromptList = &xNewPrompt;
                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfActionPromptList->m_pxNextPrompt = NULL;


                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxTailOfActionPromptList = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfActionPromptList;
                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxTailOfActionPromptList->m_pxNextPrompt = NULL;
                    }

                    Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_uActionPromptCount = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_uActionPromptCount + 1;

                    return;



                    Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->CleanInfoPromptList();

                    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfInfoPromptList != NULL) {


                        xNewPrompt.m_pxNextPrompt = NULL;
                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxTailOfInfoPromptList->m_pxNextPrompt = &xNewPrompt;
                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxTailOfInfoPromptList = &xNewPrompt;



                    } else {

                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfInfoPromptList = &xNewPrompt;
                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfInfoPromptList->m_pxNextPrompt = NULL;


                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxTailOfInfoPromptList = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfInfoPromptList;
                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxTailOfInfoPromptList->m_pxNextPrompt = NULL;
                    }

                    Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_uInfoPromptCount = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_uInfoPromptCount + 1;

                    return;
                }


                AsuraAssert_CheckForInitialise();
                if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
                    if (Asura_AssertFired("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\sniper2_actor_hudprompthandler.cpp", 987 + 110, "0", "Trying to add a prompt with an invalid type.", &ucIgnore)) {
                        __debugbreak();
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1101
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::InitDefaultPromptData is line 1104, but line 1105 is the first free one
// match: 0x0170B370
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::InitDefaultPromptData(Sniper2_Actor_HUDPromptHandler::HUD_Prompt &xPrompt, SNIPER2_HUD_PROMPT_TYPE eType, SNIPER2_HUD_PROMPT_ID eID)
{
    // pdbx: partial lift (1 of 86 instructions unrecognised)
    const wchar_t *szPromptString;
    unsigned int uTextureID;
    Asura_Blueprint *pxBlueprint;
    static unsigned char ucIgnore;
    unsigned int uTextPageID;
    unsigned int uTextID;
    szPromptString = NULL;
    uTextureID = 0u;
    if (eID >= HP_ID_START_OF_CUSTOM_SLOTS) {
        if (eID > HP_ID_CUSTOM_15) {
            pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, auSNIPER2_BLUEPRINT_NAME_PROMPTS[eID]);
            AsuraAssert_CheckForInitialise();
            if (ucIgnore != g_ucAssertIgnoreCounter && pxBlueprint == NULL) {
                const bool bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\sniper2_actor_hudprompthandler.cpp", 1104 + 8, "pxBlueprint", &ucIgnore);
                if (bSetupOK) {
                    if (Asura_AssertfFired("Cannot locate HUD prompt BP for prompt id '%u'. Either the blueprint needs to be created or this is an invalid prompt id.", eID)) {
                        __debugbreak();
                    }
                }
            }
            if (pxBlueprint != NULL) {
                uTextID = pxBlueprint->GetParameterAsHash(0xCAD56011, 0u);
                uTextPageID = pxBlueprint->GetParameterAsHash(0xC2260A61, 0u);
                if (Asura_HashedLocalisedText::IsValidString(uTextPageID, uTextID)) {
                    szPromptString = Asura_HashedLocalisedText::GetString(uTextPageID, uTextID);
                }
                uTextureID = pxBlueprint->GetParameterAsHash(0xC35D0776, 0u);
            }
        }
        xPrompt.m_eID = eID;
        xPrompt.m_eType = eType;
        xPrompt.m_szString = szPromptString;
        xPrompt.m_uTextureHash = uTextureID;
    }
} // pdbx: the closing brace's line entry is line 1132
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::CleanActionPromptList is line 1135, but line 1147 is the first free one
// match: 0x0170B520
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::CleanActionPromptList()
{
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxNextPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxPreviousPrompt;
    pxCurrentPrompt = m_pxHeadOfActionPromptList;
    pxPreviousPrompt = NULL;
    pxNextPrompt = NULL;
    while (pxCurrentPrompt != NULL) {
        pxNextPrompt = pxCurrentPrompt->m_pxNextPrompt;
        if (pxCurrentPrompt->m_eID >= HP_ID_NUM_PROMPT_IDS) {
            if (pxPreviousPrompt == NULL) {
                m_pxHeadOfActionPromptList = pxCurrentPrompt->m_pxNextPrompt;
                operator delete(pxCurrentPrompt);
                pxCurrentPrompt = NULL;
            } else {
                if (pxNextPrompt == NULL) {
                    if (m_pxHeadOfActionPromptList->m_pxNextPrompt != NULL) {
                        m_pxTailOfActionPromptList = pxPreviousPrompt;
                        m_pxTailOfActionPromptList->m_pxNextPrompt = NULL;
                    } else {
                        m_pxHeadOfActionPromptList = NULL;
                        m_pxTailOfActionPromptList = NULL;
                    }

                    operator delete(pxCurrentPrompt);


                } else {

                    operator delete(pxCurrentPrompt);
                    pxCurrentPrompt = NULL;


                    pxPreviousPrompt->m_pxNextPrompt = pxNextPrompt;
                }
            }
            m_uActionPromptCount = m_uActionPromptCount - 1;
        }


        if (pxCurrentPrompt != NULL) {

            pxPreviousPrompt = pxCurrentPrompt;
        }

        pxCurrentPrompt = pxNextPrompt;
    }
}



// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::CleanInfoPromptList is line 1202, but line 1199 is the first free one
// match: 0x0170B6C0
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::CleanInfoPromptList()
{
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxNextPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxPreviousPrompt;
    pxCurrentPrompt = m_pxHeadOfInfoPromptList;
    pxPreviousPrompt = NULL;
    pxNextPrompt = NULL;
    while (pxCurrentPrompt != NULL) {
        pxNextPrompt = pxCurrentPrompt->m_pxNextPrompt;
        if (pxCurrentPrompt->m_eID >= HP_ID_NUM_PROMPT_IDS) {



            if (pxPreviousPrompt == NULL) {


                m_pxHeadOfInfoPromptList = pxCurrentPrompt->m_pxNextPrompt;

                operator delete(pxCurrentPrompt);
                pxCurrentPrompt = NULL;
            } else {

                if (pxNextPrompt == NULL) {


                    if (m_pxHeadOfInfoPromptList->m_pxNextPrompt != NULL) {


                        m_pxTailOfInfoPromptList = pxPreviousPrompt;
                        m_pxTailOfInfoPromptList->m_pxNextPrompt = NULL;


                    } else {


                        m_pxHeadOfInfoPromptList = NULL;
                        m_pxTailOfInfoPromptList = NULL;
                    }

                    operator delete(pxCurrentPrompt);


                } else {

                    operator delete(pxCurrentPrompt);
                    pxCurrentPrompt = NULL;


                    pxPreviousPrompt->m_pxNextPrompt = pxNextPrompt;
                }
            }
            m_uInfoPromptCount = m_uInfoPromptCount - 1;
        }


        if (pxCurrentPrompt != NULL) {

            pxPreviousPrompt = pxCurrentPrompt;
        }

        pxCurrentPrompt = pxNextPrompt;
    }
}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::ClearActionPromptList is line 1269, but line 1266 is the first free one
// match: 0x0170B860
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::ClearActionPromptList()
{
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxNextPrompt;
    pxCurrentPrompt = m_pxHeadOfActionPromptList;
    pxNextPrompt = NULL;
    while (pxCurrentPrompt != NULL) {
        pxNextPrompt = pxCurrentPrompt->m_pxNextPrompt;
        operator delete(pxCurrentPrompt);
        pxCurrentPrompt = pxNextPrompt;
    }
    m_pxHeadOfActionPromptList = NULL;
    m_pxTailOfActionPromptList = NULL;


    m_uActionPromptCount = 0u;
}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::ClearInfoPromptList is line 1289, but line 1286 is the first free one
// match: 0x0170B920
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::ClearInfoPromptList()
{
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxNextPrompt;
    pxCurrentPrompt = m_pxHeadOfInfoPromptList;
    pxNextPrompt = NULL;
    while (pxCurrentPrompt != NULL) {
        pxNextPrompt = pxCurrentPrompt->m_pxNextPrompt;
        operator delete(pxCurrentPrompt);
        pxCurrentPrompt = pxNextPrompt;
    }
    m_pxHeadOfInfoPromptList = NULL;
    m_pxTailOfInfoPromptList = NULL;


    m_uInfoPromptCount = 0u;
}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::RemovePrompt is line 1309, but line 1306 is the first free one
// match: 0x0170B9E0
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::RemovePrompt(SNIPER2_HUD_PROMPT_ID eID, unsigned int uAssociatedEntity)
{
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentActionPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentInfoPrompt;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL && eID < HP_ID_NUM_PROMPT_IDS) {
        if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID == eID) {



            if (uAssociatedEntity != 999u) {
                if (uAssociatedEntity == Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_uAssociatedEntity) {
                    Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                }


                return;
                if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID == eID) {




                    if (uAssociatedEntity != 999u) {
                        if (uAssociatedEntity == Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_uAssociatedEntity) {
                            Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;


                            Sniper2_Actor_HUDPromptHandler::s_bDisplayPriorityPrompt = false;
                        }

                        return;


                        pxCurrentActionPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfActionPromptList;

                        while (pxCurrentActionPrompt != NULL && pxCurrentActionPrompt->m_eID != eID) {

                            pxCurrentActionPrompt = pxCurrentActionPrompt->m_pxNextPrompt;
                        }


                        if (pxCurrentActionPrompt != NULL) {


                            if (uAssociatedEntity != 999u) {
                                if (uAssociatedEntity == pxCurrentActionPrompt->m_uAssociatedEntity) {
                                    pxCurrentActionPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                                }

                                return;


                                pxCurrentInfoPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfInfoPromptList;

                                while (pxCurrentInfoPrompt != NULL && pxCurrentInfoPrompt->m_eID != eID) {

                                    pxCurrentInfoPrompt = pxCurrentInfoPrompt->m_pxNextPrompt;
                                }


                                if (pxCurrentInfoPrompt != NULL) {


                                    if (uAssociatedEntity != 999u) {
                                        if (uAssociatedEntity == pxCurrentInfoPrompt->m_uAssociatedEntity) {
                                            pxCurrentInfoPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;




                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1380
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::RemovePromptByType is line 1383, but line 1389 is the first free one
// match: 0x0170BBB0
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
void Sniper2_Actor_HUDPromptHandler::RemovePromptByType(SNIPER2_HUD_PROMPT_TYPE eType)
{
    // pdbx: partial lift (2 of 135 instructions unrecognised)
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentInfoPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Timed_Prompt *pxAmmoPrompt;
    Sniper2_Actor_HUDPromptHandler::HUD_Timed_Prompt *pxCutscenePrompt;
    static unsigned char ucIgnore;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (eType != HP_TYPE_ACTION) {
            if (eType != HP_TYPE_INFO) {
                if (eType == HP_TYPE_TUTORIAL) {
                    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_uAssociatedEntity == 999u) {
                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                        return;
                    }
                    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_uAssociatedEntity == 999u) {
                        Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                    }
                    return;
                    pxCurrentPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfActionPromptList;
                    while (pxCurrentPrompt != NULL) {
                        if (pxCurrentPrompt->m_uAssociatedEntity == 999u && pxCurrentPrompt->m_eType == HP_TYPE_ACTION) {
                            pxCurrentPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                        }
                        pxCurrentPrompt = pxCurrentPrompt->m_pxNextPrompt;
                    }
                    return;
                    pxCurrentInfoPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfInfoPromptList;
                    while (pxCurrentInfoPrompt != NULL) {

                        if (pxCurrentInfoPrompt->m_eType == HP_TYPE_INFO && pxCurrentInfoPrompt->m_uAssociatedEntity == 999u) {




                            if (pxCurrentInfoPrompt->m_eID >= HP_ID_START_OF_AMMO_PICKUP_SLOTS) {
                                if (pxCurrentInfoPrompt->m_eID > HP_ID_PICKUP_AMMO_INCOMPATIBLE) {
                                    if (pxCurrentInfoPrompt->m_eID >= HP_ID_PICKUP_ITEM_1) {
                                        if (pxCurrentInfoPrompt->m_eID > HP_ID_PICKUP_ITEM_5) {
                                            if (pxCurrentInfoPrompt->m_eID == HP_ID_FAILED_CORPSE_SEARCH) {
                                                pxAmmoPrompt = static_cast<Sniper2_Actor_HUDPromptHandler::HUD_Timed_Prompt *>(pxCurrentInfoPrompt);
                                                if (0.0f > pxAmmoPrompt->m_fDisplayTimer) {
                                                    pxCurrentInfoPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                                                }
                                            } else {
                                                if (pxCurrentInfoPrompt->m_eID == HP_ID_SKIP_CUTSCENE) {
                                                    pxCutscenePrompt = static_cast<Sniper2_Actor_HUDPromptHandler::HUD_Timed_Prompt *>(pxCurrentInfoPrompt);

                                                    if (0.0f <= pxCutscenePrompt->m_fDisplayTimer) {
                                                        if (Asura_Render::GetCutsceneHasCameraControl()) {
                                                            if (Sniper2_FrontEnd_InGame::IsPauseMenuOpen(false)) {
                                                                pxCurrentInfoPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                                                            }
                                                            // unrec +0x01BF: jmp 0x170bd7b

                                                            pxCurrentInfoPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;



                                                            pxCurrentInfoPrompt = pxCurrentInfoPrompt->m_pxNextPrompt;
                                                            // unrec +0x01D4: jmp 0x170bcb2

                                                            return;



                                                            AsuraAssert_CheckForInitialise();
                                                            if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
                                                                if (Asura_AssertFired("c:\\sourcecode\\asura_root\\project\\sniperv2\\game\\independent\\actor\\sniper2_actor_hudprompthandler.cpp", 1383 + 78, "0", "Trying to remove an invalid action prompt type.", &ucIgnore)) {
                                                                    __debugbreak();
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1465
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::RemoveTutorialPrompt is line 1468, but line 1480 is the first free one
// match: 0x0170BE80
// Sniper2_Actor_HUDPromptHandler::RemoveTutorialPrompt
void Sniper2_Actor_HUDPromptHandler::RemoveTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID)
{
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {
        if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID == eID) {
            Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
        }
        if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID == eID) {
            Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
            Sniper2_Actor_HUDPromptHandler::s_bDisplayPriorityPrompt = false;
        }
    }
} // pdbx: the closing brace's line entry is line 1485
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::IsPromptActive is line 1488, but line 1495 is the first free one
// match: 0x0170BF30
// Sniper2_Actor_HUDPromptHandler::IsPromptActive
bool Sniper2_Actor_HUDPromptHandler::IsPromptActive(SNIPER2_HUD_PROMPT_ID eID)
{
    Sniper2_Actor_HUDPromptHandler::HUD_Prompt *pxCurrentPrompt;
    if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL && eID != HP_ID_NUM_PROMPT_IDS) {
        pxCurrentPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfActionPromptList;
        while (pxCurrentPrompt != NULL) {
            if (pxCurrentPrompt->m_eID == eID) {
                return true;
            }
            pxCurrentPrompt = pxCurrentPrompt->m_pxNextPrompt;
        }
        pxCurrentPrompt = Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxHeadOfInfoPromptList;
        while (pxCurrentPrompt != NULL) {
            if (pxCurrentPrompt->m_eID == eID) {
                return true;
            }
            pxCurrentPrompt = pxCurrentPrompt->m_pxNextPrompt;
        }
        if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID == eID) {
            return true;
        }


        if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID == eID) {

            return true;
        }
    }

    return false;
}
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::CanAddCodeControlledTutorialPrompt is line 1532, but line 1529 is the first free one
// match: 0x0170C040
// stop: incomplete: lifted draft has unrecovered control flow or missing statements
bool Sniper2_Actor_HUDPromptHandler::CanAddCodeControlledTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID)
{

    if (!Sniper2_Game::IsPlayingTutorial()) {
        if (!Sniper2_Actor_HUDPromptHandler::IsPromptActive(eID) && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler != NULL) {

            if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL) {
                if (Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID == HP_ID_NUM_PROMPT_IDS) {
                    if (Sniper2_Actor_HUDPromptHandler::IsPendingCodeControlledTutorialPrompt(eID)) {

                        return true;
                    }
                }


            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1549
// pdbx: overlap: the first line entry of Sniper2_Actor_HUDPromptHandler::IsPendingCodeControlledTutorialPrompt is line 1552, but line 1552 is the first free one
// match: 0x0170C100
// Sniper2_Actor_HUDPromptHandler::IsPendingCodeControlledTutorialPrompt
bool Sniper2_Actor_HUDPromptHandler::IsPendingCodeControlledTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID)
{
    if (Sniper2_Settings::GetPlayerProfile().TutorialsEnabled()) {
        if (!Sniper2_Settings::GetPlayerProfile().HasTutorialBeenDisplayed(eID)) {
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1559

// pdbx: globals the PDB places in Sniper2_Actor_HUDPromptHandler.obj (their lines are not recorded):
//   0x01A07510  const unsigned int auSNIPER2_BLUEPRINT_NAME_PROMPTS[64];
//   0x01A07610  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x01A07614  const unsigned int auSNIPER2_CODE_CONTROLED_PROMPT_STRINGS[9];
//   0x01A07638  const float LargeFloat;
//   0x01A0763C  const float Pi;
//   0x01A07640  const float fSQRT_2;
//   0x01A3944C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A39450  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A39454  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A39458  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A3945C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A39460  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A39464  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A39468  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A3946C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A39470  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A39474  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A39478  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A3947C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A39480  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A39484  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A39488  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A3948C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A39490  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A39494  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A39498  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A3949C  SNIPER2_HUD_PROMPT_ID g_uPreviousItemPromptID;
//   0x01E67DC8  Sniper2_Actor_HUDPromptHandler *Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler;
//   0x01E67DCC  bool Sniper2_Actor_HUDPromptHandler::s_bDisplayPriorityPrompt;
//   0x01E67DD5  unsigned char ucIgnore;
//   0x01E67DD6  unsigned char ucIgnore;
//   0x01E67DD8  const float Deg90;
//   0x01E67DDC  const float fONE_OVER_SQRT_2;

// pdbx: functions the PDB places in Sniper2_Actor_HUDPromptHandler.obj whose lines are in other files (or that have none):
//   0x018F2550  Asura_Maths::`dynamic initializer for 'Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x018F25A0  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x01709560  Sniper2_Actor_HUDHandler::IsDisplayingWeaponsAndAmmo  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_hudhandler.h:350
//   0x0170C180  Sniper2_PlayerProfile::HasTutorialBeenDisplayed  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\profile\sniper2_playerprofile.h:97
//   0x0170AAB0  Sniper2_PlayerProfile::SetTutorialDisplayed  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\profile\sniper2_playerprofile.h:98
//   0x0170C1E0  Sniper2_GeneralGameSettings::HasTutorialBeenDisplayed  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\profile\sniper2_playerprofile_game.h:62
//   0x0170AB10  Sniper2_GeneralGameSettings::SetTutorialDisplayed  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\profile\sniper2_playerprofile_game.h:74
//   0x0170A0A0  Sniper2_ClientEntity_Pickup::GetInfoPromptTextPage  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\pickup\sniper2_cliententity_pickup.h:68
//   0x0170A0E0  Sniper2_ClientEntity_Pickup::GetInfoPromptTextID  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\physicalobject\pickup\sniper2_cliententity_pickup.h:69
//   0x01709BE0  Sniper2_Actor_HUDPromptHandler::`scalar deleting destructor'  (no line entries)
