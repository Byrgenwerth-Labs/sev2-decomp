#pragma once

































// 0x147B1: 1 bytes, unique name VAsura_Audio_Systems_Manager@@, property 0x0200
class Asura_Audio_Systems_Manager {
public:
    static void Initialise();
    // match: 0x00CB1070
    // Asura_Audio_Systems_Manager::Update
    static void Update() { Update(0xFFFFu); }
    static void Update(const unsigned int);
    static void Shutdown();
    static void Reset();
    static bool IsInitialised();
protected:
    static bool s_bIsInitialised;
};
