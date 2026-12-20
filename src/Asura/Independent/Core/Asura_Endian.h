#pragma once

#include "Debugging/Asura_Assert.h"
































class Asura_Endian {
public:
    // match: 0x00C919D0
    static void SwapBytes(void *pBuffer, const unsigned int uSize)
    {
        char *pcBuffer = static_cast<char *>(pBuffer);

        switch (uSize) {

        case 2: {

            const char cTemp = pcBuffer[0];

            pcBuffer[0] = pcBuffer[1];
            pcBuffer[1] = cTemp;
            break;
        }

        case 4: {

            const char ucTemp0 = pcBuffer[0];
            const char ucTemp1 = pcBuffer[1];

            pcBuffer[0] = pcBuffer[3];
            pcBuffer[1] = pcBuffer[2];
            pcBuffer[2] = ucTemp1;
            pcBuffer[3] = ucTemp0;
            break;
        }

        case 8: {

            const char ucTemp0 = pcBuffer[0];
            const char ucTemp1 = pcBuffer[1];
            const char ucTemp2 = pcBuffer[2];
            const char ucTemp3 = pcBuffer[3];

            pcBuffer[0] = pcBuffer[7];
            pcBuffer[1] = pcBuffer[6];
            pcBuffer[2] = pcBuffer[5];
            pcBuffer[3] = pcBuffer[4];
            pcBuffer[4] = ucTemp3;
            pcBuffer[5] = ucTemp2;
            pcBuffer[6] = ucTemp1;
            pcBuffer[7] = ucTemp0;
            break;
        }

        default: {


            ASURA_ASSERT(uSize <= 8, "Endian mangler cannot deal with types larger than 8 bytes.");
        }
        }
    }
    // identity-TODO: the annotation parser requires SwapBytes<unsigned int> for the instance at 0x00C91930.
    template<class T> static T SwapBytes(const T xValue)
    {
        T xDest = xValue;
        SwapBytes(&xDest, sizeof(T));
        return xDest;
    }

private:
    Asura_Endian();
    Asura_Endian(const Asura_Endian &);
    ~Asura_Endian();
    Asura_Endian &operator=(const Asura_Endian &);
};
