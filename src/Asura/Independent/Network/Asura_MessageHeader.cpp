#include "Network/Asura_MessageHeader.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Core/Asura_BitPacker.h"

enum GuidRange {
    GuidRange_0_to_3 = 0,
    GuidRange_0_to_2047 = 1,
    GuidRange_0_to_262143 = 2,
    GuidRange_0_to_16million = 3,
    NumGuidRanges = 4,
};

// data: 0x019786CC
static const unsigned int auGUID_RANGE_BITS[NumGuidRanges] = {
    2,
    12,
    18,
    24
};

















































// match: 0x01037F60
unsigned int Asura_MessagePacking::GetBytesRequiredForMessage(unsigned int uEntityClassification, unsigned int uToGuid, unsigned int uFromGuid, float fSentTime, unsigned int uDataSize)
{
    unsigned int uBitsNeeded = 14u;
    if (uEntityClassification != 0u) {
        uBitsNeeded += 8u;
    }
    uBitsNeeded += Asura_MessagePacking::GetBitsRequiredForGuid(uToGuid);
    uBitsNeeded += Asura_MessagePacking::GetBitsRequiredForGuid(uFromGuid);
    uBitsNeeded += 32u;
    if (uDataSize != 0u) {
        uBitsNeeded += 1u;
        uBitsNeeded += 11u;
    }
    unsigned int uBytesNeeded = ((uBitsNeeded + 7u) >> 3) + uDataSize;
    return uBytesNeeded;
}








// match: 0x01038030
unsigned int Asura_MessagePacking::GetBytesRequiredForMessage(const Asura_MessageHeader &xMsgHeader)
{
    unsigned int uEntityClassification = xMsgHeader.GetEntityClassification();
    unsigned int uToGuid = xMsgHeader.GetToGuid();
    unsigned int uFromGuid = xMsgHeader.GetFromGuid();
    float fSentTime = xMsgHeader.GetSentTime();
    unsigned int uDataSize = xMsgHeader.GetDataSize();
    return Asura_MessagePacking::GetBytesRequiredForMessage(uEntityClassification, uToGuid, uFromGuid, fSentTime, uDataSize);
}





// match: 0x01038230
unsigned int Asura_MessagePacking::PackMessageToBuffer(unsigned char *pucBuffer, unsigned int uBufferSize, const Asura_Message &xMsg)
{
    const unsigned short usEntityClassification = static_cast<unsigned short>(xMsg.GetEntityClassification());
    const unsigned int uToGuid = xMsg.GetToGuid();
    const unsigned int uFromGuid = xMsg.GetFromGuid();
    const float fSentTime = xMsg.GetSentTime();
    const unsigned int uDataSize = xMsg.GetDataSize();
    unsigned int uPackedDataSize = 0u;
    const void *pPackedData = NULL;
    bool bMessageDataWasPacked;
    {
        bMessageDataWasPacked = false;
        uPackedDataSize = uDataSize;
        pPackedData = xMsg.GetData();
    }

    unsigned int uBytesNeeded = Asura_MessagePacking::GetBytesRequiredForMessage(usEntityClassification, uToGuid, uFromGuid, fSentTime, uPackedDataSize);
    if (uBytesNeeded > uBufferSize) {
        return 0u;
    }

    Asura_BitPacker xBitPacker(15u);

    unsigned short usMsgID = static_cast<unsigned short>(xMsg.GetMsgID());
    Asura_MessagePacking::PackMsgID(usMsgID, &xBitPacker);

    if (usEntityClassification != 0) {
        xBitPacker.PackBool(true);
        Asura_MessagePacking::PackEntityClassification(usEntityClassification, &xBitPacker);
    } else {
        xBitPacker.PackBool(false);
    }

    if (uToGuid != 999u) {
        xBitPacker.PackBool(true);
        Asura_MessagePacking::PackGuid(uToGuid, &xBitPacker);
    } else {
        xBitPacker.PackBool(false);
    }

    if (uFromGuid != 999u) {
        xBitPacker.PackBool(true);
        Asura_MessagePacking::PackGuid(uFromGuid, &xBitPacker);
    } else {
        xBitPacker.PackBool(false);
    }

    Asura_Maths::Asura_IntOrFloat xSentTime;
    xSentTime.F = fSentTime;
    xBitPacker.PackBool(true);
    xBitPacker.Pack(xSentTime.I, 32u);

    if (uDataSize != 0u) {
        xBitPacker.PackBool(true);
        xBitPacker.PackBool(bMessageDataWasPacked);
        xBitPacker.Pack(uPackedDataSize, 11u);
    } else {
        xBitPacker.PackBool(false);
    }

    unsigned int uPackerDataLen;
    const void *pPackerData = xBitPacker.GetResult(uPackerDataLen);

    Asura_Mem::Copy(pucBuffer, pPackerData, uPackerDataLen);
    Asura_Mem::Copy(pucBuffer + uPackerDataLen, pPackedData, uPackedDataSize);















































    ASURA_ASSERT(uBytesNeeded == (uPackerDataLen + uPackedDataSize), "bytes written doesn't match predicted value");
    return uBytesNeeded;
}




