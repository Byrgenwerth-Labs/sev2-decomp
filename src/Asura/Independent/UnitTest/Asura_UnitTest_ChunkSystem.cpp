#include "UnitTest/Asura_UnitTest.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "ChunkSystem/Asura_SaveBlock.h"
#include "LoadAndSave/Asura_LoadAndSave.h"
#include "Rendering/Asura_Colour.h"

// data: 0x01E59380
bool evilg_Asura_UnitTest_ChunkSystem;

static const unsigned int g_uZero = 0;
static const unsigned int g_uMax = UINT_MAX;
static const unsigned int g_uMagic = 0xABCDEF25;

static const unsigned short g_usZero = 0;
static const unsigned short g_usMax = USHRT_MAX;

static const char g_cA = 'a';
static const char g_cB = 'b';

static const char g_cZero = '0';
static const char g_cCr = '\r';
static const char g_cCrlf = '\n';
static const char g_cTab = '\t';
static const char g_cW = 'w';
static const char g_cX = 'x';
static const char g_cZ = 'z';

static const unsigned char g_ucZero = 0;
static const unsigned char g_ucCharMax = UCHAR_MAX;

static const bool g_bTrue = true;
static const bool g_bFalse = false;

static const int g_iZero = 0;
static const int g_iOne = 1;
static const int g_iMinusOne = -1;
static const int g_iMin = INT_MIN;
static const int g_iMax = INT_MAX;

static const short g_sZero = 0;
static const short g_sOne = 1;
static const short g_sMinusOne = -1;
static const short g_sMin = SHRT_MIN;
static const short g_sMax = SHRT_MAX;



// data: 0x019A64CC
static const float g_fZero = 0.0f;
// data: 0x01E59384
static const float g_fMax = LargeFloat;
// data: 0x01E59388
static const float g_fMin = -LargeFloat;




























// data: 0x01E5938C
static Asura_HalfFloat g_xAhfZero(0.0f);
// data: 0x01E59390
static Asura_HalfFloat g_xAhfMinusOne(-1.0f);
// data: 0x01E59394
static Asura_HalfFloat g_xAhf(990.0f);
// data: 0x01E59398
static Asura_Quat g_xAq(0.0f, 0.0f, 0.0f, 1.0f);

// data: 0x01E593A8
static Asura_Comp_Quat g_xAcq;
// data: 0x01E593AC
static Asura_Comp_Quat_Fast g_xAcqf;
// data: 0x01E593B0
static Asura_Euler_3 g_xAe3(0.0f, 0.0f, 1.0f);
// data: 0x01E593BC
static Asura_RGBA g_xArgba(0.0f, 0.0f, 1.0f, 1.0f);
// data: 0x01E593CC
static Asura_String g_xAs("this is an Asura string\n");
// data: 0x01E593D8
static Asura_Vector_2 g_xAv2(0.0f, 0.0f);
// data: 0x01E593E0
static Asura_Vector_3 g_xAv3(0.0f, 1.0f, 0.0f);
// data: 0x01E59410
static Asura_AVector3 g_xAav3(0.0f, 1.0f, 0.0f);

// data: 0x01E593EC
static Asura_Matrix_3x3 g_xAm3x3(0.0f, 1.0f, 0.0f,
                                 1.0f, 0.0f, 1.0f,
                                 1.0f, 0.0f, 1.0f);
// data: 0x01E59420
static Asura_AMatrix3x3 g_xAam3x3(0.0f, 0.0f, 0.0f,
                                  1.0f, 1.0f, 1.0f,
                                  0.0f, 1.0f, 1.0f);
// data: 0x019A64D0
static const Asura_Bounding_Box g_xAbb = { 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f };
// data: 0x01E59450
static Asura_String g_xWString("wxy");

// match: 0x01242A60
static void InitialiseGlobals()
{
    static bool bGlobalsInitialised = false;
    if (bGlobalsInitialised) {

        return;
    }

    g_xAcq = g_xAq;
    g_xAcqf = g_xAq;






    bGlobalsInitialised = true;
}

