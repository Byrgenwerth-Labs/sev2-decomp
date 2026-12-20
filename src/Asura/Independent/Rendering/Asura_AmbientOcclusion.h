#pragma once

// pdbx: 0x1CCB4, 1 bytes
class Asura_AmbientOcclusion {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    // match: 0x01145FC0
    static void Render() { }
    static void PrepareDepthData();
    static void ApplyToScene();
protected:
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_Reset();
    static void Platform_PrepareDepthData();
    static void Platform_Render();
};
