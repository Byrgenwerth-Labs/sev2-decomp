#include "Debugging/Asura_ScreenShot_System.h"

#include "Animation/Asura_Hierarchy.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Stream.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Logfile.h"
#include "FileAccess/Asura_DebugFileStream.h"
#include "Input/Asura_Input.h"
#include "Interface/Asura_CommandConsole.h"
#include "Light/Asura_Photon.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"

// data: 0x01A2D3C0
static bool dbg_bPrintSamples = true;
// data: 0x01A2D3C4
static float dbg_fSShotProgressBarX = 0.1f;
// data: 0x01A2D3C8
static float dbg_fSShotProgressBarY = 0.5f;
// data: 0x01A2D3CC
static float dbg_fSShotProgressBarH = 0.02f;

// data: 0x01BA0850
static float *g_pfBuffer = NULL;
// data: 0x01A2D3D0
static float g_fMinDistBetweenSamples = 0.35f;
// data: 0x01A2D3D4
static float g_fSampledPixelWidth = 1.0f;
// data: 0x01BA0854
static unsigned int g_uNumSubPixelOffsets = 0;
// data: 0x01A2D3D8
static unsigned int g_uMagnify = 2;
// data: 0x01BA0858
static unsigned int g_uNumTaken = 0;
// data: 0x01A2D3E0
static float g_afMinSamplingDist[16] = {
    0.35f,
    0.35f,
    0.35f,
    0.25f,
    0.23f,
    0.21f,
    0.19f,
    0.17f,
    0.15f,
    0.13f,
    0.12f,
    0.11f,
    0.11f,
    0.10f,
    0.10f,
    0.10f
};
// data: 0x01BA085C
static void (__cdecl *g_pfnAddScreenToFPBfrCB)(const Asura_IntVector_2 &, const Asura_IntVector_2 &, unsigned int, float *) = NULL;
// data: 0x01BA0990
static Asura_Vector_2 g_axSubPixelOffsets[128];

// data: 0x01BA0860
bool Asura_ScreenShot_System::s_bTakeScreenShot = false;
// data: 0x01BA0861
bool Asura_ScreenShot_System::s_bTakingHiResScreenshot = false;
// data: 0x01BA0862
bool Asura_ScreenShot_System::s_bWaitingForHiResShotInput = false;
// data: 0x01A2D3C1
bool Asura_ScreenShot_System::s_bFullScreen = true;
// data: 0x01BA0863
bool Asura_ScreenShot_System::s_bTakeTGAShot = false;
// data: 0x01BA0864
unsigned int Asura_ScreenShot_System::s_uAcceptKey = 0;
// data: 0x01BA0868
unsigned int Asura_ScreenShot_System::s_uCancelKey = 0;
// data: 0x01BA086C
bool Asura_ScreenShot_System::s_bUseKeyControls = false;
// data: 0x01BA0870
unsigned int Asura_ScreenShot_System::s_uControllerIndex = 0;
// data: 0x01BA0878
char Asura_ScreenShot_System::s_szOverriddenFileName[256] = "";
// data: 0x01BA0D90
Asura_Ranrot Asura_ScreenShot_System::s_xRanrot;
// data: 0x01BA0D98
Asura_IntVector_2 Asura_ScreenShot_System::s_xScreenShotTLPos;
// data: 0x01BA0DA0
Asura_IntVector_2 Asura_ScreenShot_System::s_xScreenShotSize;







































// match: 0x00D67780
// Asura_ScreenShot_System::UpdateProgressBar
void Asura_ScreenShot_System::UpdateProgressBar(unsigned int uNum, unsigned int uTotal)
{
    const float fScreenWidth = static_cast<float>(Asura_Viewport::GetWidth());
    const float fScreenHeight = static_cast<float>(Asura_Viewport::GetHeight());
    const float fProgress = static_cast<float>(static_cast<int>(uNum)) / static_cast<float>(static_cast<int>(uTotal));
    const float fMaxBarWidth = (1.0f - 2.0f * dbg_fSShotProgressBarX) * fScreenWidth;
    const unsigned int uARGB = 0xFF00FF00;
    Asura_Vector_2 xBarPosition(fScreenWidth * dbg_fSShotProgressBarX, fScreenHeight * dbg_fSShotProgressBarY);
    Asura_Vector_2 xBarSize(fMaxBarWidth * fProgress, fScreenHeight * dbg_fSShotProgressBarH);

    Platform_RenderProgressBar(xBarPosition, xBarSize, uARGB);
}