// vtable: 0x019A7120
class Asura_UnitTest_ChunkSystem : public Asura_UnitTest_Test {
    Asura_UnitTest_ChunkSystem(const Asura_UnitTest_ChunkSystem &);
    Asura_UnitTest_ChunkSystem();
    Asura_UnitTest_ChunkSystem &operator=(const Asura_UnitTest_ChunkSystem &);

protected:
    typedef Asura_UnitTest_Test PARENT;





    // match: 0x01244C10
    Asura_UnitTest_ChunkSystem(const char *szName)
        : PARENT(szName) {}

    void DoStreamTestBasicTypesWrite(Asura_Chunk_Stream &);
    void DoStreamTestAsuraTypesWrite(Asura_Chunk_Stream &);
    void DoStreamTestOtherWrite(Asura_Chunk_Stream &);
    void DoStreamTestBasicTypesRead(Asura_Chunk_Stream &);
    void DoStreamTestAsuraTypesRead(Asura_Chunk_Stream &);
    void DoStreamTestOtherRead(Asura_Chunk_Stream &, bool);
    void DoStreamTestGetPosition(Asura_Chunk_Stream &);
};














// match: 0x0123D830
void Asura_UnitTest_ChunkSystem::DoStreamTestBasicTypesWrite(Asura_Chunk_Stream &xStream)
{
    xStream << g_uZero;
    xStream << g_uMax;

    xStream << g_fZero;
    xStream << g_fMax;
    xStream << g_fMin;

    xStream << g_usZero;
    xStream << g_usMax;

    xStream << g_cA;
    xStream << g_cB;
    xStream << g_cZero;
    xStream << g_cCr;
    xStream << g_cCrlf;
    xStream << g_cTab;

    xStream << g_ucZero;
    xStream << g_ucCharMax;

    xStream << g_bTrue;
    xStream << g_iZero;
    xStream << g_iOne;
    xStream << g_bFalse;
    xStream << g_iMinusOne;
    xStream << g_iMin;
    xStream << g_iMax;

    xStream << g_sMax;
    xStream << g_bTrue;
    xStream << g_sZero;
    xStream << g_iMinusOne;
    xStream << g_sMinusOne;
    xStream << g_bFalse;
    xStream << g_sMin;
    xStream << g_sOne;
}

