#include "Core/Axon_System.h"
#include "AI/Asura_AI_Navigation.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplate_System.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_Scheduler.h"
#include "Core/Asura_Timers.h"
#include "Core/Axon_Brain.h"
#include "Core/Axon_Messages.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Entity/Asura_Entity_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"
#include "Core/Axon_Sound_Registry.h"







































































// data: 0x01E6B148
Axon_System *Axon_System::s_pxAxonSystem = NULL;
// data: 0x01E6B14C
Axon_Sound_Registry *Axon_System::s_pxSoundRegistry = NULL;
// data: 0x01E6B150
Axon_Move_Registry *Axon_System::s_pxMoveRegistry = NULL;
// data: 0x01E6B154
unsigned int Axon_Move_Registry::s_uBuildNameListIndex = 0;
// data: 0x01E6B158
bool Axon_System::s_bSupportFreeMovementMoveExactlyTo = false;
// data: 0x01E6B159
bool Axon_System::s_bRenderNavWPs = false;
// data: 0x01E6B15A
bool Axon_System::s_bRenderNavLinksAll = false;
// data: 0x01E6B15B
bool Axon_System::s_bRenderNavLinksBlocked = false;
// data: 0x01A3B474
float Axon_System::s_fRenderNavRangeSQ = 1600.0f;
// data: 0x01A3B478
bool Axon_System::s_bUpdateAI = true;
// data: 0x01E6B15C
unsigned int Axon_System::s_uOutputLevel = 0;
// data: 0x01E6B160
bool Axon_System::s_bRenderScheduler = false;
// data: 0x01E6B168
Asura_Collection_LinkedList<Axon_Brain *> Axon_System::s_xBrains;
// data: 0x01E6B188
Asura_Scheduler Axon_System::s_xBehaviourUpdateScheduler;
// data: 0x01E6B208
Asura_Scheduler Axon_System::s_xKnowledgeUpdateScheduler;
// data: 0x01E6B288
Asura_Vector_2 Axon_System::s_xTextPosition(Asura_Maths::ZeroVector2);






































// match: 0x01887640
bool Axon_System::ConsoleCmd_AIActorBreakpointsToggle(unsigned int uGuid, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.Actor.Breakpoints.Toggle");
        Asura_CommandConsole::Printf("Toggles breakpoints on or off for an actor.");
    } else {
        Axon_Brain *pxBrain = NULL;
        for (BrainCollection::ConstIterator xBrainIter = GetBrains().BeginIteration(); xBrainIter.IsIterating(); xBrainIter.Next()) {
            if (xBrainIter.GetData()->GetOwnerGuid() == uGuid) {
                pxBrain = xBrainIter.GetData();
                break;
            }
        }
        if (pxBrain != NULL) {
            if (bInterrogate) {
                Asura_CommandConsole::Printf("Actor %u has breakpoints %s", uGuid, pxBrain->GetBreakpointsDisabled() ? "disabled" : "enabled");
            } else {
                if (pxBrain->GetBreakpointsDisabled()) {
                    pxBrain->SetBreakpointsDisabled(false);
                    Asura_CommandConsole::Printf("Actor %u breakpoints enabled.", uGuid);
                } else {
                    pxBrain->SetBreakpointsDisabled(true);
                    Asura_CommandConsole::Printf("Actor %u breakpoints disabled.", uGuid);
                }
            }
        } else {
            Asura_CommandConsole::Printf("Could not find a brain with owner guid %u.", uGuid);
        }
    }

    return true;
}














