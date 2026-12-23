#include "Network/Asura_ReliableSocket.h"
#include "Network/Asura_NetSocket.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Network/Asura_NetDebug.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Collections/Asura_Collection_Map.h"
#include "Core/Asura_Timers.h"

// data: 0x01A2F4C8
unsigned int Asura_ReliableConnectionID::s_uGenerator = 1;
// data: 0x01A2F4CC
unsigned int Asura_ReliableSocket_Info::s_uTimeBetweenUpdates = 1000;
// data: 0x01BCEBDC
unsigned int Asura_ReliableSocket_Info::s_uLastUpdateTimestamp = 0;
// data: 0x01A2F4D0
const char *szLOOPBACK_ADDRESS = "127.0.0.1";

// data: 0x01BCEBD8
static bool g_bUnitTestActive = false;

static void DoUnitTest(Asura_ReliableSocket_Client &xClientConnection, Asura_ReliableSocket_Listener &xListener);






















// match: 0x01080240
void Asura_ReliableSocket_UnitTest()
{
    if (Asura_PC_Steamworks::IsInUse())
        return;

    g_bUnitTestActive = true;

    Asura_ReliableSocket_Client *pxClientSocket = Asura_ReliableSocket_Client::Create(false);
    Asura_ReliableSocket_Listener *pxListenerSocket = Asura_ReliableSocket_Listener::Create(true);





    ASURA_ASSERT(pxClientSocket && pxListenerSocket, "Unit test failed: could not create socket(s)");
    if (pxClientSocket != NULL && pxListenerSocket != NULL) {
        DoUnitTest(*pxClientSocket, *pxListenerSocket);
    }
    delete pxClientSocket;
    delete pxListenerSocket;
    g_bUnitTestActive = false;
}



// match: 0x01080480
Asura_ReliableSocket_Client *Asura_ReliableSocket_Client::Create(bool bForceTCP)
{
    return Asura_NetworkUtilities::CreateReliableClientSocket(bForceTCP);
}





// match: 0x010804D0
bool Asura_ReliableSocket_Listener::PrintConnectionDetails(Asura_ReliableConnectionID /*xConnectionID*/, wchar_t * /*wszBuffer*/, const unsigned int /*uBufferSize*/) const
{
    return false;
}

// match: 0x01080510
Asura_ReliableSocket_Listener *Asura_ReliableSocket_Listener::Create(bool bEnableAuthentication)
{
    return Asura_NetworkUtilities::CreateReliableListenerSocket(bEnableAuthentication);
}




// data: 0x01BCEC04
Asura_Collection_Map<Asura_NetAddress,Asura_ReliableSocket_Info::Machine> Asura_ReliableSocket_Info::s_xMachines(Asura_ReliableSocket_Info::iMAX_MACHINES_TO_LOG);

// data: 0x01BCEC20
Asura_ReliableSocket_Info::Data Asura_ReliableSocket_Info::s_axTotalData[2];

// match: 0x01080560
void Asura_ReliableSocket_Info::SetTimeBetweenUpdates(unsigned int uTime)
{
    if (uTime > 0) {
        s_uTimeBetweenUpdates = uTime;
    }
}


// match: 0x010805A0
bool Asura_ReliableSocket_Info::CheckDirection(Asura_ReliableSocket_Info::DIRECTION eDirection)
{
    if (eDirection >= NUM_DIRECTIONS) {

        ASURA_ASSERTF(false, "Invalid Direction %d", eDirection);
        return false;
    }
    return true;
}

// match: 0x01080670
void Asura_ReliableSocket_Info::RecordMessageDetails(unsigned int usMsgID, unsigned short usSize, Asura_ReliableSocket_Info::DIRECTION eDirection)
{
    if (CheckDirection(eDirection) && !g_bUnitTestActive) {
        Asura_NetDebug::RecordMessageInfo(usMsgID, 0, usSize, false, true, ASURA_NETDEBUG_MESSAGE_TCP, (eDirection == DIRECTION_SEND) ? ASURA_NETDEBUG_MESSAGE_SEND : ASURA_NETDEBUG_MESSAGE_RECV);
    }
}







