#include "Cutscene/Asura_FMVSubtitles.h"
















// match: 0x0150D7D0
bool Asura_FMVSubtitles::Project_ShouldDisplaySubtitles(const wchar_t *wszText)
{
    return true;
}

// match: 0x0150D800
unsigned int Asura_FMVSubtitles::Project_GetTextARGB()
{
    return 0xFFFFFFFF;
}
