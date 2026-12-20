#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Triggers/EffectVolume/Asura_EffectVolume_EntityParameters.h"

class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_EffectVolume_Effect;
template <typename T> class Asura_Hashed_List;

// pdbx: 0x1C1D3, 68 bytes, vtable 0x0195A378
class Asura_ServerEntity_EffectVolume : public Asura_Entity_Server {
public:
    Asura_EffectVolume_Effect *AddEffect(int iEffectType);
    void RemoveEffect(unsigned int uNumOfEffectToRemove);
    Asura_EffectVolume_Effect *GetEffect(unsigned int uNumOfEffectToGet);
    unsigned int GetNumOfEffects();
    Asura_EffectVolume_EntityParameters &GetData();
    static Asura_Entity *Create(unsigned int uGuid);
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    // match: 0x00E995F0
    virtual void MakeClientUpdateMessage() {}
    static void CreateFromChunkStream(const unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_ServerEntity_EffectVolume *FindEntity(unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_EffectVolume> *GetList();
    Asura_ServerEntity_EffectVolume(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_EffectVolume();
protected:
    // match: 0x00E99630
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
private:
    static Asura_Hashed_List<Asura_ServerEntity_EffectVolume> s_xList;
    /* 0x0028 */ Asura_EffectVolume_EntityParameters m_xData;
    static const unsigned int s_uChunkVersion;
public:
    typedef Asura_Entity_Server PARENT;
};
