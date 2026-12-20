#include "ChunkSystem/Asura_Chunk_Font.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_TextureManagement.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Rendering/Asura_Font_System.h"

struct Asura_Font_Glyph_V3 {
    float u;
    float v;
    float width;
    wchar_t wcThisChar;
    unsigned short usKerningIndex;
};























































































































































// match: 0x00C29E60
bool Asura_Chunk_Font::Process(int fileHandle) const
{



    Asura_Font *pxNewFont = new Asura_Font();


    switch (Version) {
    case 3:
    case 4:
        {













































































































            Asura_Chunk_File_Stream xStream(fileHandle);

            char acTextureFileName[100];
            xStream.Read(100u, acTextureFileName);





            Asura_PrintfToBfr(pxNewFont->m_szFileName, "\\fonts\\%s", 100u, true, acTextureFileName);





            int iStrLen = 0;
            for (; ; ++iStrLen) {
                if (pxNewFont->m_szFileName[iStrLen] == '.') break;
                if (pxNewFont->m_szFileName[iStrLen] == '\0') break;
            }


            pxNewFont->m_szFileName[iStrLen] = '\0';


            xStream >> pxNewFont->m_fFontHeight;
            xStream >> pxNewFont->m_uNumGlyphPages;

            if (Version == 4) {
                xStream >> pxNewFont->m_bIsDistanceFieldFont;
            }
            pxNewFont->m_pxGlyphPages = new Asura_Font_GlyphPage[pxNewFont->m_uNumGlyphPages];
            if (!pxNewFont->m_pxGlyphPages) {

                ASURA_ASSERT(false, "out of memory");
                delete pxNewFont;
                return false;
            }



            for (unsigned int uPage = 0; uPage < pxNewFont->m_uNumGlyphPages; ++uPage) {

                Asura_Font_GlyphPage &xThisPage = pxNewFont->m_pxGlyphPages[uPage];




                xStream.Read(100u, xThisPage.m_acTextureFileName);

                xStream >> xThisPage.m_iFontTextureIndex;
                int iNastyPointerPad; xStream >> iNastyPointerPad;
                xStream >> xThisPage.m_wcRangeMin;
                xStream >> xThisPage.m_wcRangeMax;
                xStream >> xThisPage.m_uTexWidth;
                xStream >> xThisPage.m_uTexHeight;
                xStream >> xThisPage.m_uNumChars;




                xThisPage.m_iFontTextureIndex = Asura_Texture_Management::GetTextureIndex(xThisPage.m_acTextureFileName);
                if (xThisPage.m_iFontTextureIndex == -1) {


                    xThisPage.m_iFontTextureIndex = Asura_Texture_Management::AddTexture(xThisPage.m_acTextureFileName, NULL);
                }
                xThisPage.m_pxGlyphArray = new Asura_Font_Glyph[xThisPage.m_uNumChars];

                if (!xThisPage.m_pxGlyphArray) {

                    ASURA_ASSERT(false, "out of memory");
                    delete pxNewFont;
                    return false;
                }


                if (Version == 3) {


                    Asura_Font_Glyph_V3 xTempGlyph;
                    for (unsigned int uGlyph = 0; uGlyph < xThisPage.m_uNumChars; ++uGlyph) {
                        Asura_FileAccess::ReadData(fileHandle, &xTempGlyph, sizeof(Asura_Font_Glyph_V3), false);
                        xThisPage.m_pxGlyphArray[uGlyph].u = xTempGlyph.u;
                        xThisPage.m_pxGlyphArray[uGlyph].v = xTempGlyph.v;
                        xThisPage.m_pxGlyphArray[uGlyph].width = xTempGlyph.width;
                        xThisPage.m_pxGlyphArray[uGlyph].wcThisChar = xTempGlyph.wcThisChar;
                        xThisPage.m_pxGlyphArray[uGlyph].usKerningIndex = xTempGlyph.usKerningIndex;
                    }
                } else {


                    xStream.Read(sizeof(Asura_Font_Glyph) * xThisPage.m_uNumChars, xThisPage.m_pxGlyphArray);
                }
            }
        }
        break;

    default:
        {
        ASURA_ASSERT(false, "Unsupported version number");
        return false;
        }
    }


    if (!Asura_Font_System::StoreFontDetails(pxNewFont)) {

        ASURA_ASSERT(0, "ERROR - Could not process new font");
        delete pxNewFont;
        pxNewFont = NULL;
    }



    if (pxNewFont) {

        for (unsigned int uPage = 0; uPage < pxNewFont->m_uNumGlyphPages; ++uPage) {

            Asura_Font_GlyphPage &xThisPage = pxNewFont->m_pxGlyphPages[uPage];
            const float fUOffset = 0.5f / (float)xThisPage.m_uTexWidth;
            const float fVOffset = 0.5f / (float)xThisPage.m_uTexHeight;
            for (unsigned int uGlyph = 0; uGlyph < xThisPage.m_uNumChars; ++uGlyph) {

                Asura_Font_Glyph &xGlyph = xThisPage.m_pxGlyphArray[uGlyph];
                xGlyph.u -= fUOffset;
                xGlyph.v -= fVOffset;
            }
        }
    }

    return true;
}


























// match: 0x00C2AC10
bool Asura_Chunk_Font_Kerning::Process(int iFileHandle) const
{
    ASURA_ASSERT(Version == VERSION, "Unsupported version number");

    Asura_Chunk_File_Stream xStream(iFileHandle);

    unsigned int uNumEntries;
    xStream >> uNumEntries;

    Asura_Font_KerningData *pxKerningData = new Asura_Font_KerningData[uNumEntries];
    xStream.Read(uNumEntries * sizeof(Asura_Font_KerningData), pxKerningData);

    if (!Asura_Font_System::StoreKerningData(pxKerningData, uNumEntries)) {

        delete[] pxKerningData;
    }


    return true;
}
