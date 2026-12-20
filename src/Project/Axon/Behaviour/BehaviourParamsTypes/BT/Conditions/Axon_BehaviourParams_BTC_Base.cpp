#include "Axon_BehaviourParams_BTC_Base.h"
#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"




































// match: 0x01862BE0
Axon_BehaviourParams_BTC_Base::Axon_BehaviourParams_BTC_Base(const unsigned int uParamsType, const unsigned int uBehaviourType)
    : PARENT(uParamsType, uBehaviourType)
    , m_bInMonitorMode(false)
    , m_xUpdatePeriod(Axon_Behaviour_BTC_Base::s_fDEFAULT_UPDATE_PERIOD, Axon_MetaValue::METATYPE_CONSTANT)
{
}
// match: 0x01862D00
bool Axon_BehaviourParams_BTC_Base::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_BASE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}



// match: 0x01862D80
void Axon_BehaviourParams_BTC_Base::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_Base::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2) {

        xStream >> m_bInMonitorMode;
        m_xUpdatePeriod.ReadFromChunkStream(xStream);

    } else if (uVersion == 1) {

        xStream >> m_bInMonitorMode;
        m_xUpdatePeriod.ReadFromChunkStream(xStream);



        if (m_bInMonitorMode) {

            float fUpdatePeriod = 0.0f;


            if ((m_xUpdatePeriod.GetMetaType() == Axon_MetaValue::METATYPE_CONSTANT) && m_xUpdatePeriod.GetMetaValue().CopyTo(fUpdatePeriod) && (fUpdatePeriod == 0.0f)) {

                m_xUpdatePeriod = Axon_Behaviour_BTC_Base::s_fDEFAULT_UPDATE_PERIOD;
            }

        } else {

            m_xUpdatePeriod = Axon_Behaviour_BTC_Base::s_fDEFAULT_UPDATE_PERIOD;
        }

    } else if (uVersion == 0) {

        float fConditionCheckPeriod;
        xStream >> m_bInMonitorMode;
        xStream >> fConditionCheckPeriod;



        if (m_bInMonitorMode) {

            m_xUpdatePeriod.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);



            m_xUpdatePeriod.ForceValue((fConditionCheckPeriod == 0.0f) ? Axon_Behaviour_BTC_Base::s_fDEFAULT_UPDATE_PERIOD : fConditionCheckPeriod);

        } else {

            m_xUpdatePeriod = Axon_Behaviour_BTC_Base::s_fDEFAULT_UPDATE_PERIOD;
        }
    }
}

// match: 0x01863160
void Axon_BehaviourParams_BTC_Base::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_bInMonitorMode;
    m_xUpdatePeriod.WriteToChunkStream(xStream);
}
