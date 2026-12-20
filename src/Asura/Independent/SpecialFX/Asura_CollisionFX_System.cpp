#include "SpecialFX/Asura_CollisionFX_System.h"
#include "SpecialFX/Asura_CollisionFX_Messages.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Mempool.h"
#include "Physics/Asura_Physics_CollisionFX_Report.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_MessageHeader.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Core/Maths/Asura_CompressedFloat.h"
#include "Network/Asura_Message.h"
#include "Core/Memory/Asura_Mem.h"
#include "Decals/Asura_Decal_Manager.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Debugging/Asura_Logfile.h"






// data: 0x019A0BC0
const int iASURA_CFX_MAX_NUM_TYPES = 7;

















// data: 0x01BEC1E8
Asura_CollisionFX_System *Asura_CollisionFX_System::s_pxCFXSystem = NULL;
// The two initializers embed lines 45 and 46. The second data annotation occupies line 46.
// data: 0x01BEC204
Asura_ResizingMempool Asura_CollisionFX_System::s_xListNodeMempool(16, Asura_CollisionFX_List::GetMemoryElementSize(), __FILE__, __LINE__);
// data: 0x01BEC238
Asura_ResizingMempool Asura_CollisionFX_System::s_xEntryMempool(16, sizeof(Asura_CollisionFX_Entry), __FILE__, __LINE__);

// data: 0x01BEC26C
Asura_CollisionFX_List Asura_CollisionFX_System::s_xCollisionList;
// data: 0x01BEC27C
Asura_BitPacker Asura_CollisionFX_System::m_xUpdateMessageBitPacker(sizeof(Asura_Message_CFX_ClientUpdate));

// data: 0x01BEC290
float Asura_CollisionFX_System::s_fNextDestroyTime = LargeFloat;
// data: 0x01BEC1EC
float Asura_CollisionFX_System::s_fLastClientUpdateTimestamp = 0.0f;
// data: 0x01BEC294
Asura_CollisionFX_Param Asura_CollisionFX_System::s_xParam;

// data: 0x01A304AC
bool Asura_CollisionFX_System::s_bEnableCFXClientUpdateMessages = true;
// data: 0x01A304AD
bool Asura_CollisionFX_System::s_bEnableCreateClientDecalMessages = true;




// match: 0x011D4360
Asura_CollisionFX_Param::Asura_CollisionFX_Param()
    : m_fThresholdMinSpeed(0.5f),
      m_fThresholdMinDotProduct(0.2588f),
      m_fSlideDelayBeforePlaying(0.5f),
      m_fSlideDelayStopWaiting(0.2f),
      m_fSlideDelayStopPlaying(0.4f),
      m_fSoundEventFadeOutTime(0.3f),
      m_bEnableSlidingCollisions(false)
{
}








// match: 0x011D4420
Asura_CollisionFX_Entry::Asura_CollisionFX_Entry(unsigned int uGuid1, unsigned int uGuid2, int iType)
    : m_uGuid1(uGuid1),
      m_uGuid2(uGuid2),
      m_iType(iType),
      m_fStartTime(Asura_Timers::GetLocalScaledTime()),
      m_fLastCollisionTime(Asura_Timers::GetLocalScaledTime()),
      m_fSlideStartTime(0.0f),
      m_fDestroyTime(0.0f),
      m_pxEffect(NULL)
{



    if (IsPhysicsCollision() || uGuid1 == 0) {

        m_uGuid1 = Asura_Maths::Max(uGuid1, uGuid2);
        m_uGuid2 = Asura_Maths::Min(uGuid1, uGuid2);
    }
}
// match: 0x011D45A0
Asura_CollisionFX_Entry::Asura_CollisionFX_Entry(const Asura_CollisionFX_Entry &xOther)
{
    *this = xOther;
}

// match: 0x011D4600
Asura_CollisionFX_Entry &Asura_CollisionFX_Entry::operator=(const Asura_CollisionFX_Entry &xRight)
{
    m_uGuid1 = xRight.m_uGuid1;
    m_uGuid2 = xRight.m_uGuid2;
    m_iType = xRight.m_iType;

    m_fStartTime = xRight.m_fStartTime;
    m_fLastCollisionTime = xRight.m_fLastCollisionTime;
    m_fSlideStartTime = xRight.m_fSlideStartTime;
    m_fDestroyTime = xRight.m_fDestroyTime;

    m_pxEffect = NULL;


    ASURA_ASSERT(xRight.m_pxEffect == 0, "Tried to copy collision FX entry with non-null effect pointer");

    return *this;
}



// match: 0x011D4720
void Asura_CollisionFX_Entry::UpdateDestroyTime(float fDelay)
{
    m_fLastCollisionTime = Asura_Timers::GetLocalScaledTime();

    m_fDestroyTime = m_fLastCollisionTime + fDelay;


    Asura_CollisionFX_System::UpdateDestroyedTime(m_fDestroyTime);
}



// match: 0x011D4800
void Asura_CollisionFX_Entry::SetEffect(Asura_CFX_Effect *pxEffect)
{
    m_pxEffect = pxEffect;
    if (m_pxEffect) {

        m_pxEffect->SetEntry(this);
    }
}








// match: 0x011D48C0
Asura_CollisionFX_List::Asura_CollisionFX_List()
    : Asura_HashTable<Asura_CollisionFX_Entry>(16, NULL)
{

    SetMemorySupplyFunction(Asura_CollisionFX_System::AllocateFromListNodeMempool);
    SetMemoryReturnFunction(Asura_CollisionFX_System::DeallocateToListNodeMempool);
}




// match: 0x011D49E0
void Asura_CollisionFX_System::Initialise()
{
    ASURA_ASSERT(( s_pxCFXSystem == NULL ), "Asura_CollisionFX_System::Initialise - system already initialised");
    if (!s_pxCFXSystem) {

        s_pxCFXSystem = Project_CreateCFXSystem();
    }


    if (s_pxCFXSystem) {

        s_pxCFXSystem->InitialiseThis();
    }
}



