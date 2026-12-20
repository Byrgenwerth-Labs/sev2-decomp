#pragma once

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
    Sniper2_ServerEntity_Actor *GetPuppet() const;
    bool IsPlayerAlive() const;
    bool IsPaused() const;
    void SetPaused(bool bPaused);
    bool IsResumeRequested() const;
    void SetResumeRequest(bool bRequestResume);
    void SetPlayerSlot(PlayerSlot ePlayerSlot);
    PlayerSlot GetPlayerSlot() const;
    void SetMultiplayerTeam(Sniper2_Settings::Team eMultiplayerTeam);
    Sniper2_Settings::Team GetMultiplayerTeam() const;
    Sniper2_PlayerInfo_Stats &GetStats();
    const Sniper2_PlayerInfo_Stats &GetStats() const;
    void SetActorLoadout(const Sniper2_ActorLoadout &xLoadout);
    const Sniper2_ActorLoadout &GetActorLoadout() const;
    void SetAllowToRespawn(bool bAllowToRespawn);
    bool GetAllowToRespawn() const;
    virtual void MakeClientUpdateMessage();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void Update();
    virtual bool GetHasCreateMessage() const;
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    bool IsAI() const;
    static Sniper2_ServerEntity_PlayerInfo *Create(unsigned int uGuid, Sniper2_PlayerInfo_Stats &xStats, bool bIsAI);
    static Asura_Entity *Create(unsigned int uGuid);
    static void ResetMultiplayerInfoForAllPlayers();
    static Sniper2_ServerEntity_PlayerInfo *FindEntity(unsigned int uGuid);
    static const Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo> *GetList();
    static bool IsPlayer(unsigned int uGuid);
    static void RestActionRequest();
    static unsigned int GetActionRequstFromGuid();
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
    static const unsigned int uCURRENT_CHUNK_VERSION;
    static Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo> s_xList;
};
