#pragma once

#include "Core/Profile/Sniper2_PlayerProfile_Game.h"

class Sniper2_ClientEntity_Pickup;

// guess: SNIPER2_HUD_PROMPT_TYPE: read by 11 modules; narrowest common header (11 readers)
// pdbx: 0x11639, 4 bytes
enum SNIPER2_HUD_PROMPT_TYPE {
    HP_TYPE_ACTION = 0,
    HP_TYPE_INFO = 1,
    HP_TYPE_TUTORIAL = 2,
    HP_NUM_PROMPT_TYPES = 3,
};

// guess: Sniper2_Actor_HUDPromptHandler: out-of-line functions in Sniper2_Actor_HUDPromptHandler.cpp (46)
// pdbx: 0x24B4E, 48 bytes
class Sniper2_Actor_HUDPromptHandler {
public:
    struct HUD_Prompt;
    struct HUD_Weapon_Prompt;
    struct HUD_Timed_Prompt;
    struct HUD_Ammo_Prompt;
    struct HUD_Tutorial_Prompt;
    struct HUD_SkipCutscene_Prompt;
    struct HUD_Prompt {
        /* 0x0000 */ SNIPER2_HUD_PROMPT_TYPE m_eType;
        /* 0x0004 */ SNIPER2_HUD_PROMPT_ID m_eID;
        /* 0x0008 */ const wchar_t *m_szString;
        /* 0x000C */ unsigned int m_uAssociatedEntity;
        /* 0x0010 */ unsigned int m_uTextureHash;
        /* 0x0014 */ Sniper2_Actor_HUDPromptHandler::HUD_Prompt *m_pxNextPrompt;
    };
    struct HUD_Weapon_Prompt : public Sniper2_Actor_HUDPromptHandler::HUD_Prompt {
        /* 0x0018 */ unsigned int m_uWeaponsHash;
    };
    struct HUD_Timed_Prompt : public Sniper2_Actor_HUDPromptHandler::HUD_Weapon_Prompt {
        /* 0x001C */ float m_fDisplayTimer;
    };
    struct HUD_Ammo_Prompt : public Sniper2_Actor_HUDPromptHandler::HUD_Weapon_Prompt {
        /* 0x001C */ float m_fDisplayTimer;
        /* 0x0020 */ unsigned int m_uAmmoQuantity;
        /* 0x0024 */ bool m_bIncompatibleAmmo;
    };
    struct HUD_Tutorial_Prompt : public Sniper2_Actor_HUDPromptHandler::HUD_Timed_Prompt {
        /* 0x0020 */ bool m_bHighPriorityPrompt;
    };
    struct HUD_SkipCutscene_Prompt : public Sniper2_Actor_HUDPromptHandler::HUD_Prompt {
        /* 0x0018 */ float m_fDisplayTimer;
    };
    static Sniper2_Actor_HUDPromptHandler &Create();
    static void AddVars();
    static void AddCmds();
    static bool ConsoleCmd_RenderTutorialPrompt(int iValue, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RenderPriorityTutorialPrompt(int iValue, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RenderActionPrompt(int iValue, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_RenderInfoPrompt(bool bHelp);
    static void Update();
    static void Reset();
    static void Shutdown();
    static void AddInfoPromptForAmmo(unsigned int uAmmoQuantity, unsigned int xWeaponBPHash, SNIPER2_HUD_PROMPT_ID eAmmoPromptID, const wchar_t *szString);
    static void AddInfoPromptForIncompatibleAmmo(const Sniper2_ClientEntity_Pickup *pxAmmoPickup, const wchar_t *szString);
    static void AddInfoPromptForSkipCutscene();
    static void AddInfoPromptForItem(unsigned int uQuantity, unsigned int xItemBPHash, const wchar_t *szString);
    static void AddInfoPromptForItem(unsigned int uQuantity, SNIPER2_HUD_PROMPT_ID uPromptID, unsigned int xItemBPHash, const wchar_t *szString);
    static void AddInfoPromptForFailedCorpseSearch(const wchar_t *szString);
    static void AddActionPromptForWeaponPickup(unsigned int xWeaponBPHash, unsigned int uAssociatedEntity);
    static void AddActionPromptForMove(unsigned int uMoveType, const wchar_t *szString, unsigned int uAssociatedEntity);
    static void AddActionPromptForAmmoCrate(unsigned int xWeaponBPHash, const wchar_t *szString);
    static void AddMessageControlledTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID, const bool bIsHighPriorityPrompt, const bool bUseTimer, const wchar_t *szString, unsigned int uAssociatedEntity);
    static void AddCodeControlledTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID, unsigned int uAssociatedEntity);
    static void AddPrompt(SNIPER2_HUD_PROMPT_TYPE eType, SNIPER2_HUD_PROMPT_ID eID, const wchar_t *szString, unsigned int uAssociatedEntity);
    static void RemovePrompt(SNIPER2_HUD_PROMPT_ID eID, unsigned int uAssociatedEntity);
    static void RemovePromptByType(SNIPER2_HUD_PROMPT_TYPE eType);
    static void RemoveTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID);
    static bool IsPromptActive(SNIPER2_HUD_PROMPT_ID eID);
    static bool CanRenderPromptForMove(unsigned int uMoveType);
    static bool CanRenderPromptForButtonPress(unsigned int uKeyID);
    static bool CanAddCodeControlledTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID);
    static bool IsPendingCodeControlledTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID);
    static SNIPER2_HUD_PROMPT_ID GetPromptIDFromMove(unsigned int uMoveType);
