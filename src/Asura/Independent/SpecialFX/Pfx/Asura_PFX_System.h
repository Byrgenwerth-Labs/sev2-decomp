#pragma once
#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Core/Resources/Asura_ResourceSetWithOverride.h"
static const char *szPFX_EFFECT_STATS_LOGFILE = "logfiles\\pfx_effect_stats.txt";
class Asura_Bounding_Box;
template <typename T> class Asura_Collection_Vector;
template <typename T> class Asura_LockFreePipe;
class Asura_Matrix_3x3;
class Asura_PFX_Effect;
class Asura_PFX_Effect_Template;
class Asura_PFX_Particle_Template;
class Asura_PFX_RenderQueue;
class Asura_PFX_Source;
class Asura_RGBA;
template <typename T1, typename T2, typename T3> class Asura_TemplateTree;
struct Asura_TemplateTree_DefaultCompareFunction;
class Asura_Vector_3;
static const char *szPFX_SOURCE_STATS_LOGFILE = "logfiles\\pfx_source_stats.txt";
// pdbx: 0xDD3F, 56 bytes
struct Asura_PFX_SetPosAndOri_Command {
    // match: 0x01201F70
    Asura_PFX_SetPosAndOri_Command()
        : m_uEffectID(0u), m_xPos(Asura_Maths::ZeroVector3), m_xOri(Asura_Maths::IdentityMatrix3x3), m_bSetOri(false), m_bTeleport(false)
    { }
    // match: 0x01203560
    Asura_PFX_SetPosAndOri_Command(const unsigned int uEffectID, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 *pxOri, bool bTeleport)
        : m_uEffectID(uEffectID), m_xPos(xPos), m_xOri(pxOri ? *pxOri : Asura_Maths::IdentityMatrix3x3), m_bSetOri(pxOri != NULL), m_bTeleport(bTeleport)
    { }
    /* 0x0000 */ unsigned int m_uEffectID;
    /* 0x0004 */ Asura_Vector_3 m_xPos;
    /* 0x0010 */ Asura_Matrix_3x3 m_xOri;
    /* 0x0034 */ bool m_bSetOri;
    /* 0x0035 */ bool m_bTeleport;
};

