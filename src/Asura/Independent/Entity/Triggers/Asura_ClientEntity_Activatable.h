#pragma once

#include "Entity/Asura_Entity.h"
class Asura_Chunk_Stream;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Vector_3;
// vtable: 0x019562C0
// vtable: 0x01956330
// pdbx: 0x11DB1, 40 bytes
class Asura_ClientEntity_Activatable : public Asura_Entity_Client {
public:
    Asura_ClientEntity_Activatable(unsigned short usClassification, unsigned int uGuid);
    // match: 0x00E6D250
    virtual ~Asura_ClientEntity_Activatable() {}
    // match: 0x00E6CFE0
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream) { ReadFromChunkStream(xStream, NULL); }
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_Entity_Server::SkippedServerData *pxSkippedData);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x00E6CB90
    bool IsActive() const { return IsEntityActive(); }
protected:
    // match: 0x00E6C810
    virtual void OnActivation() {} // vtable +0x04
    // match: 0x00E6C850
    virtual void OnDeactivation() {} // vtable +0x08
    // match: 0x00E6C890
    virtual void OnTrigger() {} // vtable +0x0C
    // match: 0x00E6C8D0
    virtual void OnUnTrigger() {} // vtable +0x10
    virtual void OnDestruction(); // vtable +0x14
    virtual void OnEntityActivateMessage();
    virtual void OnEntityDeactivateMessage();
};
// vtable: 0x01956358
// vtable: 0x019563C8
// guess: Asura_ClientEntity_ActivatableWithPosition: out-of-line functions in Asura_ClientEntity_Activatable.cpp (3)
// pdbx: 0x1E479, 88 bytes
class Asura_ClientEntity_ActivatableWithPosition : public Asura_ClientEntity_Activatable {
public:
    Asura_ClientEntity_ActivatableWithPosition(unsigned short usClassification, unsigned int uGuid);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void SetPositionAndOrientation(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation); // vtable +0x18
protected:
    /* 0x000C */ Asura_Vector_3 m_xPosition;
    /* 0x0018 */ Asura_Matrix_3x3 m_xOrientation;
};