protected:
    Sniper2_Actor_HUDPromptHandler();
    ~Sniper2_Actor_HUDPromptHandler();
    void InitialseFromBlueprint();
    void CleanActionPromptList();
    void ClearActionPromptList();
    void CleanInfoPromptList();
    void ClearInfoPromptList();
public:
protected:
    static void AddTutorialPrompt(SNIPER2_HUD_PROMPT_ID eID, const bool bIsHighPriorityPrompt, const bool bUseTimer, const wchar_t *szString, unsigned int uAssociatedEntity);
    static bool CanAddTutorialPrompt(const bool bIsHighPriorityPrompt);
    static bool IsControlEnabled(const unsigned int uControl);
    static void AddPrompt_Internal(Sniper2_Actor_HUDPromptHandler::HUD_Prompt &xNewPrompt);
    static void InitDefaultPromptData(Sniper2_Actor_HUDPromptHandler::HUD_Prompt &xPrompt, SNIPER2_HUD_PROMPT_TYPE eType, SNIPER2_HUD_PROMPT_ID eID);
    static const wchar_t *GetWeaponNameFromWeaponPrompt(const Sniper2_Actor_HUDPromptHandler::HUD_Weapon_Prompt &xWeaponPrompt);
    static const wchar_t *GetItemNameFromItemPrompt(const Sniper2_Actor_HUDPromptHandler::HUD_Ammo_Prompt &xAmmoPrompt);
    static const wchar_t *GetStringFromBlueprint(unsigned int uBlueprintType, unsigned int uBlueprintId);
private:
    static Sniper2_Actor_HUDPromptHandler *s_pxPromptHandler;
    /* 0x0000 */ unsigned int m_uActionPromptCount;
    /* 0x0004 */ unsigned int m_uInfoPromptCount;
    /* 0x0008 */ unsigned int m_uMaxActionPromptCount;
    /* 0x000C */ float m_fAmmoPromptDisplayTime;
    /* 0x0010 */ float m_fSkipCutsceneDisplayTime;
    /* 0x0014 */ float m_fTutorialPromptDisplayTime;
    /* 0x0018 */ Sniper2_Actor_HUDPromptHandler::HUD_Prompt *m_pxHeadOfActionPromptList;
    /* 0x001C */ Sniper2_Actor_HUDPromptHandler::HUD_Prompt *m_pxTailOfActionPromptList;
    /* 0x0020 */ Sniper2_Actor_HUDPromptHandler::HUD_Prompt *m_pxHeadOfInfoPromptList;
    /* 0x0024 */ Sniper2_Actor_HUDPromptHandler::HUD_Prompt *m_pxTailOfInfoPromptList;
    /* 0x0028 */ Sniper2_Actor_HUDPromptHandler::HUD_Prompt *m_pxCurrentTutorialPrompt;
    /* 0x002C */ Sniper2_Actor_HUDPromptHandler::HUD_Prompt *m_pxCurrentPriorityTutorialPrompt;
    static bool s_bDisplayPriorityPrompt;
};
