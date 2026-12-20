#pragma once

class Sniper2_Leaderboards {
public:
    static unsigned int GetAssociatedStatID(unsigned int, unsigned int);
    static unsigned int GetStatResultById(unsigned int, unsigned int);
    static bool IsAdditiveStat(unsigned int);
    static bool ShouldWriteLeaderboardForPlayer(unsigned int, unsigned int);
    static const wchar_t *GetLeaderboardTitleLocalisedText(unsigned int);
};