// match: 0x011D4AD0
void Asura_CollisionFX_System::InitialiseThis()
{
    s_fNextDestroyTime = LargeFloat;
    s_fLastClientUpdateTimestamp = 0.0f;



    const Asura_NetMsg_CompressedPositionSettings &xSettings = Asura_NetMsg_System::GetPositionCompression();
    if (xSettings.m_uBitsX == 0) {

        Asura_NetMsg_System::SetPositionCompression(Asura_NetMsg_CompressedPositionSettings_Normal);
    }



    const unsigned int uCatHash = Asura_Primitive_Render::RegisterCategory("CollisionFX", true);
    Asura_Primitive_Render::EnableCategory(uCatHash, false);

}



// match: 0x011D4B90
void Asura_CollisionFX_System::Reset()
{
    if (s_pxCFXSystem) {

        s_pxCFXSystem->ResetThis();
    }
}
// match: 0x011D4C00
void Asura_CollisionFX_System::ResetThis()
{

    for (Asura_CollisionFX_List::Iterator xIt = s_xCollisionList.GetIterator(); !xIt.Done(); xIt.Next()) {

        Asura_CollisionFX_Entry *pxEntry = xIt.GetCurrent();


        StopEffect(pxEntry, true);


        DeleteEffect(pxEntry->m_pxEffect);
    }


    s_xCollisionList.Clear();


    s_xListNodeMempool.ForceReset();
    s_xEntryMempool.ForceReset();

    s_fNextDestroyTime = LargeFloat;
    s_fLastClientUpdateTimestamp = 0.0f;
}



// match: 0x011D4D90
void Asura_CollisionFX_System::Shutdown()
{
    if (s_pxCFXSystem) {

        s_pxCFXSystem->ShutdownThis();
    }

    delete s_pxCFXSystem;
    s_pxCFXSystem = NULL;
}
// match: 0x011D4E70
void Asura_CollisionFX_System::ShutdownThis()
{
    Reset();
}



// match: 0x011D4EC0
void Asura_CollisionFX_System::StopAllEffects(bool bImmediate)
{
    for (Asura_CollisionFX_List::Iterator xIt = s_xCollisionList.GetIterator(); !xIt.Done(); xIt.Next()) {

        Asura_CollisionFX_Entry *pxEntry = xIt.GetCurrent();
        StopEffect(pxEntry, bImmediate);
    }
}



// match: 0x011D4F90
void Asura_CollisionFX_System::StopEffect(Asura_CollisionFX_Entry *pxEntry, bool bImmediate)
{
    if (!pxEntry) { return; }

    Asura_CFX_Effect *pxEffect = pxEntry->m_pxEffect;

    if (pxEffect) {

        pxEffect->Stop(bImmediate);
    }
}




// match: 0x011D5010
Asura_CollisionFX_Entry *Asura_CollisionFX_System::AddEntry(const Asura_CollisionFX_Entry &xEntryToAdd)
{
    Asura_CollisionFX_Entry *pxEntry = static_cast<Asura_CollisionFX_Entry *>(s_xEntryMempool.Allocate());
    ASURA_ASSERT(pxEntry, "Failed to allocate collision entry from mempool.");
    if (pxEntry) {


        *pxEntry = xEntryToAdd;
        s_xCollisionList.AddObject(pxEntry);
    }

    return pxEntry;
}




// match: 0x011D50F0
void Asura_CollisionFX_System::Update()
{
    if (s_pxCFXSystem) {

        s_pxCFXSystem->UpdateThis();
    }
}
// match: 0x011D5160
void Asura_CollisionFX_System::UpdateThis()
{

    if (Asura_Primitive_Render::IsActive()) {

        RenderDebugInfo();
    }


    if (Asura_Timers::GetGameTimeSlice() == 0.0f) {



        return;
    }




    if (Asura_Network::IsServer()) {

        UpdateProcessCollisionReports();
    }

    UpdateDestroyOldEntries();
}



// match: 0x011D51F0
void Asura_CollisionFX_System::UpdateProcessCollisionReports()
{




    Asura_Physics_CollisionFX_Report_Iterator xIt;

    for (xIt.Start(); xIt.NotFinished(); xIt.Next()) {

        const Asura_Physics_CollisionFX_Report *pxCollInfo = xIt.GetCurrentReport();
        if (pxCollInfo) {












            const float fSpeed = pxCollInfo->GetRelVelocity().Magnitude();
            if (fSpeed < s_xParam.m_fThresholdMinSpeed) {


                continue;
            }


            bool bSliding = false;

            if (fSpeed > 0.0f) {

                const float fDot = (pxCollInfo->GetNormal() * pxCollInfo->GetRelVelocity()) / fSpeed;

                if (Asura_Maths::Abs(fDot) < s_xParam.m_fThresholdMinDotProduct) {



                    if (s_xParam.m_bEnableSlidingCollisions) {

                        bSliding = true;
                    }
                    else {


                        continue;
                    }
                }
            }


            const int iType = bSliding ? 1 : 0;
            RegisterCollision(*pxCollInfo, iType, false);
        }
    }
}



// match: 0x011D53F0
void Asura_CollisionFX_System::UpdateDestroyOldEntries()
{



    const float fTime = Asura_Timers::GetLocalScaledTime();

    if (fTime >= s_fNextDestroyTime) {

        s_fNextDestroyTime = LargeFloat;

        for (Asura_CollisionFX_List::Iterator xIt = s_xCollisionList.GetIterator(); !xIt.Done();) {

            Asura_CollisionFX_Entry *pxEntry = xIt.GetCurrent();
            if (pxEntry) {

                if (fTime >= pxEntry->m_fDestroyTime) {


                    DeleteEntry(pxEntry, false);


                    xIt.DeleteCurrent();
                    continue;
                }
                else {

                    UpdateDestroyedTime(pxEntry->m_fDestroyTime);



                    if (pxEntry->m_iType == 1 || (pxEntry->GetEffect() && pxEntry->GetEffect()->GetSlidingState())) {

                        UpdateCollision_Sliding(pxEntry);
                    }
                }
            }

            xIt.Next();
        }
    }





}



