#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"

#define ASURA_SERVERENTITY_SOUNDCONTROLLER_VERSION_NUMBER 1

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;

// pdbx: 0x1F3C6, 44 bytes, vtable 0x01959030
class Asura_ServerEntity_SoundController : public Asura_ServerEntity_Activatable {
public:
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_Entity *Create(const unsigned int uGuid);
    Asura_ServerEntity_SoundController(unsigned short usClassification, unsigned int uGuid, unsigned int uPhononGuid, bool bInitiallyActive);
private:
    Asura_ServerEntity_SoundController(unsigned short usClassification, unsigned int uGuid);
public:
    virtual ~Asura_ServerEntity_SoundController();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    static Asura_ServerEntity_SoundController *GetControllerFromPhonon(unsigned int uPhononGuid);
    void SetStartsActive(bool bActive);
    unsigned int GetPhononGuid() const;
    void SetPhononGuid(unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_SoundController> *GetList();
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void OnActivation();
    virtual void OnDeactivation();
    virtual void OnTrigger();
    /* 0x0028 */ unsigned int m_uPhononGuid;
private:
    static Asura_Hashed_List<Asura_ServerEntity_SoundController> s_xList;
};









// match: 0x00E896F0
inline void Asura_ServerEntity_SoundController::SetStartsActive(bool bActive)

{
    Asura_Entity::Status xStatus(GetStatus());

    xStatus.SetActive(bActive);
    SetStatusFromLoad(xStatus);
    SetNeverUpdates(true);
}
