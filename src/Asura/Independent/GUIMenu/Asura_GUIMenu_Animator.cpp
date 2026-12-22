#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_Element_Base.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Sound/Asura_Dialogue.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Sound/Asura_Dynamic_Music_System.h"
#include "Core/Asura_MemoryManagement_DebugOn.h"

// data: 0x01BAA958
float Asura_GUIMenu_Animator_Sequence::s_fGlobalAnimationTimer = 0.0f;
// data: 0x01BAA955
bool Asura_GUIMenu_Animator_Sequence::s_bUseOldAnimStateFlags = false;
// data: 0x01BAA954
static bool g_bShuttingDown = false;
// data: 0x01A2E414
int Asura_GUIMenu_Trigger::s_iMAX_USER_EVENTS = 29;

// data: 0x01BAA97C
static Asura_TemplateHashTree<Asura_GUIMenu_Animator_Sequence *> g_xSequenceTree;
















































// match: 0x00F6F9B0
Asura_GUIMenu_Animator_Sequence::Asura_GUIMenu_Animator_Sequence(const char *szName)
    : m_uStateFlags(0),
      m_uModifyType(0),
      m_eDataType(ASURA_GUIMENU_ANIMATOR_DATA_TYPE_INVALID),
      m_uNumberOfFrames(0),
      m_pfFrameTimes(NULL),
      m_pFrameData(NULL),
      m_fDuration(0.0f),
      m_uFlags(0)
{
    m_uHashID = Asura_GetHashID(szName);

    Asura_GUIMenu_Animator_Storage::AddSequenceToTree(*this);


}
// match: 0x00F6FAB0
Asura_GUIMenu_Animator_Sequence::~Asura_GUIMenu_Animator_Sequence()
{
    Asura_GUIMenu_Animator_Storage::RemoveSequenceFromTree(*this);
    delete[] m_pfFrameTimes;
    Asura_Deallocate(m_pFrameData, __FILE__, __LINE__);


}














































// match: 0x00F6FB70
void Asura_GUIMenu_Animator_Sequence::Update()
{

    s_fGlobalAnimationTimer += Asura_Timers::GetFrameTime();
}
// match: 0x00F6FBD0
float Asura_GUIMenu_Animator_Sequence::GetFrameTime(unsigned int u) const
{
    ASURA_ASSERT(u < m_uNumberOfFrames, "invalid frame");
    return m_pfFrameTimes[u];
}
// match: 0x00F6FC90
void *Asura_GUIMenu_Animator_Sequence::GetFrameData(unsigned int u) const
{
    ASURA_ASSERT(u < m_uNumberOfFrames, "invalid frame");
    return static_cast<unsigned char *>(m_pFrameData) + GetFrameDataSize(m_eDataType) * u;
}
// match: 0x00F6FD60
// stop: byte-identical; relocation CRC differs on local static ucIgnore scope numbering in switch default assert
unsigned int Asura_GUIMenu_Animator_Sequence::GetFrameDataSize(ASURA_GUIMENU_ANIMATOR_DATA_TYPE eDataType)
{
    switch (eDataType) {
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_FLOAT:


            return sizeof(float);
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_INT:


            return sizeof(int);
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_VECTOR2:


            return sizeof(Asura_Vector_2);
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_UVSET:


            return sizeof(Asura_GUIMenu_UV_Set);
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_RGBA:


            return sizeof(Asura_RGBA);
        default:


            ASURA_ASSERT(false, "invalid data type");


            return 0;
    }
}

// match: 0x00F6FE90
void *Asura_GUIMenu_Animator_Sequence::AllocateFrameData(unsigned int uNumFrames, ASURA_GUIMENU_ANIMATOR_DATA_TYPE eDataType)
{
    unsigned int uTypeSize = GetFrameDataSize(eDataType);
    if (uTypeSize == 0) {

        return NULL;
    }

    unsigned int uSize = uTypeSize * uNumFrames;
    void *pFrameData = Asura_Allocate(uSize, __FILE__, __LINE__, 0);
    Asura_Mem::Set(pFrameData, 0, uSize);
    return pFrameData;
}

// match: 0x00F6FF40
// stop: byte-identical; relocation CRC differs on local static ucIgnore scope numbering in switch default assert
void Asura_GUIMenu_Animator_Sequence::CopyFrameData(void *pDestArray, unsigned int uDestFrame, const void *pSrcArray, unsigned int uSrcFrame, ASURA_GUIMENU_ANIMATOR_DATA_TYPE eDataType)
{
    switch (eDataType) {
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_FLOAT:
        {
            float *pxDest = static_cast<float *>(pDestArray) + uDestFrame;
            const float *pxSrc = static_cast<const float *>(pSrcArray) + uSrcFrame;
            *pxDest = *pxSrc;
            return;
        }
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_INT:
        {
            int *pxDest = static_cast<int *>(pDestArray) + uDestFrame;
            const int *pxSrc = static_cast<const int *>(pSrcArray) + uSrcFrame;
            *pxDest = *pxSrc;
            return;
        }
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_VECTOR2:
        {
            Asura_Vector_2 *pxDest = static_cast<Asura_Vector_2 *>(pDestArray) + uDestFrame;
            const Asura_Vector_2 *pxSrc = static_cast<const Asura_Vector_2 *>(pSrcArray) + uSrcFrame;
            *pxDest = *pxSrc;
            return;
        }
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_UVSET:
        {
            Asura_GUIMenu_UV_Set *pxDest = static_cast<Asura_GUIMenu_UV_Set *>(pDestArray) + uDestFrame;
            const Asura_GUIMenu_UV_Set *pxSrc = static_cast<const Asura_GUIMenu_UV_Set *>(pSrcArray) + uSrcFrame;
            *pxDest = *pxSrc;
            return;
        }
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_RGBA:
        {
            Asura_RGBA *pxDest = static_cast<Asura_RGBA *>(pDestArray) + uDestFrame;
            const Asura_RGBA *pxSrc = static_cast<const Asura_RGBA *>(pSrcArray) + uSrcFrame;
            *pxDest = *pxSrc;
            return;
        }
        default:


            ASURA_ASSERT(false, "invalid data type");
            break;
    }
}

// data: 0x01A2E3E8
static const char *s_apcTriggerActionType[Asura_GUIMenu_Trigger::MAX_ACTION_TYPES + 1] = {
    "Play Animation",
    "Play Animation in Reverse",
    "Pause Animation",
    "Set Animation to First Frame",
    "Set Animation to Last Frame",
    "Reset Animation",
    "Play Sound Event",
    "Play Dynamic Music",
    "Stop All Triggered Sound Events",
    "Play Dialogue Event",
    "MAX_ACTION_TYPES"
};

// data: 0x01A2E418
static const char *s_apcTriggerEventType[Asura_GUIMenu_Trigger::MAX_EVENT_TYPES + 1] = {
    "EVENT_INVALID",
    "Enter Disabled State",
    "Exit Disabled State",
    "Enter Default State",
    "Exit Default State",
    "Enter Clicked State",
    "Exit Clicked State",
    "Enter Roll-On State",
    "Exit Roll-On State",
    "Enter Roll-Off State",
    "Exit Roll-Off State",
    "Enter hilighted State",
    "Exit hilighted State",
    "Enter Editing State",
    "Exit Editing State",
    "Menu Page Open",
    "Menu Page Closed",
    "Menu Page Opening (forwards)",
    "Menu Page Closing (forwards)",
    "Menu Page Opening (backwards)",
    "Menu Page Closing (backwards)",
    "Widget/Element is Hidden",
    "Widget/Element is Shown",
    "Menu Page Initialise",
    "Initial Widget Selection",
    "Condition 1",
    "Condition 2",
    "Condition 3",
    "Condition 4",
    "RESERVED5",
    "RESERVED6",
    "RESERVED7",
    "RESERVED8",
    "RESERVED9",
    "RESERVED10",
    "RESERVED11",
    "RESERVED12",
    "RESERVED13",
    "RESERVED14",
    "RESERVED15",
    "RESERVED16",
    "RESERVED17",
    "RESERVED18",
    "RESERVED19",
    "RESERVED20",
    "RESERVED21",
    "Menu Page starts Fade In",
    "Menu Page finishes Fade In",
    "Menu Page starts Fade Out",
    "Menu Page finished Fade Out",
    "ENTER_ALL_STATES",
    "EXIT_ALL_STATES",
    "MAX_EVENT_TYPES"
};











































































































































































































































































































































