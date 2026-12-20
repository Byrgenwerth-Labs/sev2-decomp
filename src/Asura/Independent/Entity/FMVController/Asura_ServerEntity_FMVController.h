#pragma once

#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"

class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_Message;

// pdbx: 0x1E3CB, 100 bytes, vtable 0x019640A8
class Asura_ServerEntity_FMVController : public Asura_ServerEntity_Activatable {
    friend class Asura_Message_FMVController_ClientCreate;
    friend class Asura_ServerEntity_FMVSpeaker;
public:
    enum {
        CURRENT_CHUNK_VERSION = 3,
    };
    enum {
        MAX_LINKED_SPEAKERS = 8,
    };
    typedef Asura_ServerEntity_Activatable PARENT;
    Asura_ServerEntity_FMVController(unsigned short usClassification, unsigned int uGuid);
private:
    Asura_ServerEntity_FMVController();
public:
    virtual ~Asura_ServerEntity_FMVController();
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    // match: 0x00F3B730
    static Asura_ServerEntity_FMVController *FindEntity(const unsigned int uGuid)
    {
        return s_xList.FindEntity(uGuid);
    }
    static Asura_Hashed_List<Asura_ServerEntity_FMVController> *GetList();
protected:
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    /* 0x0028 */ Asura_String m_xFMVName;
    /* 0x0034 */ unsigned int m_uFlags;
private:
    Asura_TemplateTree<unsigned int,unsigned int,Asura_TemplateTree_FastCompareFunction31Bit> &GetSpeakerList();
public:
private:
    /* 0x0038 */ Asura_TemplateTree<unsigned int,unsigned int,Asura_TemplateTree_FastCompareFunction31Bit> m_xLinkedSpeakerGuids;
    /* 0x0058 */ float m_fPlayedTime;
    /* 0x005C */ unsigned int m_uMixerChannel;
    /* 0x0060 */ unsigned int m_uMixerPreset;
    void AddLinkedSpeaker(unsigned int uGuid);
    void RemoveLinkedSpeaker(unsigned int uGuid);
    static Asura_Hashed_List<Asura_ServerEntity_FMVController> s_xList;
};
