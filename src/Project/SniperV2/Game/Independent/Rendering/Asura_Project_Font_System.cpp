#include "Rendering/Asura_Font_System.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"


















// match: 0x0168F5A0
void Asura_Font_System::Project_Initialise()
{



}
// match: 0x0168F5D0
void Asura_Font_System::Project_Shutdown()
{
}






// match: 0x0168F600
bool Asura_Font_System::Project_PrintChar(const Asura_Bounding_Rectangle *pxRect, const float fStartX, const float fStartY, float fScale, const unsigned int uColour, const wchar_t wcThisChar)
{



    return false;

}




// match: 0x0168F630
const Asura_Font_Glyph *Asura_Font_System::Project_GetGlyphData(wchar_t wcThisChar, unsigned int uFormat, const Asura_Font_GlyphPage **ppxGlyphPage, bool bAssertIfUndefined)
{



    return NULL;

}


// match: 0x0168F660
float Asura_Font_System::Project_GetCharSpacing(wchar_t wChar, wchar_t wNextChar, float fScale)
{
    return 0.0f;
}
// match: 0x0168F690
float Asura_Font_System::Project_GetWidthOfChar(wchar_t wcChar, float fScale)
{



    return 0.0f;

}
// match: 0x0168F6C0
wchar_t Asura_Font_System::Project_GetUnsupportedGlyphReplacementCharacter()
{
    return L'?';
}
