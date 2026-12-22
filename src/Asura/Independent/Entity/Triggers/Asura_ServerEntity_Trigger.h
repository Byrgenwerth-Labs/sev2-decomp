#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
class Asura_Any_Type;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
template <typename T> class Asura_Hashed_List;

// vtable: 0x01959688
class Asura_ServerEntity_Trigger : public Asura_ServerEntity_Activatable {
public:
    typedef Asura_ServerEntity_Activatable PARENT;
    Asura_ServerEntity_Trigger(unsigned short usClassification, bool initiallyActive);
    Asura_ServerEntity_Trigger(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_Trigger();
    static const Asura_Hashed_List<Asura_ServerEntity_Trigger> *GetList();
    static Asura_ServerEntity_Trigger *FindEntity(unsigned int);
    virtual void Update();
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
protected:
    virtual bool ShouldTrigger() = 0; // vtable +0x90
    // match: 0x00E76360
    virtual bool ShouldUnTrigger() { return false; } // vtable +0x94
    // match: 0x00E763A0
    virtual void Reset() {} // vtable +0x98
    // match: 0x00E763E0
    virtual bool IsTriggered() const { return false; } // vtable +0x9C
    virtual void OnActivation();
    virtual void OnDeactivation();
    virtual void OnTrigger();
    virtual void OnDestruction();
    virtual void OnUnTrigger();
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const; // vtable +0xA0
    static Asura_Hashed_List<Asura_ServerEntity_Trigger> s_xList;
};
