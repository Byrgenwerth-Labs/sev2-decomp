#pragma once

class Asura_IntVector_2;
class Asura_Ranrot;
class Asura_Stream;
class Asura_Vector_2;

class Asura_ScreenShot_System {
public:
    static const unsigned int uMAX_MAGNIFICATION = 16;
    typedef void (__cdecl RenderFn)();
    static void RenderHiResScreenshot(void (__cdecl *)(), bool);
    static void TakeNonFullScreenScreenShot(const Asura_IntVector_2, const Asura_IntVector_2, const bool);














































    // match: 0x00D6A290
    static void TakeNormalScreenShot() { s_bTakeScreenShot = true; s_bFullScreen = true; }


    // match: 0x0101D310
    static bool IsScreenShotPending() { return s_bTakeScreenShot; }
    static bool IsTakingHiResScreenshot();
    // match: 0x00E9F9A0
    static bool ShouldFreezeFrame() { return s_bTakeScreenShot || s_bTakingHiResScreenshot || s_bWaitingForHiResShotInput; }
    static void DrawBufferIsReady();
    static void AddConsoleCommands();
    static bool SetMagnification(unsigned int);
    static unsigned int GetMagnification();
    static unsigned int SetAntiAliasing(float, float);
    static unsigned int GetAntiAliasing(float *, float *);
    static void SetAddScreenToFPBufferCallback(void (__cdecl *)(const Asura_IntVector_2 &, const Asura_IntVector_2 &, unsigned int, float *));
    static void SetOverrideFileName(const char *);

private:
    static bool s_bTakeScreenShot;
    static bool s_bTakingHiResScreenshot;
    static bool s_bWaitingForHiResShotInput;
    static bool s_bFullScreen;
    static bool s_bTakeTGAShot;
    static unsigned int s_uAcceptKey;
    static unsigned int s_uCancelKey;
    static bool s_bUseKeyControls;
    static unsigned int s_uControllerIndex;
    static char s_szOverriddenFileName[256];
    static Asura_Ranrot s_xRanrot;
    static Asura_IntVector_2 s_xScreenShotTLPos;
    static Asura_IntVector_2 s_xScreenShotSize;

    Asura_ScreenShot_System(const Asura_ScreenShot_System &);
    Asura_ScreenShot_System();
    ~Asura_ScreenShot_System();
    Asura_ScreenShot_System &operator=(const Asura_ScreenShot_System &);

    static void UpdateProgressBar(unsigned int, unsigned int);
    static int BMPTakeScreenShot(const char *, const Asura_IntVector_2 &, const Asura_IntVector_2 &, const unsigned int);
    static int TGATakeScreenShot(const char *, const Asura_IntVector_2 &, const Asura_IntVector_2 &, const unsigned int);
    static void WriteBatchFile(int, int);
    static unsigned int WriteBMPHeader(Asura_Stream &, const Asura_IntVector_2 &);
    static unsigned int WriteTGAHeader(Asura_Stream &, const Asura_IntVector_2 &);
    static bool SaveFloatBufferAsBMP(int);
    static void InitSeededFloats();
    static float GetSeededFloat(float, float);
    static void GeneratePoissonDiscSamples();
    static bool ConsoleCmd_SetMagnification(unsigned int, bool, bool);
    static bool ConsoleCmd_SetAAMinDist(float, bool, bool);
    static bool ConsoleCmd_SetAASampleWidth(float, bool, bool);
    static void Platform_RenderProgressBar(const Asura_Vector_2 &, const Asura_Vector_2 &, const unsigned int);
    static void Platform_GetScreenDimensions(Asura_IntVector_2 *, Asura_IntVector_2 *, unsigned int *);
    static void Platform_WriteScreenAs24Bit(Asura_Stream &, const Asura_IntVector_2 &, const Asura_IntVector_2 &, const unsigned int);
    static void Platform_WriteScreenSectionAs24Bit(Asura_Stream &, const Asura_IntVector_2 &, const Asura_IntVector_2 &, const unsigned int);
    static void Platform_WriteScreenAs32Bit(Asura_Stream &, const Asura_IntVector_2 &, const Asura_IntVector_2 &, const unsigned int);
    static void Platform_WriteScreenSectionAs32Bit(Asura_Stream &, const Asura_IntVector_2 &, const Asura_IntVector_2 &, const unsigned int);
    static void Platform_AddScreenToFPBuffer(const Asura_IntVector_2 &, const Asura_IntVector_2 &, const unsigned int, float *);
    static void Platform_BeginHiResRender();
    static void Platform_EndHiResRender();
    static void Platform_NotTakingScreenShot();
    static float *Platform_AllocateFloatBuffer(unsigned int);
    static void Platform_FreeFloatBuffer(float *);
    static void Platform_RenderPrompt();
};