// match: 0x011D55C0
Asura_CFX_Effect *Asura_CollisionFX_System::CreateEffect(const Asura_Physics_CollisionFX_Report &xCollInfo, int iType)
{
    ASURA_ASSERT(0, "Asura_CollisionFX_System::CreateEffect() - No project virtual function for CreateEffect");
    return NULL;
}




// match: 0x011D5670
void Asura_CollisionFX_System::DeleteEffect(Asura_CFX_Effect *&pxEffect)
{
    if (pxEffect) {

        delete pxEffect;
        pxEffect = NULL;
    }
}




// match: 0x011D5730
void Asura_CollisionFX_System::DeleteEntry(Asura_CollisionFX_Entry *pxEntry, bool bImmediate)
{
    if (pxEntry) {


        StopEffect(pxEntry, bImmediate);


        DeleteEffect(pxEntry->m_pxEffect);


        s_xEntryMempool.Deallocate(pxEntry);
    }
}







// match: 0x011D57B0
void Asura_CollisionFX_System::RegisterCollision(const Asura_Physics_CollisionFX_Report &xCollInfo, int iTypeID, bool bForceSlide)
{

    Asura_CollisionFX_Entry xTestEntry(xCollInfo.GetObject1EntityGuid(), xCollInfo.GetObject2EntityGuid(), iTypeID);




    ASURA_ASSERT(xCollInfo.GetObject1EntityGuid() != ASURA_GUID_UNREGISTERED && xCollInfo.GetObject2EntityGuid() != ASURA_GUID_UNREGISTERED, "Unregistered guid in collision FX report");


    Asura_CollisionFX_Entry *pxEntry = s_xCollisionList.FindObject(xTestEntry);



    if (pxEntry && pxEntry->m_fLastCollisionTime == Asura_Timers::GetLocalScaledTime() &&
        (!pxEntry->m_pxEffect || !pxEntry->m_pxEffect->IsOneShot())) {



        return;
    }




    if (iTypeID == 1 || bForceSlide) {

        if (s_xParam.m_bEnableSlidingCollisions) {

            RegisterCollision_Sliding(xTestEntry, pxEntry, xCollInfo, iTypeID);
        }
        return;
    }




    if (pxEntry) {


        Asura_CFX_Effect *pxEffect = pxEntry->m_pxEffect;
        if (pxEffect && !pxEffect->IsOneShot()) {

            pxEntry->UpdateDestroyTime(pxEffect->GetDestroyDelay());
            pxEffect->Update(xCollInfo);
        }
    }




    if (!pxEntry || (pxEntry && pxEntry->m_pxEffect && pxEntry->m_pxEffect->IsOneShot())) {


        Asura_CFX_Effect *pxEffect = s_pxCFXSystem->CreateEffect(xCollInfo, iTypeID);
        if (pxEffect) {

            Asura_CollisionFX_Entry *pxNewEntry = AddEntry(xTestEntry);
            if (pxNewEntry) {

                pxNewEntry->SetEffect(pxEffect);
                pxNewEntry->UpdateDestroyTime(pxEffect->GetDestroyDelay());
                pxEffect->Start(xCollInfo);
            }

            if (!pxNewEntry) {


                DeleteEffect(pxEffect);
            }
        }
    }
}









// match: 0x011D5B60
void Asura_CollisionFX_System::RegisterCollision_Sliding(const Asura_CollisionFX_Entry &xTestEntry, Asura_CollisionFX_Entry *pxEntry, const Asura_Physics_CollisionFX_Report &xCollInfo, int iTypeID)
{


    if (!pxEntry) {


        Asura_CollisionFX_Entry *pxNewEntry = AddEntry(xTestEntry);
        if (pxNewEntry) {

            pxNewEntry->m_pxEffect = NULL;

            pxNewEntry->UpdateDestroyTime(fASURA_CFX_DESTROY_DELAY);
            pxNewEntry->m_fSlideStartTime = Asura_Timers::GetLocalScaledTime();
        }
        return;
    }


    const float fTime = Asura_Timers::GetLocalScaledTime();
    const float fLastCollisionTime = pxEntry->m_fLastCollisionTime;
    const float fSlideStartTime = pxEntry->m_fSlideStartTime;

    Asura_CFX_Effect *pxEffect = pxEntry->m_pxEffect;
    const bool bPlaying = pxEffect ? pxEffect->GetStartedState() : false;

    const float fDestroyDelay = pxEffect ? pxEffect->GetDestroyDelay() : fASURA_CFX_DESTROY_DELAY;
    pxEntry->UpdateDestroyTime(fDestroyDelay);

    if (!bPlaying) {


        if (fTime > fLastCollisionTime + s_xParam.m_fSlideDelayStopWaiting) {


            pxEntry->m_fSlideStartTime = fTime;
        }
        else if (fSlideStartTime > fLastCollisionTime) {


            pxEntry->m_fSlideStartTime = fTime;
        }
        else if (fTime >= fSlideStartTime + s_xParam.m_fSlideDelayBeforePlaying) {


            if (!pxEffect) {

                pxEffect = s_pxCFXSystem->CreateEffect(xCollInfo, iTypeID);
                if (pxEffect) {


                    pxEntry->SetEffect(pxEffect);

                    pxEffect->SetSlidingState();
                    pxEntry->UpdateDestroyTime(pxEffect->GetDestroyDelay());
                    pxEffect->Start(xCollInfo);
                }
            }
            else {


                pxEffect->Restart(xCollInfo);
            }
        }
    }
    else {


        if (fTime >= fLastCollisionTime + s_xParam.m_fSlideDelayStopPlaying) {


            if (pxEffect) {

                pxEffect->Stop(false);
            }


            pxEntry->m_fSlideStartTime = fTime;
        }
        else {


            if (pxEffect) {

                pxEffect->Update(xCollInfo);




                UpdateDestroyedTime(fTime + s_xParam.m_fSlideDelayStopPlaying);
            }
        }
    }
}




