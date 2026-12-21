#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_MessageHeader.h"
#include "Core/Asura_BitPacker.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Maths.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Container/Asura_Container_Compression.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Core/Memory/Asura_Mem.h"
#include "Entity/Asura_Entity_System.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Network/Asura_NetTransport_System.h"




// data: 0x01A2F1E0
unsigned int dbg_uMaxInitialHeartbeatTimerValue = 2000;
// data: 0x01A2F1E4
unsigned int dbg_uMaxFullUpdateBatchSize = 200;
// data: 0x01A2F1E8
float dbg_fQuatApproximationThreshold = 0.001f;
// data: 0x01A2F1EC
float dbg_fCompQuatFastApproximationThreshold = 0.0000025f;
// data: 0x01BCD8E2
bool dbg_bDisableAsuraNetMsgSystem;
// data: 0x01BCD8D4
unsigned int g_uFullUpdateBatchSize;
// data: 0x01BCD8D8
unsigned int g_uInitialHeartbeatTimerValue;






const float fASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES = 0.1f;

const unsigned int uASURA_NETMSG_UPDATE_PACKAGE_MAX_SIZE = 1024;
const unsigned int uASURA_NETMSG_BITS_PER_BYTE = 8;
const unsigned int uASURA_NETMSG_NUM_LOD_THRESHOLDS = 4;
const unsigned int uBITS_FOR_FIELD_INDEX = 6;
const unsigned int uMAX_FIELDID = 61;
const unsigned int uMAX_BYTE_OFFSET = 0xFFFF;













































// pdbx: 0x1D643, 36 bytes
class Asura_NetMsg_UpdateData {
    Asura_NetMsg_UpdateData(const Asura_NetMsg_UpdateData &);
    Asura_NetMsg_UpdateData &operator=(const Asura_NetMsg_UpdateData &);
public:

    // match: 0x010503E0
    // Asura_NetMsg_UpdateData::Asura_NetMsg_UpdateData
    Asura_NetMsg_UpdateData()
    {
        m_pxBitPacker = new Asura_BitPacker(1024);
        m_bPositionValid = false;
        m_uGuid = 999;
    }
    // match: 0x010507B0
    // Asura_NetMsg_UpdateData::~Asura_NetMsg_UpdateData
    ~Asura_NetMsg_UpdateData() {
        delete m_pxBitPacker;
    }
    // match: 0x01051B80
    // Asura_NetMsg_UpdateData::Restart
    void Restart(unsigned int uPlayerGuid) {
        m_uNumMessages = 0;
        m_uNumTimeOffsets = 0;
        m_bNeedToAddTimeOffset = false;

        m_pxBitPacker->Reset();


        m_pxBitPacker->SkipBytes(1);

        m_fSentTimeForCurrentPacket = Asura_Timers::GetServerAbsoluteTime();



        const Asura_ServerEntity_PhysicalObject *pxPlayer = Asura_ServerEntity_PhysicalObject::FindEntity(uPlayerGuid);



        if (pxPlayer && !pxPlayer->IsDead())
        {
            m_bPositionValid = true;
            m_xPosition = pxPlayer->GetPosition();
        }
        else
        {
            m_bPositionValid = false;
        }

        m_uGuid = uPlayerGuid;
    }
    // match: 0x01051C90
    // Asura_NetMsg_UpdateData::NewFrame
    void NewFrame() {
        if (m_uNumMessages > 0)
        {
            m_bNeedToAddTimeOffset = true;
        }
        else
        {

            m_fSentTimeForCurrentPacket = Asura_Timers::GetServerAbsoluteTime();
        }
    }
    // match: 0x010527D0
    // Asura_NetMsg_UpdateData::Send
    void Send(unsigned int uTo, unsigned int uFrom) {

        if (m_uNumMessages == 0) return;


        ASURA_ASSERT(m_uNumMessages + m_uNumTimeOffsets < 256, "num messages overflowed");
        m_pxBitPacker->SetByte(0, static_cast<unsigned char>(m_uNumMessages + m_uNumTimeOffsets));


        unsigned int uDataSize;
        const void *pData = m_pxBitPacker->GetResult(uDataSize);

        Asura_Message *pxMessage = Asura_Network::CreateMessage(155, uDataSize, 0, pData);
        ASURA_ASSERT(pxMessage, "failed to create message");
        if (pxMessage == NULL) return;

        pxMessage->To = uTo;
        pxMessage->From = uFrom;
        pxMessage->SentTime = m_fSentTimeForCurrentPacket;


        bool bDestroyMessage = true;
        bool bSetSentTime = false;
        Asura_Network::Send(pxMessage, bDestroyMessage, bSetSentTime);
    }
    // match: 0x01053E00
    // Asura_NetMsg_UpdateData::AddMessageHeader
    void AddMessageHeader() {
        if (m_bNeedToAddTimeOffset)
        {
            AddTimeOffset();
        }

        unsigned short usMsgID = Asura_NetMsg_System::s_pxAsuraMessageToAdd->GetMsgID();
        unsigned short usEntityClassification = Asura_NetMsg_System::s_pxAsuraMessageToAdd->GetEntityClassification();
        unsigned int uGuid = Asura_NetMsg_System::s_pxAsuraMessageToAdd->From;


        bool bHasMsgID = usMsgID != 152;
        m_pxBitPacker->PackBool(bHasMsgID);
        if (bHasMsgID)
        {

            Asura_MessagePacking::PackMsgID(usMsgID, m_pxBitPacker);
        }


        ASURA_ASSERT(Asura_NetMsg_System::s_usEntityClassificationPlayer != AsuraEntityClass_NotSet, "player entity classification not set. You need to call Asura_NetMsg_System::SetPlayerEntityClassForProject()");
        bool bHasEntityClassification = usEntityClassification != Asura_NetMsg_System::s_usEntityClassificationPlayer;
        m_pxBitPacker->PackBool(bHasEntityClassification);
        if (bHasEntityClassification)
        {

            Asura_MessagePacking::PackEntityClassification(usEntityClassification, m_pxBitPacker);
        }





        bool bGuidNotInRange1000to1031 = (uGuid < 1000 || uGuid > 1031);
        m_pxBitPacker->PackBool(bGuidNotInRange1000to1031);
        if (bGuidNotInRange1000to1031)
        {
            Asura_MessagePacking::PackGuid(uGuid, m_pxBitPacker);
        }
        else
        {

            unsigned int uCompressedGuid = uGuid - 1000;
            m_pxBitPacker->Pack(uCompressedGuid, 5);
        }

        m_uNumMessages++;
    }
    // match: 0x01054030
    // Asura_NetMsg_UpdateData::AddTimeOffset
    void AddTimeOffset() {


        float fTimeOffset = Asura_Timers::GetServerAbsoluteTime() - m_fSentTimeForCurrentPacket;
        ASURA_ASSERT(fTimeOffset >= 0.0f, "negative time offset");
        if (fTimeOffset > 0.0f)
        {
            if (RoomForBits(Asura_MessagePacking::GetBitsRequiredForMsgID(0) + 11))
            {
                unsigned int uTimeOffset = Asura_Maths::FloatToInt(fTimeOffset * 1000.0f);
                if (uTimeOffset > 1023)
                {
                    __Asura_OutputToDebugger("clamping time offset for NetMsg.\n");
                    uTimeOffset = 1023;
                }
                m_pxBitPacker->PackBool(true);
                Asura_MessagePacking::PackMsgID(0, m_pxBitPacker);
                m_pxBitPacker->Pack(uTimeOffset, 10);

                m_uNumTimeOffsets++;
            }
            else
            {
                ASURA_ASSERT(false, "no room to add time offset");
            }
        }

        m_bNeedToAddTimeOffset = false;
    }
    // match: 0x01053CB0
    // Asura_NetMsg_UpdateData::RoomForBytes

    bool RoomForBytes(unsigned int uNumBytes) const {
        return m_pxBitPacker->RoomForBytes(uNumBytes);
    }
    // match: 0x010542A0
    // Asura_NetMsg_UpdateData::RoomForBits

    bool RoomForBits(unsigned int uNumBits) const {
        return m_pxBitPacker->RoomForBits(uNumBits);
    }



    void AddBytes(const unsigned char *, unsigned int);






    // match: 0x01054560
    // Asura_NetMsg_UpdateData::AddBits
    void AddBits(unsigned int uValue, unsigned int uNumBits)
    {
        ASURA_ASSERT(RoomForBits(uNumBits), "CRASH BUG: no room for data");
        m_pxBitPacker->Pack(uValue, uNumBits);
    }
    // match: 0x01059D50
    // Asura_NetMsg_UpdateData::AddGuid
    void AddGuid(unsigned int uGuid) {
        ASURA_ASSERT(RoomForBits(32), "CRASH BUG: no room for data");
        Asura_MessagePacking::PackGuid(uGuid, m_pxBitPacker);
    }
    // match: 0x01059EB0
    // Asura_NetMsg_UpdateData::AddContainerUniqueID
    void AddContainerUniqueID(unsigned int uUniqueID) {
        ASURA_ASSERT(RoomForBits(Asura_Container_Compression::GetMaxNumBitsForUniqueID()), "CRASH BUG: no room for data");
        Asura_Container_Compression::PackUniqueID(uUniqueID, *m_pxBitPacker);
    }
    // match: 0x010529D0
    // Asura_NetMsg_UpdateData::GetGuid

    unsigned int GetGuid() const { return m_uGuid; }
    // match: 0x01053410
    // Asura_NetMsg_UpdateData::ResetBitPacker
    void ResetBitPacker() {
        m_pxBitPacker->Reset();
    }
    // match: 0x01053470
    // Asura_NetMsg_UpdateData::GetUnpackData
    void GetUnpackData(unsigned int &uDataSize, const void *&pData) {
        pData = m_pxBitPacker->GetResult(uDataSize);
    }
    // match: 0x0105D140
    // Asura_NetMsg_UpdateData::IsPositionValid
    bool IsPositionValid() const { return m_bPositionValid; }
    // match: 0x0105D180
    // Asura_NetMsg_UpdateData::GetPosition
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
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
// pdbx: 0x1D5CE, 8 bytes
class Asura_NetMsg_Recipients {
public:
    // match: 0x010504B0
    // Asura_NetMsg_Recipients::Asura_NetMsg_Recipients

    Asura_NetMsg_Recipients(Asura_NetMsg_UpdateData **pxArray, unsigned int uArraySize) : m_pxArray(pxArray), m_uArraySize(uArraySize) { }
    // match: 0x01059C30
    // Asura_NetMsg_Recipients::AddBits
    void AddBits(unsigned int uValue, unsigned int uNumBits) {
        for (unsigned int u = 0; u < m_uArraySize; ++u)
        {
            m_pxArray[u]->AddBits(uValue, uNumBits);
        }
    }
    // match: 0x01059CC0
    // Asura_NetMsg_Recipients::AddGuid
    void AddGuid(unsigned int uGuid) {
        for (unsigned int u = 0; u < m_uArraySize; ++u)
        {
            m_pxArray[u]->AddGuid(uGuid);
        }
    }
    // match: 0x01059E20
    // Asura_NetMsg_Recipients::AddContainerUniqueID
    void AddContainerUniqueID(unsigned int uUniqueID) {
        for (unsigned int u = 0; u < m_uArraySize; ++u)
        {
            m_pxArray[u]->AddContainerUniqueID(uUniqueID);
        }
    }
    // match: 0x010534D0
    // Asura_NetMsg_Recipients::ChangeArraySize
    void ChangeArraySize(unsigned int uNewSize) {
        m_uArraySize = uNewSize;
    }
private:
    /* 0x0000 */ Asura_NetMsg_UpdateData **m_pxArray;
    /* 0x0004 */ unsigned int m_uArraySize;
};
// pdbx: 0x1D64C, 2 bytes
class Asura_NetMsg_UprightQuatData {
public:
    // match: 0x01059FC0
    // Asura_NetMsg_UprightQuatData::FromQuat



    void FromQuat(const Asura_Quat &xQuat) {
        ASURA_ASSERT(Asura_Maths::Abs(xQuat.x) < 1e-6f && Asura_Maths::Abs(xQuat.z) < 1e-6f, "not an upright quat");

        Asura_Euler_3 xEuler;
        xQuat.ToEuler(xEuler);
        ASURA_ASSERT(Asura_Maths::Abs(xEuler.x) < 1e-6f && Asura_Maths::Abs(xEuler.z) < 1e-6f, "not an upright euler");
        float fEulerY = xEuler.y;


        while (fEulerY < 0.0f)
        {
            fEulerY += Asura_Maths::Deg360;
        }
        while (fEulerY >= Asura_Maths::Deg360)
        {
            fEulerY -= Asura_Maths::Deg360;
        }

        fEulerY /= Asura_Maths::Deg360;

        fEulerY *= 32768.0f;
        ASURA_ASSERT(Asura_Maths::FloatToInt_Chop(fEulerY) < 32768, "u_short overflow");
        m_usEulerY = Asura_Maths::FloatToInt_Chop(fEulerY);
        m_bQuatYNegative = (xQuat.y < 0.0f) ? 1 : 0;
    }
    // match: 0x0105A3E0
    // Asura_NetMsg_UprightQuatData::ToQuat
    void ToQuat(Asura_Quat &xQuat) const {
        float fEulerY = static_cast<float>(m_usEulerY);
        fEulerY /= 32768.0f;
        fEulerY *= Asura_Maths::Deg360;

        Asura_Euler_3 xEuler(0.0f, fEulerY, 0.0f);
        xQuat.FromEuler(xEuler);
        ASURA_ASSERT(Asura_Maths::Abs(xQuat.x) < 1e-6f && Asura_Maths::Abs(xQuat.z) < 1e-6f, "not an upright quat");

        bool bQuatYNegative = xQuat.y < 0.0f;
        if (m_bQuatYNegative != bQuatYNegative)
        {
            xQuat.y = -xQuat.y;
            xQuat.w = -xQuat.w;
        }
    }
    union {
        struct {
            /* 0x0000:0 */ unsigned short m_bQuatYNegative : 1;
            /* 0x0000:1 */ unsigned short m_usEulerY : 15;
        };
        /* 0x0000 */ unsigned short m_usData;
    };
};
// pdbx: 0x1D65F, 1 bytes
class Asura_NetMsg_CompressedPositions {
public:
    // match: 0x01050D90
    // Asura_NetMsg_CompressedPositions::CanCompress




    static bool CanCompress(const Asura_Vector_3 &xPos) {
        bool bResult = true;
        bResult &= CanCompress(s_fMaxX, xPos.x);
        bResult &= CanCompress(s_fMaxY, xPos.y);
        bResult &= CanCompress(s_fMaxZ, xPos.z);
        return bResult;
    }
    // match: 0x010511D0
    // Asura_NetMsg_CompressedPositions::FromVector
    static bool FromVector(const Asura_Vector_3 &xPos, unsigned int &uX, unsigned int &uY, unsigned int &uZ) {
        bool bResult = true;
        bResult &= Compress(s_fMaxX, xPos.x, uX);
        bResult &= Compress(s_fMaxY, xPos.y, uY);
        bResult &= Compress(s_fMaxZ, xPos.z, uZ);

        return bResult;
    }
    // match: 0x01051840
    // Asura_NetMsg_CompressedPositions::ToVector
    static void ToVector(Asura_Vector_3 &xPos, const unsigned int uX, const unsigned int uY, const unsigned int uZ) {
        Decompress(s_xCPS.m_uBitsX, uX, xPos.x);
        Decompress(s_xCPS.m_uBitsY, uY, xPos.y);
        Decompress(s_xCPS.m_uBitsZ, uZ, xPos.z);
    }
    // match: 0x01050500
    // Asura_NetMsg_CompressedPositions::SetCompression
    static bool SetCompression(const Asura_NetMsg_CompressedPositionSettings &xSettings) {
        bool bResult = true;



        if (xSettings.m_uBitsX + xSettings.m_uBitsF + s_uBitsS > 32 || xSettings.m_uBitsY + xSettings.m_uBitsF + s_uBitsS > 32 || xSettings.m_uBitsZ + xSettings.m_uBitsF + s_uBitsS > 32)
        {
            ASURA_ASSERT(false, "Invalid compression settings");
            bResult = false;
        }
        else
        {
            s_xCPS = xSettings;

            s_fMaxX = CalculateMaxValue(s_xCPS.m_uBitsX);
            s_fMaxY = CalculateMaxValue(s_xCPS.m_uBitsY);
            s_fMaxZ = CalculateMaxValue(s_xCPS.m_uBitsZ);
            s_fMaxF = CalculateMaxValue(s_xCPS.m_uBitsF);
        }

        return bResult;
    }
    // match: 0x01050B50
    // Asura_NetMsg_CompressedPositions::GetCompression
    static const Asura_NetMsg_CompressedPositionSettings &GetCompression() {
        return s_xCPS;
    }










private:
    // match: 0x01050E70
    // Asura_NetMsg_CompressedPositions::CanCompress
    static bool CanCompress(const float fMaxInteger, const float fIn)
    {
        unsigned int uOut = (fIn < 0.0f) ? 1 : 0;
        float fIntegerPart;
        modff(fIn, &fIntegerPart);
        if (uOut)
        {
            fIntegerPart = -fIntegerPart;
        }
        if (fIntegerPart < fMaxInteger)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    // match: 0x010513B0
    // Asura_NetMsg_CompressedPositions::Compress
    static bool Compress(const float fMaxInteger, const float fIn, unsigned int &uOut) {
        uOut = (fIn < 0.0f) ? 1 : 0;
        float fIntegerPart;
        float fFractionalPart = modff(fIn, &fIntegerPart);
        if (uOut)
        {
            fIntegerPart = -fIntegerPart;
            fFractionalPart = -fFractionalPart;
        }

        ASURA_ASSERT(fFractionalPart >= 0.0f && fFractionalPart < 1.0f, "modff behaved unexpectedly");
        fFractionalPart *= s_fMaxF;
        uOut |= Asura_Maths::FloatToInt_Chop(fFractionalPart) << s_uBitsS;

        ASURA_ASSERTF(fIntegerPart < fMaxInteger, "Position %f out of range for NetMsg compression", fIn);


        const float fIntegerClamp = fMaxInteger - 1.0f;
        fIntegerPart = Asura_Maths::Min(fIntegerPart, fIntegerClamp);
        uOut |= Asura_Maths::FloatToInt_Chop(fIntegerPart) << (s_uBitsS + s_xCPS.m_uBitsF);

        return fIntegerPart < fMaxInteger;
    }
    // match: 0x010518E0
    // Asura_NetMsg_CompressedPositions::Decompress
    static void Decompress(const unsigned int uIntegerBits, const unsigned int uIn, float &fOut) {
        float fFractionalPart = static_cast<float>((uIn >> s_uBitsS) & ((1 << s_xCPS.m_uBitsF) - 1));
        fFractionalPart /= s_fMaxF;
        fOut = static_cast<float>((uIn >> (s_uBitsS + s_xCPS.m_uBitsF)) & ((1 << uIntegerBits) - 1));
        fOut += fFractionalPart;
        if (uIn & s_uBitsS)
        {
            fOut = -fOut;
        }
    }
    // match: 0x010506A0
    // Asura_NetMsg_CompressedPositions::CalculateMaxValue
    static float CalculateMaxValue(unsigned int uBits) {
        return static_cast<float>(1 << uBits);
    }
public:
    // match: 0x010512C0
    // Asura_NetMsg_CompressedPositions::GetNumBitsX
    static unsigned int GetNumBitsX() { return s_uBitsS + s_xCPS.m_uBitsX + s_xCPS.m_uBitsF; }
    // match: 0x01051310
    // Asura_NetMsg_CompressedPositions::GetNumBitsY
    static unsigned int GetNumBitsY() { return s_uBitsS + s_xCPS.m_uBitsY + s_xCPS.m_uBitsF; }
    // match: 0x01051360
    // Asura_NetMsg_CompressedPositions::GetNumBitsZ
    static unsigned int GetNumBitsZ() { return s_uBitsS + s_xCPS.m_uBitsZ + s_xCPS.m_uBitsF; }
    // match: 0x01050BE0
    // Asura_NetMsg_CompressedPositions::GetMaxX
    static float GetMaxX() { return s_fMaxX; }
    // match: 0x01050C70
    // Asura_NetMsg_CompressedPositions::GetMaxY
    static float GetMaxY() { return s_fMaxY; }
    // match: 0x01050D00
    // Asura_NetMsg_CompressedPositions::GetMaxZ
    static float GetMaxZ() { return s_fMaxZ; }
private:
    static Asura_NetMsg_CompressedPositionSettings s_xCPS;
    static const unsigned int s_uBitsS;
    static float s_fMaxX;
    static float s_fMaxY;
    static float s_fMaxZ;
    static float s_fMaxF;
};
// data: 0x0197C988
const unsigned int Asura_NetMsg_CompressedPositions::s_uBitsS = 1;
// data: 0x01BCD8E4
Asura_NetMsg_CompressedPositionSettings Asura_NetMsg_CompressedPositions::s_xCPS;
// data: 0x01BCD8F4
float Asura_NetMsg_CompressedPositions::s_fMaxX;
// data: 0x01BCD8F8
float Asura_NetMsg_CompressedPositions::s_fMaxY;
// data: 0x01BCD8FC
float Asura_NetMsg_CompressedPositions::s_fMaxZ;
// data: 0x01BCD900
float Asura_NetMsg_CompressedPositions::s_fMaxF;


// pdbx: 0x1D5E3, 36 bytes
class Asura_NetMsg_MasterInstance {
    Asura_NetMsg_MasterInstance(const Asura_NetMsg_MasterInstance &);
    Asura_NetMsg_MasterInstance &operator=(const Asura_NetMsg_MasterInstance &);
public:
    Asura_NetMsg_MasterInstance(unsigned int uGuid, const Asura_NetMsg *pxNetMsg, float fHeartbeatInterval, const void *pInitialData);
    ~Asura_NetMsg_MasterInstance();
    // match: 0x01052130
    // Asura_NetMsg_MasterInstance::GetData


