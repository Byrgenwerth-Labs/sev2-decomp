#include "Entity/Triggers/Asura_ServerEntity_SplitterBlock.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_SplitterBlock_Output.h"
#include "Network/Asura_Message.h"
#include "Core/Asura_Timers.h"

static const int ASURA_SERVERENTITY_SPLITTERBLOCK_VERSION_NUMBER = 7;






























// match: 0x00E8B000
void Asura_SplitterBlockOutput::SetDefaultValues()
{
    m_usFlags = 0;
    m_bActive = 1;
    m_uWeight = 1;
}

// match: 0x00E8B070
Asura_ServerEntity_SplitterBlock::Asura_ServerEntity_SplitterBlock(unsigned short usClassification)
    : Asura_ServerEntity_Activatable(usClassification, true)
{
    m_uNumberOfOutputs = 0;
    m_pxOutputs = NULL;
    m_fOutputMinDelayTime = 0.0f;
    m_fOutputMaxDelayTime = 0.0f;
    m_pfOutputTimers = NULL;
    m_uSplitterFlags = 0;
    m_uNextOutputToTrigger = 0;
}

// match: 0x00E8B1B0
Asura_ServerEntity_SplitterBlock::~Asura_ServerEntity_SplitterBlock()
{
    delete[] m_pxOutputs;
    delete[] m_pfOutputTimers;
}

// match: 0x00E8B250
Asura_ServerEntity_SplitterBlock::Asura_ServerEntity_SplitterBlock(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Activatable(usClassification, uGuid)
{
    m_uNumberOfOutputs = 0;
    m_pxOutputs = NULL;
    m_fOutputMinDelayTime = 0.0f;
    m_fOutputMaxDelayTime = 0.0f;
    m_pfOutputTimers = NULL;
    m_uSplitterFlags = 0;
    m_uNextOutputToTrigger = 0;
}






















// match: 0x00E8B330
Asura_Entity *Asura_ServerEntity_SplitterBlock::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_SplitterBlock(AsuraEntityClass_SplitterBlock, uGuid);
}
// match: 0x00E8B3E0
void Asura_ServerEntity_SplitterBlock::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Activatable::ReadFromChunkStream(xStream);
    int iVersion;
    xStream >> iVersion;




    ASURA_ASSERT(iVersion>=1 && iVersion <= ASURA_SERVERENTITY_SPLITTERBLOCK_VERSION_NUMBER, "Unknown chunk version");
    xStream >> m_uSplitterFlags;
    if (iVersion <= 2) {
        m_uSplitterFlags &= ~3;
    }
    xStream >> m_uNumberOfOutputs;
    m_pxOutputs = NULL;
    m_pfOutputTimers = NULL;





    if (m_uNumberOfOutputs != 0) {
        m_pxOutputs = new Asura_SplitterBlockOutput[m_uNumberOfOutputs];
        if (NeedsTimerArray()) {

            m_pfOutputTimers = new float[m_uNumberOfOutputs];
        } else {
            SetNeverUpdates(true);
        }
        for (unsigned int i = 0; i < m_uNumberOfOutputs; i++) {
            m_pxOutputs[i].m_xMessageBlock.ReadFromChunkStream(xStream, iVersion < 7);
            xStream >> m_pxOutputs[i].m_usFlags;
            xStream >> m_pxOutputs[i].m_uWeight;
            if (iVersion < 2) {
                m_pxOutputs[i].m_usSpareBits = 0;
            }
            if (m_pfOutputTimers != NULL) {
                xStream >> m_pfOutputTimers[i];
            }
        }
    }
    if (iVersion > 2) {
        xStream >> m_fOutputMinDelayTime;
        xStream >> m_fOutputMaxDelayTime;
    } else {
        m_fOutputMinDelayTime = 0.0f;
        m_fOutputMaxDelayTime = 0.0f;
    }
    if (iVersion >= 4) {
        xStream >> m_uNextOutputToTrigger;
    } else {
        m_uNextOutputToTrigger = 0;
    }
    if (iVersion >= 5) {
        int iToolsDataSize;
        xStream >> iToolsDataSize;
        xStream.Skip(iToolsDataSize);
    }
}



































