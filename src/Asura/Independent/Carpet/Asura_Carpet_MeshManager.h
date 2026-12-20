#pragma once

class Asura_Carpet_MeshManager {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Render();
    // match: 0x00C14980
    // Asura_Carpet_MeshManager::SetFade
    static void SetFade(const float fFade)
    {
        s_fFade = fFade;
    }
    // match: 0x00C149C0
    // Asura_Carpet_MeshManager::GetFade
    static float GetFade()
    {
        return s_fFade;
    }
    static float GetMovementSpeed();
    static void SetMovementSpeed(float);
    static void AddConsoleCommands();
    static bool ConsoleCmd_SetFade(float, bool, bool);
private:
    static void Platform_Render(const float);
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_Reset();
    static float s_fFade;
    static float s_fMovementSpeed;
};