// match: 0x01887880
bool Axon_System::ConsoleCmd_AIActorBreakpointsUnpause(unsigned int uGuid, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.Actor.Breakpoints.Unpause");
        Asura_CommandConsole::Printf("Unpauses an actor that has been paused (by a breakpoint or message).");
    } else {
        Axon_Brain *pxBrain = NULL;
        for (BrainCollection::ConstIterator xBrainIter = GetBrains().BeginIteration(); xBrainIter.IsIterating(); xBrainIter.Next()) {
            if (xBrainIter.GetData()->GetOwnerGuid() == uGuid) {
                pxBrain = xBrainIter.GetData();
                break;
            }
        }
        if (pxBrain != NULL) {
            if (bInterrogate) {
                Asura_CommandConsole::Printf("Actor %u is %s", uGuid, pxBrain->IsPaused() ? "paused" : "not paused");
            } else {
                if (pxBrain->IsPaused()) {
                    Asura_Message *pxMessage = Asura_Network::CreateMessage(42, sizeof(Axon_Msg_Set_Paused), 0, NULL);
                    if (pxMessage != NULL) {
                        Axon_Msg_Set_Paused *pxSPMessage = static_cast<Axon_Msg_Set_Paused *>(pxMessage->GetData());
                        pxSPMessage->m_bPause = false;
                        pxBrain->DoHandleMessage(pxMessage);
                        Asura_Network::DestroyMessage(pxMessage);
                    }
                    Asura_CommandConsole::Printf("Actor %u unpaused.", uGuid);
                } else {
                    Asura_CommandConsole::Printf("Actor %u is not paused.", uGuid);
                }
            }
        } else {
            Asura_CommandConsole::Printf("Could not find a brain with owner guid %u.", uGuid);
        }
    }

    return true;
}

















// match: 0x01887B00
bool Axon_System::ConsoleCmd_AIActorRenderAll(bool bRender, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.Actor.Render.All");
        Asura_CommandConsole::Printf("Toggles AI rendering for all actors.");
    } else {
        bool bIsRendering = Asura_Entity_System::IsDebugRenderingCategory(0x4A170686);
        if (!bInterrogate && bRender != bIsRendering) {
            Asura_Entity_System::ToggleDebugRenderCategory(0x4A170686);
            bIsRendering = bRender;
        }
        Asura_CommandConsole::Printf("Render All Actors: %s", bIsRendering ? "On" : "Off");
    }

    return true;
}









// match: 0x01887C00
bool Axon_System::ConsoleCmd_AIGS2Render(bool bRender, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.GS2.Render");
        Asura_CommandConsole::Printf("Toggles rendering of GS2 objects.");
    } else {
        bool bIsRendering = Asura_Entity_System::IsDebugRenderingCategory(0x190C6);
        if (!bInterrogate && bRender != bIsRendering) {
            Asura_Entity_System::ToggleDebugRenderCategory(0x190C6);
            bIsRendering = bRender;
        }
        Asura_CommandConsole::Printf("Render GS2 Objects: %s", bIsRendering ? "On" : "Off");
    }

    return true;
}

























































































































// match: 0x01887D00
bool Axon_System::ConsoleCmd_AINavRenderLinksAll(bool bRender, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.Nav.Render.Links.All");
        Asura_CommandConsole::Printf("Toggles rendering of all Nav Links.");
    } else {
        if (!bInterrogate) {
            s_bRenderNavLinksAll = bRender;
        }
        Asura_CommandConsole::Printf("Render All Nav Links: %s", s_bRenderNavLinksAll ? "On" : "Off");
    }

    return true;
}





// match: 0x01887DD0
bool Axon_System::ConsoleCmd_AINavRenderLinksBlocked(bool bRender, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.Nav.Render.Links.Blocked");
        Asura_CommandConsole::Printf("Toggles rendering of Blocked Nav Links.");
    } else {
        if (!bInterrogate) {
            s_bRenderNavLinksBlocked = bRender;
        }
        Asura_CommandConsole::Printf("Render Blocked Nav Links: %s", s_bRenderNavLinksBlocked ? "On" : "Off");
    }

    return true;
}





// match: 0x01887EA0
bool Axon_System::ConsoleCmd_AINavRenderRange(float fRange, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.Nav.Render.Range");
        Asura_CommandConsole::Printf("Sets the Range to render NAV data.");
    } else {
        if (!bInterrogate) {
            s_fRenderNavRangeSQ = fRange * fRange;
        }
        Asura_CommandConsole::Printf("Nav data render range: %f", Asura_Maths::Sqrt(s_fRenderNavRangeSQ));
    }

    return true;
}





