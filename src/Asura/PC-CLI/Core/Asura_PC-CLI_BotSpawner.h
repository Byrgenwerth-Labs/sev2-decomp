#pragma once

class Asura_PCCLI_BotSpawner {
public:
    static void Initialise();
    static void Update();
    static void Shutdown();
    static bool ConsoleCmd_BotStartID(unsigned int, bool, bool);
    static bool ConsoleCmd_SpawnBots(int, bool, bool);
    static bool ConsoleCmd_SpawnAutomatchTestingBots(int, bool, bool);

private:
    static void SpawnBot(bool);
    static void Project_GetSpawnBotCommandline(char *, const unsigned int, const unsigned int, bool);

    static int s_iBotsToSpawn;
    static int s_iAutomatchTestingBotsToSpawn;
    static unsigned int s_uNextBotSpawnTime;
    static unsigned int s_uNumBotsSpawned;
    static unsigned int s_uNumAutomatchTestingBotsSpawned;
};
