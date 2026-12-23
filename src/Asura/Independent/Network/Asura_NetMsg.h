#pragma once

#include "UnitTest/Asura_UnitTest.h"
#include "Core/Asura_HashedList.h"
class Asura_BitPacker;
class Asura_BitUnpacker;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_NetMsg;
struct Asura_NetMsg_CompressedPositionSettings;
class Asura_NetMsg_MasterInstance;
class Asura_NetMsg_Recipients;
class Asura_NetMsg_SlaveInstance;
class Asura_NetMsg_UpdateData;
class Asura_Quat;
class Asura_Vector_3;

// guess: Asura_NetMsg_FieldType: read by 44 modules; narrowest common header (44 readers)
// pdbx: 0x91DF, 4 bytes
enum Asura_NetMsg_FieldType {
    Asura_FieldType_char = 0,
    Asura_FieldType_uchar = 1,
    Asura_FieldType_short = 2,
    Asura_FieldType_ushort = 3,
    Asura_FieldType_int = 4,
    Asura_FieldType_uint = 5,
    Asura_FieldType_float = 6,
    Asura_FieldType_vector3 = 7,
    Asura_FieldType_vector2 = 8,
    Asura_FieldType_euler3 = 9,
    Asura_FieldType_quat = 10,
    Asura_FieldType_UprightQuat = 11,
    Asura_FieldType_CompressedPosition = 12,
    Asura_FieldType_CompressedFloat = 13,
    Asura_FieldType_uint_bits = 14,
    Asura_FieldType_CompressedQuat = 15,
    Asura_FieldType_uint_Bitfield = 16,
    Asura_FieldType_UnicodeString = 17,
    Asura_FieldType_Guid = 18,
    Asura_FieldType_ContainerUID = 19,
    Asura_FieldType_CompressedPositionOrZero = 20,
    Asura_FieldType_CompressedQuatOrIdentity = 21,
    NUM_ASURA_NETMSG_FIELD_TYPES = 22,
};

// guess: Asura_NetMsg_ThresholdType: read by 44 modules; narrowest common header (44 readers)
// pdbx: 0x91E1, 4 bytes
enum Asura_NetMsg_ThresholdType {
    Asura_Threshold_ConstantValue = 0,
    Asura_Threshold_AnyChange = 1,
    Asura_Threshold_Magnitude = 2,
    Asura_Threshold_NotEqual = 3,
    Asura_Threshold_NeverSent = 4,
    NUM_ASURA_NETMSG_THRESHOLD_TYPES = 5,
};




// guess: Asura_MsgData_ValidClientGuid: read by 2 modules; narrowest common header (44 readers)
// pdbx: 0x1D585, 4 bytes
class Asura_MsgData_ValidClientGuid {
public:
    /* 0x0000 */ unsigned int Guid;
};

// guess: Asura_NetMsg_CompressedPositionSettings: read by 3 modules; narrowest common header (44 readers)
// pdbx: 0x921E, 16 bytes
struct Asura_NetMsg_CompressedPositionSettings {
    /* 0x0000 */ unsigned int m_uBitsX;
    /* 0x0004 */ unsigned int m_uBitsY;
    /* 0x0008 */ unsigned int m_uBitsZ;
    /* 0x000C */ unsigned int m_uBitsF;
};













































































































































































































