// match: 0x011D5F20
void Asura_CollisionFX_System::UpdateCollision_Sliding(Asura_CollisionFX_Entry *pxEntry)
{
    if (!pxEntry) { return; }



    Asura_CFX_Effect *pxEffect = pxEntry->m_pxEffect;
    const bool bPlaying = pxEffect && pxEffect->GetStartedState();
    if (!bPlaying) {


        return;
    }

    const float fTime = Asura_Timers::GetLocalScaledTime();
    const float fLastCollisionTime = pxEntry->m_fLastCollisionTime;

    if (fTime >= fLastCollisionTime + s_xParam.m_fSlideDelayStopPlaying) {


        if (pxEffect) {

            pxEffect->Stop(false);
        }


        pxEntry->m_fSlideStartTime = fLastCollisionTime + 0.1f;
    }
    else {


        UpdateDestroyedTime(fLastCollisionTime + s_xParam.m_fSlideDelayStopPlaying);
    }
}




// match: 0x011D6060
bool Asura_CollisionFX_System::RemoveCollision(unsigned int uGuid1, unsigned int uGuid2, int iTypeID, bool bImmediate)
{
    Asura_CollisionFX_Entry xTestEntry(uGuid1, uGuid2, iTypeID);

    Asura_CollisionFX_Entry *pxEntry = s_xCollisionList.RemoveObject(xTestEntry);
    if (pxEntry) {


        DeleteEntry(pxEntry, bImmediate);
        return true;
    }

    return false;
}




// match: 0x011D6130
void Asura_CollisionFX_System::RemoveAllCollisions(unsigned int uGuid, bool bImmediate)
{
    for (Asura_CollisionFX_List::Iterator xIt = s_xCollisionList.GetIterator(); !xIt.Done();) {

        Asura_CollisionFX_Entry *pxEntry = xIt.GetCurrent();
        if (pxEntry) {

            if (pxEntry->m_uGuid1 == uGuid || pxEntry->m_uGuid2 == uGuid) {


                DeleteEntry(pxEntry, bImmediate);


                xIt.DeleteCurrent();
                continue;
            }
        }

        xIt.Next();
    }
}




// match: 0x011D6230
void Asura_CollisionFX_System::DebugDumpTable()
{
    ASURA_OUTPUT_TO_DEBUGGER("Collision FX Table:  Number of entries: %u   (time = %.2f)\n", s_xCollisionList.GetNumEntries(), Asura_Timers::GetLocalScaledTime());

    if (s_xCollisionList.GetNumEntries() > 0) {

        ASURA_OUTPUT_TO_DEBUGGER("Num    Guid 1   Guid 2   Type      Start       Last      Slide    Destroy\n");
    }

    int u = 0;
    for (Asura_HashTable_ConstIt<Asura_CollisionFX_Entry> xIt(&s_xCollisionList); !xIt.Done(); xIt.Next()) {
        const Asura_CollisionFX_Entry *pxEntry = xIt.GetCurrent();
        if (pxEntry != NULL) {
            ASURA_OUTPUT_TO_DEBUGGER("%3u: %8u %8u %6d %10.2f %10.2f %10.2f %10.2f\n",
                u, pxEntry->m_uGuid1, pxEntry->m_uGuid2, pxEntry->m_iType,
                pxEntry->m_fStartTime, pxEntry->m_fLastCollisionTime, pxEntry->m_fSlideStartTime, pxEntry->m_fDestroyTime);
            ++u;
        }
    }

    ASURA_OUTPUT_TO_DEBUGGER("\n");
}



// match: 0x011D63F0
void Asura_CollisionFX_System::RenderDebugInfo()
{

    static const unsigned int s_uCatHash = Asura_GetHashID("CollisionFX");
    Asura_Primitive_Render::SetRenderParams(0.0f, s_uCatHash, true);

    Asura_Primitive_Render::DrawConsoleText("Collision FX Table:  Number of entries: %u   (time = %.2f)", s_xCollisionList.GetNumEntries(), Asura_Timers::GetLocalScaledTime());

    if (s_xCollisionList.GetNumEntries() > 0) {

        Asura_Primitive_Render::DrawConsoleText("");
        Asura_Primitive_Render::DrawConsoleText("Num    Guid 1   Guid 2  Type      Start       Last      Slide    Destroy Started        SE       PFX");
    }

    int u = 0;
    for (Asura_HashTable_ConstIt<Asura_CollisionFX_Entry> xIt(&s_xCollisionList); !xIt.Done(); xIt.Next()) {
        const Asura_CollisionFX_Entry *pxEntry = xIt.GetCurrent();
        if (pxEntry != NULL) {
            Asura_CFX_Effect *const pxEffect = pxEntry->m_pxEffect;
            const bool bStarted = pxEffect ? pxEffect->GetStartedState() : false;
            const Asura_CFX_PFX_Handle *const pxPFXHandle = pxEffect ? pxEffect->GetPFXHandle() : NULL;
            const Asura_CFX_SE_Handle *const pxSEHandle = pxEffect ? pxEffect->GetSEHandle() : NULL;
            const unsigned int uPFXHash = pxPFXHandle ? pxPFXHandle->m_uPFXHash : 0;
            const unsigned int uSEHash = pxSEHandle ? pxSEHandle->m_uSEHash : 0;

            Asura_Primitive_Render::DrawConsoleText("%3u: %8u %8u %5d %10.2f %10.2f %10.2f %10.2f %7u  %08x  %08x",
                u, pxEntry->m_uGuid1, pxEntry->m_uGuid2, pxEntry->m_iType,
                pxEntry->m_fStartTime, pxEntry->m_fLastCollisionTime, pxEntry->m_fSlideStartTime, pxEntry->m_fDestroyTime,
                bStarted ? 1u : 0u, uSEHash, uPFXHash);
            ++u;
        }
    }
}