// match: 0x0123DA30
void Asura_UnitTest_ChunkSystem::DoStreamTestBasicTypesRead(Asura_Chunk_Stream &xStreamReader) {
    unsigned int uZeroTest;
    unsigned int uMaxTest;

    float fZeroTest;
    float fMaxTest;
    float fMinTest;

    unsigned short usZeroTest;
    unsigned short usMaxTest;

    char cATest;
    char cBTest;
    char cZeroTest;
    char cCrTest;
    char cCrlfTest;
    char cTabTest;

    unsigned char ucZeroTest;
    unsigned char ucCharMaxTest;

    bool bTrueTest;
    bool bFalseTest;

    int iZeroTest;
    int iOneTest;
    int iMinusOneTest;
    int iMaxTest;
    int iMinTest;

    short sZeroTest;
    short sOneTest;
    short sMinusOneTest;
    short sMaxTest;
    short sMinTest;




    xStreamReader >> uZeroTest;
    ASURA_UNITTEST_CHECK(g_uZero == uZeroTest);
    xStreamReader >> uMaxTest;
    ASURA_UNITTEST_CHECK(g_uMax == uMaxTest);

    xStreamReader >> fZeroTest;
    ASURA_UNITTEST_CHECK(g_fZero == fZeroTest);
    xStreamReader >> fMaxTest;
    ASURA_UNITTEST_CHECK(g_fMax == fMaxTest);
    xStreamReader >> fMinTest;
    ASURA_UNITTEST_CHECK(g_fMin == fMinTest);

    xStreamReader >> usZeroTest;
    ASURA_UNITTEST_CHECK(g_usZero == usZeroTest);
    xStreamReader >> usMaxTest;
    ASURA_UNITTEST_CHECK(g_usMax == usMaxTest);

    xStreamReader >> cATest;
    ASURA_UNITTEST_CHECK(g_cA == cATest);
    xStreamReader >> cBTest;
    ASURA_UNITTEST_CHECK(g_cB == cBTest);
    xStreamReader >> cZeroTest;
    ASURA_UNITTEST_CHECK(g_cZero == cZeroTest);
    xStreamReader >> cCrTest;
    ASURA_UNITTEST_CHECK(g_cCr == cCrTest);
    xStreamReader >> cCrlfTest;
    ASURA_UNITTEST_CHECK(g_cCrlf == cCrlfTest);
    xStreamReader >> cTabTest;
    ASURA_UNITTEST_CHECK(g_cTab == cTabTest);

    xStreamReader >> ucZeroTest;
    ASURA_UNITTEST_CHECK(g_ucZero == ucZeroTest);
    xStreamReader >> ucCharMaxTest;
    ASURA_UNITTEST_CHECK(g_ucCharMax == ucCharMaxTest);


    xStreamReader >> bTrueTest;
    ASURA_UNITTEST_CHECK(g_bTrue == bTrueTest);
    xStreamReader >> iZeroTest;
    ASURA_UNITTEST_CHECK(g_iZero == iZeroTest);
    xStreamReader >> iOneTest;
    ASURA_UNITTEST_CHECK(g_iOne == iOneTest);
    xStreamReader >> bFalseTest;
    ASURA_UNITTEST_CHECK(g_bFalse == bFalseTest);
    xStreamReader >> iMinusOneTest;
    ASURA_UNITTEST_CHECK(g_iMinusOne == iMinusOneTest);
    xStreamReader >> iMinTest;
    ASURA_UNITTEST_CHECK(g_iMin == iMinTest);
    xStreamReader >> iMaxTest;
    ASURA_UNITTEST_CHECK(g_iMax == iMaxTest);

    xStreamReader >> sMaxTest;
    ASURA_UNITTEST_CHECK(g_sMax == sMaxTest);
    xStreamReader >> bTrueTest;
    ASURA_UNITTEST_CHECK(g_bTrue == bTrueTest);
    xStreamReader >> sZeroTest;
    ASURA_UNITTEST_CHECK(g_sZero == sZeroTest);
    xStreamReader >> iMinusOneTest;
    ASURA_UNITTEST_CHECK(g_iMinusOne == iMinusOneTest);
    xStreamReader >> sMinusOneTest;
    ASURA_UNITTEST_CHECK(g_sMinusOne == sMinusOneTest);
    xStreamReader >> bFalseTest;
    ASURA_UNITTEST_CHECK(g_bFalse == bFalseTest);
    xStreamReader >> sMinTest;
    ASURA_UNITTEST_CHECK(g_sMin == sMinTest);
    xStreamReader >> sOneTest;
    ASURA_UNITTEST_CHECK(g_sOne == sOneTest);
}
// match: 0x0123F2D0
void Asura_UnitTest_ChunkSystem::DoStreamTestAsuraTypesWrite(Asura_Chunk_Stream &xStream)
{
    xStream << g_xAhfZero;
    xStream << g_xAhfMinusOne;
    xStream << g_xAhf;

    xStream << g_xAq;
    xStream << g_xAcq;
    xStream << g_xAcqf;

    xStream << g_xAe3;
    xStream << g_xArgba;
    xStream << g_xAs;
    xStream << g_xAv2;
    xStream << g_xAv3;
    xStream << g_xAav3;

    xStream << g_xAm3x3;
    xStream << g_xAam3x3;

    xStream << g_xAbb;
}

