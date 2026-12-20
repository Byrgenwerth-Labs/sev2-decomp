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




// data: 0x019A0BC0
const int iASURA_CFX_MAX_NUM_TYPES = 7;
























// data: 0x01BEC1E8
Asura_CollisionFX_System *Asura_CollisionFX_System::s_pxCFXSystem = NULL;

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
