#pragma once

#include "Camera/Sniper2_Bullet_Camera.h"
#include "Camera/Sniper2_Spectator_Camera.h"
#include "Network/Asura_Player.h"
class Asura_Chunk_Memory_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_NetMsg;
class Sniper2_Actor_Camera;
class Sniper2_Actor_InputHandler;
class Sniper2_Actor_Tagging_System;
class Sniper2_BulletPathNode;
class Sniper2_Dynamic_Audio;
class Sniper2_EntityDamage_ApplyToEntity;
class Sniper2_ServerEntity_Actor;
// vtable: 0x019FDC28
// vtable: 0x019FDC98
class Sniper2_Player : public Asura_Entity_Player {
public:
    typedef Asura_Entity_Player PARENT;
    Sniper2_Player(unsigned short usClassification);
    virtual ~Sniper2_Player();
    virtual void Update();
    void UpdateEarly();
    virtual void Render();
    void Render_Deferred();
    void Reset();
    virtual bool HandleMessage(const Asura_Message *pxMessage);


















































    // match: 0x014F8F70
    bool IsBulletCamActive() const { return m_xBulletCamera.IsActive(); }
    // match: 0x014EFE60
    bool IsInitialised() const { return m_bInitialised; }

    // match: 0x0167E620
    unsigned int GetBulletCamShotTicket() const { return m_xBulletCamera.GetShotTicket(); }
    // match: 0x014F6D90
    Sniper2_Bullet_Camera &GetBulletCamera() { return m_xBulletCamera; }
    // match: 0x014F9060
    bool IsSharedBulletCamActive() const { return m_xBulletCamera.IsSynchronisedSequence(); }
    // match: 0x016CCB00
    const Sniper2_Bullet_Camera &GetBulletCamera() const { return m_xBulletCamera; }
    void UpdateCurrentControlMap();
    void UpdateInput();
    void UpdateInterpolator();
    Sniper2_Dynamic_Audio_State GetGeneralAIThreatState();
    virtual void SetCamera();
    void SetDeathCamera(const Sniper2_Actor_Camera *pxCamera, const Sniper2_EntityDamage_ApplyToEntity &xDamage, Sniper2_Spectator_Camera::DeathCam_Phase ePhase);
    void SetBulletCamera(const Sniper2_Actor_Camera *pxCamera, const Sniper2_BulletPathNode *pxPoints, const unsigned int uNumPoints, const unsigned int uFirerGuid, const unsigned int uShotTicket, const unsigned int uBlueprintID, const float fScore, const bool bMPSync);
    void SetBulletCameraByMessage(const Sniper2_Actor_Camera *pxCamera, const Asura_Message *pxMessage);

    // match: 0x014E4A80
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ in Sniper2_Chunk_InputState.obj (target .obj has no .rtc contributions; byte-exact)
    Sniper2_Actor_InputHandler *GetInputHandler() { return m_pxInputHandler; }
    // match: 0x01675B70
    const Sniper2_Actor_InputHandler *GetInputHandler() const { return m_pxInputHandler; }
    Sniper2_Actor_Tagging_System *GetTaggingSystem();
    const Sniper2_Actor_Tagging_System *GetTaggingSystem() const;
    bool IsLocalPlayer(unsigned int uGuid);
    void SetPuppetGuid(unsigned int uGuid);

    // match: 0x014E9BB0
    unsigned int GetPuppetGuid() const { return m_uPuppetGuid; }
    void SendActorCreateMessage(bool bRespawn);
    void SendPlayerConnectedMsg(bool bRestart);
    void SendPlayerPausedMessage(bool bPaused);
    void SendLoadoutConfirmMessage();
    void WriteToLoadoutStream(Asura_Chunk_Memory_Stream &xStream);

    // match: 0x01685050
    float GetRespawnTimeSecs() { return m_fRespawnTimer; }
    // match: 0x016851D0
    void RequestRespawn() { m_bRequestRespawn = true; }
    void SetBulletCamThreshold(float fShotBulletCamScore);
    // match: 0x016D4C80
    float GetBulletCamThreshold() const { return m_fBulletCamScoreThreshold; }
    bool CanActivateBulletCam(float fShotBulletCamScore, bool bIgnoreThreshold) const;
    float GetCurrentBulletCamScoreMultiplier() const;
    void OnPuppetTeleportFromStaticMessage();
    static void AddConsoleCmdsAndVars();

    // match: 0x014EA140
    static bool IsFlyCamEnabled() { return s_bFlyCamEnabled; }
    // match: 0x014E9BF0
    static void SetFlyCamEnabled(bool bEnabled) { s_bFlyCamEnabled = bEnabled; }
    static Sniper2_Player *FindEntity(unsigned int);
    static void RenderPlayerAimingAid();
    static void RenderScopeHitIndicators();
    static void RenderPlayerAwarenessMeter();
    static void Platform_PreRenderAwarenessMeter();
    // match: 0x014F6510
    static const Asura_Hashed_List<Sniper2_Player> *GetList() { return &s_xList; }
    // match: 0x014EA180
    static bool IsFixCamEnabled() { return s_bFixCamEnabled; }
    // match: 0x014E9C30
    static void SetFixCamEnabled(bool bEnabled) { s_bFixCamEnabled = bEnabled; }
    static void Platform_PostRenderAwarenessMeter();
    static void RenderPlayerCoordinates();
    void RenderAimingAid() const;




