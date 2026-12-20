#include "Network/Online/Asura_Matchmaking_System.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "Network/Online/Asura_Lobby.h"

























// match: 0x01676F00
void Asura_Matchmaking_System::Project_SetSearchFilters(unsigned int uSkillThreshold, Asura_Lobby_SearchCriterion *axFilters, unsigned int &uNumFilters)
{
    if (Sniper2_FrontEnd_Lobby::IsInitialised())

        Sniper2_FrontEnd_Lobby::SetSearchFilters(uSkillThreshold, axFilters, uNumFilters);

    else

        ASURA_ASSERT(false, "Cannot set automatch search filters");
}


// match: 0x01676FD0
int Asura_Matchmaking_System::Project_GetLobbySkill(const Asura_Lobby_Attributes &xAttributes)
{
    return xAttributes.GetIntAttribute(2);
}
// match: 0x01677020
float Asura_Matchmaking_System::Project_GetMatchQualityScale(const Asura_Lobby_Attributes &xAttributes)
{
    bool bExactMatch = true;
    const int *piLobbySearchFilters = Sniper2_FrontEnd_Lobby::GetSearchFilters();

    for (unsigned int u = 0; u < 5; ++u) {

        int iCurrentSearchFilter = piLobbySearchFilters[u];
        if (iCurrentSearchFilter != -1) {

            bExactMatch = bExactMatch && (iCurrentSearchFilter == xAttributes.GetIntAttribute(u));
        }
    }

    return bExactMatch ? 1.0f : 0.0f;
}


// match: 0x01677170
void Asura_Matchmaking_System::Project_CreateLobby()
{
    if (Sniper2_FrontEnd_Lobby::IsInitialised()) {

        Sniper2_FrontEnd_Lobby::CreateLobbyForAutomatch();
    } else {


        ASURA_ASSERT(false, "Cannot create lobby for automatch");
    }
}