// match: 0x011D6740
bool Asura_CollisionFX_System::ShouldSendMessageToClients()
{
    return s_bEnableCFXClientUpdateMessages && Asura_Network::IsExternalNetworkActive() && Asura_Network::IsServer();
}



// match: 0x011D67D0
bool Asura_CollisionFX_System::ShouldSendCreateClientDecalMessages()
{
    return s_bEnableCreateClientDecalMessages && Asura_Network::IsExternalNetworkActive() && Asura_Network::IsServer();
}



// match: 0x011D6860
void Asura_CollisionFX_System::SendClientUpdateMessage()
{
    if (!s_pxCFXSystem) {

        return;
    }


    if (!ShouldSendMessageToClients()) { return; }


    const int iNumEntries = s_xCollisionList.GetNumEntries();
    if (iNumEntries <= 0) {

        return;
    }

    Asura_BitPacker &xBitPacker = s_pxCFXSystem->GetUpdateMessageBitPacker();
    xBitPacker.Reset();

    bool bEntriesAdded = false;
    s_pxCFXSystem->FillAndPackUpdateMessage(xBitPacker, bEntriesAdded);

    unsigned int uDataSize = 0;
    const void *pCompressedData = NULL;

    if (bEntriesAdded) {

        pCompressedData = xBitPacker.GetResult(uDataSize);
    }



    Asura_Message *pxMessage = Asura_Network::CreateMessage(204, uDataSize, 0, NULL);
    if (pxMessage) {

        pxMessage->SetFromGuid(0);
        pxMessage->SetToGuid(9);

        if (uDataSize > 0) {

            void *pData = pxMessage->GetData();
            if (pData) {

                Asura_Mem::Copy(pData, pCompressedData, uDataSize);
            }
        }

        Asura_Network::Send(pxMessage, true, true);
    }

}

// match: 0x011D6A60
void Asura_CollisionFX_System::FillAndPackUpdateMessage(Asura_BitPacker &xBitPacker, bool &bEntriesAdded)
{

    Asura_Message_CFX_ClientUpdate xTemp;

    for (Asura_CollisionFX_List::Iterator xIt = s_xCollisionList.GetIterator();
         !xIt.Done() && xTemp.m_uNumEntries < 32;
         xIt.Next()) {

        const Asura_CollisionFX_Entry *const pxEntry = xIt.GetCurrent();
        if (!pxEntry) { continue; }

        Asura_CFX_Effect *const pxEffect = pxEntry->m_pxEffect;
        if (!pxEffect) { continue; }

        if (!pxEffect->GetStartedState()) {

            continue;
        }

        if (pxEffect->GetLocalEffect()) {

            continue;
        }

        Asura_Message_CFX_ClientUpdate_Entry &xData = xTemp.m_axEntry[xTemp.m_uNumEntries];

        xData.m_uGuid1 = pxEntry->GetGuid1();
        xData.m_uGuid2 = pxEntry->GetGuid2();
        xData.m_iType = pxEntry->GetType();
        xData.m_uStateFlags = pxEffect->GetStateFlags();
        xData.m_xPosition = pxEffect->GetLastPosition();

        const Asura_CFX_PFX_Handle *const pxPFXHandle = pxEffect->GetPFXHandle();
        const Asura_CFX_SE_Handle *const pxSEHandle = pxEffect->GetSEHandle();

        if (pxSEHandle) {

            xData.m_uSEHash = pxSEHandle->m_uSEHash;
            xData.m_fVolumeScale = pxSEHandle->GetVolumeScale();
        }

        if (pxPFXHandle) {

            xData.m_uPFXHash = pxPFXHandle->m_uPFXHash;
            xData.m_uPFXFlags = pxPFXHandle->m_uPFXFlags;
            xData.m_xNormal = pxPFXHandle->GetLastNormal();
        }

        pxEffect->ClearCreatedUpdatedFlags();

        ++xTemp.m_uNumEntries;
    }

    if (xTemp.m_uNumEntries > 0) {


        xTemp.Pack(xBitPacker);
        bEntriesAdded = true;
    }
}




// match: 0x011D70E0
void Asura_CollisionFX_System::HandleClientUpdateMessage(const Asura_Message *pxMessage)
{
    if (!s_pxCFXSystem) {

        return;
    }


    if (Asura_Network::IsServer()) {

        ASURA_ASSERT(0, "Server shouldn't be receiving CFX update messages");
        return;
    }

    if (!pxMessage) return;

    if (pxMessage->GetMsgID() != 204) {

        ASURA_ASSERT(0, "Wrong message ID");
        return;
    }

    const float fSentTime = pxMessage->GetSentTime();
    const float fDiffServerTime = fSentTime - Asura_Timers::GetServerAbsoluteTime();
    if (fDiffServerTime < -1.0f) {


        return;
    }

    const bool bOldMessage = fSentTime < s_fLastClientUpdateTimestamp;
    if (!bOldMessage) {

        s_fLastClientUpdateTimestamp = fSentTime;
    }

    if (pxMessage->GetData()) {


        s_pxCFXSystem->UnpackHandleClientUpdateMessage(pxMessage, bOldMessage);
    }


    if (!bOldMessage) {



        for (Asura_CollisionFX_List::Iterator xIt = s_xCollisionList.GetIterator(); !xIt.Done(); xIt.Next()) {

            Asura_CollisionFX_Entry *pxEntry = xIt.GetCurrent();
            if (pxEntry->GetLastCollisionTime() != Asura_Timers::GetLocalScaledTime()) {


                Asura_CFX_Effect *pxEffect = pxEntry->m_pxEffect;
                if (pxEffect) {


                    pxEffect->StopClient();
                }
            }
        }
    }

}

