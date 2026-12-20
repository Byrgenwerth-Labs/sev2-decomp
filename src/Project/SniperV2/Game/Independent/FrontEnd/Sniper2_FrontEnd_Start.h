#pragma once

// 0xB762: 1 bytes, unique name VSniper2_FrontEnd_Start@@, property 0x0200
class Sniper2_FrontEnd_Start {
public:
    static void AddCommands();
    static bool Cmd_OnInit(const char *, bool, bool);
    static bool Cmd_OnUpdate(bool);
    static bool Cmd_OnDeInit(const char *, bool, bool);
protected:
    static void Platform_Update();
};
