#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_RenderQueue.h"
#include "SpecialFX/Pfx/Asura_PFX_Source.h"
#include "SpecialFX/Pfx/Asura_PFX_Templates.h"
#include "SpecialFX/Pfx/Asura_PFX_Template_Storage.h"
#include "Affectors/Asura_Affector_System.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Core/Asura_Atomic.h"
#include "Core/Threads/Asura_LockFreePipe.h"
#include "Core/Threads/Asura_Task_Array.h"
#include "Core/Threads/Asura_Task_System.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Debugging/Asura_Logfile.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Render.h"
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#define ASURA_PFX_MAX_ACTIVE_EFFECTS 1024





// data: 0x01A30684
static bool dbg_bEnablePFXHeatHaze = true;
// data: 0x01A30685
static bool dbg_bEnablePFXUpdate = true;
// data: 0x01A30686
static bool dbg_bEnablePFXRender = true;
// data: 0x01A30687
static bool g_bDumpOnRenderQueueFull = true;
// data: 0x01BEE750
static bool g_bDumpPFXStats = false;
// data: 0x01BEE760
static Asura_Task_Array *g_pxUpdateTask = NULL;
// data: 0x01BEE764
static unsigned int g_uMultithreadedEffectIndex = 0u;

// data: 0x01BEE74C
unsigned int Asura_PFX_System::s_uNextEffectID = 0u;
// data: 0x01BEE751
bool Asura_PFX_System::s_bIsRenderingHeatHazeSources = false;
// data: 0x01BEE738
Asura_PFX_RenderQueue *Asura_PFX_System::s_apxRenderQueues[5] = { NULL, NULL, NULL, NULL, NULL };
// data: 0x01BEE754
ASURA_PFX_RENDER_TYPE Asura_PFX_System::s_eCurrentRenderType = ASURA_PFX_RENDER_NORMAL;
// data: 0x01A30688
bool Asura_PFX_System::s_bClearTemplatesOnReset = true;
// data: 0x01A3068C
float Asura_PFX_System::s_fMaxLightingLuminance = 1.0f;
// data: 0x01BEE758
void (__cdecl *Asura_PFX_System::s_pfnParticleColourOverride)(const Asura_PFX_Effect *, const Asura_PFX_Particle_Template *, unsigned int, Asura_RGBA &) = NULL;
// data: 0x01BEE75C
void (__cdecl *Asura_PFX_System::s_pfnRenderStateOverride)() = NULL;




// data: 0x01BEE780
Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> Asura_PFX_System::s_xEffectTreeAll;
// data: 0x01BEE7A0
Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> Asura_PFX_System::s_xEffectTreeMainUpdate;
// data: 0x01BEE7C0
Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> Asura_PFX_System::s_xEffectTreeSoundUpdate;
// data: 0x01BEE7E0
Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> Asura_PFX_System::s_xEffectTreePhotonUpdate;
// data: 0x01BEE800
Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> Asura_PFX_System::s_xEffectTreeLightingUpdate;
// data: 0x01BEE820
Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> Asura_PFX_System::s_xEffectTreeBBUpdate;
// data: 0x01BEE840
Asura_Collection_Vector<Asura_PFX_Effect *> Asura_PFX_System::s_xEffectTreeThreadedUpdate(ASURA_PFX_MAX_ACTIVE_EFFECTS);
// data: 0x01BEE850
Asura_LockFreePipe<Asura_PFX_System::Asura_PFX_Deferred_Command> Asura_PFX_System::s_xEffectCommandQueue(1024);
// data: 0x01BEE868
Asura_LockFreePipe<Asura_PFX_System::Asura_PFX_OneShotPFXSound> Asura_PFX_System::s_xOneShotPFXQueue(32);
// data: 0x01BEE880
Asura_LockFreePipe<Asura_PFX_SetPosAndOri_Command> Asura_PFX_System::s_xSetPosAndOriQueue(1024);


// data: 0x01BEE898
Asura_Vector_3 Asura_PFX_System::s_xAffectorVelocity(0.0f, 0.0f, 0.0f);