// pdbx: 0x925A, 1 bytes
class Asura_NetMsg_System {
public:
    // match: 0x014E58D0
    // Asura_NetMsg_System::SetPlayerEntityClassForProject
    static void SetPlayerEntityClassForProject(unsigned short usEntityClass) { s_usEntityClassificationPlayer = usEntityClass; }
    static void Initialise();
    static void BeginUpdate();
    static bool AddAsuraMessage(const Asura_Message *pxMsg);
    static void SendUpdate();
    static void Shutdown();
    static void Reset();
    static void ProcessSlaveUpdatePackage(const unsigned char *const pucData, unsigned short usNumBytes, float fSentTime);
    static bool PackMessageData(const Asura_Message &xMsg, unsigned int &uDataSize, const void *&pData);
    static bool UnpackMessageData(Asura_Message &xMsg, unsigned int uDataSize, const void *pData);
    static void InitialiseFromClientUpdateData(const Asura_Message *pxMsg, const void *pxData);
    static void InitialiseFromData(const void *pxData, const unsigned short usMsgID, const unsigned short usClassification, const unsigned int uFromGuid, const bool bMaster);
    static unsigned int GetMessageSummaries(const unsigned char *const pucData, unsigned short usNumBytes, unsigned int uArraySize, unsigned char *aucHeaderSize, unsigned short *ausMsgIDOut, unsigned short *ausEntityClassOut, unsigned int *auGuidOut, unsigned short *ausDataSizeOut, bool *abIsFullUpdate, bool *abIsTimeOffset);
    static bool BeginMessage(unsigned short usMsgID, unsigned short usEntityClassification, unsigned int uGuid, unsigned int uMaxDataSize, unsigned char ucMaxFields);
    static void AddMessageDataFieldID(unsigned int uFieldIndex);
    static bool EndMessage(bool bAddEndOfDataField, bool bSkippedLastUpdate);
    static void EntityDestroyed(unsigned int uGuid);
    static void AllowLODUpdates(bool bEnable);
    static bool AreLODUpdatesAllowed();
    static void SetUseLODUpdates(bool bEnable);
    static bool IsUsingLODUpdates();
    static bool SetPositionCompression(const Asura_NetMsg_CompressedPositionSettings &xSettings);
    static const Asura_NetMsg_CompressedPositionSettings &GetPositionCompression();
    static float GetCompressedPosMaxX();
    static float GetCompressedPosMaxY();
    static float GetCompressedPosMaxZ();
    static bool CanCompressPosition(const Asura_Vector_3 &xPosition);
    static void CompressPosition(const Asura_Vector_3 &xPosition, Asura_BitPacker &xPacker);
    static void UncompressPosition(Asura_Vector_3 &xPosition, Asura_BitUnpacker &xUnpacker);
    static void SendFullUpdate(unsigned short usMsgID, unsigned short usEntityClassification, unsigned int uGuid);
    static void SetProjectShouldSendMessageToClientFunction(bool (__cdecl *)(unsigned int, const Asura_Message *));
    static void SetNetMsgLodThresholdFromDistance(unsigned int uThreshold, float fDistance);
    static void DoSomeTests();
    static void SendTestData();
    static void ProcessTestData(const void *pData, unsigned int uDataSize);
private:
    static bool IsInitialised();
    static void SkipMessageData(const Asura_NetMsg &xNetMsg, Asura_BitUnpacker &xBitUnpacker);





    friend class Asura_NetMsg_UpdateData; friend class Asura_NetMsg_MasterInstance;





















































    // match: 0x01054490
    // Asura_NetMsg_System::NeedToAddMessageHeader
    static bool NeedToAddMessageHeader() { return s_pxAsuraMessageToAdd != NULL; }
    static void AddMessageHeader();
    static void AddBytes(const unsigned char *, unsigned int);
    static void AddBits(unsigned int uValue, unsigned int uNumBits);
    static float GetNetMsgLodThreshold(unsigned int uThreshold);
    static bool s_bIsInitialised;
    static bool s_bLODUpdatesAllowed;
    static bool s_bIsUsingLODUpdates;
    static unsigned short s_usEntityClassificationPlayer;
    static unsigned int s_uMaxDistinctClientUpdates;
    static unsigned int s_uNumClientsForThisUpdate;
    static const Asura_Message *s_pxAsuraMessageToAdd;
    static bool s_bCanAddMessages;
    static Asura_NetMsg_UpdateData **s_apxClientsForCurMessage;
    static unsigned int s_uNumClientsForCurMessage;
    static float s_afNetMsgLodThresholds[4];
    static bool (__cdecl *s_pfnProjectShouldSendClientMessage)(unsigned int, const Asura_Message *);
    static Asura_NetMsg_UpdateData *s_axUpdateData;
    static Asura_NetMsg_Recipients *s_pxRecipients;
    static Asura_NetMsg_UpdateData *s_pxTemporaryUpdateData;
};
























