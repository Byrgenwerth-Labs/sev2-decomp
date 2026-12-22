#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
class Asura_Dialog;
struct Asura_StaticMessage;

// pdbx: 0x239EC, 8 bytes
class Asura_Message_TriggerRewardEvent : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 1,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetEventHash(unsigned int uHash);
    unsigned int GetEventHash() const;
    // match: 0x0157E4E0
    void SetEventData(int iEventData) { m_iEventData = iEventData; }
    int GetEventData() const;
private:
    /* 0x0000 */ unsigned int m_uEventHash;
    /* 0x0004 */ int m_iEventData;
    static Asura_Message_TriggerRewardEvent *s_pxTriggerRewardEventMessage;
    static void SelectEvent();
    static void UpdateDialogName(Asura_Dialog *const, const wchar_t *const);
public:
};
































// match: 0x014D1E50
inline void Asura_Message_TriggerRewardEvent::SetEventHash(unsigned int uHash) { m_uEventHash = uHash; }
