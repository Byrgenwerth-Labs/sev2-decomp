#pragma once

#include "Collections/Deprecated/Asura_LinkList.h"
#include "Entity/Triggers/Asura_ClientEntity_Activatable.h"

class Asura_Chunk_Stream;
class Asura_Entity;
#include "Core/Asura_HashedList.h"
class Asura_Message;
class Asura_Message_FMVController_ClientCreate;
class Asura_VideoToTexture;
// vtable: 0x01963C00
// vtable: 0x01963C70
// pdbx: 0x1E42B, 88 bytes
class Asura_ClientEntity_FMVController : public Asura_ClientEntity_Activatable {
    friend class Asura_ServerEntity_FMVController;
public:
    typedef Asura_ClientEntity_Activatable PARENT;
    Asura_ClientEntity_FMVController(unsigned short usClassification, unsigned int uGuid);
private:
    Asura_ClientEntity_FMVController();
public:
    virtual ~Asura_ClientEntity_FMVController();
    static Asura_Entity *CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    // match: 0x00F387E0
    static Asura_ClientEntity_FMVController *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid); }
    static Asura_Hashed_List<Asura_ClientEntity_FMVController> *GetList();
protected:
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    void ProcessCreateMessage(const Asura_Message_FMVController_ClientCreate *pxData, float fTime);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void OnDestruction();
    virtual void Update();
    virtual void PostCreateInitialise();
    /* 0x000C */ Asura_String m_xFMVName;
    /* 0x0018 */ unsigned int m_uFlags;
    /* 0x001C */ bool m_bTriggered;
private:
    void Destroy();
    void DestroyFMVPlayer();
    void RecreateFMVPlayer();
    void SendFMVCompleteMessage();
    /* 0x0020 */ Asura_LinkList<unsigned int> m_xLinkedSpeakerGuids;
    /* 0x002C */ float m_fPlayedTime;
    /* 0x0030 */ unsigned int m_uMixerChannel;
    /* 0x0034 */ unsigned int m_uMixerPreset;
    /* 0x0038 */ Asura_VideoToTexture *m_pxVideoRenderer;
    static Asura_Hashed_List<Asura_ClientEntity_FMVController> s_xList;
};
