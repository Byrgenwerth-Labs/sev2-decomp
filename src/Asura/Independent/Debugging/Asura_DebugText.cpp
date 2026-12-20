#include "Debugging/Asura_DebugText.h"
#include "Core/Asura_TextureManagement.h"
#include "Debugging/Asura_Assert.h"
#include "Rendering/Asura_Render.h"
#include <stdarg.h>

// guess: flag names from the alignment tests and the packed block ID and frame count.
#define DEBUGTEXT_RIGHT 0x01
#define DEBUGTEXT_CENTRE_X 0x02
#define DEBUGTEXT_MULTILINE 0x04
#define DEBUGTEXT_CENTRE_Y 0x08
#define DEBUGTEXT_ID_MASK 0x00FF0000
#define DEBUGTEXT_FRAME_SHIFT 24
#define DEBUGTEXT_FRAME_MASK 0xFF000000

// guess: glyph size and texture dimensions from the overlay coordinates.
#define DEBUGTEXT_WIDTH 10.0f
#define DEBUGTEXT_HEIGHT 14.0f
#define DEBUGTEXT_TEXTURE_SIZE 256.0f

// data: 0x01A2D328
static const char *FontFilename = "\\tools\\font.dds";
// data: 0x01A2D32C
static unsigned int dbg_uDefaultTextInitialX = 4;
// data: 0x01A2D330
static unsigned int dbg_uDefaultTextInitialY = 4;