// match: 0x00D67920
// Asura_ScreenShot_System::WriteBMPHeader
unsigned int Asura_ScreenShot_System::WriteBMPHeader(Asura_Stream &xStream, const Asura_IntVector_2 &xSize)
{
    const unsigned int uBitmapFileHeaderSize = 14u;
    const unsigned int uBitmapFileInfoSize = 40u;
    const unsigned int uDataOffset = uBitmapFileHeaderSize + uBitmapFileInfoSize;
    const unsigned int uPitch = (xSize.iX * 3 + 3) & ~3;
    const unsigned int uDataSize = uPitch * xSize.iY;
    const unsigned int uTotalSize = uDataSize + uDataOffset;

    xStream << 'B';
    xStream << 'M';
    xStream << uTotalSize;
    xStream << static_cast<short>(0);
    xStream << static_cast<short>(0);
    xStream << uDataOffset;

    xStream << uBitmapFileInfoSize;
    xStream << xSize.iX;
    xStream << xSize.iY;
    xStream << static_cast<unsigned short>(1);
    xStream << static_cast<unsigned short>(24);
    xStream << 0u;
    xStream << 0u;
    xStream << 0;
    xStream << 0;
    xStream << 0u;
    xStream << 0u;

    return uTotalSize;
}




































// match: 0x00D67F40
// Asura_ScreenShot_System::WriteBatchFile
void Asura_ScreenShot_System::WriteBatchFile(int iFirstIndex, int iMag)
{
    char acBatFilename[128];
    char acFname[256];
    Asura_DebugFileStream xFileStream;

    Asura_PrintfToBfr(acBatFilename, "mhr%03dX%d.bat", sizeof(acBatFilename), true, iFirstIndex, iMag);
    Asura_PrintfToBfr(acFname, "sshots\\%s", sizeof(acFname), true, acBatFilename);

    if (xFileStream.OpenForWriting(acFname, true)) {
        char szTemp[256];
        static int ls_iHiresIndex = 0;

        Asura_PrintfToBfr(acFname, "hires_%03d_X%d.bmp", sizeof(acFname), true, ls_iHiresIndex++, iMag);

        xFileStream << "@echo off\r\n";

        Asura_PrintfToBfr(szTemp, "mkhires.exe %d %d %s\r\n", sizeof(szTemp), true, iFirstIndex, iMag, acFname);
        xFileStream << szTemp;

        xFileStream << "if %errorlevel% == 0 goto delete_sourcefiles\r\n";

        xFileStream << "echo Error: mkhires.exe returned %errorlevel%\r\n";

        xFileStream << "goto exit\r\n";

        xFileStream << ":delete_sourcefiles\r\n";

        for (int i = 0; i < iMag * iMag; i++) {
            Asura_PrintfToBfr(szTemp, "del scr%05d.bmp\r\n", sizeof(szTemp), true, i + iFirstIndex);
            xFileStream << szTemp;
        }

        xFileStream << "del " << acBatFilename << "\r\n";

        xFileStream << ":exit\r\npause\r\n";
    } else {
        __Asura_OutputToDebugger("Couldn't create output file. Check output dir exists.\n");
    }
}






















































// match: 0x00D686B0
// Asura_ScreenShot_System::BMPTakeScreenShot
int Asura_ScreenShot_System::BMPTakeScreenShot(const char *szFilename, const Asura_IntVector_2 &xPosition, const Asura_IntVector_2 &xSize, const unsigned int uFormat)
{
    Asura_DebugFileStream xFileStream;

    if (xFileStream.OpenForWriting(szFilename, true)) {
        if (s_bFullScreen) {
            WriteBMPHeader(xFileStream, xSize);
            Platform_WriteScreenAs24Bit(xFileStream, xPosition, xSize, uFormat);
        } else {
            WriteBMPHeader(xFileStream, s_xScreenShotSize);
            Platform_WriteScreenSectionAs24Bit(xFileStream, s_xScreenShotTLPos, s_xScreenShotSize, uFormat);
            s_bFullScreen = true;
        }

        xFileStream.Close();
        return 1;
    } else {
        __Asura_OutputToDebugger("Couldn't create output file. Check output dir exists.\n");
        return 0;
    }
}























