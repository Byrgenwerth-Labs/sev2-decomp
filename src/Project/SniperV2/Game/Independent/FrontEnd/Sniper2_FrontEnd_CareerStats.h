#pragma once

class Sniper2_FrontEnd_CareerStats {
public:
    static void AddCommands();
private:
    static bool Cmd_PopulateStatName(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateStatValue(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
};

// addr: 0x01A36E78
extern unsigned int g_auCareerStats[39];
