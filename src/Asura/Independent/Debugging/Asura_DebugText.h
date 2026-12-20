#pragma once

struct Asura_DebugTextBlock {
    unsigned int uX;
    unsigned int uY;
    unsigned int uARGB;
    int iFormatFlags;
    char *szText;
};

class Asura_DebugText {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void AddDefaultTextBlock(const unsigned int, const int, const char *, ...);
    static void IncrementDefaultTextX(const unsigned int);
    static void IncrementDefaultTextY(const unsigned int);
    static unsigned int GetDefaultTextX();
    static unsigned int GetDefaultTextY();
    static void AddTextBlock(const unsigned int, const unsigned int, const unsigned int, const int, const char *, ...);
    static void RenderAll();
    static int GetNearestBlockCoordX(const float);
    static int GetNearestBlockCoordY(const float);
    static float GetNearestBlockPosX(const float);
    static float GetNearestBlockPosY(const float);
    static void SetPlatformOverride(void (__cdecl *)(const Asura_DebugTextBlock *));
private:
    static unsigned int s_uDefaultTextX;
    static unsigned int s_uDefaultTextY;
    static int s_iFontTextureIndex;
    static unsigned int s_uNumTextBlocksUsed;
    static Asura_DebugTextBlock s_axDebugTextBlocks[256];
    static unsigned int s_uNumCharsUsed;
    static char s_acTextBuffer[8192];
    static void (__cdecl *s_pfnPlatformOverride)(const Asura_DebugTextBlock *);
    static void AddTextBlock_Internal(const unsigned int, const unsigned int, const unsigned int, const int, const char *, char *&);
};