// match: 0x012021C0
static void StartUpdateProfiling()
{

    Asura_CPUProfile_Renderer::SetName(6, "PFX Update");
    Asura_CPUProfile_Renderer::StartProfile(6);
}
// match: 0x01202220
static void StopUpdateProfiling()
{

    Asura_CPUProfile_Renderer::StopProfile(6);

}



// match: 0x01201300
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_PFX_System::Initialise
void Asura_PFX_System::Initialise()
{


    s_uNextEffectID = 1u;
    s_bIsRenderingHeatHazeSources = false;








    Asura_CommandConsole::AddVar(L"Render.PFX.MaxLightingLuminance", &s_fMaxLightingLuminance, 0.1f, 16.0f);
    Asura_CommandConsole::AddVar(L"Render.PFX.DumpStats", &g_bDumpPFXStats);



    g_pxUpdateTask = new Asura_Task_Array(Asura_Task_System::GetNumberOfWorkerThreads(), 1u, MultithreadedUpdateTask, NULL);










    s_apxRenderQueues[ASURA_PFX_RENDER_NORMAL] = new Asura_PFX_RenderQueue(2048u);

    s_apxRenderQueues[ASURA_PFX_RENDER_HUD] = new Asura_PFX_RenderQueue(128u);
    s_apxRenderQueues[ASURA_PFX_RENDER_SKYBOX] = new Asura_PFX_RenderQueue(128u);
    s_apxRenderQueues[ASURA_PFX_RENDER_PROJECT] = new Asura_PFX_RenderQueue(128u);
    s_apxRenderQueues[ASURA_PFX_RENDER_WATER_DISTORTER] = new Asura_PFX_RenderQueue(128u);

    Platform_Initialise();
}
































// match: 0x01201640
// Asura_PFX_System::Shutdown
void Asura_PFX_System::Shutdown()
{


    if (g_pxUpdateTask != NULL) {

        delete g_pxUpdateTask;
        g_pxUpdateTask = NULL;
    }
    Platform_Shutdown();

    for (unsigned int u = 0u; u < NUM_ASURA_PFX_RENDER_TYPES; ++u) {
        delete s_apxRenderQueues[u];
        s_apxRenderQueues[u] = NULL;
    }
    ClearAllEffects();

    ClearAllTemplates();
}





// match: 0x01201810
// Asura_PFX_System::Reset
void Asura_PFX_System::Reset()
{
    Platform_Reset();
    ClearAllEffects();




    if (s_bClearTemplatesOnReset) {

        ClearAllTemplates();


    }
}