// match: 0x00E8B920
void Asura_ServerEntity_SplitterBlock::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_ServerEntity_Activatable::WriteToChunkStream(xStream);
    int iVersion = ASURA_SERVERENTITY_SPLITTERBLOCK_VERSION_NUMBER;
    xStream << iVersion;
    xStream << m_uSplitterFlags;
    xStream << m_uNumberOfOutputs;
    for (unsigned int i = 0; i < m_uNumberOfOutputs; i++) {
        m_pxOutputs[i].m_xMessageBlock.WriteToChunkStream(xStream);
        Asura_WriteToStream_Bitfield_Wrapper<unsigned short> xBitfieldWrapper(m_pxOutputs[i].m_usFlags);
        xBitfieldWrapper.Add(m_pxOutputs[i].m_bActive, 1);
        xBitfieldWrapper.Add(m_pxOutputs[i].m_usSpareBits, 15);
        xStream << xBitfieldWrapper;
        xStream << m_pxOutputs[i].m_uWeight;
        if (NeedsTimerArray()) {



















            ASURA_ASSERT(m_pfOutputTimers, "");
            xStream << m_pfOutputTimers[i];
        }
    }
    xStream << m_fOutputMinDelayTime;
    xStream << m_fOutputMaxDelayTime;
    xStream << m_uNextOutputToTrigger;
    int iToolsDataSize = 0;
    xStream << iToolsDataSize;
}

// match: 0x00E8BBD0
void Asura_ServerEntity_SplitterBlock::Update()
{
    if (m_pfOutputTimers != NULL) {
        if (IsActive()) {
            for (unsigned int i = 0; i < m_uNumberOfOutputs; i++) {
                if (m_pfOutputTimers[i] > 0.0f) {
                    m_pfOutputTimers[i] -= Asura_Timers::GetGameTimeSlice();
                    if (m_pfOutputTimers[i] < 0.0f) {
                        m_pfOutputTimers[i] = 0.0f;
                        TriggerOutput(i, false);
                    }
                }
            }
        }
    }
}


























// match: 0x00E8BD00
bool Asura_ServerEntity_SplitterBlock::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL)
        return false;

    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_SPLITTER_ACTIVATEOUTPUT:
    case ASURA_MSG_SPLITTER_DEACTIVATEOUTPUT:
    case ASURA_MSG_SPLITTER_TRIGGEROUTPUT:
    {
        const Asura_Message_SplitterBlock_Output *pxMessageData = static_cast<const Asura_Message_SplitterBlock_Output *>(pxMessage->GetData());
        if (pxMessageData->GetOutputIndex() < m_uNumberOfOutputs) {
            if (pxMessage->GetMsgID() == ASURA_MSG_SPLITTER_TRIGGEROUTPUT) {
                if (IsActive() && m_pxOutputs[pxMessageData->GetOutputIndex()].m_bActive) {
                    TriggerOutput(pxMessageData->GetOutputIndex(), (m_uSplitterFlags & 4) ? true : false);
                }
            } else {
                m_pxOutputs[pxMessageData->GetOutputIndex()].m_bActive = (pxMessage->GetMsgID() == ASURA_MSG_SPLITTER_ACTIVATEOUTPUT);
                if (m_pfOutputTimers != NULL && !m_pxOutputs[pxMessageData->GetOutputIndex()].m_bActive) {
                    m_pfOutputTimers[pxMessageData->GetOutputIndex()] = 0.0f;
                }
            }
        } else {










            ASURA_ASSERT(pxMessageData->GetOutputIndex()<m_uNumberOfOutputs, "Output index to activate/deactivate is too large");
        }
        return true;
    }
    }
    return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);
}