// match: 0x00F70150
// stop: byte-identical; relocation CRC differs on local static ucIgnore scope numbering in nested asserts
bool Asura_GUIMenu_Animator_Sequence::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 5) {


        ASURA_ASSERTF(false, "GUIMenu Animator Sequence version unknown (%u > %u)", uVersion, 5);
        return false;
    }

    ASURA_ASSERT(!m_uNumberOfFrames, "already set up");
    xStream >> m_uStateFlags;
    xStream >> m_uModifyType;
    Asura_ReadFromStream_Enum_Wrapper<ASURA_GUIMENU_ANIMATOR_DATA_TYPE> xDataTypeEnumWrapper(m_eDataType);
    xStream >> xDataTypeEnumWrapper;
    xStream >> m_uNumberOfFrames;



    ASURA_ASSERT(m_uNumberOfFrames < 1024, "suspiciously-large number of frames");
    m_pfFrameTimes = new float[m_uNumberOfFrames];
    m_pFrameData = AllocateFrameData(m_uNumberOfFrames, m_eDataType);
    Asura_ReadFromStream_Array_Wrapper<float> xArrayTimesWrapper(m_uNumberOfFrames, m_pfFrameTimes);
    xStream >> xArrayTimesWrapper;
    switch (m_eDataType) {
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_FLOAT:
        {
            Asura_ReadFromStream_Array_Wrapper<float> xArrayWrapper(m_uNumberOfFrames, static_cast<float *>(m_pFrameData));
            xStream >> xArrayWrapper;
            break;
        }
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_INT:
        {
            Asura_ReadFromStream_Array_Wrapper<int> xArrayWrapper(m_uNumberOfFrames, static_cast<int *>(m_pFrameData));
            xStream >> xArrayWrapper;
            break;
        }
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_VECTOR2:
        {
            Asura_ReadFromStream_Array_Wrapper<Asura_Vector_2> xArrayWrapper(m_uNumberOfFrames, static_cast<Asura_Vector_2 *>(m_pFrameData));
            xStream >> xArrayWrapper;
            break;
        }
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_UVSET:
        {
            Asura_ReadFromStream_Array_Wrapper<float> xArrayWrapper(m_uNumberOfFrames * 4, static_cast<float *>(m_pFrameData));
            xStream >> xArrayWrapper;
            break;
        }
        case ASURA_GUIMENU_ANIMATOR_DATA_TYPE_RGBA:
        {
            Asura_ReadFromStream_Array_Wrapper<float> xArrayWrapper(m_uNumberOfFrames * 4, static_cast<float *>(m_pFrameData));
            xStream >> xArrayWrapper;
            break;
        }
        default:




            ASURA_ASSERT(false, "invalid data type");
            break;
    }
    xStream >> m_fDuration;
    xStream >> m_uFlags;
    if (uVersion < 1) {
        m_bPlayToEnd = false;
    }
    if (uVersion >= 2) {
        m_xConsoleVar.ReadFromChunkStream(xStream);
        xStream >> m_bUseGlobalTime;
    }
    if (uVersion >= 3) {
        xStream >> m_bSmoothConsoleVar;
        xStream >> m_fSmoothFrameTime;
    }
    if (uVersion >= 4) {
        unsigned int uEaseType;
        xStream >> uEaseType;
        m_eEaseType = static_cast<ASURA_GUIMENU_ANIMATOR_EASE_TYPE>(uEaseType);
    }
    if (uVersion >= 5) {
        m_xTriggers.ReadFromChunkStream(xStream);
        xStream >> s_bUseOldAnimStateFlags;
    } else {
        Asura_GUIMenu_Trigger_System::ConvertOldSystem(this);
        s_bUseOldAnimStateFlags = true;
    }
    return true;
}


















// match: 0x00F70800
bool Asura_GUIMenu_Animator_Sequence::SkipChunkData(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 5) {


        ASURA_ASSERTF(false, "GUIMenu Animator Sequence version unknown (%u > %u)", uVersion, 5);
        return false;
    }
    unsigned int uStateFlags;
    unsigned int uDataToModify;
    ASURA_GUIMENU_ANIMATOR_DATA_TYPE eDataType;
    unsigned int uNumberOfFrames;
    float fDuration;
    unsigned int uFlags;
    Asura_GUIMenu_ConsoleVar xConsoleVar;
    bool bUseGlobalTime;
    bool bSmoothVar;
    float fSmoothFrameTime;
    unsigned int iEaseType;
    xStream >> uStateFlags;
    xStream >> uDataToModify;
    Asura_ReadFromStream_Enum_Wrapper<ASURA_GUIMENU_ANIMATOR_DATA_TYPE> xDataTypeEnumWrapper(eDataType);
    xStream >> xDataTypeEnumWrapper;
    xStream >> uNumberOfFrames;




    ASURA_ASSERT(uNumberOfFrames < 1024, "suspiciously-large number of frames");
    xStream.Skip(uNumberOfFrames * sizeof(float));
    xStream.Skip(GetFrameDataSize(eDataType) * uNumberOfFrames);
    xStream >> fDuration;
    xStream >> uFlags;
    if (uVersion >= 2) {
        xConsoleVar.ReadFromChunkStream(xStream);
        xStream >> bUseGlobalTime;
    }
    if (uVersion >= 3) {
        xStream >> bSmoothVar;
        xStream >> fSmoothFrameTime;
    }
    if (uVersion >= 4) {
        xStream >> iEaseType;
    }
    if (uVersion >= 5) {
        Asura_GUIMenu_Trigger_Collection xTempTriggers;
        Asura_GUIMenu_Trigger_Collection::SkipChunkData(xStream);
        bool bUseOldFlags;
        xStream >> bUseOldFlags;
    }
    return true;
}







































































































// match: 0x00F70CE0
Asura_GUIMenu_Animator::Asura_GUIMenu_Animator()
    : m_pxSequence(NULL),
      m_fTimer(0.0f),
      m_fSpeed(1.0f),
      m_uFrameStamp(0xFFFFFFFFu),
      m_fDelay(0.0f),
      m_fDelayTimer(0.0f),
      m_fCurrentConsoleVar(0.0f),
      m_uConditionsTriggered(0),
      m_bShouldStartActive(true),
      m_bLastKnownIsStartConditionMet(false),
      m_bInitialiseToEnd(false),
      m_bPlaying(false),
      m_bReverse(false)
{

}
// match: 0x00F70E30
Asura_GUIMenu_Animator::Asura_GUIMenu_Animator(const Asura_GUIMenu_Animator &xOther)
{
    *this = xOther;

}
// match: 0x00F70EB0
Asura_GUIMenu_Animator::~Asura_GUIMenu_Animator()
{

}
// match: 0x00F70F10
// stop: VC9 emits fld/fstp instead of movss for direct float member-to-member copies (m_fSpeed, m_fDelay, m_fDelayTimer)
Asura_GUIMenu_Animator &Asura_GUIMenu_Animator::operator=(const Asura_GUIMenu_Animator &xOther) {
    if (this == &xOther) {

        ASURA_ASSERT(false, "unexpected copy-to-self");
        return *this;
    }


    m_xSequenceName = xOther.m_xSequenceName;


    m_xStartConditions.Copy(&xOther.m_xStartConditions);

    m_pxSequence = xOther.m_pxSequence;
    m_fTimer = 0.0f;
    m_fSpeed = xOther.m_fSpeed;
    m_fDelay = xOther.m_fDelay;
    m_fDelayTimer = xOther.m_fDelay;
    m_uFrameStamp = 0xFFFFFFFFu;





    m_bShouldStartActive = xOther.m_bShouldStartActive;
    m_bLastKnownIsStartConditionMet = xOther.m_bLastKnownIsStartConditionMet;

    m_bInitialiseToEnd = xOther.m_bInitialiseToEnd;

    m_bPlaying = xOther.m_bPlaying;
    m_bReverse = xOther.m_bPlaying;

    return *this;
}
// match: 0x00F71140
void Asura_GUIMenu_Animator::Initialise(bool bInitMenuPage)
{
    m_uConditionsTriggered = 0;
    if (Asura_GUIMenu_Animator_Sequence::UseOldAnimStateFlags() == true && bInitMenuPage == true && m_bInitialiseToEnd) {
        Finish();
        m_uFrameStamp = Asura_Timers::GetFrameNumber();
    } else if (m_bShouldStartActive) {
        Start();
    } else {
        Finish();
    }
}























