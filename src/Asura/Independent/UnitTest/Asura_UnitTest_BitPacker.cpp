#include "Core/Asura_Core.h"
#include "UnitTest/Asura_UnitTest.h"
#include "Core/Asura_BitPacker.h"

// data: 0x01E59334
bool evilg_Asura_UnitTest_BitPacker;
// vtable: 0x019A6478
class BitPackerGeneralTestsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    BitPackerGeneralTestsTest();
protected:
    virtual void PerformTest();
};

// vtable: 0x019A64A0
class BitUnpackerGeneralTestsTest : public Asura_UnitTest_Test {
    typedef Asura_UnitTest_Test PARENT;
public:
    BitUnpackerGeneralTestsTest();
protected:
    virtual void PerformTest();
};

// match: 0x0123D590
BitPackerGeneralTestsTest::BitPackerGeneralTestsTest()
    : PARENT("BitPacker: GeneralTests")
{ }

// data: 0x01E59338
BitPackerGeneralTestsTest BitPackerGeneralTestsInstance;

// match: 0x01239C80
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void BitPackerGeneralTestsTest::PerformTest() {
    Asura_BitPacker xBitPackerOneByte(1);
    Asura_BitPacker xBitPackerTwoBytes(2);
    const unsigned char *pucDataReturn = NULL;
    unsigned int uLenReturn;
    const unsigned int uByteLength = 8;

    {
        unsigned int uTestNum = 200;
        unsigned int uTestLength = 8;
        xBitPackerOneByte.Pack(uTestNum, uTestLength);
        xBitPackerOneByte.GetResult(&pucDataReturn, &uLenReturn);







        ASURA_UNITTEST_CHECK(*pucDataReturn == uTestNum << (uByteLength - uTestLength));
        ASURA_UNITTEST_CHECK(uLenReturn == ((uTestLength+7)/uByteLength));
    }

    xBitPackerOneByte.Reset();

    {
        unsigned int uTestNum = 0;
        unsigned int uTestLength = 0;
        xBitPackerOneByte.GetResult(&pucDataReturn, &uLenReturn);


        ASURA_UNITTEST_CHECK(*pucDataReturn == uTestNum << (uByteLength - uTestLength));
        ASURA_UNITTEST_CHECK(uLenReturn == ((uTestLength+7)/uByteLength));
    }

    {
        unsigned int uTestNum = 37;
        unsigned int uTestLength = 6;
        xBitPackerOneByte.Pack(uTestNum, uTestLength);
        xBitPackerOneByte.GetResult(&pucDataReturn, &uLenReturn);




        ASURA_UNITTEST_CHECK(*pucDataReturn == uTestNum << (uByteLength - uTestLength));
        ASURA_UNITTEST_CHECK(uLenReturn == ((uTestLength+7)/uByteLength));
    }

    xBitPackerOneByte.Reset();

    {
        unsigned int uTestNum = 7654;
        unsigned int uTestLength = 13;
        xBitPackerTwoBytes.Pack(uTestNum, uTestLength);
        xBitPackerTwoBytes.GetResult(&pucDataReturn, &uLenReturn);


        ASURA_UNITTEST_CHECK(uLenReturn == ((uTestLength+7)/uByteLength));

        unsigned int i = 0;
        while (i < uLenReturn) {
            unsigned char ucTest = static_cast<unsigned char>(uTestNum >> (uTestLength - uByteLength));







            ASURA_UNITTEST_CHECK(*pucDataReturn == ucTest);
            pucDataReturn++;
            uTestNum <<= uByteLength;
            i++;
        }
    }

    xBitPackerTwoBytes.Reset();

    {
        unsigned int uTestNum = 0;
        unsigned int uTestLength = 0;
        xBitPackerTwoBytes.GetResult(&pucDataReturn, &uLenReturn);


        ASURA_UNITTEST_CHECK(*pucDataReturn == uTestNum << (uByteLength - uTestLength));
        ASURA_UNITTEST_CHECK(uLenReturn == ((uTestLength+7)/uByteLength));
    }

    {
        unsigned int uTestNum = 200;
        unsigned int uTestLength = 8;
        xBitPackerTwoBytes.Pack(uTestNum, uTestLength);
        xBitPackerTwoBytes.GetResult(&pucDataReturn, &uLenReturn);



        ASURA_UNITTEST_CHECK(*pucDataReturn == uTestNum << (uByteLength - uTestLength));
        ASURA_UNITTEST_CHECK(uLenReturn == ((uTestLength+7)/uByteLength));
    }

    xBitPackerTwoBytes.Reset();

    {

        ASURA_UNITTEST_CHECK(xBitPackerTwoBytes.RoomForBytes(2));
        ASURA_UNITTEST_CHECK(!xBitPackerTwoBytes.RoomForBytes(3));
        ASURA_UNITTEST_CHECK(xBitPackerTwoBytes.RoomForBits(2*uByteLength));
        ASURA_UNITTEST_CHECK(!xBitPackerTwoBytes.RoomForBits(2*uByteLength+1));

        unsigned int uTestNum = 21;
        unsigned int uTestLength = 5;
        xBitPackerTwoBytes.Pack(uTestNum, uTestLength);


        ASURA_UNITTEST_CHECK(xBitPackerTwoBytes.RoomForBytes((2*uByteLength-uTestLength)/uByteLength));
        ASURA_UNITTEST_CHECK(!xBitPackerTwoBytes.RoomForBytes((2*uByteLength-uTestLength)/uByteLength + 1));
        ASURA_UNITTEST_CHECK(xBitPackerTwoBytes.RoomForBits(2*uByteLength-uTestLength));
        ASURA_UNITTEST_CHECK(!xBitPackerTwoBytes.RoomForBits(2*uByteLength-uTestLength + 1));
    }

    xBitPackerTwoBytes.Reset();

    {
        const int iSize = 3;
        bool bTests[iSize] = { true, false, false };

        int i = 0;
        while (i < iSize) {
            xBitPackerOneByte.PackBool(bTests[i]);
            i++;
        }

        xBitPackerOneByte.GetResult(&pucDataReturn, &uLenReturn);
        unsigned int uResult = *pucDataReturn >> (uByteLength - iSize);

        i = iSize - 1;
        while (i >= 0) {
            if (bTests[i]) {






                ASURA_UNITTEST_CHECK((uResult & 1));
            } else {


                ASURA_UNITTEST_CHECK(!(uResult & 1));
            }
            uResult >>= 1;
            i--;
        }
    }

    xBitPackerOneByte.Reset();

    {
        const int iSize = 4;
        unsigned int uTestNum[iSize] = { 13, 3, 0, 1 };
        unsigned int uTestLength[iSize] = { 4, 2, 1, 1 };

        int i = 0;
        while (i < iSize) {
            xBitPackerOneByte.Pack(uTestNum[i], uTestLength[i]);
            i++;
        }

        xBitPackerOneByte.GetResult(&pucDataReturn, &uLenReturn);
        unsigned int uResult = *pucDataReturn;

        i = iSize - 1;
        while (i >= 0) {
            int iTemp = (1 << uTestLength[i]) - 1;




            ASURA_UNITTEST_CHECK((uResult & iTemp) == uTestNum[i]);
            uResult >>= uTestLength[i];
            i--;
        }
    }

    xBitPackerTwoBytes.Reset();
    xBitPackerTwoBytes.Reset();

    {
        unsigned int uNumOfSkippedBytes = 1;
        unsigned char uSkippedByte = 130;
        unsigned int uTestInt = 128;
        unsigned int uTestLength = 8;

        xBitPackerTwoBytes.SkipBytes(uNumOfSkippedBytes);
        xBitPackerTwoBytes.GetResult(&pucDataReturn, &uLenReturn);

        ASURA_UNITTEST_CHECK(*pucDataReturn == 0);
        ASURA_UNITTEST_CHECK(uLenReturn == uNumOfSkippedBytes);

        xBitPackerTwoBytes.Pack(uTestInt, uTestLength);
        xBitPackerTwoBytes.GetResult(&pucDataReturn, &uLenReturn);

        ASURA_UNITTEST_CHECK(*pucDataReturn == 0);
        ASURA_UNITTEST_CHECK(*(pucDataReturn+uNumOfSkippedBytes) == uTestInt);
        ASURA_UNITTEST_CHECK(uLenReturn == ((uTestLength+7)/uByteLength) + uNumOfSkippedBytes);

        xBitPackerTwoBytes.SetByte(0, uSkippedByte);
        xBitPackerTwoBytes.GetResult(&pucDataReturn, &uLenReturn);

        ASURA_UNITTEST_CHECK(*pucDataReturn == uSkippedByte);
        ASURA_UNITTEST_CHECK(*(pucDataReturn+uNumOfSkippedBytes) == uTestInt);
        ASURA_UNITTEST_CHECK(uLenReturn == ((uTestLength+7)/uByteLength) + uNumOfSkippedBytes);
    }
}
// match: 0x0123D6E0
BitUnpackerGeneralTestsTest::BitUnpackerGeneralTestsTest() : PARENT("BitUnpacker: GeneralTests") { }
// data: 0x01E59350
BitUnpackerGeneralTestsTest BitUnpackerGeneralTestsInstance;
// match: 0x0123B8E0
// stop: 25 ASURA_UNITTEST_CHECK temporary slots rotated by 1 (check #25 at [ebp-0xbf0] vs [ebp-0x3b0]); all 5866 bytes, opcodes, locals, lines and reloc CRC identical (c1xx $T numbering / PCH symbol count)
void BitUnpackerGeneralTestsTest::PerformTest() {
    Asura_BitPacker xBitPackerOneByte(1);
    Asura_BitPacker xBitPackerTwoBytes(2);
    Asura_BitPacker xBitPackerTenBytes(10);
    const unsigned char *pucDataReturn = NULL;
    unsigned int uLenReturn;
    unsigned int uUnpackedInt;
    unsigned int uPeekedInt;
    bool bUnpackedBool;
    unsigned int uNextBit;
    unsigned int uRemainingBits;
    const unsigned int uByteLength = 8;
    const unsigned int uTwoByteLength = 16;

    {
        unsigned int uTestInt = 200;
        unsigned int uTestLength = 8;
        xBitPackerOneByte.Pack(uTestInt, uTestLength);
        xBitPackerOneByte.GetResult(&pucDataReturn, &uLenReturn);

        Asura_BitUnpacker xBitUnpacker(pucDataReturn, uLenReturn);
        uNextBit = xBitUnpacker.GetNextBitToRead();
        uRemainingBits = xBitUnpacker.GetNumBitsRemaining();









        ASURA_UNITTEST_CHECK(uNextBit == 0);
        ASURA_UNITTEST_CHECK(uRemainingBits == uByteLength);

        uPeekedInt = xBitUnpacker.Peek(uTestLength);
        uUnpackedInt = xBitUnpacker.Unpack(uTestLength);

        ASURA_UNITTEST_CHECK(uPeekedInt == uTestInt);
        ASURA_UNITTEST_CHECK(uUnpackedInt == uTestInt);

        uNextBit = xBitUnpacker.GetNextBitToRead();
        uRemainingBits = xBitUnpacker.GetNumBitsRemaining();


        ASURA_UNITTEST_CHECK(uNextBit == uTestLength);
        ASURA_UNITTEST_CHECK(uRemainingBits == uByteLength - uTestLength);
    }

    xBitPackerOneByte.Reset();

    {
        unsigned int uTestInt = 37;
        unsigned int uTestLength = 6;
        xBitPackerOneByte.Pack(uTestInt, uTestLength);
        xBitPackerOneByte.GetResult(&pucDataReturn, &uLenReturn);

        Asura_BitUnpacker xBitUnpacker(pucDataReturn, uLenReturn);
        uPeekedInt = xBitUnpacker.Peek(uTestLength);
        uUnpackedInt = xBitUnpacker.Unpack(uTestLength);



        ASURA_UNITTEST_CHECK(uPeekedInt == uTestInt);
        ASURA_UNITTEST_CHECK(uUnpackedInt == uTestInt);

        uNextBit = xBitUnpacker.GetNextBitToRead();
        uRemainingBits = xBitUnpacker.GetNumBitsRemaining();

        ASURA_UNITTEST_CHECK(uNextBit == uTestLength);
        ASURA_UNITTEST_CHECK(uRemainingBits == uByteLength - uTestLength);
    }

    {
        unsigned int uTestInt = 300;
        unsigned int uTestLength = 9;
        xBitPackerTwoBytes.Pack(uTestInt, uTestLength);
        xBitPackerTwoBytes.GetResult(&pucDataReturn, &uLenReturn);

        Asura_BitUnpacker xBitUnpacker(pucDataReturn, uLenReturn);
        uNextBit = xBitUnpacker.GetNextBitToRead();
        uRemainingBits = xBitUnpacker.GetNumBitsRemaining();




        ASURA_UNITTEST_CHECK(uNextBit == 0);
        ASURA_UNITTEST_CHECK(uRemainingBits == uTwoByteLength);

        uPeekedInt = xBitUnpacker.Peek(uTestLength);
        uUnpackedInt = xBitUnpacker.Unpack(uTestLength);

        ASURA_UNITTEST_CHECK(uPeekedInt == uTestInt);
        ASURA_UNITTEST_CHECK(uUnpackedInt == uTestInt);

        uNextBit = xBitUnpacker.GetNextBitToRead();
        uRemainingBits = xBitUnpacker.GetNumBitsRemaining();


        ASURA_UNITTEST_CHECK(uNextBit == uTestLength);
        ASURA_UNITTEST_CHECK(uRemainingBits == uTwoByteLength - uTestLength);
    }

    xBitPackerTwoBytes.Reset();

    {
        const int iSize = 3;
        bool bTestBools[iSize] = { true, false, true };

        int i = 0;
        while (i < iSize) {
            xBitPackerTwoBytes.PackBool(bTestBools[i]);
            i++;
        }

        xBitPackerTwoBytes.GetResult(&pucDataReturn, &uLenReturn);
        Asura_BitUnpacker xBitUnpacker(pucDataReturn, uLenReturn);

        i = 0;
        while (i < iSize) {
            uPeekedInt = xBitUnpacker.Peek(1);
            bUnpackedBool = xBitUnpacker.UnpackBool();
            if (bTestBools[i]) {






                ASURA_UNITTEST_CHECK(uPeekedInt);
            } else {


                ASURA_UNITTEST_CHECK(!uPeekedInt);
            }
            ASURA_UNITTEST_CHECK(bTestBools[i] == bUnpackedBool);
            i++;
        }
    }

    xBitPackerTwoBytes.Reset();

    {
        const int iSize = 4;
        unsigned int uTestInt[iSize] = { 13, 3, 0, 1 };
        unsigned int uTestLength[iSize] = { 4, 2, 1, 1 };

        int i = 0;
        while (i < iSize) {
            xBitPackerTwoBytes.Pack(uTestInt[i], uTestLength[i]);
            i++;
        }

        xBitPackerTwoBytes.GetResult(&pucDataReturn, &uLenReturn);
        Asura_BitUnpacker xBitUnpacker(pucDataReturn, uLenReturn);

        i = 0;
        while (i < iSize) {
            uPeekedInt = xBitUnpacker.Peek(uTestLength[i]);
            uUnpackedInt = xBitUnpacker.Unpack(uTestLength[i]);







            ASURA_UNITTEST_CHECK(uPeekedInt == uTestInt[i]);
            ASURA_UNITTEST_CHECK(uUnpackedInt == uTestInt[i]);
            i++;
        }
    }

    xBitPackerTwoBytes.Reset();

    {
        const int iSize = 2;
        unsigned int uTestInt[iSize] = { 45, 61 };
        unsigned int uTestLength[iSize] = { 6, 6 };

        int i = 0;
        while (i < iSize) {
            xBitPackerTwoBytes.Pack(uTestInt[i], uTestLength[i]);
            i++;
        }

        xBitPackerTwoBytes.GetResult(&pucDataReturn, &uLenReturn);
        Asura_BitUnpacker xBitUnpacker(pucDataReturn, uLenReturn);

        i = 0;
        while (i < iSize) {
            uPeekedInt = xBitUnpacker.Peek(uTestLength[i]);
            uUnpackedInt = xBitUnpacker.Unpack(uTestLength[i]);





            ASURA_UNITTEST_CHECK(uPeekedInt == uTestInt[i]);
            ASURA_UNITTEST_CHECK(uUnpackedInt == uTestInt[i]);
            i++;
        }
    }

    xBitPackerTwoBytes.Reset();

    {
        const int iSize = 12;
        unsigned int uTestInt[iSize] = { 198, 154, 13, 1, 7, 114, 87, 467, 127, 789, 56, 200 };
        unsigned int uTestLength[iSize] = { 8, 8, 4, 1, 3, 7, 7, 9, 7, 10, 6, 8 };

        int i = 0;
        while (i < iSize) {
            xBitPackerTenBytes.Pack(uTestInt[i], uTestLength[i]);
            i++;
        }

        xBitPackerTenBytes.GetResult(&pucDataReturn, &uLenReturn);
        Asura_BitUnpacker xBitUnpacker(pucDataReturn, uLenReturn);

        i = 0;
        while (i < iSize) {
            uPeekedInt = xBitUnpacker.Peek(uTestLength[i]);
            uUnpackedInt = xBitUnpacker.Unpack(uTestLength[i]);





            ASURA_UNITTEST_CHECK(uPeekedInt == uTestInt[i]);
            ASURA_UNITTEST_CHECK(uUnpackedInt == uTestInt[i]);
            i++;
        }
    }

    xBitPackerTenBytes.Reset();
}
