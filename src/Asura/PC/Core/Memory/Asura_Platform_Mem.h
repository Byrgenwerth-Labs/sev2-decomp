#pragma once
















































// match: 0x00B3E600
inline void *Asura_Mem::Platform_Set(void *pMem, int iChar, unsigned int uCount)
{
    return memset(pMem, iChar, uCount);
}
// match: 0x00BAEB10
inline void Asura_Mem::Platform_PreFetchData(const void *pData, const unsigned int uNumBytes)
{























}
