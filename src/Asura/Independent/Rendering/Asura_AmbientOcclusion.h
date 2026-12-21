#pragma once

// pdbx: 0x1CCB4, 1 bytes
class Asura_AmbientOcclusion {










































public:
    // match: 0x00C90710
    static void Initialise() { }
    // match: 0x00C90E40
    static void Shutdown() { }  // pdbx: line 50
    // match: 0x00C91000
    static void Reset() { }  // pdbx: line 51
    // match: 0x01145FC0
    static void Render() { }  // pdbx: line 52
    static void PrepareDepthData();
    static void ApplyToScene();
protected:
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_Reset();
    static void Platform_PrepareDepthData();
    static void Platform_Render();
};
