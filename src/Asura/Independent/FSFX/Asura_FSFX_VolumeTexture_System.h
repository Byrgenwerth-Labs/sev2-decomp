#pragma once

class Asura_Chunk_Stream;

class Asura_VolumeTexture_System {
public:
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static bool Load(Asura_Chunk_Stream &xStream, int iVersion);
    static unsigned int GetNumEntries();
};
