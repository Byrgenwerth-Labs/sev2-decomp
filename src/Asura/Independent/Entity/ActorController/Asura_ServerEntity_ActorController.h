#pragma once
#include "Collections/Deprecated/Asura_HashTable.h"
#include "Entity/Asura_Entity.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_ClientEntity_ActorController;
class Asura_Ent_Prop_Enumerator;
template <typename T> class Asura_HashTable;
#include "Core/Asura_HashedList.h"
class Asura_Message;
class Asura_NetMsg;
// pdbx: 0x8B1C, 44 bytes, vtable 0x01964560
// vtable: 0x01964560
class Asura_ServerEntity_ActorController : public Asura_Entity_Server {
public:
    typedef Asura_Entity_Server PARENT;
    virtual ~Asura_ServerEntity_ActorController();
    virtual void MakeClientUpdateMessage();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData);
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool CanBeSavedToChunk() const;
    virtual void PostLoadInitialise();
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual void ChangePuppetGuid(const unsigned int uGuid); // vtable +0x7C
    unsigned int GetPuppetGuid() const;
    Asura_Entity_Server *GetPuppet() const;
    virtual void OnPuppetDeath(); // vtable +0x80
    virtual void OnPuppetDestroyed(); // vtable +0x84
    unsigned int GetHashID() const;
    static Asura_Entity *Create(const unsigned int uGuid);
    static Asura_ServerEntity_ActorController *FindEntity(const unsigned int uGuid);
    static const Asura_Hashed_List<Asura_ServerEntity_ActorController> *GetList();
    static Asura_ServerEntity_ActorController *FindControllerForPuppet(const unsigned int uPuppetGuid);
protected:
    Asura_ServerEntity_ActorController(unsigned short usClassification, unsigned int uGuid);
    virtual bool ShouldForwardMessageToPuppet(const Asura_Message *pxMessage) const; // vtable +0x88
    void SetPuppetGuid(const unsigned int);
private:
    /* 0x0028 */ unsigned int m_uPuppetGuid;
    static Asura_Hashed_List<Asura_ServerEntity_ActorController> s_xList;
    static Asura_HashTable<Asura_ServerEntity_ActorController> s_xControllersByPuppet;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};









// match: 0x00F3D3E0
inline bool Asura_ServerEntity_ActorController::CanBeSavedToChunk() const { return true; }





// match: 0x00D2DA80
inline unsigned int Asura_ServerEntity_ActorController::GetPuppetGuid() const { return m_uPuppetGuid; }
inline Asura_Entity_Server *Asura_ServerEntity_ActorController::GetPuppet() const { return Asura_Entity_Server::FindEntity(GetPuppetGuid(), true); } // match: 0x00F3D8F0
// match: 0x00F3D420
inline void Asura_ServerEntity_ActorController::OnPuppetDeath() {}
inline void Asura_ServerEntity_ActorController::OnPuppetDestroyed() { ChangePuppetGuid(999u); } // match: 0x00F3D460

// match: 0x00F3D5E0
inline unsigned int Asura_ServerEntity_ActorController::GetHashID() const { return GetPuppetGuid(); }


// match: 0x00D2DAC0
inline Asura_ServerEntity_ActorController *Asura_ServerEntity_ActorController::FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid); }
// match: 0x01086F00
inline Asura_ServerEntity_ActorController *Asura_ServerEntity_ActorController::FindControllerForPuppet(const unsigned int uPuppetGuid)
{
    return s_xControllersByPuppet.FindObjectByHashID(uPuppetGuid);
}






























// pdbx: 0x8B70, 4 bytes
class Asura_Msg_ActorController_ClientUpdate {
public:
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x00F3E370
    static unsigned char GetNumFields() { return 1; }
    void AsuraActorController_WriteToMessage(const Asura_ServerEntity_ActorController *pxController);
    void AsuraActorController_ReadFromMessage(Asura_ClientEntity_ActorController *pxController, const float fSentTime) const;
private:
    /* 0x0000 */ unsigned int m_uPuppetGuid;
};