// match: 0x01080700
void Asura_ReliableSocket_Info::RecordData(const Asura_NetAddress &xDestination, unsigned int uSize, Asura_ReliableSocket_Info::DIRECTION eDirection)
{
    if (CheckDirection(eDirection) && !g_bUnitTestActive) {
        s_axTotalData[eDirection].RecordData(uSize);
        Collection_Map_Machine::Iterator xIt = s_xMachines.FindIterator(xDestination);
        if (xIt.IsValid()) {
            Machine &xMachine = xIt.GetData();
            xMachine.RecordData(uSize, eDirection);
        } else {





            ASURA_ASSERT(false, "Machine receiving data without being registered");
        }
    }
}
// match: 0x01080990
void Asura_ReliableSocket_Info::Update()
{
    const unsigned int uCurrentTime = Asura_Timers::GetMSecsSinceStart_Continuous();

    if (s_uLastUpdateTimestamp + s_uTimeBetweenUpdates < uCurrentTime) {

        const float fTimePeriod = (uCurrentTime - s_uLastUpdateTimestamp) / 1000.0f;

        Collection_Map_Machine::Iterator xIt = s_xMachines.BeginIteration();
        for (; !xIt.IsDone(); xIt.Next()) {

            Machine &xMachine = xIt.GetData();
            xMachine.Update(fTimePeriod);
        }

        for (int i = 0; i < NUM_DIRECTIONS; ++i) {

            s_axTotalData[i].Update(fTimePeriod);
        }

        s_uLastUpdateTimestamp = uCurrentTime;
    }
}
// match: 0x01080CD0
void Asura_ReliableSocket_Info::RegisterMachine(const Asura_NetAddress &xDestination)
{
    if (!g_bUnitTestActive) {
        Collection_Map_Machine::Iterator xIt = s_xMachines.FindIterator(xDestination);
        if (xIt.IsValid()) {
            Machine &xMachine = xIt.GetData();
            ++xMachine.m_cReferenceCount;
        } else {
            Machine xMachine;




            ASURA_ASSERT(xMachine.m_cReferenceCount == 1, "");
            s_xMachines.Insert(xDestination, xMachine);
        }
    }
}
// match: 0x01080F10
void Asura_ReliableSocket_Info::UnregisterMachine(const Asura_NetAddress &xDestination)
{
    if (!g_bUnitTestActive) {
        Collection_Map_Machine::Iterator xIt = s_xMachines.FindIterator(xDestination);
        if (xIt.IsValid()) {
            Machine &xMachine = xIt.GetData();
            --xMachine.m_cReferenceCount;
            if (xMachine.m_cReferenceCount <= 0) {


                ASURA_ASSERTF(xMachine.m_cReferenceCount == 0, "Reference count became negative (%d)", xMachine.m_cReferenceCount);
                bool bResult = s_xMachines.Erase(xIt);



                ASURA_ASSERT(bResult, "Couldn't erase machine");
            }
        } else {


            ASURA_ASSERT(false, "Trying to unregister machine which is not registered");
        }
    }
}
enum ASURA_TCP_UNIT_TEST_STATE {
    TEST_STATE_VOID = 0,
    TEST_STATE_CONNECTING_1 = 1,
    TEST_STATE_SENDING_FROM_CLIENT_TO_SERVER = 2,
    TEST_STATE_SENDING_FROM_SERVER_TO_CLIENT = 3,
    TEST_STATE_SENDING_FROM_SERVER_TO_CLIENT_MULTIPLE = 4,
    TEST_STATE_BROADCASTING = 5,
    TEST_STATE_CLOSING_FROM_SERVER = 6,
    TEST_STATE_CONNECTING_2 = 7,
    TEST_STATE_CLOSING_FROM_CLIENT = 8,
    TEST_STATE_CLOSING_FROM_CLIENT_FINISH = 9,
    TEST_STATE_CONNECTING_3 = 10,
    TEST_STATE_CONNECTING_INVALID = 11,
    TEST_STATE_FINISHED = 12,
};

