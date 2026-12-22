#pragma once

#include "Core/Sniper2_Settings.h"
#include "Entity/ActorController/Asura_ClientEntity_ActorController.h"
#include "Multiplayer/Sniper2_Multiplayer_GameMessageSystem.h"
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Sniper2_Message_PlayerInfo_ClientCreate;
class Sniper2_Message_PlayerInfo_ClientUpdate;
class Sniper2_PlayerInfo_Stats;
// vtable: 0x019ED9F8
// vtable: 0x019EDA68
// pdbx: 0x249A7, 176 bytes
class Sniper2_ClientEntity_PlayerInfo : public Asura_ClientEntity_ActorController {
public:
    typedef Asura_ClientEntity_ActorController PARENT;
    Sniper2_ClientEntity_PlayerInfo(unsigned short usClassification, unsigned int uGuid, Sniper2_PlayerInfo_Stats &xStats);
    virtual ~Sniper2_ClientEntity_PlayerInfo();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    virtual void PostCreateInitialise();
    void ProcessClientUpdate(const Sniper2_Message_PlayerInfo_ClientUpdate *pxData, const float fServerTime);
    void ProcessClientCreate(const Sniper2_Message_PlayerInfo_ClientCreate *pxData, const float fServerTime);
    virtual void ChangePuppetGuid(const unsigned int uNewGuid);
    void SetMultiplayerTeam(Sniper2_Settings::Team eMultiplayerTeam);
    Sniper2_Settings::Team GetMultiplayerTeam() const;
    void SetPlayerSlot(PlayerSlot ePlayerSlot);
    PlayerSlot GetPlayerSlot() const;


    void SetPatch(unsigned int uPatchHash);
    unsigned int GetPatchHash();


    void SetAccolade(unsigned int uAccoladeHash);
    unsigned int GetAccoladeHash();
    Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &GetAccoladeIcon();
    const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &GetAccoladeIcon() const;
    void SetAccoladeText(unsigned int);
    unsigned int GetAccoladeTextHash() const;
    static Sniper2_ClientEntity_PlayerInfo *Create(const Asura_Message *pxCreateMessage, Sniper2_PlayerInfo_Stats &xStats);
    static Asura_Entity *Create(const Asura_Message *pxCreateMessage);

    // match: 0x014EEF80
    static Asura_Hashed_List<Sniper2_ClientEntity_PlayerInfo> *GetList() { return &s_xList; }
    void InitialisePlayerData(const wchar_t *pwcCurrentPlayerName);







    // match: 0x014F7480
    bool IsPaused() const { return m_bIsPaused; }
    // match: 0x016261D0
    void SetAllowToRespawn(bool bAllowToRespawn) { m_bAllowToRespawn = bAllowToRespawn; }
    // match: 0x01582A20
    bool GetAllowToRespawn() const { return m_bAllowToRespawn; }
    // match: 0x01626220
    void SetPaused(bool bIsPaused) { m_bIsPaused = bIsPaused; }
    // match: 0x01626270
    void SetHasCheckpoint(bool bHasCheckpoint) { m_bHasCheckpoint = bHasCheckpoint; }
    // match: 0x014F9380
    bool GetHasCheckpoint() const { return m_bHasCheckpoint; }
    // match: 0x01626F00
    const wchar_t *GetPlayerName() const { return m_awcPlayerName; }






    // match: 0x017AE3A0
    Sniper2_PlayerInfo_Stats &GetStats() { return m_xStats; }
    // match: 0x014F6360
    const Sniper2_PlayerInfo_Stats &GetStats() const { return m_xStats; }


    // match: 0x017AF640
    Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &GetPatchIcon() { return m_xPatchIcon; }
    // match: 0x017B2E10
    const Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon &GetPatchIcon() const { return m_xPatchIcon; }











    // match: 0x014F63A0
    static Sniper2_ClientEntity_PlayerInfo *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
protected:
    void InitFromBlueprint();
    /* 0x0014 */ Sniper2_PlayerInfo_Stats &m_xStats;
    /* 0x0018 */ PlayerSlot m_ePlayerSlot;
    /* 0x001C */ unsigned int m_uPatchHash;
    /* 0x0020 */ Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon m_xPatchIcon;
    /* 0x0034 */ unsigned int m_uAccoladeHash;
    /* 0x0038 */ Sniper2_Multiplayer_GameMessageSystem::MessageEntryIcon m_xAccoladeIcon;
    /* 0x004C */ unsigned int m_uAccoladeTextHash;
    /* 0x0050 */ wchar_t m_awcPlayerName[32];
    /* 0x0090 */ bool m_bAllowToRespawn;
    /* 0x0091 */ bool m_bIsPaused;
    /* 0x0092 */ bool m_bHasCheckpoint;
private:
    static Asura_Hashed_List<Sniper2_ClientEntity_PlayerInfo> s_xList;
};