// match: 0x01201870
// Asura_PFX_System::UpdateDependencies
void Asura_PFX_System::UpdateDependencies()
{
    if (!dbg_bEnablePFXUpdate) {
        return;
    }
    StartUpdateProfiling();
    UpdateAffectorVelocity();
    {
        Asura_TemplateTree_Iterator<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> xIterator(s_xEffectTreeAll);
        for (; !xIterator.Done(); xIterator.Next()) {
            Asura_PFX_Effect **ppxEffect = xIterator.GetCurrent();
            Asura_PFX_Effect *pxEffect = (ppxEffect == NULL) ? NULL : *ppxEffect;
            if (pxEffect != NULL && pxEffect->IsDestroyed()) {
                RemoveEffect(pxEffect);
            }
        }
    }
    {
        Asura_PFX_OneShotPFXSound xSound;
        while (s_xOneShotPFXQueue.TryToGet(xSound)) {
            PlayOneShotSoundEvent(xSound.m_uSoundEventHash, xSound.m_xPosition);
        }
    }
    {
        Asura_PFX_SetPosAndOri_Command xMoveCommand;
        while (s_xSetPosAndOriQueue.TryToGet(xMoveCommand)) {
            Asura_PFX_Effect *pxEffect = GetEffect(xMoveCommand.m_uEffectID);
            if (pxEffect != NULL) {
                pxEffect->ProcessSetPosAndOriCommand(xMoveCommand);
            }
        }
    }
    {
        Asura_PFX_Deferred_Command xCommand;
        while (s_xEffectCommandQueue.TryToGet(xCommand)) {
            Asura_PFX_Effect *pxEffect = GetEffect(xCommand.m_uEffectID);
            if (pxEffect != NULL) {
                if (xCommand.m_eCommandID == ASURA_PFX_DEFERRED_CREATE) {
                    s_xEffectTreeThreadedUpdate.PushBack(pxEffect);
                    pxEffect->OnAddToThreadedUpdate();
                } else {
                    pxEffect->ProcessDeferredCommand(xCommand.m_eCommandID);
                }
            }
        }
    }
    {
        Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> &xSoundUpdateTree = s_xEffectTreeSoundUpdate;
        Asura_TemplateTree_Iterator<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> xIterator(xSoundUpdateTree);
        for (; !xIterator.Done(); xIterator.Next()) {
            Asura_PFX_Effect **ppxEffect = xIterator.GetCurrent();
            Asura_PFX_Effect *pxEffect = (ppxEffect != NULL) ? *ppxEffect : NULL;
            if (pxEffect != NULL) {
                pxEffect->UpdateSound();
            }
        }
    }
    {
        Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> &xPhotonUpdateTree = s_xEffectTreePhotonUpdate;
        Asura_TemplateTree_Iterator<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> xIterator(xPhotonUpdateTree);
        for (; !xIterator.Done(); xIterator.Next()) {
            Asura_PFX_Effect **ppxEffect = xIterator.GetCurrent();
            Asura_PFX_Effect *pxEffect = (ppxEffect != NULL) ? *ppxEffect : NULL;
            if (pxEffect != NULL) {
                if (!pxEffect->UpdatePhotons()) {
                    s_xEffectTreePhotonUpdate.DeleteNode(pxEffect->GetID());
                }
            }
        }
    }
    if (g_bDumpPFXStats) {
        __Asura_Logfile_Retail_Clear(szPFX_EFFECT_STATS_LOGFILE);
        __Asura_Logfile_Retail_Clear(szPFX_SOURCE_STATS_LOGFILE);

        const char *szHeader = "ID\tGUID\tTemplate %s\tParticles\tMax particles\tState\tVisible\tUpdating\n";

        __Asura_LogfileOutput(szPFX_EFFECT_STATS_LOGFILE, szHeader, "Name");
        __Asura_LogfileOutput(szPFX_SOURCE_STATS_LOGFILE, szHeader, "Name");

        {
            Asura_TemplateTree_Iterator<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> xIterator(s_xEffectTreeAll);
            for (; !xIterator.Done(); xIterator.Next()) {
                Asura_PFX_Effect **ppxEffect = xIterator.GetCurrent();
                Asura_PFX_Effect *pxEffect = (ppxEffect == NULL) ? NULL : *ppxEffect;
                if (pxEffect != NULL) {
                    pxEffect->DumpStats();
                }
            }
        }

        const float fRatio = (g_uParticlesAllocatedInSources != 0u) ? (static_cast<float>(g_uParticlesUsedInSources) / static_cast<float>(g_uParticlesAllocatedInSources)) : 0.0f;
        __Asura_LogfileOutput(szPFX_EFFECT_STATS_LOGFILE, "\ntotals: %u\t%u\t%.1f\n", g_uParticlesUsedInSources, g_uParticlesAllocatedInSources, Asura_Maths::FtoD(fRatio));
        g_bDumpPFXStats = false;
    }
    StopUpdateProfiling();
}



















































// match: 0x01202270
// Asura_PFX_System::Update
void Asura_PFX_System::Update()
{
    if (!dbg_bEnablePFXUpdate) {
        return;
    }
    StartUpdateProfiling();
    FlushAllEffects();
    Platform_BeginUpdate();
    g_uMultithreadedEffectIndex = 0u;
    if (g_pxUpdateTask == NULL) {



        g_pxUpdateTask = new Asura_Task_Array(Asura_Task_System::GetNumberOfWorkerThreads(), 1u, MultithreadedUpdateTask, NULL);
    }
    g_pxUpdateTask->SubmitTask();

    StopUpdateProfiling();

}