// match: 0x00D68840
// Asura_ScreenShot_System::TGATakeScreenShot
int Asura_ScreenShot_System::TGATakeScreenShot(const char *szFilename, const Asura_IntVector_2 &xPosition, const Asura_IntVector_2 &xSize, const unsigned int uFormat)
{
    Asura_DebugFileStream xFileStream;

    if (xFileStream.OpenForWriting(szFilename, true)) {
        if (s_bFullScreen) {
            WriteTGAHeader(xFileStream, xSize);
            Platform_WriteScreenAs32Bit(xFileStream, xPosition, xSize, uFormat);
        } else {
            WriteTGAHeader(xFileStream, s_xScreenShotSize);
            Platform_WriteScreenSectionAs32Bit(xFileStream, s_xScreenShotTLPos, s_xScreenShotSize, uFormat);
            s_bFullScreen = true;
        }

        xFileStream.Close();
        return 1;
    } else {
        __Asura_OutputToDebugger("Couldn't create output file. Check output dir exists.\n");
        return 0;
    }
}

































// match: 0x00D689D0
// Asura_ScreenShot_System::DrawBufferIsReady
void Asura_ScreenShot_System::DrawBufferIsReady()
{

    if (s_bWaitingForHiResShotInput) {

        Platform_RenderPrompt();
        return;
    }

    if (s_bTakeScreenShot) {


        unsigned int uStartTime = Asura_Timers::GetMSecsSinceStart_Continuous();





        s_bTakeScreenShot = false;




        if (s_bTakingHiResScreenshot) {



            if (g_pfBuffer == NULL) {



                ASURA_ASSERT(false, "screen shot buffer not initialised");


            } else {

                Asura_IntVector_2 xScreenPosition;
                Asura_IntVector_2 xScreenSize;


                unsigned int uScreenFormat;
                Platform_GetScreenDimensions(&xScreenPosition, &xScreenSize, &uScreenFormat);
                if (g_pfnAddScreenToFPBfrCB != NULL) {

                    g_pfnAddScreenToFPBfrCB(xScreenPosition, xScreenSize, uScreenFormat, g_pfBuffer);

                } else {

                    Platform_AddScreenToFPBuffer(xScreenPosition, xScreenSize, uScreenFormat, g_pfBuffer);
                }


                UpdateProgressBar(++g_uNumTaken, g_uNumSubPixelOffsets * g_uMagnify * g_uMagnify);
            }

        } else {




            char szFilename[256];
            char szFilenameTGA[256];
            if (strlen(s_szOverriddenFileName) != 0) {

                if (!s_bTakeTGAShot) {

                    Asura_PrintfToBfr(szFilename, "%s", sizeof(szFilename), true, s_szOverriddenFileName);

                } else {

                    Asura_String xFileName(s_szOverriddenFileName);
                    xFileName.StripExtension();
                    Asura_PrintfToBfr(szFilenameTGA, "%s.tga", sizeof(szFilenameTGA), true, xFileName.GetString());
                }

            } else {


                static unsigned int uScreenshotIndex = 0;
                if (!s_bTakeTGAShot) {


                    while (true) {

                        Asura_PrintfToBfr(szFilename, "sshots\\%08u.bmp", 32u, true, uScreenshotIndex);
                        uScreenshotIndex++;








                        Asura_DebugFileStream xTemp;
                        if (!xTemp.OpenForReading(szFilename, true)) {

                            xTemp.Close();
                            break;
                        }
                        xTemp.Close();
                    }

                } else {


                    while (true) {

                        Asura_PrintfToBfr(szFilenameTGA, "sshots\\%08u.tga", 32u, true, uScreenshotIndex);
                        uScreenshotIndex++;
                        Asura_DebugFileStream xTemp;
                        if (!xTemp.OpenForReading(szFilenameTGA, true)) {

                            xTemp.Close();
                            break;
                        }
                        xTemp.Close();
                    }
                }
            }

            const char *const szFinalFilename = s_bTakeTGAShot ? szFilenameTGA : szFilename;

            __Asura_OutputToDebugger("Saving screenshot to \"%s\"... \n", szFinalFilename);




            int iOK;
            Asura_IntVector_2 xScreenPosition;
            Asura_IntVector_2 xScreenSize;
            unsigned int uScreenFormat;

            Platform_GetScreenDimensions(&xScreenPosition, &xScreenSize, &uScreenFormat);
            {
                Asura_String xFilename(szFinalFilename);
                Asura_String xExtension;
                xFilename.SplitFilename(NULL, NULL, &xExtension);
                if (!xExtension.Compare("tga", true)) {

                    iOK = TGATakeScreenShot(szFinalFilename, xScreenPosition, xScreenSize, uScreenFormat);

                } else {

                    iOK = BMPTakeScreenShot(szFinalFilename, xScreenPosition, xScreenSize, uScreenFormat);
                }
            }

            if (iOK != 0) {



                unsigned int uTimeTaken = Asura_Timers::GetMSecsSinceStart_Continuous() - uStartTime;

                __Asura_OutputToDebugger("Done (took %u.%u secs).\n", uTimeTaken / 1000, uTimeTaken % 1000);

            } else {

                __Asura_OutputToDebugger("FAILED.\n");
            }
        }
        s_bTakeTGAShot = false;


    } else {



        Platform_NotTakingScreenShot();
    }
}













