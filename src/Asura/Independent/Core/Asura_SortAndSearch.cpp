#include "Core/Asura_SortAndSearch.h"



















// match: 0x00CD7B30
void Asura_SortAndSearch::Qsort(void *pData, unsigned int uNumElements, unsigned int uElementSize, int (__cdecl *CompareElements)(const void *, const void *))
{
    qsort(pData, uNumElements, uElementSize, CompareElements);
}

// match: 0x00CD7BA0
template <>
int Asura_SortAndSearch::SortAscending<int>(const void *pData1, const void *pData2)
{
    const int &iData1 = *static_cast<const int *>(pData1);
    const int &iData2 = *static_cast<const int *>(pData2);
    return iData1 - iData2;
}

// match: 0x00CD7BF0
template <>
int Asura_SortAndSearch::SortDescending<int>(const void *pData1, const void *pData2)
{
    const int &iData1 = *static_cast<const int *>(pData1);
    const int &iData2 = *static_cast<const int *>(pData2);
    return iData2 - iData1;
}

// match: 0x00CD7C40
template <>
int Asura_SortAndSearch::SortAscending<float>(const void *pData1, const void *pData2)
{
    const float &fData1 = *static_cast<const float *>(pData1);
    const float &fData2 = *static_cast<const float *>(pData2);
    return static_cast<int>(fData1 - fData2);
}

// match: 0x00CD7CA0
template <>
int Asura_SortAndSearch::SortDescending<float>(const void *pData1, const void *pData2)
{
    const float &fData1 = *static_cast<const float *>(pData1);
    const float &fData2 = *static_cast<const float *>(pData2);
    return static_cast<int>(fData2 - fData1);
}

// match: 0x00CD7D00
int Asura_SortAndSearch::SortAscendingInt(const void *pData1, const void *pData2)
{
    return SortAscending<int>(pData1, pData2);
}

// match: 0x00CD7D60
int Asura_SortAndSearch::SortDescendingInt(const void *pData1, const void *pData2)
{
    return SortDescending<int>(pData1, pData2);
}

// match: 0x00CD7DC0
int Asura_SortAndSearch::SortAscendingFloat(const void *pData1, const void *pData2)
{
    return SortAscending<float>(pData1, pData2);
}

// match: 0x00CD7E20
int Asura_SortAndSearch::SortDescendingFloat(const void *pData1, const void *pData2)
{
    return SortDescending<float>(pData1, pData2);
}

// match: 0x00CD7E80
int Asura_SortAndSearch::SortAscendingUint(const void *pData1, const void *pData2)
{
    return SortAscending<unsigned int>(pData1, pData2);
}

// match: 0x00CD7EE0
int Asura_SortAndSearch::SortDescendingUint(const void *pData1, const void *pData2)
{
    return SortDescending<unsigned int>(pData1, pData2);
}

// match: 0x00CD7F40
int SortAscendingByHashID(const void *pData1, const void *pData2)
{
    return Asura_SortAndSearch::SortAscendingByHashID<Asura_SortAndSearch_HashIDUnitTestClass *>(pData1, pData2);
}


