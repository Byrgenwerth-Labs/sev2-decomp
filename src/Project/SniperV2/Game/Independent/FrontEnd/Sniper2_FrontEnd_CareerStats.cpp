#include "Sniper2_FrontEnd_CareerStats.h"
#include "Network/Sniper2_Stats.h"
#include "Network/Sniper2_Leaderboards.h"
#include "Interface/Asura_CommandConsole.h"

























// data: 0x01A36E78
unsigned int g_auCareerStats[] = {
    SNIPER2_STATID_CAREER_TIME_PLAYED,
    SNIPER2_STATID_CAREER_KILLS,
    SNIPER2_STATID_CAREER_RIFLEKILLS,
    SNIPER2_STATID_CAREER_PISTOLKILLS,
    SNIPER2_STATID_CAREER_SMGKILLS,
    SNIPER2_STATID_CAREER_TURRETKILLS,
    SNIPER2_STATID_CAREER_RPGKILLS,
    SNIPER2_STATID_CAREER_SNIPESHOTSFIRED,
    SNIPER2_STATID_CAREER_SNIPEKILLS,
    SNIPER2_STATID_CAREER_SNIPEKILLS_HEAD,
    SNIPER2_STATID_CAREER_SNIPEKILLS_MOVING,
    SNIPER2_STATID_CAREER_SNIPEMASKEDKILLS,
    SNIPER2_STATID_CAREER_EXPLOSIVEKILLS,
    SNIPER2_STATID_CAREER_GRENADESTHROWN,
    SNIPER2_STATID_CAREER_GRENADEKILLS,
    SNIPER2_STATID_CAREER_TRIPMINESSET,
    SNIPER2_STATID_CAREER_TRIPMINEKILLS,
    SNIPER2_STATID_CAREER_LANDMINESSET,
    SNIPER2_STATID_CAREER_LANDMINEKILLS,
    SNIPER2_STATID_CAREER_TNTPLACED,
    SNIPER2_STATID_CAREER_TNTKILLS,
    SNIPER2_STATID_CAREER_REMOTEDETONATIONS,
    SNIPER2_STATID_CAREER_COVERTKILLS,
    SNIPER2_STATID_CAREER_STEALTHMELEEKILLS,
    SNIPER2_STATID_CAREER_SILENTPISTOLKILLS,
    SNIPER2_STATID_CAREER_DEATHS,
    SNIPER2_STATID_CAREER_VEHICLESDESTROYED,
    SNIPER2_STATID_CAREER_TAGS,
    SNIPER2_STATID_CAREER_SNIPEKILLS_SOLOTAGGED,
    SNIPER2_STATID_CAREER_TOTALPOINTS,
    SNIPER2_STATID_CAREER_SNIPETOTALPOINTS,
    SNIPER2_STATID_CAREER_SNIPEBESTPOINTS,
    SNIPER2_STATID_CAREER_WAVES_COMPLETED,
    SNIPER2_STATID_CAREER_PARTSCOLLECTED,
    SNIPER2_STATID_CAREER_TAGS_COOP,
    SNIPER2_STATID_CAREER_RESUS_COOP,
    SNIPER2_STATID_CAREER_SNIPEKILLS_COOPTAGGED,
    SNIPER2_STATID_CAREER_BOTTLES_SHOT,
    SNIPER2_STATID_CAREER_GOLD_FOUND,
};

// data: 0x01A36F14
static unsigned int g_uNumberOfCareerStats = sizeof(g_auCareerStats) / sizeof(g_auCareerStats[0]);







// match: 0x01658200
void Sniper2_FrontEnd_CareerStats::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"FrontEnd.CareerStats.PopulateStatName", Cmd_PopulateStatName);
    Asura_CommandConsole::AddCmd(L"FrontEnd.CareerStats.PopulateStatValue", Cmd_PopulateStatValue);
}
// match: 0x01658270
bool Sniper2_FrontEnd_CareerStats::Cmd_PopulateStatName(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate) {

        if (uElementIndex < g_uNumberOfCareerStats) {

            unsigned int uStatID = g_auCareerStats[uElementIndex];

            const wchar_t *wszStatLocalisedName = Sniper2_Stats::GetLocalisedNameFromStatID(uStatID);
            if (wszStatLocalisedName) {

                Asura_CommandConsole::PrintRaw(wszStatLocalisedName);

            } else {


                Asura_CommandConsole::Printf("Stat %d (ID: %d)", uElementIndex, uStatID);
            }
            return true;
        }

    } else {

        Asura_CommandConsole::PrintRaw(L"Print the stat name for the column index");
    }
    return false;
}
// match: 0x01658340
bool Sniper2_FrontEnd_CareerStats::Cmd_PopulateStatValue(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (!bHelp && !bInterrogate) {

        if (uElementIndex < g_uNumberOfCareerStats) {


            unsigned int uStatID = g_auCareerStats[uElementIndex];
            unsigned int uStatValue = Sniper2_Leaderboards::GetStatResultById(uStatID, 999);
            Asura_CommandConsole::Printf(L"%d", uStatValue);
            return true;
        }


    } else {

        Asura_CommandConsole::PrintRaw(L"Print the stat name for the column index");
    }
    return false;
}