// match: 0x011D7410
void Asura_CollisionFX_System::UnpackHandleClientUpdateMessage(const Asura_Message *pxMessage, const bool bOldMessage)
{

    Asura_Message_CFX_ClientUpdate xTemp;
    Asura_BitUnpacker xUnpacker(pxMessage->GetData(), pxMessage->GetDataSize());
    xTemp.Unpack(xUnpacker);



    if (xUnpacker.GetNextBitToRead() != pxMessage->GetDataSize() * 8 &&
        xUnpacker.GetNextBitToRead() / 8 + 1 != pxMessage->GetDataSize()) {

        ASURA_ASSERT(false, "Asura_CollisionFX_System::UnpackHandleClientUpdateMessage() - Didn't read all of the bitpacked message data");
    }


    for (unsigned int u = 0; u < xTemp.m_uNumEntries; ++u) {

        const Asura_Message_CFX_ClientUpdate_Entry &xDataEntry = xTemp.m_axEntry[u];
        HandleClientUpdateMessageData(xDataEntry, bOldMessage);
    }
}



// match: 0x011D7620
void Asura_CollisionFX_System::HandleClientUpdateMessageData(const Asura_Message_CFX_ClientUpdate_Entry &xData, bool bOldMessage)
{
    Asura_CollisionFX_Entry xTestEntry(xData.m_uGuid1, xData.m_uGuid2, xData.m_iType);
    Asura_CollisionFX_Entry *pxEntry = s_xCollisionList.FindObject(xTestEntry);

    if (!pxEntry || (pxEntry && pxEntry->m_pxEffect && pxEntry->m_pxEffect->IsOneShot())) {

        if (xData.GetCreatedSE() || xData.GetCreatedPFX()) {


            pxEntry = AddEntry(xTestEntry);
            if (pxEntry) {

                Asura_CFX_Effect_PFX_Sound_Event *pxClientEffect = CreateRemoteClientEffect(xData);
                if (pxClientEffect) {

                    pxClientEffect->SetPFXFlag(xData.m_uPFXFlags);
                    pxClientEffect->StartClient(xData.m_xPosition, xData.m_xNormal);

                    pxEntry->SetEffect(pxClientEffect);
                    pxEntry->UpdateDestroyTime(pxClientEffect->GetDestroyDelay());
                }
                else {

                    pxEntry->UpdateDestroyTime(1.0f);
                }
            }
        }
    }
    else if (pxEntry) {



        if (!bOldMessage) {

            Asura_CFX_Effect *pxEffect = pxEntry->m_pxEffect;
            if (pxEffect) {

                if (xData.GetCreatedSE() || xData.GetCreatedPFX()) {

                    UpdateExistingEntrySEHandle(xData, *pxEffect);
                    UpdateExistingEntryPFXHandle(xData, *pxEffect);

                    pxEffect->StopClient();
                    pxEffect->StartClient(xData.m_xPosition, xData.m_xNormal);
                }
                else {


                    const Asura_Vector_3 *pxPosition = xData.GetUpdatedPosition() ? &xData.m_xPosition : NULL;
                    const Asura_Vector_3 *pxNormal = xData.GetUpdatedNormal() ? &xData.m_xNormal : NULL;
                    const float *pfVolumeScale = xData.GetUpdatedVolume() ? &xData.m_fVolumeScale : NULL;

                    pxEffect->UpdateClient(pxPosition, pxNormal, pfVolumeScale);
                }

                pxEntry->UpdateDestroyTime(pxEffect->GetDestroyDelay());
            }
            else {

                pxEntry->UpdateDestroyTime(1.0f);
            }
        }
        else {

            pxEntry->UpdateDestroyTime(1.0f);
        }
    }
}




// match: 0x011D7C70
void Asura_CollisionFX_System::UpdateExistingEntrySEHandle(const Asura_Message_CFX_ClientUpdate_Entry &xData, Asura_CFX_Effect &xEffect)
{

    Asura_CFX_SE_Handle *pxSEHandle = xEffect.GetSEHandle();
    if (xData.GetCreatedSE() && pxSEHandle) {

        pxSEHandle->m_uSEHash = xData.m_uSEHash;
        pxSEHandle->SetVolumeScale(xEffect, xData.m_fVolumeScale, false);
    }
}




// match: 0x011D7D20
void Asura_CollisionFX_System::UpdateExistingEntryPFXHandle(const Asura_Message_CFX_ClientUpdate_Entry &xData, Asura_CFX_Effect &xEffect)
{

    Asura_CFX_PFX_Handle *pxPFXHandle = xEffect.GetPFXHandle();
    if (xData.GetCreatedPFX() && pxPFXHandle) {

        pxPFXHandle->m_uPFXHash = xData.m_uPFXHash;
        pxPFXHandle->m_uPFXFlags = xData.m_uPFXFlags;
    }
}




// match: 0x011D7DC0
Asura_CFX_Effect_PFX_Sound_Event *Asura_CollisionFX_System::CreateRemoteClientEffect(const Asura_Message_CFX_ClientUpdate_Entry &xData)
{
    return new Asura_CFX_Effect_PFX_Sound_Event(
        xData.m_uPFXHash, xData.m_uSEHash, 3, xData.m_fVolumeScale);
}








// match: 0x011D7E90
void Asura_CollisionFX_System::SendClientCreateDecalMessage(const Asura_CFX_Decal_Handle &xHandle, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xNormal, const Asura_Vector_3 *pxTopDirection)
{

    if (!ShouldSendCreateClientDecalMessages()) { return; }


    Asura_Message_CFX_ClientCreateDecal xTemp(xHandle, xPosition, xNormal, pxTopDirection);


    const unsigned int uBufferSize = sizeof(xTemp);
    unsigned int uDataSize = 0;
    Asura_BitPacker xBitPacker(uBufferSize);
    xTemp.Pack(xBitPacker);
    const void *pCompressedData = xBitPacker.GetResult(uDataSize);

    Asura_Message *pxMessage = Asura_Network::CreateMessage(205, uDataSize, 0, NULL);
    if (pxMessage) {

        pxMessage->SetFromGuid(0);
        pxMessage->SetToGuid(9);

        if (uDataSize > 0) {

            void *pData = pxMessage->GetData();
            if (pData) {

                Asura_Mem::Copy(pData, pCompressedData, uDataSize);
            }
        }

        Asura_Network::Send(pxMessage, true, true);
    }

}