// match: 0x01202380
// Asura_PFX_System::MultithreadedUpdateTask
void Asura_PFX_System::MultithreadedUpdateTask(unsigned int uSlot, unsigned int uNumberToProcess, unsigned int uTotalArraySize, void *pUserData)
{
    const unsigned int uEffectCount = s_xEffectTreeThreadedUpdate.GetSize();
    while (true) {

        const unsigned int uEffectIndex = Asura_Atomic::Increment(g_uMultithreadedEffectIndex) - 1;
        if (uEffectIndex >= uEffectCount) {

            break;
        }
        Asura_PFX_Effect *pxEffect = s_xEffectTreeThreadedUpdate[uEffectIndex];
        if (pxEffect != NULL && pxEffect->GetState() <= ASURA_PFX_EFFECT_STOPPING) {
            pxEffect->Update();
        }
    }
    Platform_MultithreadedUpdateTaskFinish(uSlot, pUserData);
}







// match: 0x01202460
// Asura_PFX_System::AddSourceToRenderQueue
void Asura_PFX_System::AddSourceToRenderQueue(ASURA_PFX_RENDER_TYPE eType, Asura_PFX_Source *pxSource, unsigned int uSourceIndex)
{






    ASURA_ASSERTF(0 <= eType && eType < NUM_ASURA_PFX_RENDER_TYPES, "Invalid PFX render type %u", eType);
    ASURA_ASSERTF(s_apxRenderQueues[eType], "Render queue %u has not been allocated.", eType);
    s_apxRenderQueues[eType]->AddToQueue(pxSource, uSourceIndex);
}
// match: 0x012025C0
// Asura_PFX_System::Render
void Asura_PFX_System::Render(ASURA_PFX_RENDER_TYPE eRenderType)
{
    s_eCurrentRenderType = eRenderType;
    StartUpdateProfiling();
    if (eRenderType == ASURA_PFX_RENDER_SKYBOX) {
        Asura_TemplateTree_Iterator<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> xIterator(s_xEffectTreeMainUpdate);
        for (; !xIterator.Done(); xIterator.Next()) {
            Asura_PFX_Effect **ppxEffect = xIterator.GetCurrent();
            Asura_PFX_Effect *pxEffect = (ppxEffect != NULL) ? *ppxEffect : NULL;
            if (pxEffect != NULL && pxEffect->GetState() <= ASURA_PFX_EFFECT_STOPPING) {
                pxEffect->Update();
            }
        }
    }
    if (g_pxUpdateTask != NULL) {
        g_pxUpdateTask->YieldUntilTaskFinished();
    }
    StopUpdateProfiling();
    if (g_bDumpOnRenderQueueFull) {
        if (s_apxRenderQueues[eRenderType]->IsFull()) {
            g_bDumpPFXStats = true;
            g_bDumpOnRenderQueueFull = false;
        }
    }

    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_PFX)) {

        s_apxRenderQueues[eRenderType]->Clear();
        return;
    }
    if (!dbg_bEnablePFXRender) {
        return;
    }

    StartUpdateProfiling();
    {
        Asura_TemplateTree_Iterator<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> xIterator(s_xEffectTreeBBUpdate);
        for (; !xIterator.Done(); xIterator.Next()) {
            Asura_PFX_Effect **ppxEffect = xIterator.GetCurrent();
            Asura_PFX_Effect *pxEffect = (ppxEffect != NULL) ? *ppxEffect : NULL;
            if (pxEffect != NULL) {
                pxEffect->UpdateThreadSafeBB();
            }
        }
    }
    StopUpdateProfiling();


    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {

        Asura_CPUProfile_Renderer::SetName(7, "SpecialFX - PFX Render");
        Asura_CPUProfile_Renderer::StartProfile(7);
    }

    Platform_BeginRender();

    s_apxRenderQueues[eRenderType]->Render();

    Platform_EndRender();


    RenderHeatHaze();

    s_eCurrentRenderType = ASURA_PFX_RENDER_NORMAL;


    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {

        Asura_CPUProfile_Renderer::StopProfile(7);

    }
}





