// match: 0x00D69580
// stop: CRC: ucIgnore scope 17 vs 15; lines exact and blocks per the PDB, which lists an empty block (+0x0000) after uTimeTaken: compiled-out code
// Asura_ScreenShot_System::SaveFloatBufferAsBMP
bool Asura_ScreenShot_System::SaveFloatBufferAsBMP(int iIndex)
{

    unsigned int uStartTime = Asura_Timers::GetMSecsSinceStart_Continuous();


    Asura_DebugFileStream xFileStream;


    char szFilename[32];
    Asura_PrintfToBfr(szFilename, "sshots\\scr%05d.bmp", sizeof(szFilename), true, iIndex);
    __Asura_OutputToDebugger("Taking Screen Shot: %s...", szFilename);









    if (xFileStream.OpenForWriting(szFilename, true)) {


        const float *pfInput = g_pfBuffer;
        unsigned char *pucOutput = static_cast<unsigned char *>(static_cast<void *>(g_pfBuffer));
        unsigned int uTotalBytesWritten = 0u;

        Asura_IntVector_2 xScreenSize;


        Platform_GetScreenDimensions(NULL, &xScreenSize, NULL);


        WriteBMPHeader(xFileStream, xScreenSize);

        {
            const unsigned int uExpectedBytesToWrite = xScreenSize.iX * xScreenSize.iY * 3;


            for (unsigned int i = 0u; i < uExpectedBytesToWrite; i += 3) {

                int iBlue = Asura_Maths::FloatToInt(*pfInput++);
                int iGreen = Asura_Maths::FloatToInt(*pfInput++);
                int iRed = Asura_Maths::FloatToInt(*pfInput++);


                *pucOutput++ = static_cast<unsigned char>(iBlue);
                *pucOutput++ = static_cast<unsigned char>(iGreen);
                *pucOutput++ = static_cast<unsigned char>(iRed);
            }


            uTotalBytesWritten = xFileStream.WriteData(uExpectedBytesToWrite, g_pfBuffer);


            {
                unsigned int uTimeTaken = Asura_Timers::GetMSecsSinceStart_Continuous() - uStartTime;


                __Asura_OutputToDebugger("Done (took %u.%u secs).\n", uTimeTaken / 1000, uTimeTaken % 1000);
            }



            if (uTotalBytesWritten == uExpectedBytesToWrite) {


                return true;


            } else {


                ASURA_ASSERT((uTotalBytesWritten == uExpectedBytesToWrite), "failed to write BMP file");
                return false;
            }
        }


    } else {


        __Asura_OutputToDebugger("\nCouldn't create output file. Check output dir exists.\n");
        return false;
    }
}


















