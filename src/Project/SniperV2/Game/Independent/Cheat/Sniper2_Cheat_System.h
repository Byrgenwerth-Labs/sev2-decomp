#pragma once
const unsigned int uSNIPER2_CHEAT_PLAYER_SHOWCOORDINATES = 0x745C0D4C; // guess: with the cheat system it is tested by
template <typename T1, typename T2> class Asura_Collection_Map;

// guess: Sniper2_Cheat_System: out-of-line functions in Sniper2_Cheat_System.cpp (6)
// pdbx: 0xF4AD, 1 bytes
class Sniper2_Cheat_System {
public:
    typedef Asura_Collection_Map<unsigned int,bool *> CheatCollection;
    static void Initialise();
    static void Update();
    static void Shutdown();
    static bool RegisterCheat(const unsigned int uCheatHashID, const wchar_t *wszConsoleVarName, const bool bIsActiveByDefault);
    static bool IsCheatActive(const unsigned int uCheatHashID);
    static void SetCheatActive(const unsigned int uCheatHashID, const bool bActive);
private:
    static Asura_Collection_Map<unsigned int,bool *> s_xAllCheats;
};

// guess: placement: the two hashes are passed to Sniper2_Cheat_System::IsCheatActive
const unsigned int uSNIPER2_CHEAT_PLAYER_DAMAGE_IMMUNITY = 0xBCF30A48;
const unsigned int uSNIPER2_CHEAT_AI_DAMAGE_IMMUNITY = 0xEA392A61;