// match: 0x00F71240
bool Asura_GUIMenu_Animator::ShouldUseAnimator(unsigned int uStateFlags)
{






    if (Asura_GUIMenu_Animator_Sequence::UseOldAnimStateFlags() == true) {

        return (GetStateFlags() & uStateFlags) != 0 || IsPlayingToEnd();
    }













    return m_bPlaying;
}
// match: 0x00F712F0
void Asura_GUIMenu_Animator::UpdateStartCondition()
{

    if (m_xStartConditions.m_uNumConditionVars != 0) {


        const bool bConditionMet = IsStartConditionMet();

        if (bConditionMet && !m_bLastKnownIsStartConditionMet) {

            Start();
        }

        m_bLastKnownIsStartConditionMet = bConditionMet;
    }
}
// match: 0x00F713F0
void Asura_GUIMenu_Animator::UpdateConditionTriggers()
{
    if (!m_pxSequence) {
        return;
    }
    const Asura_GUIMenu_Trigger_Collection *pxTriggers = m_pxSequence->GetTriggerCollection();
    if (pxTriggers) {
        unsigned int uConditionsThisFrame = pxTriggers->EvaluateConditionalTriggers();
        if (uConditionsThisFrame != m_uConditionsTriggered) {
            unsigned int uNewlyTriggered = (~m_uConditionsTriggered) & uConditionsThisFrame;
            if (uNewlyTriggered) {
                unsigned int uBit = 1;
                for (unsigned int i = Asura_GUIMenu_Trigger::CONDITION_VAR_1; i <= Asura_GUIMenu_Trigger::CONDITION_VAR_LAST; ++i, uBit <<= 1) {
                    if (uNewlyTriggered & uBit) {
                        ProcessTriggerEvent(static_cast<Asura_GUIMenu_Trigger::Event_Type>(i));
                    }
                }
            }
            m_uConditionsTriggered = uConditionsThisFrame;
        }
    }
}





// match: 0x00F71530
void Asura_GUIMenu_Animator::Finish()
{
    m_fTimer = GetDuration();
    m_fDelayTimer = 0.0f;
}

// match: 0x00F715A0
unsigned int Asura_GUIMenu_Animator::GetStateFlags() const
{


    ASURA_ASSERT(m_pxSequence, "no sequence");

    if (m_pxSequence) {

        return m_pxSequence->GetStateFlags();
    }
    return 0;
}

// match: 0x00F716B0
unsigned int Asura_GUIMenu_Animator::GetModifyType() const
{


    ASURA_ASSERT(m_pxSequence, "no sequence");

    if (m_pxSequence) {

        return m_pxSequence->GetModifyType();
    }
    return 0;
}
// match: 0x00F717C0
bool Asura_GUIMenu_Animator::IsLooping() const
{


    ASURA_ASSERT(m_pxSequence, "no sequence");

    if (m_pxSequence) {

        return m_pxSequence->GetLoop() || m_pxSequence->GetLoopBackAndForth();
    }
    return false;
}
// match: 0x00F71960
bool Asura_GUIMenu_Animator::IsAtEnd() const
{
    bool bResult = false;

    if (!IsLooping()) {

        if (IsPlaying()) {

            if (m_bReverse) {

                bResult = (m_fTimer == 0.0f);
            } else {
                bResult = (m_fTimer == GetDuration());
            }
        }
    }
    return bResult;
}
// match: 0x00F71AD0
float Asura_GUIMenu_Animator::GetDuration() const
{


    ASURA_ASSERT(m_pxSequence, "no sequence");

    if (m_pxSequence) {

        if (GetSpeed() != 0.0f) {

            return Asura_Maths::Abs(m_pxSequence->GetDuration() / GetSpeed());
        }
    }
    return 0.0f;
}
// match: 0x00F71CC0
Asura_Vector_2 Asura_GUIMenu_Animator::GetVector2Data()
{
    ASURA_ASSERT(m_pxSequence && m_pxSequence->GetDataType() == ASURA_GUIMENU_ANIMATOR_DATA_TYPE_VECTOR2, "incorrect data type");
    unsigned int uFrame;
    unsigned int uNextFrame;
    float fLerp;
    if (Update(uFrame, uNextFrame, fLerp)) {
        const Asura_Vector_2 *pxFrameVec2 = static_cast<const Asura_Vector_2 *>(m_pxSequence->GetFrameData(uFrame));
        if (fLerp != 0.0f) {
            const Asura_Vector_2 *pxNextFrameVec2 = static_cast<const Asura_Vector_2 *>(m_pxSequence->GetFrameData(uNextFrame));
            return *pxFrameVec2 + (*pxNextFrameVec2 - *pxFrameVec2) * fLerp;
        } else {
            return *pxFrameVec2;
        }
    }
    return Asura_Maths::ZeroVector2;
}





// match: 0x00F72030
float Asura_GUIMenu_Animator::GetFloatData()
{
    ASURA_ASSERT(m_pxSequence && m_pxSequence->GetDataType() == ASURA_GUIMENU_ANIMATOR_DATA_TYPE_FLOAT, "incorrect data type");
    unsigned int uFrame;
    unsigned int uNextFrame;
    float fLerp;
    if (Update(uFrame, uNextFrame, fLerp)) {
        const float *pfFrame = static_cast<const float *>(m_pxSequence->GetFrameData(uFrame));
        if (fLerp != 0.0f) {
            const float *pfNextFrame = static_cast<const float *>(m_pxSequence->GetFrameData(uNextFrame));
            return *pfFrame + (*pfNextFrame - *pfFrame) * fLerp;
        } else {
            return *pfFrame;
        }
    }
    return 0.0f;
}






// match: 0x00F721F0
int Asura_GUIMenu_Animator::GetIntData()
{
    ASURA_ASSERT(m_pxSequence && m_pxSequence->GetDataType() == ASURA_GUIMENU_ANIMATOR_DATA_TYPE_INT, "incorrect data type");
    unsigned int uFrame;
    unsigned int uNextFrame;
    float fLerp;
    if (Update(uFrame, uNextFrame, fLerp)) {
        const int *piFrame = static_cast<const int *>(m_pxSequence->GetFrameData(uFrame));
        if (fLerp != 0.0f) {
            const int *piNextFrame = static_cast<const int *>(m_pxSequence->GetFrameData(uNextFrame));
            return *piFrame + Asura_Maths::FloatToInt(static_cast<float>(*piNextFrame - *piFrame) * fLerp);
        } else {
            return *piFrame;
        }
    }
    return 0;
}






