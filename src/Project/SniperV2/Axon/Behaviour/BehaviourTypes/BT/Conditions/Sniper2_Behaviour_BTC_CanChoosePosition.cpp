#include "Behaviour/BehaviourTypes/BT/Conditions/Sniper2_Behaviour_BTC_CanChoosePosition.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Sniper2_BehaviourParams_BTC_CanChoosePosition.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "AI/Sniper2_Nav_Types.h"
#include "AI/Asura_Nav_Types.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
// match: 0x014A4A40
// Sniper2_Behaviour_BTC_CanChoosePosition::Sniper2_Behaviour_BTC_CanChoosePosition
Sniper2_Behaviour_BTC_CanChoosePosition::Sniper2_Behaviour_BTC_CanChoosePosition(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTC_CAN_CHOOSE_POSITION, xBrain), m_pxSearchFunctor(NULL)
{
}
// match: 0x014A4C60
bool Sniper2_Behaviour_BTC_CanChoosePosition::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTC_CAN_CHOOSE_POSITION) || PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x014A4CF0
void Sniper2_Behaviour_BTC_CanChoosePosition::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION))
    {
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014A4DB0
void Sniper2_Behaviour_BTC_CanChoosePosition::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x014A4E20
bool Sniper2_Behaviour_BTC_CanChoosePosition::CheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTC_CAN_CHOOSE_POSITION)) {


        const Sniper2_BehaviourParams_BTC_CanChoosePosition &xCCPParams = static_cast<const Sniper2_BehaviourParams_BTC_CanChoosePosition &>(xParams);

        Asura_Vector_3 xBaseSearchPosition;
        Asura_Any_Type xAny;
        if (!xCCPParams.m_xBasePosition.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty) || !xAny.CopyTo<Asura_Vector_3>(xBaseSearchPosition)) {

            return false;
        }

        Asura_Navigation::NavigationFunctor *pxFunctor = GetBrain().CreateNavigationFunctor(xCCPParams.m_iSearchFunctorType);
        if (pxFunctor != NULL && pxFunctor->IsBaseOrDerivativeOf(2003)) {


            m_pxSearchFunctor = static_cast<Asura_Navigation::Sniper2_BreadthFirst_PositionSelector_Functor *>(pxFunctor);
            if (m_pxSearchFunctor != NULL && xCCPParams.m_pxSFParams != NULL) {

                m_pxSearchFunctor->SetNFParams(*this, *xCCPParams.m_pxSFParams);

                m_pxSearchFunctor->SetTestParams(GetBrain().GetTestParams());
                m_pxSearchFunctor->SetSearchStartPosition(xBaseSearchPosition);

                Asura_Navigation::NavigationFunctor::Status eStatus = m_pxSearchFunctor->Search();
                if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_OK && m_pxSearchFunctor->HasFoundPosition()) {

                    Asura_Any_Type xAnyToWrite(m_pxSearchFunctor->GetBestPosition());
                    if (xCCPParams.m_xResultantPosition.SetValue(*this, xAnyToWrite, Asura_Any_Type::s_xEmpty)) {

                        GetBrain().DestroyNavigationFunctor(m_pxSearchFunctor);
                        return true;
                    }
                }

                GetBrain().DestroyNavigationFunctor(m_pxSearchFunctor);
            }

            } else {

                if (pxFunctor != NULL) {

                    GetBrain().DestroyNavigationFunctor(pxFunctor);
                }
                return false;
            }
        }
    return false;
}

// match: 0x014A5300
void Sniper2_Behaviour_BTC_CanChoosePosition::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
}