// pdbx: 0x9266, 56 bytes
class Asura_NetMsg_Field {
public:
    /* 0x0000 */ const char *m_szDbgName;
    /* 0x0004 */ unsigned char m_ucFieldType;
    /* 0x0005 */ unsigned char m_ucBitOffset;
    /* 0x0006 */ unsigned short m_usByteOffset;
    /* 0x0008 */ unsigned char m_ucFieldDataSourceSizeInBits;
    /* 0x0009 */ unsigned char m_ucFieldDataSendSizeInBits;
    /* 0x000A */ unsigned char m_ucThresholdType;
    /* 0x000B */ unsigned char m_ucFieldSizeInBytes;
    /* 0x000C */ float m_fThresholdValue;
    /* 0x0010 */ float m_fMinValue;
    /* 0x0014 */ float m_fMaxValue;
    /* 0x0018 */ char m_acNumBits[32];
    bool HasChanged(const unsigned char *pucCurValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const;
    void AddDataToMessage(const unsigned char *pucCurValue, Asura_NetMsg_Recipients &xRecipients) const;
    void ExtractFieldData(unsigned char *pucInstanceCurData, Asura_BitUnpacker &xBitUnpacker) const;
    void GetSendDataSize(unsigned int &uBytes, unsigned int &uBits) const;
    // match: 0x01059A00
    // Asura_NetMsg_Field::GetName
    const char *GetName() const { return m_szDbgName; }
private:
    bool HasIntegerChanged(const unsigned char *pucCurrentValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const;
    bool HasFloatChanged(const unsigned char *pucCurrentValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const;
    bool HasVector3Changed(const unsigned char *pucCurrentValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const;
    bool HasEuler3Changed(const unsigned char *pucCurrentValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const;
    bool HasQuatChanged(const unsigned char *pucCurrentValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const;
    bool HasBitfieldChanged(const unsigned char *pucCurValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const;
    bool HasStringChanged(const unsigned char *pucCurValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const;
    bool HasVector2Changed(const unsigned char *pucCurrentValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const;
};














































// pdbx: 0x921C, 24 bytes
class Asura_NetMsg {
public:
    Asura_NetMsg(unsigned short usMsgID, unsigned short usEntityClassification, unsigned char ucNumFields, unsigned short usDataSize);
    ~Asura_NetMsg();
    void RegisterField(const char *szDbgName, Asura_NetMsg_FieldType eFieldType, unsigned int uByteOffset, unsigned int uFieldSize, unsigned char ucArraySize, Asura_NetMsg_ThresholdType eThresholdType, float fThresholdValue);
    void RegisterIntFieldBits(const char *szDbgName, Asura_NetMsg_FieldType eFieldType, unsigned int uByteOffset, unsigned int uFieldSize, unsigned int uBits, unsigned char ucArraySize, Asura_NetMsg_ThresholdType eThresholdType);
    void RegisterBitfieldFieldBits(const char *szDbgName, Asura_NetMsg_FieldType eFieldType, unsigned int uByteOffset, unsigned int uFieldSize, unsigned int uBits, unsigned char ucFirstBit, Asura_NetMsg_ThresholdType eThresholdType, const char *pcBFDesc);
    void RegisterUnicodeStringField(const char *szDbgName, Asura_NetMsg_FieldType eFieldType, unsigned int uByteOffset, unsigned char ucArraySize, Asura_NetMsg_ThresholdType eThresholdType);
    void RegisterFloatFieldBits(const char *szDbgName, Asura_NetMsg_FieldType eFieldType, unsigned int uByteOffset, unsigned int uFieldSize, unsigned int uBits, float fMinValue, float fMaxValue, unsigned char ucArraySize, Asura_NetMsg_ThresholdType eThresholdType, float fThresholdValue);
    void EndRegistration();
    void ChangeFieldThreshold(unsigned int uByteOffset, unsigned int uFieldSize, unsigned char ucArraySize, Asura_NetMsg_ThresholdType eThresholdType);
    Asura_NetMsg_ThresholdType GetFieldThresholdType(unsigned int uByteOffset) const;
    void SetBaseOffset(unsigned int uOffset);
    // match: 0x0105D0C0
    // Asura_NetMsg::GetMsgID
    unsigned short GetMsgID() const { return m_usMsgID; }
    // match: 0x0105D100
    // Asura_NetMsg::GetEntityClassification
    unsigned short GetEntityClassification() const { return m_usEntityClassification; }
    // match: 0x01038BA0
    // Asura_NetMsg::GetDataSize
    unsigned short GetDataSize() const { return m_usDataSize; }
    // match: 0x0105C650
    // Asura_NetMsg::GetMaxSendDataSize
    unsigned int GetMaxSendDataSize() const { return m_usMaxSendDataSize; }

    // match: 0x01058280
    // Asura_NetMsg::GetField
    const Asura_NetMsg_Field &GetField(unsigned int uFieldID) const
    {
        ASURA_ASSERT(uFieldID < m_ucNumFields, "invalid field index");
        return m_axFields[uFieldID];
    }
    // match: 0x01058340
    // Asura_NetMsg::GetNumFields
    unsigned char GetNumFields() const { return m_ucNumFields; }
    unsigned int UnpackToInstance(unsigned char *pucInstanceData, bool &bSkippedLastUpdate, Asura_BitUnpacker &xBitUnpacker) const;
    void PackWholeMessage(const void *pMessage, Asura_NetMsg_Recipients &xRecipients) const;
    void UnpackWholeMessage(void *pMessage, Asura_BitUnpacker &xBitUnpacker) const;
    Asura_NetMsg_MasterInstance *FindMasterInstance(unsigned int uGuid) const;
    Asura_NetMsg_SlaveInstance *FindSlaveInstance(unsigned int uGuid) const;
    void AddToMasterInstanceList(Asura_NetMsg_MasterInstance *pxObject) const;
    void AddToSlaveInstanceList(Asura_NetMsg_SlaveInstance *pxObject) const;
    void RemoveFromMasterInstanceList(Asura_NetMsg_MasterInstance *pxObject) const;
    void RemoveFromSlaveInstanceList(Asura_NetMsg_SlaveInstance *pxObject) const;





    // match: 0x01062CA0
    // Asura_NetMsg::GetGuid
    unsigned int GetGuid() const
    {
        return MakeGuid(m_usMsgID, m_usEntityClassification);
    }
    // match: 0x01062EC0
    // Asura_NetMsg::IsDestroyed
    bool IsDestroyed() const { return false; }

    // match: 0x01058030
    // Asura_NetMsg::MakeGuid
    static unsigned int MakeGuid(unsigned short usMsgID, unsigned short usEntityClassification)
    {
        unsigned int uTemp = usMsgID;
        uTemp = uTemp << 16 | usEntityClassification;
        return uTemp;
    }
    static const Asura_NetMsg *FindNetMsgObject(unsigned short usMsgID, unsigned short usEntityClassification);
    static void UnregisterAll();
private:
    /* 0x0000 */ const unsigned short m_usMsgID;
    /* 0x0002 */ const unsigned short m_usEntityClassification;
    /* 0x0004 */ Asura_NetMsg_Field *m_axFields;
    /* 0x0008 */ const unsigned short m_usDataSize;
    /* 0x000A */ unsigned short m_usMaxSendDataSize;
    /* 0x000C */ unsigned char m_ucNumFields;
    /* 0x0010 */ Asura_Hashed_List<Asura_NetMsg_MasterInstance> *m_pxMasterInstanceList;
    /* 0x0014 */ Asura_Hashed_List<Asura_NetMsg_SlaveInstance> *m_pxSlaveInstanceList;
    static unsigned char s_ucMaxFields;
    static unsigned int s_uRegistrationBaseOffset;
    static Asura_Hashed_List<Asura_NetMsg> s_xNetMsgList; friend class Asura_NetMsg_System;
};

// guess: Asura_NetMsg_Data_CompressedNormal: out-of-line functions in Asura_NetMsg.cpp (4)
// pdbx: 0x1C5B8, 1 bytes
class Asura_NetMsg_Data_CompressedNormal {
public:
    static void To16Bits(const Asura_Vector_3 &xIn, unsigned short *pusOut);
    static void From16Bits(unsigned short usIn, Asura_Vector_3 *pxOut);
    static void To24Bits(const Asura_Vector_3 &xIn, unsigned char *pucOut);
    static void From24Bits(const unsigned char *pucIn, Asura_Vector_3 *pxOut);
};