// match: 0x00F72440
bool Asura_GUIMenu_Animator::GetUVSetData(Asura_GUIMenu_UV_Set &xSet0, Asura_GUIMenu_UV_Set &xSet1, float &fCrossFadeAlpha)
{
    ASURA_ASSERT(m_pxSequence && m_pxSequence->GetDataType() == ASURA_GUIMENU_ANIMATOR_DATA_TYPE_UVSET, "incorrect data type");
    unsigned int uFrame;
    unsigned int uNextFrame;
    float fLerp;
    if (Update(uFrame, uNextFrame, fLerp)) {
        const Asura_GUIMenu_UV_Set *pxFrameUVSet = static_cast<const Asura_GUIMenu_UV_Set *>(m_pxSequence->GetFrameData(uFrame));
        if (fLerp != 0.0f) {
            if (m_pxSequence->GetCrossFade()) {
                xSet0 = *pxFrameUVSet;
                const Asura_GUIMenu_UV_Set *pxNextFrameUVSet = static_cast<const Asura_GUIMenu_UV_Set *>(m_pxSequence->GetFrameData(uNextFrame));
                xSet1 = *pxNextFrameUVSet;
                fCrossFadeAlpha = fLerp;
                return true;
            } else {






                ASURA_ASSERT(m_pxSequence->GetInterpolate(), "Expected sequence to interpolate");
                const Asura_GUIMenu_UV_Set *pxNextFrameUVSet = static_cast<const Asura_GUIMenu_UV_Set *>(m_pxSequence->GetFrameData(uNextFrame));
                xSet0.xUV0.u = pxFrameUVSet->xUV0.u + (pxNextFrameUVSet->xUV0.u - pxFrameUVSet->xUV0.u) * fLerp;
                xSet0.xUV0.v = pxFrameUVSet->xUV0.v + (pxNextFrameUVSet->xUV0.v - pxFrameUVSet->xUV0.v) * fLerp;
                xSet0.xUV1.u = pxFrameUVSet->xUV1.u + (pxNextFrameUVSet->xUV1.u - pxFrameUVSet->xUV1.u) * fLerp;
                xSet0.xUV1.v = pxFrameUVSet->xUV1.v + (pxNextFrameUVSet->xUV1.v - pxFrameUVSet->xUV1.v) * fLerp;
                return false;
            }
        } else {
            xSet0 = *pxFrameUVSet;
            return false;
        }
    }
    xSet0.xUV0.u = 0.0f;
    xSet0.xUV0.v = 0.0f;
    xSet0.xUV1.u = 0.0f;
    xSet0.xUV1.v = 0.0f;
    return false;
}




// match: 0x00F728B0
Asura_RGBA Asura_GUIMenu_Animator::GetRGBAData()
{
    ASURA_ASSERT(m_pxSequence && m_pxSequence->GetDataType() == ASURA_GUIMENU_ANIMATOR_DATA_TYPE_RGBA, "incorrect data type");
    unsigned int uFrame;
    unsigned int uNextFrame;
    float fLerp;
    if (Update(uFrame, uNextFrame, fLerp)) {
        const Asura_RGBA *pxFrameRGBA = static_cast<const Asura_RGBA *>(m_pxSequence->GetFrameData(uFrame));
        if (fLerp != 0.0f) {
            const Asura_RGBA *pxNextFrameRGBA = static_cast<const Asura_RGBA *>(m_pxSequence->GetFrameData(uNextFrame));
            Asura_RGBA xRGBA;
            xRGBA.m_fR = pxFrameRGBA->m_fR + (pxNextFrameRGBA->m_fR - pxFrameRGBA->m_fR) * fLerp;
            xRGBA.m_fG = pxFrameRGBA->m_fG + (pxNextFrameRGBA->m_fG - pxFrameRGBA->m_fG) * fLerp;
            xRGBA.m_fB = pxFrameRGBA->m_fB + (pxNextFrameRGBA->m_fB - pxFrameRGBA->m_fB) * fLerp;
            xRGBA.m_fA = pxFrameRGBA->m_fA + (pxNextFrameRGBA->m_fA - pxFrameRGBA->m_fA) * fLerp;
            return xRGBA;
        } else {
            return *pxFrameRGBA;
        }
    }
    return Asura_RGBA(1.0f, 1.0f, 1.0f, 1.0f);
}































// match: 0x00F72B70
bool Asura_GUIMenu_Animator::IsPlayingToEnd() const
{
    return m_pxSequence && m_pxSequence->GetPlayToEnd() && m_fTimer != m_pxSequence->GetDuration() && m_fTimer != 0.0f;
}
// match: 0x00F72C90
void Asura_GUIMenu_Animator::Start()
{
    m_fTimer = 0.0f;
    m_fDelayTimer = m_fDelay;
    if (m_pxSequence) {
        if (m_pxSequence->GetConsoleVar().GetHash()) {
            m_pxSequence->GetConsoleVar().UpdateConsoleVarPtr();
            m_pxSequence->GetConsoleVar().GetFloatValue(m_fCurrentConsoleVar);
        }
    }
}



// match: 0x00F72DE0
// stop: byte-identical; relocation CRC differs on local static ucIgnore scope numbering
bool Asura_GUIMenu_Animator::Update(unsigned int &uFrameOut, unsigned int &uNextFrameOut, float &fLerpOut)
{
    const Asura_GUIMenu_Animator_Sequence *pxSeq = m_pxSequence;


    ASURA_ASSERT(pxSeq, "no sequence for menu animator");
    if (!pxSeq) {
        return false;
    }
    float fDuration = pxSeq->GetDuration();
    float fTimer = m_fTimer;
    bool bUpdateTimer = false;
    if (m_uFrameStamp != Asura_Timers::GetFrameNumber()) {
        bUpdateTimer = true;
        if (Asura_GUIMenu_Animator_Sequence::UseOldAnimStateFlags() == true) {
            if (m_uFrameStamp + 1 != Asura_Timers::GetFrameNumber()) {
                Initialise(false);
                fTimer = m_fTimer;
            }
        }
        float fFrameTime = Asura_GUIMenu_System::GetFrameTime();
        if (m_fDelayTimer > 0.0f) {
            if (m_fDelayTimer > fFrameTime) {
                m_fDelayTimer -= fFrameTime;
                fFrameTime = 0.0f;
            } else {
                fFrameTime -= m_fDelayTimer;
                m_fDelayTimer = 0.0f;
            }
        }
        if (GetSpeed() != 0.0f) {
            if (!m_bReverse) {
                fTimer += fFrameTime * GetSpeed();
            } else {
                fTimer -= fFrameTime * GetSpeed();
            }
        }
        m_uFrameStamp = Asura_Timers::GetFrameNumber();
    }
    if (pxSeq->GetUseGlobalTime() == true) {
        fTimer = Asura_GUIMenu_Animator_Sequence::GetGlobalTimer();
    }
    float fModifiedDuration = pxSeq->GetLoopBackAndForth() ? (fDuration * 2.0f) : fDuration;
    if (fTimer > fModifiedDuration) {
        if (pxSeq->GetLoop() || pxSeq->GetLoopBackAndForth()) {
            if (fModifiedDuration != 0.0f) {
                fTimer -= static_cast<float>(Asura_Maths::FloatToInt_Chop(fTimer / fModifiedDuration)) * fModifiedDuration;
                fTimer = Asura_Maths::ClampToRange<float>(fTimer, 0.0f, fModifiedDuration);
            } else {
                fTimer = 0.0f;
            }
        } else {
            fTimer = fModifiedDuration;
        }
    } else if (fTimer < 0.0f) {
        if (fModifiedDuration != 0.0f && (pxSeq->GetLoop() || pxSeq->GetLoopBackAndForth())) {
            fTimer -= (static_cast<float>(Asura_Maths::FloatToInt_Chop(fTimer / fModifiedDuration)) - 1.0f) * fModifiedDuration;
            fTimer = Asura_Maths::ClampToRange<float>(fTimer, 0.0f, fModifiedDuration);
        } else {
            fTimer = 0.0f;
        }
    }
    m_fTimer = fTimer;
    if (pxSeq->GetLoopBackAndForth() && fTimer > fDuration) {
        fTimer = fModifiedDuration - fTimer;
        fTimer = Asura_Maths::ClampToRange<float>(fTimer, 0.0f, fDuration);
    }















































































    ASURA_ASSERT(fDuration, "dividing by zero");
    float fProportionalTime = fTimer / fDuration;
    if (pxSeq->GetConsoleVar().GetHash()) {
        Asura_GUIMenu_Animator_Sequence *pxNonConstSeq = const_cast<Asura_GUIMenu_Animator_Sequence *>(pxSeq);
        pxNonConstSeq->UpdateConsoleVar();
        Asura_CommandConsole_VarRepository::Var *pxVar = pxNonConstSeq->GetConsoleVar().GetConsoleVar();
        if (pxVar) {
            float fConsoleValue;
            pxSeq->GetConsoleVar().GetFloatValue(fConsoleValue);
            fProportionalTime = (fConsoleValue - pxVar->m_xData.fLowerLimit) / (pxVar->m_xData.fUpperLimit - pxVar->m_xData.fLowerLimit);
            if (pxSeq->GetSmoothConsoleVar() == true && pxSeq->GetSmoothFrameTime() > 0.0f) {
                if (bUpdateTimer == true) {
                    float deltaMove = Asura_GUIMenu_System::GetFrameTime() * (1.0f / pxSeq->GetSmoothFrameTime());
                    if (fProportionalTime > m_fCurrentConsoleVar) {
                        m_fCurrentConsoleVar += deltaMove;
                        if (m_fCurrentConsoleVar > fProportionalTime) {
                            m_fCurrentConsoleVar = fProportionalTime;
                        }
                    } else if (m_fCurrentConsoleVar > fProportionalTime) {
                        m_fCurrentConsoleVar -= deltaMove;
                        if (m_fCurrentConsoleVar < fProportionalTime) {
                            m_fCurrentConsoleVar = fProportionalTime;
                        }
                    }
                }
                fProportionalTime = m_fCurrentConsoleVar;
            }
        }
    }
    if (pxSeq->GetEaseType() == ASURA_GUIMENU_ANIMATOR_EASE_IN_OUT) {
        fProportionalTime = fProportionalTime * fProportionalTime * (3.0f - 2.0f * fProportionalTime);
    }
    if (pxSeq->GetEaseType() == ASURA_GUIMENU_ANIMATOR_EASE_OUT_IN) {
        float fEaseCurve = fProportionalTime * fProportionalTime * (3.0f - 2.0f * fProportionalTime);
        fProportionalTime = fEaseCurve + (fProportionalTime - fEaseCurve) * 2.0f;
    } else if (pxSeq->GetEaseType() == ASURA_GUIMENU_ANIMATOR_EASE_IN) {
        fProportionalTime = fProportionalTime * fProportionalTime;
    } else if (pxSeq->GetEaseType() == ASURA_GUIMENU_ANIMATOR_EASE_OUT) {
        float fPropTimeSq = fProportionalTime * fProportionalTime;
        fProportionalTime = fPropTimeSq + (fProportionalTime - fPropTimeSq) * 2.0f;
    }
    unsigned int uFrame = pxSeq->GetNumberOfFrames() - 1;
    for (; uFrame != 0; --uFrame) {
        if (fProportionalTime >= pxSeq->GetFrameTime(uFrame)) {
            break;
        }
    }
    if (pxSeq->GetInterpolate() || pxSeq->GetCrossFade()) {
        if (uFrame != pxSeq->GetNumberOfFrames() - 1) {
            float fFrameTime = pxSeq->GetFrameTime(uFrame);
            float fNextFrameTime = pxSeq->GetFrameTime(uFrame + 1);
            float fFrameDuration = fNextFrameTime - fFrameTime;





























































            ASURA_ASSERT(fFrameDuration >= 0, "invalid frame duration");
            float fLerp = (fProportionalTime - fFrameTime) / fFrameDuration;
            fLerpOut = Asura_Maths::ClampToRange<float>(fLerp, 0.0f, 1.0f);
            uFrameOut = uFrame;
            uNextFrameOut = uFrame + 1;
        } else {
            fLerpOut = 0.0f;
            uFrameOut = uFrame;
            uNextFrameOut = uFrame;
        }
    } else {
        fLerpOut = 0.0f;
        uFrameOut = uFrame;
        uNextFrameOut = uFrame;
    }
    return true;
}














