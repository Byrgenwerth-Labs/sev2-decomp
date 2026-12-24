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
    static void IncrementDefaultTextY(const unsigned int uIncrement) { s_uDefaultTextY += uIncrement; } // match: 0x0106C5B0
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


















































// match: 0x011741B0
inline int Asura_DebugText::GetNearestBlockCoordX(const float fX) { return static_cast<int>(static_cast<float>(static_cast<int>(fX + 5.0f)) / 10.0f); }
// match: 0x01174280
inline int Asura_DebugText::GetNearestBlockCoordY(const float fY) { return static_cast<int>(static_cast<float>(static_cast<int>(fY + 7.0f)) / 14.0f); }
// match: 0x01174140
inline float Asura_DebugText::GetNearestBlockPosX(const float fX) { return static_cast<float>(GetNearestBlockCoordX(fX)) * 10.0f; }
// match: 0x01174210
inline float Asura_DebugText::GetNearestBlockPosY(const float fY) { return static_cast<float>(GetNearestBlockCoordY(fY)) * 14.0f; }
