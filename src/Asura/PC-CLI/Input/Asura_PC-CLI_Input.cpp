#include "Input/Asura_Input.h"


















// match: 0x013E7AD0
void Asura_Input::Platform_Initialise()
{
}
// match: 0x013E7B00
void Asura_Input::Platform_Reset()
{
}
// match: 0x013E7B30
void Asura_Input::Platform_EarlyUpdate()
{
}
// match: 0x013E7B60
void Asura_Input::Platform_LateUpdate()
{
}
// match: 0x013E7B90
void Asura_Input::Platform_Shutdown()
{
}

// match: 0x013E7BC0
void Asura_Input::Platform_UpdateInputBuffer(wchar_t *wszBuffer, unsigned int uMaxChars,
    unsigned int &uInputCursorPos, bool (__cdecl *pfnHandleInputOverride)(wchar_t),
    const wchar_t *wszInputBuffer, unsigned int uInputBufferSize)
{
}
// match: 0x013E7BF0
const wchar_t *Asura_Input::Platform_GetKeyStrikeBuffer(unsigned int &uBufferSize)
{
    uBufferSize = s_uInputBufferSize;
    return s_wszInputBuffer;
}