// match: 0x011D8070
void Asura_CollisionFX_System::HandleClientCreateDecalMessage(const Asura_Message *pxMessage)
{

    if (Asura_Network::IsServer()) {

        ASURA_ASSERT(0, "Server shouldn't be receiving CFX create decal messages");
        return;
    }

    if (!pxMessage) return;

    if (pxMessage->GetMsgID() != 205) {

        ASURA_ASSERT(0, "Wrong message ID");
        return;
    }

    if (pxMessage->GetData()) {


        Asura_Message_CFX_ClientCreateDecal xTemp;
        Asura_BitUnpacker xUnpacker(pxMessage->GetData(), pxMessage->GetDataSize());
        xTemp.Unpack(xUnpacker);


        ASURA_ASSERT(xUnpacker.GetNumBitsRemaining() < 8, "Didn't read all of the bitpacked message data");
        ASURA_ASSERT(xUnpacker.Unpack(xUnpacker.GetNumBitsRemaining()) == 0, "Didn't read all of the bitpacked message data");


        Asura_Vector_3 xPosition;
        Asura_Vector_3 xNormal;
        Asura_Vector_3 xTopDirection;
        const Asura_CFX_Decal_Handle &xHandle = xTemp.GetHandle();
        xTemp.GetPosition(xPosition);
        xTemp.GetNormal(xNormal);

        if (xTemp.GetTopDirection(xTopDirection)) {

            Asura_Decal_CreationParams xParams(xPosition, xNormal, xTopDirection, xHandle.GetProperties());

            Asura_Decal_Manager::AddDecal(xParams);
        }
        else {

            Asura_Decal_CreationParams xParams(xPosition, xNormal, xHandle.GetProperties());

            Asura_Decal_Manager::AddDecal(xParams);
        }
    }


}





// match: 0x011D85A0
void Asura_Message_CFX_ClientUpdate::Pack(Asura_BitPacker &xPacker) const
{
    ASURA_ASSERT(m_uNumEntries>0, "Error: number of entries is zero");
    xPacker.Pack(m_uNumEntries - 1, 5);
    for (unsigned int u = 0; u < m_uNumEntries; ++u) {

        m_axEntry[u].Pack(xPacker);
    }
}
// match: 0x011D86A0
void Asura_Message_CFX_ClientUpdate::Unpack(Asura_BitUnpacker &xUnpacker)
{
    m_uNumEntries = xUnpacker.Unpack(5) + 1;
    for (unsigned int u = 0; u < m_uNumEntries; ++u) {

        m_axEntry[u].Unpack(xUnpacker);
    }
}



















// match: 0x011D8740
void Asura_Message_CFX_ClientUpdate_Entry::Pack(Asura_BitPacker &xPacker) const
{


    const bool bShortID = m_uGuid2 == 0 && (m_iType == 0 || m_iType == 1) &&
                          m_uGuid1 >= 100000 &&
                          m_uGuid1 < 100000 + (1u << 14);


    xPacker.PackBool(bShortID);

    if (bShortID) {



        const unsigned int uGuidOffset = m_uGuid1 - 100000;
        xPacker.Pack(uGuidOffset, 14);
        xPacker.PackBool(m_iType == 1);
    }
    else {



        Asura_MessagePacking::PackGuid(m_uGuid1, &xPacker);
        Asura_MessagePacking::PackGuid(m_uGuid2, &xPacker);



        const int iType = Asura_Maths::ClampToRange(m_iType, 0, iASURA_CFX_MAX_NUM_TYPES);
        ASURA_ASSERT(iType == m_iType, "Clamped CFX entry type to fit range");
        xPacker.Pack(iType, 3);
    }



    xPacker.PackBool(GetCreatedSE());
    xPacker.PackBool(GetCreatedPFX());


    if (!GetCreatedSE() && !GetCreatedPFX()) {

        xPacker.PackBool(GetUpdatedPosition());
        xPacker.PackBool(GetUpdatedNormal());
        xPacker.PackBool(GetUpdatedVolume());
    }



    if (GetCreatedSE()) {

        xPacker.Pack(m_uSEHash, 32);
    }


    if (GetCreatedSE() || GetUpdatedVolume()) {

        if (m_fVolumeScale >= 0.99f) {

            xPacker.PackBool(false);
        }
        else {

            xPacker.PackBool(true);
            Asura_CompressedFloat xFloat(0.0f, 1.0f, 7);
            xFloat.FromFloat(m_fVolumeScale, false);
            xFloat.Pack(xPacker);
        }
    }



    if (GetCreatedPFX()) {

        xPacker.Pack(m_uPFXHash, 32);

        if (m_uPFXFlags == 0xF) {

            xPacker.PackBool(false);
        }
        else {


            xPacker.PackBool(true);
            xPacker.Pack(static_cast<unsigned short>(m_uPFXFlags), 16);
        }
    }



    if (GetCreatedSE() || GetCreatedPFX() || GetUpdatedPosition()) {

        Asura_NetMsg_System::CompressPosition(m_xPosition, xPacker);
    }


    if (GetCreatedPFX() || GetUpdatedNormal()) {

        unsigned short usNormal = 0;
        Asura_NetMsg_Data_CompressedNormal::To16Bits(m_xNormal, &usNormal);
        xPacker.Pack(usNormal, 16);
    }
}