// match: 0x00F73C40
bool Asura_GUIMenu_Animator::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 4) {



        ASURA_ASSERTF(false, "GUIMenu Animator version unknown (%u > %u)", uVersion, 4);
        return false;
    }
    char acName[128];
    xStream.ReadString(acName, sizeof(acName));
    m_xSequenceName = acName;
    m_pxSequence = Asura_GUIMenu_Animator_Storage::FindSequence(Asura_GetHashID(acName));









    ASURA_ASSERTF(m_pxSequence, "sequence %s for GUIMenu animator not found", acName);
    if (uVersion >= 2) {
        m_xStartConditions.ReadFromChunkStream(xStream);
        bool bShouldStartActive;
        xStream >> bShouldStartActive;
        m_bShouldStartActive = bShouldStartActive;
    }
    xStream >> m_fSpeed;
    if (uVersion >= 1) {
        xStream.Skip(4);
    }
    if (uVersion >= 3) {
        xStream >> m_fDelay;
        m_fDelayTimer = m_fDelay;
    }
    if (uVersion >= 4) {
        bool bInitialiseToEnd;
        xStream >> bInitialiseToEnd;
        m_bInitialiseToEnd = bInitialiseToEnd;
    }
    return true;
}


































































































// match: 0x00F73FB0
unsigned int Asura_GUIMenu_Animator::GetSequenceHash() const
{
    return m_pxSequence ? m_pxSequence->GetHashID() : 0;
}
// match: 0x00F74070
void Asura_GUIMenu_Animator::ProcessTriggerEvent(Asura_GUIMenu_Trigger::Event_Type eEvent)
{
    if (eEvent == Asura_GUIMenu_Trigger::EVENT_INVALID) {
        return;
    }
    if (!m_pxSequence) {
        return;
    }
    Asura_GUIMenu_Trigger::Action_Type eAction = Asura_GUIMenu_Trigger::MAX_ACTION_TYPES;
    const Asura_GUIMenu_Trigger_Collection *pxTriggers = m_pxSequence->GetTriggerCollection();
    unsigned int uActionSet = 0;
    if (eEvent == Asura_GUIMenu_Trigger::EXIT_ALL_STATES) {
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::EXIT_STATE_DISABLED);
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::EXIT_STATE_DEFAULT);
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::EXIT_STATE_CLICKED);
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::EXIT_STATE_ROLL_ON);
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::EXIT_STATE_ROLL_OFF);
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::EXIT_STATE_HILIGHT);
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::EXIT_STATE_EDITING);
    } else if (eEvent == Asura_GUIMenu_Trigger::ENTER_ALL_STATES) {
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::ENTER_STATE_DISABLED);
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::ENTER_STATE_DEFAULT);
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::ENTER_STATE_CLICKED);
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::ENTER_STATE_ROLL_ON);
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::ENTER_STATE_ROLL_OFF);
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::ENTER_STATE_HILIGHT);
        uActionSet |= pxTriggers->GetActionSet(Asura_GUIMenu_Trigger::ENTER_STATE_EDITING);
    } else {
        uActionSet = pxTriggers->GetActionSet(eEvent);
    }
    if (uActionSet & (1 << Asura_GUIMenu_Trigger::INITIALISE_ANIMATION)) {
        m_bPlaying = false;
        m_bReverse = false;
        Initialise(true);
        uActionSet &= ~(1 << Asura_GUIMenu_Trigger::INITIALISE_ANIMATION);
    }
    if (uActionSet & (1 << Asura_GUIMenu_Trigger::SET_START_ANIMATION_POS)) {
        Start();
        uActionSet &= ~(1 << Asura_GUIMenu_Trigger::SET_START_ANIMATION_POS);
    }
    if (uActionSet & (1 << Asura_GUIMenu_Trigger::SET_END_ANIMATION_POS)) {
        Finish();
        m_uFrameStamp = Asura_Timers::GetFrameNumber();
        uActionSet &= ~(1 << Asura_GUIMenu_Trigger::SET_END_ANIMATION_POS);
    }
    while ((eAction = Asura_GUIMenu_Trigger::GetAction(uActionSet)) != Asura_GUIMenu_Trigger::MAX_ACTION_TYPES) {
        if (eAction == Asura_GUIMenu_Trigger::PLAY_ANIMATION_FORWARD) {
            m_bPlaying = true;
            m_bReverse = false;
        } else if (eAction == Asura_GUIMenu_Trigger::PLAY_ANIMATION_BACKWARD) {
            m_bPlaying = true;
            m_bReverse = true;
        } else if (eAction == Asura_GUIMenu_Trigger::PAUSE_ANIMATION) {
            m_bPlaying = false;
        } else if (eAction == Asura_GUIMenu_Trigger::PLAY_SOUND_EVENT) {
            const Asura_GUIMenu_Trigger *pxTrigger = pxTriggers->GetConstTrigger(eEvent);
            if (pxTrigger && pxTrigger->GetPlaySoundEventHash()) {
                Asura_GUIMenu_System::PlaySoundEvent(pxTrigger->GetPlaySoundEventHash(), this);
            }
        } else if (eAction == Asura_GUIMenu_Trigger::STOP_ALL_SOUND_EVENTS) {
            Asura_GUIMenu_System::KillAllSoundEventsForOwner(this);
        } else if (eAction == Asura_GUIMenu_Trigger::PLAY_DIALOGUE_EVENT) {
            const Asura_GUIMenu_Trigger *pxTrigger = pxTriggers->GetConstTrigger(eEvent);
            const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_Storage::FindEvent(pxTrigger->GetDialogueEventHash());



















































            ASURA_ASSERTF(pxEvent, "Failed to find dialogue event 0x%X in gui menu trigger", pxTrigger->GetDialogueEventHash());
            if (pxEvent) {
                Asura_Dialogue_System::PlayEvent(pxEvent, 999, NULL);
            }
        } else if (eAction == Asura_GUIMenu_Trigger::PLAY_DYNAMIC_MUSIC_TRIGGER) {
            const Asura_GUIMenu_Trigger *pxTrigger = pxTriggers->GetConstTrigger(eEvent);
            if (pxTrigger && pxTrigger->GetDynamicMusicTriggerHash()) {
                Asura_Dynamic_Music_System::ActivateTrigger(pxTrigger->GetDynamicMusicTriggerHash(), NULL);
            }
        }
    }
}



























































































































































































































































































































































