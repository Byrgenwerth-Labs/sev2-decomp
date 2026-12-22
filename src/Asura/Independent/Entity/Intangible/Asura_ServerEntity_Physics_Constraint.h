#pragma once

#include "Entity/Asura_Entity.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"

class Asura_AMatrix3x3;
class Asura_AVector3;
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;























// pdbx: 0x1E7CF, 44 bytes, vtable 0x0194B938
// vtable: 0x0194B938
class Asura_ServerEntity_Physics_Constraint : public Asura_Entity_Server {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    typedef Asura_Entity_Server PARENT;
    virtual void Update();
    virtual void DebugRender() const = 0; // vtable +0x7C
    virtual void InitialiseConstraint() = 0; // vtable +0x80
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual Asura_Physics_Constraint *FindConstraint() const = 0; // vtable +0x84
    int GetConstraintHandle() const;
    virtual bool HasValidBodyConfiguration() const = 0; // vtable +0x88
    virtual bool IsConnectedToEntity(unsigned int) const = 0; // vtable +0x8C
    virtual void SetPosAndOri(const Asura_AVector3 &, const Asura_AMatrix3x3 &) = 0; // vtable +0x90
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const = 0;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &) = 0;
    virtual void PostLoadInitialise();
    // match: 0x00DCB6E0
    virtual bool CanBeSavedToChunk() const { return true; }
    // match: 0x00DCB720
    virtual bool HasClientEntities() const { return false; }
    static Asura_Hashed_List<Asura_ServerEntity_Physics_Constraint> *GetList();



































































































































































    // match: 0x00F2AE60
    static Asura_ServerEntity_Physics_Constraint *FindEntity(unsigned int uGuid)
    {
        return s_xList.FindEntity(uGuid);
    }
protected:
    Asura_ServerEntity_Physics_Constraint(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_Physics_Constraint();
    bool DestroyConstraint();
    int GetPhysicsHandle(unsigned int uBodyGuid, unsigned int uMeshGroupHash, unsigned int uIndex) const;
    /* 0x0028 */ int m_uConstraintHandle;
private:
    static Asura_Hashed_List<Asura_ServerEntity_Physics_Constraint> s_xList;
public:
};




















// pdbx: 0x1E7F0, 52 bytes, vtable 0x0194BB58
// vtable: 0x0194BB58
class Asura_ServerEntity_Physics_Constraint_OneBody : public Asura_ServerEntity_Physics_Constraint {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    typedef Asura_ServerEntity_Physics_Constraint PARENT;
    virtual Asura_Physics_Constraint_OneBody *FindConstraint() const;
    virtual void InitialiseConstraint();
    virtual void DebugRender() const;
    // match: 0x00DCBDA0
    virtual bool HasValidBodyConfiguration() const { return m_uBodyGuid != ASURA_GUID_UNREGISTERED; }
    virtual bool IsConnectedToEntity(unsigned int uGuid) const;
    unsigned int GetBodyGuid() const;
    void SetBodyGuid(unsigned int uGuid);
    virtual void SetPosAndOri(const Asura_AVector3 &xWorldPosition, const Asura_AMatrix3x3 &xWorldOrientation);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void PostLoadInitialise();
    static Asura_Hashed_List<Asura_ServerEntity_Physics_Constraint_OneBody> *GetList();
    static Asura_ServerEntity_Physics_Constraint_OneBody *FindEntity(unsigned int);
    static Asura_Entity *Create(unsigned int uGuid);
protected:
    Asura_ServerEntity_Physics_Constraint_OneBody(unsigned int uGuid);
    virtual ~Asura_ServerEntity_Physics_Constraint_OneBody();
    void CreateConstraint();
private:
    /* 0x002C */ unsigned int m_uBodyGuid;
    /* 0x0030 */ unsigned int m_uMeshGroupHash;
    static Asura_Hashed_List<Asura_ServerEntity_Physics_Constraint_OneBody> s_xList;
public:
};































// pdbx: 0x1E82C, 60 bytes, vtable 0x0194BD18
// vtable: 0x0194BD18
class Asura_ServerEntity_Physics_Constraint_TwoBody : public Asura_ServerEntity_Physics_Constraint {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    typedef Asura_ServerEntity_Physics_Constraint PARENT;
    virtual Asura_Physics_Constraint_TwoBody *FindConstraint() const;
    virtual void InitialiseConstraint();
    virtual void DebugRender() const;
    // match: 0x00DCC870
    virtual bool HasValidBodyConfiguration() const { return m_uBodyAGuid != ASURA_GUID_UNREGISTERED && m_uBodyBGuid != ASURA_GUID_UNREGISTERED; }
    virtual bool IsConnectedToEntity(unsigned int uGuid) const;
    unsigned int GetBodyAGuid() const;
    unsigned int GetBodyBGuid() const;
    const Asura_AVector3 &GetWorldPosition() const;
    const Asura_AMatrix3x3 &GetWorldOrientation() const;
    void SetBodyAGuid(unsigned int uGuid);
    void SetBodyBGuid(unsigned int uGuid);
    virtual void SetPosAndOri(const Asura_AVector3 &xWorldPosition, const Asura_AMatrix3x3 &xWorldOrientation);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void PostLoadInitialise();
    static Asura_Hashed_List<Asura_ServerEntity_Physics_Constraint_TwoBody> *GetList();
    static Asura_ServerEntity_Physics_Constraint_TwoBody *FindEntity(unsigned int);
    static Asura_Entity *Create(unsigned int uGuid);
protected:
    Asura_ServerEntity_Physics_Constraint_TwoBody(unsigned int uGuid);
    virtual ~Asura_ServerEntity_Physics_Constraint_TwoBody();
    void CreateConstraint();
private:
    /* 0x002C */ unsigned int m_uBodyAGuid;
    /* 0x0030 */ unsigned int m_uBodyBGuid;
    /* 0x0034 */ unsigned int m_uMeshGroupAHash;
    /* 0x0038 */ unsigned int m_uMeshGroupBHash;
    static Asura_Hashed_List<Asura_ServerEntity_Physics_Constraint_TwoBody> s_xList;
public:
};












































// match: 0x00D78CF0
inline Asura_Entity *Asura_ServerEntity_Physics_Constraint_OneBody::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_Physics_Constraint_OneBody(uGuid);
}











// match: 0x00D78DA0
inline Asura_Entity *Asura_ServerEntity_Physics_Constraint_TwoBody::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_Physics_Constraint_TwoBody(uGuid);
}
