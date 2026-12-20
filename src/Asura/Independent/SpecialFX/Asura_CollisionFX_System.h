#pragma once

#include "Collections/Deprecated/Asura_HashTable.h"

class Asura_BitPacker;
class Asura_CFX_Decal_Handle;
class Asura_CFX_Effect;
class Asura_CFX_Effect_PFX_Sound_Event;
class Asura_CollisionFX_Param;
class Asura_Message;
class Asura_Message_CFX_ClientUpdate_Entry;
class Asura_Physics_CollisionFX_Report;
class Asura_ResizingMempool;
class Asura_Vector_3;

// pdbx: 0x10BAA, 32 bytes
class Asura_CollisionFX_Entry {
public:
    Asura_CollisionFX_Entry(unsigned int uGuid1, unsigned int uGuid2, int iType);
    Asura_CollisionFX_Entry(const Asura_CollisionFX_Entry &xOther);
    Asura_CollisionFX_Entry &operator=(const Asura_CollisionFX_Entry &xRight);
    bool IsObjectObjectCollision() const;
    bool IsEnvironmentCollision() const;
    bool IsPhysicsCollision() const;
    bool operator==(const Asura_CollisionFX_Entry &xRight) const;
    unsigned int GetHashID() const;
    unsigned int GetGuid1() const;
    unsigned int GetGuid2() const;
    int GetType() const;
    float GetStartTime() const;
    float GetLastCollisionTime() const;
    float GetSlideStartTime() const;
    float GetDestroyTime() const;
    const Asura_CFX_Effect *GetEffect() const;
    Asura_CFX_Effect *GetEffect();
    void SetEffect(Asura_CFX_Effect *pxEffect);
    void UpdateDestroyTime(float fDelay);
private:
    /* 0x0000 */ unsigned int m_uGuid1;
    /* 0x0004 */ unsigned int m_uGuid2;
    /* 0x0008 */ int m_iType;
    /* 0x000C */ float m_fStartTime;
    /* 0x0010 */ float m_fLastCollisionTime;
    /* 0x0014 */ float m_fSlideStartTime;
    /* 0x0018 */ float m_fDestroyTime;
    /* 0x001C */ Asura_CFX_Effect *m_pxEffect;
};

// pdbx: 0x10C69, 16 bytes
class Asura_CollisionFX_List : public Asura_HashTable<Asura_CollisionFX_Entry> {
public:
    typedef Asura_HashTable_It<Asura_CollisionFX_Entry> Iterator;
    Asura_CollisionFX_List();
    Asura_HashTable_It<Asura_CollisionFX_Entry> GetIterator();
};

