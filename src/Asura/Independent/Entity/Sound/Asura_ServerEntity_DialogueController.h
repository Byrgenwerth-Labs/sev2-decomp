#pragma once

#include "Collections/Deprecated/Asura_HeapArray.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Sound/Asura_Dialogue.h"
class Asura_Dialogue_CharacterMapping;
class Asura_Dialogue_Event;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;

// pdbx: 0x1C9C4, 16 bytes
struct Asura_DialogueController_Line {
    enum {
        DIALOGUE_CTRL_LINE_CHUNK_VERSION = 3,
    };
    /* 0x0000 */ unsigned int m_uDialogueLine;
    /* 0x0004 */ float m_fDelay;
    /* 0x0008 */ Asura_Entity_StaticMessageBlock m_xStartMsgBlock;
    /* 0x000A */ Asura_Entity_StaticMessageBlock m_xEndMsgBlock;
    /* 0x000C */ unsigned char m_ucWeight;
    /* 0x000D */ bool m_bActive;
    /* 0x000E */ bool m_bPlayNext;
    /* 0x000F */ bool m_bIsValid;
    void SetDefaults(unsigned int);
































    // match: 0x00E61350
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const
    {
        int iVersion = DIALOGUE_CTRL_LINE_CHUNK_VERSION;

        xStream << iVersion;

        xStream << m_uDialogueLine;
        m_xStartMsgBlock.WriteToChunkStream(xStream);
        m_xEndMsgBlock.WriteToChunkStream(xStream);
        xStream << m_ucWeight;
        xStream << m_bActive;
        xStream << m_bPlayNext;
        xStream << m_fDelay;
    }
    // match: 0x00E618B0
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream)
    {
        int iVersion;

        xStream >> iVersion;

        ASURA_ASSERT(iVersion <= DIALOGUE_CTRL_LINE_CHUNK_VERSION, "Unknown dialogue controller line chunk, you probably need new code");

        xStream >> m_uDialogueLine;
        m_xStartMsgBlock.ReadFromChunkStream(xStream, iVersion < 3);
        m_xEndMsgBlock.ReadFromChunkStream(xStream, iVersion < 3);
        xStream >> m_ucWeight;
        xStream >> m_bActive;
        xStream >> m_bPlayNext;

        if (iVersion >= 2) {

            xStream >> m_fDelay;
        }
    }
};

// guess: Asura_Msg_Dialogue_PlayLine_Controller: read by 2 modules; narrowest common header (6 readers)
// pdbx: 0x1CA37, 24 bytes
class Asura_Msg_Dialogue_PlayLine_Controller {
public:
    /* 0x0000 */ unsigned int m_uLineID;
    /* 0x0004 */ unsigned int m_uSpeaker;
    /* 0x0008 */ unsigned char m_ucPriority;
    /* 0x000C */ unsigned int m_uHandlerID;
    /* 0x0010 */ unsigned int m_uTemplate;
    /* 0x0014 */ int m_iNotifyFinishedMessageData;
};

// guess: Asura_Msg_Dialogue_StopLine_Controller: read by 2 modules; narrowest common header (6 readers)
// pdbx: 0x1CA3D, 8 bytes
class Asura_Msg_Dialogue_StopLine_Controller {
public:
    /* 0x0000 */ unsigned int m_uLineID;
    /* 0x0004 */ unsigned int m_uHandlerID;
};

// guess: Asura_ServerEntity_DialogueController: out-of-line functions in Asura_ServerEntity_DialogueController.cpp (19)
// vtable: 0x01955378
class Asura_ServerEntity_DialogueController : public Asura_ServerEntity_Activatable {
public:
    enum CONTROLLER_STATE {
        STATE_NOT_PLAYING = 1,
        STATE_WAITING_TO_PLAY = 2,
        STATE_PLAYING = 3,
        NUM_STATES = 4,
    };
    Asura_ServerEntity_DialogueController(unsigned short usClassification);
    Asura_ServerEntity_DialogueController(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_DialogueController();
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    void ValidateLines();
    static Asura_ServerEntity_DialogueController *FindEntity(unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_DialogueController> *GetList();
protected:
    virtual void OnTrigger();
    virtual bool IsTriggered(); // vtable +0x90
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual unsigned int GetNumMappings() const; // vtable +0x94
    virtual void PlayNextLine(); // vtable +0x98
    virtual void PlayLine(const int iLineIndex, bool bPlaySingleLine); // vtable +0x9C
    virtual int GetNextLineToPlay(); // vtable +0xA0
    virtual void BuildCDRandomList(); // vtable +0xA4
    virtual void Update();
    virtual void CheckSendFinalMessages(); // vtable +0xA8
public:
protected:
    /* 0x0028 */ Asura_HeapArray<Asura_Dialogue_CharacterMapping> m_xMappings;
    /* 0x0030 */ bool m_bDeactivateLinesOnUse;
    /* 0x0031 */ bool m_bUseRandomDelay;
    /* 0x0034 */ float m_fMinRandomDelay;
    /* 0x0038 */ float m_fMaxRandomDelay;
    /* 0x003C */ Asura_HeapArray<Asura_DialogueController_Line> m_xLines;
    /* 0x0044 */ unsigned int m_uEventHash;
    /* 0x0048 */ const Asura_Dialogue_Event *m_pxEvent;
    /* 0x004C */ int m_iLastPlayed;
    /* 0x0050 */ float m_fDelayTimer;
    /* 0x0054 */ Asura_ServerEntity_DialogueController::CONTROLLER_STATE m_eState;
    /* 0x0058 */ int *m_piCDRandomList;
    /* 0x005C */ int m_iCDRandomListSize;
    /* 0x0060 */ int m_iLastCDRandomPlayed;
    /* 0x0064 */ bool m_bShouldApplyPlayProbability;
    /* 0x0068 */ float m_fLastPlayTime;
private:
    void Constructor();
public:
    typedef Asura_ServerEntity_Activatable PARENT;
private:
    static Asura_Hashed_List<Asura_ServerEntity_DialogueController> s_xList;
};