// match: 0x01888000
bool Axon_System::ConsoleCmd_AINavRenderWPs(bool bRender, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.Nav.Render.WPs");
        Asura_CommandConsole::Printf("Toggles rendering of Nav Waypoints.");
    } else {
        if (!bInterrogate) {
            s_bRenderNavWPs = bRender;
        }
        Asura_CommandConsole::Printf("Render Nav WPs: %s", s_bRenderNavWPs ? "On" : "Off");
    }

    return true;
}





// match: 0x018880D0
bool Axon_System::ConsoleCmd_AISchedulerRender(bool bRender, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.Scheduler.Render");
        Asura_CommandConsole::Printf("Toggles the rendering of the scheduler.");
    } else {
        if (!bInterrogate) {
            s_bRenderScheduler = bRender;
        }
        Asura_CommandConsole::Printf("Render Scheduler: %s", s_bRenderScheduler ? "On" : "Off");
    }

    return true;
}





// match: 0x018881A0
bool Axon_System::ConsoleCmd_AISchedulerResetStats(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.Scheduler.ResetStats");
        Asura_CommandConsole::Printf("Resets the scheduler statistics.");
    } else {
        if (s_pxAxonSystem != NULL) {
            s_pxAxonSystem->ResetSchedulerStatistics();
        }
        Asura_CommandConsole::Printf("Reset scheduler statistics.");
    }

    return true;
}




// match: 0x01888250
bool Axon_System::ConsoleCmd_AISpawnersRender(bool bRender, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.Spawners.Render");
        Asura_CommandConsole::Printf("Toggles rendering of Spawners.");
    } else {
        bool bIsRendering = Asura_Entity_System::IsDebugRenderingCategory(0x7B27A00B);
        if (!bInterrogate && bRender != bIsRendering) {
            Asura_Entity_System::ToggleDebugRenderCategory(0x7B27A00B);
            bIsRendering = bRender;
        }
        Asura_CommandConsole::Printf("Render Spawners: %s", bIsRendering ? "On" : "Off");
    }

    return true;
}









// match: 0x01888350
bool Axon_System::ConsoleCmd_AISystemUpdate(bool bUpdate, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.System.Update");
        Asura_CommandConsole::Printf("Toggles the AI updating.");
    } else {
        if (!bInterrogate) {
            s_bUpdateAI = bUpdate;
        }
        Asura_CommandConsole::Printf("Update AI: %s", s_bUpdateAI ? "On" : "Off");
    }

    return true;
}





// match: 0x01888420
bool Axon_System::ConsoleCmd_AISystemPrintAllocations(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.System.PrintAllocations");
        Asura_CommandConsole::Printf("Prints the memory allocations associated with the AI.");
    } else {
        Axon_Brain::PrintAllocationData();
        Asura_AI_Navigation_System::PrintAllocations();
    }

    return true;
}



// match: 0x018884A0
bool Axon_System::ConsoleCmd_AISystemPrintBehaviourSizes(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"AI.System.PrintBehaviourSizes");
        Asura_CommandConsole::Printf("Prints the size of the AI behaviours.");
    } else {
        Axon_Brain::PrintBehaviourSizes();
    }

    return true;
}




// match: 0x01888520
void Axon_System::Initialise()
{
    ASURA_ASSERT(( s_pxAxonSystem == NULL ), "Axon_System::Initialise - system already initialised");
    if (s_pxAxonSystem == NULL) {
        s_pxAxonSystem = Project_CreateAxonSystem();
    }
    if (s_pxAxonSystem != NULL) {
        s_pxAxonSystem->InitialiseThis();
    }
}