// match: 0x00F74610
bool Asura_GUIMenu_Animator_Folder::SkipChunkData(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 0) {


        ASURA_ASSERTF(false, "GUIMenu Animator folder version unknown (%u > %u)", uVersion, 0);
        return false;
    }
    Asura_String xName;
    xStream >> xName;
    unsigned int uSubFolderCount;
    unsigned int uSequenceCount;
    xStream >> uSubFolderCount;
    xStream >> uSequenceCount;
    unsigned int i;
    for (i = 0; i < uSequenceCount; ++i) {
        unsigned int uHashID;
        xStream >> uHashID;
    }
    for (i = 0; i < uSubFolderCount; ++i) {
        bool bOK = SkipChunkData(xStream);
        if (!bOK) {
            return false;
        }
    }
    return true;
}















// match: 0x00F74880
void Asura_GUIMenu_Animator_Storage::Initialise()
{
}
// match: 0x00F748B0
void Asura_GUIMenu_Animator_Storage::Reset()
{

    Shutdown();


















































































}
// match: 0x00F74900
void Asura_GUIMenu_Animator_Storage::Shutdown()
{
    g_bShuttingDown = true;
    g_xSequenceTree.Traverse(DeleteSequence);
    g_xSequenceTree.Reset();
    g_bShuttingDown = false;
}

// match: 0x00F74970
const Asura_GUIMenu_Animator_Sequence *Asura_GUIMenu_Animator_Storage::FindSequence(unsigned int uHashID)
{
    Asura_GUIMenu_Animator_Sequence **pxResult = g_xSequenceTree.GetDataByHash(uHashID, true);
    if (pxResult) {

        return *pxResult;
    }
    return NULL;
}































































// match: 0x00F749E0
void Asura_GUIMenu_Animator_Storage::DeleteSequence(unsigned int, Asura_GUIMenu_Animator_Sequence **ppxSeq)
{
    delete *ppxSeq;
}

// match: 0x00F74AE0
void Asura_GUIMenu_Animator_Storage::AddSequenceToTree(Asura_GUIMenu_Animator_Sequence &xSequence)
{
    ASURA_ASSERT(!FindSequence(xSequence.GetHashID()), "Sequence already exists in tree");
    g_xSequenceTree.AddNode(xSequence.GetHashID(), &xSequence);
}
// match: 0x00F74BC0
// stop: byte-identical; relocation CRC differs on local static ucIgnore scope numbering
void Asura_GUIMenu_Animator_Storage::RemoveSequenceFromTree(const Asura_GUIMenu_Animator_Sequence &xSequence) {
    if (g_bShuttingDown) {
        return;
    }
    bool bOK = g_xSequenceTree.DeleteNodeByHash(xSequence.GetHashID());

    ASURA_ASSERT(bOK, "failed to delete node from hash tree");
}


















































































// match: 0x00F74C90
const char *Asura_GUIMenu_Trigger::GetActionString(Asura_GUIMenu_Trigger::Action_Type eType)
{
    return s_apcTriggerActionType[eType];
}
// match: 0x00F74CD0
const char *Asura_GUIMenu_Trigger::GetEventString(Asura_GUIMenu_Trigger::Event_Type eType)
{
    return s_apcTriggerEventType[eType];
}
// match: 0x00F74D10
Asura_GUIMenu_Trigger::Asura_GUIMenu_Trigger()
{

    m_pxConditions = NULL;
    Reset();
}
// match: 0x00F74D70
Asura_GUIMenu_Trigger::~Asura_GUIMenu_Trigger()
{

    delete m_pxConditions;
}
// match: 0x00F74E80
void Asura_GUIMenu_Trigger::Copy(const Asura_GUIMenu_Trigger *pxSource)
{
    if (pxSource != this) {

        m_uActionFlags = pxSource->GetActionFlags();
        m_eEventType = pxSource->GetEvent();
        m_uPlaySoundEvent = pxSource->GetPlaySoundEventHash();
        m_uDynamicMusicTrigger = pxSource->GetDynamicMusicTriggerHash();

        delete m_pxConditions;
        m_pxConditions = NULL;

        if (pxSource->m_pxConditions) {

            m_pxConditions = new Asura_GUIMenu_ConditionVarManager();
            m_pxConditions->Copy(pxSource->m_pxConditions);
        }
    }
}
// match: 0x00F75080
void Asura_GUIMenu_Trigger::Reset()
{
    m_uActionFlags = 0;
    m_eEventType = EVENT_INVALID;
    m_uPlaySoundEvent = 0;
    m_uDynamicMusicTrigger = 0;
    m_uDialogueEvent = 0;
    if (m_pxConditions) {

        delete m_pxConditions;
        m_pxConditions = NULL;
    }
}
// match: 0x00F75170
void Asura_GUIMenu_Trigger::SetEvent(Asura_GUIMenu_Trigger::Event_Type eEvent)
{
    if (m_eEventType != eEvent) {

        m_eEventType = eEvent;

        if (eEvent >= CONDITION_VAR_1 && eEvent <= CONDITION_VAR_LAST) {

            m_pxConditions = new Asura_GUIMenu_ConditionVarManager();

        } else if (m_pxConditions) {

            delete m_pxConditions;
            m_pxConditions = NULL;
        }
    }

}
// match: 0x00F752C0
void Asura_GUIMenu_Trigger::SetAction(Asura_GUIMenu_Trigger::Action_Type eAction)
{
    m_uActionFlags |= (1 << eAction);
}
// match: 0x00F75320
void Asura_GUIMenu_Trigger::RemoveAction(Asura_GUIMenu_Trigger::Action_Type eAction)
{
    m_uActionFlags &= ~(1 << eAction);
}
// match: 0x00F75380
bool Asura_GUIMenu_Trigger::IsActionSet(Asura_GUIMenu_Trigger::Action_Type eAction) const
{
    return (m_uActionFlags & (1 << eAction)) != 0;
}
// match: 0x00F753E0
Asura_GUIMenu_Trigger::Action_Type Asura_GUIMenu_Trigger::GetAction(unsigned int &uActionSet)
{
    for (unsigned int i = 0; i < MAX_ACTION_TYPES; ++i) {
        if (uActionSet & (1 << i)) {
            uActionSet &= ~(1 << i);
            return static_cast<Action_Type>(i);
        }
    }
    return MAX_ACTION_TYPES;
}







