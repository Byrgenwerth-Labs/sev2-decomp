#include "Core/Memory/Asura_Mem.h"























// data: 0x01A2CF94
bool Asura_Mem::s_bEnablePrefetch = true;
// match: 0x00CF8770
// stop: MATCH? data_address cannot distinguish the separate ucIgnore statics in this function.
void Asura_Mem::Check_Compare(const void *pMem1, const void *pMem2, unsigned int uBytes)
{

    if (uBytes) {

        ASURA_ASSERT(pMem1, "invalid memcmp ptr");
        ASURA_ASSERT(pMem2, "invalid memcmp ptr");
    }


    ASURA_ASSERT(uBytes < 128 * 1024 * 1024, "suspiciously-large number of bytes to compare");
}
// match: 0x00CF88E0
// stop: MATCH? data_address cannot distinguish the separate ucIgnore statics in this function.
void Asura_Mem::Check_Copy(void *pDest, const void *pSrc, unsigned int uBytes) {

    if (uBytes) {

        ASURA_ASSERT(pDest, "invalid memcpy ptr");
        ASURA_ASSERT(pSrc, "invalid memcpy ptr");
    }


    const char *pcSrc = static_cast<const char *>(pSrc);
    const char *pcDest = static_cast<const char *>(pDest);

    ASURA_ASSERT((pcDest + uBytes <= pcSrc) || (pcSrc + uBytes <= pDest), "memcpy regions overlap");


    ASURA_ASSERT(uBytes < 128 * 1024 * 1024, "suspiciously-large number of bytes to copy");
}
// match: 0x00CF8AD0
// stop: MATCH? data_address cannot distinguish the separate ucIgnore statics in this function.
void Asura_Mem::Check_SafeCopy(void *pDest, const void *pSrc, unsigned int uBytes) {

    if (uBytes) {

        ASURA_ASSERT(pDest, "invalid safe memcpy ptr");
        ASURA_ASSERT(pSrc, "invalid safe memcpy ptr");
    }


    const char *pcSrc = static_cast<const char *>(pSrc);
    const char *pcDest = static_cast<const char *>(pDest);

    ASURA_ASSERT((pcDest + uBytes <= pcSrc) || (pcSrc + uBytes <= pDest), "safe memcpy regions overlap");


    ASURA_ASSERT(uBytes < 128 * 1024 * 1024, "suspiciously-large number of bytes to safe copy");
}
// match: 0x00CF8CC0
// stop: MATCH? data_address cannot distinguish the separate ucIgnore statics in this function.
void Asura_Mem::Check_Move(void *pDest, const void *pSrc, unsigned int uBytes) {

    if (uBytes) {

        ASURA_ASSERT(pDest, "invalid memmove ptr");
        ASURA_ASSERT(pSrc, "invalid memmove ptr");
    }


    ASURA_ASSERT(uBytes < 128 * 1024 * 1024, "suspiciously-large number of bytes to move");
}
// match: 0x00CF8E30
// stop: MATCH? data_address cannot distinguish the separate ucIgnore statics in this function.
void Asura_Mem::Check_Set(void *pMem, int iChar, unsigned int uCount) {
    if (uCount) {

        ASURA_ASSERT(pMem, "invalid memset ptr");
    }
    else if (iChar) {


        ASURA_ASSERTF(!pMem, "attempting to memset 0 bytes - did you mean to set %d bytes to 0 rather than to set 0 bytes to %d?", iChar, iChar);
    }
    ASURA_ASSERT(iChar >= 0 && iChar < 256, "invalid memset value");


    ASURA_ASSERT(uCount < 128 * 1024 * 1024, "suspiciously-large number of bytes to set");
}