    unsigned char *GetData() { return m_pucCurrentData; }
    bool SendDataUpdate(const Asura_Message *pxMsg);
    // match: 0x01063870
    // Asura_NetMsg_MasterInstance::IsDestroyed
    bool IsDestroyed() const { return false; }
    // match: 0x01063680
    // Asura_NetMsg_MasterInstance::GetGuid
    unsigned int GetGuid() const { return m_uGuid; }
    unsigned int GetHeaderSize();
    // match: 0x01054CC0
    // Asura_NetMsg_MasterInstance::SendFullUpdate
    void SendFullUpdate()
    {
        m_uTimeOfNextFullUpdate = Asura_Timers::GetMSecsSinceStart();
    }
    // match: 0x01052640
    // Asura_NetMsg_MasterInstance::AdvanceTimerByOneHeartbeat
    void AdvanceTimerByOneHeartbeat()
    {
        m_uTimeOfNextFullUpdate += m_uHeartbeat;
    }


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




// pdbx: 0x1D5F3, 12 bytes
class Asura_NetMsg_SlaveInstance {
public:
    Asura_NetMsg_SlaveInstance(unsigned int uGuid, const Asura_NetMsg *pxNetMsg);
    ~Asura_NetMsg_SlaveInstance();
    void ProcessReceivedData(float fSentTime, Asura_BitUnpacker &xBitUnpacker, bool bIsFirstUpdate);
    void SendMessageA(const unsigned char *pucData, float fSentTime);
    // match: 0x01063EF0
    // Asura_NetMsg_SlaveInstance::IsDestroyed
    bool IsDestroyed() const { return false; }
    // match: 0x01063D00
    // Asura_NetMsg_SlaveInstance::GetGuid


    unsigned int GetGuid() const { return m_uGuid; }
    // match: 0x01052690
    // Asura_NetMsg_SlaveInstance::GetData
    unsigned char *GetData() { return m_pucCurrentData; }
protected:
    /* 0x0000 */ const unsigned int m_uGuid;
    /* 0x0004 */ const Asura_NetMsg *const m_pxNetMsg;
    /* 0x0008 */ unsigned char *m_pucCurrentData;
};




// data: 0x01A2F1F0
float Asura_NetMsg_System::s_afNetMsgLodThresholds[4] = { 625.0f, 40000.0f, 160000.0f, 250000.0f };
// data: 0x01BCD8B4
Asura_NetMsg_UpdateData *Asura_NetMsg_System::s_pxTemporaryUpdateData;
// data: 0x01BCD8B8
Asura_NetMsg_Recipients *Asura_NetMsg_System::s_pxRecipients;
// data: 0x01BCD8BC
Asura_NetMsg_UpdateData *Asura_NetMsg_System::s_axUpdateData;
// data: 0x01BCD8C0
unsigned int Asura_NetMsg_System::s_uNumClientsForCurMessage;
// data: 0x01BCD8C4
Asura_NetMsg_UpdateData **Asura_NetMsg_System::s_apxClientsForCurMessage;
// data: 0x01BCD8C8
bool Asura_NetMsg_System::s_bCanAddMessages;
// data: 0x01BCD8C9
bool Asura_NetMsg_System::s_bIsUsingLODUpdates;
// data: 0x01BCD8CA
bool Asura_NetMsg_System::s_bLODUpdatesAllowed;
// data: 0x01BCD8CB
bool Asura_NetMsg_System::s_bIsInitialised;
// data: 0x01BCD8CC
unsigned int Asura_NetMsg_System::s_uNumClientsForThisUpdate;
// data: 0x01BCD8D0
unsigned int Asura_NetMsg_System::s_uMaxDistinctClientUpdates;
// data: 0x01BCD8DC
const Asura_Message *Asura_NetMsg_System::s_pxAsuraMessageToAdd;
// data: 0x01BCD8E0
unsigned short Asura_NetMsg_System::s_usEntityClassificationPlayer;
// data: 0x01BCD8E3
unsigned char Asura_NetMsg::s_ucMaxFields;
// data: 0x01BCD904
unsigned int Asura_NetMsg::s_uRegistrationBaseOffset;
// data: 0x01BCD908
bool (__cdecl *Asura_NetMsg_System::s_pfnProjectShouldSendClientMessage)(unsigned int, const Asura_Message *);
// data: 0x01BCD9B8




Asura_Hashed_List<Asura_NetMsg> Asura_NetMsg::s_xNetMsgList(2);
// match: 0x010500B0
// Asura_NetMsg_System::Initialise

void Asura_NetMsg_System::Initialise() {
    ASURA_ASSERT(!IsInitialised(), "system already initialised");

    if (Asura_Network::IsServer() && AreLODUpdatesAllowed())
    {
        s_uMaxDistinctClientUpdates = Asura_Network::GetMaxNumberOfMachines();
        s_bIsUsingLODUpdates = true;
    }
    else
    {
        s_uMaxDistinctClientUpdates = 1;
        s_bIsUsingLODUpdates = false;
    }

    s_axUpdateData = new Asura_NetMsg_UpdateData[s_uMaxDistinctClientUpdates];
    s_pxTemporaryUpdateData = new Asura_NetMsg_UpdateData;
    s_apxClientsForCurMessage = new Asura_NetMsg_UpdateData *[s_uMaxDistinctClientUpdates];
    s_pxRecipients = new Asura_NetMsg_Recipients(s_apxClientsForCurMessage, 0);
    s_uNumClientsForCurMessage = 0;

    s_bCanAddMessages = false;


    g_uInitialHeartbeatTimerValue = 0;
    g_uFullUpdateBatchSize = 0;

    Asura_NetMsg_CompressedPositions::SetCompression(Asura_NetMsg_CompressedPositionSettings_Normal);



    s_bIsInitialised = true;
}
// match: 0x010508C0
// Asura_NetMsg_System::Shutdown

void Asura_NetMsg_System::Shutdown() {

    Asura_NetMsg::UnregisterAll();

    delete[] s_apxClientsForCurMessage;
    s_apxClientsForCurMessage = NULL;

    delete s_pxRecipients;
    s_pxRecipients = NULL;

    delete[] s_axUpdateData;
    s_axUpdateData = NULL;

    delete s_pxTemporaryUpdateData;
    s_pxTemporaryUpdateData = NULL;

    s_uMaxDistinctClientUpdates = 0;

    s_bCanAddMessages = false;


    s_bIsInitialised = false;
}
// match: 0x01050AB0
// Asura_NetMsg_System::SetPositionCompression
bool Asura_NetMsg_System::SetPositionCompression(const Asura_NetMsg_CompressedPositionSettings &xSettings) {
    return Asura_NetMsg_CompressedPositions::SetCompression(xSettings);
}
// match: 0x01050B00
// Asura_NetMsg_System::GetPositionCompression
const Asura_NetMsg_CompressedPositionSettings &Asura_NetMsg_System::GetPositionCompression() {
    return Asura_NetMsg_CompressedPositions::GetCompression();
}
// match: 0x01050B90
// Asura_NetMsg_System::GetCompressedPosMaxX
float Asura_NetMsg_System::GetCompressedPosMaxX() {
    return Asura_NetMsg_CompressedPositions::GetMaxX();
}
// match: 0x01050C20
// Asura_NetMsg_System::GetCompressedPosMaxY
float Asura_NetMsg_System::GetCompressedPosMaxY() {
    return Asura_NetMsg_CompressedPositions::GetMaxY();
}
// match: 0x01050CB0
// Asura_NetMsg_System::GetCompressedPosMaxZ
float Asura_NetMsg_System::GetCompressedPosMaxZ() {
    return Asura_NetMsg_CompressedPositions::GetMaxZ();
}
// match: 0x01050D40
// Asura_NetMsg_System::CanCompressPosition
bool Asura_NetMsg_System::CanCompressPosition(const Asura_Vector_3 &xPosition) {
    return Asura_NetMsg_CompressedPositions::CanCompress(xPosition);
}
// match: 0x01051050
// Asura_NetMsg_System::CompressPosition

void Asura_NetMsg_System::CompressPosition(const Asura_Vector_3 &xPosition, Asura_BitPacker &xPacker) {
    unsigned int uX = 0;
    unsigned int uY = 0;
    unsigned int uZ = 0;




    const bool bOk = Asura_NetMsg_CompressedPositions::FromVector(xPosition, uX, uY, uZ);

    ASURA_ASSERT(bOk, "Position vector out-of-range for compression");

    xPacker.Pack(uX, Asura_NetMsg_CompressedPositions::GetNumBitsX());
    xPacker.Pack(uY, Asura_NetMsg_CompressedPositions::GetNumBitsY());
    xPacker.Pack(uZ, Asura_NetMsg_CompressedPositions::GetNumBitsZ());
}
// match: 0x010517A0
// Asura_NetMsg_System::UncompressPosition

void Asura_NetMsg_System::UncompressPosition(Asura_Vector_3 &xPosition, Asura_BitUnpacker &xUnpacker) {
    const unsigned int uX = xUnpacker.Unpack(Asura_NetMsg_CompressedPositions::GetNumBitsX());
    const unsigned int uY = xUnpacker.Unpack(Asura_NetMsg_CompressedPositions::GetNumBitsY());
    const unsigned int uZ = xUnpacker.Unpack(Asura_NetMsg_CompressedPositions::GetNumBitsZ());

    Asura_NetMsg_CompressedPositions::ToVector(xPosition, uX, uY, uZ);
}
// match: 0x01051A00
// Asura_NetMsg_System::BeginUpdate
void Asura_NetMsg_System::BeginUpdate() {
    if (!s_bCanAddMessages)
    {







        if (IsUsingLODUpdates())
        {


            ASURA_ASSERT(Asura_Network::GetNumberOfPlayers() <= s_uMaxDistinctClientUpdates, "too many players");
            s_uNumClientsForThisUpdate = Asura_Network::GetNumberOfPlayers();
        }
        else
        {
            s_uNumClientsForThisUpdate = 1;
        }

        for (unsigned int u = 0; u < s_uNumClientsForThisUpdate; ++u)
        {
            unsigned int uPlayerGuid = Asura_Network::GetPlayerGuid(u);
            s_axUpdateData[u].Restart(uPlayerGuid);
        }


        s_bCanAddMessages = true;
    }
    else
    {
        for (unsigned int u = 0; u < s_uNumClientsForThisUpdate; ++u)
        {
            s_axUpdateData[u].NewFrame();
        }
    }
}
// match: 0x01051D00
// Asura_NetMsg_System::AddAsuraMessage

bool Asura_NetMsg_System::AddAsuraMessage(const Asura_Message *pxMsg) {
    if (dbg_bDisableAsuraNetMsgSystem) return false;
    if (!s_bCanAddMessages) return false;


    unsigned short usMsgID = pxMsg->GetMsgID();
    unsigned short usEntityClassification = pxMsg->GetEntityClassification();
    const Asura_NetMsg *pxNetMsg = Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification);
    if (!pxNetMsg)
    {

        bool bOK = Asura_Entity_System::RegisterUpdateMessage(usMsgID, usEntityClassification);
        if (!bOK)
        {


            ASURA_ASSERTF(usMsgID != ASURA_MSG_CLIENTUPDATE, "entity class %s is not using Asura_NetMsg_System for its updates", Asura_Network::GetEntityClassificationDesc(usEntityClassification));
            return false;
        }
    }

    ASURA_ASSERT(!pxMsg->IsUsingGuaranteedDelivery(), "net msg system doesn't do guaranteed messages");


    pxNetMsg = Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification);
    ASURA_ASSERT(pxNetMsg, "Asura_Entity_System::RegisterUpdateMessage returned true but didn't create object");
    if (!pxNetMsg)
    {
        return false;
    }





    ASURA_ASSERT(pxNetMsg->GetDataSize() == pxMsg->GetDataSize(), "netmsg data size and asura message data size do not match. No updates will be sent");
    if (pxNetMsg->GetDataSize() != pxMsg->GetDataSize())
    {
        return true;
    }


    Asura_NetMsg_MasterInstance *pxMsgMasterInstance = pxNetMsg->FindMasterInstance(pxMsg->From);
    if (!pxMsgMasterInstance)
    {
        float fHeartbeat = Asura_Entity_System::GetUpdateHeartbeat(usMsgID, usEntityClassification);
        pxMsgMasterInstance = new Asura_NetMsg_MasterInstance(pxMsg->From, pxNetMsg, fHeartbeat, pxMsg->GetData());
    }



    s_pxAsuraMessageToAdd = pxMsg;
    Asura_Mem::Copy(pxMsgMasterInstance->GetData(), pxMsg->GetData(), pxMsg->GetDataSize());
    return pxMsgMasterInstance->SendDataUpdate(pxMsg);
}
// match: 0x01052170
// Asura_NetMsg_System::InitialiseFromClientUpdateData














void Asura_NetMsg_System::InitialiseFromClientUpdateData(const Asura_Message *pxMsg, const void *pxData) {
    if (dbg_bDisableAsuraNetMsgSystem) return;
    if (!IsInitialised()) return;

    ASURA_ASSERT(pxMsg, "Null message pointer");
    if (!pxMsg) return;

    ASURA_ASSERT(pxData, "Null data pointer");
    if (!pxData) return;

    const unsigned short usEntityClassification = pxMsg->GetEntityClassification();
    const unsigned int uFromGuid = pxMsg->From;




    const bool bMaster = Asura_Network::IsServer();


    InitialiseFromData(pxData, ASURA_MSG_CLIENTUPDATE, usEntityClassification, uFromGuid, bMaster);
}
// match: 0x01052300
// Asura_NetMsg_System::InitialiseFromData






















void Asura_NetMsg_System::InitialiseFromData(const void *pxData, const unsigned short usMsgID, const unsigned short usClassification, const unsigned int uFromGuid, const bool bMaster) {
    if (dbg_bDisableAsuraNetMsgSystem) return;
    if (!IsInitialised()) return;

    ASURA_ASSERT(pxData, "Null data pointer");
    if (!pxData) return;


    const Asura_NetMsg *pxNetMsg = Asura_NetMsg::FindNetMsgObject(usMsgID, usClassification);
    if (!pxNetMsg)
    {

        const bool bOK = Asura_Entity_System::RegisterUpdateMessage(usMsgID, usClassification);
        if (!bOK) return;


        pxNetMsg = Asura_NetMsg::FindNetMsgObject(usMsgID, usClassification);
        ASURA_ASSERT(pxNetMsg, "Asura_Entity_System::RegisterUpdateMessage returned true but didn't create object");
        if (!pxNetMsg) return;
    }


    if (bMaster)
    {

        Asura_NetMsg_MasterInstance *pxMsgMasterInstance = pxNetMsg->FindMasterInstance(uFromGuid);
        if (!pxMsgMasterInstance)
        {
            const float fHeartbeat = Asura_Entity_System::GetUpdateHeartbeat(usMsgID, usClassification);
            pxMsgMasterInstance = new Asura_NetMsg_MasterInstance(uFromGuid, pxNetMsg, fHeartbeat, pxData);



            if (pxMsgMasterInstance)
            {
                pxMsgMasterInstance->AdvanceTimerByOneHeartbeat();
            }
        }
    }
    else
    {

        Asura_NetMsg_SlaveInstance *pxMsgSlaveInstance = pxNetMsg->FindSlaveInstance(uFromGuid);
        if (!pxMsgSlaveInstance)
        {
            pxMsgSlaveInstance = new Asura_NetMsg_SlaveInstance(uFromGuid, pxNetMsg);
            Asura_Mem::Copy(pxMsgSlaveInstance->GetData(), pxData, pxNetMsg->GetDataSize());
        }
    }
}
// match: 0x010526D0
// Asura_NetMsg_System::SendUpdate

void Asura_NetMsg_System::SendUpdate() {

    s_bCanAddMessages = false;

    if (IsUsingLODUpdates())
    {
        for (unsigned int u = 0; u < s_uNumClientsForThisUpdate; ++u)
        {
            int iMachineForPlayer = Asura_Network::GetMachineForPlayer(s_axUpdateData[u].GetGuid(), false);
            if (iMachineForPlayer == 0 || iMachineForPlayer == -1)
            {

                continue;
            }
            s_axUpdateData[u].Send(11, s_axUpdateData[u].GetGuid());
        }
    }
    else
    {
        s_axUpdateData[0].Send(9, 999);
    }
}
// match: 0x01052A10
// Asura_NetMsg_System::Reset

void Asura_NetMsg_System::Reset() {

    Asura_NetMsg::UnregisterAll();



    s_bCanAddMessages = false;
}
// match: 0x01052A60
// Asura_NetMsg_System::SkipMessageData

void Asura_NetMsg_System::SkipMessageData(const Asura_NetMsg &xNetMsg, Asura_BitUnpacker &xBitUnpacker) {

    bool bSkippedLastUpdate;
    unsigned char *pucTempBuffer = new unsigned char[xNetMsg.GetDataSize()];
    xNetMsg.UnpackToInstance(pucTempBuffer, bSkippedLastUpdate, xBitUnpacker);
    delete[] pucTempBuffer;
}

// match: 0x01052B60
// Asura_NetMsg_System::ProcessSlaveUpdatePackage
void Asura_NetMsg_System::ProcessSlaveUpdatePackage(const unsigned char *const pucData, unsigned short usNumBytes, float fSentTime)
{
    unsigned int uNumBitsRemaining;
    float fSentTimeForCurrentPacket;
    unsigned int uNumMessages;
    static unsigned char ucIgnore;
    bool bGuidNotInRange1000to1031;
    unsigned short usMsgID;
    bool bHasEntityClassification;
    bool bIsFirstUpdate;
    unsigned short usEntityClassification;
    unsigned int uGuid;
    const Asura_NetMsg *pxNetMsg;
    Asura_NetMsg_SlaveInstance *pxSlaveInstance;
    bool bHasMsgID;
    unsigned int uTimeOffset;
    float fTimeOffset;
    bool bOK;
    unsigned int uFieldIndex;
    unsigned int uRemainingBits;
    ASURA_ASSERT(pucData && usNumBytes, "no data / zero data size");
    if (pucData != NULL) {
        if (!usNumBytes) {
            return;
        }
        fSentTimeForCurrentPacket = fSentTime;
        ASURA_ASSERT(usNumBytes <= uASURA_NETMSG_UPDATE_PACKAGE_MAX_SIZE, "too much data received");
        Asura_BitUnpacker xUnpacker(pucData, usNumBytes);
        uNumMessages = xUnpacker.Unpack(8u);
        uNumMessages = uNumMessages - 1;
        while (uNumMessages != 0u) {
            bHasMsgID = xUnpacker.UnpackBool();
            if (bHasMsgID) {
                usMsgID = static_cast<unsigned short>(Asura_MessagePacking::UnpackMsgID(&xUnpacker));
                if (!usMsgID) {
                    uTimeOffset = xUnpacker.Unpack(10u);
                    fTimeOffset = uTimeOffset / 1000.0f;
                    fSentTime = fSentTimeForCurrentPacket + fTimeOffset;
                    continue;
                }
            } else {
                usMsgID = 152;
            }
            bHasEntityClassification = xUnpacker.UnpackBool();
            if (bHasEntityClassification) {
                usEntityClassification = static_cast<unsigned short>(Asura_MessagePacking::UnpackEntityClassification(&xUnpacker));
            } else {

                ASURA_ASSERT(s_usEntityClassificationPlayer != AsuraEntityClass_NotSet, "player entity classification not set. You need to call Asura_NetMsg_System::SetPlayerEntityClassForProject()");
                usEntityClassification = Asura_NetMsg_System::s_usEntityClassificationPlayer;
            }


            bGuidNotInRange1000to1031 = xUnpacker.UnpackBool();
            if (bGuidNotInRange1000to1031) {

                uGuid = Asura_MessagePacking::UnpackGuid(&xUnpacker);

            } else {

                uGuid = xUnpacker.Unpack(5u);
                uGuid = uGuid + 1000;
            }


            pxNetMsg = Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification);
            if (pxNetMsg == NULL) {





                bOK = Asura_Entity_System::RegisterUpdateMessage(usMsgID, usEntityClassification);
                ASURA_ASSERT(bOK, "failed to register message on client");
            }



            pxNetMsg = Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification);
            ASURA_ASSERT(pxNetMsg, "Asura_Entity_System::RegisterUpdateMessage returned true but didn't create object");
            if (pxNetMsg == NULL) {
                return;
            }
            pxSlaveInstance = pxNetMsg->FindSlaveInstance(uGuid);

            if (pxSlaveInstance != NULL) {

                bIsFirstUpdate = false;

            } else {

                bIsFirstUpdate = true;



                uFieldIndex = xUnpacker.Peek(6u);
                if (uFieldIndex != 63u) {


                    Asura_NetMsg_System::SkipMessageData(*pxNetMsg, xUnpacker);
                    continue;
                }


                pxSlaveInstance = new Asura_NetMsg_SlaveInstance(uGuid, pxNetMsg);
            }


            pxSlaveInstance->ProcessReceivedData(fSentTime, xUnpacker, bIsFirstUpdate);
        }


        uNumBitsRemaining = xUnpacker.GetNumBitsRemaining();
        ASURA_ASSERT(uNumBitsRemaining < uASURA_NETMSG_BITS_PER_BYTE, "ProcessPacketOnClient read unexpected amount of data");
        if (uNumBitsRemaining < 8u) {

            uRemainingBits = xUnpacker.Unpack(uNumBitsRemaining);
            AsuraAssert_CheckForInitialise();
            if (ucIgnore != g_ucAssertIgnoreCounter && uRemainingBits != 0u) {
                if (Asura_AssertFired("c:\\sourcecode\\asura_root\\asura\\independent\\network\\asura_netmsg.cpp", 1107 + 116, "uRemainingBits == 0", "ProcessPacketOnClient read unexpected amount of data", &ucIgnore)) {
                }
            }
        }
    }
}

// match: 0x01053230
// Asura_NetMsg_System::PackMessageData
bool Asura_NetMsg_System::PackMessageData(const Asura_Message &xMsg, unsigned int &uDataSize, const void *&pData)
{

    const Asura_NetMsg *pxNetMsg;
    static unsigned char ucIgnore;
    bool bSetupOK;
    if (!xMsg.GetDataSize()) {
        return true;
    }
    pxNetMsg = Asura_NetMsg::FindNetMsgObject(xMsg.GetMsgID(), xMsg.GetEntityClassification());
    if (pxNetMsg == NULL) {
        pxNetMsg = Asura_Network::RegisterNetMsg(xMsg.GetMsgID(), xMsg.GetEntityClassification());
    }
    if (pxNetMsg == NULL) {
        return false;
    }

    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter) {
        if (pxNetMsg->GetDataSize() != xMsg.GetDataSize()) {
            bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\network\\asura_netmsg.cpp", 1231 + 20, "pxNetMsg->GetDataSize() == xMsg.GetDataSize()", &ucIgnore);
            if (bSetupOK) {
                if (Asura_AssertfFired("netmsg data size doesn't match asura message's - is msgID %s used for different payloads?", Asura_Network::GetMsgIDDesc(xMsg.GetMsgID()))) {
                    // unrec +0x010C: int3
                }
            }
        }
    }
    Asura_NetMsg_System::s_pxTemporaryUpdateData->ResetBitPacker();
    *Asura_NetMsg_System::s_apxClientsForCurMessage = Asura_NetMsg_System::s_pxTemporaryUpdateData;
    Asura_NetMsg_System::s_uNumClientsForCurMessage = 1u;
    Asura_NetMsg_System::s_pxRecipients->ChangeArraySize(1u);
    pxNetMsg->PackWholeMessage(xMsg.GetData(), *Asura_NetMsg_System::s_pxRecipients);
    Asura_NetMsg_System::s_pxTemporaryUpdateData->GetUnpackData(uDataSize, pData);
    return true;
}

