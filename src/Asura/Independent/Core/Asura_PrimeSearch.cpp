#include "Core/Asura_PrimeSearch.h"














// data: 0x01938190
const int Asura_PrimeSearch::s_aiPrimeArray[] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41,
    43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97,
    101, 103, 107, 109, 113, 127, 131, 137, 149, 151,
    157, 163, 167, 173, 179, 181, 191, 193, 197, 199,
    211, 223, 227, 229, 233, 241, 251, 509, 1009,
    2099, 5003, 7411, 9901, 13001
};

// match: 0x00CD4030
// stop: MATCH? data_address cannot distinguish the two ucIgnore statics in this constructor.
Asura_PrimeSearch::Asura_PrimeSearch(int iNumElements)
{
    ASURA_ASSERT(iNumElements > 0, "No elements in list");
    ASURA_ASSERT(iNumElements < 12852, "Too many elements, risks overflow in quadratic");

    m_iMaxElements = iNumElements;
    Regenerate();
}
// match: 0x00CD4150
void Asura_PrimeSearch::Restart()
{
    m_iCurrentPosition = Asura_Random::GetInt(0, m_iMaxElements - 1);
    m_iSearches = 0;
}
// match: 0x00CD41D0
// stop: MATCH? data_address cannot distinguish the two ucIgnore statics in Regenerate.
void Asura_PrimeSearch::Regenerate() {
    int iRandomA = Asura_Random::GetInt(1, 13);
    int iRandomB = Asura_Random::GetInt(1, 7);
    int iRandomC = Asura_Random::GetInt(1, 5);

    m_iSkip = iRandomA * m_iMaxElements * m_iMaxElements + iRandomB * m_iMaxElements + iRandomC;
    m_iSkip &= 0x3fffffff;

    Restart();

    m_piCurrentPrime = s_aiPrimeArray;


    int iNumEntries = sizeof(s_aiPrimeArray) / sizeof(s_aiPrimeArray[0]);


    ASURA_ASSERT(iNumEntries > 0, "No entries in prime array?!");
    ASURA_ASSERT(s_aiPrimeArray[iNumEntries - 1] > m_iMaxElements, "Number of elements too large for prime search. Add more entries to the s_aiPrimeArray table");


    while (*m_piCurrentPrime < m_iMaxElements) {

        ++m_piCurrentPrime;
    }

    int iTest = m_iSkip % *m_piCurrentPrime;
    if (iTest == 0) {

        ++m_iSkip;
    }
}
// match: 0x00CD43D0
int Asura_PrimeSearch::GetNext()
{
    if (Done()) {

        return -1;
    }

    int iNextMember = m_iCurrentPosition;
#pragma warning(suppress : 4127) // VC9 emits the constant loop test at line 85.
    while (true) {

        iNextMember += m_iSkip;
        iNextMember %= *m_piCurrentPrime;
        ++m_iSearches;

        if (iNextMember < m_iMaxElements) {

            m_iCurrentPosition = iNextMember;
            return m_iCurrentPosition;
        }
        else if (Done()) {

            return -1;
        }
    }
}