// match: 0x00D69A40
// stop: relocation CRC only (bytes and referents exact; compiler-internal label/scope symbol numbering)
// Asura_ScreenShot_System::RenderHiResScreenshot
void Asura_ScreenShot_System::RenderHiResScreenshot(void (__cdecl *pfnRender)(), bool bPrompt)
{
    Asura_IntVector_2 xScreenSize;
    const bool bOldHiResScreenshotModeEnabled = Asura_Render::IsHiResScreenshotModeEnabled();
    const float fOldTimeScale = Asura_Timers::GetGameTimeScale();
    Asura_Timers::SetGameTimeScale(0.0f);
    if (!bOldHiResScreenshotModeEnabled) {
        Asura_Render::EnableHiResScreenshotMode();
    }
    Asura_Timers::HandlePrimaryTimer();
    Platform_BeginHiResRender();
    if (g_uNumSubPixelOffsets == 0u) {
        GeneratePoissonDiscSamples();
    }











    ASURA_ASSERT(!g_pfBuffer, "buffer alrady allocated!");
    Platform_GetScreenDimensions(NULL, &xScreenSize, NULL);
    unsigned int uNumFloatsInBuffer = xScreenSize.iX * xScreenSize.iY * 3;
    g_pfBuffer = Platform_AllocateFloatBuffer(uNumFloatsInBuffer);
    if (g_pfBuffer != NULL) {
        bool bTakeShot = true;
        if (bPrompt && s_bUseKeyControls) {
            s_bWaitingForHiResShotInput = true;
            bTakeShot = false;
            while (s_bWaitingForHiResShotInput) {
                Asura_Input::Update();
                Asura_PFX_System::UpdateDependencies();
                Asura_Photon_System::UpdatePhotonBVH();
                Asura_PFX_System::Update();
                pfnRender();
                Asura_Timers::HandlePrimaryTimer();

                if (Asura_Input::IsDebouncedKeyPressed(s_uControllerIndex, s_uAcceptKey)) {
                    s_bWaitingForHiResShotInput = false;
                    bTakeShot = true;
                } else if (Asura_Input::IsDebouncedKeyPressed(s_uControllerIndex, s_uCancelKey)) {
                    s_bWaitingForHiResShotInput = false;
                    bTakeShot = false;
                }
            }
        }
        if (bTakeShot) {
            static int ls_iIndex = 0;
            int iFirstIndex = ls_iIndex;

            s_bTakingHiResScreenshot = true;
            g_uNumTaken = 0u;

            int iMag = g_uMagnify;
            unsigned int uNumMagnifySamples = iMag * iMag;


























            float *pfMagXOffsets = new float[uNumMagnifySamples];
            float *pfMagYOffsets = new float[uNumMagnifySamples];
            if (pfMagXOffsets != NULL && pfMagYOffsets != NULL) {
                float fMag = static_cast<float>(iMag);
                for (int i = 0; i < iMag; i++) {
                    for (int j = 0; j < iMag; j++) {
                        pfMagXOffsets[i * iMag + j] = 1.0f - static_cast<float>(j + 1) / fMag;
                        pfMagYOffsets[i * iMag + j] = 1.0f - static_cast<float>(i + 1) / fMag;
                    }
                }

                for (unsigned int u = 0u; u < uNumMagnifySamples; u++) {
                    memset(g_pfBuffer, 0, uNumFloatsInBuffer * sizeof(float));

                    __Asura_OutputToDebugger("Generating antialiased screenshot (%uX)...", g_uNumSubPixelOffsets);

                    unsigned int uStartTime = Asura_Timers::GetMSecsSinceStart_Continuous();

                    for (unsigned int v = 0u; v < g_uNumSubPixelOffsets; v++) {
                        Asura_Vector_2 xOffset(
                            pfMagXOffsets[u] + g_axSubPixelOffsets[v].x / fMag,
                            pfMagYOffsets[u] + g_axSubPixelOffsets[v].y / fMag);
                        Asura_Render::SetSubPixelOffset(xOffset);
                        TakeNormalScreenShot();

                        Asura_PFX_System::UpdateDependencies();
                        Asura_Photon_System::UpdatePhotonBVH();
                        Asura_PFX_System::Update();
                        pfnRender();

                        Asura_Timers::HandlePrimaryTimer();
                    }

                    unsigned int uTimeTaken = Asura_Timers::GetMSecsSinceStart_Continuous() - uStartTime;
                    __Asura_OutputToDebugger("Done (took %u.%u secs).\n", uTimeTaken / 1000, uTimeTaken % 1000);

                    float fNumAASamples = static_cast<float>(static_cast<int>(g_uNumSubPixelOffsets));
                    for (unsigned int uPixelCol = 0u; uPixelCol < uNumFloatsInBuffer; uPixelCol++) {
                        g_pfBuffer[uPixelCol] /= fNumAASamples;
                    }

                    SaveFloatBufferAsBMP(ls_iIndex++);
                }
            }
            delete[] pfMagYOffsets;
            delete[] pfMagXOffsets;

            Asura_Render::SetSubPixelOffset(Asura_Vector_2(0.0f, 0.0f));
            s_bTakingHiResScreenshot = false;

            Platform_FreeFloatBuffer(g_pfBuffer);
            g_pfBuffer = NULL;

            WriteBatchFile(iFirstIndex, iMag);
        }

        if (g_pfBuffer != NULL) {
            Platform_FreeFloatBuffer(g_pfBuffer);
            g_pfBuffer = NULL;
        }
    }

    Platform_EndHiResRender();

    if (!bOldHiResScreenshotModeEnabled) {
        Asura_Render::DisableHiResScreenshotMode();
    }


























    ASURA_ASSERT(Asura_Timers::GetGameTimeScale() == 0.0f, "game time scale was changed by game; screenshot will be broken");
    Asura_Timers::SetGameTimeScale(fOldTimeScale);
}


