#include "Actor/Sniper2_Actor_HUDPromptHandler.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Pickup/Sniper2_ClientEntity_Pickup.h"
#include "Frontend/Sniper2_FrontEnd_InGame.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Render.h"

// data: 0x01A07510
const unsigned int auSNIPER2_BLUEPRINT_NAME_PROMPTS[HP_ID_NUM_PROMPT_IDS] = {
    0xACE432A5, 0x24AF86CA, 0x8F3063F9, 0x11D7B5A9, 0x039E4849, 0x4C4D2029, 0xAAFD5DBF, 0x1FC2B30A,
    0x2D16FD5F, 0xD783777C, 0x96E95D82, 0xD4A3CC2A, 0x66A58A3C, 0xCD98D852, 0xA20B2811, 0x13645DD0,
    0x48AD8A2E, 0xD826AF04, 0x0BA35D92, 0x4B05B6EC, 0xBD456B99, 0x5E62EC1A, 0x7C971BEB, 0x7A869234,
    0xFD05149D, 0xBA30BB2E, 0x17F9EAC0, 0x266D4BD4, 0x86C5BC27, 0xF2F23464, 0x2A225C53, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xDBA3B156, 0xF61DD282,
    0x3104A329, 0x3EF4CD24, 0x572ADCA9, 0x2E60FD6A, 0x8230C13D, 0xAF0DA928, 0xBDEC685D, 0x5708C3F9,
    0xAA5B200A, 0x5094C2A0, 0x3A4AA014, 0x3A4AA014, 0x3A4AA014, 0x3A4AA014, 0x3A4AA014, 0xE216845A,
};
// data: 0x01A07614
const unsigned int auSNIPER2_CODE_CONTROLED_PROMPT_STRINGS[HP_ID_MAX_CODE_CONTROLLED_PROMPTS] = {
    0x26700571, 0xED1B826C, 0x359BEA9D, 0x1903E642, 0x42CCA81A, 0x6C863EA7, 0x00000000, 0x00000000,
    0x00000000,
};
// data: 0x01A3949C
static SNIPER2_HUD_PROMPT_ID g_uPreviousItemPromptID = HP_ID_NUM_PROMPT_IDS;
// data: 0x01E67DC8
Sniper2_Actor_HUDPromptHandler *Sniper2_Actor_HUDPromptHandler::s_pxPromptHandler = NULL;
// data: 0x01E67DCC
bool Sniper2_Actor_HUDPromptHandler::s_bDisplayPriorityPrompt = false;




























// match: 0x01708870
Sniper2_Actor_HUDPromptHandler::Sniper2_Actor_HUDPromptHandler() : m_uActionPromptCount(0), m_uInfoPromptCount(0), m_uMaxActionPromptCount(0), m_fAmmoPromptDisplayTime(0.0f), m_fSkipCutsceneDisplayTime(0.0f), m_fTutorialPromptDisplayTime(0.0f), m_pxHeadOfActionPromptList(NULL), m_pxTailOfActionPromptList(NULL), m_pxHeadOfInfoPromptList(NULL), m_pxTailOfInfoPromptList(NULL), m_pxCurrentTutorialPrompt(NULL), m_pxCurrentPriorityTutorialPrompt(NULL)
{

}
// match: 0x01708960
Sniper2_Actor_HUDPromptHandler::~Sniper2_Actor_HUDPromptHandler()
{

    HUD_Prompt *pxCurrentPrompt = m_pxHeadOfActionPromptList;
    HUD_Prompt *pxNextPrompt = NULL;

    while (pxCurrentPrompt != NULL)
    {
        pxNextPrompt = pxCurrentPrompt->m_pxNextPrompt;

        delete pxCurrentPrompt;
        pxCurrentPrompt = pxNextPrompt;
    }

    m_pxHeadOfActionPromptList = NULL;
    m_pxTailOfActionPromptList = NULL;


    pxCurrentPrompt = m_pxHeadOfInfoPromptList;
    pxNextPrompt = NULL;

    while (pxCurrentPrompt != NULL)
    {
        pxNextPrompt = pxCurrentPrompt->m_pxNextPrompt;

        delete pxCurrentPrompt;
        pxCurrentPrompt = pxNextPrompt;
    }

    m_pxHeadOfInfoPromptList = NULL;
    m_pxTailOfInfoPromptList = NULL;


    if (m_pxCurrentTutorialPrompt != NULL)
    {
        delete m_pxCurrentTutorialPrompt;
        m_pxCurrentTutorialPrompt = NULL;
    }

    if (m_pxCurrentPriorityTutorialPrompt != NULL)
    {
        delete m_pxCurrentPriorityTutorialPrompt;
        m_pxCurrentPriorityTutorialPrompt = NULL;
    }
}
// match: 0x01708AF0
Sniper2_Actor_HUDPromptHandler &Sniper2_Actor_HUDPromptHandler::Create()
{
    if (s_pxPromptHandler == NULL)
    {
        s_pxPromptHandler = new Sniper2_Actor_HUDPromptHandler;

        s_pxPromptHandler->InitialseFromBlueprint();


        Reset();
    }

    return *s_pxPromptHandler;
}
// match: 0x01708BC0
void Sniper2_Actor_HUDPromptHandler::AddVars()
{
    Asura_CommandConsole::AddVar(L"Sniper2.HUDPrompt.DisplayPriorityTutorialPrompt", &s_bDisplayPriorityPrompt);
}
// match: 0x01708C20
void Sniper2_Actor_HUDPromptHandler::AddCmds()
{
    Asura_CommandConsole::AddCmd(L"Sniper2.HUDPrompt.RenderActionPrompt", ConsoleCmd_RenderActionPrompt);
    Asura_CommandConsole::AddCmd(L"Sniper2.HUDPrompt.RenderInfoPrompt", ConsoleCmd_RenderInfoPrompt);
    Asura_CommandConsole::AddCmd(L"Sniper2.HUDPrompt.RenderTutorialPrompt", ConsoleCmd_RenderTutorialPrompt);
    Asura_CommandConsole::AddCmd(L"Sniper2.HUDPrompt.RenderPriorityTutorialPrompt", ConsoleCmd_RenderPriorityTutorialPrompt);
}
// match: 0x01708CC0
const wchar_t *Sniper2_Actor_HUDPromptHandler::GetWeaponNameFromWeaponPrompt(const HUD_Weapon_Prompt &xWeaponPrompt)
{
    return GetStringFromBlueprint(0x9372777F, xWeaponPrompt.m_uWeaponsHash);
}
// match: 0x01708D20
const wchar_t *Sniper2_Actor_HUDPromptHandler::GetItemNameFromItemPrompt(const HUD_Ammo_Prompt &xAmmoPrompt)
{
    return GetStringFromBlueprint(0x2D6282F8, xAmmoPrompt.m_uWeaponsHash);
}
// match: 0x01708D80
const wchar_t *Sniper2_Actor_HUDPromptHandler::GetStringFromBlueprint(unsigned int uBlueprintType, unsigned int uBlueprintId)
{
    const wchar_t *szName = NULL;
    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uBlueprintType, uBlueprintId);
    if (pxBlueprint != NULL)
    {
        Asura_String xStringTable = pxBlueprint->GetParameterAsString(0xA7193E5D, NULL);
        unsigned int uStringTable = xStringTable.GetHash();
        unsigned int uVisibleName = pxBlueprint->GetParameterAsHash(0x7D3E1FD, 0);

        if (Asura_HashedLocalisedText::IsValidString(uStringTable, uVisibleName))
        {
            szName = Asura_HashedLocalisedText::GetString(uStringTable, uVisibleName);
        }

        if (szName != NULL)
        {
            return szName;
        }
        else
        {
            ASURA_ASSERT(0, "Failed to located string from weapon prompt");
        }
    }
    else
    {
        ASURA_ASSERT(0, "Failed to located weapon blueprint for weapon prompt");
    }

    return NULL;
}
// match: 0x01708FA0
bool Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderTutorialPrompt(int iValue, bool bInterrogate, bool bHelp)
{
    if (bHelp) { return true; }




    if (s_pxPromptHandler != NULL && s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_szString != NULL && s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID < HP_ID_NUM_PROMPT_IDS)
    {
        Asura_CommandConsole::PrintRaw(s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_szString);
        return true;
    }

    Asura_CommandConsole::PrintRaw(L"");
    return false;
}
// match: 0x01709060
bool Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderPriorityTutorialPrompt(int iValue, bool bInterrogate, bool bHelp)
{
    if (bHelp) { return true; }




    if (s_pxPromptHandler != NULL && s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL && s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_szString != NULL && s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID < HP_ID_NUM_PROMPT_IDS)
    {
        Asura_CommandConsole::PrintRaw(s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_szString);
        return true;
    }

    Asura_CommandConsole::PrintRaw(L"");
    return false;
}
// match: 0x01709120
bool Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderActionPrompt(int iValue, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) { return true; }

    if (s_pxPromptHandler != NULL)
    {
        const HUD_Prompt *pxCurrentPrompt = s_pxPromptHandler->m_pxHeadOfActionPromptList;

        if (pxCurrentPrompt != NULL)
        {


            for (int i = 0; pxCurrentPrompt != NULL && (i < iValue || pxCurrentPrompt->m_eID >= HP_ID_NUM_PROMPT_IDS); )
            {
                if (pxCurrentPrompt->m_eID < HP_ID_NUM_PROMPT_IDS)
                {
                    ++i;
                }
                pxCurrentPrompt = pxCurrentPrompt->m_pxNextPrompt;
            }


            if (pxCurrentPrompt != NULL)
            {
                switch (pxCurrentPrompt->m_eID)
                {
                case HP_ID_PICKUP_WEAPON:
                {
                    const HUD_Weapon_Prompt *pxAmmoPrompt = static_cast<const HUD_Weapon_Prompt *>(pxCurrentPrompt);

                    const wchar_t *szWeaponName = GetWeaponNameFromWeaponPrompt(*pxAmmoPrompt);
                    if (szWeaponName != NULL)
                    {
                        Asura_CommandConsole::Printf(pxAmmoPrompt->m_szString, szWeaponName);
                        return true;
                    }

                    break;
                }
                case HP_ID_USE_CRATE:
                {
                    const HUD_Ammo_Prompt *pxAmmoPrompt = static_cast<const HUD_Ammo_Prompt *>(pxCurrentPrompt);

                    const wchar_t *szWeaponName = GetWeaponNameFromWeaponPrompt(*pxAmmoPrompt);
                    if (szWeaponName != NULL)
                    {
                        Asura_CommandConsole::Printf(pxAmmoPrompt->m_szString, szWeaponName);
                        return true;
                    }

                    break;
                }
                default:
                {
                    Asura_CommandConsole::PrintRaw(pxCurrentPrompt->m_szString != NULL ? pxCurrentPrompt->m_szString : L"");

                    return true;
                }
                }
            }
        }
    }

    return false;
}