// pdbx: 0xDE60, 1 bytes
class Asura_PFX_System {
public:
    struct Asura_PFX_Deferred_Command;
    struct Asura_PFX_OneShotPFXSound;
    struct Asura_PFX_Deferred_Command {
        Asura_PFX_Deferred_Command();
        Asura_PFX_Deferred_Command(ASURA_PFX_DEFERRED_COMMAND_ID eCommandID, const unsigned int uEffectID);
        /* 0x0000 */ ASURA_PFX_DEFERRED_COMMAND_ID m_eCommandID;
        /* 0x0004 */ unsigned int m_uEffectID;
    };
    struct Asura_PFX_OneShotPFXSound {
        Asura_PFX_OneShotPFXSound();
        Asura_PFX_OneShotPFXSound(const unsigned int uHash, const Asura_Vector_3 &xPos);
        /* 0x0000 */ unsigned int m_uSoundEventHash;
        /* 0x0004 */ Asura_Vector_3 m_xPosition;
    };
    typedef void __cdecl ParticleColourOverrideHook(const Asura_PFX_Effect *, const Asura_PFX_Particle_Template *, unsigned int, Asura_RGBA &);
    typedef void __cdecl PFXRenderStateOverrideHook();
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void ClearAllEffects();
    static void FlushAllEffects();
    static void Update();
    static void UpdateDependencies();
    static void Render(ASURA_PFX_RENDER_TYPE eRenderType);
    // match: 0x012030D0
    static unsigned int GetNumEffects() { return s_xEffectTreeAll.GetNumberOfNodes(); }
    static bool CanCreateEffect();
    static Asura_PFX_Effect *GetEffectFromMainUpdate(unsigned int uEffectID);
    // match: 0x00B9BA90
    static bool DoesEffectExist(unsigned int uEffectID) { return GetEffect(uEffectID) != NULL; }
    static bool SetEffectPosition(unsigned int &uEffectID, const Asura_Vector_3 &xPosition, bool bTeleport);
    static bool SetEffectPosition(unsigned int &uEffectID, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, bool bTeleport);
    static bool SetEffectPosition(unsigned int &uEffectID, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, bool bTeleport);
    static void StartEffect(unsigned int uEffectID);
    static void StopEffect(unsigned int uEffectID, bool bImmediate);
    static void DestroyEffect(unsigned int &uEffectID);
    static void SetEffectInvisibleByAttachment(unsigned int uEffectID, bool bInvisible);
    static void UpdateEffect(unsigned int uEffectID, bool bShouldRun, const Asura_Vector_3 &xPosition, bool bTeleport);
    static void UpdateEffect(unsigned int, bool, const Asura_Vector_3 &, const Asura_Matrix_3x3 &, bool);
    static const Asura_Bounding_Box *GetEffectBB(unsigned int uEffectID);
    static const Asura_PFX_Effect_Template *GetTemplateFromEffect(unsigned int uEffectID);
    static float GetEffectAge(unsigned int uEffectID);
    static ASURA_PFX_EFFECT_STATE GetEffectState(unsigned int uEffectID);
    static unsigned int RegisterEffect(Asura_PFX_Effect *pxEffect);
    // match: 0x011EC520
    static void AddEffectToMainUpdate(Asura_PFX_Effect *pxEffect) { AddEffectToTree(pxEffect, s_xEffectTreeMainUpdate, true); }
    static void AddEffectToThreadedUpdate(Asura_PFX_Effect *pxEffect);
    // match: 0x011EC580
    static void AddEffectToSoundUpdate(Asura_PFX_Effect *pxEffect, bool bWarnIfAlreadyInTree) { AddEffectToTree(pxEffect, s_xEffectTreeSoundUpdate, bWarnIfAlreadyInTree); }
    // match: 0x011EC5E0
    static void AddEffectToPhotonUpdate(Asura_PFX_Effect *pxEffect, bool bWarnIfAlreadyInTree) { AddEffectToTree(pxEffect, s_xEffectTreePhotonUpdate, bWarnIfAlreadyInTree); }
    // match: 0x011EC640
    static void AddEffectToLightingUpdate(Asura_PFX_Effect *pxEffect, bool bWarnIfAlreadyInTree) { AddEffectToTree(pxEffect, s_xEffectTreeLightingUpdate, bWarnIfAlreadyInTree); }
    // match: 0x011EC6A0
    static void AddEffectToBBUpdate(Asura_PFX_Effect *pxEffect, bool bWarnIfAlreadyInTree) { AddEffectToTree(pxEffect, s_xEffectTreeBBUpdate, bWarnIfAlreadyInTree); }
    static void AddSourceToRenderQueue(ASURA_PFX_RENDER_TYPE eType, Asura_PFX_Source *pxSource, unsigned int uSourceIndex);
    static void Platform_BeginUpdate();
    static void Platform_EndUpdate();
    static void Platform_BeginRender();
    static void Platform_EndRender();
    static bool Platform_SupportsHeatHaze();
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static bool IsRenderingHeatHazeSources();
    static ASURA_PFX_RENDER_TYPE GetCurrentRenderType();
    static void SetRenderstateOverrideHook(void (__cdecl *const)());
    static void SetParticleColourOverrideHook(void (__cdecl *const)(const Asura_PFX_Effect *, const Asura_PFX_Particle_Template *, unsigned int, Asura_RGBA &));

































































    // match: 0x014E5910
    static void SetClearTemplatesOnReset(bool bClear) { s_bClearTemplatesOnReset = bClear; }
    static void (__cdecl *GetRenderStateOverride())();
    static void (__cdecl *GetParticleColourOverride())(const Asura_PFX_Effect *, const Asura_PFX_Particle_Template *, unsigned int, Asura_RGBA &);

