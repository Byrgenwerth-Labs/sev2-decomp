#include "UnitTest/Asura_UnitTest.h"
#include "Core/Asura_Memheap.h"

// data: 0x01E5C980
bool evilg_Asura_UnitTest_Memheap;

static const unsigned int uASURA_MEMHEAP_TEST_MAX_SAMPLE_NUM = 32768;
static const unsigned int uASURA_MEMHEAP_TEST_MAX_SAMPLE_SIZE = 4096;
static const unsigned int uASURA_MEMHEAP_TEST_NUM_ALLOCS = 150;
static const int iASURA_MEMHEAP_TEST_RAND_SEED = 0xDEADBEEF;

enum ASURA_MEMHEAP_TEST_STAGES {
    ASURA_MEMHEAP_TEST_STAGE1,
    ASURA_MEMHEAP_TEST_STAGE2,
    ASURA_MEMHEAP_TEST_STAGE3,
    ASURA_MEMHEAP_TEST_STAGE5,
    ASURA_MEMHEAP_TEST_NUM_STAGES
};









class Asura_Memory_Page {
public:

    // match: 0x013938C0
    Asura_Memory_Page(unsigned int uPageSize) {

        m_pcBaseMem = NULL;
        m_uMemPointer = 0;
        m_uMemSize = 0;

        m_pcBaseMem = new char[uPageSize];
        if (m_pcBaseMem != NULL)
        {
            m_uMemSize = uPageSize;
        }
    }
    // match: 0x01393DA0
    ~Asura_Memory_Page() {
        delete[] m_pcBaseMem;
    }

    // match: 0x013939F0
    void *GetMemory(unsigned int uSize) {
        void *pRet;
        if (uSize + m_uMemPointer <= m_uMemSize)
        {
            pRet = m_pcBaseMem + m_uMemPointer;
            m_uMemPointer += uSize;
            return pRet;
        }
        ASURA_ASSERT(false, "Out of memory");
        return NULL;
    }
    // match: 0x01393B50
    void *TrimMemory(unsigned int uSize) {
        if (m_uMemPointer >= uSize)
        {
            m_uMemPointer -= uSize;
            return m_pcBaseMem + m_uMemPointer;
        }
        ASURA_ASSERT(false, "Trimming too much");
        return NULL;
    }
    void ClearMemory();
private:
    char *m_pcBaseMem;
    unsigned int m_uMemPointer;
    unsigned int m_uMemSize;
};

































// vtable: 0x019B5D88
class MemHeapGeneralTestsTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public: /* match: 0x01393FA0 */ MemHeapGeneralTestsTest() : PARENT("MemHeap: GeneralTests") {} protected: virtual void PerformTest(); }; /* data: 0x01E5C98C */ MemHeapGeneralTestsTest MemHeapGeneralTestsInstance;

