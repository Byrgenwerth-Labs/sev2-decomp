#include "FrontEnd/Sniper2_Frontend_MapAndObjectives.h"

#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Actor/Sniper2_Actor_Map.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Entity/Objective/Asura_ClientEntity_Objective.h"
#include "Interface/Asura_CommandConsole.h"

















// match: 0x0166A3A0
void Sniper2_FrontEnd_MapAndObjectives::AddConsoleCmds()
{
    Asura_CommandConsole::AddCmd(L"Frontend.MapAndObjectives.OnInit", Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"Frontend.MapAndObjectives.OnUpdate", Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"Frontend.MapAndObjectives.OnDeInit", Cmd_OnDeInit);

    Asura_CommandConsole::AddCmd(L"Frontend.MapAndObjectives.RenderMap", Cmd_RenderMap);
    Asura_CommandConsole::AddCmd(L"Frontend.MapAndObjectives.CanRenderReadyObjective", Cmd_CanRenderReadyObjective);
    Asura_CommandConsole::AddCmd(L"Frontend.MapAndObjectives.CanRenderPendingObjective", Cmd_CanRenderPendingObjective);
    Asura_CommandConsole::AddCmd(L"Frontend.MapAndObjectives.CanRenderCompleteObjective", Cmd_CanRenderCompleteObjective);
    Asura_CommandConsole::AddCmd(L"Frontend.MapAndObjectives.RenderObjective", Cmd_RenderObjectiveText);

    Sniper2_Actor_Map::AddCmds();
}
// match: 0x0166A4A0
void Sniper2_FrontEnd_MapAndObjectives::AddConsoleVars()
{
}

// match: 0x0166A4D0
bool Sniper2_FrontEnd_MapAndObjectives::Cmd_OnInit(bool bHelp)
{
    if (bHelp) {
        return true;
    }
    Sniper2_Actor_HUDHandler::SetHUDEnabled(false, GUIMENU_ID_MAX);
    Sniper2_Actor_Map::DoInitialise();
    Sniper2_Actor_Map::SetMenuPageID(GUIMENU_ID_MAP);
    return true;
}
// match: 0x0166A550
bool Sniper2_FrontEnd_MapAndObjectives::Cmd_OnUpdate(bool bHelp)
{
    if (bHelp) {
        return true;
    }
    return true;
}
// match: 0x0166A590
bool Sniper2_FrontEnd_MapAndObjectives::Cmd_OnDeInit(bool bHelp)
{
    if (bHelp) {
        return true;
    }
    Sniper2_Actor_HUDHandler::SetHUDEnabled(true, GUIMENU_ID_HUD);
    Sniper2_Actor_Map::Shutdown();
    return true;
}
// match: 0x0166A600
bool Sniper2_FrontEnd_MapAndObjectives::Cmd_RenderObjectiveText(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bInterrogate || bHelp) {
        return true;
    }
    if (!Asura_ClientEntity_Objective::GetSortedList() || uIndex >= static_cast<unsigned int>(Asura_ClientEntity_Objective::GetSortedList()->GetNumEntries())) {
        Asura_CommandConsole::Printf(L"");
    } else {
        int iObjectiveCount = Asura_ClientEntity_Objective::GetSortedList()->GetNumEntries();
        const Asura_ClientEntity_Objective *pxObjective = Asura_ClientEntity_Objective::GetSortedList()->GetEntryByIndex(iObjectiveCount - 1 - uIndex);
        if (pxObjective != NULL) {
            const wchar_t *wszText = Asura_HashedLocalisedText::GetString(pxObjective->GetTextPage(), pxObjective->GetTextHash());
            if (wszText == NULL) {
                wszText = L"";
            }
            const unsigned int uTargetCount = pxObjective->GetTargetValue();
            if (uTargetCount != 0u) {
                const unsigned int uCurrentCount = pxObjective->GetCurrentValue();
                Asura_CommandConsole::Printf(L"%s (%u / %u)", wszText, uCurrentCount, uTargetCount);
            } else {
                Asura_CommandConsole::Printf(L"%s", wszText);
            }
        }
    }
    return true;
}









// match: 0x0166A820
bool Sniper2_FrontEnd_MapAndObjectives::Cmd_CanRenderReadyObjective(int iValue, bool bHelp, bool bInterrogate)
{
    if (!bHelp && !bInterrogate) {
        if (Asura_ClientEntity_Objective::GetSortedList()) {
            if (iValue < Asura_ClientEntity_Objective::GetSortedList()->GetNumEntries()) {
                int iObjectiveCount = Asura_ClientEntity_Objective::GetSortedList()->GetNumEntries();
                const Asura_ClientEntity_Objective *pxObjective = Asura_ClientEntity_Objective::GetSortedList()->GetEntryByIndex(iObjectiveCount - 1 - iValue);
                if (pxObjective != NULL) {
                    if (pxObjective->IsReady()) {
                        if (pxObjective->GetObjectiveText()) {
                            Asura_CommandConsole::Printf(L"1");
                            return true;
                        }
                    }
                }
            }
        }
    }
    Asura_CommandConsole::Printf(L"0");
    return true;
}

// match: 0x0166A920
bool Sniper2_FrontEnd_MapAndObjectives::Cmd_CanRenderPendingObjective(int iValue, bool bHelp, bool bInterrogate)
{
    if (!bHelp && !bInterrogate) {
        if (Asura_ClientEntity_Objective::GetSortedList()) {
            if (iValue < Asura_ClientEntity_Objective::GetSortedList()->GetNumEntries()) {
                int iObjectiveCount = Asura_ClientEntity_Objective::GetSortedList()->GetNumEntries();
                const Asura_ClientEntity_Objective *pxObjective = Asura_ClientEntity_Objective::GetSortedList()->GetEntryByIndex(iObjectiveCount - 1 - iValue);
                if (pxObjective != NULL) {
                    if (pxObjective->IsPending()) {
                        if (pxObjective->GetObjectiveText()) {
                            Asura_CommandConsole::Printf(L"1");
                            return true;
                        }
                    }
                }
            }
        }
    }
    Asura_CommandConsole::Printf(L"0");
    return true;
}
// match: 0x0166AA20
bool Sniper2_FrontEnd_MapAndObjectives::Cmd_CanRenderCompleteObjective(int iValue, bool bHelp, bool bInterrogate)
{
    if (!bHelp && !bInterrogate) {
        if (Asura_ClientEntity_Objective::GetSortedList()) {
            if (iValue < Asura_ClientEntity_Objective::GetSortedList()->GetNumEntries()) {
                int iObjectiveCount = Asura_ClientEntity_Objective::GetSortedList()->GetNumEntries();
                const Asura_ClientEntity_Objective *pxObjective = Asura_ClientEntity_Objective::GetSortedList()->GetEntryByIndex(iObjectiveCount - 1 - iValue);
                if (pxObjective != NULL) {
                    if (pxObjective->IsComplete()) {
                        if (pxObjective->GetObjectiveText()) {
                            Asura_CommandConsole::Printf(L"1");
                            return true;
                        }
                    }
                }
            }
        }
    }
    Asura_CommandConsole::Printf(L"0");
    return true;
}
// match: 0x0166AB20
bool Sniper2_FrontEnd_MapAndObjectives::Cmd_RenderMap(bool bHelp)
{
    if (bHelp) {
        return true;
    }
    Sniper2_Actor_Map::DoRender();
    return true;
}