// match: 0x017092F0
bool Sniper2_Actor_HUDPromptHandler::ConsoleCmd_RenderInfoPrompt(bool bHelp)
{
    if (bHelp) { return true; }

    if (s_pxPromptHandler != NULL)
    {
        const HUD_Prompt *pxCurrentPrompt = s_pxPromptHandler->m_pxHeadOfInfoPromptList;

        if (pxCurrentPrompt != NULL)
        {

            while (pxCurrentPrompt != NULL && pxCurrentPrompt->m_eID >= HP_ID_NUM_PROMPT_IDS)
            {
                pxCurrentPrompt = pxCurrentPrompt->m_pxNextPrompt;
            }
        }

        if (pxCurrentPrompt != NULL)
        {
            if (!Sniper2_Actor_HUDHandler::IsDisplayingWeaponsAndAmmo())
            {
                Sniper2_Actor_HUDHandler::DisplayWeaponsAndAmmo();
            }

            switch (pxCurrentPrompt->m_eID)
            {
            case HP_ID_PICKUP_AMMO:
            {
                const HUD_Ammo_Prompt *pxAmmoPrompt = static_cast<const HUD_Ammo_Prompt *>(pxCurrentPrompt);

                const wchar_t *szWeaponName = GetWeaponNameFromWeaponPrompt(*pxAmmoPrompt);
                if (szWeaponName != NULL)
                {
                    Asura_CommandConsole::Printf(pxAmmoPrompt->m_szString, pxAmmoPrompt->m_uAmmoQuantity, szWeaponName);
                    return true;
                }

                break;
            }
            case HP_ID_PICKUP_AMMO_FULL:
            {
                const HUD_Ammo_Prompt *pxAmmoPrompt = static_cast<const HUD_Ammo_Prompt *>(pxCurrentPrompt);

                const wchar_t *szWeaponName = GetWeaponNameFromWeaponPrompt(*pxAmmoPrompt);
                if (szWeaponName != NULL)
                {
                    Asura_CommandConsole::Printf(pxAmmoPrompt->m_szString, szWeaponName);
                    return true;
                }

                break;
            }
            case HP_ID_PICKUP_ITEM_1:
            case HP_ID_PICKUP_ITEM_2:
            case HP_ID_PICKUP_ITEM_3:
            case HP_ID_PICKUP_ITEM_4:
            case HP_ID_PICKUP_ITEM_5:
            {

                const HUD_Ammo_Prompt *pxAmmoPrompt = static_cast<const HUD_Ammo_Prompt *>(pxCurrentPrompt);

                if (g_uPreviousItemPromptID != pxAmmoPrompt->m_eID)
                {
                    g_uPreviousItemPromptID = pxAmmoPrompt->m_eID;
                    Asura_CommandConsole::PrintRaw(L"");
                    return true;
                }

                const wchar_t *szWeaponName = GetItemNameFromItemPrompt(*pxAmmoPrompt);
                if (szWeaponName != NULL)
                {
                    Asura_CommandConsole::Printf(pxAmmoPrompt->m_szString, pxAmmoPrompt->m_uAmmoQuantity, szWeaponName);
                    return true;
                }

                break;
            }
            default:
            {
                Asura_CommandConsole::PrintRaw(pxCurrentPrompt->m_szString);
                return true;
            }
            }
        }
    }

    Asura_CommandConsole::Printf(L"");
    return false;
}
// match: 0x017095B0
void Sniper2_Actor_HUDPromptHandler::InitialseFromBlueprint()
{
    const Asura_Blueprint *pxHUDBP = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, 0x94FD5E8F);
    ASURA_ASSERT(pxHUDBP, "Cannot access HUD BP when HUDHandler is contructed.");
    if (pxHUDBP != NULL)
    {
        m_fAmmoPromptDisplayTime = pxHUDBP->GetParameterAsFloat(0x44D38D30, 3.0f);
        m_fTutorialPromptDisplayTime = pxHUDBP->GetParameterAsFloat(0xC59536A0, 3.0f);
        m_fSkipCutsceneDisplayTime = pxHUDBP->GetParameterAsFloat(0x71CB239, 3.0f);
        m_uMaxActionPromptCount = pxHUDBP->GetParameterAsUInt(0xF19A8EBF, 3);
    }
}
// match: 0x01709700
bool Sniper2_Actor_HUDPromptHandler::CanRenderPromptForMove(unsigned int uMoveType)
{

    Sniper2_Actor_InputHandler::INPUT_MAPPINGS uMapping = Sniper2_Actor_InputHandler::NUM_INPUT_MAPPINGS;
    switch (uMoveType)
    {
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_VAULT:
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_MANTLEON:
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_CLIMB_UP:
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_BIG_CLIMB:
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_MOUNT:
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_DISMOUNT:
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_STEALTH_KILL:


        uMapping = Sniper2_Actor_InputHandler::CONTEXT_MOVES;
        break;

    case Sniper2_Actor_MoveTestsHandler::SNIPER2_ENTER_COVER:
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_EXIT_COVER:


        uMapping = Sniper2_Actor_InputHandler::ENTER_EXIT_COVER;
        break;

    case Sniper2_Actor_MoveTestsHandler::SNIPER2_COVER_EMERGE:

        uMapping = Sniper2_Actor_InputHandler::ADS_OR_SCOPE;
        break;

    case Sniper2_Actor_MoveTestsHandler::SNIPER2_RESUSCITATE:

        uMapping = Sniper2_Actor_InputHandler::INTERACT;
        break;

    case Sniper2_Actor_MoveTestsHandler::SNIPER2_GRAB_BODY:
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_DROP_BODY:


        uMapping = Sniper2_Actor_InputHandler::CARRY_CORPSE;

        break;

    default:

        return false;

    }

    return IsControlEnabled(uMapping);
}
// match: 0x01709820
SNIPER2_HUD_PROMPT_ID Sniper2_Actor_HUDPromptHandler::GetPromptIDFromMove(unsigned int uMoveType)
{

    switch (uMoveType)
    {
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_VAULT:
    {
        return HP_ID_VAULT;
    }
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_MANTLEON:
    {
        return HP_ID_MANTLE;
    }
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_CLIMB_UP:
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_BIG_CLIMB:
    {

        return HP_ID_CLIMB;
    }
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_DROP_BODY:
    {
        return HP_ID_DROP_BODY;
    }
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_GRAB_BODY:
    {
        return HP_ID_PICKUP_BODY;
    }
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_STEALTH_KILL:
    {
        return HP_ID_STEALTH_KILL;
    }
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_MOUNT:
    {
        return HP_ID_USE_TURRET;
    }
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_DISMOUNT:
    {
        return HP_ID_DISMOUNT_TURRET;
    }
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_RESUSCITATE:
    {
        return HP_ID_RESUSCITATE_BUDDY;
    }
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_EXIT_COVER:
    {
        return HP_ID_EXIT_COVER;
    }
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_COVER_EMERGE:
    {
        return HP_ID_EMERGE_COVER;
    }
    case Sniper2_Actor_MoveTestsHandler::SNIPER2_ENTER_COVER:
    {
        return HP_ID_COVER;
    }
    default:
    {
        return HP_ID_NUM_PROMPT_IDS;
    }
    }
}
// match: 0x01709960
bool Sniper2_Actor_HUDPromptHandler::CanRenderPromptForButtonPress(unsigned int uKeyID)
{

    switch (uKeyID)
    {
    case Sniper2_Actor_InputHandler::ZOOM_IO:
    case Sniper2_Actor_InputHandler::ADS_OR_SCOPE:
    case Sniper2_Actor_InputHandler::PRIMARY_ATTACK:
    case Sniper2_Actor_InputHandler::PRIMARY_ATTACK_ONPRESS:
    case Sniper2_Actor_InputHandler::CONTEXT_MOVES:
    case Sniper2_Actor_InputHandler::INTERACT:
    case Sniper2_Actor_InputHandler::PICKUP:
    case Sniper2_Actor_InputHandler::SEARCH:
    {

        return IsControlEnabled(uKeyID);
    }
    default:
    {
        return false;
    }
    }
}
// match: 0x01709A40
void Sniper2_Actor_HUDPromptHandler::Reset()
{
    if (s_pxPromptHandler != NULL)
    {
        s_pxPromptHandler->ClearActionPromptList();
        s_pxPromptHandler->ClearInfoPromptList();

        if (s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL)
        {
            delete s_pxPromptHandler->m_pxCurrentTutorialPrompt;
            s_pxPromptHandler->m_pxCurrentTutorialPrompt = NULL;
        }

        if (s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL)
        {
            delete s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt;
            s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt = NULL;
        }
    }

    s_bDisplayPriorityPrompt = false;
}
// match: 0x01709B30
void Sniper2_Actor_HUDPromptHandler::Shutdown()
{
    if (s_pxPromptHandler != NULL)
    {
        delete s_pxPromptHandler;
        s_pxPromptHandler = NULL;
    }
}
// match: 0x01709C50
void Sniper2_Actor_HUDPromptHandler::Update()
{
    if (s_pxPromptHandler != NULL)
    {
        HUD_Tutorial_Prompt *pxCurrentTutorialPrompt = static_cast<HUD_Tutorial_Prompt *>(s_pxPromptHandler->m_pxCurrentTutorialPrompt);
        HUD_Tutorial_Prompt *pxCurrentPriorityTutorialPrompt = static_cast<HUD_Tutorial_Prompt *>(s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt);


        HUD_Prompt *pxCurrentInfoPrompt = s_pxPromptHandler->m_pxHeadOfInfoPromptList;
        while (pxCurrentInfoPrompt != NULL && pxCurrentInfoPrompt->m_eID >= HP_ID_NUM_PROMPT_IDS)
        {
            pxCurrentInfoPrompt = pxCurrentInfoPrompt->m_pxNextPrompt;
        }


        if (pxCurrentInfoPrompt != NULL)
        {



            if ((pxCurrentInfoPrompt->m_eID >= HP_ID_START_OF_AMMO_PICKUP_SLOTS && pxCurrentInfoPrompt->m_eID <= HP_ID_END_OF_AMMO_PICKUP_SLOTS) || (pxCurrentInfoPrompt->m_eID >= HP_ID_PICKUP_ITEM_1 && pxCurrentInfoPrompt->m_eID <= HP_ID_PICKUP_ITEM_5) || pxCurrentInfoPrompt->m_eID == HP_ID_FAILED_CORPSE_SEARCH || pxCurrentInfoPrompt->m_eID == HP_ID_SKIP_CUTSCENE)
            {
                HUD_Timed_Prompt *pxAmmoPrompt = static_cast<HUD_Timed_Prompt *>(pxCurrentInfoPrompt);
                pxAmmoPrompt->m_fDisplayTimer -= Asura_Timers::GetGameTimeSlice();
            }
        }


        if (pxCurrentTutorialPrompt != NULL && pxCurrentTutorialPrompt->m_fDisplayTimer >= 0.0f)
        {
            pxCurrentTutorialPrompt->m_fDisplayTimer -= Asura_Timers::GetGameTimeSlice();

            if (pxCurrentTutorialPrompt->m_fDisplayTimer < 0.0f)
            {
                RemovePrompt(pxCurrentTutorialPrompt->m_eID, ASURA_GUID_UNREGISTERED);
            }
        }

        if (pxCurrentPriorityTutorialPrompt != NULL && pxCurrentPriorityTutorialPrompt->m_fDisplayTimer >= 0.0f)
        {
            pxCurrentPriorityTutorialPrompt->m_fDisplayTimer -= Asura_Timers::GetGameTimeSlice();

            if (pxCurrentPriorityTutorialPrompt->m_fDisplayTimer < 0.0f)
            {
                RemovePrompt(pxCurrentPriorityTutorialPrompt->m_eID, ASURA_GUID_UNREGISTERED);
            }
        }
    }
}
// match: 0x01709E10
void Sniper2_Actor_HUDPromptHandler::AddInfoPromptForAmmo(unsigned int uAmmoQuantity, unsigned int xWeaponBPHash, SNIPER2_HUD_PROMPT_ID eAmmoPromptID, const wchar_t *szString)
{
    if (s_pxPromptHandler != NULL && !IsPromptActive(eAmmoPromptID))
    {
        HUD_Ammo_Prompt *pxPrompt = new HUD_Ammo_Prompt;

        InitDefaultPromptData(*pxPrompt, HP_TYPE_INFO, eAmmoPromptID);


        if (szString != NULL)
        {
            pxPrompt->m_szString = szString;
        }

        pxPrompt->m_uAssociatedEntity = ASURA_GUID_UNREGISTERED;


        pxPrompt->m_uAmmoQuantity = uAmmoQuantity;
        const Asura_Blueprint *pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, xWeaponBPHash);
        if (pxWeaponBP != NULL)
        {
            pxPrompt->m_uWeaponsHash = pxWeaponBP->GetHashID();
        }

        pxPrompt->m_fDisplayTimer = s_pxPromptHandler->m_fAmmoPromptDisplayTime;

        AddPrompt_Internal(*pxPrompt);
    }
}
// match: 0x01709F50
void Sniper2_Actor_HUDPromptHandler::AddInfoPromptForIncompatibleAmmo(const Sniper2_ClientEntity_Pickup *pxAmmoPickup, const wchar_t *szString)
{
    if (s_pxPromptHandler != NULL && !IsPromptActive(HP_ID_PICKUP_AMMO_INCOMPATIBLE))
    {
        HUD_Ammo_Prompt *pxPrompt = new HUD_Ammo_Prompt;

        InitDefaultPromptData(*pxPrompt, HP_TYPE_INFO, HP_ID_PICKUP_AMMO_INCOMPATIBLE);




        if (szString != NULL)
        {
            pxPrompt->m_szString = szString;
        }
        else if (pxAmmoPickup != NULL)
        {
            if (Asura_HashedLocalisedText::IsValidString(pxAmmoPickup->GetInfoPromptTextPage(), pxAmmoPickup->GetInfoPromptTextID()))
            {
                pxPrompt->m_szString = Asura_HashedLocalisedText::GetString(pxAmmoPickup->GetInfoPromptTextPage(), pxAmmoPickup->GetInfoPromptTextID());
            }
        }

        pxPrompt->m_uAssociatedEntity = ASURA_GUID_UNREGISTERED;
        pxPrompt->m_fDisplayTimer = s_pxPromptHandler->m_fAmmoPromptDisplayTime;

        AddPrompt_Internal(*pxPrompt);
    }
}
// match: 0x0170A120
void Sniper2_Actor_HUDPromptHandler::AddInfoPromptForItem(unsigned int uQuantity, unsigned int xItemBPHash, const wchar_t *szString)
{
    SNIPER2_HUD_PROMPT_ID uItemPromptCount = HP_ID_PICKUP_ITEM_1;

    HUD_Prompt *pxPrompt = s_pxPromptHandler->m_pxHeadOfInfoPromptList;
    while (pxPrompt != NULL)
    {
        if (pxPrompt->m_eID >= HP_ID_PICKUP_ITEM_1 && pxPrompt->m_eID <= HP_ID_PICKUP_ITEM_5)
        {
            uItemPromptCount = static_cast<SNIPER2_HUD_PROMPT_ID>(pxPrompt->m_eID + 1);
        }

        pxPrompt = pxPrompt->m_pxNextPrompt;
    }


    if (uItemPromptCount >= HP_ID_PICKUP_ITEM_1 && uItemPromptCount <= HP_ID_PICKUP_ITEM_5)
    {
        AddInfoPromptForItem(uQuantity, uItemPromptCount, xItemBPHash, szString);
    }
}
// match: 0x0170A1E0
void Sniper2_Actor_HUDPromptHandler::AddInfoPromptForItem(unsigned int uQuantity, SNIPER2_HUD_PROMPT_ID uPromptID, unsigned int xItemBPHash, const wchar_t *szString)
{
    if (s_pxPromptHandler != NULL && !IsPromptActive(uPromptID))
    {
        HUD_Ammo_Prompt *pxPrompt = new HUD_Ammo_Prompt;

        InitDefaultPromptData(*pxPrompt, HP_TYPE_INFO, uPromptID);


        if (szString != NULL)
        {
            pxPrompt->m_szString = szString;
        }

        pxPrompt->m_uAssociatedEntity = ASURA_GUID_UNREGISTERED;


        pxPrompt->m_uAmmoQuantity = uQuantity;
        const Asura_Blueprint *pxItemBP = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, xItemBPHash);
        if (pxItemBP != NULL)
        {
            pxPrompt->m_uWeaponsHash = pxItemBP->GetHashID();
        }

        pxPrompt->m_fDisplayTimer = s_pxPromptHandler->m_fAmmoPromptDisplayTime;

        AddPrompt_Internal(*pxPrompt);
    }
}
// match: 0x0170A320
void Sniper2_Actor_HUDPromptHandler::AddInfoPromptForFailedCorpseSearch(const wchar_t *szString)
{
    if (s_pxPromptHandler != NULL && !IsPromptActive(HP_ID_FAILED_CORPSE_SEARCH))
    {
        HUD_Timed_Prompt *pxPrompt = new HUD_Timed_Prompt;

        InitDefaultPromptData(*pxPrompt, HP_TYPE_INFO, HP_ID_FAILED_CORPSE_SEARCH);


        if (szString != NULL)
        {
            pxPrompt->m_szString = szString;
        }

        pxPrompt->m_uAssociatedEntity = ASURA_GUID_UNREGISTERED;

        pxPrompt->m_fDisplayTimer = s_pxPromptHandler->m_fAmmoPromptDisplayTime;

        AddPrompt_Internal(*pxPrompt);
    }
}
// match: 0x0170A410
void Sniper2_Actor_HUDPromptHandler::AddActionPromptForWeaponPickup(unsigned int xWeaponBPHash, unsigned int uAssociatedEntity)
{
    if (s_pxPromptHandler != NULL && !IsPromptActive(HP_ID_PICKUP_WEAPON) && IsControlEnabled(Sniper2_Actor_InputHandler::PICKUP))
    {
        HUD_Weapon_Prompt *pxPrompt = new HUD_Weapon_Prompt;

        InitDefaultPromptData(*pxPrompt, HP_TYPE_ACTION, HP_ID_PICKUP_WEAPON);

        pxPrompt->m_uAssociatedEntity = ASURA_GUID_UNREGISTERED;


        const Asura_Blueprint *pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, xWeaponBPHash);
        if (pxWeaponBP != NULL)
        {
            pxPrompt->m_uWeaponsHash = pxWeaponBP->GetHashID();
        }

        AddPrompt_Internal(*pxPrompt);
    }
}
// match: 0x0170A530
void Sniper2_Actor_HUDPromptHandler::AddInfoPromptForSkipCutscene()
{
    if (s_pxPromptHandler != NULL)
    {
        HUD_Prompt *pxCurrentInfoPrompt = s_pxPromptHandler->m_pxHeadOfInfoPromptList;
        if (pxCurrentInfoPrompt == NULL || pxCurrentInfoPrompt->m_eID >= HP_ID_NUM_PROMPT_IDS)
        {
            HUD_Timed_Prompt *pxPrompt = new HUD_Timed_Prompt;

            InitDefaultPromptData(*pxPrompt, HP_TYPE_INFO, HP_ID_SKIP_CUTSCENE);

            pxPrompt->m_uAssociatedEntity = ASURA_GUID_UNREGISTERED;

            pxPrompt->m_fDisplayTimer = s_pxPromptHandler->m_fSkipCutsceneDisplayTime;

            AddPrompt_Internal(*pxPrompt);
        }
    }
}
// match: 0x0170A610
void Sniper2_Actor_HUDPromptHandler::AddActionPromptForMove(unsigned int uMoveType, const wchar_t *szString, unsigned int uAssociatedEntity)
{
    if (s_pxPromptHandler != NULL && CanRenderPromptForMove(uMoveType))
    {

        SNIPER2_HUD_PROMPT_ID eNewID = GetPromptIDFromMove(uMoveType);
        ASURA_ASSERTF(eNewID != HP_ID_NUM_PROMPT_IDS, "This move type (%u) doesn't have valid HUD prompt. You should really be checking it is valid before trying to add it.", uMoveType);

        if (eNewID < HP_ID_MAX_CODE_CONTROLLED_PROMPTS)
        {
            AddCodeControlledTutorialPrompt(eNewID, uAssociatedEntity);
        }





        if (eNewID != HP_ID_NUM_PROMPT_IDS && (s_pxPromptHandler->m_pxCurrentTutorialPrompt == NULL || s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID != eNewID || s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt == NULL || s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID != eNewID) && eNewID != HP_ID_EXIT_COVER)
        {
            AddPrompt(HP_TYPE_ACTION, eNewID, szString, uAssociatedEntity);
        }
    }
}
// match: 0x0170A7A0
void Sniper2_Actor_HUDPromptHandler::AddActionPromptForAmmoCrate(unsigned int xWeaponBPHash, const wchar_t *szString)
{
    if (s_pxPromptHandler != NULL && !IsPromptActive(HP_ID_USE_CRATE) && IsControlEnabled(Sniper2_Actor_InputHandler::PICKUP))
    {
        HUD_Ammo_Prompt *pxPrompt = new HUD_Ammo_Prompt;

        InitDefaultPromptData(*pxPrompt, HP_TYPE_ACTION, HP_ID_USE_CRATE);


        if (szString != NULL)
        {
            pxPrompt->m_szString = szString;
        }

        pxPrompt->m_uAssociatedEntity = ASURA_GUID_UNREGISTERED;


        const Asura_Blueprint *pxWeaponBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, xWeaponBPHash);
        if (pxWeaponBP != NULL)
        {
            pxPrompt->m_uWeaponsHash = pxWeaponBP->GetHashID();
        }


        pxPrompt->m_uAmmoQuantity = 0;
        pxPrompt->m_fDisplayTimer = 0.0f;

        AddPrompt_Internal(*pxPrompt);
    }
}
// match: 0x0170A8F0
void Sniper2_Actor_HUDPromptHandler::AddMessageControlledTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID, const bool bIsHighPriorityPrompt, const bool bUseTimer, const wchar_t *szString, unsigned int uAssociatedEntity)
{


    if (s_pxPromptHandler != NULL && !IsPromptActive(eID) && Sniper2_Settings::GetPlayerProfile().TutorialsEnabled())
    {
        if (eID >= HP_ID_START_OF_CUSTOM_SLOTS && eID <= HP_ID_END_OF_CUSTOM_SLOTS && szString == NULL)
        {

            ASURA_ASSERTF(0, "Trying to add a custom prompt 'Custom_%u' from a message without any text override.  This prompt will not be added.", eID - HP_ID_START_OF_CUSTOM_SLOTS + 1);

            return;
        }

        HUD_Prompt *pxPrompt = bIsHighPriorityPrompt ? s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt : s_pxPromptHandler->m_pxCurrentTutorialPrompt;
        if (pxPrompt != NULL)
        {

            if (pxPrompt->m_eID < HP_ID_MAX_CODE_CONTROLLED_PROMPTS)
            {
                Sniper2_Settings::GetPlayerProfile().SetTutorialDisplayed(pxPrompt->m_eID, false);
                pxPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
            }
        }

        AddTutorialPrompt(eID, bIsHighPriorityPrompt, bUseTimer, szString, uAssociatedEntity);
    }
}
// match: 0x0170AB70
void Sniper2_Actor_HUDPromptHandler::AddCodeControlledTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID, unsigned int uAssociatedEntity)
{
    if (s_pxPromptHandler != NULL && CanAddCodeControlledTutorialPrompt(eID))
    {

        const wchar_t *szString = NULL;

        if (Asura_HashedLocalisedText::IsValidString(0x33155F, auSNIPER2_CODE_CONTROLED_PROMPT_STRINGS[eID]))
        {
            szString = Asura_HashedLocalisedText::GetString(0x33155F, auSNIPER2_CODE_CONTROLED_PROMPT_STRINGS[eID]);
        }


        Sniper2_Settings::GetPlayerProfile().SetTutorialDisplayed(eID, true);

        AddTutorialPrompt(eID, false, true, szString, uAssociatedEntity);
    }
}
// match: 0x0170AC60
void Sniper2_Actor_HUDPromptHandler::AddTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID, const bool bIsHighPriorityPrompt, const bool bUseTimer, const wchar_t *szString, unsigned int uAssociatedEntity)
{
    if (s_pxPromptHandler != NULL && !IsPromptActive(eID))
    {
        HUD_Tutorial_Prompt *pxPrompt = new HUD_Tutorial_Prompt;
        InitDefaultPromptData(*pxPrompt, HP_TYPE_TUTORIAL, eID);


        if (szString != NULL)
        {
            pxPrompt->m_szString = szString;
        }

        pxPrompt->m_uAssociatedEntity = uAssociatedEntity;
        pxPrompt->m_bHighPriorityPrompt = bIsHighPriorityPrompt;
        pxPrompt->m_fDisplayTimer = bUseTimer ? s_pxPromptHandler->m_fTutorialPromptDisplayTime : -1.0f;


        AddPrompt_Internal(*pxPrompt);


        if (bIsHighPriorityPrompt)
        {
            s_bDisplayPriorityPrompt = true;
        }
    }
}
// match: 0x0170ADB0
bool Sniper2_Actor_HUDPromptHandler::CanAddTutorialPrompt(const bool bIsHighPriorityPrompt)
{
    if (s_pxPromptHandler != NULL)
    {
        if (bIsHighPriorityPrompt)
        {
            if (s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL)
            {
                return s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID == HP_ID_NUM_PROMPT_IDS ? true : false;
            }
        }
        else
        {
            if (s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL)
            {
                return s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID == HP_ID_NUM_PROMPT_IDS ? true : false;
            }
        }


        return true;
    }

    return false;
}
// match: 0x0170AE50
bool Sniper2_Actor_HUDPromptHandler::IsControlEnabled(const unsigned int uControl)
{
    if (uControl < Sniper2_Actor_InputHandler::NUM_INPUT_MAPPINGS)
    {
        const Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_Game_Core::GetPlayerActor();
        if (pxPlayer != NULL && pxPlayer->GetInputHandler() != NULL)
        {
            return pxPlayer->GetInputHandler()->GetIsControlDisabled(uControl) == false;
        }
    }


    return false;
}
// match: 0x0170AEE0
void Sniper2_Actor_HUDPromptHandler::AddPrompt(SNIPER2_HUD_PROMPT_TYPE eType, SNIPER2_HUD_PROMPT_ID eID, const wchar_t *szString, unsigned int uAssociatedEntity)
{
    if (!IsPromptActive(eID))
    {

        HUD_Prompt *pxPrompt = new HUD_Prompt;
        InitDefaultPromptData(*pxPrompt, eType, eID);


        if (szString != NULL)
        {
            pxPrompt->m_szString = szString;
        }

        pxPrompt->m_uAssociatedEntity = uAssociatedEntity;


        AddPrompt_Internal(*pxPrompt);
    }
}
// match: 0x0170AFB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Actor_HUDPromptHandler::AddPrompt_Internal(HUD_Prompt &xNewPrompt) {
    if (s_pxPromptHandler != NULL)
    {

        switch (xNewPrompt.m_eType)
        {
        case HP_TYPE_TUTORIAL:
        {

            const HUD_Tutorial_Prompt &xNewTutorialPrompt = static_cast<const HUD_Tutorial_Prompt &>(xNewPrompt);

            if (xNewTutorialPrompt.m_bHighPriorityPrompt)
            {
                if (s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL)
                {
                    delete s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt;
                    s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt = NULL;
                }

                s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt = &xNewPrompt;
            }
            else
            {
                if (s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL)
                {
                    delete s_pxPromptHandler->m_pxCurrentTutorialPrompt;
                    s_pxPromptHandler->m_pxCurrentTutorialPrompt = NULL;
                }

                s_pxPromptHandler->m_pxCurrentTutorialPrompt = &xNewPrompt;
            }

            break;
        }
        case HP_TYPE_ACTION:
        {
            s_pxPromptHandler->CleanActionPromptList();

            if (s_pxPromptHandler->m_pxHeadOfActionPromptList != NULL)
            {

                if (s_pxPromptHandler->m_uActionPromptCount == s_pxPromptHandler->m_uMaxActionPromptCount)
                {

                    HUD_Prompt *pxCurrentPrompt = s_pxPromptHandler->m_pxHeadOfActionPromptList;
                    HUD_Prompt *pxPreviousPrompt = NULL;

                    while (pxCurrentPrompt != NULL && pxCurrentPrompt != s_pxPromptHandler->m_pxTailOfActionPromptList)
                    {
                        pxPreviousPrompt = pxCurrentPrompt;
                        pxCurrentPrompt = pxCurrentPrompt->m_pxNextPrompt;
                    }


                    delete pxCurrentPrompt;
                    s_pxPromptHandler->m_pxTailOfActionPromptList = pxPreviousPrompt;
                    s_pxPromptHandler->m_pxTailOfActionPromptList->m_pxNextPrompt = NULL;
                    s_pxPromptHandler->m_uActionPromptCount--;
                }


                xNewPrompt.m_pxNextPrompt = NULL;
                s_pxPromptHandler->m_pxTailOfActionPromptList->m_pxNextPrompt = &xNewPrompt;
                s_pxPromptHandler->m_pxTailOfActionPromptList = &xNewPrompt;


            }
            else
            {
                s_pxPromptHandler->m_pxHeadOfActionPromptList = &xNewPrompt;
                s_pxPromptHandler->m_pxHeadOfActionPromptList->m_pxNextPrompt = NULL;


                s_pxPromptHandler->m_pxTailOfActionPromptList = s_pxPromptHandler->m_pxHeadOfActionPromptList;
                s_pxPromptHandler->m_pxTailOfActionPromptList->m_pxNextPrompt = NULL;
            }

            s_pxPromptHandler->m_uActionPromptCount++;

            break;
        }
        case HP_TYPE_INFO:
        {
            s_pxPromptHandler->CleanInfoPromptList();

            if (s_pxPromptHandler->m_pxHeadOfInfoPromptList != NULL)
            {

                xNewPrompt.m_pxNextPrompt = NULL;
                s_pxPromptHandler->m_pxTailOfInfoPromptList->m_pxNextPrompt = &xNewPrompt;
                s_pxPromptHandler->m_pxTailOfInfoPromptList = &xNewPrompt;


            }
            else
            {
                s_pxPromptHandler->m_pxHeadOfInfoPromptList = &xNewPrompt;
                s_pxPromptHandler->m_pxHeadOfInfoPromptList->m_pxNextPrompt = NULL;


                s_pxPromptHandler->m_pxTailOfInfoPromptList = s_pxPromptHandler->m_pxHeadOfInfoPromptList;
                s_pxPromptHandler->m_pxTailOfInfoPromptList->m_pxNextPrompt = NULL;
            }

            s_pxPromptHandler->m_uInfoPromptCount++;

            break;
        }
        default:
        {
            ASURA_ASSERT(0, "Trying to add a prompt with an invalid type.");
        }
        }
    }
}
// match: 0x0170B370
void Sniper2_Actor_HUDPromptHandler::InitDefaultPromptData(HUD_Prompt &xPrompt, SNIPER2_HUD_PROMPT_TYPE eType, SNIPER2_HUD_PROMPT_ID eID)
{
    const wchar_t *szPromptString = NULL;
    unsigned int uTextureID = 0;


    if (eID < HP_ID_START_OF_CUSTOM_SLOTS || eID > HP_ID_END_OF_CUSTOM_SLOTS)
    {
        Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, auSNIPER2_BLUEPRINT_NAME_PROMPTS[eID]);
        ASURA_ASSERTF(pxBlueprint, "Cannot locate HUD prompt BP for prompt id '%u'. Either the blueprint needs to be created or this is an invalid prompt id.", eID);
        if (pxBlueprint != NULL)
        {
            unsigned int uTextID = pxBlueprint->GetParameterAsHash(0xCAD56011, 0);
            unsigned int uTextPageID = pxBlueprint->GetParameterAsHash(0xC2260A61, 0);

            if (Asura_HashedLocalisedText::IsValidString(uTextPageID, uTextID))
            {
                szPromptString = Asura_HashedLocalisedText::GetString(uTextPageID, uTextID);
            }

            uTextureID = pxBlueprint->GetParameterAsHash(0xC35D0776, 0);
        }
    }


    xPrompt.m_eID = eID;
    xPrompt.m_eType = eType;
    xPrompt.m_szString = szPromptString;
    xPrompt.m_uTextureHash = uTextureID;
}
// match: 0x0170B520
void Sniper2_Actor_HUDPromptHandler::CleanActionPromptList()
{
    HUD_Prompt *pxCurrentPrompt = m_pxHeadOfActionPromptList;
    HUD_Prompt *pxPreviousPrompt = NULL;
    HUD_Prompt *pxNextPrompt = NULL;

    while (pxCurrentPrompt != NULL)
    {
        pxNextPrompt = pxCurrentPrompt->m_pxNextPrompt;


        if (pxCurrentPrompt->m_eID >= HP_ID_NUM_PROMPT_IDS)
        {



            if (pxPreviousPrompt == NULL)
            {

                m_pxHeadOfActionPromptList = pxCurrentPrompt->m_pxNextPrompt;

                delete pxCurrentPrompt;
                pxCurrentPrompt = NULL;
            }

            else if (pxNextPrompt == NULL)
            {

                if (m_pxHeadOfActionPromptList->m_pxNextPrompt != NULL)
                {

                    m_pxTailOfActionPromptList = pxPreviousPrompt;
                    m_pxTailOfActionPromptList->m_pxNextPrompt = NULL;
                }

                else
                {

                    m_pxHeadOfActionPromptList = NULL;
                    m_pxTailOfActionPromptList = NULL;
                }

                delete pxCurrentPrompt;
            }

            else
            {
                delete pxCurrentPrompt;
                pxCurrentPrompt = NULL;


                pxPreviousPrompt->m_pxNextPrompt = pxNextPrompt;
            }

            m_uActionPromptCount--;
        }


        if (pxCurrentPrompt != NULL)
        {
            pxPreviousPrompt = pxCurrentPrompt;
        }

        pxCurrentPrompt = pxNextPrompt;
    }
}
// match: 0x0170B6C0
void Sniper2_Actor_HUDPromptHandler::CleanInfoPromptList()
{
    HUD_Prompt *pxCurrentPrompt = m_pxHeadOfInfoPromptList;
    HUD_Prompt *pxPreviousPrompt = NULL;
    HUD_Prompt *pxNextPrompt = NULL;

    while (pxCurrentPrompt != NULL)
    {
        pxNextPrompt = pxCurrentPrompt->m_pxNextPrompt;


        if (pxCurrentPrompt->m_eID >= HP_ID_NUM_PROMPT_IDS)
        {



            if (pxPreviousPrompt == NULL)
            {

                m_pxHeadOfInfoPromptList = pxCurrentPrompt->m_pxNextPrompt;

                delete pxCurrentPrompt;
                pxCurrentPrompt = NULL;
            }

            else if (pxNextPrompt == NULL)
            {

                if (m_pxHeadOfInfoPromptList->m_pxNextPrompt != NULL)
                {

                    m_pxTailOfInfoPromptList = pxPreviousPrompt;
                    m_pxTailOfInfoPromptList->m_pxNextPrompt = NULL;
                }

                else
                {

                    m_pxHeadOfInfoPromptList = NULL;
                    m_pxTailOfInfoPromptList = NULL;
                }

                delete pxCurrentPrompt;
            }

            else
            {
                delete pxCurrentPrompt;
                pxCurrentPrompt = NULL;


                pxPreviousPrompt->m_pxNextPrompt = pxNextPrompt;
            }

            m_uInfoPromptCount--;
        }


        if (pxCurrentPrompt != NULL)
        {
            pxPreviousPrompt = pxCurrentPrompt;
        }

        pxCurrentPrompt = pxNextPrompt;
    }
}
// match: 0x0170B860
void Sniper2_Actor_HUDPromptHandler::ClearActionPromptList()
{
    HUD_Prompt *pxCurrentPrompt = m_pxHeadOfActionPromptList;
    HUD_Prompt *pxNextPrompt = NULL;

    while (pxCurrentPrompt != NULL)
    {
        pxNextPrompt = pxCurrentPrompt->m_pxNextPrompt;

        delete pxCurrentPrompt;
        pxCurrentPrompt = pxNextPrompt;
    }

    m_pxHeadOfActionPromptList = NULL;
    m_pxTailOfActionPromptList = NULL;


    m_uActionPromptCount = 0;
}
// match: 0x0170B920
void Sniper2_Actor_HUDPromptHandler::ClearInfoPromptList()
{
    HUD_Prompt *pxCurrentPrompt = m_pxHeadOfInfoPromptList;
    HUD_Prompt *pxNextPrompt = NULL;

    while (pxCurrentPrompt != NULL)
    {
        pxNextPrompt = pxCurrentPrompt->m_pxNextPrompt;

        delete pxCurrentPrompt;
        pxCurrentPrompt = pxNextPrompt;
    }

    m_pxHeadOfInfoPromptList = NULL;
    m_pxTailOfInfoPromptList = NULL;


    m_uInfoPromptCount = 0;
}
// match: 0x0170B9E0
void Sniper2_Actor_HUDPromptHandler::RemovePrompt(SNIPER2_HUD_PROMPT_ID eID, unsigned int uAssociatedEntity)
{
    if (s_pxPromptHandler != NULL && eID < HP_ID_NUM_PROMPT_IDS)
    {


        if (s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID == eID)
        {



            if (uAssociatedEntity == ASURA_GUID_UNREGISTERED || uAssociatedEntity == s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_uAssociatedEntity)
            {
                s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
            }


        }
        else if (s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL && s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID == eID)
        {



            if (uAssociatedEntity == ASURA_GUID_UNREGISTERED || uAssociatedEntity == s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_uAssociatedEntity)
            {
                s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;


                s_bDisplayPriorityPrompt = false;
            }
        }
        else
        {

            HUD_Prompt *pxCurrentActionPrompt = s_pxPromptHandler->m_pxHeadOfActionPromptList;

            while (pxCurrentActionPrompt != NULL && pxCurrentActionPrompt->m_eID != eID)
            {
                pxCurrentActionPrompt = pxCurrentActionPrompt->m_pxNextPrompt;
            }


            if (pxCurrentActionPrompt != NULL)
            {

                if (uAssociatedEntity == ASURA_GUID_UNREGISTERED || uAssociatedEntity == pxCurrentActionPrompt->m_uAssociatedEntity)
                {
                    pxCurrentActionPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                }
            }
            else
            {

                HUD_Prompt *pxCurrentInfoPrompt = s_pxPromptHandler->m_pxHeadOfInfoPromptList;

                while (pxCurrentInfoPrompt != NULL && pxCurrentInfoPrompt->m_eID != eID)
                {
                    pxCurrentInfoPrompt = pxCurrentInfoPrompt->m_pxNextPrompt;
                }


                if (pxCurrentInfoPrompt != NULL)
                {

                    if (uAssociatedEntity == ASURA_GUID_UNREGISTERED || uAssociatedEntity == pxCurrentInfoPrompt->m_uAssociatedEntity)
                    {
                        pxCurrentInfoPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                    }
                }
            }
        }
    }
}
// match: 0x0170BBB0
void Sniper2_Actor_HUDPromptHandler::RemovePromptByType(SNIPER2_HUD_PROMPT_TYPE eType)
{
    if (s_pxPromptHandler != NULL)
    {
        switch (eType)
        {
        case HP_TYPE_TUTORIAL:
        {
            if (s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_uAssociatedEntity == ASURA_GUID_UNREGISTERED)
            {
                s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;

                return;
            }

            if (s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL && s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_uAssociatedEntity == ASURA_GUID_UNREGISTERED)
            {
                s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
            }

            break;
        }

        case HP_TYPE_ACTION:
        {
            HUD_Prompt *pxCurrentPrompt = s_pxPromptHandler->m_pxHeadOfActionPromptList;
            while (pxCurrentPrompt != NULL)
            {
                if (pxCurrentPrompt->m_uAssociatedEntity == ASURA_GUID_UNREGISTERED && pxCurrentPrompt->m_eType == HP_TYPE_ACTION)
                {
                    pxCurrentPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                }

                pxCurrentPrompt = pxCurrentPrompt->m_pxNextPrompt;
            }

            break;
        }
        case HP_TYPE_INFO:
        {
            HUD_Prompt *pxCurrentInfoPrompt = s_pxPromptHandler->m_pxHeadOfInfoPromptList;
            while (pxCurrentInfoPrompt != NULL)
            {
                if (pxCurrentInfoPrompt->m_eType == HP_TYPE_INFO && pxCurrentInfoPrompt->m_uAssociatedEntity == ASURA_GUID_UNREGISTERED)
                {



                    if ((pxCurrentInfoPrompt->m_eID >= HP_ID_START_OF_AMMO_PICKUP_SLOTS && pxCurrentInfoPrompt->m_eID <= HP_ID_END_OF_AMMO_PICKUP_SLOTS) || (pxCurrentInfoPrompt->m_eID >= HP_ID_PICKUP_ITEM_1 && pxCurrentInfoPrompt->m_eID <= HP_ID_PICKUP_ITEM_5) || pxCurrentInfoPrompt->m_eID == HP_ID_FAILED_CORPSE_SEARCH)
                    {
                        HUD_Timed_Prompt *pxAmmoPrompt = static_cast<HUD_Timed_Prompt *>(pxCurrentInfoPrompt);

                        if (pxAmmoPrompt->m_fDisplayTimer < 0.0f)
                        {
                            pxCurrentInfoPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                        }
                    }
                    else if (pxCurrentInfoPrompt->m_eID == HP_ID_SKIP_CUTSCENE)
                    {
                        HUD_Timed_Prompt *pxCutscenePrompt = static_cast<HUD_Timed_Prompt *>(pxCurrentInfoPrompt);

                        if (pxCutscenePrompt->m_fDisplayTimer < 0.0f || !Asura_Render::GetCutsceneHasCameraControl() || Sniper2_FrontEnd_InGame::IsPauseMenuOpen(false))
                        {
                            pxCurrentInfoPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                        }
                    }
                    else
                    {
                        pxCurrentInfoPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
                    }
                }

                pxCurrentInfoPrompt = pxCurrentInfoPrompt->m_pxNextPrompt;
            }

            break;
        }
        default:
        {
            ASURA_ASSERT(0, "Trying to remove an invalid action prompt type.");
        }
        }
    }
}
// match: 0x0170BE80
void Sniper2_Actor_HUDPromptHandler::RemoveTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID)
{
    if (s_pxPromptHandler != NULL)
    {

        if (s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID == eID)
        {
            s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;
        }


        if (s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL && s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID == eID)
        {
            s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID = HP_ID_NUM_PROMPT_IDS;

            s_bDisplayPriorityPrompt = false;
        }
    }
}
// match: 0x0170BF30
bool Sniper2_Actor_HUDPromptHandler::IsPromptActive(SNIPER2_HUD_PROMPT_ID eID)
{
    if (s_pxPromptHandler != NULL && eID != HP_ID_NUM_PROMPT_IDS)
    {
        HUD_Prompt *pxCurrentPrompt = s_pxPromptHandler->m_pxHeadOfActionPromptList;

        while (pxCurrentPrompt != NULL)
        {
            if (pxCurrentPrompt->m_eID == eID)
            {
                return true;
            }

            pxCurrentPrompt = pxCurrentPrompt->m_pxNextPrompt;
        }

        pxCurrentPrompt = s_pxPromptHandler->m_pxHeadOfInfoPromptList;

        while (pxCurrentPrompt != NULL)
        {
            if (pxCurrentPrompt->m_eID == eID)
            {
                return true;
            }

            pxCurrentPrompt = pxCurrentPrompt->m_pxNextPrompt;
        }


        if (s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID == eID)
        {
            return true;
        }


        if (s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt != NULL && s_pxPromptHandler->m_pxCurrentPriorityTutorialPrompt->m_eID == eID)
        {
            return true;
        }
    }

    return false;
}
// match: 0x0170C040
bool Sniper2_Actor_HUDPromptHandler::CanAddCodeControlledTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID)
{



    if (!Sniper2_Game::IsPlayingTutorial() && !IsPromptActive(eID) && s_pxPromptHandler != NULL)
    {

        if (s_pxPromptHandler->m_pxCurrentTutorialPrompt == NULL || (s_pxPromptHandler->m_pxCurrentTutorialPrompt != NULL && s_pxPromptHandler->m_pxCurrentTutorialPrompt->m_eID == HP_ID_NUM_PROMPT_IDS))
        {
            if (IsPendingCodeControlledTutorialPrompt(eID))
            {
                return true;
            }
        }
    }

    return false;
}
// match: 0x0170C100
bool Sniper2_Actor_HUDPromptHandler::IsPendingCodeControlledTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID)
{
    if (Sniper2_Settings::GetPlayerProfile().TutorialsEnabled() && !Sniper2_Settings::GetPlayerProfile().HasTutorialBeenDisplayed(eID))
    {
        return true;
    }

    return false;
}
