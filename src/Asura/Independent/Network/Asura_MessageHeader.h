#pragma once

#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Message.h"

class Asura_BitPacker;
class Asura_BitUnpacker;

static const Asura_NetMsg_CompressedPositionSettings Asura_NetMsg_CompressedPositionSettings_Normal = { 9, 5, 9, 6 };

static const unsigned int uASURA_MESSAGE_HEADER_DATA_SIZE_MASK = 0x7FFFFFFF;
static const unsigned int uASURA_MESSAGE_HEADER_GUARANTEED_BIT = 0x80000000;

class Asura_MessageHeader {
public:
    unsigned short GetMsgID() const { return m_usMsgID; }
    unsigned short GetEntityClassification() const { return m_usEntityClassification; }
    unsigned int GetToGuid() const { return m_uToGuid; }
    unsigned int GetFromGuid() const { return m_uFromGuid; }
    float GetSentTime() const { return m_fSentTime; }
    unsigned int GetDataSize() const { return m_uDataSizeAndGuaranteedBit & uASURA_MESSAGE_HEADER_DATA_SIZE_MASK; }
    bool IsGuaranteed() const { return (m_uDataSizeAndGuaranteedBit & uASURA_MESSAGE_HEADER_GUARANTEED_BIT) != 0; }






















    void SetDataSize(unsigned int uDataSize)
    {
        ASURA_ASSERTF(uDataSize <= uASURA_MESSAGE_HEADER_DATA_SIZE_MASK, "That's a rather large message... %u bytes", uDataSize);
        m_uDataSizeAndGuaranteedBit = (m_uDataSizeAndGuaranteedBit & uASURA_MESSAGE_HEADER_GUARANTEED_BIT) | uDataSize;
    }

    void SetGuaranteed(bool bGuaranteed)
    {
        m_uDataSizeAndGuaranteedBit = (m_uDataSizeAndGuaranteedBit & uASURA_MESSAGE_HEADER_DATA_SIZE_MASK) | (bGuaranteed ? uASURA_MESSAGE_HEADER_GUARANTEED_BIT : 0);
    }

    void ChangeByteOrder();

    const Asura_MessageHeader &operator=(const Asura_Message &m);

    /* 0x0000 */ unsigned short m_usMsgID;
    /* 0x0002 */ unsigned short m_usEntityClassification;
    /* 0x0004 */ unsigned int m_uToGuid;
    /* 0x0008 */ unsigned int m_uFromGuid;
    /* 0x000C */ float m_fSentTime;

    bool operator==(const Asura_MessageHeader &xRHS) const
    {
        return xRHS.m_usMsgID == m_usMsgID
            && xRHS.m_usEntityClassification == m_usEntityClassification
            && xRHS.m_uToGuid == m_uToGuid
            && xRHS.m_uFromGuid == m_uFromGuid
            && xRHS.m_fSentTime == m_fSentTime
            && xRHS.GetDataSize() == GetDataSize()
            && xRHS.IsGuaranteed() == IsGuaranteed();
    }

private:
    /* 0x0010 */ unsigned int m_uDataSizeAndGuaranteedBit;
};

// match: 0x0106F0A0
inline const Asura_MessageHeader &Asura_MessageHeader::operator=(const Asura_Message &m)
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