// pdbx: 0x23777, 4 bytes, vtable 0x019FF394
class Asura_CollisionFX_System {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void StopAllEffects(bool bImmediate);
    static void RegisterCollision(const Asura_Physics_CollisionFX_Report &xCollInfo, int iTypeID, bool bForceSlide);
    static bool RemoveCollision(unsigned int uGuid1, unsigned int uGuid2, int iTypeID, bool bImmediate);
    static void RemoveAllCollisions(unsigned int uGuid, bool bImmediate);
    static int GetNumCollisionFX();
    static void SetThresholdMinSpeed(float fSpeed);
    static void SetEnableSlidingCollisions(bool bEnable);
    static void SetParameters(const Asura_CollisionFX_Param &);
    static const Asura_CollisionFX_Param &GetParameters();
    static void DebugDumpTable();
    static void RenderDebugInfo();
    static bool ShouldSendMessageToClients();
    static bool ShouldSendCreateClientDecalMessages();
    static void SendClientUpdateMessage();
    static void HandleClientUpdateMessage(const Asura_Message *pxMessage);
    static void HandleClientCreateDecalMessage(const Asura_Message *pxMessage);
    static void SendClientCreateDecalMessage(const Asura_CFX_Decal_Handle &xHandle, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xNormal, const Asura_Vector_3 *pxTopDirection);
    static void SetEnableClientUpdateMessages(bool);
    static void SetEnableCreateClientDecalMessages(bool);
protected:
    Asura_CollisionFX_System();
    virtual ~Asura_CollisionFX_System(); // vtable +0x00
    virtual void InitialiseThis(); // vtable +0x04
    virtual void ShutdownThis(); // vtable +0x08
    virtual void ResetThis(); // vtable +0x0C
    virtual void UpdateThis(); // vtable +0x10
    virtual Asura_CFX_Effect *CreateEffect(const Asura_Physics_CollisionFX_Report &xCollInfo, int iType); // vtable +0x14
    virtual void HandleClientUpdateMessageData(const Asura_Message_CFX_ClientUpdate_Entry &xData, bool bOldMessage); // vtable +0x18
    virtual void UnpackHandleClientUpdateMessage(const Asura_Message *pxMessage, const bool bOldMessage); // vtable +0x1C
    virtual void FillAndPackUpdateMessage(Asura_BitPacker &xBitPacker, bool &bEntriesAdded); // vtable +0x20
    virtual void UpdateExistingEntrySEHandle(const Asura_Message_CFX_ClientUpdate_Entry &xData, Asura_CFX_Effect &xEffect); // vtable +0x24
    virtual void UpdateExistingEntryPFXHandle(const Asura_Message_CFX_ClientUpdate_Entry &xData, Asura_CFX_Effect &xEffect); // vtable +0x28
    virtual Asura_CFX_Effect_PFX_Sound_Event *CreateRemoteClientEffect(const Asura_Message_CFX_ClientUpdate_Entry &xData); // vtable +0x2C
    virtual Asura_BitPacker &GetUpdateMessageBitPacker(); // vtable +0x30
    static Asura_CollisionFX_System *Project_CreateCFXSystem();
    static Asura_CollisionFX_Entry *AddEntry(const Asura_CollisionFX_Entry &xEntryToAdd);
    static void StopEffect(Asura_CollisionFX_Entry *pxEntry, bool bImmediate);
    static void *AllocateFromListNodeMempool();
    static void DeallocateToListNodeMempool(void *pMemory);
    static void DeleteEffect(Asura_CFX_Effect *&pxEffect);
    static void DeleteEntry(Asura_CollisionFX_Entry *pxEntry, bool bImmediate);
    static void RegisterCollision_Sliding(const Asura_CollisionFX_Entry &xTestEntry, Asura_CollisionFX_Entry *pxEntry, const Asura_Physics_CollisionFX_Report &xCollInfo, int iTypeID);
    static void UpdateCollision_Sliding(Asura_CollisionFX_Entry *pxEntry);
    static void UpdateDestroyedTime(float fTime);
    static void UpdateProcessCollisionReports();
    static void UpdateDestroyOldEntries();
    static Asura_CollisionFX_List s_xCollisionList;
private:
    static Asura_CollisionFX_System *s_pxCFXSystem;
    static Asura_BitPacker m_xUpdateMessageBitPacker;
    static Asura_ResizingMempool s_xListNodeMempool;
    static Asura_ResizingMempool s_xEntryMempool;
    static float s_fNextDestroyTime;
    static float s_fLastClientUpdateTimestamp;
    static Asura_CollisionFX_Param s_xParam;
    static bool s_bEnableCFXClientUpdateMessages;
    static bool s_bEnableCreateClientDecalMessages;
};

// guess: Asura_CollisionFX_Param: out-of-line functions in Asura_CollisionFX_System.cpp (1)
// pdbx: 0x10CE5, 28 bytes
class Asura_CollisionFX_Param {
public:
    Asura_CollisionFX_Param();
    /* 0x0000 */ float m_fThresholdMinSpeed;
    /* 0x0004 */ float m_fThresholdMinDotProduct;
    /* 0x0008 */ float m_fSlideDelayBeforePlaying;
    /* 0x000C */ float m_fSlideDelayStopWaiting;
    /* 0x0010 */ float m_fSlideDelayStopPlaying;
    /* 0x0014 */ float m_fSoundEventFadeOutTime;
    /* 0x0018 */ bool m_bEnableSlidingCollisions;
};
