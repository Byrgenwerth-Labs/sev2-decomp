#pragma once

#include "UnitTest/Asura_UnitTest.h"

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

// pdbx: 0x925A, 1 bytes
class Asura_NetMsg_System {
public:
    static void SetPlayerEntityClassForProject(unsigned short usEntityClass);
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
    static bool NeedToAddMessageHeader();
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
    const char *GetName() const;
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
    unsigned short GetMsgID() const;
    unsigned short GetEntityClassification() const;
    unsigned short GetDataSize() const;
    unsigned int GetMaxSendDataSize() const;
    const Asura_NetMsg_Field &GetField(unsigned int uFieldID) const;
    unsigned char GetNumFields() const;
    unsigned int UnpackToInstance(unsigned char *pucInstanceData, bool &bSkippedLastUpdate, Asura_BitUnpacker &xBitUnpacker) const;
    void PackWholeMessage(const void *pMessage, Asura_NetMsg_Recipients &xRecipients) const;
    void UnpackWholeMessage(void *pMessage, Asura_BitUnpacker &xBitUnpacker) const;
    Asura_NetMsg_MasterInstance *FindMasterInstance(unsigned int uGuid) const;
    Asura_NetMsg_SlaveInstance *FindSlaveInstance(unsigned int uGuid) const;
    void AddToMasterInstanceList(Asura_NetMsg_MasterInstance *pxObject) const;
    void AddToSlaveInstanceList(Asura_NetMsg_SlaveInstance *pxObject) const;
    void RemoveFromMasterInstanceList(Asura_NetMsg_MasterInstance *pxObject) const;
    void RemoveFromSlaveInstanceList(Asura_NetMsg_SlaveInstance *pxObject) const;
    unsigned int GetGuid() const;
    bool IsDestroyed() const;
    static unsigned int MakeGuid(unsigned short usMsgID, unsigned short usEntityClassification);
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
    static Asura_Hashed_List<Asura_NetMsg> s_xNetMsgList;
};