// match: 0x01053520
// Asura_NetMsg_System::UnpackMessageData
bool Asura_NetMsg_System::UnpackMessageData(Asura_Message &xMsg, unsigned int uDataSize, const void *pData)
{
    bool bDataSizeMatches;
    const Asura_NetMsg *pxNetMsg;
    pxNetMsg = Asura_NetMsg::FindNetMsgObject(xMsg.GetMsgID(), xMsg.GetEntityClassification());
    if (pxNetMsg == NULL) {
        ASURA_ASSERT(false, "failed to find NetMsg to unpack received data");
        return false;
    }
    bDataSizeMatches = xMsg.GetDataSize() == pxNetMsg->GetDataSize();
    ASURA_ASSERT(bDataSizeMatches, "mismatched data size in Asura message and NetMsg");
    if (!bDataSizeMatches) {
        return false;
    }
    Asura_BitUnpacker xUnpacker(pData, uDataSize);
    pxNetMsg->UnpackWholeMessage(xMsg.GetData(), xUnpacker);
    return true;
}
// match: 0x01053700
// Asura_NetMsg_System::GetMessageSummaries
unsigned int Asura_NetMsg_System::GetMessageSummaries(const unsigned char *const pucData, unsigned short usNumBytes, unsigned int uArraySize, unsigned char *aucHeaderSize, unsigned short *ausMsgIDOut, unsigned short *ausEntityClassOut, unsigned int *auGuidOut, unsigned short *ausDataSizeOut, bool *abIsFullUpdate, bool *abIsTimeOffset)
{
    ASURA_ASSERT(pucData && usNumBytes, "no data / zero data size");
    if (!pucData || !usNumBytes) return 0;

    Asura_BitUnpacker xUnpacker(pucData, usNumBytes);


    const unsigned int uNumMessages = xUnpacker.Unpack(8);

    unsigned int uNumMessagesRemaining = uNumMessages;
    unsigned int uNumOutput = 0;

    while (uNumMessagesRemaining--)
    {

        const unsigned int uBitsRemainingBeforeHeader = xUnpacker.GetNumBitsRemaining();
        unsigned int uBitsRemainingBeforeData = 0;

        unsigned short usMsgID;

        unsigned short usEntityClassification = 0;
        unsigned int uGuid = 0;
        bool bIsFullUpdate = false;

        bool bIsTimeOffset = false;


        const bool bHasMsgID = xUnpacker.UnpackBool();
        if (bHasMsgID)
        {
            usMsgID = static_cast<unsigned short>(Asura_MessagePacking::UnpackMsgID(&xUnpacker));

            if (usMsgID == 0)
            {
                const unsigned int uTimeOffset = xUnpacker.Unpack(10);
                bIsTimeOffset = true;
                usEntityClassification = 0;
                uGuid = uTimeOffset;
                bIsFullUpdate = false;
                uBitsRemainingBeforeData = xUnpacker.GetNumBitsRemaining();
            }

        }
        else
        {
            usMsgID = ASURA_MSG_CLIENTUPDATE;
        }

        if (!bIsTimeOffset)
        {

            const bool bHasEntityClassification = xUnpacker.UnpackBool();
            if (bHasEntityClassification)
            {
                usEntityClassification = static_cast<unsigned short>(Asura_MessagePacking::UnpackEntityClassification(&xUnpacker));
            }
            else
            {
                ASURA_ASSERT(s_usEntityClassificationPlayer != AsuraEntityClass_NotSet, "player entity classification not set. You need to call Asura_NetMsg_System::SetPlayerEntityClassForProject()");
                usEntityClassification = s_usEntityClassificationPlayer;
            }


            const bool bGuidNotInRange1000to1031 = xUnpacker.UnpackBool();
            if (bGuidNotInRange1000to1031)
            {
                uGuid = Asura_MessagePacking::UnpackGuid(&xUnpacker);
            }
            else
            {
                uGuid = xUnpacker.Unpack(5);
                uGuid += 1000;
            }

            const unsigned int uFieldIndex = xUnpacker.Peek(6);
            bIsFullUpdate = uFieldIndex == 63;

            uBitsRemainingBeforeData = xUnpacker.GetNumBitsRemaining();


            const Asura_NetMsg *pxNetMsg = Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification);
            ASURA_ASSERT(pxNetMsg, "failed to find netmsg object when logging - it must exist if it was created.");
            if (pxNetMsg)
            {
                SkipMessageData(*pxNetMsg, xUnpacker);
            }
        }

        ASURA_ASSERT(uNumOutput < uArraySize, "array too small to receive summary data for all messages");
        if (uNumOutput < uArraySize)
        {
            aucHeaderSize[uNumOutput] = static_cast<unsigned char>(uBitsRemainingBeforeHeader - uBitsRemainingBeforeData);
            ausMsgIDOut[uNumOutput] = usMsgID;
            ausEntityClassOut[uNumOutput] = usEntityClassification;
            auGuidOut[uNumOutput] = uGuid;
            ausDataSizeOut[uNumOutput] = static_cast<unsigned short>(uBitsRemainingBeforeData - xUnpacker.GetNumBitsRemaining());
            abIsFullUpdate[uNumOutput] = bIsFullUpdate;
            abIsTimeOffset[uNumOutput] = bIsTimeOffset;
            ++uNumOutput;
        }
    }

    return uNumMessages;
}
// match: 0x01053C00
// Asura_NetMsg_System::BeginMessage
bool Asura_NetMsg_System::BeginMessage(unsigned short usMsgID, unsigned short usEntityClassification, unsigned int uGuid, unsigned int uMaxDataSize, unsigned char ucMaxFields)
{

    const unsigned short usMaxSize = static_cast<unsigned short>(uMaxDataSize + ucMaxFields + 9);



    for (unsigned int u = 0; u < Asura_NetMsg_System::s_uNumClientsForCurMessage; ++u) {
        if (!Asura_NetMsg_System::s_apxClientsForCurMessage[u]->RoomForBytes(usMaxSize)) {

            return false;
        }
    }

    return true;
}
// match: 0x01053D70
// Asura_NetMsg_System::AddMessageHeader
void Asura_NetMsg_System::AddMessageHeader()
{
    unsigned int u;
    u = 0u;
    for (; u < Asura_NetMsg_System::s_uNumClientsForCurMessage; u = u + 1) {
        Asura_NetMsg_System::s_apxClientsForCurMessage[u]->AddMessageHeader();
    }

    Asura_NetMsg_System::s_pxAsuraMessageToAdd = NULL;
}
// match: 0x01054360
// Asura_NetMsg_System::AddMessageDataFieldID
void Asura_NetMsg_System::AddMessageDataFieldID(unsigned int uFieldIndex)
{
    if (Asura_NetMsg_System::NeedToAddMessageHeader()) {

        Asura_NetMsg_System::AddMessageHeader();
        ASURA_ASSERT(!NeedToAddMessageHeader(), "adding message header didn't clear flag");
    }


    ASURA_ASSERT(uFieldIndex < (1 << uBITS_FOR_FIELD_INDEX), "field index too big for range");

    Asura_NetMsg_System::AddBits(uFieldIndex, 6u);

}
// match: 0x010544D0
// Asura_NetMsg_System::AddBits
void Asura_NetMsg_System::AddBits(unsigned int uValue, unsigned int uNumBits)
{
    unsigned int u;
    u = 0u;
    for (; u < Asura_NetMsg_System::s_uNumClientsForCurMessage; u = u + 1) {
        Asura_NetMsg_System::s_apxClientsForCurMessage[u]->AddBits(uValue, uNumBits);
    }
}

// match: 0x01054630
// Asura_NetMsg_System::EndMessage
bool Asura_NetMsg_System::EndMessage(bool bAddEndOfDataField, bool bSkippedLastUpdate)
{
    if (Asura_NetMsg_System::NeedToAddMessageHeader()) {
        return false;

    }

    if (bAddEndOfDataField) {

        Asura_NetMsg_System::AddBits(62u, 6u);
    }


    Asura_NetMsg_System::AddBits(bSkippedLastUpdate, 1u);
    return true;

}
// match: 0x010546C0
// Asura_NetMsg_System::EntityDestroyed
void Asura_NetMsg_System::EntityDestroyed(unsigned int uGuid)
{
    Asura_NetMsg *pxNetMsg;
    Asura_NetMsg_MasterInstance *pxMasterInstance;
    Asura_NetMsg_SlaveInstance *pxSlaveInstance;
    Asura_Hashed_List_It<Asura_NetMsg> xIterator(&Asura_NetMsg::s_xNetMsgList, true);
    while (!xIterator.Done()) {
        pxNetMsg = xIterator.GetCurrent();
        xIterator.Next();
        pxMasterInstance = pxNetMsg->FindMasterInstance(uGuid);
        pxSlaveInstance = pxNetMsg->FindSlaveInstance(uGuid);
        if (pxMasterInstance != NULL) {
            if (pxMasterInstance != NULL) {
            } else {
            }
        }
        if (pxSlaveInstance != NULL) {
            if (pxSlaveInstance != NULL) {
            } else {
            }
        }
    }
}

// match: 0x01054940
// Asura_NetMsg_System::IsInitialised
bool Asura_NetMsg_System::IsInitialised()
{
    return Asura_NetMsg_System::s_bIsInitialised;
}

// match: 0x01054980
// Asura_NetMsg_System::AllowLODUpdates
void Asura_NetMsg_System::AllowLODUpdates(bool bEnable)
{
    ASURA_ASSERT(!IsInitialised(), "can't change whether LOD updates are allowed once initialised");
    if (!Asura_NetMsg_System::IsInitialised()) {
        Asura_NetMsg_System::s_bLODUpdatesAllowed = bEnable;
    }
}

// match: 0x01054A40
// Asura_NetMsg_System::AreLODUpdatesAllowed
bool Asura_NetMsg_System::AreLODUpdatesAllowed()
{
    return Asura_NetMsg_System::s_bLODUpdatesAllowed;
}

// match: 0x01054A80
// Asura_NetMsg_System::SetUseLODUpdates
void Asura_NetMsg_System::SetUseLODUpdates(bool bEnable)
{
    bool bInUpdate;
    ASURA_ASSERT(s_bLODUpdatesAllowed, "LOD updates are not allowed");
    if (!Asura_NetMsg_System::s_bLODUpdatesAllowed) {
        return;
    }
    if (Asura_NetMsg_System::s_bIsUsingLODUpdates != bEnable) {
        bInUpdate = Asura_NetMsg_System::s_bCanAddMessages;
        if (bInUpdate) {
            Asura_NetMsg_System::SendUpdate();
        }
        Asura_NetMsg_System::s_bIsUsingLODUpdates = bEnable;
        if (bInUpdate) {
            Asura_NetMsg_System::BeginUpdate();
        }
    }
}

// match: 0x01054B80
// Asura_NetMsg_System::IsUsingLODUpdates
bool Asura_NetMsg_System::IsUsingLODUpdates()
{
    return Asura_NetMsg_System::s_bIsUsingLODUpdates;
}

// match: 0x01054BC0
// Asura_NetMsg_System::SendFullUpdate
void Asura_NetMsg_System::SendFullUpdate(unsigned short usMsgID, unsigned short usEntityClassification, unsigned int uGuid)
{
    const Asura_NetMsg *pxNetMsg;
    Asura_NetMsg_MasterInstance *pxMasterInstance;
    ASURA_ASSERT(Asura_Network::IsServer(), "Should only call on server!");
    if (!Asura_Network::IsServer()) {
        return;
    }
    pxNetMsg = Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification);
    if (pxNetMsg != NULL) {
        pxMasterInstance = pxNetMsg->FindMasterInstance(uGuid);
        if (pxMasterInstance != NULL) {
            pxMasterInstance->SendFullUpdate();
        }
    }
}
// match: 0x01054D20
// Asura_NetMsg_System::GetNetMsgLodThreshold
float Asura_NetMsg_System::GetNetMsgLodThreshold(unsigned int uThreshold)
{
    static unsigned char ucIgnore;
    ASURA_ASSERT(uThreshold < uASURA_NETMSG_NUM_LOD_THRESHOLDS, "Invalid threshold");
    if (uThreshold >= 4u) {
        return 0.0f;
    }
    return Asura_NetMsg_System::s_afNetMsgLodThresholds[uThreshold];
}

// match: 0x01054DE0
// Asura_NetMsg_System::SetNetMsgLodThresholdFromDistance
void Asura_NetMsg_System::SetNetMsgLodThresholdFromDistance(unsigned int uThreshold, float fDistance)
{
    static unsigned char ucIgnore;
    ASURA_ASSERT(uThreshold < uASURA_NETMSG_NUM_LOD_THRESHOLDS, "Invalid threshold");
    if (uThreshold >= 4u) {
        return;
    }
    Asura_NetMsg_System::s_afNetMsgLodThresholds[uThreshold] = fDistance * fDistance;
}

// match: 0x01054EA0
// Asura_NetMsg::Asura_NetMsg
Asura_NetMsg::Asura_NetMsg(unsigned short usMsgID, unsigned short usEntityClassification, unsigned char ucNumFields, unsigned short usDataSize)
    : m_usMsgID(usMsgID), m_usEntityClassification(usEntityClassification), m_usDataSize(usDataSize), m_ucNumFields(0)
{
    ASURA_ASSERT(s_ucMaxFields == 0 && s_uRegistrationBaseOffset == 0, "registration already in progress");
    ASURA_ASSERT(ucNumFields <= uMAX_FIELDID, "too many fields");
    m_axFields = new Asura_NetMsg_Field[ucNumFields];
    m_pxMasterInstanceList = new Asura_Hashed_List<Asura_NetMsg_MasterInstance>(4u, false);
    m_pxSlaveInstanceList = new Asura_Hashed_List<Asura_NetMsg_SlaveInstance>(4u, false);
    Asura_NetMsg::s_ucMaxFields = ucNumFields;
    Asura_NetMsg::s_xNetMsgList.AddToList(this, true);
}

// match: 0x01055130
// Asura_NetMsg::~Asura_NetMsg
Asura_NetMsg::~Asura_NetMsg()
{
    Asura_NetMsg_MasterInstance *pxMasterInstance;
    Asura_NetMsg_SlaveInstance *pxSlaveInstance;


    Asura_Hashed_List_It<Asura_NetMsg_MasterInstance> xMasterListIterator(m_pxMasterInstanceList, true);
    while (!xMasterListIterator.Done()) {

        pxMasterInstance = xMasterListIterator.GetCurrent();
        xMasterListIterator.Next();
        if (pxMasterInstance != NULL) {
        } else {
        }
    }
    Asura_Hashed_List_It<Asura_NetMsg_SlaveInstance> xSlaveListIterator(m_pxSlaveInstanceList, true);
    while (!xSlaveListIterator.Done()) {
        pxSlaveInstance = xSlaveListIterator.GetCurrent();
        xSlaveListIterator.Next();
        if (pxSlaveInstance != NULL) {
        } else {
        }
    }
    delete[] m_axFields;
    if (m_pxMasterInstanceList != NULL) {
    } else {
    }
    if (m_pxSlaveInstanceList != NULL) {
    } else {
    }
    Asura_NetMsg::s_xNetMsgList.RemoveFromList(this);
}


// match: 0x010554D0
// Asura_NetMsg::RegisterField
void Asura_NetMsg::RegisterField(const char *szDbgName, Asura_NetMsg_FieldType eFieldType, unsigned int uByteOffset, unsigned int uFieldSize, unsigned char ucArraySize, Asura_NetMsg_ThresholdType eThresholdType, float fThresholdValue)
{

    static unsigned char ucIgnore;
    bool bSetupOK;
    unsigned int u;

    ASURA_ASSERT(m_ucNumFields < s_ucMaxFields, "too many fields registered");
    ASURA_ASSERT(eFieldType < NUM_ASURA_NETMSG_FIELD_TYPES, "invalid field type");
    ASURA_ASSERT(ucArraySize != 0, "invalid array size");
    ASURA_ASSERT(eThresholdType < NUM_ASURA_NETMSG_THRESHOLD_TYPES, "invalid threshold type");
    ASURA_ASSERT((uFieldSize & 7) == 0, "field size must be whole number of bytes");
    ASURA_ASSERT(uFieldSize <= UCHAR_MAX, "field size in bits must fit in u_char");
    if (eFieldType <= Asura_FieldType_CompressedQuatOrIdentity) {
        // unrec +0x020E: movzx edx, byte ptr [ecx + 0x1055f1c]
        // unrec +0x0215: jmp dword ptr [edx*4 + 0x1055ef8]
        ASURA_ASSERT(uFieldSize == uASURA_NETMSG_BITS_PER_BYTE * sizeof(char), "invalid size for field type");
        ASURA_ASSERT(eThresholdType == Asura_Threshold_NeverSent || eThresholdType == Asura_Threshold_AnyChange || eThresholdType == Asura_Threshold_ConstantValue, "not supported");
        // unrec +0x02BC: jmp 0x1055cad




        ASURA_ASSERT(uFieldSize == uASURA_NETMSG_BITS_PER_BYTE * sizeof(short), "invalid size for field type");
        ASURA_ASSERT(eThresholdType == Asura_Threshold_NeverSent || eThresholdType == Asura_Threshold_AnyChange || eThresholdType == Asura_Threshold_ConstantValue || eThresholdType == Asura_Threshold_NotEqual, "not supported");
        // unrec +0x0367: jmp 0x1055cad







        ASURA_ASSERT(uFieldSize == uASURA_NETMSG_BITS_PER_BYTE * sizeof(int), "invalid size for field type");
        ASURA_ASSERT(eThresholdType == Asura_Threshold_NeverSent || eThresholdType == Asura_Threshold_AnyChange || eThresholdType == Asura_Threshold_ConstantValue, "not supported");
        // unrec +0x040C: jmp 0x1055cad




        ASURA_ASSERT(uFieldSize == uASURA_NETMSG_BITS_PER_BYTE * sizeof(float), "invalid size for field type");
        // unrec +0x045B: jmp 0x1055cad




        ASURA_ASSERT(uFieldSize == uASURA_NETMSG_BITS_PER_BYTE * sizeof(Asura_Vector_2), "invalid size for field type");
        ASURA_ASSERT(eThresholdType == Asura_Threshold_NeverSent || eThresholdType == Asura_Threshold_AnyChange || eThresholdType == Asura_Threshold_ConstantValue || eThresholdType == Asura_Threshold_Magnitude, "not supported");


        fThresholdValue = fThresholdValue * fThresholdValue;
        // unrec +0x0515: jmp 0x1055cad






        ASURA_ASSERT(uFieldSize == uASURA_NETMSG_BITS_PER_BYTE * sizeof(Asura_Vector_3), "invalid size for field type");
        ASURA_ASSERT(eThresholdType == Asura_Threshold_NeverSent || eThresholdType == Asura_Threshold_AnyChange || eThresholdType == Asura_Threshold_ConstantValue || eThresholdType == Asura_Threshold_Magnitude, "not supported");


        fThresholdValue = fThresholdValue * fThresholdValue;
        // unrec +0x05CF: jmp 0x1055cad



        ASURA_ASSERT(uFieldSize == uASURA_NETMSG_BITS_PER_BYTE * sizeof(Asura_Euler_3), "invalid size for field type");
        ASURA_ASSERT(eThresholdType == Asura_Threshold_NeverSent || eThresholdType == Asura_Threshold_AnyChange || eThresholdType == Asura_Threshold_ConstantValue || eThresholdType == Asura_Threshold_Magnitude, "not supported");
        // unrec +0x067A: jmp 0x1055cad







        ASURA_ASSERT(uFieldSize == uASURA_NETMSG_BITS_PER_BYTE * sizeof(Asura_Quat), "invalid size for field type");


        ASURA_ASSERT(eThresholdType != Asura_Threshold_Magnitude || (fThresholdValue > 0.0f && fThresholdValue < 1.0f), "invalid threshold for quat");
        ASURA_ASSERT(eThresholdType == Asura_Threshold_NeverSent || eThresholdType == Asura_Threshold_AnyChange || eThresholdType == Asura_Threshold_ConstantValue || eThresholdType == Asura_Threshold_Magnitude, "not supported");
    } else {




        ASURA_ASSERT(false, "invalid case");
    }




    uByteOffset = uByteOffset + Asura_NetMsg::s_uRegistrationBaseOffset;



    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter) {
        if (m_ucNumFields) {
            // unrec +0x0822: movzx eax, word ptr [edx + eax + 6]
            // unrec +0x0827: cmp eax, dword ptr [ebp + 0x10]
            // unrec +0x082A: sbb ecx, ecx
            // unrec +0x082C: neg ecx
            // unrec +0x082E: mov dword ptr [ebp - 0xf4], ecx
        } else {
        }
        if (!(uByteOffset == 0u)) {
            bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\network\\asura_netmsg.cpp", 1649 + 96, "m_ucNumFields ? (m_axFields[m_ucNumFields-1].m_usByteOffset < uByteOffset) : (!uByteOffset)", &ucIgnore);
            if (bSetupOK) {
                if (szDbgName != NULL) {
                } else {
                }
                if (Asura_AssertfFired("field %s registered out-of-order", "N/A")) {
                    // unrec +0x08AF: int3
                }
            }
        }
    }
    u = 0u;
    for (; u < ucArraySize; u = u + 1) {
        Asura_NetMsg_Field &xField = m_axFields[m_ucNumFields];
        m_ucNumFields = static_cast<unsigned char>(m_ucNumFields + 1);
        xField.m_szDbgName = szDbgName;
        xField.m_ucFieldType = static_cast<unsigned char>(eFieldType);
        xField.m_ucBitOffset = 0;
        ASURA_ASSERT(uByteOffset < uMAX_BYTE_OFFSET, "out of range");
        xField.m_usByteOffset = static_cast<unsigned short>(uByteOffset);
        ASURA_ASSERT(uFieldSize < UCHAR_MAX, "out of range");
        xField.m_ucFieldDataSourceSizeInBits = static_cast<unsigned char>(uFieldSize);
        xField.m_ucFieldDataSendSizeInBits = static_cast<unsigned char>(uFieldSize);
        xField.m_ucThresholdType = static_cast<unsigned char>(eThresholdType);
        xField.m_ucFieldSizeInBytes = static_cast<unsigned char>(uFieldSize);
        xField.m_fThresholdValue = fThresholdValue;
        xField.m_fMinValue = 0.0f;
        xField.m_fMaxValue = 0.0f;
        uByteOffset = (uFieldSize >> 3) + uByteOffset;
    }
}