    static bool QueueOneShotSoundEvent(const unsigned int uSoundEvent, const Asura_Vector_3 &xPosition);
    static bool PlayOneShotSoundEvent(const unsigned int uSoundEvent, const Asura_Vector_3 &xPosition);
    // match: 0x011FC650
    static const Asura_Vector_3 &GetAffectorVelocity() { return s_xAffectorVelocity; }
    // match: 0x011EB3E0
    static float GetMaxLightingLuminance() { return s_fMaxLightingLuminance; }
private:
    static void RenderHeatHaze();
    static Asura_PFX_Effect *GetEffect(unsigned int uEffectID);
public:
private:
    static void ClearAllTemplates();
    static void AddEffectToTree(Asura_PFX_Effect *pxEffect, Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> &xTree, bool bWarnIfAlreadyInTree);
    static void RemoveEffect(Asura_PFX_Effect *pxEffect);
    static bool AddEffectCommand(ASURA_PFX_DEFERRED_COMMAND_ID eCommand, unsigned int uEffectID);
    static void MultithreadedUpdateTask(unsigned int uSlot, unsigned int uNumberToProcess, unsigned int uTotalArraySize, void *pUserData);
    static void Platform_MultithreadedUpdateTaskFinish(unsigned int uSlot, void *pUserData);
    static void UpdateAffectorVelocity();
    static unsigned int s_uNextEffectID;
    static bool s_bIsRenderingHeatHazeSources;
    static Asura_PFX_RenderQueue *s_apxRenderQueues[5];
    static ASURA_PFX_RENDER_TYPE s_eCurrentRenderType;
    static bool s_bClearTemplatesOnReset;
    static Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> s_xEffectTreeAll;
    static Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> s_xEffectTreeMainUpdate;
    static Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> s_xEffectTreeSoundUpdate;
    static Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> s_xEffectTreePhotonUpdate;
    static Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> s_xEffectTreeLightingUpdate;
    static Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> s_xEffectTreeBBUpdate;
    static Asura_Collection_Vector<Asura_PFX_Effect *> s_xEffectTreeThreadedUpdate;
    static Asura_LockFreePipe<Asura_PFX_System::Asura_PFX_Deferred_Command> s_xEffectCommandQueue;
    static Asura_LockFreePipe<Asura_PFX_System::Asura_PFX_OneShotPFXSound> s_xOneShotPFXQueue;
    static Asura_LockFreePipe<Asura_PFX_SetPosAndOri_Command> s_xSetPosAndOriQueue;
    static void (__cdecl *s_pfnParticleColourOverride)(const Asura_PFX_Effect *, const Asura_PFX_Particle_Template *, unsigned int, Asura_RGBA &);
    static void (__cdecl *s_pfnRenderStateOverride)();
    static Asura_Vector_3 s_xAffectorVelocity;
    static float s_fMaxLightingLuminance;
};
// match: 0x01202000
inline Asura_PFX_System::Asura_PFX_Deferred_Command::Asura_PFX_Deferred_Command()
    : m_eCommandID(ASURA_PFX_DEFERRED_INVALID), m_uEffectID(0u)
{ }
// match: 0x01204040
inline Asura_PFX_System::Asura_PFX_Deferred_Command::Asura_PFX_Deferred_Command(ASURA_PFX_DEFERRED_COMMAND_ID eCommandID, const unsigned int uEffectID)
    : m_eCommandID(eCommandID), m_uEffectID(uEffectID)
{ }

// match: 0x01202050
inline Asura_PFX_System::Asura_PFX_OneShotPFXSound::Asura_PFX_OneShotPFXSound()
    : m_uSoundEventHash(0u), m_xPosition(Asura_Maths::ZeroVector3)
{ }
// match: 0x01203D50
inline Asura_PFX_System::Asura_PFX_OneShotPFXSound::Asura_PFX_OneShotPFXSound(const unsigned int uHash, const Asura_Vector_3 &xPos)
    : m_uSoundEventHash(uHash), m_xPosition(xPos)
{ }