// guess: ApproximationsNetMsgTest: out-of-line functions in Asura_NetMsg.cpp (2)
// pdbx: 0x1D5C7, 24 bytes, vtable 0x0197F21C
class ApproximationsNetMsgTest : public Asura_UnitTest_Test {
public:
    typedef Asura_UnitTest_Test PARENT;
    ApproximationsNetMsgTest();
protected:
    virtual void PerformTest();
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

// guess: Asura_NetMsg_CompressedPositions: out-of-line functions in Asura_NetMsg.cpp (15)
// pdbx: 0x1D65F, 1 bytes
class Asura_NetMsg_CompressedPositions {
public:
    static bool CanCompress(const Asura_Vector_3 &xPos);
private:
    static bool CanCompress(const float fMaxInteger, const float fIn);
public:
    static bool FromVector(const Asura_Vector_3 &xPos, unsigned int &uX, unsigned int &uY, unsigned int &uZ);
    static void ToVector(Asura_Vector_3 &xPos, const unsigned int uX, const unsigned int uY, const unsigned int uZ);
    static bool SetCompression(const Asura_NetMsg_CompressedPositionSettings &xSettings);
    static const Asura_NetMsg_CompressedPositionSettings &GetCompression();
    static unsigned int GetNumBitsX();
    static unsigned int GetNumBitsY();
    static unsigned int GetNumBitsZ();
    static float GetMaxX();
    static float GetMaxY();
    static float GetMaxZ();
private:
    static bool Compress(const float fMaxInteger, const float fIn, unsigned int &uOut);
    static void Decompress(const unsigned int uIntegerBits, const unsigned int uIn, float &fOut);
    static float CalculateMaxValue(unsigned int uBits);
    static Asura_NetMsg_CompressedPositionSettings s_xCPS;
    static const unsigned int s_uBitsS;
    static float s_fMaxX;
    static float s_fMaxY;
    static float s_fMaxZ;
    static float s_fMaxF;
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

// guess: Asura_NetMsg_MasterInstance: out-of-line functions in Asura_NetMsg.cpp (10)
// pdbx: 0x1D5E3, 36 bytes
class Asura_NetMsg_MasterInstance {
    Asura_NetMsg_MasterInstance(const Asura_NetMsg_MasterInstance &);
public:
    Asura_NetMsg_MasterInstance(unsigned int uGuid, const Asura_NetMsg *pxNetMsg, float fHeartbeatInterval, const void *pInitialData);
private:
    Asura_NetMsg_MasterInstance &operator=(const Asura_NetMsg_MasterInstance &);
public:
    ~Asura_NetMsg_MasterInstance();
    unsigned char *GetData();
    bool SendDataUpdate(const Asura_Message *pxMsg);
    unsigned int GetHeaderSize();
    unsigned int GetGuid() const;
    bool IsDestroyed() const;
    void SendFullUpdate();
    void AdvanceTimerByOneHeartbeat();
protected:
    void DoFieldUpdate(unsigned int uFieldIndex, bool bIsFullUpdate);
    /* 0x0000 */ const unsigned int m_uGuid;
    /* 0x0004 */ const Asura_NetMsg *const m_pxNetMsg;
    /* 0x0008 */ unsigned char *m_pucCurrentData;
    /* 0x000C */ unsigned char *m_pucLastSentData;
    /* 0x0010 */ char *m_pcFieldChangedLastSend;
    /* 0x0014 */ unsigned int m_uTimeOfNextFullUpdate;
    /* 0x0018 */ const unsigned int m_uHeartbeat;
    /* 0x001C */ bool m_bSentAnythingLastUpdate;
    /* 0x0020 */ unsigned char *m_aucNumDropped;
};

// guess: Asura_NetMsg_Recipients: out-of-line functions in Asura_NetMsg.cpp (5)
// pdbx: 0x1D5CE, 8 bytes
class Asura_NetMsg_Recipients {
public:
    Asura_NetMsg_Recipients(Asura_NetMsg_UpdateData **pxArray, unsigned int uArraySize);
    void AddBits(unsigned int uValue, unsigned int uNumBits);
    void AddGuid(unsigned int uGuid);
    void AddContainerUniqueID(unsigned int uUniqueID);
    void ChangeArraySize(unsigned int uNewSize);
private:
    /* 0x0000 */ Asura_NetMsg_UpdateData **m_pxArray;
    /* 0x0004 */ unsigned int m_uArraySize;
};

// guess: Asura_NetMsg_SlaveInstance: out-of-line functions in Asura_NetMsg.cpp (7)
// pdbx: 0x1D5F3, 12 bytes
class Asura_NetMsg_SlaveInstance {
public:
    Asura_NetMsg_SlaveInstance(unsigned int uGuid, const Asura_NetMsg *pxNetMsg);
    ~Asura_NetMsg_SlaveInstance();
    void ProcessReceivedData(float fSentTime, Asura_BitUnpacker &xBitUnpacker, bool bIsFirstUpdate);
    void SendMessageA(const unsigned char *pucData, float fSentTime);
    unsigned int GetGuid() const;
    bool IsDestroyed() const;
    unsigned char *GetData();
protected:
    /* 0x0000 */ const unsigned int m_uGuid;
    /* 0x0004 */ const Asura_NetMsg *const m_pxNetMsg;
    /* 0x0008 */ unsigned char *m_pucCurrentData;
};

// guess: Asura_NetMsg_TestClass: out-of-line functions in Asura_NetMsg.cpp (6)
// pdbx: 0x1D6BA, 296 bytes
class Asura_NetMsg_TestClass {
public:
    Asura_NetMsg_TestClass();
    static Asura_NetMsg *RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static unsigned char GetNumFields();
    void SetTestData();
    void ChangeAllFields();
    /* 0x0000 */ char m_cSignedChar;
    /* 0x0001 */ unsigned char m_ucUnsignedChar;
    /* 0x0002 */ short m_sSignedShort;
    /* 0x0004 */ unsigned short m_usUnsignedShort;
    /* 0x0008 */ int m_iSignedInt;
    /* 0x000C */ unsigned int m_uUnsignedInt;
    /* 0x0010 */ float m_fFloat;
    /* 0x0014 */ Asura_Vector_2 m_xVector2;
    /* 0x001C */ Asura_Vector_3 m_xVector3;
    /* 0x0028 */ Asura_Euler_3 m_xEuler3;
    /* 0x0034 */ Asura_Quat m_xQuat;
    /* 0x0044 */ unsigned int m_uInt27bits;
    /* 0x0048 */ unsigned int m_uInt0to4;
    /* 0x004C */ bool m_bBoolAs1bit;
    union {
        struct {
            /* 0x0050:0 */ unsigned int m_bIsControlledByAnyPlayer : 1;
            /* 0x0050:1 */ unsigned int m_bDamaged : 1;
            /* 0x0050:2 */ unsigned int m_bCloaked : 1;
            /* 0x0050:3 */ unsigned int m_bTargeted : 1;
            /* 0x0050:4 */ unsigned int m_bRemoteControllingVehicle : 1;
            /* 0x0050:5 */ unsigned int m_bLocalShieldActive : 1;
            /* 0x0050:6 */ unsigned int m_bCorpseAlphaOut : 1;
            /* 0x0050:7 */ unsigned int m_bOnGamescene : 1;
            /* 0x0050:8 */ unsigned int m_bShowHeroFX : 1;
            /* 0x0050:9 */ unsigned int m_bHero : 1;
            /* 0x0050:10 */ unsigned int m_bIsIndoors : 1;
            /* 0x0050:11 */ unsigned int m_bClientPosAndOriTimeValid : 1;
        };
        /* 0x0050 */ unsigned int m_uCUAllFlags;
    };
    union {
        struct {
            /* 0x0054:0 */ unsigned int m_bActive : 1;
            /* 0x0054:1 */ unsigned int m_bForceTargetFoot : 1;
            /* 0x0054:2 */ unsigned int m_bForceTargetVehicle : 1;
            /* 0x0054:3 */ unsigned int m_bForceTargetIonStrike : 1;
            /* 0x0054:4 */ unsigned int m_bTargetable : 1;
        };
        /* 0x0054 */ unsigned int m_uBF3PhysicalFlags;
    };
    union {
        struct {
            /* 0x0058:0 */ unsigned int m_u2bitsCB1 : 2;
            /* 0x0058:2 */ unsigned int m_u7bitsCB1 : 7;
            /* 0x0058:9 */ unsigned int m_u1bitCB1A : 1;
            /* 0x0058:10 */ unsigned int m_u13bitsCB1 : 13;
            /* 0x0058:23 */ unsigned int m_u1bitCB1B : 1;
            /* 0x0058:24 */ unsigned int m_u8bitsCB1 : 8;
        };
        /* 0x0058 */ unsigned int m_uComplexBitfield1;
    };
    union {
        struct {
            /* 0x005C:0 */ unsigned int m_u2bitsCB2 : 2;
            /* 0x005C:2 */ unsigned int m_u7bitsCB2 : 7;
            /* 0x005C:9 */ unsigned int m_u1bitCB2A : 1;
            /* 0x005C:10 */ unsigned int m_u13bitsCB2 : 13;
            /* 0x005C:23 */ unsigned int m_u1bitCB2B : 1;
            /* 0x005C:24 */ unsigned int m_u8bitsCB2 : 8;
        };
        /* 0x005C */ unsigned int m_uComplexBitfield2;
    };
    /* 0x0060 */ wchar_t m_awcName32[32];
    /* 0x00A0 */ wchar_t m_awcName32Pad1[32];
    /* 0x00E0 */ wchar_t m_awcName32Pad2[32];
    /* 0x0120 */ unsigned int m_uGuid;
    /* 0x0124 */ unsigned int m_uContainerUniqueID;
};

// guess: Asura_NetMsg_TestClass_Approximations: out-of-line functions in Asura_NetMsg.cpp (6)
// pdbx: 0x1D6CB, 80 bytes
class Asura_NetMsg_TestClass_Approximations {
public:
    Asura_NetMsg_TestClass_Approximations();
    static Asura_NetMsg *RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static unsigned char GetNumFields();
    void SetTestData();
    void ChangeAllFields();
    /* 0x0000 */ Asura_Vector_3 m_xCompressedVector3;
    /* 0x000C */ float m_fCompressedFloat4bits;
    /* 0x0010 */ float m_fCompressedFloat17bits;
    /* 0x0014 */ Asura_Quat m_xCompressedQuat;
    /* 0x0024 */ Asura_Quat m_xUprightQuat;
    /* 0x0034 */ Asura_Vector_3 m_xCompressedPositionOrZero;
    /* 0x0040 */ Asura_Quat m_xCompressedQuatOrIdentity;
};

// guess: Asura_NetMsg_UpdateData: out-of-line functions in Asura_NetMsg.cpp (17)
// pdbx: 0x1D643, 36 bytes
class Asura_NetMsg_UpdateData {
    Asura_NetMsg_UpdateData(const Asura_NetMsg_UpdateData &);
public:
    Asura_NetMsg_UpdateData();
private:
    Asura_NetMsg_UpdateData &operator=(const Asura_NetMsg_UpdateData &);
public:
    ~Asura_NetMsg_UpdateData();
    void Restart(unsigned int uPlayerGuid);
    void NewFrame();
    void Send(unsigned int uTo, unsigned int uFrom);
    void AddMessageHeader();
    void AddTimeOffset();
    bool RoomForBytes(unsigned int uNumBytes) const;
    bool RoomForBits(unsigned int uNumBits) const;
    void AddBytes(const unsigned char *, unsigned int);
    void AddBits(unsigned int uValue, unsigned int uNumBits);
    void AddGuid(unsigned int uGuid);
    void AddContainerUniqueID(unsigned int uUniqueID);
    bool IsPositionValid() const;
    const Asura_Vector_3 &GetPosition() const;
    unsigned int GetGuid() const;
    void ResetBitPacker();
    void GetUnpackData(unsigned int &uDataSize, const void *&pData);
private:
    /* 0x0000 */ Asura_BitPacker *m_pxBitPacker;
    /* 0x0004 */ unsigned int m_uNumMessages;
    /* 0x0008 */ unsigned int m_uNumTimeOffsets;
    /* 0x000C */ float m_fSentTimeForCurrentPacket;
    /* 0x0010 */ bool m_bNeedToAddTimeOffset;
    /* 0x0011 */ bool m_bPositionValid;
    /* 0x0014 */ Asura_Vector_3 m_xPosition;
    /* 0x0020 */ unsigned int m_uGuid;
};

// guess: Asura_NetMsg_UprightQuatData: out-of-line functions in Asura_NetMsg.cpp (2)
// pdbx: 0x1D64C, 2 bytes
class Asura_NetMsg_UprightQuatData {
public:
    void FromQuat(const Asura_Quat &xQuat);
    void ToQuat(Asura_Quat &xQuat) const;
    union {
        struct {
            /* 0x0000:0 */ unsigned short m_bQuatYNegative : 1;
            /* 0x0000:1 */ unsigned short m_usEulerY : 15;
        };
        /* 0x0000 */ unsigned short m_usData;
    };
};

// guess: ExactTestsNetMsgTest: out-of-line functions in Asura_NetMsg.cpp (2)
// pdbx: 0x1D5B9, 24 bytes, vtable 0x0197F1F8
class ExactTestsNetMsgTest : public Asura_UnitTest_Test {
public:
    typedef Asura_UnitTest_Test PARENT;
    ExactTestsNetMsgTest();
protected:
    virtual void PerformTest();
};

// match: 0x01038BA0
inline unsigned short Asura_NetMsg::GetDataSize() const { return m_usDataSize; }
