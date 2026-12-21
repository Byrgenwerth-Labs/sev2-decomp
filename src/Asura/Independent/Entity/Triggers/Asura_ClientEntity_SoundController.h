#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Vector_3;
// vtable: 0x01956B78
// vtable: 0x01956B08
// pdbx: 0x1F5CC, 44 bytes
class Asura_ClientEntity_SoundController : public Asura_Entity_Client {
public:
    Asura_ClientEntity_SoundController(unsigned short usClassification, unsigned int uGuid, unsigned int uPhononGuid, bool bInitiallyActive);
protected:
    Asura_ClientEntity_SoundController(unsigned short usClassification, Asura_Chunk_Stream &xStream);
public:
    virtual ~Asura_ClientEntity_SoundController();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    void Activate(bool bActive);
    void Trigger();
    void SetPosition(const Asura_Vector_3 &xPos);
    void SetPhononGuid(unsigned int);
protected:
    void ProcessActivationMessage();
    void ProcessDeactivationMessage();
    void ProcessTriggerMessage();
    /* 0x000C */ unsigned int m_uPhononGuid;
public:
    static Asura_Entity *CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_ClientEntity_SoundController *FindEntity(unsigned int uGUID);
    static const Asura_Hashed_List<Asura_ClientEntity_SoundController> *GetList();
private:
    static Asura_Hashed_List<Asura_ClientEntity_SoundController> s_xList;
};
