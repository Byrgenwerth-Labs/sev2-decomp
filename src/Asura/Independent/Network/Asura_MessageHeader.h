#pragma once

#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Message.h"

class Asura_BitPacker;
class Asura_BitUnpacker;

static const Asura_NetMsg_CompressedPositionSettings Asura_NetMsg_CompressedPositionSettings_Normal = { 9, 5, 9, 6 };

static const unsigned int uASURA_MESSAGE_HEADER_DATA_SIZE_MASK = 0x7FFFFFFF;
static const unsigned int uASURA_MESSAGE_HEADER_GUARANTEED_BIT_MASK = 0x80000000;















// pdbx: 0x1C587, 20 bytes
class Asura_MessageHeader {
public:
 // match: 0x010389D0
    unsigned short GetMsgID() const { return m_usMsgID; }
    // match: 0x010380E0
    unsigned short GetEntityClassification() const { return m_usEntityClassification; }
    // match: 0x01038120
    unsigned int GetToGuid() const { return m_uToGuid; }
    // match: 0x01038160
    unsigned int GetFromGuid() const { return m_uFromGuid; }
    // match: 0x010381A0
    float GetSentTime() const { return m_fSentTime; }
    // match: 0x010381E0
    unsigned int GetDataSize() const { return m_uDataSizeAndGuaranteedBit & uASURA_MESSAGE_HEADER_DATA_SIZE_MASK; }
    // match: 0x0107AAD0
    bool IsGuaranteed() const { return (m_uDataSizeAndGuaranteedBit & uASURA_MESSAGE_HEADER_GUARANTEED_BIT_MASK) != 0; }
 // match: 0x01038A10
    void SetDataSize(unsigned int uDataSize) {
        ASURA_ASSERTF(uDataSize <= uASURA_MESSAGE_HEADER_DATA_SIZE_MASK, "That's a rather large message... %u bytes", uDataSize);
        m_uDataSizeAndGuaranteedBit = (m_uDataSizeAndGuaranteedBit & uASURA_MESSAGE_HEADER_GUARANTEED_BIT_MASK) | uDataSize;
    }
 // match: 0x01038AF0
    void SetGuaranteed(bool bGuaranteed) {
        m_uDataSizeAndGuaranteedBit = (m_uDataSizeAndGuaranteedBit & uASURA_MESSAGE_HEADER_DATA_SIZE_MASK) | (bGuaranteed ? uASURA_MESSAGE_HEADER_GUARANTEED_BIT_MASK : 0);
    }










 // match: 0x0106F0A0
    const Asura_MessageHeader &operator=(const Asura_Message &m)
    {
        m_usMsgID = m.m_usMsgID;
        m_usEntityClassification = m.m_usEntityClassification;
        m_uToGuid = m.To;
        m_uFromGuid = m.From;
        m_fSentTime = m.SentTime;
        SetDataSize(m.m_uDataSize);
        SetGuaranteed(m.IsUsingGuaranteedDelivery());
        return *this;
    }

    void ChangeByteOrder();
 // match: 0x0107C460
    bool operator==(const Asura_MessageHeader &xRHS) const
    {






        return xRHS.m_usMsgID == m_usMsgID && xRHS.m_usEntityClassification == m_usEntityClassification && xRHS.m_uToGuid == m_uToGuid && xRHS.m_uFromGuid == m_uFromGuid && xRHS.m_fSentTime == m_fSentTime && xRHS.GetDataSize() == GetDataSize() && xRHS.IsGuaranteed() == IsGuaranteed();
    }
    /* 0x0000 */ unsigned short m_usMsgID;
    /* 0x0002 */ unsigned short m_usEntityClassification;
    /* 0x0004 */ unsigned int m_uToGuid;
    /* 0x0008 */ unsigned int m_uFromGuid;
    /* 0x000C */ float m_fSentTime;
private:
    /* 0x0010 */ unsigned int m_uDataSizeAndGuaranteedBit;
};

class Asura_MessagePacking {
public:
    static unsigned int PackMessageToBuffer(unsigned char *, unsigned int, const Asura_Message &);
    static const void *UnpackBufferToMessageHeader(const void *, bool, Asura_MessageHeader &, unsigned int &);
    static unsigned int GetBytesRequiredForMessage(unsigned int, unsigned int, unsigned int, float, unsigned int);
    static unsigned int GetBytesRequiredForMessage(const Asura_MessageHeader &);
    static void PackMsgID(unsigned short, Asura_BitPacker *);
    static unsigned short UnpackMsgID(Asura_BitUnpacker *);
    static unsigned int GetBitsRequiredForMsgID(unsigned short);
    static void PackEntityClassification(unsigned short, Asura_BitPacker *);
    static unsigned short UnpackEntityClassification(Asura_BitUnpacker *);
    static unsigned int GetBitsRequiredForEntityClassification(unsigned short);
    static void PackGuid(unsigned int, Asura_BitPacker *);
    static unsigned int UnpackGuid(Asura_BitUnpacker *);
    static unsigned int GetBitsRequiredForGuid(unsigned int);
private:
    static unsigned int GetGuidRange(unsigned int);
};