struct UnitTestConnectMessage {
    unsigned int m_uVersionNumber;
};

static const unsigned int uRS_UNITTEST_NUM_MESSAGES = 8;
// data: 0x019866D0
static const unsigned short ausTCP_UNITTEST_MESSAGE_SIZE[uRS_UNITTEST_NUM_MESSAGES] = {
    1024, 512, 1024, 341, 1, 511, 512, 512
};
// data: 0x01A2F4D4
static unsigned int dbg_uTimeoutMSecs = 10000;
// data: 0x01A2F4D8
static unsigned short dbg_usUnittestMessageID = 0xD0D0;
// data: 0x01A2F4DC
static unsigned int dbg_uVersionNumber = 0xFADEDBEE;
// data: 0x01BCEC38
static Asura_NetPort dbg_xRS_UnitTest_Port(0);
// data: 0x01BCE7D8
static char g_acRandomBuffer[1024];
// data: 0x01BCEBE4
static ASURA_TCP_UNIT_TEST_STATE g_eTestState = TEST_STATE_VOID;
// data: 0x01BCEBE8
static unsigned int g_uStateChangeTime = 0;
// data: 0x01BCEBEC
static unsigned int g_uNumMessagesReceived = 0;
// data: 0x01BCEBF0
static bool g_bConnectionRejected = false;
// data: 0x01BCEC3C
static Asura_ReliableConnectionID g_xConnectionID;
















// match: 0x01081150
void NextTestState()
{
    g_eTestState = static_cast<ASURA_TCP_UNIT_TEST_STATE>(g_eTestState + 1);
    g_uStateChangeTime = Asura_Timers::GetMSecsSinceStart_Continuous();
}
// match: 0x01081EA0
static void UnitTestHandleMessage(const Asura_ReliableConnectionID & /*xID*/, unsigned short usMsgID, unsigned short usMsgSize, const char *pcMsgBody)
{
    ASURA_ASSERT(dbg_usUnittestMessageID == usMsgID, "Unexpected message ID");
    ASURA_ASSERT(g_uNumMessagesReceived < uRS_UNITTEST_NUM_MESSAGES, "broken unit test");
    const unsigned int uBufferSize = ausTCP_UNITTEST_MESSAGE_SIZE[g_uNumMessagesReceived];
    ASURA_ASSERT(usMsgSize == uBufferSize, "Unexpected message size");
    for (unsigned int u = 0; u < uBufferSize; ++u) {

        ASURA_ASSERT(g_acRandomBuffer[u] == pcMsgBody[u], "Data has changed in transmission");
    }
    ++g_uNumMessagesReceived;
}
// match: 0x010820C0
static void UnitTestHandleMessageClient(unsigned short usMsgID, unsigned short usMsgSize, const char *pcMsgBody)
{
    ASURA_ASSERT(dbg_usUnittestMessageID == usMsgID, "Unexpected message ID");
    ASURA_ASSERT(g_uNumMessagesReceived < uRS_UNITTEST_NUM_MESSAGES, "broken unit test");
    const unsigned int uBufferSize = ausTCP_UNITTEST_MESSAGE_SIZE[g_uNumMessagesReceived];
    ASURA_ASSERT(usMsgSize == uBufferSize, "Unexpected message size");
    for (unsigned int u = 0; u < uBufferSize; ++u) {

        ASURA_ASSERT(g_acRandomBuffer[u] == pcMsgBody[u], "Data has changed in transmission");
    }
    ++g_uNumMessagesReceived;
}