// match: 0x0123F410
void Asura_UnitTest_ChunkSystem::DoStreamTestAsuraTypesRead(Asura_Chunk_Stream &xStreamReader) {
    Asura_HalfFloat xAhfZeroTest;
    Asura_HalfFloat xAhfMinusOneTest;
    Asura_HalfFloat xAhfTest;

    Asura_Quat xAqTest;
    Asura_Comp_Quat xAcqTest;
    Asura_Comp_Quat_Fast xAcqfTest;

    Asura_Euler_3 xAe3Test;

    Asura_RGBA xArgbaTest;

    Asura_String xAsTest;

    Asura_Vector_2 xAv2Test;

    Asura_Vector_3 xAv3Test;

    Asura_AVector3 xAav3Test;

    Asura_Matrix_3x3 xAm3x3Test;

    Asura_AMatrix3x3 xAam3x3Test;

    Asura_Bounding_Box xAbbTest;


    xStreamReader >> xAhfZeroTest;
    ASURA_UNITTEST_CHECK(g_xAhfZero == xAhfZeroTest);
    xStreamReader >> xAhfMinusOneTest;
    ASURA_UNITTEST_CHECK(g_xAhfMinusOne == xAhfMinusOneTest);
    xStreamReader >> xAhfTest;
    ASURA_UNITTEST_CHECK(g_xAhf == xAhfTest);
    xStreamReader >> xAqTest;
    ASURA_UNITTEST_CHECK(g_xAq == xAqTest);
    xStreamReader >> xAcqTest;
    ASURA_UNITTEST_CHECK(g_xAcq.GetBits() == xAcqTest.GetBits());
    xStreamReader >> xAcqfTest;
    ASURA_UNITTEST_CHECK(g_xAcqf.GetBits() == xAcqfTest.GetBits());
    xStreamReader >> xAe3Test;


    ASURA_UNITTEST_CHECK((g_xAe3.x == xAe3Test.x) && (g_xAe3.y == xAe3Test.y) && (g_xAe3.z == xAe3Test.z));
    xStreamReader >> xArgbaTest;
    ASURA_UNITTEST_CHECK(g_xArgba == xArgbaTest);
    xStreamReader >> xAsTest;
    ASURA_UNITTEST_CHECK(g_xAs == xAsTest);
    xStreamReader >> xAv2Test;
    ASURA_UNITTEST_CHECK(g_xAv2 == xAv2Test);
    xStreamReader >> xAv3Test;
    ASURA_UNITTEST_CHECK(g_xAv3 == xAv3Test);
    xStreamReader >> xAav3Test;
    ASURA_UNITTEST_CHECK(g_xAav3 == xAav3Test);
    xStreamReader >> xAm3x3Test;
    ASURA_UNITTEST_CHECK(g_xAm3x3 == xAm3x3Test);
    xStreamReader >> xAam3x3Test;
    ASURA_UNITTEST_CHECK(g_xAam3x3 == xAam3x3Test);
    xStreamReader >> xAbbTest;
    ASURA_UNITTEST_CHECK(g_xAbb == xAbbTest);
}