// match: 0x01202980
// Asura_PFX_System::RemoveEffect
void Asura_PFX_System::RemoveEffect(Asura_PFX_Effect *pxEffect)
{
    ASURA_ASSERT(pxEffect, "NULL pointer passed to Asura_PFX_System::RemoveEffect");
    if (pxEffect == NULL) {
        return;
    }
    const unsigned int uEffectID = pxEffect->GetID();



    if (!s_xEffectTreeAll.DeleteNode(uEffectID)) {
        ASURA_ASSERT(0, "Effect not found in tree");
    }
    s_xEffectTreeMainUpdate.DeleteNode(uEffectID);
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_PFX_Effect *> > xFindIt = s_xEffectTreeThreadedUpdate.FindIterator(pxEffect);
    s_xEffectTreeThreadedUpdate.Erase(xFindIt);
    s_xEffectTreeSoundUpdate.DeleteNode(uEffectID);
    s_xEffectTreePhotonUpdate.DeleteNode(uEffectID);
    s_xEffectTreeLightingUpdate.DeleteNode(uEffectID);
    s_xEffectTreeBBUpdate.DeleteNode(uEffectID);

    delete pxEffect;
}

// match: 0x01202BD0
// Asura_PFX_System::ClearAllEffects
void Asura_PFX_System::ClearAllEffects()
{
    s_bIsRenderingHeatHazeSources = false;
    if (g_pxUpdateTask != NULL) {
        g_pxUpdateTask->YieldUntilTaskFinished();
    }
    Asura_PFX_OneShotPFXSound xDummySound;
    Asura_PFX_Deferred_Command xDummyCommand;
    Asura_PFX_SetPosAndOri_Command xDummyMoveCommand;
    while (s_xOneShotPFXQueue.TryToGet(xDummySound)) {
    }
    while (s_xEffectCommandQueue.TryToGet(xDummyCommand)) {
    }
    while (s_xSetPosAndOriQueue.TryToGet(xDummyMoveCommand)) {
    }
    {
        Asura_TemplateTree_Iterator<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> xIterator(s_xEffectTreeAll);
        for (; !xIterator.Done(); xIterator.Next()) {
            Asura_PFX_Effect **ppxEffect = xIterator.GetCurrent();
            Asura_PFX_Effect *pxEffect = (ppxEffect == NULL) ? NULL : *ppxEffect;
            delete pxEffect;
        }
    }
    s_xEffectTreeAll.Reset();
    s_xEffectTreeMainUpdate.Reset();
    s_xEffectTreeSoundUpdate.Reset();
    s_xEffectTreePhotonUpdate.Reset();
    s_xEffectTreeLightingUpdate.Reset();
    s_xEffectTreeBBUpdate.Reset();
    s_xEffectTreeThreadedUpdate.Clear();
    for (unsigned int u = 0u; u < NUM_ASURA_PFX_RENDER_TYPES; ++u) {
        if (s_apxRenderQueues[u] != NULL) {
            s_apxRenderQueues[u]->Clear();
        }
    }
}










// match: 0x01202EF0
// Asura_PFX_System::FlushAllEffects
void Asura_PFX_System::FlushAllEffects()
{
    if (g_pxUpdateTask != NULL) {
        g_pxUpdateTask->YieldUntilTaskFinished();
    }
    for (unsigned int u = 0u; u < NUM_ASURA_PFX_RENDER_TYPES; ++u) {
        if (s_apxRenderQueues[u] != NULL) {
            s_apxRenderQueues[u]->Clear();
        }
    }
}

































// match: 0x01202F90
// Asura_PFX_System::CanCreateEffect
bool Asura_PFX_System::CanCreateEffect()
{




    if (!s_xEffectTreeAll.CanAddNode()) {

        ASURA_ASSERT(0, "Attempting to create a PFX effect while iterating over the effects");
        return false;
    }
    const unsigned int uNumEffects = GetNumEffects();
    ASURA_ASSERT(uNumEffects < ASURA_PFX_MAX_ACTIVE_EFFECTS, "Too many PFX effects active");

    return uNumEffects < ASURA_PFX_MAX_ACTIVE_EFFECTS;
}







