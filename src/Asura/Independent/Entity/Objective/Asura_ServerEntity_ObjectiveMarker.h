#pragma once

#include "Entity/Asura_Entity.h"
#include "Core/Asura_HashedList.h"

class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Vector_3;
class Asura_VolumeGroup;

// vtable: 0x01950378
// pdbx: 0x1F923, 68 bytes, vtable 0x01950378
class Asura_ServerEntity_ObjectiveMarker : public Asura_Entity_Server {
public:
    Asura_ServerEntity_ObjectiveMarker(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_ObjectiveMarker();
    static Asura_Entity *Create(unsigned int uGuid);
    static void Create(unsigned int uGuid, Asura_Chunk_Stream &xStream);




















    // match: 0x00E0A860
    virtual bool CanBeSavedToChunk() const { return true; }
    // match: 0x00E0A8A0
    virtual bool GetHasCreateMessage() const { return true; }
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const; // vtable +0x7C
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    const Asura_Vector_3 &GetPosition() const;
    unsigned int GetAttachToGuid() const;
    float GetRange() const;
    // match: 0x00E09030
    bool IsBreadcrumb() const { return m_bIsBreadcrumb; }
    // match: 0x00E09070
    static Asura_ServerEntity_ObjectiveMarker *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid); }
    static Asura_Hashed_List<Asura_ServerEntity_ObjectiveMarker> *GetList();
protected:
    /* 0x0028 */ Asura_Vector_3 m_xPosition;
    /* 0x0034 */ unsigned int m_uAttachToGuid;
    /* 0x0038 */ float m_fRange;
    /* 0x003C */ Asura_VolumeGroup *m_pxVolumeGroup;
    /* 0x0040 */ bool m_bIsBreadcrumb;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION = 0;
public:
    typedef Asura_Entity_Server PARENT;
private:
    static Asura_Hashed_List<Asura_ServerEntity_ObjectiveMarker> s_xList;
};