// match: 0x01888610
void Axon_System::Update()
{
    Asura_CPUProfile_Renderer::SetName(61, "Axon Update");
    Asura_CPUProfile_Renderer::StartProfile(61);
    if (s_pxAxonSystem != NULL) {
        s_pxAxonSystem->UpdateThis();
    }
    Asura_CPUProfile_Renderer::StopProfile(61);
}


// match: 0x018886B0
void Axon_System::Render()
{
    if (s_pxAxonSystem != NULL) {
        s_pxAxonSystem->RenderThis();
    }
}

// match: 0x01888720
void Axon_System::Shutdown()
{
    if (s_pxAxonSystem != NULL) {
        s_pxAxonSystem->ShutdownThis();
        delete s_pxAxonSystem;
        s_pxAxonSystem = NULL;
    }
}

// match: 0x01888800
void Axon_System::Reset()
{
    if (s_pxAxonSystem != NULL) {
        s_pxAxonSystem->ResetThis();
    }
}

// match: 0x01888870
void Axon_System::PostLoadInitialise()
{
    ASURA_ASSERT(s_pxAxonSystem, "Axon_System::PostLoadInitialise - system is not initialised");
    if (s_pxAxonSystem != NULL) {
        s_pxAxonSystem->PostLoadInitialiseThis();
    }
}

// match: 0x01888940
void Axon_System::RegisterBrain(Axon_Brain *pxBrain)
{
    ASURA_ASSERT(s_xBrains.FindIterator( pxBrain ).IsInvalid(), "Axon_System::RegisterBrain - brain already registered");
    s_xBrains.PushBack(pxBrain);
}
// match: 0x01888A10
void Axon_System::UnregisterBrain(Axon_Brain *pxBrain)
{
    ASURA_ASSERT(s_xBrains.FindIterator( pxBrain ).IsValid(), "Axon_System::UnregisterBrain - brain not registered");
    s_xBrains.FindAndErase(pxBrain);
}
// match: 0x01888AE0
const Axon_Brain *Axon_System::GetBrain(const unsigned int uOwnerGuid)
{
    if (uOwnerGuid == ASURA_GUID_UNREGISTERED) {
        return NULL;
    }
    for (BrainCollection::ConstIterator xBrainIter(s_xBrains.GetBegin()); xBrainIter.IsIterating(); xBrainIter.Next()) {
        const Axon_Brain *pxBrain = xBrainIter.GetData();
        if (pxBrain->GetOwnerGuid() == uOwnerGuid) {
            return pxBrain;
        }
    }
    return NULL;
}






















































































































































































// match: 0x01888BE0
void Axon_System::InitialiseThis()
{
    Asura_CommandConsole::AddCmd(L"AI.Actor.Breakpoints.Toggle", ConsoleCmd_AIActorBreakpointsToggle);
    Asura_CommandConsole::AddCmd(L"AI.Actor.Breakpoints.Unpause", ConsoleCmd_AIActorBreakpointsUnpause);
    Asura_CommandConsole::AddCmd(L"AI.Actor.Render.All", ConsoleCmd_AIActorRenderAll);
    Asura_CommandConsole::AddVar(L"AI.Actor.Render.Level", &s_uOutputLevel, 0u, 0x7FFFFFFFu);
    Asura_CommandConsole::AddCmd(L"AI.GS2.Render", ConsoleCmd_AIGS2Render);
    Asura_CommandConsole::AddCmd(L"AI.Nav.Render.Links.All", ConsoleCmd_AINavRenderLinksAll);
    Asura_CommandConsole::AddCmd(L"AI.Nav.Render.Links.Blocked", ConsoleCmd_AINavRenderLinksBlocked);
    Asura_CommandConsole::AddCmd(L"AI.Nav.Render.Range", ConsoleCmd_AINavRenderRange);
    Asura_CommandConsole::AddCmd(L"AI.Nav.Render.WPs", ConsoleCmd_AINavRenderWPs);
    Asura_CommandConsole::AddCmd(L"AI.Scheduler.Render", ConsoleCmd_AISchedulerRender);
    Asura_CommandConsole::AddCmd(L"AI.Scheduler.ResetStats", ConsoleCmd_AISchedulerResetStats);
    Asura_CommandConsole::AddCmd(L"AI.Spawners.Render", ConsoleCmd_AISpawnersRender);
    Asura_CommandConsole::AddCmd(L"AI.System.Update", ConsoleCmd_AISystemUpdate);
    Asura_CommandConsole::AddCmd(L"AI.System.PrintAllocations", ConsoleCmd_AISystemPrintAllocations);
    Asura_CommandConsole::AddCmd(L"AI.System.PrintBehaviourSizes", ConsoleCmd_AISystemPrintBehaviourSizes);

    s_pxMoveRegistry = s_pxAxonSystem->CreateMoveRegistry();
    if (s_pxMoveRegistry != NULL) {
        s_pxMoveRegistry->Initialise();
    }

    Axon_Gamescene_AnimTemplate_System::Initialise();
    Axon_BehaviourTree_System::Initialise();
    Axon_Brain::InitialiseStatic();
    Asura_Scheduler::Initialise();

    s_pxSoundRegistry = s_pxAxonSystem->CreateSoundRegistry();
    if (s_pxSoundRegistry != NULL) {
        s_pxSoundRegistry->Initialise();
    }
}



