// match: 0x010822E0
static int UnitTestConnectCallback(const Asura_ReliableConnectionID &xID, unsigned short usConnectDataSize, const char *pcConnectData)
{
    ASURA_ASSERT(usConnectDataSize == sizeof(UnitTestConnectMessage), "Unexpected message size");
    const UnitTestConnectMessage *pxMessage = static_cast<const UnitTestConnectMessage *>(static_cast<const void *>(pcConnectData));
    if (dbg_uVersionNumber == pxMessage->m_uVersionNumber) {


        ASURA_ASSERT(!g_xConnectionID.IsValid() && xID.IsValid(), "unexpected connection ID");
        g_xConnectionID = xID;
        g_bConnectionRejected = false;
        return ASURA_RS_DISCONNECT_NOT_DISCONNECTED;
    } else {
        g_bConnectionRejected = true;
    }
    return ASURA_RS_DISCONNECT_REJECTED;
}



// match: 0x010824A0
static void UnitTestDisconnectCallback(const Asura_ReliableConnectionID &xID, ASURA_RELIABLE_SOCKET_DISCONNECT_REASON /*eReason*/)
{
    if (g_xConnectionID == xID) {
        g_xConnectionID.Invalidate();
    }
}

// match: 0x010825A0
static void TestConnect(Asura_ReliableSocket_Client &xConnection, unsigned int uVersionNumber, unsigned short usPort)
{
    UnitTestConnectMessage xMessage;
    xMessage.m_uVersionNumber = uVersionNumber;
    Asura_NetPort xPort(usPort);
    xConnection.Connect(Asura_NetworkUtilities::GetLoopbackAddress(), xPort, &xMessage, sizeof(xMessage));
}


