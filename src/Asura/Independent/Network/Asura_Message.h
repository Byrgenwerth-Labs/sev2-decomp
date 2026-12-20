#pragma once

// pdbx: 0x385B, 32 bytes
class Asura_Message {
public:
    Asura_Message();
private:
    Asura_Message(const Asura_Message &);
public:
    const void *GetData() const;
    void *GetData();
    unsigned int GetDataSize() const;
    void SetMsgID(unsigned short usMsgID);
    unsigned short GetMsgID() const;
    void SetEntityClassification(unsigned short usEntityClassification);
    unsigned short GetEntityClassification() const;
    void UseGuaranteedDelivery();
    bool IsUsingGuaranteedDelivery() const;
    void SetAsForwarded();
    bool IsForwarded() const;
    float GetSentTime() const;
    void ForceSentTime(float);
    void SetFromGuid(unsigned int uGuid);
    unsigned int GetFromGuid() const;
    void SetToGuid(unsigned int uGuid);
    unsigned int GetToGuid() const;
    /* 0x0000 */ unsigned int To;
    /* 0x0004 */ unsigned int From;
    /* 0x0008 */ float DeliveryTime;
private:
    Asura_Message &operator=(const Asura_Message &);
    /* 0x000C */ unsigned short m_usMsgID;
    /* 0x000E */ unsigned short m_usEntityClassification;
    /* 0x0010 */ unsigned int m_uDataSize;
    /* 0x0014 */ void *m_pData;
    /* 0x0018:0 */ unsigned int m_bGuaranteed : 1;
    /* 0x0018:1 */ unsigned int m_bIsForwarded : 1;
    union {
        /* 0x0018:2 */ unsigned int m_bAllocatedOwnData : 1;
        /* 0x0018 */ unsigned int m_uFlags;
    };
    /* 0x001C */ float SentTime;
};
