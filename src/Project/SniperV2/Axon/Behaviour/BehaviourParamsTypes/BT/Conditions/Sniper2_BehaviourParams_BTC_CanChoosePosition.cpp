#include "Sniper2_BehaviourParams_BTC_CanChoosePosition.h"
#include "AI/Asura_AI_Navigation.h"
#include "AI/Asura_Nav_Types.h"
#include "AI/Asura_Nav_Types_NFParams.h"
#include "AI/Sniper2_Nav_Types.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"












































// match: 0x014B5660
// stop: .rtc$IMZ/.rtc$TMZ EXTRA (target module has no .rtc contribution; first-COMDAT association unresolved)
Sniper2_BehaviourParams_BTC_CanChoosePosition::Sniper2_BehaviourParams_BTC_CanChoosePosition(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTC_CAN_CHOOSE_POSITION, uBehaviourType)
    , m_iSearchFunctorType(2003)
    , m_iSearchFunctorParamsType(0)
    , m_pxSFParams(NULL)
{
    m_xUpdatePeriod = 0.0f;
}

// match: 0x014B5840
// stop: .rtc$IMZ/.rtc$TMZ EXTRA (target module has no .rtc contribution; first-COMDAT association unresolved)
Sniper2_BehaviourParams_BTC_CanChoosePosition::~Sniper2_BehaviourParams_BTC_CanChoosePosition()
{
    Asura_AI_Navigation_System::GetInstance()->DestroyNavigationFunctorParams(m_pxSFParams);
}

// match: 0x014B5930
// stop: .rtc$IMZ/.rtc$TMZ EXTRA (target module has no .rtc contribution; first-COMDAT association unresolved)
bool Sniper2_BehaviourParams_BTC_CanChoosePosition::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTC_CAN_CHOOSE_POSITION) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x014B59B0
// stop: .rtc$IMZ/.rtc$TMZ EXTRA (target module has no .rtc contribution; first-COMDAT association unresolved)
void Sniper2_BehaviourParams_BTC_CanChoosePosition::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(eCURRENT_CHUNK_VERSION)) {
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (m_pxSFParams != NULL) {
        Asura_AI_Navigation_System::GetInstance()->DestroyNavigationFunctorParams(m_pxSFParams);
    }

    xHelper.Read(0, m_iSearchFunctorType);
    xHelper.Read(0, m_iSearchFunctorParamsType);
    m_pxSFParams = Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(m_iSearchFunctorParamsType);
    if (m_pxSFParams != NULL) {
        m_pxSFParams->ReadFromChunkStream(xStream);
    }

    xHelper.Read(0, m_xBasePosition);
    xHelper.Read(0, m_xResultantPosition);
}

// match: 0x014B5B60
// stop: .rtc$IMZ/.rtc$TMZ EXTRA (target module has no .rtc contribution; first-COMDAT association unresolved)
void Sniper2_BehaviourParams_BTC_CanChoosePosition::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << eCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_iSearchFunctorType;
    xStream << m_iSearchFunctorParamsType;
    if (m_pxSFParams != NULL) {
        m_pxSFParams->WriteToChunkStream(xStream);
    }
    xStream << m_xBasePosition;
    xStream << m_xResultantPosition;
}

// match: 0x014B5C50
// stop: .rtc$IMZ/.rtc$TMZ EXTRA (target module has no .rtc contribution; first-COMDAT association unresolved)
Asura_Navigation::NavigationFunctor *Sniper2_BehaviourParams_BTC_CanChoosePosition::CreateNavigationFunctor(const int iType) const
{
    Asura_Navigation::NavigationFunctor *pxNavFunctor = NULL;
    if (pxNavFunctor == NULL) {
        pxNavFunctor = Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctor(m_iSearchFunctorType);
    }
    return pxNavFunctor;
}

// match: 0x014B5CD0
// stop: .rtc$IMZ/.rtc$TMZ EXTRA (target module has no .rtc contribution; first-COMDAT association unresolved)
void Sniper2_BehaviourParams_BTC_CanChoosePosition::DestroyNavigationFunctor(Asura_Navigation::NavigationFunctor *pxFunctor) const
{
    if (pxFunctor != NULL) {
        Asura_AI_Navigation_System::GetInstance()->DestroyNavigationFunctor(pxFunctor);
    }
}
