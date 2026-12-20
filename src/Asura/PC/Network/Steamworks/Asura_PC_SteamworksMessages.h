#pragma once






























struct Asura_Steam_Msg_Header {
    unsigned int m_uMagicNumber;
    unsigned short m_usMsgID;
    unsigned short m_usVPort;

    Asura_Steam_Msg_Header() {}

    // match: 0x01404520
    Asura_Steam_Msg_Header(unsigned short usType, unsigned short usVPort)
    {
        SetType(usType, usVPort);
    }

    // match: 0x014041A0
    bool IsValid() const
    {
        return m_uMagicNumber == 0x459D1D37;
    }

    // match: 0x014041F0
    void SetType(const unsigned short usType, const unsigned short usVPort)
    {
        m_uMagicNumber = 0x459D1D37;
        m_usMsgID = usType;
        m_usVPort = usVPort;
    }

    // match: 0x01404250
    unsigned short GetType() const
    {
        return m_usMsgID;
    }

    // match: 0x01404290
    char *GetMessageBody()
    {
        // RULE-EXCEPTION: R4, message payload immediately follows the header
        return reinterpret_cast<char *>(this + 1);
    }

    const char *GetMessageBody() const
    {
        // RULE-EXCEPTION: R4, message payload immediately follows the header
        return reinterpret_cast<const char *>(this + 1);
    }
};

#include <pshpack4.h>
struct ASRS_Msg_PeerAuthData {
    unsigned __int64 uSteamID;
    bool bShouldAuth;
    bool bPad;
    unsigned short usAuthTicketSize;
    char acAuthTicketData[1024];

    // match: 0x014146D0
    const char *GetAuthTicketAddress() const
    {
        return acAuthTicketData;
    }

    // match: 0x01414D50
    char *GetAuthTicketAddress()
    {
        return acAuthTicketData;
    }

    // match: 0x01414710
    unsigned short GetUsedSize() const { return sizeof(ASRS_Msg_PeerAuthData) - sizeof(acAuthTicketData) + usAuthTicketSize; }
};
#include <poppack.h>

struct ASRS_Msg_ConnectData {
    unsigned short usDataSize;
    unsigned short usVersion;

    const char *GetDataAddress() const
    {
        // RULE-EXCEPTION: R4, connect data immediately follows the header
        return reinterpret_cast<const char *>(this + 1);
    }
};

struct ASRS_Msg_AcceptReject {
    bool bAccept;
};

struct ASRS_Msg_ConnectResult {
    int iResponse;
};

struct ASRS_Msg_Disconnect {
    unsigned short uReason;
};














































struct ASC_Msg_Voice {
    unsigned short usDataSize;
    unsigned short usChecksum;

    // match: 0x014042D0
    char *GetDataAddress()
    {
        // RULE-EXCEPTION: R4, voice data immediately follows the header
        return reinterpret_cast<char *>(this + 1);
    }

    const char *GetDataAddress() const
    {
        // RULE-EXCEPTION: R4, voice data immediately follows the header
        return reinterpret_cast<const char *>(this + 1);
    }
};