// data: 0x01E5C984
static Asura_Memory_Page *g_pxMemPage = NULL;
// match: 0x01393980
static void *Asura_MemHeap_Test_Alloc(unsigned int uSize)
{
    if (g_pxMemPage != NULL)
    {
        return g_pxMemPage->GetMemory(uSize);
    }
    return NULL;
}
// match: 0x01393AE0
static void *Asura_MemHeap_Test_Trim(unsigned int uSize)
{
    if (g_pxMemPage != NULL)
    {
        return g_pxMemPage->TrimMemory(uSize);
    }
    return NULL;
}
// match: 0x01392170
// stop: relocation CRC: six ucIgnore scopes 12, 31, 48, 65, 78, 95 (from solving the CRC), ours 1, 2, 3, 4, 4, 5 lower: one more per ASURA_UNITTEST_CHECK; no record shows the macro form
void MemHeapGeneralTestsTest::PerformTest() {

    int iHigh;
    int iLow;
    Asura_Random::GetCurrentState(iLow, iHigh);
    Asura_Random::Initialise();
    Asura_Random::SetSeed(iASURA_MEMHEAP_TEST_RAND_SEED);

    for (unsigned int uTestNum = 0; uTestNum < ASURA_MEMHEAP_TEST_NUM_STAGES; ++uTestNum)
    {
        Asura_MemHeap *pxMemHeap = NULL;

        unsigned int uTotal = 0;

        char *pcFixedMem = NULL;

        Asura_Memheap_Core_Details xDetails;


        g_pxMemPage = new Asura_Memory_Page(2 * 1024 * 1024);
        ASURA_UNITTEST_CHECK(g_pxMemPage);
        if (g_pxMemPage == NULL)
        {
            ASURA_ASSERT(false, "Failed to create memory page");
            return;
        }


        switch (uTestNum)
        {
        case ASURA_MEMHEAP_TEST_STAGE1:


            xDetails.m_pfnAllocator = Asura_MemHeap_Test_Alloc;
            xDetails.m_pfnTrimmer = Asura_MemHeap_Test_Trim;

            pxMemHeap = new Asura_MemHeap(xDetails);
            ASURA_UNITTEST_CHECK(pxMemHeap);
            if (pxMemHeap == NULL)
            {
                ASURA_ASSERT(false, "Failed to create memheap");
                delete g_pxMemPage;
                return;
            }

            break;

        case ASURA_MEMHEAP_TEST_STAGE2:



            xDetails.m_pfnAllocator = Asura_MemHeap_Test_Alloc;
            xDetails.m_pfnTrimmer = Asura_MemHeap_Test_Trim;
            xDetails.m_uPageSize = 16 * 1024;
            xDetails.m_uPad = 1024;

            pxMemHeap = new Asura_MemHeap(xDetails);
            ASURA_UNITTEST_CHECK(pxMemHeap);
            if (pxMemHeap == NULL)
            {
                ASURA_ASSERT(false, "Failed to create memheap");
                delete g_pxMemPage;
                return;
            }

            pxMemHeap->EnableThreadSafety();
            break;

        case ASURA_MEMHEAP_TEST_STAGE3:



            xDetails.m_pfnAllocator = Asura_MemHeap_Test_Alloc;
            xDetails.m_pfnTrimmer = Asura_MemHeap_Test_Trim;
            xDetails.m_uPageSize = 2048;
            xDetails.m_uTrim = 4096;

            pxMemHeap = new Asura_MemHeap(xDetails);
            ASURA_UNITTEST_CHECK(pxMemHeap);
            if (pxMemHeap == NULL)
            {
                delete g_pxMemPage;
                ASURA_ASSERT(false, "Failed to create memheap");
                return;
            }
            break;

        case ASURA_MEMHEAP_TEST_STAGE5:




























            pcFixedMem = new char[3 * 1024 * 1024];

            if (pcFixedMem == NULL)
            {
                ASURA_ASSERT(false, "Can't allocate memory");
                return;
            }

            pxMemHeap = new Asura_MemHeap(pcFixedMem, 3 * 1024 * 1024);
            ASURA_UNITTEST_CHECK(pxMemHeap);
            if (pxMemHeap == NULL)
            {
                ASURA_ASSERT(false, "Failed to create memheap");
                return;
            }
            break;
        }






        unsigned int *apuInt[uASURA_MEMHEAP_TEST_NUM_ALLOCS];
        char *pcChar;
        int aiSizes[uASURA_MEMHEAP_TEST_NUM_ALLOCS];
        uTotal = 0;
        for (int i = 0; i < static_cast<int>(uASURA_MEMHEAP_TEST_NUM_ALLOCS); ++i)
        {
            aiSizes[i] = static_cast<int>((static_cast<float>(uASURA_MEMHEAP_TEST_MAX_SAMPLE_SIZE - 2) / static_cast<float>(uASURA_MEMHEAP_TEST_NUM_ALLOCS)) * i + 2.0f);
            apuInt[i] = static_cast<unsigned int *>(pxMemHeap->Alloc(aiSizes[i] * sizeof(unsigned int)));
            ASURA_UNITTEST_CHECK(apuInt[i]);
            for (int j = 0; j < aiSizes[i]; ++j)
            {
                apuInt[i][j] = j % uASURA_MEMHEAP_TEST_MAX_SAMPLE_NUM;
            }


            uTotal += aiSizes[i] * sizeof(unsigned int);
        }







        int iIndex = 0;

        bool bDone = false;
        while (!bDone) {


            iIndex = Asura_Random::GetSeededInt() % uASURA_MEMHEAP_TEST_NUM_ALLOCS;
            if (apuInt[iIndex] == NULL)
            {
                bDone = true;
                for (int i = 0; i < static_cast<int>(uASURA_MEMHEAP_TEST_NUM_ALLOCS); ++i)
                {
                    if (apuInt[i] != NULL)
                    {
                        iIndex = i;
                        bDone = false;
                        break;
                    }
                }
            }
            if (!bDone)
            {
                for (int i = 0; i < aiSizes[iIndex]; ++i)
                {
                    ASURA_UNITTEST_CHECK((apuInt[iIndex][i] == i % uASURA_MEMHEAP_TEST_MAX_SAMPLE_NUM));
                }
                pxMemHeap->Free(apuInt[iIndex]);
                apuInt[iIndex] = NULL;
            }


            unsigned int uAlign = static_cast<unsigned int>(Asura_Maths::Power(2.0f, static_cast<float>(Asura_Random::GetSeededInt() % 5 + 4)));
            unsigned int uBytes = Asura_Random::GetSeededInt() % uASURA_MEMHEAP_TEST_MAX_SAMPLE_SIZE + 2;

            pcChar = static_cast<char *>(pxMemHeap->Alloc(uBytes, uAlign));
            ASURA_UNITTEST_CHECK(reinterpret_cast<ptr_uint>(pcChar) % uAlign == 0); // RULE-EXCEPTION: R4, the condition string in the target spells reinterpret_cast<ptr_uint>(pcChar)
            pxMemHeap->Free(pcChar);





        }


        for (int i = 0; i < static_cast<int>(uASURA_MEMHEAP_TEST_NUM_ALLOCS); ++i)
        {

            int iInitialSize = static_cast<int>(aiSizes[i] * Asura_Random::GetFloat(0.5f, 1.5f));
            iInitialSize = iInitialSize; // RULE-EXCEPTION: R17, PDB line 347 has its own entry (+0xD0A) that loads iInitialSize and stores it back

            apuInt[i] = static_cast<unsigned int *>(pxMemHeap->Alloc(iInitialSize * sizeof(unsigned int)));
            ASURA_UNITTEST_CHECK(apuInt[i]);
            for (int j = 0; j < iInitialSize; ++j)
            {
                apuInt[i][j] = j % uASURA_MEMHEAP_TEST_MAX_SAMPLE_NUM;
            }


            apuInt[i] = static_cast<unsigned int *>(pxMemHeap->Realloc(apuInt[i], aiSizes[i] * sizeof(unsigned int)));
            ASURA_UNITTEST_CHECK(apuInt[i]);


            for (int j = 0; j < Asura_Maths::Min(iInitialSize, aiSizes[i]); ++j)
            {
                ASURA_UNITTEST_CHECK((apuInt[i][j] == j % uASURA_MEMHEAP_TEST_MAX_SAMPLE_NUM));
            }


            if (aiSizes[i] > iInitialSize)
            {
                for (int j = iInitialSize; j < aiSizes[i]; ++j)
                {
                    apuInt[i][j] = j % uASURA_MEMHEAP_TEST_MAX_SAMPLE_NUM;
                }
            }






            pxMemHeap->Free(apuInt[i]);
        }


        switch (uTestNum)
        {
        case ASURA_MEMHEAP_TEST_STAGE1:
            delete pxMemHeap;
            break;

        case ASURA_MEMHEAP_TEST_STAGE2:
            delete pxMemHeap;
            break;

        case ASURA_MEMHEAP_TEST_STAGE3:
            delete pxMemHeap;
            break;







        case ASURA_MEMHEAP_TEST_STAGE5:
            delete pxMemHeap;
            delete[] pcFixedMem;
            break;
        }

        delete g_pxMemPage;
        g_pxMemPage = NULL;
    }

    Asura_Random::SetCurrentState(iLow, iHigh);
}
