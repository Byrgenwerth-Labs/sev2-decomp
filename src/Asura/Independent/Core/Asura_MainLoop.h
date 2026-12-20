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