// match: 0x011D91E0
void Asura_Message_CFX_ClientUpdate_Entry::Unpack(Asura_BitUnpacker &xUnpacker)
{

    const bool bShortID = xUnpacker.UnpackBool();

    if (bShortID) {



        const unsigned int uGuidOffset = xUnpacker.Unpack(14);

        m_uGuid1 = uGuidOffset + 100000;
        m_uGuid2 = 0;

        const bool bTypeOne = xUnpacker.UnpackBool();
        m_iType = bTypeOne ? 1 : 0;
    }
    else {



        m_uGuid1 = Asura_MessagePacking::UnpackGuid(&xUnpacker);
        m_uGuid2 = Asura_MessagePacking::UnpackGuid(&xUnpacker);



        m_iType = xUnpacker.Unpack(3);
    }



    m_uStateFlags = 0;

    if (xUnpacker.UnpackBool()) {

        m_uStateFlags |= 0x04000000;
    }
    if (xUnpacker.UnpackBool()) {

        m_uStateFlags |= 0x08000000;
    }


    if (!GetCreatedSE() && !GetCreatedPFX()) {

        if (xUnpacker.UnpackBool()) {

            m_uStateFlags |= 0x10000000;
        }
        if (xUnpacker.UnpackBool()) {

            m_uStateFlags |= 0x20000000;
        }
        if (xUnpacker.UnpackBool()) {

            m_uStateFlags |= 0x40000000;
        }
    }



    if (GetCreatedSE()) {

        m_uSEHash = xUnpacker.Unpack(32);
    }


    if (GetCreatedSE() || GetUpdatedVolume()) {

        const bool bVolumeSent = xUnpacker.UnpackBool();
        if (!bVolumeSent) {

            m_fVolumeScale = 1.0f;
        }
        else {

            Asura_CompressedFloat xFloat(0.0f, 1.0f, 7);
            xFloat.Unpack(xUnpacker);
            xFloat.ToFloat(m_fVolumeScale);
        }
    }



    if (GetCreatedPFX()) {

        m_uPFXHash = xUnpacker.Unpack(32);

        const bool bFlagsSent = xUnpacker.UnpackBool();
        if (!bFlagsSent) {

            m_uPFXFlags = 0xF;
        }
        else {


            m_uPFXFlags = xUnpacker.Unpack(16);
        }
    }



    if (GetCreatedSE() || GetCreatedPFX() || GetUpdatedPosition()) {

        Asura_NetMsg_System::UncompressPosition(m_xPosition, xUnpacker);
    }


    if (GetCreatedPFX() || GetUpdatedNormal()) {

        const unsigned short usNormal = static_cast<unsigned short>(xUnpacker.Unpack(16));
        Asura_NetMsg_Data_CompressedNormal::From16Bits(usNormal, &m_xNormal);
        m_xNormal.Normalise();
    }
}





// match: 0x011D9880
Asura_Message_CFX_ClientCreateDecal::Asura_Message_CFX_ClientCreateDecal()
    : m_xHandle(NULL),
      m_xPosition(Asura_Maths::ZeroVector3),
      m_xNormal(0.0f, -1.0f, 0.0f),
      m_bAlignWithVelocity(false),
      m_xTopDirection(1.0f, 0.0f, 0.0f)
{
}



// match: 0x011D9940
Asura_Message_CFX_ClientCreateDecal::Asura_Message_CFX_ClientCreateDecal(const Asura_CFX_Decal_Handle &xHandle, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xNormal, const Asura_Vector_3 *pxTopDirection)
    : m_xHandle(xHandle),
      m_xPosition(xPosition),
      m_xNormal(xNormal)
{
    if (pxTopDirection) {

        m_bAlignWithVelocity = true;
        m_xTopDirection = *pxTopDirection;
        m_xTopDirection.Normalise();
    }
    else {

        m_bAlignWithVelocity = false;
    }
}
// match: 0x011D9A80
void Asura_Message_CFX_ClientCreateDecal::Reset()
{
    m_xHandle.Reset();
    m_xPosition.Zero();
    m_xNormal = Asura_Vector_3(0.0f, -1.0f, 0.0f);
    m_bAlignWithVelocity = false;
    m_xTopDirection = Asura_Vector_3(1.0f, 0.0f, 0.0f);
}

// match: 0x011D9B50
void Asura_Message_CFX_ClientCreateDecal::Pack(Asura_BitPacker &xPacker) const
{

    m_xHandle.Pack(xPacker);


    Asura_NetMsg_System::CompressPosition(m_xPosition, xPacker);


    unsigned short usNormal = 0;
    Asura_NetMsg_Data_CompressedNormal::To16Bits(m_xNormal, &usNormal);
    xPacker.Pack(usNormal, 16);


    xPacker.PackBool(m_bAlignWithVelocity);


    if (m_bAlignWithVelocity) {

        unsigned short usTopDirection = 0;
        Asura_NetMsg_Data_CompressedNormal::To16Bits(m_xTopDirection, &usTopDirection);
        xPacker.Pack(usTopDirection, 16);
    }
}


// match: 0x011D9D00
void Asura_Message_CFX_ClientCreateDecal::Unpack(Asura_BitUnpacker &xUnpacker)
{

    m_xHandle.Unpack(xUnpacker);


    Asura_NetMsg_System::UncompressPosition(m_xPosition, xUnpacker);


    const unsigned short usNormal = static_cast<unsigned short>(xUnpacker.Unpack(16));
    Asura_NetMsg_Data_CompressedNormal::From16Bits(usNormal, &m_xNormal);
    m_xNormal.Normalise();


    m_bAlignWithVelocity = xUnpacker.UnpackBool();


    if (m_bAlignWithVelocity) {

        const unsigned short usTopDirection = static_cast<unsigned short>(xUnpacker.Unpack(16));
        Asura_NetMsg_Data_CompressedNormal::From16Bits(usTopDirection, &m_xTopDirection);
        m_xTopDirection.Normalise();
    }
}

// match: 0x011D9E70
bool Asura_Message_CFX_ClientCreateDecal::GetTopDirection(Asura_Vector_3 &xTopDirection) const
{
    if (m_bAlignWithVelocity) {

        xTopDirection = m_xTopDirection;
        return true;
    }
    else {

        return false;
    }
}
