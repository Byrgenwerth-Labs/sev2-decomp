#pragma once

class Asura_FunctionSequencer;

class Asura_MainLoop {
public:
    static void Initialise();
    static void Shutdown();
    static void CreateDefaultRenderSequence();
    static void CreateDefaultUpdateSequence();
    static Asura_FunctionSequencer &GetRenderSequence();
    static Asura_FunctionSequencer &GetUpdateSequence();
    static void Render();
    static void Update();
protected:
    static void Platform_ModifyDefaultRenderSequence();
    static Asura_FunctionSequencer s_xRenderSequence;
    static Asura_FunctionSequencer s_xUpdateSequence;
};




































































































// match: 0x014E69D0
inline Asura_FunctionSequencer &Asura_MainLoop::GetRenderSequence() { return Asura_MainLoop::s_xRenderSequence; }
inline Asura_FunctionSequencer &Asura_MainLoop::GetUpdateSequence() { return Asura_MainLoop::s_xUpdateSequence; } // match: 0x014E6A10