// match: 0x010561D0
// Asura_NetMsg::RegisterIntFieldBits
void Asura_NetMsg::RegisterIntFieldBits(const char *szDbgName, Asura_NetMsg_FieldType eFieldType, unsigned int uByteOffset, unsigned int uFieldSize, unsigned int uBits, unsigned char ucArraySize, Asura_NetMsg_ThresholdType eThresholdType)
{

    static unsigned char ucIgnore;
    bool bSetupOK;
    unsigned int u;

    ASURA_ASSERT(m_ucNumFields < s_ucMaxFields, "too many fields registered");
    ASURA_ASSERT(eFieldType < NUM_ASURA_NETMSG_FIELD_TYPES, "invalid field type");
    ASURA_ASSERT(ucArraySize != 0, "invalid array size");
    ASURA_ASSERT(eThresholdType < NUM_ASURA_NETMSG_THRESHOLD_TYPES, "invalid threshold type");
    ASURA_ASSERT(uBits < 32, "invalid number of bits");
    ASURA_ASSERT(uFieldSize == 8 || uFieldSize == 32, "untested case");
    ASURA_ASSERT(eFieldType == Asura_FieldType_uint_bits, "invaild field type");
    uByteOffset = uByteOffset + Asura_NetMsg::s_uRegistrationBaseOffset;
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter) {
        if (m_ucNumFields) {
            // unrec +0x0282: movzx eax, word ptr [edx + eax + 6]
            // unrec +0x0287: cmp eax, dword ptr [ebp + 0x10]
            // unrec +0x028A: sbb ecx, ecx
            // unrec +0x028C: neg ecx
            // unrec +0x028E: mov dword ptr [ebp - 0xf4], ecx
        } else {
        }
        if (!(uByteOffset == 0u)) {
            bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\network\\asura_netmsg.cpp", 1779 + 15, "m_ucNumFields ? (m_axFields[m_ucNumFields-1].m_usByteOffset < uByteOffset) : (!uByteOffset)", &ucIgnore);
            if (bSetupOK) {
                if (szDbgName != NULL) {
                } else {
                }
                if (Asura_AssertfFired("field %s registered out-of-order", "N/A")) {
                    // unrec +0x030F: int3
                }
            }
        }
    }
    u = 0u;
    for (; u < ucArraySize; u = u + 1) {
        Asura_NetMsg_Field &xField = m_axFields[m_ucNumFields];
        m_ucNumFields = static_cast<unsigned char>(m_ucNumFields + 1);
        xField.m_szDbgName = szDbgName;
        xField.m_ucFieldType = static_cast<unsigned char>(eFieldType);
        xField.m_ucBitOffset = 0;
        ASURA_ASSERT(uByteOffset < uMAX_BYTE_OFFSET, "out of range");
        xField.m_usByteOffset = static_cast<unsigned short>(uByteOffset);
        ASURA_ASSERT(uFieldSize < UCHAR_MAX, "out of range");
        xField.m_ucFieldDataSourceSizeInBits = static_cast<unsigned char>(uFieldSize);
        xField.m_ucFieldDataSendSizeInBits = static_cast<unsigned char>(uBits);
        xField.m_ucThresholdType = static_cast<unsigned char>(eThresholdType);
        xField.m_ucFieldSizeInBytes = static_cast<unsigned char>(uFieldSize);
        xField.m_fThresholdValue = 0.0f;
        xField.m_fMinValue = 0.0f;
        xField.m_fMaxValue = 0.0f;
        uByteOffset = (uFieldSize >> 3) + uByteOffset;
    }
}

// match: 0x01056780
// Asura_NetMsg::RegisterBitfieldFieldBits
void Asura_NetMsg::RegisterBitfieldFieldBits(const char *szDbgName, Asura_NetMsg_FieldType eFieldType, unsigned int uByteOffset, unsigned int uFieldSize, unsigned int uBits, unsigned char ucFirstBit, Asura_NetMsg_ThresholdType eThresholdType, const char *pcBFDesc)
{


    static unsigned char ucIgnore;
    bool bSetupOK;
    unsigned int uNumBitsSoFar;
    unsigned int u;
    ASURA_ASSERT(m_ucNumFields < s_ucMaxFields, "too many fields registered");
    ASURA_ASSERT(eFieldType < NUM_ASURA_NETMSG_FIELD_TYPES, "invalid field type");
    ASURA_ASSERT((uBits + ucFirstBit) <= uFieldSize, "too many bits for bitfield");
    ASURA_ASSERT(eThresholdType < NUM_ASURA_NETMSG_THRESHOLD_TYPES, "invalid threshold type");
    ASURA_ASSERT(uFieldSize == 32, "only expecting 32-bit bitfields");
    ASURA_ASSERT(eFieldType == Asura_FieldType_uint_Bitfield, "invalid field type");
    eFieldType = Asura_FieldType_uint_Bitfield;
    uByteOffset = uByteOffset + Asura_NetMsg::s_uRegistrationBaseOffset;
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter) {
        if (m_ucNumFields) {
            // unrec +0x023D: movzx eax, word ptr [edx + eax + 6]
            // unrec +0x0242: cmp dword ptr [ebp + 0x10], eax
            // unrec +0x0245: sbb ecx, ecx
            // unrec +0x0247: add ecx, 1
            // unrec +0x024A: mov dword ptr [ebp - 0x10c], ecx
        } else {
        }
        if (!(uByteOffset == 0u)) {
            bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\network\\asura_netmsg.cpp", 1827 + 15, "m_ucNumFields ? (m_axFields[m_ucNumFields-1].m_usByteOffset <= uByteOffset) : (!uByteOffset)", &ucIgnore);
            if (bSetupOK) {
                if (szDbgName != NULL) {
                } else {
                }
                if (Asura_AssertfFired("field %s registered out-of-order", "N/A")) {
                    // unrec +0x02CB: int3
                }
            }
        }
    }
    Asura_NetMsg_Field &xField = m_axFields[m_ucNumFields];
    m_ucNumFields = static_cast<unsigned char>(m_ucNumFields + 1);
    xField.m_szDbgName = szDbgName;
    xField.m_ucFieldType = static_cast<unsigned char>(eFieldType);
    xField.m_ucBitOffset = ucFirstBit;
    ASURA_ASSERT(uByteOffset < uMAX_BYTE_OFFSET, "out of range");
    xField.m_usByteOffset = static_cast<unsigned short>(uByteOffset);
    ASURA_ASSERT(uFieldSize < UCHAR_MAX, "out of range");
    xField.m_ucFieldDataSourceSizeInBits = static_cast<unsigned char>(uFieldSize);
    xField.m_ucFieldDataSendSizeInBits = static_cast<unsigned char>(uBits);
    xField.m_ucThresholdType = static_cast<unsigned char>(eThresholdType);
    xField.m_ucFieldSizeInBytes = static_cast<unsigned char>(uFieldSize);
    xField.m_fThresholdValue = 0.0f;
    xField.m_fMinValue = 0.0f;
    xField.m_fMaxValue = 0.0f;
    if (pcBFDesc != NULL) {
        uNumBitsSoFar = 0u;
        u = 0u;
        for (; u < 32u; u = u + 1) {
            ASURA_ASSERT(pcBFDesc[u] > 0, "invalid number of bits in bitfield desc");
            // unrec +0x048B: mov dl, byte ptr [ecx]
            // unrec +0x048D: mov byte ptr [eax + 0x18], dl
            // unrec +0x0496: movsx ecx, byte ptr [eax]
            // unrec +0x0499: add ecx, dword ptr [ebp - 0x2c]
            // unrec +0x049C: mov dword ptr [ebp - 0x2c], ecx
            if (uNumBitsSoFar >= uBits) {
                ASURA_ASSERT(uNumBitsSoFar == uBits, "too many bits specified in bitfield desc");
                break;
            }
        }
        return;
    }
    u = 0u;
    for (; u < uBits; u = u + 1) {
        // unrec +0x051C: mov byte ptr [eax + 0x18], 1
    }
}

// match: 0x01056E10
// Asura_NetMsg::RegisterUnicodeStringField
void Asura_NetMsg::RegisterUnicodeStringField(const char *szDbgName, Asura_NetMsg_FieldType eFieldType, unsigned int uByteOffset, unsigned char ucArraySize, Asura_NetMsg_ThresholdType eThresholdType)
{


    unsigned int uFieldSize;
    static unsigned char ucIgnore;
    bool bSetupOK;
    ASURA_ASSERT(m_ucNumFields < s_ucMaxFields, "too many fields registered");
    ASURA_ASSERT(eFieldType < NUM_ASURA_NETMSG_FIELD_TYPES, "invalid field type");
    ASURA_ASSERT(eThresholdType == Asura_Threshold_AnyChange, "invalid threshold type");
    ASURA_ASSERT(eFieldType == Asura_FieldType_UnicodeString, "invalid field type");
    uFieldSize = ucArraySize << 1;
    ASURA_ASSERT(uFieldSize < 256, "string too long!");
    uByteOffset = uByteOffset + Asura_NetMsg::s_uRegistrationBaseOffset;
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter) {
        if (m_ucNumFields) {
            // unrec +0x01F2: movzx eax, word ptr [edx + eax + 6]
            // unrec +0x01F7: cmp eax, dword ptr [ebp + 0x10]
            // unrec +0x01FA: sbb ecx, ecx
            // unrec +0x01FC: neg ecx
            // unrec +0x01FE: mov dword ptr [ebp - 0xf4], ecx
        } else {
        }
        if (!(uByteOffset == 0u)) {
            bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\network\\asura_netmsg.cpp", 1893 + 16, "m_ucNumFields ? (m_axFields[m_ucNumFields-1].m_usByteOffset < uByteOffset) : (!uByteOffset)", &ucIgnore);
            if (bSetupOK) {
                if (szDbgName != NULL) {
                } else {
                }
                if (Asura_AssertfFired("field %s registered out-of-order", "N/A")) {
                    // unrec +0x027F: int3
                }
            }
        }
    }
    Asura_NetMsg_Field &xField = m_axFields[m_ucNumFields];
    m_ucNumFields = static_cast<unsigned char>(m_ucNumFields + 1);
    xField.m_szDbgName = szDbgName;
    xField.m_ucFieldType = static_cast<unsigned char>(eFieldType);
    xField.m_ucBitOffset = 0;
    ASURA_ASSERT(uByteOffset < uMAX_BYTE_OFFSET, "out of range");
    xField.m_usByteOffset = static_cast<unsigned short>(uByteOffset);
    xField.m_ucFieldDataSourceSizeInBits = 0;
    xField.m_ucFieldDataSendSizeInBits = 0;
    xField.m_ucThresholdType = static_cast<unsigned char>(eThresholdType);
    ASURA_ASSERT(uFieldSize < UCHAR_MAX, "out of range");
    xField.m_ucFieldSizeInBytes = static_cast<unsigned char>(uFieldSize);
    xField.m_fThresholdValue = 0.0f;
    xField.m_fMinValue = 0.0f;
    xField.m_fMaxValue = 0.0f;
}

// match: 0x010572D0
// Asura_NetMsg::RegisterFloatFieldBits
void Asura_NetMsg::RegisterFloatFieldBits(const char *szDbgName, Asura_NetMsg_FieldType eFieldType, unsigned int uByteOffset, unsigned int uFieldSize, unsigned int uBits, float fMinValue, float fMaxValue, unsigned char ucArraySize, Asura_NetMsg_ThresholdType eThresholdType, float fThresholdValue)
{

    static unsigned char ucIgnore;
    bool bSetupOK;
    unsigned int u;

    ASURA_ASSERT(m_ucNumFields < s_ucMaxFields, "too many fields registered");
    ASURA_ASSERT(eFieldType < NUM_ASURA_NETMSG_FIELD_TYPES, "invalid field type");
    ASURA_ASSERT(ucArraySize != 0, "invalid array size");
    ASURA_ASSERT(eThresholdType < NUM_ASURA_NETMSG_THRESHOLD_TYPES, "invalid threshold type");
    ASURA_ASSERT(uBits < 32, "invalid number of bits");
    ASURA_ASSERT(uFieldSize == sizeof(float) * uASURA_NETMSG_BITS_PER_BYTE, "incorrect field size");
    ASURA_ASSERT(eFieldType == Asura_FieldType_CompressedFloat, "invalid field type");
    ASURA_ASSERT(fThresholdValue >= 0.0f && fThresholdValue < (fMaxValue - fMinValue), "invalid threshold");
    ASURA_ASSERT(fMinValue < fMaxValue, "invalid range");
    uByteOffset = uByteOffset + Asura_NetMsg::s_uRegistrationBaseOffset;
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter) {
        if (m_ucNumFields) {
            // unrec +0x032D: movzx eax, word ptr [edx + eax + 6]
            // unrec +0x0332: cmp eax, dword ptr [ebp + 0x10]
            // unrec +0x0335: sbb ecx, ecx
            // unrec +0x0337: neg ecx
            // unrec +0x0339: mov dword ptr [ebp - 0xf4], ecx
        } else {
        }
        if (!(uByteOffset == 0u)) {
            bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\network\\asura_netmsg.cpp", 1939 + 17, "m_ucNumFields ? (m_axFields[m_ucNumFields-1].m_usByteOffset < uByteOffset) : (!uByteOffset)", &ucIgnore);
            if (bSetupOK) {
                if (szDbgName != NULL) {
                } else {
                }
                if (Asura_AssertfFired("field %s registered out-of-order", "N/A")) {
                    // unrec +0x03BA: int3
                }
            }
        }
    }
    u = 0u;
    for (; u < ucArraySize; u = u + 1) {
        Asura_NetMsg_Field &xField = m_axFields[m_ucNumFields];
        m_ucNumFields = static_cast<unsigned char>(m_ucNumFields + 1);
        xField.m_szDbgName = szDbgName;
        xField.m_ucFieldType = static_cast<unsigned char>(eFieldType);
        xField.m_ucBitOffset = 0;
        ASURA_ASSERT(uByteOffset < uMAX_BYTE_OFFSET, "out of range");
        xField.m_usByteOffset = static_cast<unsigned short>(uByteOffset);
        ASURA_ASSERT(uFieldSize < UCHAR_MAX, "out of range");
        xField.m_ucFieldDataSourceSizeInBits = static_cast<unsigned char>(uFieldSize);
        xField.m_ucFieldDataSendSizeInBits = static_cast<unsigned char>(uBits);
        xField.m_ucThresholdType = static_cast<unsigned char>(eThresholdType);
        xField.m_ucFieldSizeInBytes = static_cast<unsigned char>(uFieldSize);
        xField.m_fThresholdValue = fThresholdValue;
        xField.m_fMinValue = fMinValue;
        xField.m_fMaxValue = fMaxValue;
        uByteOffset = (uFieldSize >> 3) + uByteOffset;
    }
}

// match: 0x01057950
// Asura_NetMsg::EndRegistration
void Asura_NetMsg::EndRegistration()
{

    ASURA_ASSERT(s_ucMaxFields == m_ucNumFields, "didn't register all fields");


    const Asura_NetMsg_Field &xField = m_axFields[m_ucNumFields - 1];
    unsigned int uNextMultipleOf4;
    if (xField.m_ucFieldType == Asura_FieldType_UnicodeString)
    {
        uNextMultipleOf4 = ((xField.m_usByteOffset + xField.m_ucFieldSizeInBytes + 3) / 4) * 4;
    }
    else
    {
        uNextMultipleOf4 = ((xField.m_usByteOffset + (xField.m_ucFieldDataSourceSizeInBits >> 3) + 3u) >> 2) << 2;
    }


    ASURA_ASSERT((uNextMultipleOf4 == m_usDataSize) || ( (uNextMultipleOf4 == 4) && (m_usDataSize < 4) ), "data offsets and struct size do not match. didn't register all data in struct?");
    unsigned int uTotalBytes = 0;
    unsigned int uTotalBits = 0;

    for (unsigned int u = 0; u < m_ucNumFields; ++u) {
        unsigned int uBytes = 0;
        unsigned int uBits = 0;
        m_axFields[u].GetSendDataSize(uBytes, uBits);
        uTotalBytes = uTotalBytes + uBytes;
        uTotalBits = uTotalBits + uBits;
    }
    uTotalBytes += (uTotalBits + 7) >> 3;
    ASURA_ASSERT(uTotalBytes <= USHRT_MAX, "total size too large");
    m_usMaxSendDataSize = static_cast<unsigned short>(uTotalBytes);
    Asura_NetMsg::s_ucMaxFields = 0;
    Asura_NetMsg::s_uRegistrationBaseOffset = 0u;
}

// match: 0x01057C60
// Asura_NetMsg::ChangeFieldThreshold
void Asura_NetMsg::ChangeFieldThreshold(unsigned int uByteOffset, unsigned int uFieldSize, unsigned char ucArraySize, Asura_NetMsg_ThresholdType eThresholdType)
{
    unsigned int uField;
    bool bFound;

    unsigned int u;
    ASURA_ASSERT(eThresholdType < NUM_ASURA_NETMSG_THRESHOLD_TYPES, "invalid threshold type");
    ASURA_ASSERT(ucArraySize != 0, "invalid array size");
    uByteOffset = uByteOffset + Asura_NetMsg::s_uRegistrationBaseOffset;
    uField = 0u;
    bFound = false;
    for (; uField < m_ucNumFields; uField = uField + 1) {
        const Asura_NetMsg_Field &xField = m_axFields[uField];
        if (xField.m_usByteOffset == uByteOffset) {
            bFound = true;
            break;
        }
    }
    ASURA_ASSERT(bFound, "Couldnt find that field to change");
    if (!bFound) {
        return;
    }
    u = 0u;
    for (; u < ucArraySize; u = u + 1) {
        Asura_NetMsg_Field &xField = m_axFields[uField];
        uField = uField + 1;
        xField.m_ucThresholdType = static_cast<unsigned char>(eThresholdType);
    }
}

// match: 0x01057E90
// Asura_NetMsg::GetFieldThresholdType
Asura_NetMsg_ThresholdType Asura_NetMsg::GetFieldThresholdType(unsigned int uByteOffset) const
{
    unsigned int uField;

    uByteOffset = uByteOffset + Asura_NetMsg::s_uRegistrationBaseOffset;
    uField = 0u;
    for (; uField < m_ucNumFields; uField = uField + 1) {
        const Asura_NetMsg_Field &xField = m_axFields[uField];
        if (xField.m_usByteOffset == uByteOffset) {
            return static_cast<Asura_NetMsg_ThresholdType>(xField.m_ucThresholdType);
        }
    }
    return NUM_ASURA_NETMSG_THRESHOLD_TYPES;
}

// match: 0x01057F40
// Asura_NetMsg::SetBaseOffset
void Asura_NetMsg::SetBaseOffset(unsigned int uOffset)
{
    Asura_NetMsg::s_uRegistrationBaseOffset = uOffset;
}

// match: 0x01057F90
// Asura_NetMsg::FindNetMsgObject
const Asura_NetMsg *Asura_NetMsg::FindNetMsgObject(unsigned short usMsgID, unsigned short usEntityClassification)
{
    const Asura_NetMsg *pxNetMsg;
    pxNetMsg = Asura_NetMsg::s_xNetMsgList.FindObject(Asura_NetMsg::MakeGuid(usMsgID, usEntityClassification), true);
    if (pxNetMsg == NULL) {
        pxNetMsg = Asura_NetMsg::s_xNetMsgList.FindObject(Asura_NetMsg::MakeGuid(usMsgID, 0), true);
    }
    return pxNetMsg;
}

// match: 0x01058080
// Asura_NetMsg::UnpackToInstance
unsigned int Asura_NetMsg::UnpackToInstance(unsigned char *pucInstanceData, bool &bSkippedLastUpdate, Asura_BitUnpacker &xBitUnpacker) const
{
    unsigned int uNumFieldsUnpacked;
    unsigned int uFieldIndex;
    unsigned int uField;

    uNumFieldsUnpacked = 0u;
    while (xBitUnpacker.GetNumBitsRemaining() > 1u) {
        uFieldIndex = xBitUnpacker.Unpack(6u);
        if (uFieldIndex == 62u) {
            ASURA_ASSERT(uNumFieldsUnpacked > 0, "first field is end of data?");
            break;
        }
        uNumFieldsUnpacked = uNumFieldsUnpacked + 1;
        if (uFieldIndex == 63u) {
            ASURA_ASSERT(uNumFieldsUnpacked == 1, "full update value found mid-data");
            uField = 0u;
            for (; uField < GetNumFields(); uField = uField + 1) {
                const Asura_NetMsg_Field &xField = GetField(uField);
                if (xField.m_ucThresholdType != 4) {
                    xField.ExtractFieldData(pucInstanceData, xBitUnpacker);
                }
            }
            break;
        } else {
            const Asura_NetMsg_Field &xField = GetField(uFieldIndex);
            xField.ExtractFieldData(pucInstanceData, xBitUnpacker);
        }
    }
    bSkippedLastUpdate = xBitUnpacker.UnpackBool();
    return uNumFieldsUnpacked;
}

// match: 0x01058380
// Asura_NetMsg::PackWholeMessage
void Asura_NetMsg::PackWholeMessage(const void *pMessage, Asura_NetMsg_Recipients &xRecipients) const
{
    unsigned int uFieldIndex;
    const unsigned char *pucCurrentValue;

    uFieldIndex = 0u;
    for (; uFieldIndex < GetNumFields(); uFieldIndex = uFieldIndex + 1) {
        const Asura_NetMsg_Field &xField = GetField(uFieldIndex);
        pucCurrentValue = static_cast<const unsigned char *>(pMessage) + xField.m_usByteOffset;
        xField.AddDataToMessage(pucCurrentValue, xRecipients);
    }
}

// match: 0x01058430
// Asura_NetMsg::UnpackWholeMessage
void Asura_NetMsg::UnpackWholeMessage(void *pMessage, Asura_BitUnpacker &xBitUnpacker) const
{
    unsigned int uField;


    unsigned char *const pucMessage = static_cast<unsigned char *>(pMessage);
    uField = 0u;
    for (; uField < GetNumFields(); uField = uField + 1) {
        const Asura_NetMsg_Field &xField = GetField(uField);
        xField.ExtractFieldData(pucMessage, xBitUnpacker);
    }
}