// match: 0x00F75470
Asura_GUIMenu_Trigger::Event_Type Asura_GUIMenu_Trigger::ConvertFlagToEnterState(unsigned int uFlag, unsigned int &puNewFlags)
{

    if ((uFlag & 1087) == 1087) {

        puNewFlags = uFlag & ~1087u;
        return ENTER_ALL_STATES;

    } else if (uFlag & 0x0001) {

        puNewFlags = uFlag & ~0x0001u;
        return ENTER_STATE_DISABLED;

    } else if (uFlag & 0x0002) {

        puNewFlags = uFlag & ~0x0002u;
        return ENTER_STATE_DEFAULT;

    } else if (uFlag & 0x0004) {

        puNewFlags = uFlag & ~0x0004u;
        return ENTER_STATE_CLICKED;

    } else if (uFlag & 0x0008) {

        puNewFlags = uFlag & ~0x0008u;
        return ENTER_STATE_ROLL_ON;

    } else if (uFlag & 0x0010) {

        puNewFlags = uFlag & ~0x0010u;
        return ENTER_STATE_ROLL_OFF;

    } else if (uFlag & 0x0020) {

        puNewFlags = uFlag & ~0x0020u;
        return ENTER_STATE_HILIGHT;

    } else if (uFlag & 0x0400) {

        puNewFlags = uFlag & ~0x0400u;
        return ENTER_STATE_EDITING;

    } else if (uFlag & 0x2000) {

        puNewFlags = uFlag & ~0x2000u;
        return ENTER_STATE_MENU_PAGE_ACTIVE;

    } else if (uFlag & 0x0800) {

        puNewFlags = uFlag & ~0x0800u;
        return ENTER_STATE_MENU_PAGE_FADE_IN;

    } else if (uFlag & 0x1000) {

        puNewFlags = uFlag & ~0x1000u;
        return ENTER_STATE_MENU_PAGE_FADE_OUT;
    }

    return EVENT_INVALID;
}
// match: 0x00F75670
Asura_GUIMenu_Trigger::Event_Type Asura_GUIMenu_Trigger::ConvertFlagToExitState(unsigned int uFlag, unsigned int &puNewFlags)
{
    if ((uFlag & 1087) == 1087) {

        puNewFlags = uFlag & ~1087u;
        return EXIT_ALL_STATES;

    } else if (uFlag & 0x0001) {

        puNewFlags = uFlag & ~0x0001u;
        return EXIT_STATE_DISABLED;

    } else if (uFlag & 0x0002) {

        puNewFlags = uFlag & ~0x0002u;
        return EXIT_STATE_DEFAULT;

    } else if (uFlag & 0x0004) {

        puNewFlags = uFlag & ~0x0004u;
        return EXIT_STATE_CLICKED;

    } else if (uFlag & 0x0008) {

        puNewFlags = uFlag & ~0x0008u;
        return EXIT_STATE_ROLL_ON;

    } else if (uFlag & 0x0010) {

        puNewFlags = uFlag & ~0x0010u;
        return EXIT_STATE_ROLL_OFF;

    } else if (uFlag & 0x0020) {

        puNewFlags = uFlag & ~0x0020u;
        return EXIT_STATE_HILIGHT;

    } else if (uFlag & 0x0400) {

        puNewFlags = uFlag & ~0x0400u;
        return EXIT_STATE_EDITING;

    } else if (uFlag & 0x2000) {

        puNewFlags = uFlag & ~0x2000u;
        return EXIT_STATE_MENU_PAGE_ACTIVE;

    } else if (uFlag & 0x0800) {

        puNewFlags = uFlag & ~0x0800u;
        return EXIT_STATE_MENU_PAGE_FADE_IN;

    } else if (uFlag & 0x1000) {

        puNewFlags = uFlag & ~0x1000u;
        return EXIT_STATE_MENU_PAGE_FADE_OUT;
    }

    return EVENT_INVALID;
}
// match: 0x00F75870
Asura_GUIMenu_Trigger_Collection::Asura_GUIMenu_Trigger_Collection()
{
    m_axTrigger = NULL;






}
// match: 0x00F758C0
Asura_GUIMenu_Trigger_Collection::~Asura_GUIMenu_Trigger_Collection()
{

    if (m_axTrigger) {

        delete[] m_axTrigger;
    }
}
// match: 0x00F75A20
void Asura_GUIMenu_Trigger_Collection::Copy(const Asura_GUIMenu_Trigger_Collection *pxSource)
{
    for (unsigned int i = 0; i < m_uNumberTriggers; ++i) {

        m_axTrigger[i].Copy(&pxSource->m_axTrigger[i]);
    }
}
// match: 0x00F75AC0
void Asura_GUIMenu_Trigger_Collection::AllocateTriggers(unsigned int uCount)
{
    m_axTrigger = new Asura_GUIMenu_Trigger[uCount];
    m_uNumberTriggers = uCount;









}
// match: 0x00F75BE0
Asura_GUIMenu_Trigger *Asura_GUIMenu_Trigger_Collection::GetTrigger(Asura_GUIMenu_Trigger::Event_Type eEvent)
{
    if (!m_axTrigger) {
        return NULL;
    }
    for (unsigned int i = 0; i < m_uNumberTriggers; ++i) {
        if (m_axTrigger[i].GetEvent() == eEvent) {
            return &m_axTrigger[i];
        }
    }
    return NULL;
}


// match: 0x00F75C90
const Asura_GUIMenu_Trigger *Asura_GUIMenu_Trigger_Collection::GetConstTrigger(Asura_GUIMenu_Trigger::Event_Type eEvent) const
{
    if (!m_axTrigger) {
        return NULL;
    }
    for (unsigned int i = 0; i < m_uNumberTriggers; ++i) {
        if (m_axTrigger[i].GetEvent() == eEvent) {
            return &m_axTrigger[i];
        }
    }
    return NULL;
}


// match: 0x00F75D40
void Asura_GUIMenu_Trigger_Collection::Reset()
{
    for (unsigned int i = 0; i < m_uNumberTriggers; ++i) {

        m_axTrigger[i].Reset();
    }
}
// match: 0x00F75DC0
bool Asura_GUIMenu_Trigger_Collection::IsDefault()
{
    if (!m_axTrigger) {


        return true;
    }
    for (unsigned int i = 0; i < m_uNumberTriggers; ++i) {

        if (m_axTrigger[i].GetActionFlags()) {

            return false;
        }
    }
    return true;
}
// match: 0x00F75E60
unsigned int Asura_GUIMenu_Trigger_Collection::GetActionSet(Asura_GUIMenu_Trigger::Event_Type eEvent) const
{
    if (!m_axTrigger) {
        return Asura_GUIMenu_Trigger::MAX_EVENT_TYPES;
    }
    for (unsigned int i = 0; i < m_uNumberTriggers; ++i) {
        if (m_axTrigger[i].GetEvent() == eEvent) {
            return m_axTrigger[i].GetActionSet();
        }
    }
    return 0;
}


// match: 0x00F75F60
bool Asura_GUIMenu_Trigger_Collection::IsActionUsed(Asura_GUIMenu_Trigger::Action_Type eAction) const
{
    if (!m_axTrigger) {
        return false;
    }
    for (unsigned int i = 0; i < m_uNumberTriggers; ++i) {
        if (m_axTrigger[i].IsActionSet(eAction) == true) {
            return true;
        }
    }
    return false;
}


// match: 0x00F76010
unsigned int Asura_GUIMenu_Trigger_Collection::EvaluateConditionalTriggers() const
{
    if (!m_axTrigger) {
        return 0;
    }
    unsigned int uTriggerBits = 0;
    for (unsigned int i = 0; i < m_uNumberTriggers; ++i) {
        Asura_GUIMenu_Trigger::Event_Type eEvent = m_axTrigger[i].GetEvent();
        if (eEvent >= Asura_GUIMenu_Trigger::CONDITION_VAR_1 && eEvent <= Asura_GUIMenu_Trigger::CONDITION_VAR_LAST) {
            if (m_axTrigger[i].GetActionSet()) {
                if (m_axTrigger[i].IsConditionMet()) {
                    unsigned int uBitIndex = eEvent - Asura_GUIMenu_Trigger::CONDITION_VAR_1;
                    uTriggerBits |= (1 << uBitIndex);
                }
            }
        }
    }
    return uTriggerBits;
}








