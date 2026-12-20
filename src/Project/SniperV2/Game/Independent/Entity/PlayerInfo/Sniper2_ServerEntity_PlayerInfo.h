#pragma once

#include "Core/Asura_HashedList.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/ActorController/Asura_ServerEntity_ActorController.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Sniper2_Message_PlayerInfo_ClientCreate;
class Sniper2_Message_PlayerInfo_ClientUpdate;
class Sniper2_PlayerInfo_Stats;

// pdbx: 0x24911, 116 bytes, vtable 0x019EDF40
class Sniper2_ServerEntity_PlayerInfo : public Asura_ServerEntity_ActorController {
public:
    typedef Asura_ServerEntity_ActorController PARENT;
    Sniper2_ServerEntity_PlayerInfo(unsigned short usClassification, unsigned int uGuid, Sniper2_PlayerInfo_Stats &xStats, bool bIsAI);
    virtual ~Sniper2_ServerEntity_PlayerInfo();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void ChangePuppetGuid(const unsigned int uGuid);
    // match: 0x01458790
    Sniper2_ServerEntity_Actor *GetPuppet() const { return Sniper2_ServerEntity_Actor::FindEntity(GetPuppetGuid()); }
    bool IsPlayerAlive() const;
    // match: 0x01629F30
    bool IsPaused() const { return m_bIsPaused; }
    // match: 0x01689E40
    void SetPaused(bool bPaused) { m_bIsPaused = bPaused; }
    // match: 0x01689E90
    bool IsResumeRequested() const { return m_bRequestResume; }
    // match: 0x01689ED0
    void SetResumeRequest(bool bRequestResume) { m_bRequestResume = bRequestResume; }
    void SetPlayerSlot(PlayerSlot ePlayerSlot);
    PlayerSlot GetPlayerSlot() const;
    void SetMultiplayerTeam(Sniper2_Settings::Team eMultiplayerTeam);
    Sniper2_Settings::Team GetMultiplayerTeam() const;
    // match: 0x014F09D0
    Sniper2_PlayerInfo_Stats &GetStats() { return m_xStats; }
    // match: 0x017ACC40
    const Sniper2_PlayerInfo_Stats &GetStats() const { return m_xStats; }
    // match: 0x01689800
    void SetActorLoadout(const Sniper2_ActorLoadout &xLoadout) { m_xActorLoadout = xLoadout; }
    // match: 0x0168AE20
    const Sniper2_ActorLoadout &GetActorLoadout() const { return m_xActorLoadout; }
    // match: 0x01629D10
    void SetAllowToRespawn(bool bAllowToRespawn) { m_bAllowToRespawn = bAllowToRespawn; }
    // match: 0x01629F70
    bool GetAllowToRespawn() const { return m_bAllowToRespawn; }
    virtual void MakeClientUpdateMessage();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void Update();
    // match: 0x01628AE0
    virtual bool GetHasCreateMessage() const { return true; }
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    // match: 0x01627D30
    bool IsAI() const { return m_bIsAI; }
    static Sniper2_ServerEntity_PlayerInfo *Create(unsigned int uGuid, Sniper2_PlayerInfo_Stats &xStats, bool bIsAI);
    static Asura_Entity *Create(unsigned int uGuid);
    static void ResetMultiplayerInfoForAllPlayers();
    // match: 0x01454310
    static Sniper2_ServerEntity_PlayerInfo *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    // match: 0x014587F0
    static const Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo> *GetList() { return &s_xList; }
    static bool IsPlayer(unsigned int uGuid);
    // match: 0x01687D50
    static void RestActionRequest()
    {
        s_bActionRequested = false;
        s_uActionRequestFrom = 999u;
    }
    // match: 0x01687DA0
    static unsigned int GetActionRequstFromGuid() { return s_uActionRequestFrom; }
protected:
    void FillUpdateData(Sniper2_Message_PlayerInfo_ClientUpdate &xData) const;
    void FillCreateData(Sniper2_Message_PlayerInfo_ClientCreate &xData) const;
    virtual bool ShouldForwardMessageToPuppet(const Asura_Message *pxMessage) const;
    /* 0x002C */ Sniper2_PlayerInfo_Stats &m_xStats;
    /* 0x0030 */ Sniper2_ActorLoadout m_xActorLoadout;
    /* 0x0070 */ bool m_bAllowToRespawn;
    /* 0x0071 */ bool m_bIsAI;
    /* 0x0072 */ bool m_bIsPaused;
    /* 0x0073 */ bool m_bRequestResume;
    static bool s_bActionRequested;
    static unsigned int s_uActionRequestFrom;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
    static Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo> s_xList;
};