// match: 0x01240320
void Asura_UnitTest_ChunkSystem::DoStreamTestGetPosition(Asura_Chunk_Stream &xStream) {

    unsigned int uStartPosition = xStream.GetPosition();


    ASURA_UNITTEST_CHECK(0 + uStartPosition == xStream.GetPosition());


    xStream << g_cA;
    ASURA_UNITTEST_CHECK(1 + uStartPosition == xStream.GetPosition());

    xStream << g_usZero;
    ASURA_UNITTEST_CHECK(3 + uStartPosition == xStream.GetPosition());

    xStream << g_uMax;
    ASURA_UNITTEST_CHECK(7 + uStartPosition == xStream.GetPosition());

    xStream << g_fZero;
    ASURA_UNITTEST_CHECK(11 + uStartPosition == xStream.GetPosition());





    xStream << g_xAhfZero;
    ASURA_UNITTEST_CHECK(13 + uStartPosition == xStream.GetPosition());





    xStream << g_xAq;
    ASURA_UNITTEST_CHECK(xStream.GetPosition() == 29 + uStartPosition);




    xStream << g_xAcq;
    ASURA_UNITTEST_CHECK(33 + uStartPosition == xStream.GetPosition());





    xStream << g_xAcqf;
    ASURA_UNITTEST_CHECK(37 + uStartPosition == xStream.GetPosition());





    xStream << g_xAe3;
    ASURA_UNITTEST_CHECK(49 + uStartPosition == xStream.GetPosition());




    xStream << g_xArgba;
    ASURA_UNITTEST_CHECK(65 + uStartPosition == xStream.GetPosition());




    xStream << g_xAv2;
    ASURA_UNITTEST_CHECK(73 + uStartPosition == xStream.GetPosition());




    xStream << g_xAv3;
    ASURA_UNITTEST_CHECK(85 + uStartPosition == xStream.GetPosition());





    xStream << g_xAav3;
    ASURA_UNITTEST_CHECK(97 + uStartPosition == xStream.GetPosition());






    xStream << g_xAm3x3;
    ASURA_UNITTEST_CHECK(133 + uStartPosition == xStream.GetPosition());





    xStream << g_xAam3x3;
    ASURA_UNITTEST_CHECK(169 + uStartPosition == xStream.GetPosition());





    xStream << g_xAbb;
    ASURA_UNITTEST_CHECK(193 + uStartPosition == xStream.GetPosition());
}
// match: 0x01241130
void Asura_UnitTest_ChunkSystem::DoStreamTestOtherWrite(Asura_Chunk_Stream &xStream)
{

    unsigned int uStartPosition = xStream.GetPosition();

    xStream << g_cA;

    xStream.WritePadding(8, g_cA);

    ASURA_UNITTEST_CHECK(9 + uStartPosition == xStream.GetPosition());
    xStream << g_cB;
    xStream << 'c';

    ASURA_UNITTEST_CHECK(11 + uStartPosition == xStream.GetPosition());

    xStream.Write2BytePadding();

    ASURA_UNITTEST_CHECK(12 + uStartPosition == xStream.GetPosition());
    xStream << g_cW;

    xStream.Write4BytePadding();

    ASURA_UNITTEST_CHECK(16 + uStartPosition == xStream.GetPosition());

    xStream << g_cW;
    xStream.Write2BytePadding(g_cZ);

    ASURA_UNITTEST_CHECK(18 + uStartPosition == xStream.GetPosition());

    xStream.Write4BytePadding(g_cX);

    ASURA_UNITTEST_CHECK(20 + uStartPosition == xStream.GetPosition());

    xStream << 1.0f << 1.0f << 1.0f;

    xStream << g_uMagic;

    xStream << g_uMax;

    xStream << g_xWString;
}

// match: 0x012417D0
void Asura_UnitTest_ChunkSystem::DoStreamTestOtherRead(Asura_Chunk_Stream &xStreamReader, bool bTestPeek) {

    unsigned int uStartPosition = xStreamReader.GetPosition();
    char cTest;
    xStreamReader >> cTest;
    ASURA_UNITTEST_CHECK(cTest == g_cA);
    xStreamReader >> cTest;
    ASURA_UNITTEST_CHECK(cTest == g_cA);
    xStreamReader >> cTest;
    ASURA_UNITTEST_CHECK(cTest == g_cA);
    xStreamReader >> cTest;
    ASURA_UNITTEST_CHECK(cTest == g_cA);
    xStreamReader >> cTest;
    ASURA_UNITTEST_CHECK(cTest == g_cA);
    xStreamReader >> cTest;
    ASURA_UNITTEST_CHECK(cTest == g_cA);

    ASURA_UNITTEST_CHECK(6 + uStartPosition == xStreamReader.GetPosition());


    xStreamReader.SkipPadding(6);

    xStreamReader >> cTest;
    ASURA_UNITTEST_CHECK(cTest== g_cW);

    xStreamReader.SkipPadding(4);

    xStreamReader >> cTest;
    ASURA_UNITTEST_CHECK(cTest== g_cZ);
    xStreamReader >> cTest;
    ASURA_UNITTEST_CHECK(cTest== g_cX);
    xStreamReader >> cTest;
    ASURA_UNITTEST_CHECK(cTest== g_cX);

    ASURA_UNITTEST_CHECK(xStreamReader.GetPosition() == 20 + uStartPosition);



    xStreamReader.SkipPadding(12);

    ASURA_UNITTEST_CHECK(32 + uStartPosition == xStreamReader.GetPosition());

    xStreamReader.Skip2BytePadding();

    ASURA_UNITTEST_CHECK(32 + uStartPosition == xStreamReader.GetPosition());

    xStreamReader.Skip4BytePadding();

    ASURA_UNITTEST_CHECK(32 + uStartPosition == xStreamReader.GetPosition());

    if (bTestPeek) {



        int iTest = xStreamReader.PeekInt();

        ASURA_UNITTEST_CHECK(32 + uStartPosition == xStreamReader.GetPosition());


        unsigned int uTest = xStreamReader.PeekUInt();

        ASURA_UNITTEST_CHECK(32 + uStartPosition == xStreamReader.GetPosition());

        ASURA_UNITTEST_CHECK(uTest == g_uMagic);
        ASURA_UNITTEST_CHECK(iTest == static_cast<int>(uTest));
    }

    unsigned int uTest;
    xStreamReader >> uTest;
    ASURA_UNITTEST_CHECK(g_uMagic == uTest);


    int iTest;
    xStreamReader >> iTest;
    ASURA_UNITTEST_CHECK(static_cast<u_int>(iTest) == g_uMax);

    xStreamReader.SkipString();

    ASURA_UNITTEST_CHECK(44 + uStartPosition == xStreamReader.GetPosition());
}