// match: 0x00D6A3A0
// Asura_ScreenShot_System::TakeNonFullScreenScreenShot
void Asura_ScreenShot_System::TakeNonFullScreenScreenShot(const Asura_IntVector_2 xPosition, const Asura_IntVector_2 xSize, const bool bTakeTGAShot)
{
    s_xScreenShotTLPos = xPosition;
    s_xScreenShotSize = xSize;
    s_bTakeScreenShot = true;
    s_bFullScreen = false;
    s_bTakeTGAShot = bTakeTGAShot;
}
// match: 0x00D6A420
// Asura_ScreenShot_System::AddConsoleCommands
void Asura_ScreenShot_System::AddConsoleCommands()
{
    Asura_CommandConsole::AddCmd(L"SShotMag", ConsoleCmd_SetMagnification);
    Asura_CommandConsole::AddCmd(L"SShotAADist", ConsoleCmd_SetAAMinDist);
    Asura_CommandConsole::AddCmd(L"SShotAAWidth", ConsoleCmd_SetAASampleWidth);
}





// match: 0x00D6A4B0
// Asura_ScreenShot_System::SetMagnification
bool Asura_ScreenShot_System::SetMagnification(unsigned int uMag)
{
    if (uMag < 1u || uMag > uMAX_MAGNIFICATION) {

        ASURA_ASSERT(false, "invalid magnification");
        return false;
    }

    g_uMagnify = uMag;
    g_fMinDistBetweenSamples = g_afMinSamplingDist[uMag - 1];
    GeneratePoissonDiscSamples();
    return true;
}

// match: 0x00D6A590
// Asura_ScreenShot_System::GetMagnification
unsigned int Asura_ScreenShot_System::GetMagnification()
{
    return g_uMagnify;
}


// match: 0x00D6A5D0
// Asura_ScreenShot_System::SetAntiAliasing
unsigned int Asura_ScreenShot_System::SetAntiAliasing(float fSampledPixelWidth, float fMinDistBetweenSamples)
{
    ASURA_ASSERT(fSampledPixelWidth >= 1.0f && fSampledPixelWidth <= 2.0f, "invalid sampling width");
    if (fSampledPixelWidth < 1.0f || fSampledPixelWidth > 2.0f) {
        return 0u;
    }

    ASURA_ASSERT(fMinDistBetweenSamples >= 0.01f && fMinDistBetweenSamples <= 1.0f, "invalid sampling width");
    if (fMinDistBetweenSamples < 0.01f || fMinDistBetweenSamples > 1.0f) {
        return 0u;
    }

    if (g_uMagnify > 0u && g_uMagnify <= uMAX_MAGNIFICATION) {
        g_afMinSamplingDist[g_uMagnify - 1] = fMinDistBetweenSamples;
    }

    g_fMinDistBetweenSamples = fMinDistBetweenSamples;
    g_fSampledPixelWidth = fSampledPixelWidth;

    GeneratePoissonDiscSamples();
    return g_uNumSubPixelOffsets;
}






// match: 0x00D6A7B0
// Asura_ScreenShot_System::GetAntiAliasing
unsigned int Asura_ScreenShot_System::GetAntiAliasing(float *pfSampledPixelWidth, float *pfMinDistBetweenSamples)
{
    if (pfSampledPixelWidth != NULL) {
        *pfSampledPixelWidth = g_fSampledPixelWidth;
    }
    if (pfMinDistBetweenSamples != NULL) {
        *pfMinDistBetweenSamples = g_fMinDistBetweenSamples;
    }

    return g_uNumSubPixelOffsets;
}



