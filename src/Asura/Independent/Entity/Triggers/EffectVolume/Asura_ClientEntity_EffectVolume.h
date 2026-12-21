#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Triggers/EffectVolume/Asura_EffectVolume_EntityParameters.h"
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
// vtable: 0x01959C78
// vtable: 0x01959CE8
// pdbx: 0x1C1B0, 68 bytes
class Asura_ClientEntity_EffectVolume : public Asura_Entity_Client {
public:
    typedef Asura_Entity_Client PARENT;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    // match: 0x01219450
    Asura_EffectVolume_EntityParameters &GetData() { return m_xData; }
    Asura_ClientEntity_EffectVolume(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ClientEntity_EffectVolume();
    // match: 0x01219BE0
    static Asura_ClientEntity_EffectVolume *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    // match: 0x01219490
    static const Asura_Hashed_List<Asura_ClientEntity_EffectVolume> *GetList() { return &s_xList; }
private:
    virtual void ReadFromClientCreateStream(Asura_Chunk_Stream &xStream); // vtable +0x04
    static Asura_Hashed_List<Asura_ClientEntity_EffectVolume> s_xList;
    /* 0x000C */ Asura_EffectVolume_EntityParameters m_xData;
};