// match: 0x010811B0
// stop: MATCH? only: bytes and relocation CRC agree, but one assert ucIgnore static it reads (0x01BCEC01) has no PDB name to check
static void DoUnitTest(Asura_ReliableSocket_Client &xClientConnection, Asura_ReliableSocket_Listener &xListener)
{
    xListener.SetCallback_Connection(UnitTestConnectCallback);
    xListener.SetCallback_Disconnection(UnitTestDisconnectCallback);
    xListener.SetCallback_Message(UnitTestHandleMessage);




    ASURA_ASSERT(!xListener.IsActive(), "IsActive() test failed");
    bool bListenOK = xListener.Listen(dbg_xRS_UnitTest_Port);
    if (!bListenOK) {
        return;
    }

    ASURA_ASSERT(xListener.IsActive(), "IsActive() test failed");
    const unsigned short usPort = xListener.GetListenPort();
    xClientConnection.SetCallback_Message(UnitTestHandleMessageClient);

    for (unsigned int u = 0; u < 1024; ++u) {
        unsigned int uHex0 = u & 0xF;
        unsigned int uHex1 = (u >> 4) & 0xF;
        g_acRandomBuffer[u] = static_cast<char>((uHex1 << 4) | uHex0);
    }

    g_eTestState = TEST_STATE_VOID;
    g_uStateChangeTime = Asura_Timers::GetMSecsSinceStart_Continuous();
    while (g_eTestState != TEST_STATE_FINISHED) {
        if (Asura_PC_Steamworks::IsSteamworksEnabled()) {
            Asura_PC_Steamworks::Update();
        }
        const unsigned int uCurrentTime = Asura_Timers::GetMSecsSinceStart_Continuous();
        const unsigned int uElapsedTime = uCurrentTime - g_uStateChangeTime;
        if (uElapsedTime > dbg_uTimeoutMSecs) {












            ASURA_ASSERT(0, "Unit Test failed: timed out waiting for it to complete");
            break;
        }
        xListener.Update();
        if (xClientConnection.IsActive()) {
            xClientConnection.Update();
        }
        switch (g_eTestState) {
        case TEST_STATE_VOID: {
            TestConnect(xClientConnection, dbg_uVersionNumber, usPort);
            NextTestState();
            break; }
        case TEST_STATE_CONNECTING_1: {
            if (xClientConnection.IsConnected() && xListener.GetNumConnections()) {
                xClientConnection.SendMessageA(dbg_usUnittestMessageID, 1024, g_acRandomBuffer);
                NextTestState();
            }
            break; }
        case TEST_STATE_SENDING_FROM_CLIENT_TO_SERVER: {
            if (g_uNumMessagesReceived == 1) {
                g_uNumMessagesReceived = 0;












                ASURA_ASSERT(g_xConnectionID.IsValid(), "unexpected connection ID");
                xListener.SendMessageA(g_xConnectionID, dbg_usUnittestMessageID, 1024, g_acRandomBuffer);
                NextTestState();
            }
            break; }
        case TEST_STATE_SENDING_FROM_SERVER_TO_CLIENT: {
            if (g_uNumMessagesReceived == 1) {
                g_uNumMessagesReceived = 0;
                for (unsigned int u = 0; u < uRS_UNITTEST_NUM_MESSAGES; ++u) {
                    unsigned short usBufferSize = ausTCP_UNITTEST_MESSAGE_SIZE[u];
                    xListener.SendMessageToAll(dbg_usUnittestMessageID, usBufferSize, g_acRandomBuffer);
                }
                NextTestState();
            }
            break; }
        case TEST_STATE_SENDING_FROM_SERVER_TO_CLIENT_MULTIPLE: {
            if (g_uNumMessagesReceived == uRS_UNITTEST_NUM_MESSAGES) {
                g_uNumMessagesReceived = 0;
                xListener.SendMessageToAll(dbg_usUnittestMessageID, 1024, g_acRandomBuffer);
                NextTestState();
            }
            break; }
        case TEST_STATE_BROADCASTING: {
            if (g_uNumMessagesReceived == 1) {
                g_uNumMessagesReceived = 0;
                xListener.Disconnect(g_xConnectionID, ASURA_RS_DISCONNECT_UNKNOWN);
                NextTestState();
            }
            break; }
        case TEST_STATE_CLOSING_FROM_SERVER: {
            if (!xClientConnection.IsActive() && !xListener.GetNumConnections()) {
                TestConnect(xClientConnection, dbg_uVersionNumber, usPort);
                NextTestState();
            }
            break; }
        case TEST_STATE_CONNECTING_2: {
            if (xClientConnection.IsConnected() && xListener.GetNumConnections()) {
                xClientConnection.Disconnect(false, ASURA_RS_DISCONNECT_UNKNOWN);
                NextTestState();
            }
            break; }
        case TEST_STATE_CLOSING_FROM_CLIENT: {
            if (!xClientConnection.IsActive() && !xListener.GetNumConnections()) {
                TestConnect(xClientConnection, dbg_uVersionNumber, usPort);
                NextTestState();
            }
            break; }
        case TEST_STATE_CLOSING_FROM_CLIENT_FINISH: {
            if (xClientConnection.IsConnected() && xListener.GetNumConnections()) {
                xClientConnection.Disconnect(false, ASURA_RS_DISCONNECT_UNKNOWN);
                NextTestState();
            }
            break; }
        case TEST_STATE_CONNECTING_3: {
            if (!xClientConnection.IsConnected() && !xListener.GetNumConnections()) {
                TestConnect(xClientConnection, dbg_uVersionNumber + 1, usPort);
                NextTestState();
            }
            break; }
        case TEST_STATE_CONNECTING_INVALID: {
            if (g_bConnectionRejected && !xListener.GetNumConnections() && !xClientConnection.IsConnected()) {
                NextTestState();
            }
            break; }
        default: {
            break; }
        }
    }







































    ASURA_ASSERT(!g_xConnectionID.IsValid(), "disconnection callback not called");

    if (xClientConnection.IsActive()) {
        xClientConnection.Disconnect(true, ASURA_RS_DISCONNECT_UNKNOWN);
    }



    ASURA_ASSERT(xListener.IsActive(), "IsActive() test failed");
    xListener.Close();
    ASURA_ASSERT(!xListener.IsActive(), "IsActive() test failed");
}