// match: 0x01038620
const void *Asura_MessagePacking::UnpackBufferToMessageHeader(const void *pData, bool bGuaranteed, Asura_MessageHeader &xMsgHeader, unsigned int &uSizeOfPackedData)
{
    const unsigned char *pucData = static_cast<const unsigned char *>(pData);
    Asura_BitUnpacker xBitUnpacker(pucData, 15u);
    xMsgHeader.m_usMsgID = static_cast<unsigned short>(Asura_MessagePacking::UnpackMsgID(&xBitUnpacker));
    if (xBitUnpacker.UnpackBool()) {
        xMsgHeader.m_usEntityClassification = static_cast<unsigned short>(Asura_MessagePacking::UnpackEntityClassification(&xBitUnpacker));
    } else {
        xMsgHeader.m_usEntityClassification = 0;
    }

    if (xBitUnpacker.UnpackBool()) {
        xMsgHeader.m_uToGuid = Asura_MessagePacking::UnpackGuid(&xBitUnpacker);
    } else {
        xMsgHeader.m_uToGuid = 999u;
    }

    if (xBitUnpacker.UnpackBool()) {
        xMsgHeader.m_uFromGuid = Asura_MessagePacking::UnpackGuid(&xBitUnpacker);
    } else {
        xMsgHeader.m_uFromGuid = 999u;
    }

    bool bHasSentTime = xBitUnpacker.UnpackBool();




















    ASURA_ASSERT(bHasSentTime, "omitting sent time not supported yet");

    Asura_Maths::Asura_IntOrFloat xSentTime;
    xSentTime.I = xBitUnpacker.Unpack(32u);
    xMsgHeader.m_fSentTime = xSentTime.F;

    if (xBitUnpacker.UnpackBool()) {
        const bool bDataIsPacked = xBitUnpacker.UnpackBool();
        if (bDataIsPacked) {
            const Asura_NetMsg *pxNetMsg = Asura_NetMsg::FindNetMsgObject(xMsgHeader.GetMsgID(), xMsgHeader.GetEntityClassification());
            if (pxNetMsg == NULL) {
                pxNetMsg = Asura_Network::RegisterNetMsg(xMsgHeader.GetMsgID(), xMsgHeader.GetEntityClassification());
            }







            ASURA_ASSERT(pxNetMsg, "failed to find netmsg for decompression. Server & client build out of sync?");
            if (pxNetMsg != NULL) {
                xMsgHeader.SetDataSize(pxNetMsg->GetDataSize());
                uSizeOfPackedData = xBitUnpacker.Unpack(11u);
            } else {
                uSizeOfPackedData = 0u;
                xMsgHeader.SetDataSize(0u);
            }
        } else {
            xMsgHeader.SetDataSize(xBitUnpacker.Unpack(11u));
        }
    } else {
        uSizeOfPackedData = 0u;
        xMsgHeader.SetDataSize(0u);
    }

    xMsgHeader.SetGuaranteed(bGuaranteed);

    unsigned int uBitsRead = xBitUnpacker.GetNextBitToRead();
    unsigned int uNumBytes = (uBitsRead + 7u) >> 3;
    return pucData + uNumBytes;
}


