// match: 0x00D6A820
// Asura_ScreenShot_System::InitSeededFloats
void Asura_ScreenShot_System::InitSeededFloats()
{
    s_xRanrot.Initialise(0xE3B3970);
}
// match: 0x00D6A880
// Asura_ScreenShot_System::GetSeededFloat
float Asura_ScreenShot_System::GetSeededFloat(float fMin, float fMax)
{
    int iInt = static_cast<unsigned int>(s_xRanrot.GetInt()) >> 1;
    return (iInt / 2147483648.0f) * (fMax - fMin) + fMin;
}
// match: 0x00D6A8F0
// Asura_ScreenShot_System::GeneratePoissonDiscSamples
void Asura_ScreenShot_System::GeneratePoissonDiscSamples()
{
    InitSeededFloats();
    unsigned int uNumSamples = 0u;
    unsigned int uFailures = 0u;
    while (uFailures < 100u && uNumSamples < 128u) {
        float fX = GetSeededFloat(-g_fSampledPixelWidth / 2.0f, g_fSampledPixelWidth / 2.0f);
        float fY = GetSeededFloat(-g_fSampledPixelWidth / 2.0f, g_fSampledPixelWidth / 2.0f);
        bool bFailed = false;
        for (unsigned int u = 0u; u < uNumSamples; u++) {
            float fDistX = g_axSubPixelOffsets[u].x - fX;
            float fDistY = g_axSubPixelOffsets[u].y - fY;
            float fDistSquared = fDistX * fDistX + fDistY * fDistY;
            if (fDistSquared < g_fMinDistBetweenSamples * g_fMinDistBetweenSamples) {
                bFailed = true;
                break;
            }
        }
        if (bFailed) {
            uFailures++;
        } else {
            uFailures = 0u;
            g_axSubPixelOffsets[uNumSamples].x = fX;
            g_axSubPixelOffsets[uNumSamples].y = fY;
            uNumSamples++;
        }
    }
    g_uNumSubPixelOffsets = uNumSamples;
    if (dbg_bPrintSamples) {
        for (unsigned int u = 0u; u < uNumSamples; u++) {
            __Asura_OutputToDebugger("%f\t%f\n", Asura_Maths::FtoD(g_axSubPixelOffsets[u].x), Asura_Maths::FtoD(g_axSubPixelOffsets[u].y));
        }
    }
}
















// match: 0x00D6ABD0
// Asura_ScreenShot_System::ConsoleCmd_SetMagnification
bool Asura_ScreenShot_System::ConsoleCmd_SetMagnification(unsigned int uMagnification, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"sets the magnification for a hi-res screen shot.");
        Asura_CommandConsole::Printf(L"(e.g. for 1280x896 shot from a 640x448 framebuffer, enter 2).");
        Asura_CommandConsole::Printf(L"To take a hi-res screen shot, press CTRL + SCROLL LOCK on the USB keyboard.");
    } else if (bInterrogate) {
        Asura_IntVector_2 xScreenSize;
        Platform_GetScreenDimensions(NULL, &xScreenSize, NULL);
        if (g_uNumSubPixelOffsets == 0u) {
            GeneratePoissonDiscSamples();
        }
        unsigned int uMag = GetMagnification();
        Asura_CommandConsole::Printf(L"Current magnification is x%u (%ux%u). %uX anti-aliasing", uMag, xScreenSize.iX * uMag, xScreenSize.iY * uMag, g_uNumSubPixelOffsets);
    } else {
        bool bOK = SetMagnification(uMagnification);
        if (bOK) {
            Asura_CommandConsole::Printf(L"Magnification set");
            ConsoleCmd_SetMagnification(0u, true, false);
        } else {
            Asura_CommandConsole::Printf(L"failed to set magnification, allowed range is 1 to %u", uMAX_MAGNIFICATION);
        }
        return bOK;
    }
    return true;
}