    // match: 0x0165BBE0
    static void ConfirmLoadout() { s_bConfirmedLoadout = true; }
    // match: 0x014EF930
    static bool ConfirmedLoadout() { return s_bConfirmedLoadout; }
protected:
    static bool Cmd_ListRespawnTimeSeconds(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_RespawnTimeSeconds(bool bHelp);
    static bool Cmd_RequestRespawn(bool bHelp);
    static bool Cmd_Die(bool bHelp);
private:
    virtual void MakeCommandMessageForServer();
    /* 0x0008 */ bool m_bInitialised;
    /* 0x000C */ unsigned int m_uPuppetGuid;
    /* 0x0010 */ bool m_bRequestRespawn;
    /* 0x0014 */ float m_fRespawnTimer;
    /* 0x0018 */ Sniper2_Spectator_Camera m_xSpectatorCam;
    /* 0x0474 */ Sniper2_Bullet_Camera m_xBulletCamera;
    /* 0x0EF8 */ Sniper2_Actor_InputHandler *m_pxInputHandler;
    /* 0x0EFC */ Sniper2_Actor_Tagging_System *m_pxTaggingSystem;
    /* 0x0F00 */ Sniper2_Dynamic_Audio *m_pxAIThreatAudio;
    /* 0x0F04 */ float m_fBulletCamScoreThreshold;
    /* 0x0F08 */ float m_fBulletCamScoreReductionTimer;
    /* 0x0F0C */ float m_fBulletCamScoreMultiplierAt0Time;
    /* 0x0F10 */ float m_fBulletCamScoreMultiplierTimer;
    /* 0x0F14 */ float m_fBulletCamScoreMultiplierTimeLimit;
    static bool s_bFlyCamEnabled;
    static bool s_bFixCamEnabled;
    static bool s_bShowCam;
    static bool s_bConfirmedLoadout;
    static Asura_Hashed_List<Sniper2_Player> s_xList;
};










class Sniper2_MsgData_PlayerConnected : public Asura_MsgData_PlayerConnected {
public:
    bool GetPlayerReady() const;
    // match: 0x01683DB0
    void SetPlayerReady(bool bReady) { m_bPlayerReady = bReady; }
    // match: 0x01683E00
    void SetIsRestarting(bool bIsRestarting) { m_bIsRestarting = bIsRestarting; }
    bool GetIsRestarting() const;
private:
    /* 0x0004 */ bool m_bPlayerReady;
    /* 0x0005 */ bool m_bIsRestarting;
};



class Sniper2_PlayerLoadout_Confirm {
public:

    // match: 0x016863B0
    Sniper2_PlayerLoadout_Confirm() : m_uPlayerGuid(ASURA_GUID_UNREGISTERED), m_uLoadoutField(0) {}
    void SetPlayer(unsigned int);
    unsigned int GetPlayer() const;
    void SetLoadoutBP(unsigned int);
    unsigned int GetLoadoutBP() const;
    void SetRifleOverride(unsigned int);
    unsigned int GetRifleOverride() const;
    void SetSMGOverride(unsigned int);
    unsigned int GetSMGOverrige() const;
    void SetItemOverride(unsigned int uItemIndex, unsigned int uOverride);
    unsigned int GetItemOverride(unsigned int uItemIndex) const;
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);






    // match: 0x016862A0
    static unsigned char GetNumFields() { return 2; }
private:
    /* 0x0000 */ unsigned int m_uPlayerGuid;
    union {
        struct {
            /* 0x0004:0 */ unsigned int m_uPlayerLoudout : 1;
            /* 0x0004:1 */ unsigned int m_uRifleOverride : 1;
            /* 0x0004:2 */ unsigned int m_uSMGOverride : 1;
            /* 0x0004:3 */ unsigned int m_uItem1Override : 1;
            /* 0x0004:4 */ unsigned int m_uItem2Override : 1;
            /* 0x0004:5 */ unsigned int m_uItem3Override : 1;
            /* 0x0004:6 */ unsigned int m_uItem4Override : 1;
            /* 0x0004:7 */ unsigned int m_uItem5Override : 1;
            /* 0x0004:8 */ unsigned int m_uItem6Override : 1;
        };
        /* 0x0004 */ unsigned int m_uLoadoutField;
    };
};

// guess: Sniper2_Dynamic_Audio: out-of-line functions in Sniper2_Player.cpp (6)

class Sniper2_Dynamic_Audio {
public:
    void Initialise();
    void Update();
    Sniper2_Dynamic_Audio_State GetCurrentState();
    void Reset();
    bool IsActorViable(const Sniper2_ServerEntity_Actor *pxActor);
private:
    void SetCurrentState(Sniper2_Dynamic_Audio_State eState);
    /* 0x0000 */ Sniper2_Dynamic_Audio_State m_eCurrentState;
    /* 0x0004 */ float m_fCurrentStateTime;
};