// match: 0x01038BE0
unsigned int Asura_MessagePacking::GetGuidRange(unsigned int uGuid)
{
    GuidRange eGuidRange;
    if (uGuid <= 3u) {
        eGuidRange = GuidRange_0_to_3;
    } else if (uGuid <= 2047u) {
        eGuidRange = GuidRange_0_to_2047;
    } else if (uGuid <= 262143u) {
        eGuidRange = GuidRange_0_to_262143;
    } else {
        eGuidRange = GuidRange_0_to_16million;
    }
    return eGuidRange;
}












// match: 0x01038C60
unsigned int Asura_MessagePacking::GetBitsRequiredForGuid(unsigned int uGuid)
{
    if (uGuid == 999u) {
        return 0u;
    } else {
        return auGUID_RANGE_BITS[Asura_MessagePacking::GetGuidRange(uGuid)] + 2u;
    }
}




// match: 0x01038CD0
void Asura_MessagePacking::PackGuid(unsigned int uGuid, Asura_BitPacker *pxPacker)
{
    GuidRange eGuidRange = static_cast<GuidRange>(Asura_MessagePacking::GetGuidRange(uGuid));
    pxPacker->Pack(eGuidRange, 2u);
    pxPacker->Pack(uGuid, auGUID_RANGE_BITS[eGuidRange]);
}
// match: 0x01038D50
unsigned int Asura_MessagePacking::UnpackGuid(Asura_BitUnpacker *pxUnpacker)
{
    unsigned int uGuidRange = pxUnpacker->Unpack(2u);
    ASURA_ASSERT(uGuidRange < NumGuidRanges, "invalid guid range");
    unsigned int uGuid = pxUnpacker->Unpack(auGUID_RANGE_BITS[uGuidRange]);
    return uGuid;
}
// match: 0x01038E20
void Asura_MessagePacking::PackMsgID(unsigned short usMsgID, Asura_BitPacker *pxPacker)
{
    if (usMsgID >= 32768) {
        usMsgID = static_cast<unsigned short>(usMsgID - 32553);
    }
    pxPacker->Pack(usMsgID, 9u);
}
// match: 0x01038E90
unsigned short Asura_MessagePacking::UnpackMsgID(Asura_BitUnpacker *pxUnpacker)
{
    unsigned int uMsgID = pxUnpacker->Unpack(9u);
    if (uMsgID >= 215u) {
        uMsgID += 32553u;
    }
    return static_cast<unsigned short>(uMsgID);
}
// match: 0x01038F00
unsigned int Asura_MessagePacking::GetBitsRequiredForMsgID(unsigned short usMsgID)
{
    return 9u;
}
// match: 0x01038F40
void Asura_MessagePacking::PackEntityClassification(unsigned short usEntityClassification, Asura_BitPacker *pxPacker)
{
    if (usEntityClassification >= 32768) {
        usEntityClassification = static_cast<unsigned short>(usEntityClassification - 32670);
    }
    pxPacker->Pack(usEntityClassification, 8u);
}
// match: 0x01038FB0
unsigned short Asura_MessagePacking::UnpackEntityClassification(Asura_BitUnpacker *pxUnpacker)
{
    unsigned int uEntityClassification = pxUnpacker->Unpack(8u);
    if (uEntityClassification >= 98u) {
        uEntityClassification += 32670u;
    }
    return static_cast<unsigned short>(uEntityClassification);
}
// match: 0x01039020
unsigned int Asura_MessagePacking::GetBitsRequiredForEntityClassification(unsigned short usEntityClassification)
{
    return 8u;
}
// match: 0x01039060
void Asura_MessageHeader::ChangeByteOrder()
{
}