// match: 0x01203120
// Asura_PFX_System::RenderHeatHaze
void Asura_PFX_System::RenderHeatHaze()
{
    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {

        Asura_CPUProfile_Renderer::SetName(8, "SpecialFX - HeatHaze PFX Render");
        Asura_CPUProfile_Renderer::StartProfile(8);
    }

    s_bIsRenderingHeatHazeSources = true;

    Asura_PFX_RenderQueue *pxRenderQueue = s_apxRenderQueues[s_eCurrentRenderType];

    if (Platform_SupportsHeatHaze() && dbg_bEnablePFXHeatHaze) {
        if (!pxRenderQueue->IsEmpty()) {
            Platform_BeginRender();
            pxRenderQueue->RenderHeatHaze();
            Platform_EndRender();
        }
    }









    pxRenderQueue->Clear();

    s_bIsRenderingHeatHazeSources = false;


    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX()) {

        Asura_CPUProfile_Renderer::StopProfile(8);

    }
}
// match: 0x01203270
// Asura_PFX_System::GetEffect
Asura_PFX_Effect *Asura_PFX_System::GetEffect(unsigned int uEffectID)
{
    if (uEffectID == 0u) {
        return NULL;
    } else {
        Asura_PFX_Effect **ppxEffect = s_xEffectTreeAll.GetData(uEffectID, true);
        Asura_PFX_Effect *pxEffect = (ppxEffect == NULL) ? NULL : *ppxEffect;
        return pxEffect;
    }
}



// match: 0x01203310
// Asura_PFX_System::GetEffectFromMainUpdate
Asura_PFX_Effect *Asura_PFX_System::GetEffectFromMainUpdate(unsigned int uEffectID)
{
    if (uEffectID == 0u) {
        return NULL;
    } else {
        Asura_PFX_Effect **ppxEffect = s_xEffectTreeMainUpdate.GetData(uEffectID, true);
        Asura_PFX_Effect *pxEffect = (ppxEffect == NULL) ? NULL : *ppxEffect;
        return pxEffect;
    }
}







// match: 0x012033B0
// Asura_PFX_System::SetEffectInvisibleByAttachment
void Asura_PFX_System::SetEffectInvisibleByAttachment(unsigned int uEffectID, bool bInvisible)
{
    AddEffectCommand(bInvisible ? ASURA_PFX_DEFERRED_INVISIBLE_BY_ATTACHMENT : ASURA_PFX_DEFERRED_VISIBLE_BY_ATTACHMENT, uEffectID);
}
// match: 0x01203410
bool Asura_PFX_System::SetEffectPosition(unsigned int &uEffectID, const Asura_Vector_3 &xPosition, bool bTeleport)
{
    if (GetEffect(uEffectID)) {
        Asura_PFX_SetPosAndOri_Command xCommand(uEffectID, xPosition, NULL, bTeleport);



        if (!s_xSetPosAndOriQueue.TryToAdd(xCommand)) {
            ASURA_ASSERT(false, "Failed to move PFX effect due to command queue overflow");
        }
        return true;
    } else {
        uEffectID = 0u;
        return false;
    }
}










// match: 0x01203630
// Asura_PFX_System::SetEffectPosition
bool Asura_PFX_System::SetEffectPosition(unsigned int &uEffectID, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, bool bTeleport)
{
    Asura_Matrix_3x3 xOri;
    Asura_Maths::OrientationFromDirection(xOri, xDirection);
    return SetEffectPosition(uEffectID, xPosition, xOri, bTeleport);
}
// match: 0x012036E0
// Asura_PFX_System::SetEffectPosition
bool Asura_PFX_System::SetEffectPosition(unsigned int &uEffectID, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, bool bTeleport)
{
    Asura_PFX_Effect *pxMainThreadEffect = GetEffectFromMainUpdate(uEffectID);
    if (pxMainThreadEffect != NULL) {

        pxMainThreadEffect->SetPosition(xPosition, xDirection, bTeleport);
        return true;
    } else if (GetEffect(uEffectID)) {

        Asura_PFX_SetPosAndOri_Command xCommand(uEffectID, xPosition, &xDirection, bTeleport);


        if (!s_xSetPosAndOriQueue.TryToAdd(xCommand)) {

            ASURA_ASSERT(false, "Failed to move PFX effect due to command queue overflow");
        }
        return true;
    } else {
        uEffectID = 0u;
        return false;
    }
}