// match: 0x010584E0
// Asura_NetMsg::FindMasterInstance
Asura_NetMsg_MasterInstance *Asura_NetMsg::FindMasterInstance(unsigned int uGuid) const
{
    return m_pxMasterInstanceList->FindObject(uGuid, true);
}

// match: 0x01058540
// Asura_NetMsg::FindSlaveInstance
Asura_NetMsg_SlaveInstance *Asura_NetMsg::FindSlaveInstance(unsigned int uGuid) const
{
    return m_pxSlaveInstanceList->FindObject(uGuid, true);
}

// match: 0x010585A0
// Asura_NetMsg::AddToMasterInstanceList
void Asura_NetMsg::AddToMasterInstanceList(Asura_NetMsg_MasterInstance *pxObject) const
{
    m_pxMasterInstanceList->AddToList(pxObject, true);
}

// match: 0x01058600
// Asura_NetMsg::AddToSlaveInstanceList
void Asura_NetMsg::AddToSlaveInstanceList(Asura_NetMsg_SlaveInstance *pxObject) const
{
    m_pxSlaveInstanceList->AddToList(pxObject, true);
}

// match: 0x01058660
// Asura_NetMsg::RemoveFromMasterInstanceList
void Asura_NetMsg::RemoveFromMasterInstanceList(Asura_NetMsg_MasterInstance *pxObject) const
{
    m_pxMasterInstanceList->RemoveFromList(pxObject);
}

// match: 0x010586C0
// Asura_NetMsg::RemoveFromSlaveInstanceList
void Asura_NetMsg::RemoveFromSlaveInstanceList(Asura_NetMsg_SlaveInstance *pxObject) const
{
    m_pxSlaveInstanceList->RemoveFromList(pxObject);
}

// match: 0x01058720
// Asura_NetMsg::UnregisterAll
void Asura_NetMsg::UnregisterAll()
{
    Asura_NetMsg *pxMsgToDelete;
    Asura_Hashed_List_It<Asura_NetMsg> xIterator(&Asura_NetMsg::s_xNetMsgList, true);
    while (!xIterator.Done()) {
        pxMsgToDelete = xIterator.GetCurrent();
        xIterator.Next();
        if (pxMsgToDelete != NULL) {
        } else {
        }
    }
}

// match: 0x010588A0
// Asura_NetMsg_Field::AddDataToMessage
void Asura_NetMsg_Field::AddDataToMessage(const unsigned char *pucCurValue, Asura_NetMsg_Recipients &xRecipients) const
{
    switch (m_ucFieldType)
    {
    case Asura_FieldType_char:
    case Asura_FieldType_uchar:
    {
        xRecipients.AddBits(*pucCurValue, 8);
        break;
    }
    case Asura_FieldType_short:
    case Asura_FieldType_ushort:
    {
        xRecipients.AddBits(*reinterpret_cast<const unsigned short *>(pucCurValue), 16);
        break;
    }
    case Asura_FieldType_int:
    case Asura_FieldType_uint:
    case Asura_FieldType_float:
    {
        xRecipients.AddBits(*reinterpret_cast<const unsigned int *>(pucCurValue), 32);
        break;
    }
    case Asura_FieldType_vector2:
    {
        xRecipients.AddBits(reinterpret_cast<const unsigned int *>(pucCurValue)[0], 32);
        xRecipients.AddBits(reinterpret_cast<const unsigned int *>(pucCurValue)[1], 32);
        break;
    }
    case Asura_FieldType_vector3:
    case Asura_FieldType_euler3:
    {
        xRecipients.AddBits(reinterpret_cast<const unsigned int *>(pucCurValue)[0], 32);
        xRecipients.AddBits(reinterpret_cast<const unsigned int *>(pucCurValue)[1], 32);
        xRecipients.AddBits(reinterpret_cast<const unsigned int *>(pucCurValue)[2], 32);
        break;
    }
    case Asura_FieldType_quat:
    {
        xRecipients.AddBits(reinterpret_cast<const unsigned int *>(pucCurValue)[0], 32);
        xRecipients.AddBits(reinterpret_cast<const unsigned int *>(pucCurValue)[1], 32);
        xRecipients.AddBits(reinterpret_cast<const unsigned int *>(pucCurValue)[2], 32);
        xRecipients.AddBits(reinterpret_cast<const unsigned int *>(pucCurValue)[3], 32);
        break;
    }
    case Asura_FieldType_UprightQuat:
    {
        const Asura_Quat &xCur = *reinterpret_cast<const Asura_Quat *>(pucCurValue);
        ASURA_ASSERT(Asura_Maths::Abs(xCur.x) < 1e-6f && Asura_Maths::Abs(xCur.z) < 1e-6f, "not an upright quat");
        Asura_NetMsg_UprightQuatData xData;

        xData.FromQuat(xCur);


        Asura_Quat xQuat;
        xData.ToQuat(xQuat);
        ASURA_ASSERT(Asura_Maths::Abs(xQuat.x) < 1e-6 && Asura_Maths::Abs(xQuat.z) < 1e-6, "output quat not upright");
        ASURA_ASSERT(Asura_Maths::Abs(xQuat.y - xCur.y) < dbg_fQuatApproximationThreshold, "bad quat approximation");
        ASURA_ASSERT(Asura_Maths::Abs(xQuat.w - xCur.w) < dbg_fQuatApproximationThreshold, "bad quat approximation");


        xRecipients.AddBits(xData.m_bQuatYNegative, 1);
        xRecipients.AddBits(xData.m_usEulerY, 15);
        break;
    }

    case Asura_FieldType_CompressedQuat:
    {
        const Asura_Quat &xCur = *reinterpret_cast<const Asura_Quat *>(pucCurValue);

        Asura_Comp_Quat_Fast xData;
        xData.FromQuat(xCur);
        xRecipients.AddBits(xData.GetBits(), 32);


        Asura_Quat xQuat;
        xData.ToQuat(xQuat);
        ASURA_ASSERT(xQuat.ApproximatelyEquals(xCur, dbg_fCompQuatFastApproximationThreshold), "Bad quat approximation");

        break;
    }

    case Asura_FieldType_CompressedQuatOrIdentity:
    {
        const Asura_Quat &xCur = *reinterpret_cast<const Asura_Quat *>(pucCurValue);
        if (xCur == Asura_Maths::IdentityQuat)
        {

            xRecipients.AddBits(0, 1);
        }
        else
        {

            xRecipients.AddBits(1, 1);

            Asura_Comp_Quat_Fast xData;
            xData.FromQuat(xCur);
            xRecipients.AddBits(xData.GetBits(), 32);


            Asura_Quat xQuat;
            xData.ToQuat(xQuat);
            ASURA_ASSERT(xQuat.ApproximatelyEquals(xCur, dbg_fCompQuatFastApproximationThreshold), "Bad quat approximation");

        }

        break;
    }

    case Asura_FieldType_CompressedPosition:
    {
        const Asura_Vector_3 &xCur = *reinterpret_cast<const Asura_Vector_3 *>(pucCurValue);
        static unsigned int uCompX, uCompY;
        static unsigned int uCompZ;
        Asura_NetMsg_CompressedPositions::FromVector(xCur, uCompX, uCompY, uCompZ);

        xRecipients.AddBits(uCompX, Asura_NetMsg_CompressedPositions::GetNumBitsX());
        xRecipients.AddBits(uCompY, Asura_NetMsg_CompressedPositions::GetNumBitsY());
        xRecipients.AddBits(uCompZ, Asura_NetMsg_CompressedPositions::GetNumBitsZ());

        break;
    }

    case Asura_FieldType_CompressedPositionOrZero:
    {
        const Asura_Vector_3 &xCur = *reinterpret_cast<const Asura_Vector_3 *>(pucCurValue);
        if (xCur == Asura_Maths::ZeroVector3)
        {

            xRecipients.AddBits(0, 1);
        }
        else
        {

            xRecipients.AddBits(1, 1);

            unsigned int uCompX = 0;
            unsigned int uCompY = 0;
            unsigned int uCompZ = 0;
            Asura_NetMsg_CompressedPositions::FromVector(xCur, uCompX, uCompY, uCompZ);

            xRecipients.AddBits(uCompX, Asura_NetMsg_CompressedPositions::GetNumBitsX());
            xRecipients.AddBits(uCompY, Asura_NetMsg_CompressedPositions::GetNumBitsY());
            xRecipients.AddBits(uCompZ, Asura_NetMsg_CompressedPositions::GetNumBitsZ());
        }

        break;
    }

    case Asura_FieldType_uint_bits:
    {
        unsigned int uData = 0;
        if (m_ucFieldDataSourceSizeInBits == 8)
        {
            uData = *pucCurValue;
        }
        else
        {
            ASURA_ASSERT(m_ucFieldDataSourceSizeInBits == 32, "only expecting 8 or 32-bit fields for this");
            uData = *reinterpret_cast<const unsigned int *>(pucCurValue);
        }

        ASURA_ASSERTF(uData < u_int(1<<m_ucFieldDataSendSizeInBits), "value %u (0x%x) out of range for %u bits (%s)", uData, uData, m_ucFieldDataSendSizeInBits, GetName());
        xRecipients.AddBits(uData, m_ucFieldDataSendSizeInBits);
        break;
    }

    case Asura_FieldType_uint_Bitfield:
    {

        const unsigned int uSourceData = *reinterpret_cast<const unsigned int *>(pucCurValue);
        unsigned int uFields = 0;
        unsigned int uBitOffset = m_ucBitOffset;
        const unsigned int uEndOffset = m_ucBitOffset + m_ucFieldDataSendSizeInBits;
        while (uBitOffset < uEndOffset)
        {
            const int iNumBits = m_acNumBits[uFields++];
            ASURA_ASSERT(iNumBits > 0, "invalid number of bits for bitfield");
            const unsigned int uNumBits = iNumBits;
            unsigned int uMask = 0xFFFFFFFF;





            uMask >>= 32 - (uNumBits + uBitOffset);
            unsigned int uData = uSourceData & uMask;
            uData >>= uBitOffset;



            xRecipients.AddBits(uData, uNumBits);


            uBitOffset += uNumBits;
        }






















        break;
    }

    case Asura_FieldType_UnicodeString:
    {

        const unsigned short *wszString = reinterpret_cast<const unsigned short *>(pucCurValue);
        const unsigned short *wszString2 = wszString;
        unsigned int uLen = 0;
        unsigned int uMaxBitsCode = 0;
        unsigned int uMaxBits = 7;
        const unsigned int uMaxLen = m_ucFieldSizeInBytes / 2;
        while (*wszString)
        {
            ++uLen;
            if (uLen == uMaxLen)
            {
                ASURA_ASSERT(false, "string buffer overrun");
                break;
            }

            const unsigned int uVal = *wszString;


            if (uVal > 255 && uMaxBitsCode < 2)
            {
                uMaxBits = 16;
                uMaxBitsCode = 2;
            }
            else if (uVal > 127 && uMaxBitsCode < 1)
            {
                uMaxBits = 8;
                uMaxBitsCode = 1;
            }
            ++wszString;
        }

        xRecipients.AddBits(uLen, 7);

        xRecipients.AddBits(uMaxBitsCode, 2);

        while (uLen--)
        {
            xRecipients.AddBits(*wszString2++, uMaxBits);
        }
        break;
    }

    case Asura_FieldType_CompressedFloat:
    {
        const float fCurValue = *reinterpret_cast<const float *>(pucCurValue);
        float fScaledCurValue = fCurValue;
        ASURA_ASSERT(fScaledCurValue >= m_fMinValue && fScaledCurValue <= m_fMaxValue, "float value out of range");
        fScaledCurValue = Asura_Maths::ClampToRange<float>(fScaledCurValue, m_fMinValue, m_fMaxValue);

        fScaledCurValue -= m_fMinValue;
        fScaledCurValue /= (m_fMaxValue - m_fMinValue);
        ASURA_ASSERT(fScaledCurValue >= 0.0f && fScaledCurValue <= 1.0f, "float conversion to [0,1] failed");

        fScaledCurValue *= (float)((1 << m_ucFieldDataSendSizeInBits) - 1);
        unsigned int uValueToSend = Asura_Maths::FloatToInt_Chop(fScaledCurValue);

        if (uValueToSend == 0 && fCurValue != m_fMinValue)
        {
            uValueToSend = 1;
        }
        xRecipients.AddBits(uValueToSend, m_ucFieldDataSendSizeInBits);
        break;
    }

    case Asura_FieldType_Guid:
    {
        const unsigned int uGuid = *reinterpret_cast<const unsigned int *>(pucCurValue);
        xRecipients.AddGuid(uGuid);
        break;
    }

    case Asura_FieldType_ContainerUID:
    {
        const unsigned int uUniqueID = *reinterpret_cast<const unsigned int *>(pucCurValue);
        xRecipients.AddContainerUniqueID(uUniqueID);
        break;
    }

    default:
    {
        ASURA_ASSERT(false, "unhandled case");
    }
    }

}

