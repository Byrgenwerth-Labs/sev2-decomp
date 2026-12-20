#pragma once

template <typename T> class Asura_Collection_Vector;
class Asura_Message;

// guess: Sniper2_MessageBuffer: out-of-line functions in Sniper2_MessageBuffer.cpp (9)
// pdbx: 0x2376F, 1 bytes
class Sniper2_MessageBuffer {
public:
    struct BufferedMessage {
        /* 0x0000 */ Asura_Message *m_pxMessage;
        /* 0x0004 */ float m_fDelay;
        /* 0x0008 */ unsigned int m_uPathIndex;
        /* 0x000C */ unsigned int m_uTicket;
    };
    static void Initialise();
    static void Shutdown();
    static void Update();
    static void Send(Asura_Message *pxMsg, float fDelay, unsigned int uPathIndex);
    static void TriggerMessagesForPath(unsigned int uCompletedPathIndex, unsigned int uShotTicket);
    static unsigned int TakeShotTicket();
    static void OnPathRemoved(unsigned int uPathIndex, unsigned int uShotTicket);
    static void RemoveMessage(unsigned short usMsgID, unsigned int uShotTicket, unsigned int uPathIndex);
    static void TriggerLocalOnlyBulletcamInitialMessages(unsigned int uShotTicket);
    typedef Asura_Collection_Vector<Sniper2_MessageBuffer::BufferedMessage> MessageBuffer;
private:
    static Asura_Collection_Vector<Sniper2_MessageBuffer::BufferedMessage> s_xMessageBuffer;
    static unsigned int s_uCurrentShotTicket;
    static bool s_bInitialised;
};