// match: 0x00D6AD60
// Asura_ScreenShot_System::ConsoleCmd_SetAAMinDist
bool Asura_ScreenShot_System::ConsoleCmd_SetAAMinDist(float fDist, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"sets the minimum distance between anti-aliasing samples for a hi-res screen shot.");
        Asura_CommandConsole::Printf(L"The number should be a fraction of a pixel. Smaller numbers mean more samples, ");
        Asura_CommandConsole::Printf(L"so higher quality output but longer rendering time. The values are saved for ");
        Asura_CommandConsole::Printf(L"each magnification from 1 to 16. Higher magnifications require more samples to ");
        Asura_CommandConsole::Printf(L"combat the increased aliasing effect");
        Asura_CommandConsole::Printf(L"To take a hi-res screen shot, press CTRL + SCROLL LOCK on the USB keyboard.");
    } else if (bInterrogate) {
        if (g_uNumSubPixelOffsets == 0u) {
            GeneratePoissonDiscSamples();
        }
        unsigned int uMag = GetMagnification();
        float fMinDist;
        GetAntiAliasing(NULL, &fMinDist);
        Asura_CommandConsole::Printf(L"Current dist is %.3f (%u samples) (magnification is x%u)", Asura_Maths::FtoD(fMinDist), g_uNumSubPixelOffsets, uMag);
    } else {
        float fCurSamplingWidth;
        GetAntiAliasing(&fCurSamplingWidth, NULL);
        unsigned int uNumSamples = SetAntiAliasing(fCurSamplingWidth, fDist);
        if (uNumSamples != 0u) {
            Asura_CommandConsole::Printf(L"min sampling distance set");
            ConsoleCmd_SetAAMinDist(0.0f, true, false);
        } else {
            Asura_CommandConsole::Printf(L"failed to set min sampling distance, allowed range is 0.01 to 1.00");
            return false;
        }
    }
    return true;
}









// match: 0x00D6AF60
// Asura_ScreenShot_System::ConsoleCmd_SetAASampleWidth
bool Asura_ScreenShot_System::ConsoleCmd_SetAASampleWidth(float fWidth, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Advanced setting: sets the pixel width over which anti-aliasing samples are taken ");
        Asura_CommandConsole::Printf(L"for a pixel in a hi-res screen shot. Typically set to 1.");
        Asura_CommandConsole::Printf(L"To take a hi-res screen shot, press CTRL + SCROLL LOCK on the USB keyboard.");
    } else if (bInterrogate) {
        float fPixelWidth;
        GetAntiAliasing(&fPixelWidth, NULL);
        Asura_CommandConsole::Printf(L"Current width is %.2f.", Asura_Maths::FtoD(fPixelWidth));
    } else {
        float fCurMinDist;
        GetAntiAliasing(NULL, &fCurMinDist);
        unsigned int uNumSamples = SetAntiAliasing(fWidth, fCurMinDist);
        if (uNumSamples != 0u) {
            Asura_CommandConsole::Printf(L"pixel sampling width set");
            ConsoleCmd_SetAASampleWidth(0.0f, true, false);
            ConsoleCmd_SetAAMinDist(0.0f, true, false);
        } else {
            Asura_CommandConsole::Printf(L"failed to set pixel sampling width, allowed range is 1.00 to 2.00");
            return false;
        }
    }
    return true;
}










// match: 0x00D6B120
// Asura_ScreenShot_System::SetAddScreenToFPBufferCallback
void Asura_ScreenShot_System::SetAddScreenToFPBufferCallback(void (__cdecl *pfnCB)(const Asura_IntVector_2 &, const Asura_IntVector_2 &, unsigned int, float *))
{
    g_pfnAddScreenToFPBfrCB = pfnCB;
}
// match: 0x00D6B160
// Asura_ScreenShot_System::WriteTGAHeader
unsigned int Asura_ScreenShot_System::WriteTGAHeader(Asura_Stream &xStream, const Asura_IntVector_2 &xSize)
{
    xStream << static_cast<unsigned char>(0);
    xStream << static_cast<unsigned char>(0);
    xStream << static_cast<unsigned char>(2);
    xStream << static_cast<unsigned char>(0);
    xStream << static_cast<unsigned char>(0);
    xStream << static_cast<unsigned char>(0);
    xStream << static_cast<unsigned char>(0);
    xStream << static_cast<unsigned char>(0);
    xStream << static_cast<unsigned short>(0);
    xStream << static_cast<unsigned short>(0);
    xStream << static_cast<unsigned short>(xSize.iX);
    xStream << static_cast<unsigned short>(xSize.iY);
    xStream << static_cast<unsigned char>(32);
    xStream << static_cast<unsigned char>(8);
    return 18u;
}
