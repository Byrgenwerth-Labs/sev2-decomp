#include "Asura_Container_Compression.h"
#include "Core/Asura_BitPacker.h"
#include "Asura_Container_UID.h"


























// match: 0x00EE89D0
void Asura_Container_Compression::PackUniqueID(const unsigned int uUniqueID, Asura_BitPacker &xPacker)
{
    if (uUniqueID == 0xFFFFFFFFu) {
        xPacker.Pack(0, 2);
    } else if ((uUniqueID & 0xFFFFFFC0u) == 0) {
        xPacker.Pack(1, 2);
        xPacker.Pack(uUniqueID, 6);
    } else if ((uUniqueID & 0xFFFFC0C0u) == 0) {
        xPacker.Pack(2, 2);
        xPacker.Pack(uUniqueID & 0x3Fu, 6);
        xPacker.Pack(uUniqueID >> 8, 6);
    } else {
        xPacker.Pack(3, 2);
        xPacker.Pack(uUniqueID, 32);
    }
}











// match: 0x00EE8AC0
unsigned int Asura_Container_Compression::UnpackUniqueID(Asura_BitUnpacker &xUnpacker)
{
    const unsigned int uType = xUnpacker.Unpack(2);
    switch (uType) {
    default:

        ASURA_ASSERT(0, "Invalid type!");
    case 0:
        return 0xFFFFFFFFu;
    case 1:
        return xUnpacker.Unpack(6);
    case 2:
        {
            unsigned int uResult = xUnpacker.Unpack(6);
            uResult += xUnpacker.Unpack(6) << 8;
            return uResult;
        }
    case 3:
        return xUnpacker.Unpack(32);
    }
}
