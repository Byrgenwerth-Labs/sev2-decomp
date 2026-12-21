#pragma once

#include "Entity/Container/Asura_ServerContainerInstance.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"

class Asura_AI_NavConnection_Index;
class Asura_Chunk_Stream;
class Asura_Container;
class Asura_ContainerTraversalFlags;
class Asura_Message;
class Asura_Vector_3;
class Sniper2_EntityDamage_RequestVictim;

// pdbx: 0x24880, 300 bytes, vtable 0x019EB268
class Sniper2_ServerEntity_Container : public Asura_ServerEntity_Container {
public:
    typedef Asura_ServerEntity_Container PARENT;
    Sniper2_ServerEntity_Container(unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_Container();
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void PostLoadInitialise();
    void TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, bool bForceFatal, bool bSendMessageToClient);
    virtual bool CanBeSavedToChunk() const;
    void SetSaveToChunk(bool);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void SetIgnoredForMoves(bool);
    bool IsIgnoredForMoves() const;
    void SetIgnoredForCover(bool);
    bool IsIgnoredForCover() const;
    void SetIgnoredForSurfaceReorientation(bool);
    bool IsIgnoredForSurfaceReorientation() const;
    bool IsUsedForNearMiss() const;
    void SetUseForNearMiss(bool);
    virtual unsigned int GetNumBytesForProjectCreateMessageData() const;
    virtual void FillProjectCreateMessageData(void *pData) const;
    void ApplyImpulse(unsigned int uUniqueID, const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, bool bIgnoreMass);
    bool GetLastDamageChangedState() const;
    unsigned int GetLastDamageParent() const;
    unsigned int GetLastDamageTicket() const;
    unsigned int GetLastDamageType() const;
    void SetLastDamage(const Sniper2_EntityDamage_RequestVictim &xDamage);
    virtual void BlockLinkForInstanceProjectFlags(const Asura_AI_NavConnection_Index &xNavConnection, unsigned int uUniqueID, const Asura_Container &xContainer, bool bBlock);
    static Sniper2_ServerEntity_Container *FindEntity(unsigned int uGuid);
    static Sniper2_ServerEntity_Container *FindEntityIncludingDestroyed(unsigned int uGuid);
protected:
    /* 0x0114 */ int m_iBottleIndex;
    /* 0x0118 */ bool m_bSaveToChunk;
    /* 0x011C */ unsigned int m_uLastDamageParent;
    /* 0x0120 */ unsigned int m_uLastDamageTicket;
    /* 0x0124 */ unsigned int m_uLastDamageType;
private:
    union {
        /* 0x0128 */ unsigned int m_uProjectFlags;
        struct {
            /* 0x0128:0 */ unsigned int m_bIgnoreForSurfaceReorientation : 1;
            /* 0x0128:1 */ unsigned int m_bLastDamageChangedState : 1;
            /* 0x0128:2 */ unsigned int m_bUseForNearMiss : 1;
            /* 0x0128:3 */ unsigned int m_bUseForMoves : 1;
            /* 0x0128:4 */ unsigned int m_bUseForCover : 1;
        };
    };
};

// pdbx: 0xE9DC, 16 bytes, vtable 0x019EB48C
class Sniper2_Container_ServerFunctor_ApplyDamage : public Asura_Container_ServerFunctor_NonConst {
public:
    Sniper2_Container_ServerFunctor_ApplyDamage(unsigned int uGuid, const Sniper2_EntityDamage_RequestVictim &xDamageInfo);
    virtual void Process(Asura_ServerContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
protected:
    /* 0x0008 */ unsigned int m_uGuid;
    /* 0x000C */ const Sniper2_EntityDamage_RequestVictim &m_xDamageInfo;
};