// match: 0x01888E50
void Axon_System::UpdateThis()
{
    const float fTimeslice = Asura_Timers::GetGameTimeSlice();
    if (GetShouldUpdateAI()) {
        for (BrainCollection::Iterator xBrainIter = s_xBrains.BeginIteration(); xBrainIter.IsIterating(); xBrainIter.Next()) {
            Axon_Brain *pxBrain = xBrainIter.GetData();
            if (pxBrain->IsActive()) {
                pxBrain->DoPerFrameUpdate(fTimeslice);
            }
        }

        s_xBehaviourUpdateScheduler.Update();
        s_xKnowledgeUpdateScheduler.Update();

        for (BrainCollection::Iterator xBrainIter = s_xBrains.BeginIteration(); xBrainIter.IsIterating(); xBrainIter.Next()) {
            Axon_Brain *pxBrain = xBrainIter.GetData();
            if (pxBrain->ShouldCallEndUpdate()) {
                pxBrain->DoOnEndUpdate();
            }
        }
    }

    if (s_pxSoundRegistry != NULL) {
        s_pxSoundRegistry->Update();
    }
}





































// match: 0x018890E0
void Axon_System::RenderThis()
{
    s_xTextPosition = Asura_Vector_2(20.0f, 20.0f);
    Asura_Font_System::SetFontToDefault();
    if (GetShouldUpdateAI()) {
        if (GetRenderScheduler()) {
            RenderScheduler();
        }
    }
    if (GetRenderNavWPs()) {
        RenderNavWPs();
    }
    if (GetRenderNavLinksAll()) {
        RenderNavLinks();
    }
    if (GetRenderNavLinksBlocked()) {
        RenderNavLinksBlocked();
    }
}












// match: 0x01889320
void Axon_System::ShutdownThis()
{
    ASURA_ASSERT(s_xBrains.IsEmpty(), "Axon_System::ShutdownThis - brains still exist");
    if (s_pxSoundRegistry != NULL) {
        s_pxSoundRegistry->Shutdown();
    }
    DestroySoundRegistry(s_pxSoundRegistry);
    delete s_pxMoveRegistry;
    Asura_Scheduler::Shutdown();
    Axon_Brain::ShutdownStatic();
    Axon_BehaviourTree_System::Shutdown();
    Axon_Gamescene_AnimTemplate_System::Shutdown();
}


















// match: 0x018894A0
void Axon_System::ResetThis()
{
    ASURA_ASSERT(s_xBrains.IsEmpty(), "Axon_System::ResetThis - brains still exist");
    if (s_pxSoundRegistry != NULL) {
        s_pxSoundRegistry->Clear();
    }
}