// match: 0x00F761B0
bool Asura_GUIMenu_Trigger_Collection::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 6) {


        ASURA_ASSERTF(false, "GUIMenu Trigge version unknown (%u > %u)", uVersion, 6);
        return false;
    }
    unsigned int uFlags;
    Asura_GUIMenu_Trigger::Event_Type eEvent;
    unsigned int uEvent;
    unsigned int uNumberTriggers;
    unsigned int uSoundHash = 0;
    unsigned int uMusicHash = 0;
    unsigned int uDialogueHash = 0;
    Asura_GUIMenu_Trigger *pxTrigger;
    xStream >> uNumberTriggers;
    unsigned int uLoadedTriggerCount = 0;
    for (unsigned int i = 0; i < uNumberTriggers; ++i) {
        xStream >> uEvent;
        xStream >> uFlags;
        if (uVersion >= 1) {
            xStream >> uSoundHash;
        }
        if (uVersion >= 2) {
            xStream >> uMusicHash;
        }
        if (uVersion >= 6) {
            xStream >> uDialogueHash;
        }
        if (uVersion < 3 && uFlags != 0) {
            if (uEvent == 17) {
                uEvent = Asura_GUIMenu_Trigger::ON_TRANS_IN;
            } else if (uEvent == 18) {
                uEvent = Asura_GUIMenu_Trigger::ENTER_STATE_MENU_PAGE_ACTIVE;
            } else if (uEvent == 19) {
                uEvent = Asura_GUIMenu_Trigger::ON_TRANS_OUT;
            } else if (uEvent == 20) {
                uEvent = Asura_GUIMenu_Trigger::EXIT_STATE_MENU_PAGE_ACTIVE;
            } else if (uEvent == 26) {
                uEvent = Asura_GUIMenu_Trigger::ENTER_ALL_STATES;
            } else if (uEvent == 27) {
                uEvent = Asura_GUIMenu_Trigger::EXIT_ALL_STATES;
            }
        }
        if (uFlags != 0) {
            if (!m_axTrigger) {
                AllocateTriggers(uNumberTriggers);
            }
            eEvent = static_cast<Asura_GUIMenu_Trigger::Event_Type>(uEvent);
            pxTrigger = &m_axTrigger[uLoadedTriggerCount];
            uLoadedTriggerCount++;
            pxTrigger->SetEvent(eEvent);
            pxTrigger->SetActionFlags(uFlags);
            pxTrigger->SetPlaySoundEventHash(uSoundHash);
            pxTrigger->SetDynamicMusicTriggerHash(uMusicHash);
            pxTrigger->SetDialogueEventHash(uDialogueHash);
            if (uVersion >= 4) {
                bool bHasCondition;
                xStream >> bHasCondition;
                if (bHasCondition) {
                    if (uVersion == 4) {
                        Asura_GUIMenu_ConditionVarManager *pxConditions = pxTrigger->GetConditions();
                        if (pxConditions) {
                            pxConditions->m_uNumConditionVars = 1;
















































                            pxConditions->m_pxConditionVars = new Asura_GUIMenu_ConditionVar[1];
                            pxConditions->m_pxConditionVars[0].ReadFromChunkStream(xStream);
                        } else {
                            Asura_GUIMenu_ConditionVar xCondition;
                            if (xCondition.ReadFromChunkStream(xStream)) { } // RULE-EXCEPTION: R17, the original empty if (compiled-out body): the call is emitted alone and the later ucIgnore scopes need it
                        }
                    } else {
                        if (pxTrigger->GetConditions()) {
                            pxTrigger->GetConditions()->ReadFromChunkStream(xStream);
                        } else {









                            ASURA_ASSERT(0, "Skipping unexpected condition variable in a GUIMenu trigger");
                            Asura_GUIMenu_ConditionVarManager xCondition;
                            xCondition.ReadFromChunkStream(xStream);
                        }
                    }
                }
            }
        }
    }
    return true;
}


// match: 0x00F76B70
bool Asura_GUIMenu_Trigger_Collection::SkipChunkData(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 6) {


        ASURA_ASSERTF(false, "GUIMenu Trigge version unknown (%u > %u)", uVersion, 6);
        return false;
    }
    unsigned int uNumberTriggers;
    xStream >> uNumberTriggers;
    unsigned int uFlags;
    unsigned int uEvent;
    unsigned int uSoundHash;
    unsigned int uMusicHash;
    unsigned int uDialogueHash;
    for (unsigned int i = 0; i < uNumberTriggers; ++i) {
        xStream >> uEvent;
        xStream >> uFlags;
        if (uVersion >= 1) {
            xStream >> uSoundHash;
        }
        if (uVersion >= 2) {
            xStream >> uMusicHash;
        }
        if (uVersion >= 6) {
            xStream >> uDialogueHash;
        }
        if (uVersion >= 4) {
            bool bHasCondition;
            xStream >> bHasCondition;
            if (bHasCondition) {
                if (uVersion == 4) {
                    Asura_GUIMenu_ConditionVar xCondition;
                    xCondition.ReadFromChunkStream(xStream);
                } else {
                    Asura_GUIMenu_ConditionVarManager xCondition;
                    xCondition.ReadFromChunkStream(xStream);
                }
            }
        }
    }
    return true;
}














































































// match: 0x00F76EC0
void Asura_GUIMenu_Trigger_System::ConvertOldSystem(Asura_GUIMenu_Animator_Sequence *pxSeq)
{
    if (pxSeq) {
        ConvertOldSystem(pxSeq, 0x0002);
        ConvertOldSystem(pxSeq, 0x0001);
        ConvertOldSystem(pxSeq, 0x0004);
        ConvertOldSystem(pxSeq, 0x0008);
        ConvertOldSystem(pxSeq, 0x0010);
        ConvertOldSystem(pxSeq, 0x0020);
        ConvertOldSystem(pxSeq, 0x0400);
        ConvertOldSystem(pxSeq, 0x2000);
        Asura_GUIMenu_Trigger xTrigger;
        xTrigger.Reset();
        xTrigger.SetAction(Asura_GUIMenu_Trigger::SET_START_ANIMATION_POS);
        xTrigger.SetEvent(Asura_GUIMenu_Trigger::EXIT_HIDE);
        pxSeq->AddTrigger(xTrigger);
        Asura_GUIMenu_Trigger *pxTrigger = pxSeq->GetEditiableTriggerCollection()->GetTrigger(Asura_GUIMenu_Trigger::ENTER_STATE_MENU_PAGE_FADE_OUT);
        if (pxTrigger) {
            pxTrigger->SetEvent(Asura_GUIMenu_Trigger::ENTER_STATE_MENU_PAGE_FADE_OUT);
            pxTrigger->SetAction(Asura_GUIMenu_Trigger::SET_START_ANIMATION_POS);
        }
        pxTrigger = pxSeq->GetEditiableTriggerCollection()->GetTrigger(Asura_GUIMenu_Trigger::ON_MENU_PAGE_INIT);
        if (pxTrigger) {
            pxTrigger->SetEvent(Asura_GUIMenu_Trigger::ON_MENU_PAGE_INIT);
            pxTrigger->SetAction(Asura_GUIMenu_Trigger::SET_START_ANIMATION_POS);
        }
    }
}
































// match: 0x00F77100
void Asura_GUIMenu_Trigger_System::ConvertOldSystem(Asura_GUIMenu_Animator_Sequence *pxSeq, unsigned int uFlagToTest)
{
    if (pxSeq->GetStateFlags() & uFlagToTest) {
        unsigned int tempFlags;
        Asura_GUIMenu_Trigger xTrigger;
        Asura_GUIMenu_Trigger::Event_Type enterType = Asura_GUIMenu_Trigger::ConvertFlagToEnterState(uFlagToTest, tempFlags);
        Asura_GUIMenu_Trigger::Event_Type exitType = Asura_GUIMenu_Trigger::ConvertFlagToExitState(uFlagToTest, tempFlags);
        xTrigger.Reset();
        xTrigger.SetAction(Asura_GUIMenu_Trigger::PLAY_ANIMATION_FORWARD);
        xTrigger.SetEvent(enterType);
        pxSeq->AddTrigger(xTrigger);
        xTrigger.Reset();
        xTrigger.SetAction(Asura_GUIMenu_Trigger::PAUSE_ANIMATION);
        xTrigger.SetEvent(exitType);
        pxSeq->AddTrigger(xTrigger);
    }
}










// match: 0x00F772C0
void Asura_GUIMenu_Animator_Sequence::AddTrigger(Asura_GUIMenu_Trigger xTrigger)
{
    Asura_GUIMenu_Trigger *pxTrigger = m_xTriggers.GetTrigger(xTrigger.GetEvent());
    if (pxTrigger) {
        pxTrigger->Copy(&xTrigger);
    }
}