// match: 0x012428F0
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, MemoryStreamBasicTypes) // vtable: 0x019A70E0 // data: 0x01E59460 // match: 0x01244BA0
{
    InitialiseGlobals();

    const unsigned int uSize = 1024;
    void *const pMem = Asura_Allocate(uSize, __FILE__, __LINE__, 0);


    Asura_Chunk_Memory_Stream xStreamWriter(uSize, pMem);

    Asura_Chunk_Memory_Stream xStreamReader(uSize, pMem);




    DoStreamTestBasicTypesWrite(xStreamWriter);
    DoStreamTestBasicTypesRead(xStreamReader);
    Asura_Deallocate(pMem, __FILE__, __LINE__);
}



// match: 0x01242B60
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, MemoryStreamAsuraTypes) // vtable: 0x019A712C // data: 0x01E59478 // match: 0x01244E20
{
    InitialiseGlobals();

    const unsigned int uSize = 1024;
    void *const pMem = Asura_Allocate(uSize, __FILE__, __LINE__, 0);


    Asura_Chunk_Memory_Stream xStreamWriter(uSize, pMem);

    Asura_Chunk_Memory_Stream xStreamReader(uSize, pMem);




    DoStreamTestAsuraTypesWrite(xStreamWriter);
    DoStreamTestAsuraTypesRead(xStreamReader);

    Asura_Deallocate(pMem, __FILE__, __LINE__);
}




// match: 0x01242CD0
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, MemoryStreamGetPosition) // vtable: 0x019A716C // data: 0x01E59490 // match: 0x01244F50
{
    InitialiseGlobals();

    const unsigned int uSize = 1024;
    void *const pMem = Asura_Allocate(uSize, __FILE__, __LINE__, 0);


    Asura_Chunk_Memory_Stream xStream(uSize, pMem);




    DoStreamTestGetPosition(xStream);

    Asura_Deallocate(pMem, __FILE__, __LINE__);
}


// match: 0x01242DE0
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, MemoryStreamOther) // vtable: 0x019A71AC // data: 0x01E594A8 // match: 0x01245080
{
    InitialiseGlobals();

    const unsigned int uSize = 1024;
    void *const pMem = Asura_Allocate(uSize, __FILE__, __LINE__, 0);


    Asura_Chunk_Memory_Stream xStreamWriter(uSize, pMem);

    Asura_Chunk_Memory_Stream xStreamReader(uSize, pMem);




    DoStreamTestOtherWrite(xStreamWriter);
    DoStreamTestOtherRead(xStreamReader, true);

    Asura_Deallocate(pMem, __FILE__, __LINE__);
}