// match: 0x0105A680
// Asura_NetMsg_Field::GetSendDataSize
void Asura_NetMsg_Field::GetSendDataSize(unsigned int &uBytes, unsigned int &uBits) const
{
    switch (m_ucFieldType)
    {
    default:
    {
        uBits = m_ucFieldDataSendSizeInBits;
        uBytes = 0;
        break;
    }

    case Asura_FieldType_UprightQuat:
    {
        uBits = 0;
        uBytes = 2;
        break;
    }

    case Asura_FieldType_CompressedQuat:
    {
        uBits = 32;
        uBytes = 0;
        break;
    }

    case Asura_FieldType_CompressedQuatOrIdentity:
    {
        uBits = 33;
        uBytes = 0;
        break;
    }

    case Asura_FieldType_CompressedPosition:
    {
        uBits = Asura_NetMsg_CompressedPositions::GetNumBitsX() + Asura_NetMsg_CompressedPositions::GetNumBitsY() + Asura_NetMsg_CompressedPositions::GetNumBitsZ();
        uBytes = 0;
        break;
    }




    case Asura_FieldType_CompressedPositionOrZero:
    {
        uBits = 1 + Asura_NetMsg_CompressedPositions::GetNumBitsX() + Asura_NetMsg_CompressedPositions::GetNumBitsY() + Asura_NetMsg_CompressedPositions::GetNumBitsZ();
        uBytes = 0;
        break;
    }

    case Asura_FieldType_uint_bits:
    {
        uBits = m_ucFieldDataSendSizeInBits;
        uBytes = 0;
        break;
    }

    case Asura_FieldType_uint_Bitfield:
    {
        uBits = m_ucFieldDataSendSizeInBits;
        uBytes = 0;
        break;
    }

    case Asura_FieldType_UnicodeString:
    {
        uBits = 9;
        uBytes = m_ucFieldSizeInBytes;
        break;
    }

    case Asura_FieldType_CompressedFloat:
    {
        uBits = m_ucFieldDataSendSizeInBits;
        uBytes = 0;
        break;
    }

    case Asura_FieldType_Guid:
    {
        uBits = 32;
        uBytes = 0;
        break;
    }

    case Asura_FieldType_ContainerUID:
    {
        uBits = Asura_Container_Compression::GetMaxNumBitsForUniqueID();
        uBytes = 0;
        break;
    }
    }
}
// match: 0x0105A8C0
// Asura_NetMsg_Field::HasIntegerChanged
bool Asura_NetMsg_Field::HasIntegerChanged(const unsigned char *pucCurrentValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const
{
    const unsigned int uBytes = m_ucFieldDataSourceSizeInBits >> 3;
    unsigned int uCur;
    unsigned int uLast;

    if (uBytes == 4)
    {
        uCur = *reinterpret_cast<const unsigned int *>(pucCurrentValue);
        uLast = *reinterpret_cast<const unsigned int *>(pucLastSentValue);
    }
    else if (uBytes == 1)
    {
        uCur = *pucCurrentValue;
        uLast = *pucLastSentValue;
    }
    else if (uBytes == 2)
    {
        uCur = *reinterpret_cast<const unsigned short *>(pucCurrentValue);
        uLast = *reinterpret_cast<const unsigned short *>(pucLastSentValue);
    }
    else
    {
        ASURA_ASSERT(false, "unhandled field size");
        return false;
    }

    bool bChanged = false;

    if (m_ucThresholdType == Asura_Threshold_AnyChange)
    {
        if (uCur != uLast)
        {
            bChanged = true;
        }
    }
    else if (m_ucThresholdType == Asura_Threshold_NotEqual)
    {

        ASURA_ASSERT(m_fThresholdValue == 0.0f, "only supporting != 0");
        if (uCur != 0)
        {
            bChanged = true;
        }
    }
    else if (m_ucThresholdType == Asura_Threshold_ConstantValue || m_ucThresholdType == Asura_Threshold_NeverSent)
    {

    }

    else { ASURA_ASSERT(false, "unhandled threshold type"); }


    if (bChanged && bReplaceLastValue)
    {
        if (uBytes == 4)
        {
            *reinterpret_cast<unsigned int *>(pucLastSentValue) = uCur;
        }
        else if (uBytes == 1)
        {
            *pucLastSentValue = *pucCurrentValue;
        }
        else if (uBytes == 2)
        {
            *reinterpret_cast<unsigned short *>(pucLastSentValue) = *reinterpret_cast<const unsigned short *>(pucCurrentValue);
        }
    }

    return bChanged;
}

// match: 0x0105AB80
// Asura_NetMsg_Field::HasBitfieldChanged
bool Asura_NetMsg_Field::HasBitfieldChanged(const unsigned char *pucCurValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const
{

    unsigned int uMask = 0xFFFFFFFF;




    uMask >>= 32 - m_ucFieldDataSendSizeInBits;
    uMask <<= m_ucBitOffset;


    const unsigned int uMaskedData = *reinterpret_cast<const unsigned int *>(pucCurValue) & uMask;
    const unsigned int uMaskedLast = *reinterpret_cast<const unsigned int *>(pucLastSentValue) & uMask;






    const unsigned int uData = uMaskedData >> m_ucBitOffset;
    const unsigned int uLast = uMaskedLast >> m_ucBitOffset;


    bool bChanged = false;
    switch (m_ucThresholdType)
    {
    case Asura_Threshold_AnyChange:
    {
        if (uData != uLast)
        {
            bChanged = true;
        }
        break;
    }
    case Asura_Threshold_ConstantValue:
    case Asura_Threshold_NeverSent:
    {
        break;
    }
    default:
    {
        ASURA_ASSERT(false, "unhandled threshold type");
    }
    }



    if (bChanged && bReplaceLastValue)
    {

        *reinterpret_cast<unsigned int *>(pucLastSentValue) &= ~uMask;
        *reinterpret_cast<unsigned int *>(pucLastSentValue) |= uMaskedData;
    }

    return bChanged;
}

// match: 0x0105AD30
// Asura_NetMsg_Field::HasStringChanged
bool Asura_NetMsg_Field::HasStringChanged(const unsigned char *pucCurValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const
{

    bool bChanged = false;
    switch (m_ucThresholdType)
    {
    case Asura_Threshold_AnyChange:
    {
        const wchar_t *pwcCur = reinterpret_cast<const wchar_t *>(pucCurValue);
        const wchar_t *pwcPrev = reinterpret_cast<const wchar_t *>(pucLastSentValue);
        bChanged = wcscmp(pwcCur, pwcPrev) != 0;
        break;
    }
    case Asura_Threshold_ConstantValue:
    case Asura_Threshold_NeverSent:
    {
        break;
    }
    default:
    {
        ASURA_ASSERT(false, "unhandled threshold type");
    }
    }



    if (bChanged && bReplaceLastValue)
    {
        Asura_Mem::Copy(pucLastSentValue, pucCurValue, m_ucFieldSizeInBytes);
    }

    return bChanged;
}

// match: 0x0105AE90
// Asura_NetMsg_Field::HasFloatChanged
bool Asura_NetMsg_Field::HasFloatChanged(const unsigned char *pucCurrentValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const
{
    const float fCur = *reinterpret_cast<const float *>(pucCurrentValue);
    const float fLast = *reinterpret_cast<const float *>(pucLastSentValue);

    bool bChanged = false;

    if (m_ucThresholdType == Asura_Threshold_AnyChange)
    {
        if (fCur != fLast)
        {
            bChanged = true;
        }
    }
    else if (m_ucThresholdType == Asura_Threshold_NotEqual)
    {
        if (fCur != m_fThresholdValue)
        {
            bChanged = true;
        }
    }
    else if (m_ucThresholdType == Asura_Threshold_Magnitude)
    {
        if (Asura_Maths::Abs(fCur - fLast) > m_fThresholdValue)
        {
            bChanged = true;
        }
    }
    else if (m_ucThresholdType == Asura_Threshold_ConstantValue || m_ucThresholdType == Asura_Threshold_NeverSent)
    {

    }

    else { ASURA_ASSERT(false, "unhandled threshold type"); }


    if (bChanged && bReplaceLastValue)
    {
        *reinterpret_cast<float *>(pucLastSentValue) = fCur;
    }

    return bChanged;
}

// match: 0x0105B050
// Asura_NetMsg_Field::HasVector3Changed
bool Asura_NetMsg_Field::HasVector3Changed(const unsigned char *pucCurrentValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const
{
    const Asura_Vector_3 &xCur = *reinterpret_cast<const Asura_Vector_3 *>(pucCurrentValue);
    const Asura_Vector_3 &xLast = *reinterpret_cast<const Asura_Vector_3 *>(pucLastSentValue);

    bool bChanged = false;
    if (m_ucThresholdType == Asura_Threshold_AnyChange)
    {
        if (xCur != xLast)
        {
            bChanged = true;
        }
    }
    else if (m_ucThresholdType == Asura_Threshold_Magnitude)
    {

        if (!xCur.ApproximatelyEquals(xLast, m_fThresholdValue))
        {
            bChanged = true;
        }

    }

    else { ASURA_ASSERT(false, "unhandled threshold type"); }


    if (bChanged && bReplaceLastValue)
    {
        Asura_Vector_3 *pxLast = reinterpret_cast<Asura_Vector_3 *>(pucLastSentValue);
        *pxLast = xCur;
    }

    return bChanged;
}

// match: 0x0105B1B0
// Asura_NetMsg_Field::HasVector2Changed
bool Asura_NetMsg_Field::HasVector2Changed(const unsigned char *pucCurrentValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const
{
    const Asura_Vector_2 &xCur = *reinterpret_cast<const Asura_Vector_2 *>(pucCurrentValue);
    const Asura_Vector_2 &xLast = *reinterpret_cast<const Asura_Vector_2 *>(pucLastSentValue);

    bool bChanged = false;

    if (xCur != xLast)
    {
        bChanged = true;
    }

    if (bChanged && bReplaceLastValue)
    {
        Asura_Vector_2 *pxLast = reinterpret_cast<Asura_Vector_2 *>(pucLastSentValue);
        *pxLast = xCur;
    }

    return bChanged;
}

// match: 0x0105B260
// Asura_NetMsg_Field::HasEuler3Changed
bool Asura_NetMsg_Field::HasEuler3Changed(const unsigned char *pucCurrentValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const
{
    const Asura_Euler_3 &xCur = *reinterpret_cast<const Asura_Euler_3 *>(pucCurrentValue);
    const Asura_Euler_3 &xLast = *reinterpret_cast<const Asura_Euler_3 *>(pucLastSentValue);

    bool bChanged = false;
    if (m_ucThresholdType == Asura_Threshold_AnyChange)
    {
        if (xCur.x != xLast.x || xCur.y != xLast.y || xCur.z != xLast.z)
        {
            bChanged = true;
        }
    }
    else if (m_ucThresholdType == Asura_Threshold_Magnitude)
    {

        const float fThreshold = m_fThresholdValue;


        if (Asura_Maths::Abs(xCur.x - xLast.x) > fThreshold || Asura_Maths::Abs(xCur.y - xLast.y) > fThreshold || Asura_Maths::Abs(xCur.z - xLast.z) > fThreshold)
        {
            bChanged = true;
        }

    }

    else { ASURA_ASSERT(false, "unhandled threshold type"); }


    if (bChanged && bReplaceLastValue)
    {
        Asura_Euler_3 *pxLast = reinterpret_cast<Asura_Euler_3 *>(pucLastSentValue);
        *pxLast = xCur;
    }
    return bChanged;
}

// match: 0x0105B480
// Asura_NetMsg_Field::HasQuatChanged
bool Asura_NetMsg_Field::HasQuatChanged(const unsigned char *pucCurrentValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const
{
    const Asura_Quat &xCur = *reinterpret_cast<const Asura_Quat *>(pucCurrentValue);
    const Asura_Quat &xLast = *reinterpret_cast<const Asura_Quat *>(pucLastSentValue);

    bool bChanged = false;
    if (m_ucThresholdType == Asura_Threshold_AnyChange)
    {
        if (!(xCur == xLast))
        {
            bChanged = true;
        }
    }
    else if (m_ucThresholdType == Asura_Threshold_Magnitude)
    {

        if (!xCur.ApproximatelyEquals(xLast, m_fThresholdValue))
        {
            bChanged = true;
        }

    }

    else { ASURA_ASSERT(false, "unhandled threshold type"); }


    if (bChanged && bReplaceLastValue)
    {
        Asura_Quat *pxLast = reinterpret_cast<Asura_Quat *>(pucLastSentValue);
        *pxLast = xCur;
    }

    return bChanged;
}

// match: 0x0105B5F0
// Asura_NetMsg_Field::HasChanged
bool Asura_NetMsg_Field::HasChanged(const unsigned char *pucCurValue, unsigned char *pucLastSentValue, bool bReplaceLastValue) const
{
    switch (m_ucFieldType)
    {
    case Asura_FieldType_char:
    case Asura_FieldType_uchar:
    case Asura_FieldType_short:
    case Asura_FieldType_ushort:
    case Asura_FieldType_int:
    case Asura_FieldType_uint:
    case Asura_FieldType_uint_bits:
    case Asura_FieldType_Guid:
    case Asura_FieldType_ContainerUID:
        { return HasIntegerChanged(pucCurValue, pucLastSentValue, bReplaceLastValue); }
    case Asura_FieldType_uint_Bitfield:
        { return HasBitfieldChanged(pucCurValue, pucLastSentValue, bReplaceLastValue); }
    case Asura_FieldType_float:
    case Asura_FieldType_CompressedFloat:
        { return HasFloatChanged(pucCurValue, pucLastSentValue, bReplaceLastValue); }
    case Asura_FieldType_vector2:
        { return HasVector2Changed(pucCurValue, pucLastSentValue, bReplaceLastValue); }
    case Asura_FieldType_vector3:
    case Asura_FieldType_CompressedPosition:
    case Asura_FieldType_CompressedPositionOrZero:
        { return HasVector3Changed(pucCurValue, pucLastSentValue, bReplaceLastValue); }
    case Asura_FieldType_euler3:
        { return HasEuler3Changed(pucCurValue, pucLastSentValue, bReplaceLastValue); }
    case Asura_FieldType_quat:
    case Asura_FieldType_UprightQuat:
    case Asura_FieldType_CompressedQuat:
    case Asura_FieldType_CompressedQuatOrIdentity:
        { return HasQuatChanged(pucCurValue, pucLastSentValue, bReplaceLastValue); }
    case Asura_FieldType_UnicodeString:
        { return HasStringChanged(pucCurValue, pucLastSentValue, bReplaceLastValue); }
    default:
        {
            ASURA_ASSERT(false, "unhandled case");
            return false;
        }
    }
}

// match: 0x0105B820
// Asura_NetMsg_Field::ExtractFieldData
void Asura_NetMsg_Field::ExtractFieldData(unsigned char *pucInstanceCurData, Asura_BitUnpacker &xBitUnpacker) const
{
    unsigned char *pucFieldData = pucInstanceCurData + m_usByteOffset;
    switch (m_ucFieldType)
    {
    case Asura_FieldType_char:
    case Asura_FieldType_uchar:
    {
        *pucFieldData = static_cast<unsigned char>(xBitUnpacker.Unpack(8));
        break;
    }
    case Asura_FieldType_short:
    case Asura_FieldType_ushort:
    {

        *reinterpret_cast<unsigned short *>(pucFieldData) = static_cast<unsigned short>(xBitUnpacker.Unpack(16));
        break;
    }
    case Asura_FieldType_int:
    case Asura_FieldType_uint:
    case Asura_FieldType_float:
    {

        *reinterpret_cast<unsigned int *>(pucFieldData) = xBitUnpacker.Unpack(32);
        break;
    }
    case Asura_FieldType_vector2:
    {

        reinterpret_cast<unsigned int *>(pucFieldData)[0] = xBitUnpacker.Unpack(32);
        reinterpret_cast<unsigned int *>(pucFieldData)[1] = xBitUnpacker.Unpack(32);
        break;
    }
    case Asura_FieldType_vector3:
    case Asura_FieldType_euler3:
    {

        reinterpret_cast<unsigned int *>(pucFieldData)[0] = xBitUnpacker.Unpack(32);
        reinterpret_cast<unsigned int *>(pucFieldData)[1] = xBitUnpacker.Unpack(32);
        reinterpret_cast<unsigned int *>(pucFieldData)[2] = xBitUnpacker.Unpack(32);
        break;
    }
    case Asura_FieldType_quat:
    {

        reinterpret_cast<unsigned int *>(pucFieldData)[0] = xBitUnpacker.Unpack(32);
        reinterpret_cast<unsigned int *>(pucFieldData)[1] = xBitUnpacker.Unpack(32);
        reinterpret_cast<unsigned int *>(pucFieldData)[2] = xBitUnpacker.Unpack(32);
        reinterpret_cast<unsigned int *>(pucFieldData)[3] = xBitUnpacker.Unpack(32);
        break;
    }

    case Asura_FieldType_UprightQuat:
    {
        Asura_NetMsg_UprightQuatData xData;

        xData.m_bQuatYNegative = xBitUnpacker.Unpack(1);
        xData.m_usEulerY = xBitUnpacker.Unpack(15);
        xData.ToQuat(*reinterpret_cast<Asura_Quat *>(pucFieldData));
        break;
    }

    case Asura_FieldType_CompressedQuat:
    {

        Asura_Comp_Quat_Fast xData;
        xData.SetBits(xBitUnpacker.Unpack(32));

        xData.ToQuat(*reinterpret_cast<Asura_Quat *>(pucFieldData));
        break;
    }
    case Asura_FieldType_CompressedQuatOrIdentity:
    {

        Asura_Quat &xFieldData = *reinterpret_cast<Asura_Quat *>(pucFieldData);
        const unsigned int uCase = xBitUnpacker.Unpack(1);
        if (uCase == 0)
        {

            xFieldData.Identity();
        }
        else
        {

            Asura_Comp_Quat_Fast xData;
            xData.SetBits(xBitUnpacker.Unpack(32));
            xData.ToQuat(xFieldData);
        }
        break;
    }
    case Asura_FieldType_CompressedPosition:
    {

        const unsigned int uX = xBitUnpacker.Unpack(Asura_NetMsg_CompressedPositions::GetNumBitsX());
        const unsigned int uY = xBitUnpacker.Unpack(Asura_NetMsg_CompressedPositions::GetNumBitsY());
        const unsigned int uZ = xBitUnpacker.Unpack(Asura_NetMsg_CompressedPositions::GetNumBitsZ());

        Asura_NetMsg_CompressedPositions::ToVector(*reinterpret_cast<Asura_Vector_3 *>(pucFieldData), uX, uY, uZ);
        break;
    }
    case Asura_FieldType_CompressedPositionOrZero:
    {

        Asura_Vector_3 &xFieldData = *reinterpret_cast<Asura_Vector_3 *>(pucFieldData);
        const unsigned int uCase = xBitUnpacker.Unpack(1);
        if (uCase == 0)
        {

            xFieldData.Zero();
        }
        else
        {

            const unsigned int uX = xBitUnpacker.Unpack(Asura_NetMsg_CompressedPositions::GetNumBitsX());
            const unsigned int uY = xBitUnpacker.Unpack(Asura_NetMsg_CompressedPositions::GetNumBitsY());
            const unsigned int uZ = xBitUnpacker.Unpack(Asura_NetMsg_CompressedPositions::GetNumBitsZ());

            Asura_NetMsg_CompressedPositions::ToVector(xFieldData, uX, uY, uZ);
        }
        break;
    }
    case Asura_FieldType_CompressedFloat:
    {

        const unsigned int uValue = xBitUnpacker.Unpack(m_ucFieldDataSendSizeInBits);
        float fValue = static_cast<float>(uValue);
        fValue /= static_cast<float>((1 << m_ucFieldDataSendSizeInBits) - 1);
        fValue *= (m_fMaxValue - m_fMinValue);
        fValue += m_fMinValue;
        ASURA_ASSERT(fValue >= m_fMinValue && fValue <= m_fMaxValue, "float value out of range");
        *reinterpret_cast<float *>(pucFieldData) = fValue;
        break;
    }
    case Asura_FieldType_uint_bits:
    {

        const unsigned int uData = xBitUnpacker.Unpack(m_ucFieldDataSendSizeInBits);
        if (m_ucFieldDataSourceSizeInBits == 8)
        {
            *pucFieldData = static_cast<unsigned char>(uData);
        }
        else
        {
            ASURA_ASSERT(m_ucFieldDataSourceSizeInBits == 32, "only expecting 8 or 32-bit fields for this");
            *reinterpret_cast<unsigned int *>(pucFieldData) = uData;
        }
        break;
    }
    case Asura_FieldType_uint_Bitfield:
    {



        unsigned int uReceivedData = 0;
        unsigned int uFields = 0;
        unsigned int uBitOffset = m_ucBitOffset;
        const unsigned int uEndOffset = m_ucFieldDataSendSizeInBits + uBitOffset;
        while (uBitOffset < uEndOffset)
        {
            const int iNumBits = m_acNumBits[uFields++];
            ASURA_ASSERT(iNumBits > 0, "invalid number of bits for bitfield");
            unsigned int uNumBits = iNumBits;
            const unsigned int uData = xBitUnpacker.Unpack(uNumBits);




            uReceivedData |= uData << uBitOffset;



            uBitOffset += uNumBits;
        }













        unsigned int uMask = 0xFFFFFFFF;




        uMask >>= 32 - m_ucFieldDataSendSizeInBits;
        uMask <<= m_ucBitOffset;


        *reinterpret_cast<unsigned int *>(pucFieldData) = ~uMask & *reinterpret_cast<unsigned int *>(pucFieldData);
        *reinterpret_cast<unsigned int *>(pucFieldData) = *reinterpret_cast<unsigned int *>(pucFieldData) | uReceivedData;


        break;
    }
    case Asura_FieldType_UnicodeString:
    {


        unsigned int uLen = xBitUnpacker.Unpack(7);
        ASURA_ASSERT(uLen < (m_ucFieldSizeInBytes / sizeof(Asura_UnicodeChar)), "length too long");
        uLen = Asura_Maths::Min<unsigned int>(uLen, (m_ucFieldSizeInBytes / sizeof(Asura_UnicodeChar)) - 1);

        const unsigned int uMaxBitsCode = xBitUnpacker.Unpack(2);
        unsigned int uMaxBits;
        if (uMaxBitsCode == 2)
        {
            uMaxBits = 16;
        }
        else if (uMaxBitsCode == 1)
        {
            uMaxBits = 8;
        }
        else
        {
            uMaxBits = 7;
        }

        Asura_UnicodeChar *wszString = reinterpret_cast<Asura_UnicodeChar *>(pucFieldData);
        while (uLen--)
        {
            *wszString++ = static_cast<Asura_UnicodeChar>(xBitUnpacker.Unpack(uMaxBits));
        }

        *wszString = 0;
        break;
    }
    case Asura_FieldType_Guid:
    {

        *reinterpret_cast<unsigned int *>(pucFieldData) = Asura_MessagePacking::UnpackGuid(&xBitUnpacker);
        break;
    }
    case Asura_FieldType_ContainerUID:
    {

        *reinterpret_cast<unsigned int *>(pucFieldData) = Asura_Container_Compression::UnpackUniqueID(xBitUnpacker);
        break;
    }
    default:
    {

        ASURA_ASSERT(false, "unhandled case");
    }
    }

}







// match: 0x0105C2D0
// Asura_NetMsg_MasterInstance::Asura_NetMsg_MasterInstance
Asura_NetMsg_MasterInstance::Asura_NetMsg_MasterInstance(unsigned int uGuid, const Asura_NetMsg *pxNetMsg, float fHeartbeatInterval, const void *pInitialData)
    : m_uGuid(uGuid), m_pxNetMsg(pxNetMsg), m_uHeartbeat(Asura_Maths::FloatToInt(1000.0f * fHeartbeatInterval)), m_bSentAnythingLastUpdate(true)
{
    unsigned int uDataSize;
    static unsigned char ucIgnore;
    unsigned int u;
    g_uFullUpdateBatchSize = GetHeaderSize() + g_uFullUpdateBatchSize + pxNetMsg->GetMaxSendDataSize();
    if (g_uFullUpdateBatchSize >= dbg_uMaxFullUpdateBatchSize) {

        g_uFullUpdateBatchSize = 0u;

        g_uInitialHeartbeatTimerValue = g_uInitialHeartbeatTimerValue + 100;
        if (g_uInitialHeartbeatTimerValue > dbg_uMaxInitialHeartbeatTimerValue) {

            g_uInitialHeartbeatTimerValue = 0u;
        }
    }



    ASURA_ASSERT(Asura_Timers::GetMSecsSinceStart() >= g_uInitialHeartbeatTimerValue, "timer problem");
    if (Asura_Timers::GetMSecsSinceStart() < g_uInitialHeartbeatTimerValue) {

        m_uTimeOfNextFullUpdate = Asura_Timers::GetMSecsSinceStart();

    } else {

        m_uTimeOfNextFullUpdate = Asura_Timers::GetMSecsSinceStart() - g_uInitialHeartbeatTimerValue;
    }

    uDataSize = pxNetMsg->GetDataSize();
    m_pucCurrentData = new unsigned char[uDataSize];
    Asura_Mem::Copy(m_pucCurrentData, pInitialData, uDataSize);
    m_pucLastSentData = new unsigned char[uDataSize];
    Asura_Mem::Copy(m_pucLastSentData, pInitialData, uDataSize);
    m_pcFieldChangedLastSend = new char[pxNetMsg->GetNumFields()];
    u = 0u;
    for (; u < pxNetMsg->GetNumFields(); u = u + 1) {
        m_pcFieldChangedLastSend[u] = '\0';
    }


    if (Asura_NetMsg_System::AreLODUpdatesAllowed()) {

        m_aucNumDropped = new unsigned char[Asura_Network::GetMaxNumberOfMachines()];
        u = 0u;
        for (; u < Asura_Network::GetMaxNumberOfMachines(); u = u + 1) {
            m_aucNumDropped[u] = 0;
        }

    } else {

        m_aucNumDropped = NULL;
    }

    pxNetMsg->AddToMasterInstanceList(this);
}
// match: 0x0105C690
// Asura_NetMsg_MasterInstance::~Asura_NetMsg_MasterInstance
Asura_NetMsg_MasterInstance::~Asura_NetMsg_MasterInstance()
{
    delete[] m_pucCurrentData;
    delete[] m_pucLastSentData;
    delete[] m_pcFieldChangedLastSend;
    delete[] m_aucNumDropped;

    m_pxNetMsg->RemoveFromMasterInstanceList(this);
}









// match: 0x0105C770
// Asura_NetMsg_MasterInstance::GetHeaderSize
unsigned int Asura_NetMsg_MasterInstance::GetHeaderSize()
{


    return 11u;
}















// match: 0x0105C7B0
// Asura_NetMsg_MasterInstance::DoFieldUpdate
void Asura_NetMsg_MasterInstance::DoFieldUpdate(unsigned int uFieldIndex, bool bIsFullUpdate)
{
    const Asura_NetMsg_Field &xField = m_pxNetMsg->GetField(uFieldIndex);
    if (xField.m_ucThresholdType == Asura_Threshold_NeverSent || (!bIsFullUpdate && xField.m_ucThresholdType == Asura_Threshold_ConstantValue))
    {
        return;
    }

    const unsigned int uByteOffset = xField.m_usByteOffset;
    const unsigned char *const pucCurrentValue = m_pucCurrentData + uByteOffset;
    unsigned char *const pucLastSentValue = m_pucLastSentData + uByteOffset;

    bool bSendField = m_pcFieldChangedLastSend[uFieldIndex] != 0;

    if (xField.HasChanged(pucCurrentValue, pucLastSentValue, true))
    {
        bSendField = true;
        m_pcFieldChangedLastSend[uFieldIndex] = 3;
    }
    else
    {
        if (--m_pcFieldChangedLastSend[uFieldIndex] < 0)
        {

            m_pcFieldChangedLastSend[uFieldIndex] = 0;
        }
    }
    if (bSendField || bIsFullUpdate)
    {
        if (!bIsFullUpdate)
        {
            Asura_NetMsg_System::AddMessageDataFieldID(uFieldIndex);
        }
        xField.AddDataToMessage(pucCurrentValue, *Asura_NetMsg_System::s_pxRecipients);
    }
}






// match: 0x0105C950
// Asura_NetMsg_MasterInstance::SendDataUpdate
bool Asura_NetMsg_MasterInstance::SendDataUpdate(const Asura_Message *pxMsg)
{
    const bool bNeedFullUpdate = m_uTimeOfNextFullUpdate <= Asura_Timers::GetMSecsSinceStart();





    if (Asura_NetMsg_System::IsUsingLODUpdates())
    {
        Asura_NetMsg_System::s_uNumClientsForCurMessage = 0;

        for (unsigned int uPlayer = 0; uPlayer < Asura_NetMsg_System::s_uNumClientsForThisUpdate; ++uPlayer)
        {
            const Asura_NetMsg_UpdateData &xUpdateData = Asura_NetMsg_System::s_axUpdateData[uPlayer];

            const bool bProjectInclude = Asura_NetMsg_System::s_pfnProjectShouldSendClientMessage ? Asura_NetMsg_System::s_pfnProjectShouldSendClientMessage(xUpdateData.GetGuid(), pxMsg) : true;
            bool bInclude;

            const int iMachineForPlayer = Asura_Network::GetMachineForPlayer(xUpdateData.GetGuid(), false);
            if (iMachineForPlayer == 0 || iMachineForPlayer == -1)
            {
                bInclude = false;
            }
            else if (bNeedFullUpdate)
            {
                bInclude = bProjectInclude;
            }
            else
            {

                const Asura_ServerEntity_PhysicalObject *pxEntity;

                if (xUpdateData.IsPositionValid())
                {
                    pxEntity = Asura_ServerEntity_PhysicalObject::FindEntity(m_uGuid);
                }
                else
                {
                    pxEntity = NULL;
                }

                if (pxEntity)
                {
                    Asura_Vector_3 xDiff = xUpdateData.GetPosition() - pxEntity->GetPosition();
                    const float fDistSquared = xDiff.MagnitudeSquared();

                    unsigned int uThreshold = 0;

                    if (pxEntity->CanDataUpdateBeCulledByNetMsgSystemLodding())
                    {
                        for (uThreshold = 0; uThreshold < uASURA_NETMSG_NUM_LOD_THRESHOLDS; ++uThreshold)
                        {
                            if (fDistSquared < Asura_NetMsg_System::GetNetMsgLodThreshold(uThreshold))
                            {
                                break;
                            }
                        }
                    }







                    const unsigned int uNumToDrop = uThreshold;
                    if (m_aucNumDropped[uPlayer] >= uNumToDrop)
                    {
                        bInclude = bProjectInclude;
                        m_aucNumDropped[uPlayer] = 0;
                    }
                    else
                    {
                        bInclude = false;
                        ++m_aucNumDropped[uPlayer];
                    }
                }
                else
                {
                    bInclude = bProjectInclude;
                }
            }

            if (bInclude)
            {
                const unsigned int uIndex = Asura_NetMsg_System::s_uNumClientsForCurMessage++;
                Asura_NetMsg_System::s_apxClientsForCurMessage[uIndex] = &Asura_NetMsg_System::s_axUpdateData[uPlayer];
            }
        }

        Asura_NetMsg_System::s_pxRecipients->ChangeArraySize(Asura_NetMsg_System::s_uNumClientsForCurMessage);
    }
    else
    {
        ASURA_ASSERT(!Asura_NetMsg_System::s_pfnProjectShouldSendClientMessage, "not currently supported unless using LOD updates");


        Asura_NetMsg_System::s_apxClientsForCurMessage[0] = &Asura_NetMsg_System::s_axUpdateData[0];
        Asura_NetMsg_System::s_uNumClientsForCurMessage = 1;
        Asura_NetMsg_System::s_pxRecipients->ChangeArraySize(1);
    }


    if (!Asura_NetMsg_System::BeginMessage(m_pxNetMsg->GetMsgID(), m_pxNetMsg->GetEntityClassification(), m_uGuid, m_pxNetMsg->GetMaxSendDataSize(), m_pxNetMsg->GetNumFields()))
    {
        Asura_NetMsg_System::SendUpdate();
        Asura_NetMsg_System::BeginUpdate();

        if (!Asura_NetMsg_System::BeginMessage(m_pxNetMsg->GetMsgID(), m_pxNetMsg->GetEntityClassification(), m_uGuid, m_pxNetMsg->GetMaxSendDataSize(), m_pxNetMsg->GetNumFields()))
        {
            ASURA_ASSERT(false, "no room for update package");
            return false;
        }
    }

    bool bNeedToAddEndOfDataField = false;
    if (bNeedFullUpdate)
    {


        Asura_NetMsg_System::AddMessageDataFieldID(63);
        for (unsigned int u = 0; u < m_pxNetMsg->GetNumFields(); ++u)
        {

            DoFieldUpdate(u, true);
        }





        ASURA_ASSERT(Asura_Timers::GetMSecsSinceStart() >= m_uTimeOfNextFullUpdate, "Error in heartbeat timers!");

        const unsigned int uMultipier = ((Asura_Timers::GetMSecsSinceStart() - m_uTimeOfNextFullUpdate) / m_uHeartbeat) + 1;
        m_uTimeOfNextFullUpdate += uMultipier * m_uHeartbeat;
        ASURA_ASSERT(Asura_Timers::GetMSecsSinceStart() < m_uTimeOfNextFullUpdate, "Next full update should be in the future!");

    }
    else
    {
        for (unsigned int u = 0; u < m_pxNetMsg->GetNumFields(); ++u)
        {
            DoFieldUpdate(u, false);
        }
        bNeedToAddEndOfDataField = true;
    }
    const bool bSkippedLastUpdate = !m_bSentAnythingLastUpdate;
    m_bSentAnythingLastUpdate = Asura_NetMsg_System::EndMessage(bNeedToAddEndOfDataField, bSkippedLastUpdate);
    return true;
}


// match: 0x0105D1C0
// Asura_NetMsg_SlaveInstance::Asura_NetMsg_SlaveInstance
Asura_NetMsg_SlaveInstance::Asura_NetMsg_SlaveInstance(unsigned int uGuid, const Asura_NetMsg *pxNetMsg)
    : m_uGuid(uGuid), m_pxNetMsg(pxNetMsg)
{
    m_pucCurrentData = new unsigned char[pxNetMsg->GetDataSize()];
    memset(m_pucCurrentData, 0, pxNetMsg->GetDataSize());

    pxNetMsg->AddToSlaveInstanceList(this);
}
// match: 0x0105D2A0
// Asura_NetMsg_SlaveInstance::~Asura_NetMsg_SlaveInstance
Asura_NetMsg_SlaveInstance::~Asura_NetMsg_SlaveInstance()
{
    delete[] m_pucCurrentData;

    m_pxNetMsg->RemoveFromSlaveInstanceList(this);
}
// match: 0x0105D320
// Asura_NetMsg_SlaveInstance::ProcessReceivedData
void Asura_NetMsg_SlaveInstance::ProcessReceivedData(float fSentTime, Asura_BitUnpacker &xBitUnpacker, bool bIsFirstUpdate)
{
    bool bSkippedLastUpdate;
    unsigned int uDataSize;
    unsigned char *pucLastData;
    uDataSize = m_pxNetMsg->GetDataSize();
    pucLastData = new unsigned char[uDataSize];
    Asura_Mem::Copy(pucLastData, m_pucCurrentData, uDataSize);


    m_pxNetMsg->UnpackToInstance(m_pucCurrentData, bSkippedLastUpdate, xBitUnpacker);

    if (bSkippedLastUpdate && !bIsFirstUpdate) {


        SendMessageA(pucLastData, fSentTime - fASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES);
    }

    SendMessageA(m_pucCurrentData, fSentTime);
    delete[] pucLastData;
}
// match: 0x0105D4B0
// Asura_NetMsg_SlaveInstance::SendMessageA
void Asura_NetMsg_SlaveInstance::SendMessageA(const unsigned char *pucData, float fSentTime)
{
    Asura_Message *pxMessage;
    static unsigned char ucIgnore;
    pxMessage = Asura_Network::CreateMessage(m_pxNetMsg->GetMsgID(), m_pxNetMsg->GetDataSize(), m_pxNetMsg->GetEntityClassification(), pucData);
    ASURA_ASSERT(pxMessage, "Couldn't create message!");
    if (pxMessage != NULL) {



        pxMessage->SentTime = fSentTime;
        pxMessage->SetFromGuid(m_uGuid);
        pxMessage->SetToGuid(2u);


        Asura_Entity_System::DeliverMessageToClientEntity(pxMessage);

        Asura_Network::DestroyMessage(pxMessage);
    }
}



// match: 0x0105D600
// Asura_NetMsg_Data_CompressedNormal::To16Bits
void Asura_NetMsg_Data_CompressedNormal::To16Bits(const Asura_Vector_3 &xIn, unsigned short *pusOut)
{

    unsigned short usOut;
    float fZ;
    static unsigned char ucIgnore;
    float fY;
    float fX;
    usOut = 0;
    fZ = xIn.z;
    if (0.0f > fZ) {
        usOut = static_cast<unsigned short>(usOut | 16);
        fZ = -fZ;
    }
    ASURA_ASSERT(fZ <= 1.01f, "");
    fZ = fZ * 16.0f;
    // unrec +0x00E2: fstp dword ptr [esp]
    // unrec +0x00E5: call 0x1059b40
    // unrec +0x00F1: or edx, eax
    // unrec +0x00F3: mov word ptr [ebp - 8], dx
    usOut = static_cast<unsigned short>(usOut << 5);
    fY = xIn.y;
    if (0.0f > fY) {
        usOut = static_cast<unsigned short>(usOut | 16);
        fY = -fY;
    }
    ASURA_ASSERT(fY <= 1.01f, "");
    fY = fY * 16.0f;
    // unrec +0x01C1: fstp dword ptr [esp]
    // unrec +0x01C4: call 0x1059b40
    // unrec +0x01D0: or edx, eax
    // unrec +0x01D2: mov word ptr [ebp - 8], dx
    usOut = static_cast<unsigned short>(usOut << 5);
    fX = xIn.x;
    if (0.0f > fX) {
        usOut = static_cast<unsigned short>(usOut | 16);
        fX = -fX;
    }
    ASURA_ASSERT(fX <= 1.01f, "");
    fX = fX * 16.0f;
    // unrec +0x029F: fstp dword ptr [esp]
    // unrec +0x02A2: call 0x1059b40
    // unrec +0x02AE: or edx, eax
    // unrec +0x02B0: mov word ptr [ebp - 8], dx
    *pusOut = usOut;
}

// match: 0x0105D9E0
// Asura_NetMsg_Data_CompressedNormal::From16Bits
void Asura_NetMsg_Data_CompressedNormal::From16Bits(unsigned short usIn, Asura_Vector_3 *pxOut)
{

    unsigned int uValue;
    int iX;
    int iY;
    int iZ;
    uValue = usIn;
    iX = uValue & 15;
    // unrec +0x0034: je 0x105da1e
    iX = -iX;
    pxOut->x = (float)iX / 16.0f;
    uValue = uValue >> 5;
    iY = uValue & 15;
    // unrec +0x006A: je 0x105da54
    iY = -iY;
    pxOut->y = (float)iY / 16.0f;
    uValue = uValue >> 5;
    iZ = uValue & 15;
    // unrec +0x00A1: je 0x105da8b
    iZ = -iZ;
    pxOut->z = (float)iZ / 16.0f;
}

// match: 0x0105DAE0
// Asura_NetMsg_Data_CompressedNormal::To24Bits
void Asura_NetMsg_Data_CompressedNormal::To24Bits(const Asura_Vector_3 &xIn, unsigned char *pucOut)
{

    float fX;
    unsigned int uX;
    static unsigned char ucIgnore;
    float fY;
    unsigned int uY;
    float fZ;
    unsigned int uZ;
    uX = 0u;
    fX = xIn.x;
    if (0.0f > fX) {
        uX = uX | 128;
        fX = -fX;
    }
    ASURA_ASSERT(fX <= 1.01f, "");
    fX = fX * 128.0f;
    // unrec +0x00E2: fstp dword ptr [esp]
    // unrec +0x00E5: call 0x1059b40
    // unrec +0x00ED: or eax, dword ptr [ebp - 8]
    // unrec +0x00F0: mov dword ptr [ebp - 8], eax
    *pucOut = static_cast<unsigned char>(uX);
    uY = 0u;
    fY = xIn.y;
    if (0.0f > fY) {
        uY = uY | 128;
        fY = -fY;
    }
    ASURA_ASSERT(fY <= 1.01f, "");
    fY = fY * 128.0f;
    // unrec +0x01C0: fstp dword ptr [esp]
    // unrec +0x01C3: call 0x1059b40
    // unrec +0x01CB: or eax, dword ptr [ebp - 0x20]
    // unrec +0x01CE: mov dword ptr [ebp - 0x20], eax
    pucOut[1] = static_cast<unsigned char>(uY);
    uZ = 0u;
    fZ = xIn.z;
    if (0.0f > fZ) {
        uZ = uZ | 128;
        fZ = -fZ;
    }
    ASURA_ASSERT(fZ <= 1.01f, "");
    fZ = fZ * 128.0f;
    // unrec +0x029F: fstp dword ptr [esp]
    // unrec +0x02A2: call 0x1059b40
    // unrec +0x02AA: or eax, dword ptr [ebp - 0x38]
    // unrec +0x02AD: mov dword ptr [ebp - 0x38], eax
    pucOut[2] = static_cast<unsigned char>(uZ);
}

// match: 0x0105DEC0
// Asura_NetMsg_Data_CompressedNormal::From24Bits
void Asura_NetMsg_Data_CompressedNormal::From24Bits(const unsigned char *pucIn, Asura_Vector_3 *pxOut)
{
    int iX;
    int iSignX;
    int iSignY;
    int iY;
    int iSignZ;
    int iZ;
    iX = *pucIn;
    iSignX = iX & 128;
    iX = iX & 127;
    if (iSignX != 0) {
        iX = -iX;
    }
    pxOut->x = (float)iX / 128.0f;
    iY = pucIn[1];
    iSignY = iY & 128;
    iY = iY & 127;
    if (iSignY != 0) {
        iY = -iY;
    }
    pxOut->y = (float)iY / 128.0f;
    iZ = pucIn[2];
    iSignZ = iZ & 128;
    iZ = iZ & 127;
    if (iSignZ != 0) {
        iZ = -iZ;
    }
    pxOut->z = (float)iZ / 128.0f;
}

// data: 0x0197C990
const float fAPPROX_VEC_THRESHOLD = 0.1f;
// data: 0x0197C994
const float fAPPROX_FLOAT_4BIT_THRESHOLD = 0.1f;
// data: 0x0197C998
const float fAPPROX_FLOAT_17BIT_THRESHOLD = 0.001f;

// pdbx: 0x1D6BA, 296 bytes

class Asura_NetMsg_TestClass
{
public:
    // match: 0x0105E820
    // Asura_NetMsg_TestClass::Asura_NetMsg_TestClass


    Asura_NetMsg_TestClass()
    {
        Asura_Mem::Set(this, 0, sizeof(Asura_NetMsg_TestClass));
        m_xQuat.Identity();
    }
    static Asura_NetMsg *RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    // match: 0x0105E140
    // Asura_NetMsg_TestClass::GetNumFields
    static unsigned char GetNumFields()
    {
        return 28;
    }
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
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







// pdbx: 0x1D6CB, 80 bytes
class Asura_NetMsg_TestClass_Approximations
{
public:
    static Asura_NetMsg *RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x0105EC60
    // Asura_NetMsg_TestClass_Approximations::Asura_NetMsg_TestClass_Approximations



    Asura_NetMsg_TestClass_Approximations()
    {
        Asura_Mem::Set(this, 0, sizeof(Asura_NetMsg_TestClass_Approximations));
        m_xCompressedQuat.Identity();
        m_xUprightQuat.Identity();
        m_xCompressedQuatOrIdentity.Identity();
    }
    // match: 0x0105EA20
    // Asura_NetMsg_TestClass_Approximations::GetNumFields

    static unsigned char GetNumFields()
    {
        return 7;
    }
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











// match: 0x0105DFE0
// Asura_NetMsg_TestClass::RegisterFields
Asura_NetMsg *Asura_NetMsg_TestClass::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    unsigned char ucNumFields;
    Asura_NetMsg *pxNetMsg;
    ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");
    ucNumFields = static_cast<unsigned char>(Asura_NetMsg_TestClass::GetNumFields());
    pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, 296);
    Asura_NetMsg_TestClass::RegisterFields(pxNetMsg);

    pxNetMsg->EndRegistration();

    return pxNetMsg;
}

// match: 0x0105E170
// Asura_NetMsg_TestClass::RegisterFields
void Asura_NetMsg_TestClass::RegisterFields(Asura_NetMsg *pxNetMsg)
{

    char acComplexBitfield1Desc[6];
    Asura_NetMsg_TestClass xDummy;
    pxNetMsg->RegisterField("m_cSignedChar", Asura_FieldType_char, &xDummy - &xDummy, 8u, 1, Asura_Threshold_AnyChange, 0.0f);
    // unrec +0x0075: sub eax, ecx
    // unrec +0x0077: push eax
    // unrec +0x0082: call 0xaf3834
    // unrec +0x009F: sub eax, ecx
    // unrec +0x00A1: push eax
    // unrec +0x00AC: call 0xaf3834
    // unrec +0x00C9: sub eax, ecx
    // unrec +0x00CB: push eax
    // unrec +0x00D6: call 0xaf3834
    // unrec +0x00F3: sub eax, ecx
    // unrec +0x00F5: push eax
    // unrec +0x0100: call 0xaf3834
    // unrec +0x011D: sub eax, ecx
    // unrec +0x011F: push eax
    // unrec +0x012A: call 0xaf3834
    // unrec +0x0147: sub eax, ecx
    // unrec +0x0149: push eax
    // unrec +0x0154: call 0xaf3834
    // unrec +0x0171: sub eax, ecx
    // unrec +0x0173: push eax
    // unrec +0x017E: call 0xaf3834
    // unrec +0x019B: sub eax, ecx
    // unrec +0x019D: push eax
    // unrec +0x01A8: call 0xaf3834
    // unrec +0x01C5: sub eax, ecx
    // unrec +0x01C7: push eax
    // unrec +0x01D2: call 0xaf3834
    // unrec +0x01F6: sub eax, ecx
    // unrec +0x01F8: push eax
    // unrec +0x0203: call 0xaf3834
    // unrec +0x021C: sub eax, ecx
    // unrec +0x021E: push eax
    // unrec +0x0229: call 0xae7c50
    // unrec +0x0242: sub eax, ecx
    // unrec +0x0244: push eax
    // unrec +0x024F: call 0xae7c50
    // unrec +0x0268: sub eax, ecx
    // unrec +0x026A: push eax
    // unrec +0x0275: call 0xae7c50
    // unrec +0x0290: sub eax, ecx
    // unrec +0x0292: push eax
    // unrec +0x029D: call 0xafb9df
    // unrec +0x02B8: sub eax, ecx
    // unrec +0x02BA: push eax
    // unrec +0x02C5: call 0xafb9df
    acComplexBitfield1Desc[0] = 2;
    acComplexBitfield1Desc[1] = 7;
    acComplexBitfield1Desc[2] = 1;
    acComplexBitfield1Desc[3] = '\r';
    acComplexBitfield1Desc[4] = 1;
    acComplexBitfield1Desc[5] = 8;
    // unrec +0x030F: sub ecx, edx
    // unrec +0x0311: push ecx
    // unrec +0x031C: call 0xafb9df
    // unrec +0x033C: sub ecx, edx
    // unrec +0x033E: push ecx
    // unrec +0x0349: call 0xafb9df
    // unrec +0x0369: sub ecx, edx
    // unrec +0x036B: push ecx
    // unrec +0x0376: call 0xafb9df
    // unrec +0x0396: sub ecx, edx
    // unrec +0x0398: push ecx
    // unrec +0x03A3: call 0xafb9df
    // unrec +0x03C3: sub ecx, edx
    // unrec +0x03C5: push ecx
    // unrec +0x03D0: call 0xafb9df
    // unrec +0x03F0: sub ecx, edx
    // unrec +0x03F2: push ecx
    // unrec +0x03FD: call 0xafb9df
    // unrec +0x041D: sub ecx, edx
    // unrec +0x041F: push ecx
    // unrec +0x042A: call 0xafb9df
    // unrec +0x043F: sub eax, ecx
    // unrec +0x0441: push eax
    // unrec +0x044C: call 0xae9ae6
    // unrec +0x0461: sub eax, ecx
    // unrec +0x0463: push eax
    // unrec +0x046E: call 0xae9ae6
    // unrec +0x0480: sub eax, ecx
    // unrec +0x0482: push eax
    // unrec +0x048D: call 0xae9ae6
    // unrec +0x04A7: sub eax, ecx
    // unrec +0x04A9: push eax
    // unrec +0x04B4: call 0xaf3834
    // unrec +0x04CE: sub eax, ecx
    // unrec +0x04D0: push eax
    // unrec +0x04DB: call 0xaf3834
}

// match: 0x0105E8D0
// Asura_NetMsg_TestClass_Approximations::RegisterFields
Asura_NetMsg *Asura_NetMsg_TestClass_Approximations::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    unsigned char ucNumFields;
    Asura_NetMsg *pxNetMsg;
    ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject( usMsgID, usEntityClassification ), "already exists");
    ucNumFields = static_cast<unsigned char>(Asura_NetMsg_TestClass_Approximations::GetNumFields());
    pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, 80);
    Asura_NetMsg_TestClass_Approximations::RegisterFields(pxNetMsg);
    pxNetMsg->EndRegistration();
    return pxNetMsg;
}

// match: 0x0105EA50
// Asura_NetMsg_TestClass_Approximations::RegisterFields
void Asura_NetMsg_TestClass_Approximations::RegisterFields(Asura_NetMsg *pxNetMsg)
{

    Asura_NetMsg_TestClass_Approximations xDummy;
    pxNetMsg->RegisterField("m_xCompressedVector3", Asura_FieldType_CompressedPosition, &xDummy - &xDummy, 96u, 1, Asura_Threshold_Magnitude, fAPPROX_VEC_THRESHOLD);
    // unrec +0x0072: sub eax, ecx
    // unrec +0x0074: push eax
    // unrec +0x007F: call 0xae0f63
    // unrec +0x00A8: sub eax, ecx
    // unrec +0x00AA: push eax
    // unrec +0x00B5: call 0xae0f63
    // unrec +0x00D3: sub eax, ecx
    // unrec +0x00D5: push eax
    // unrec +0x00E0: call 0xaf3834
    // unrec +0x00FE: sub eax, ecx
    // unrec +0x0100: push eax
    // unrec +0x010B: call 0xaf3834
    // unrec +0x0126: sub eax, ecx
    // unrec +0x0128: push eax
    // unrec +0x0133: call 0xaf3834
    // unrec +0x0151: sub eax, ecx
    // unrec +0x0153: push eax
    // unrec +0x015E: call 0xaf3834
}
// data: 0x01BCD9CC
Asura_RandomGenerator g_xNetMsgTestRandomiser; // dynamic initializer 0x018C6B90

// match: 0x0105F710
static bool GetRandomBool()
{
    return (g_xNetMsgTestRandomiser.GetIntU(0u, 1u) - 1) == 0;
}

// match: 0x0105F770
static float GetRandomFloat()
{
    int iDecimals;
    int iUnits;
    float fValue;
    iUnits = g_xNetMsgTestRandomiser.GetInt(-9999, 9999);
    iDecimals = g_xNetMsgTestRandomiser.GetInt(0, 999);
    fValue = (float)iUnits + (float)iDecimals / 1000.0f;
    return fValue;
}

// match: 0x0105F810
static float GetRandomAngle()
{
    int iDecimals;
    int iUnits;
    float fValue;
    iUnits = g_xNetMsgTestRandomiser.GetInt(-3, 3);
    iDecimals = g_xNetMsgTestRandomiser.GetInt(0, 1415);
    fValue = (float)iUnits + (float)iDecimals / 10000.0f;
    return fValue;
}

// match: 0x01061030
static float GetRandomFloatZeroToOne()
{
    int iDecimals;
    float fValue;
    iDecimals = g_xNetMsgTestRandomiser.GetInt(0, 9999);
    fValue = (float)iDecimals / 10000.0f;
    return fValue;
}

// match: 0x0105F8B0
static float FixupFloatForCrossPlatformComparison(float fInput)
{
    int iInput;
    fInput = fInput * 1000.0f;
    iInput = Asura_Maths::FloatToInt_Chop(fInput);
    fInput = (float)iInput;
    fInput = fInput / 1000.0f;
    return fInput;
}

// match: 0x0105F950
static unsigned int GetRandomUnsignedWithBits(unsigned int uNumBits)
{
    return g_xNetMsgTestRandomiser.GetIntU(0u, (1 << uNumBits) - 1);
}

// match: 0x0105F9B0
static unsigned int GetRandomContainerUniqueID()
{

    const unsigned int uNUM_MASKS = 8;

    unsigned int uMaskNum = g_xNetMsgTestRandomiser.GetIntU(0, uNUM_MASKS);
    if (uMaskNum == uNUM_MASKS)
    {
        return 0xFFFFFFFF;
    }
    const unsigned int s_auMask[uNUM_MASKS] = { 0x3F, 0x3F3F, 0x3F3F3F, 0xFFFFFFFF, 0xF0F, 0xF0F0F0F, 0x1F1F1F, 0x1F1F1F1F };
    unsigned int uUniqueID = g_xNetMsgTestRandomiser.GetIntU();
    uUniqueID &= s_auMask[uMaskNum];
    return uUniqueID;
}

// match: 0x010610B0
static void GetRandomCompressedPosition(Asura_Vector_3 &xVectorOut)
{
    xVectorOut.x = GetRandomAngle();
    xVectorOut.y = GetRandomAngle();
    xVectorOut.z = GetRandomAngle();
}

// match: 0x01061120
static void GetRandomCompressedQuat(Asura_Quat &xQuatOut)
{
    Asura_Euler_3 xTempEuler;
    xTempEuler.x = GetRandomAngle();
    xTempEuler.y = GetRandomAngle();
    xTempEuler.z = GetRandomAngle();
    xQuatOut.FromEuler(xTempEuler);
}

// match: 0x0105ED30
// Asura_NetMsg_TestClass::SetTestData
void Asura_NetMsg_TestClass::SetTestData()
{
    unsigned int uNameLength;
    unsigned int u;
    m_cSignedChar = static_cast<char>(g_xNetMsgTestRandomiser.GetInt(-128, 127));
    m_ucUnsignedChar = static_cast<unsigned char>(g_xNetMsgTestRandomiser.GetIntU(0u, 255u));
    m_sSignedShort = static_cast<short>(g_xNetMsgTestRandomiser.GetInt(-32768, 32767));
    m_usUnsignedShort = static_cast<unsigned short>(g_xNetMsgTestRandomiser.GetIntU(0u, 65535u));
    m_iSignedInt = g_xNetMsgTestRandomiser.GetInt(0x80000001, 0x7FFFFFFF);
    m_uUnsignedInt = g_xNetMsgTestRandomiser.GetIntU(0u, 0x7FFFFFFF) + g_xNetMsgTestRandomiser.GetIntU(1u, 0x7FFFFFFF);
    m_fFloat = GetRandomFloat();
    m_xVector2.x = GetRandomFloat();
    m_xVector2.y = GetRandomFloat();
    m_xVector3.x = GetRandomFloat();
    m_xVector3.y = GetRandomFloat();
    m_xVector3.z = GetRandomFloat();
    m_xEuler3.x = GetRandomAngle();
    m_xEuler3.y = GetRandomAngle();
    m_xEuler3.z = GetRandomAngle();
    m_xQuat.FromEuler(m_xEuler3);
    m_xQuat.x = FixupFloatForCrossPlatformComparison(m_xQuat.x);
    m_xQuat.y = FixupFloatForCrossPlatformComparison(m_xQuat.y);
    m_xQuat.z = FixupFloatForCrossPlatformComparison(m_xQuat.z);
    m_xQuat.w = FixupFloatForCrossPlatformComparison(m_xQuat.w);
    m_uInt27bits = GetRandomUnsignedWithBits(27u);
    m_uInt0to4 = g_xNetMsgTestRandomiser.GetIntU(0u, 4u);
    m_bBoolAs1bit = GetRandomBool();
    m_uCUAllFlags = 0u;
    m_bIsControlledByAnyPlayer = GetRandomBool();
    m_bDamaged = GetRandomBool();
    m_bCloaked = GetRandomBool();
    m_bTargeted = GetRandomBool();
    m_bRemoteControllingVehicle = GetRandomBool();
    m_bLocalShieldActive = GetRandomBool();
    m_bCorpseAlphaOut = GetRandomBool();
    m_bOnGamescene = GetRandomBool();
    m_bShowHeroFX = GetRandomBool();
    m_bHero = GetRandomBool();
    m_bIsIndoors = GetRandomBool();
    m_bClientPosAndOriTimeValid = GetRandomBool();
    m_uBF3PhysicalFlags = 0u;
    m_bActive = GetRandomBool();
    m_bForceTargetFoot = GetRandomBool();
    m_bForceTargetVehicle = GetRandomBool();
    m_bForceTargetIonStrike = GetRandomBool();
    m_bTargetable = GetRandomBool();
    m_uComplexBitfield1 = 0u;
    m_u2bitsCB1 = GetRandomUnsignedWithBits(2);
    m_u7bitsCB1 = GetRandomUnsignedWithBits(7);
    m_u1bitCB1A = GetRandomUnsignedWithBits(1);
    m_u13bitsCB1 = GetRandomUnsignedWithBits(13);
    m_u1bitCB1B = GetRandomUnsignedWithBits(1);
    m_u8bitsCB1 = GetRandomUnsignedWithBits(8);
    m_uComplexBitfield2 = 0u;
    m_u2bitsCB2 = GetRandomUnsignedWithBits(2);
    m_u7bitsCB2 = GetRandomUnsignedWithBits(7);
    m_u1bitCB2A = GetRandomUnsignedWithBits(1);
    m_u13bitsCB2 = GetRandomUnsignedWithBits(13);
    m_u1bitCB2B = GetRandomUnsignedWithBits(1);
    m_u8bitsCB2 = GetRandomUnsignedWithBits(8);
    uNameLength = g_xNetMsgTestRandomiser.GetIntU(0u, 31u);
    u = 0u;
    for (; u < uNameLength; u = u + 1) {
        m_awcName32[u] = static_cast<wchar_t>(g_xNetMsgTestRandomiser.GetIntU(0u, 25u) + 65);
        m_awcName32Pad1[u] = static_cast<wchar_t>(g_xNetMsgTestRandomiser.GetIntU(0u, 25u) + 65);
        m_awcName32Pad2[u] = static_cast<wchar_t>(g_xNetMsgTestRandomiser.GetIntU(0u, 25u) + 65);
    }
    m_awcName32[uNameLength] = 0;
    m_awcName32Pad1[uNameLength] = 0;
    m_awcName32Pad2[uNameLength] = 0;
    m_uGuid = g_xNetMsgTestRandomiser.GetIntU(0u, 0x30D40);
    m_uContainerUniqueID = GetRandomContainerUniqueID();
}

// match: 0x0105FAC0
// Asura_NetMsg_TestClass::ChangeAllFields
void Asura_NetMsg_TestClass::ChangeAllFields()
{

    Asura_NetMsg_TestClass xOther(*this);
    m_cSignedChar = static_cast<char>(g_xNetMsgTestRandomiser.GetInt(-128, 127));
    // unrec +0x005E: je 0x105fafc
    m_ucUnsignedChar = static_cast<unsigned char>(g_xNetMsgTestRandomiser.GetIntU(0u, 255u));
    // unrec +0x0087: je 0x105fb20
    m_sSignedShort = static_cast<short>(g_xNetMsgTestRandomiser.GetInt(-32768, 32767));
    // unrec +0x00B4: je 0x105fb49
    m_usUnsignedShort = static_cast<unsigned short>(g_xNetMsgTestRandomiser.GetIntU(0u, 65535u));
    // unrec +0x00DE: je 0x105fb76
    m_iSignedInt = g_xNetMsgTestRandomiser.GetInt(0x80000001, 0x7FFFFFFF);
    // unrec +0x0106: je 0x105fba0
    m_uUnsignedInt = g_xNetMsgTestRandomiser.GetIntU(0u, 0x7FFFFFFF) + g_xNetMsgTestRandomiser.GetIntU(1u, 0x7FFFFFFF);
    // unrec +0x0140: je 0x105fbc8
    m_fFloat = GetRandomAngle();
    // unrec +0x0160: jnp 0x105fc02
    m_xVector2.x = GetRandomFloat();
    // unrec +0x0180: jnp 0x105fc22
    m_xVector2.y = GetRandomFloat();
    // unrec +0x01A0: jnp 0x105fc42
    m_xVector3.x = GetRandomFloat();
    // unrec +0x01C0: jnp 0x105fc62
    m_xVector3.y = GetRandomFloat();
    // unrec +0x01E0: jnp 0x105fc82
    m_xVector3.z = GetRandomFloat();
    // unrec +0x0200: jnp 0x105fca2
    m_xEuler3.x = GetRandomAngle();
    // unrec +0x0220: jnp 0x105fcc2
    m_xEuler3.y = GetRandomAngle();
    // unrec +0x0240: jnp 0x105fce2
    m_xEuler3.z = GetRandomAngle();
    // unrec +0x0260: jnp 0x105fd02
    m_xQuat.FromEuler(m_xEuler3);
    m_uInt27bits = GetRandomUnsignedWithBits(27u);
    // unrec +0x0290: je 0x105fd34
    m_uInt0to4 = g_xNetMsgTestRandomiser.GetIntU(0u, 4u);
    // unrec +0x02B2: je 0x105fd52
    m_bBoolAs1bit = GetRandomBool();
    // unrec +0x02CF: je 0x105fd74
    m_bIsControlledByAnyPlayer = !m_bIsControlledByAnyPlayer;
    m_bDamaged = !m_bDamaged;
    m_bCloaked = !m_bCloaked;
    m_bTargeted = !m_bTargeted;
    m_bRemoteControllingVehicle = !m_bRemoteControllingVehicle;
    m_bLocalShieldActive = !m_bLocalShieldActive;
    m_bCorpseAlphaOut = !m_bCorpseAlphaOut;
    m_bOnGamescene = !m_bOnGamescene;
    m_bShowHeroFX = !m_bShowHeroFX;
    m_bHero = !m_bHero;
    m_bIsIndoors = !m_bIsIndoors;
    m_bClientPosAndOriTimeValid = !m_bClientPosAndOriTimeValid;
    m_bActive = !m_bActive;
    m_bForceTargetFoot = !m_bForceTargetFoot;
    m_bForceTargetVehicle = !m_bForceTargetVehicle;
    m_bForceTargetIonStrike = !m_bForceTargetIonStrike;
    m_bTargetable = !m_bTargetable;
    m_u2bitsCB1 = GetRandomUnsignedWithBits(2);
    // unrec +0x05D3: je 0x1060055
    m_u7bitsCB1 = GetRandomUnsignedWithBits(7);
    // unrec +0x061F: je 0x1060095
    m_u1bitCB1A = GetRandomUnsignedWithBits(1);
    // unrec +0x066B: je 0x10600e1
    m_u13bitsCB1 = GetRandomUnsignedWithBits(13);
    // unrec +0x06BF: je 0x106012d
    m_u1bitCB1B = GetRandomUnsignedWithBits(1);
    // unrec +0x070B: je 0x1060181
    m_u8bitsCB1 = GetRandomUnsignedWithBits(8);
    // unrec +0x075F: je 0x10601cd
    m_u2bitsCB2 = GetRandomUnsignedWithBits(2);
    // unrec +0x079F: je 0x1060221
    m_u7bitsCB2 = GetRandomUnsignedWithBits(7);
    // unrec +0x07EB: je 0x1060261
    m_u1bitCB2A = GetRandomUnsignedWithBits(1);
    // unrec +0x0837: je 0x10602ad
    m_u13bitsCB2 = GetRandomUnsignedWithBits(13);
    // unrec +0x088B: je 0x10602f9
    m_u1bitCB2B = GetRandomUnsignedWithBits(1);
    // unrec +0x08D7: je 0x106034d
    m_u8bitsCB2 = GetRandomUnsignedWithBits(8);
    // unrec +0x092B: je 0x1060399
    if (m_awcName32[0]) {
        m_awcName32[0] = 0;
    } else {
        m_awcName32[0] = 65;
        m_awcName32[1] = 0;
    }
    if (m_awcName32Pad1[0]) {
        m_awcName32Pad1[0] = 0;
    } else {
        m_awcName32Pad1[0] = 65;
        m_awcName32Pad1[1] = 0;
    }
    if (m_awcName32Pad2[0]) {
        m_awcName32Pad2[0] = 0;
    } else {
        m_awcName32Pad2[0] = 65;
        m_awcName32Pad2[1] = 0;
    }
    m_uGuid = g_xNetMsgTestRandomiser.GetIntU(0u, 0x30D40);
    // unrec +0x09EC: je 0x1060486
    m_uContainerUniqueID = GetRandomContainerUniqueID();
    // unrec +0x0A08: je 0x10604ae
}

// match: 0x01060EE0
// Asura_NetMsg_TestClass_Approximations::SetTestData
void Asura_NetMsg_TestClass_Approximations::SetTestData()
{
    GetRandomCompressedPosition(m_xCompressedVector3);
    m_fCompressedFloat4bits = GetRandomFloatZeroToOne();
    m_fCompressedFloat17bits = GetRandomFloatZeroToOne();
    GetRandomCompressedQuat(m_xCompressedQuat);
    Asura_Euler_3 xUpright(0.0f, m_fCompressedFloat17bits, 0.0f);
    m_xUprightQuat.FromEuler(xUpright);
    if (!g_xNetMsgTestRandomiser.GetIntU(0u, 50u)) {
        m_xCompressedPositionOrZero.Zero();
        m_xCompressedQuatOrIdentity.Identity();
        return;
    }
    GetRandomCompressedPosition(m_xCompressedPositionOrZero);
    GetRandomCompressedQuat(m_xCompressedQuatOrIdentity);
}

// match: 0x010611E0
// Asura_NetMsg_TestClass_Approximations::ChangeAllFields
void Asura_NetMsg_TestClass_Approximations::ChangeAllFields()
{

    static unsigned char ucIgnore;
    Asura_NetMsg_TestClass_Approximations xOther(*this);
    GetRandomCompressedPosition(m_xCompressedVector3);
    // unrec +0x0056: jne 0x106120f
    ASURA_ASSERT(fAPPROX_FLOAT_4BIT_THRESHOLD * 2.f < 1.0f, "invalid threshold");
    m_fCompressedFloat4bits = GetRandomFloatZeroToOne();
    // unrec +0x00EF: jae 0x1061299
    ASURA_ASSERT(fAPPROX_FLOAT_17BIT_THRESHOLD * 2.f < 1.0f, "invalid threshold");
    m_fCompressedFloat17bits = GetRandomFloatZeroToOne();
    // unrec +0x0188: jae 0x1061332
    GetRandomCompressedQuat(m_xCompressedQuat);
    // unrec +0x01B9: call 0xb10623
    // unrec +0x01BE: movzx ecx, al
    // unrec +0x01C1: test ecx, ecx
    // unrec +0x01C3: jne 0x106136a
    Asura_Euler_3 xUpright;
    xUpright.x = 0.0f;
    xUpright.y = GetRandomAngle();
    xUpright.z = 0.0f;
    m_xUprightQuat.FromEuler(xUpright);
    // unrec +0x021E: call 0xb10623
    // unrec +0x0223: movzx ecx, al
    // unrec +0x0226: test ecx, ecx
    // unrec +0x0228: jne 0x10613a5
    GetRandomCompressedPosition(m_xCompressedPositionOrZero);
    // unrec +0x024D: call 0xb1c581
    // unrec +0x0252: movzx ecx, al
    // unrec +0x0255: test ecx, ecx
    // unrec +0x0257: jne 0x106140a
    GetRandomCompressedQuat(m_xCompressedQuatOrIdentity);
    // unrec +0x0288: call 0xb10623
    // unrec +0x028D: movzx ecx, al
    // unrec +0x0290: test ecx, ecx
    // unrec +0x0292: jne 0x1061439
}

// vtable: 0x0197F1F8
class ExactTestsNetMsgTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
// match: 0x010656D0
    ExactTestsNetMsgTest() : PARENT("ExactTests: NetMsg") {} protected: virtual void PerformTest(); };
// data: 0x01BCD9D4
ExactTestsNetMsgTest ExactTestsNetMsgInstance;

// match: 0x010616A0
// ExactTestsNetMsgTest::PerformTest
void ExactTestsNetMsgTest::PerformTest()
{
    Asura_NetMsg_UpdateData xUpdateData;
    Asura_NetMsg_UpdateData *apxUpdateData[1] = { &xUpdateData };
    Asura_NetMsg_Recipients xRecipients(apxUpdateData, 1);

    Asura_NetMsg *pxNetMsg = Asura_NetMsg_TestClass::RegisterFields(0, 2);

    Asura_NetMsg_TestClass xData;
    Asura_NetMsg_TestClass xCompareData;

    for (unsigned int uNumTests = 0; uNumTests < 1000; ++uNumTests)
    {

        xUpdateData.ResetBitPacker();
        xData.SetTestData();
        pxNetMsg->PackWholeMessage(&xData, xRecipients);


        unsigned int uDataSize = 0;
        const void *pData = NULL;
        xUpdateData.GetUnpackData(uDataSize, pData);
        Asura_BitUnpacker xUnpacker(pData, uDataSize);
        pxNetMsg->UnpackWholeMessage(&xCompareData, xUnpacker);


        ASURA_UNITTEST_CHECK(!Asura_Mem::Compare(&xData, &xCompareData, sizeof(xData)));



        for (unsigned int uField = 0; uField < pxNetMsg->GetNumFields(); ++uField)
        {
            const Asura_NetMsg_Field &xField = pxNetMsg->GetField(uField);
            const unsigned char *pucCurrentValue = reinterpret_cast<const unsigned char *>(&xData) + xField.m_usByteOffset;
            unsigned char *pucCompareValue = reinterpret_cast<unsigned char *>(&xCompareData) + xField.m_usByteOffset;
            ASURA_UNITTEST_CHECK(!xField.HasChanged(pucCurrentValue, pucCompareValue, false));
        }


        xData.ChangeAllFields();


        for (unsigned int uField = 0; uField < pxNetMsg->GetNumFields(); ++uField)
        {
            const Asura_NetMsg_Field &xField = pxNetMsg->GetField(uField);
            const unsigned char *pucCurrentValue = reinterpret_cast<const unsigned char *>(&xData) + xField.m_usByteOffset;
            unsigned char *pucCompareValue = reinterpret_cast<unsigned char *>(&xCompareData) + xField.m_usByteOffset;
            ASURA_UNITTEST_CHECK(xField.HasChanged(pucCurrentValue, pucCompareValue, false));

            if (xField.HasChanged(pucCurrentValue, pucCompareValue, true))
            {
                ASURA_UNITTEST_CHECK(!xField.HasChanged(pucCurrentValue, pucCompareValue, false));

            }
        }
    }
    delete pxNetMsg;
}

// vtable: 0x0197F21C
class ApproximationsNetMsgTest : public Asura_UnitTest_Test { typedef Asura_UnitTest_Test PARENT; public:
// match: 0x01065820
    ApproximationsNetMsgTest() : PARENT("Approximations: NetMsg") {} protected: virtual void PerformTest(); };
// data: 0x01BCD9EC
ApproximationsNetMsgTest ApproximationsNetMsgInstance;

// match: 0x01061DF0
// ApproximationsNetMsgTest::PerformTest
void ApproximationsNetMsgTest::PerformTest()
{
    Asura_NetMsg_UpdateData xUpdateData;
    Asura_NetMsg_UpdateData *apxUpdateData[1] = { &xUpdateData };
    Asura_NetMsg_Recipients xRecipients(apxUpdateData, 1);

    Asura_NetMsg *pxNetMsg = Asura_NetMsg_TestClass_Approximations::RegisterFields(0, 2);

    Asura_NetMsg_TestClass_Approximations xData;
    Asura_NetMsg_TestClass_Approximations xCompareData;

    for (unsigned int uNumTests = 0; uNumTests < 1000; ++uNumTests)
    {

        xUpdateData.ResetBitPacker();
        xData.SetTestData();
        pxNetMsg->PackWholeMessage(&xData, xRecipients);


        unsigned int uDataSize = 0;
        const void *pData = NULL;
        xUpdateData.GetUnpackData(uDataSize, pData);
        Asura_BitUnpacker xUnpacker(pData, uDataSize);
        pxNetMsg->UnpackWholeMessage(&xCompareData, xUnpacker);



        for (unsigned int uField = 0; uField < pxNetMsg->GetNumFields(); ++uField)
        {
            const Asura_NetMsg_Field &xField = pxNetMsg->GetField(uField);
            const unsigned char *pucCurrentValue = reinterpret_cast<const unsigned char *>(&xData) + xField.m_usByteOffset;
            unsigned char *pucCompareValue = reinterpret_cast<unsigned char *>(&xCompareData) + xField.m_usByteOffset;
            ASURA_UNITTEST_CHECK(!xField.HasChanged(pucCurrentValue, pucCompareValue, false));
        }


        xData.ChangeAllFields();


        for (unsigned int uField = 0; uField < pxNetMsg->GetNumFields(); ++uField)
        {
            const Asura_NetMsg_Field &xField = pxNetMsg->GetField(uField);
            const unsigned char *pucCurrentValue = reinterpret_cast<const unsigned char *>(&xData) + xField.m_usByteOffset;
            unsigned char *pucCompareValue = reinterpret_cast<unsigned char *>(&xCompareData) + xField.m_usByteOffset;
            ASURA_UNITTEST_CHECK(xField.HasChanged(pucCurrentValue, pucCompareValue, false));

            if (xField.HasChanged(pucCurrentValue, pucCompareValue, true))
            {
                ASURA_UNITTEST_CHECK(!xField.HasChanged(pucCurrentValue, pucCompareValue, false));

            }
        }
    }
    delete pxNetMsg;
}

// match: 0x01062470
// Asura_NetMsg_System::SendTestData
void Asura_NetMsg_System::SendTestData()
{
    Asura_NetMsg_UpdateData xUpdateData;
    Asura_NetMsg_UpdateData *apxUpdateData[1] = { &xUpdateData };
    Asura_NetMsg_Recipients xRecipients(apxUpdateData, 1);
    Asura_NetMsg *pxNetMsg = Asura_NetMsg_TestClass::RegisterFields(0, 2);
    int iLow;
    int iHigh;
    unsigned int uSendSize;
    const void *pSendData;


    Asura_NetMsg_TestClass xData;
    Asura_NetMsg_TestClass xCompareData;
    g_xNetMsgTestRandomiser.GetCurrentState(iLow, iHigh);
    xUpdateData.AddBits(iLow, 32u);
    xUpdateData.AddBits(iHigh, 32u);
    xData.SetTestData();
    pxNetMsg->PackWholeMessage(&xData, xRecipients);
    uSendSize = 0u;
    pSendData = NULL;
    xUpdateData.GetUnpackData(uSendSize, pSendData);
    Asura_NetTransport_System::BroadcastTestNetMsg(pSendData, uSendSize);
    g_xNetMsgTestRandomiser.SetCurrentState(iLow, iHigh);
    xCompareData.SetTestData();
    ASURA_ASSERT(!Asura_Mem::Compare(&xData, &xCompareData, sizeof(xData)), "netmsg data sent over network will not match");
    delete pxNetMsg;


}

// match: 0x010628A0
// Asura_NetMsg_System::ProcessTestData
void Asura_NetMsg_System::ProcessTestData(const void *pData, unsigned int uDataSize)
{
    unsigned int uHigh;
    unsigned int uLow;
    int iHigh;
    Asura_NetMsg *pxNetMsg;
    int iLow;
    pxNetMsg = Asura_NetMsg_TestClass::RegisterFields(0, 2);
    Asura_NetMsg_TestClass xData;
    Asura_NetMsg_TestClass xCompareData;
    Asura_BitUnpacker xUnpacker(pData, uDataSize);
    uLow = xUnpacker.Unpack(32u);
    uHigh = xUnpacker.Unpack(32u);
    pxNetMsg->UnpackWholeMessage(&xData, xUnpacker);
    iLow = uLow;
    iHigh = uHigh;
    g_xNetMsgTestRandomiser.SetCurrentState(iLow, iHigh);
    xCompareData.SetTestData();
    ASURA_ASSERT(!Asura_Mem::Compare(&xData, &xCompareData, sizeof(xData)), "netmsg data sent over network doesn't match");
    delete pxNetMsg;


}