// match: 0x01203870
void Asura_PFX_System::StartEffect(unsigned int uEffectID)
{
    AddEffectCommand(ASURA_PFX_DEFERRED_START, uEffectID);
}
// match: 0x012038C0
void Asura_PFX_System::StopEffect(unsigned int uEffectID, bool bImmediate)
{
    AddEffectCommand(bImmediate ? ASURA_PFX_DEFERRED_STOP_IMMEDIATE : ASURA_PFX_DEFERRED_STOP, uEffectID);
}
// match: 0x01203920
void Asura_PFX_System::DestroyEffect(unsigned int &uEffectID)
{
    if (uEffectID != 0u) {
        AddEffectCommand(ASURA_PFX_DEFERRED_DESTROY, uEffectID);
        uEffectID = 0u;
    }
}

// match: 0x01203990
unsigned int Asura_PFX_System::RegisterEffect(Asura_PFX_Effect *pxEffect)
{
    ASURA_ASSERT(CanCreateEffect(), "Should have checked CanCreateEffect() before creating effect");
    const unsigned int uEffectID = s_uNextEffectID++;
    Asura_PFX_Effect **ppxEffect = s_xEffectTreeAll.AddNode(uEffectID, pxEffect);
    Asura_PFX_Effect *pxRegisteredEffect = (ppxEffect == NULL) ? NULL : *ppxEffect;


    if (pxRegisteredEffect == NULL) {

        ASURA_ASSERT(false, "Effect-ID %d already exsits, cannot register a second time.");
        return 0u;
    } else {
        return uEffectID;
    }
}


// match: 0x01203B10
void Asura_PFX_System::AddEffectToTree(Asura_PFX_Effect *pxEffect, Asura_TemplateTree<unsigned int,Asura_PFX_Effect *,Asura_TemplateTree_DefaultCompareFunction> &xTree, bool bWarnIfAlreadyInTree)
{
    ASURA_ASSERT(pxEffect, "NULL effect passed to Asura_PFX_System::AddEffectToTree");
    if (pxEffect == NULL) {
        return;
    }
    const unsigned int uEffectID = pxEffect->GetID();
    const Asura_PFX_Effect *const *ppxEffect = xTree.AddNode(uEffectID, pxEffect);
    const Asura_PFX_Effect *pxRegisteredEffect = (ppxEffect != NULL) ? *ppxEffect : NULL;








    ASURA_ASSERTF(!bWarnIfAlreadyInTree || pxRegisteredEffect, "Effect-ID %d already in tree, cannot add a second time.", uEffectID);
}
// match: 0x01203CA0
// Asura_PFX_System::QueueOneShotSoundEvent
bool Asura_PFX_System::QueueOneShotSoundEvent(const unsigned int uSoundEvent, const Asura_Vector_3 &xPosition)
{
    Asura_PFX_OneShotPFXSound xSoundItem(uSoundEvent, xPosition);
    return s_xOneShotPFXQueue.TryToAdd(xSoundItem);
}







// match: 0x01203DC0
// Asura_PFX_System::PlayOneShotSoundEvent
bool Asura_PFX_System::PlayOneShotSoundEvent(const unsigned int uSoundEvent, const Asura_Vector_3 &xPosition)
{
    const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSoundEvent);

    if (pxEvent != NULL) {
        ASURA_ASSERT(!pxEvent->IsEndlessPlayback(), "Particle template is using a looping sound event.");
        Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, &xPosition, 1.0f, 999u, 1.0f);
        return true;
    }
    return false;
}