// match: 0x01242F50
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, ChunkBufferStreamBasicTypes) // vtable: 0x019A71E8 // data: 0x01E594C0 // match: 0x012451B0
{
    InitialiseGlobals();
    char *pcBuffer1;
    char *pcBuffer2;


    void *const pMem = Asura_Allocate(1024, __FILE__, __LINE__, 0);
    pcBuffer1 = static_cast<char *>(pMem);


    Asura_Chunk_ChunkBuffer_Stream xStreamWriter(pcBuffer1);

    pcBuffer2 = static_cast<char *>(pMem);
    Asura_Chunk_ChunkBuffer_Stream xStreamReader(pcBuffer2);





    DoStreamTestBasicTypesWrite(xStreamWriter);
    DoStreamTestBasicTypesRead(xStreamReader);

    Asura_Deallocate(pMem, __FILE__, __LINE__);
}



// match: 0x012430F0
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, ChunkBufferStreamAsuraTypes) // vtable: 0x019A7230 // data: 0x01E594D8 // match: 0x012452E0
{
    InitialiseGlobals();
    char *pcBuffer1;
    char *pcBuffer2;


    void *const pMem = Asura_Allocate(1024, __FILE__, __LINE__, 0);
    pcBuffer1 = static_cast<char *>(pMem);


    Asura_Chunk_ChunkBuffer_Stream xStreamWriter(pcBuffer1);

    pcBuffer2 = static_cast<char *>(pMem);
    Asura_Chunk_ChunkBuffer_Stream xStreamReader(pcBuffer2);





    DoStreamTestAsuraTypesWrite(xStreamWriter);
    DoStreamTestAsuraTypesRead(xStreamReader);

    Asura_Deallocate(pMem, __FILE__, __LINE__);
}



// match: 0x01243290
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, ChunkBufferStreamGetPosition) // vtable: 0x019A7278 // data: 0x01E594F0 // match: 0x01245410
{
    InitialiseGlobals();
    char *pcBuffer;

    void *const pMem = Asura_Allocate(1024, __FILE__, __LINE__, 0);
    pcBuffer = static_cast<char *>(pMem);

    Asura_Chunk_ChunkBuffer_Stream xStream(pcBuffer);





    DoStreamTestGetPosition(xStream);

    Asura_Deallocate(pMem, __FILE__, __LINE__);
}



// match: 0x012433B0
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, ChunkBufferStreamOther) // vtable: 0x019A72C0 // data: 0x01E59508 // match: 0x01245540
{
    InitialiseGlobals();
    char *pcBuffer1;
    char *pcBuffer2;


    void *const pMem = Asura_Allocate(1024, __FILE__, __LINE__, 0);
    pcBuffer1 = static_cast<char *>(pMem);
    Asura_Chunk_ChunkBuffer_Stream xStreamWriter(pcBuffer1);

    pcBuffer2 = static_cast<char *>(pMem);
    Asura_Chunk_ChunkBuffer_Stream xStreamReader(pcBuffer2);





    DoStreamTestOtherWrite(xStreamWriter);
    DoStreamTestOtherRead(xStreamReader, true);

    Asura_Deallocate(pMem, __FILE__, __LINE__);
}














// match: 0x01243550
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, SaveBlockStreamBasicTypes) // vtable: 0x019A7300 // data: 0x01E59520 // match: 0x01245670
{
    InitialiseGlobals();

    Asura_SaveBlock xAsuraSaveBlock;
    Asura_Chunk_SaveBlock_Stream xStreamWriter(&xAsuraSaveBlock);





    DoStreamTestBasicTypesWrite(xStreamWriter);

    Asura_Chunk_SaveBlockReader_Stream xStreamReader(&xAsuraSaveBlock);

    Asura_LoadAndSave::ProcessAsuraFileHeader(xStreamReader);

    DoStreamTestBasicTypesRead(xStreamReader);
}



// match: 0x012436C0
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, SaveBlockStreamAsuraTypes) // vtable: 0x019A7344 // data: 0x01E59538 // match: 0x012457A0
{
    InitialiseGlobals();

    Asura_SaveBlock xAsuraSaveBlock;
    Asura_Chunk_SaveBlock_Stream xStreamWriter(&xAsuraSaveBlock);





    DoStreamTestAsuraTypesWrite(xStreamWriter);

    Asura_Chunk_SaveBlockReader_Stream xStreamReader(&xAsuraSaveBlock);

    Asura_LoadAndSave::ProcessAsuraFileHeader(xStreamReader);
    DoStreamTestAsuraTypesRead(xStreamReader);
}