// match: 0x00E8BFC0
bool Asura_ServerEntity_SplitterBlock::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return (usClassification == AsuraEntityClass_SplitterBlock) ? true : Asura_Entity::IsBaseOrDerivativeOf(usClassification);
}

// match: 0x00E8C040
void Asura_ServerEntity_SplitterBlock::OnTrigger()
{
    if (m_uSplitterFlags & 8) {
        for (unsigned int uChecked = 0; uChecked < m_uNumberOfOutputs; uChecked++, m_uNextOutputToTrigger++) {
            if (m_uNextOutputToTrigger >= m_uNumberOfOutputs) {
                m_uNextOutputToTrigger = 0;
            }
            if (m_pxOutputs[m_uNextOutputToTrigger].m_bActive) {
                TriggerOutput(m_uNextOutputToTrigger, (m_uSplitterFlags & 4) ? true : false);
                m_uNextOutputToTrigger++;
                break;
            }
        }
        return;
    }
    if (m_uSplitterFlags & 1) {
        unsigned int uTotalWeight = 0;
        for (unsigned int i = 0; i < m_uNumberOfOutputs; i++) {
            if (m_pxOutputs[i].m_bActive) {
                uTotalWeight += m_pxOutputs[i].m_uWeight;
            }
        }
        if (uTotalWeight == 0) {
            return;
        }
        unsigned int uRandom = Asura_Random::GetIntU() % uTotalWeight;
        for (unsigned int i = 0; i < m_uNumberOfOutputs; i++) {
            if (m_pxOutputs[i].m_bActive) {
                if (uRandom < m_pxOutputs[i].m_uWeight) {
                    TriggerOutput(i, (m_uSplitterFlags & 4) ? true : false);
                    break;
                }
                uRandom -= m_pxOutputs[i].m_uWeight;
            }
        }
        return;
    }
    for (unsigned int i = 0; i < m_uNumberOfOutputs; i++) {
        if (m_pxOutputs[i].m_bActive) {
            TriggerOutput(i, (m_uSplitterFlags & 4) ? true : false);
        }
    }
}

// match: 0x00E8C300
void Asura_ServerEntity_SplitterBlock::OnDeactivation()
{
    if (m_pfOutputTimers != NULL) {
        for (unsigned int i = 0; i < m_uNumberOfOutputs; i++) {
            m_pfOutputTimers[i] = 0.0f;
        }
    }
    Asura_ServerEntity_Activatable::OnDeactivation();
}



























// match: 0x00E8C3A0
void Asura_ServerEntity_SplitterBlock::TriggerOutput(int iIndex, bool bDelayOutput)
{
    float fDelay = 0.0f;
    if (bDelayOutput)
    {
        fDelay = Asura_Random::GetFloat(m_fOutputMinDelayTime, m_fOutputMaxDelayTime);
    }

    if (fDelay != 0.0f && !(m_uSplitterFlags & 0x100)) {

        ASURA_ASSERT(m_pfOutputTimers, "");

        if (m_pfOutputTimers[iIndex] > 0.0f) {

            m_pfOutputTimers[iIndex] = Asura_Maths::Min(fDelay, m_pfOutputTimers[iIndex]);

        } else {

            m_pfOutputTimers[iIndex] = fDelay;
        }

    } else {


        m_pxOutputs[iIndex].m_xMessageBlock.SendMessages(GetGuid(), fDelay);
        if (m_uSplitterFlags & 2) {

            m_pxOutputs[iIndex].m_bActive = 0;
        }
    }
}

























// match: 0x00E8C5C0
void Asura_ServerEntity_SplitterBlock::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_SplitterBlock *pxEntity = new Asura_ServerEntity_SplitterBlock(AsuraEntityClass_SplitterBlock, uGuid);
    if (pxEntity != NULL) {
        pxEntity->ReadFromChunkStream(xStream);
    }
}