// match: 0x01889580
void Axon_System::PostLoadInitialiseThis()
{
    ResetSchedulerStatistics();
}
// match: 0x018895E0
Axon_Sound_Registry *Axon_System::CreateSoundRegistry()
{
    return new Axon_Sound_Registry();
}
// match: 0x01889690
void Axon_System::DestroySoundRegistry(Axon_Sound_Registry *&pxRegistry)
{
    delete pxRegistry;
    pxRegistry = NULL;
}
// match: 0x01889750
Axon_Move_Registry *Axon_System::CreateMoveRegistry()
{
    return new Axon_Move_Registry();
}
// match: 0x01889800
void Axon_System::ResetSchedulerStatistics()
{
    s_xBehaviourUpdateScheduler.ResetUpdateStatistics();
    s_xKnowledgeUpdateScheduler.ResetUpdateStatistics();
}


















// match: 0x01889860
void Axon_System::RenderNavWPs()
{
    Asura_AI_Navigation_System::RenderWaypoints(0xFFFFFFFFu, 4u, 2u);
}
// match: 0x018898C0
void Axon_System::RenderNavLinks()
{
    Asura_AI_Navigation_System::RenderLinks(0xFFFFFFFFu);
}
// match: 0x01889920
void Axon_System::RenderNavLinksBlocked()
{
    Asura_AI_Navigation_System::RenderBlockedLinks(0xFFFF0000);
}

// match: 0x01889980
void Axon_System::RenderScheduler()
{
    Asura_Font_System::Print(s_xTextPosition.x, s_xTextPosition.y, 1.0f, 0xFFFFFFFFu, 4098u, "Behaviour Scheduler:");
    s_xTextPosition.y += Asura_Font_System::GetFontHeight();
    s_xBehaviourUpdateScheduler.RenderDebugInfo(s_xTextPosition);
    s_xTextPosition.y += Asura_Font_System::GetFontHeight();
    Asura_Font_System::Print(s_xTextPosition.x, s_xTextPosition.y, 1.0f, 0xFFFFFFFFu, 4098u, "Knowledge Scheduler:");
    s_xTextPosition.y += Asura_Font_System::GetFontHeight();
    s_xKnowledgeUpdateScheduler.RenderDebugInfo(s_xTextPosition);
    s_xTextPosition.y += Asura_Font_System::GetFontHeight();
}















// match: 0x01889AC0
Axon_Move_Registry::Axon_Move_Registry()
{
}
// match: 0x01889BA0
Axon_Move_Registry::~Axon_Move_Registry()
{
    m_xMoveDescTree.Traverse(Traverse_DeleteAll);
}







// match: 0x01889C70
void Axon_Move_Registry::Initialise()
{
    AddMoves();
}









// match: 0x01889CD0
void Axon_Move_Registry::AddMoves()
{
    m_xMoveDescTree.Traverse(Traverse_DeleteAll);
}






















// match: 0x01889D30
void Axon_Move_Registry::Traverse_DeleteAll(unsigned int uHashID, Axon_Move_DescNode **ppxMoveNode)
{
    if (ppxMoveNode != NULL) {
        delete *ppxMoveNode;
    }
    ppxMoveNode = NULL;
}

// match: 0x01889DF0
Axon_Move_DescNode *Axon_Move_Registry::GetMoveDescNodeByHash(const unsigned int uMoveHash)
{
    if (uMoveHash == 0u)
        return NULL;
    Axon_Move_DescNode **pxMoveDesc = m_xMoveDescTree.GetDataByHash(uMoveHash, true);
    ASURA_ASSERTF(pxMoveDesc, "GetMoveDescNodeByHash() - Failed to get Move from MoveHash (%u)", uMoveHash);
    if (pxMoveDesc != NULL) {
        Axon_Move_DescNode *pxMoveDescNode = *pxMoveDesc;
        return pxMoveDescNode;
    }
    return NULL;
}