// match: 0x01243830
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, SaveBlockStreamGetPosition) // vtable: 0x019A7388 // data: 0x01E59550 // match: 0x012458D0
{
    InitialiseGlobals();

    Asura_SaveBlock xAsuraSaveBlock;
    Asura_Chunk_SaveBlock_Stream xStream(&xAsuraSaveBlock);





    DoStreamTestGetPosition(xStream);
}



// match: 0x01243920
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, SaveBlockStreamOther) // vtable: 0x019A73CC // data: 0x01E59568 // match: 0x01245A00
{
    InitialiseGlobals();

    Asura_SaveBlock xAsuraSaveBlock;
    Asura_Chunk_SaveBlock_Stream xStreamWriter(&xAsuraSaveBlock);






    DoStreamTestOtherWrite(xStreamWriter);

    Asura_Chunk_SaveBlockReader_Stream xStreamReader(&xAsuraSaveBlock);

    Asura_LoadAndSave::ProcessAsuraFileHeader(xStreamReader);

    DoStreamTestOtherRead(xStreamReader, true);
}


















































































































































// match: 0x01243A90
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, CompressedSaveBlockStreamBasicTypes) // vtable: 0x019A740C // data: 0x01E59580 // match: 0x01245B30
{
    InitialiseGlobals();

    Asura_CompressedSaveBlock xAsuraSaveBlock(1024, true);
    Asura_Chunk_SaveBlock_Stream xStreamWriter(&xAsuraSaveBlock);





    xAsuraSaveBlock.Clear(false);
    DoStreamTestBasicTypesWrite(xStreamWriter);
    xAsuraSaveBlock.AddAsuraTerminator();

    Asura_Chunk_SaveBlockReader_Stream xStreamReader(&xAsuraSaveBlock);

    DoStreamTestBasicTypesRead(xStreamReader);
}



// match: 0x01243C30
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, CompressedSaveBlockStreamAsuraTypes) // vtable: 0x019A745C // data: 0x01E59598 // match: 0x01245C60
{
    InitialiseGlobals();

    Asura_CompressedSaveBlock xAsuraSaveBlock(1024, true);
    Asura_Chunk_SaveBlock_Stream xStreamWriter(&xAsuraSaveBlock);





    xAsuraSaveBlock.Clear(false);
    DoStreamTestAsuraTypesWrite(xStreamWriter);
    xAsuraSaveBlock.AddAsuraTerminator();


    Asura_Chunk_SaveBlockReader_Stream xStreamReader(&xAsuraSaveBlock);

    DoStreamTestAsuraTypesRead(xStreamReader);
}



// match: 0x01243DD0
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, CompressedSaveBlockStreamGetPosition) // vtable: 0x019A74AC // data: 0x01E595B0 // match: 0x01245D90
{
    InitialiseGlobals();

    Asura_CompressedSaveBlock xAsuraSaveBlock(1024, true);
    Asura_Chunk_SaveBlock_Stream xStream(&xAsuraSaveBlock);





    DoStreamTestGetPosition(xStream);
}



// match: 0x012444B0
ASURA_UNITTEST_TEST_DERIVED(Asura_UnitTest_ChunkSystem, Asura_Chunk_Stream, CompressedSaveBlockStreamOther) // vtable: 0x019A74FC // data: 0x01E595C8 // match: 0x01245EC0
{
    InitialiseGlobals();

    Asura_CompressedSaveBlock xAsuraSaveBlock(1024, true);
    Asura_Chunk_SaveBlock_Stream xStreamWriter(&xAsuraSaveBlock);





    xAsuraSaveBlock.Clear(false);
    DoStreamTestOtherWrite(xStreamWriter);
    xAsuraSaveBlock.AddAsuraTerminator();


    Asura_Chunk_SaveBlockReader_Stream xStreamReader(&xAsuraSaveBlock);

    DoStreamTestOtherRead(xStreamReader, true);
}