// match: 0x00CD7FA0
ASURA_UNITTEST_TEST(Quicksort, SortAndSearch) // vtable: 0x01938990 // data: 0x01B7BED4 // match: 0x00CD9870
{
    float afNumbers1[8] = { 4.0f, 9.0f, -5.0f, -2.0f, 4.0f, 8.0f, -3.0f, 0.0f };
    float afNumbers2[8] = { 4.0f, 9.0f, -5.0f, -2.0f, 4.0f, 8.0f, -3.0f, 0.0f };
    int aiNumbers1[8] = { 4, 9, -5, -2, 4, 8, -3, 0 };
    int aiNumbers2[8] = { 4, 9, -5, -2, 4, 8, -3, 0 };
    unsigned int auNumbers3[8] = { 0x40000000, 0x90000000, 0x50000000, 0x20000000, 0xC0000000, 0x80000000, 0xF0000000, 0 };
    unsigned int auNumbers4[8] = { 0x40000000, 0x90000000, 0x50000000, 0x20000000, 0xC0000000, 0x80000000, 0xF0000000, 0 };

    const float afSortedAscending[8] = { -5.0f, -3.0f, -2.0f, 0.0f, 4.0f, 4.0f, 8.0f, 9.0f };
    const float afSortedDescending[8] = { 9.0f, 8.0f, 4.0f, 4.0f, 0.0f, -2.0f, -3.0f, -5.0f };
    const int aiSortedAscending[8] = { -5, -3, -2, 0, 4, 4, 8, 9 };
    const int aiSortedDescending[8] = { 9, 8, 4, 4, 0, -2, -3, -5 };
    const unsigned int auSortedAscending[8] = { 0, 0x20000000, 0x40000000, 0x50000000, 0x80000000, 0x90000000, 0xC0000000, 0xF0000000 };
    const unsigned int auSortedDescending[8] = { 0xF0000000, 0xC0000000, 0x90000000, 0x80000000, 0x50000000, 0x40000000, 0x20000000, 0 };

    Asura_SortAndSearch_HashIDUnitTestClass axHashIDs[8];
    Asura_SortAndSearch_HashIDUnitTestClass *apxHashIDs[8];

    for (unsigned int u = 0; u < 8; ++u) {
        axHashIDs[u].SetHashID(auNumbers3[u]);
        apxHashIDs[u] = &axHashIDs[u];
    }

    Asura_SortAndSearch::Quicksort(afNumbers1, 8, Asura_SortAndSearch::SortAscendingFloat);
    Asura_SortAndSearch::Qsort(afNumbers2, 8, sizeof(float), Asura_SortAndSearch::SortDescendingFloat);
    Asura_SortAndSearch::Quicksort(aiNumbers1, 8, Asura_SortAndSearch::SortAscendingInt);
    Asura_SortAndSearch::Qsort(aiNumbers2, 8, sizeof(int), Asura_SortAndSearch::SortDescendingInt);
    Asura_SortAndSearch::Qsort(auNumbers3, 8, sizeof(unsigned int), Asura_SortAndSearch::SortAscendingUint);
    Asura_SortAndSearch::Quicksort(auNumbers4, 8, Asura_SortAndSearch::SortDescendingUint);
    Asura_SortAndSearch::Quicksort(apxHashIDs, 8, SortAscendingByHashID);

    for (unsigned int u = 0; u < 8; ++u) {
        ASURA_UNITTEST_CHECK_EQUAL(afSortedAscending[u], afNumbers1[u]);
        ASURA_UNITTEST_CHECK_EQUAL(afSortedDescending[u], afNumbers2[u]);
        ASURA_UNITTEST_CHECK_EQUAL(aiSortedAscending[u], aiNumbers1[u]);
        ASURA_UNITTEST_CHECK_EQUAL(aiSortedDescending[u], aiNumbers2[u]);
        ASURA_UNITTEST_CHECK_EQUAL(auSortedAscending[u], auNumbers3[u]);
        ASURA_UNITTEST_CHECK_EQUAL(auSortedDescending[u], auNumbers4[u]);
        ASURA_UNITTEST_CHECK_EQUAL(auSortedAscending[u], apxHashIDs[u]->GetHashID());
    }
}

// match: 0x00CD9070
ASURA_UNITTEST_TEST(QuicksortStrings, SortAndSearch) // vtable: 0x019389C8 // data: 0x01B7BEEC // match: 0x00CD9A90
{
    const char *aszStrings1[4] = { "banana", "Pear", "Banana", "apple" };
    const char *aszStrings2[4] = { "banana", "Pear", "Banana", "apple" };
    const char *aszSortedStrings1[4] = { "Banana", "Pear", "apple", "banana" };
    const char *aszSortedStrings2[4] = { "apple", "banana", "Banana", "Pear" };

    Asura_SortAndSearch::Quicksort(aszStrings1, 4, Asura_SortAndSearch::SortStringsCaseSensitive);
    Asura_SortAndSearch::Quicksort(aszStrings2, 4, Asura_SortAndSearch::SortStringsCaseInsensitive);


    for (unsigned int u = 0; u < 4; ++u) {
        ASURA_UNITTEST_CHECK(!stricmp(aszStrings1[u], aszSortedStrings1[u]));
        ASURA_UNITTEST_CHECK(!stricmp(aszStrings2[u], aszSortedStrings2[u]));
    }
}