// data: 0x01B9BC70
char Asura_DebugText::s_acTextBuffer[8192];
// data: 0x01B9DC70
unsigned int Asura_DebugText::s_uNumCharsUsed;
// data: 0x01B9DC74
unsigned int Asura_DebugText::s_uNumTextBlocksUsed;
// data: 0x01B9F084
unsigned int Asura_DebugText::s_uDefaultTextX = dbg_uDefaultTextInitialX;
// data: 0x01B9F088
unsigned int Asura_DebugText::s_uDefaultTextY = dbg_uDefaultTextInitialY;
// data: 0x01B9DC78
Asura_DebugTextBlock Asura_DebugText::s_axDebugTextBlocks[256];
// data: 0x01B9F078
int Asura_DebugText::s_iFontTextureIndex;
// data: 0x01B9F07C
void (__cdecl *Asura_DebugText::s_pfnPlatformOverride)(const Asura_DebugTextBlock *);
// match: 0x00D61140
void Asura_DebugText::Initialise()
{
    s_iFontTextureIndex = Asura_Texture_Management::AddTextureWithResetGroup(FontFilename, 1, NULL);
    s_uNumTextBlocksUsed = 0;
    s_uNumCharsUsed = 0;
}
// match: 0x00D611C0
void Asura_DebugText::Shutdown()
{
    s_uNumTextBlocksUsed = 0;
    s_uNumCharsUsed = 0;
}
// match: 0x00D61210
void Asura_DebugText::Reset()
{
    Shutdown();
    Initialise();
}
// match: 0x00D61260
void Asura_DebugText::AddTextBlock_Internal(const unsigned int uX, const unsigned int uY, const unsigned int uARGB, const int iFormatFlags, const char *szString, va_list &xVAList)
{





    if (s_uNumTextBlocksUsed < _countof(s_axDebugTextBlocks)) {

        int iNumCharsRemaining = sizeof(s_acTextBuffer) - s_uNumCharsUsed;

        if (iNumCharsRemaining < 0) {

            ASURA_ASSERT(iNumCharsRemaining >= 0, "Sanity check");
        } else {
            if (iNumCharsRemaining == 0) {
                return;
            }


            { // PDB scope +0x98..+0x228 starts after the full-buffer return.
                Asura_PrintfToBfr(&s_acTextBuffer[s_uNumCharsUsed], szString, xVAList, iNumCharsRemaining, true);



                unsigned int uRequestedID = iFormatFlags & DEBUGTEXT_ID_MASK;
                unsigned int uBlockToUse = s_uNumTextBlocksUsed;

                if (uRequestedID) {

                    for (uBlockToUse = 0; uBlockToUse < s_uNumTextBlocksUsed; ++uBlockToUse) {
                        // NOTE: the original also clears non-ID flags on every block it examines.
                        unsigned int uBlockID = s_axDebugTextBlocks[uBlockToUse].iFormatFlags &= DEBUGTEXT_ID_MASK;
                        if (uBlockID == uRequestedID) {

                            break;
                        }
                    }
                }

                s_axDebugTextBlocks[uBlockToUse].uX = uX;
                s_axDebugTextBlocks[uBlockToUse].uY = uY;
                if (iFormatFlags & DEBUGTEXT_FRAME_MASK) {

                    s_axDebugTextBlocks[uBlockToUse].iFormatFlags = iFormatFlags;

                }
                else {

                    s_axDebugTextBlocks[uBlockToUse].iFormatFlags = iFormatFlags | (1 << DEBUGTEXT_FRAME_SHIFT);
                }
                s_axDebugTextBlocks[uBlockToUse].uARGB = uARGB;
                ASURA_ASSERT(uARGB & 0xff000000, "Did you intend to make a fully alpha'd debug text block?");
                s_axDebugTextBlocks[uBlockToUse].szText = &s_acTextBuffer[s_uNumCharsUsed];
                s_uNumCharsUsed += Asura_StringUtil::GetLength(s_axDebugTextBlocks[uBlockToUse].szText) + 1;


                if (uBlockToUse == s_uNumTextBlocksUsed) {
                    ++s_uNumTextBlocksUsed;
                }
            }
        }
    }
}
// match: 0x00D61530
void Asura_DebugText::AddDefaultTextBlock(const unsigned int uARGB, const int iFormatFlags, const char *szString, ...)
{
    va_list ap;


    va_start(ap, szString);
    AddTextBlock_Internal(s_uDefaultTextX, s_uDefaultTextY++, uARGB, iFormatFlags, szString, ap);
    va_end(ap);
}
// match: 0x00D61600
void Asura_DebugText::AddTextBlock(const unsigned int uX, const unsigned int uY, const unsigned int uARGB, const int iFormatFlags, const char *szString, ...)
{
    va_list ap;


    va_start(ap, szString);
    AddTextBlock_Internal(uX, uY, uARGB, iFormatFlags, szString, ap);
    va_end(ap);
}
// match: 0x00D616B0
void Asura_DebugText::RenderAll()
{


    Asura_Render::AllowFullScreenRendering();
    Asura_Render::Overlay.m_bNonRotated = true;

    unsigned int uNumTextBlocks = s_uNumTextBlocksUsed;
    while (s_uNumTextBlocksUsed) {

        Asura_DebugTextBlock *pxTextBlock = &s_axDebugTextBlocks[--s_uNumTextBlocksUsed];
        if (s_pfnPlatformOverride) {

            s_pfnPlatformOverride(pxTextBlock);
            continue;
        }

        float fX = pxTextBlock->uX * DEBUGTEXT_WIDTH;
        float fY = pxTextBlock->uY * DEBUGTEXT_HEIGHT;
        if (pxTextBlock->iFormatFlags) {

            int iLengthOfString = Asura_StringUtil::GetLength(pxTextBlock->szText);

            if (pxTextBlock->iFormatFlags & DEBUGTEXT_RIGHT) {

                fX -= iLengthOfString * DEBUGTEXT_WIDTH;
            }
            else if (pxTextBlock->iFormatFlags & DEBUGTEXT_CENTRE_X) {

                fX -= iLengthOfString * DEBUGTEXT_WIDTH / 2.0f;
            }
        }

        unsigned int uLines = 0;
        if (pxTextBlock->iFormatFlags & (DEBUGTEXT_MULTILINE | DEBUGTEXT_CENTRE_Y)) {

            uLines = Asura_StringUtil::CountInstancesOfCharacter(pxTextBlock->szText, '\n') + 1;
            if (pxTextBlock->iFormatFlags & DEBUGTEXT_CENTRE_Y) {

                fY -= uLines * DEBUGTEXT_HEIGHT / 2.0f;
            }
        }


        Asura_Render::Overlay.Colour = pxTextBlock->uARGB;
        Asura_Render::Overlay.TextureIndex = s_iFontTextureIndex;
        Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;

        const float fInitialX = fX;

        Asura_Render::Overlay.Y[0] = fY;
        Asura_Render::Overlay.Y[1] = fY;
        Asura_Render::Overlay.Y[2] = fY + DEBUGTEXT_HEIGHT;
        Asura_Render::Overlay.Y[3] = fY + DEBUGTEXT_HEIGHT;

        char *pcStringPtr = pxTextBlock->szText;
        while (*pcStringPtr) {

            char cChar = *pcStringPtr++;

            if (cChar != ' ') {

                if (cChar == '\n' && uLines) {

                    fY += DEBUGTEXT_HEIGHT;
                    fX = fInitialX - DEBUGTEXT_WIDTH;

                    Asura_Render::Overlay.Y[0] = fY;
                    Asura_Render::Overlay.Y[1] = fY;
                    Asura_Render::Overlay.Y[2] = fY + DEBUGTEXT_HEIGHT;
                    Asura_Render::Overlay.Y[3] = fY + DEBUGTEXT_HEIGHT;

                } else {

                    float fTopLeftU = (((cChar & 0xF) << 4) + 1) / DEBUGTEXT_TEXTURE_SIZE;
                    float fTopLeftV = (((cChar >> 4) << 4) + 1) / DEBUGTEXT_TEXTURE_SIZE;
                    float fDelta = 0.0f;
                    float fDeltaWidth = DEBUGTEXT_WIDTH / DEBUGTEXT_TEXTURE_SIZE + fDelta;
                    float fDeltaHeight = DEBUGTEXT_HEIGHT / DEBUGTEXT_TEXTURE_SIZE + fDelta;

                    Asura_Render::Overlay.U[0] = fTopLeftU + fDelta;
                    Asura_Render::Overlay.V[0] = fTopLeftV + fDelta;
                    Asura_Render::Overlay.U[1] = fTopLeftU + fDeltaWidth;
                    Asura_Render::Overlay.V[1] = fTopLeftV + fDelta;
                    Asura_Render::Overlay.U[2] = fTopLeftU + fDeltaWidth;
                    Asura_Render::Overlay.V[2] = fTopLeftV + fDeltaHeight;
                    Asura_Render::Overlay.U[3] = fTopLeftU + fDelta;
                    Asura_Render::Overlay.V[3] = fTopLeftV + fDeltaHeight;

                    Asura_Render::Overlay.X[0] = fX;
                    Asura_Render::Overlay.X[3] = fX;
                    Asura_Render::Overlay.X[1] = fX + DEBUGTEXT_WIDTH;
                    Asura_Render::Overlay.X[2] = fX + DEBUGTEXT_WIDTH;

                    Asura_Render::Overlay.Render(false);
                }
            }
            fX += DEBUGTEXT_WIDTH;
        }
    }
    Asura_Render::FlushDisplay();
    s_uNumCharsUsed = 0;


    for (unsigned int u = 0; u < uNumTextBlocks; ++u) {

        Asura_DebugTextBlock *pxTextBlock = &s_axDebugTextBlocks[u];
        int iFramesRemaining = pxTextBlock->iFormatFlags >> DEBUGTEXT_FRAME_SHIFT;
        --iFramesRemaining;
        if (iFramesRemaining) {

            pxTextBlock->iFormatFlags &= ~DEBUGTEXT_FRAME_MASK;
            pxTextBlock->iFormatFlags |= iFramesRemaining << DEBUGTEXT_FRAME_SHIFT;
            AddTextBlock(pxTextBlock->uX, pxTextBlock->uY, pxTextBlock->uARGB, pxTextBlock->iFormatFlags, "%s", pxTextBlock->szText);
        }
    }


    s_uDefaultTextX = dbg_uDefaultTextInitialX;
    s_uDefaultTextY = dbg_uDefaultTextInitialY;
}
