#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
template <typename T> class Asura_Hashed_List;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Vector_3;

// pdbx: 0x11DC8, 40 bytes, vtable 0x019554C0
class Asura_ServerEntity_Activatable : public Asura_Entity_Server {
public:
    typedef Asura_Entity_Server PARENT;
    Asura_ServerEntity_Activatable(unsigned short usClassification, bool bActive);
    Asura_ServerEntity_Activatable(unsigned short usClassification, unsigned int uGuid);
    // match: 0x00E61000
    virtual ~Asura_ServerEntity_Activatable() {}
    // match: 0x00DC9C20
    virtual bool HasClientEntities() const { return false; }
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x00DCA7A0
    bool IsActive() const { return IsEntityActive(); }
    static void ParseChunkStream(Asura_Chunk_Stream &xStream, Asura_Entity::Status &xStatus, Asura_ServerEntity_Activatable *pxServerEntity, Asura_Entity_Server::SkippedServerData *pxSkippedData);
protected:
    // match: 0x00DCAB20
    virtual void OnActivation() {} // vtable +0x7C
    // match: 0x00DCABC0
    virtual void OnDeactivation() {} // vtable +0x80
    // match: 0x00DC9C60
    virtual void OnTrigger() {} // vtable +0x84
    // match: 0x00DC9CA0
    virtual void OnUnTrigger() {} // vtable +0x88
    virtual void OnDestruction(); // vtable +0x8C
    virtual void OnEntityActivateMessage();
    virtual void OnEntityDeactivateMessage();
    // match: 0x00DC9CE0
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
};
// pdbx: 0x11DE2, 88 bytes, vtable 0x019573A8
class Asura_ServerEntity_ActivatableWithPosition : public Asura_ServerEntity_Activatable {
public:
    typedef Asura_ServerEntity_Activatable PARENT;
    Asura_ServerEntity_ActivatableWithPosition(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_ActivatableWithPosition();
    // match: 0x00DCA7F0
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x00E78990
    const Asura_Matrix_3x3 &GetOrientation() const { return m_xOrientation; }
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    static Asura_ServerEntity_ActivatableWithPosition *FindEntity(unsigned int);
    static Asura_Hashed_List<Asura_ServerEntity_ActivatableWithPosition> *GetList();
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    /* 0x0028 */ Asura_Vector_3 m_xPosition;
    /* 0x0034 */ Asura_Matrix_3x3 m_xOrientation;
private:
    static Asura_Hashed_List<Asura_ServerEntity_ActivatableWithPosition> s_xList;
};