// match: 0x01203EC0
void Asura_PFX_System::AddEffectToThreadedUpdate(Asura_PFX_Effect *pxEffect)
{








    if (!AddEffectCommand(ASURA_PFX_DEFERRED_CREATE, pxEffect->GetID())) {
        ASURA_ASSERT(false, "Failed to add command to PFX effect queue. Falling back to main thread.");
        AddEffectToMainUpdate(pxEffect);
    }
}
// match: 0x01203F90
// Asura_PFX_System::AddEffectCommand
bool Asura_PFX_System::AddEffectCommand(ASURA_PFX_DEFERRED_COMMAND_ID eCommand, unsigned int uEffectID)
{
    Asura_PFX_Deferred_Command xCommand(eCommand, uEffectID);
    if (!s_xEffectCommandQueue.TryToAdd(xCommand)) {
        return false;
    }
    return true;
}










// match: 0x01204090
// Asura_PFX_System::GetEffectBB
const Asura_Bounding_Box *Asura_PFX_System::GetEffectBB(unsigned int uEffectID)
{
    const Asura_PFX_Effect *pxEffect = GetEffect(uEffectID);
    if (pxEffect != NULL) {
        return pxEffect->GetThreadSafeBB();
    }
    return NULL;
}




// match: 0x01204100
// Asura_PFX_System::GetTemplateFromEffect
const Asura_PFX_Effect_Template *Asura_PFX_System::GetTemplateFromEffect(unsigned int uEffectID)
{
    const Asura_PFX_Effect *pxEffect = GetEffect(uEffectID);
    if (pxEffect != NULL) {
        return pxEffect->GetTemplate();
    }
    return NULL;
}
// match: 0x01204170
// Asura_PFX_System::GetEffectAge
float Asura_PFX_System::GetEffectAge(unsigned int uEffectID)
{
    const Asura_PFX_Effect *pxEffect = GetEffect(uEffectID);
    if (pxEffect != NULL) {
        return pxEffect->GetAge();
    }
    return 0.0f;
}
// match: 0x01204220
// Asura_PFX_System::GetEffectState
ASURA_PFX_EFFECT_STATE Asura_PFX_System::GetEffectState(unsigned int uEffectID)
{
    const Asura_PFX_Effect *pxEffect = GetEffect(uEffectID);
    if (pxEffect != NULL) {
        return pxEffect->GetState();
    }
    return ASURA_PFX_EFFECT_DESTROYED;
}
// match: 0x01204290
// Asura_PFX_System::UpdateEffect
void Asura_PFX_System::UpdateEffect(unsigned int uEffectID, bool bShouldRun, const Asura_Vector_3 &xPosition, bool bTeleport)
{
    ASURA_PFX_EFFECT_STATE eState = GetEffectState(uEffectID);
    if (bShouldRun) {
        if (eState != ASURA_PFX_EFFECT_RUNNING) {
            StartEffect(uEffectID);
        }
        SetEffectPosition(uEffectID, xPosition, bTeleport);
        return;
    }
    if (eState == ASURA_PFX_EFFECT_RUNNING) {
        StopEffect(uEffectID, true);
    }
}





// match: 0x01204340
// Asura_PFX_System::ClearAllTemplates
void Asura_PFX_System::ClearAllTemplates()
{
    Asura_PFX_TemplateStorage<Asura_PFX_Effect_Template,9>::Clear();
    Asura_PFX_TemplateStorage<Asura_PFX_Source_Template,10>::Clear();
    Asura_PFX_TemplateStorage<Asura_PFX_Particle_Template,10>::Clear();
    Asura_PFX_TemplateStorage<Asura_PFX_Trail_Template,6>::Clear();
}
// match: 0x012043A0
// Asura_PFX_System::UpdateAffectorVelocity
void Asura_PFX_System::UpdateAffectorVelocity()
{
    s_xAffectorVelocity = Asura_Affector_System::CalculateGlobalDirectionalAffectorForce();
}
