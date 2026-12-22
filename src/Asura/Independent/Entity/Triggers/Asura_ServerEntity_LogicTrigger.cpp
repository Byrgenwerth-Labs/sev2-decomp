#include "Entity/Triggers/Asura_ServerEntity_LogicTrigger.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_LogicTrigger_Input.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Any_Type.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Property.h"
#include "Network/Asura_Message.h"

static const int ASURA_SERVERENTITY_LOGICTRIGGER_VERSION_NUMBER = 3;






























// match: 0x00E80E00
void Asura_LogicTriggerInput::SetDefaultValues()
{
    m_uFlags = 0u;
    m_bActive = 0;
}

// data: 0x01BA44C8
Asura_Hashed_List<Asura_ServerEntity_LogicTrigger> Asura_ServerEntity_LogicTrigger::s_xList(5);

// match: 0x00E80E60
Asura_ServerEntity_LogicTrigger::Asura_ServerEntity_LogicTrigger(unsigned short usClassification)
    : Asura_ServerEntity_Activatable(usClassification, true)
{
    s_xList.AddToList(this, true);
    m_uLogicFlags = 1u;
    m_uNumberOfInputs = 0u;
    m_pxInputs = NULL;
    m_uType = 0u;
}

// match: 0x00E80FA0
Asura_ServerEntity_LogicTrigger::Asura_ServerEntity_LogicTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Activatable(usClassification, uGuid)
{
    s_xList.AddToList(this, true);
    m_uLogicFlags = 1u;
    m_uNumberOfInputs = 0u;
    m_pxInputs = NULL;
    m_uType = 0u;
}

// match: 0x00E81070
Asura_ServerEntity_LogicTrigger::~Asura_ServerEntity_LogicTrigger()
{
    s_xList.RemoveFromList(this);
    delete[] m_pxInputs;
}






















// match: 0x00E81100
void Asura_ServerEntity_LogicTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Activatable::ReadFromChunkStream(xStream);
    int iVersion;
    xStream >> iVersion;

    ASURA_ASSERT(iVersion>=1 && iVersion <= ASURA_SERVERENTITY_LOGICTRIGGER_VERSION_NUMBER, "Unknown chunk version");
    xStream >> m_uType;
    xStream >> m_uNumberOfInputs;
    m_xMessageBlockOn.ReadFromChunkStream(xStream, iVersion < 3);
    m_xMessageBlockOff.ReadFromChunkStream(xStream, iVersion < 3);
    if (iVersion >= 2) {
        xStream >> m_uLogicFlags;
    }

    m_pxInputs = NULL;
    if (m_uNumberOfInputs != 0u) {






        m_pxInputs = new Asura_LogicTriggerInput[m_uNumberOfInputs];
        for (unsigned int i = 0u; i < m_uNumberOfInputs; i++) {
            xStream >> m_pxInputs[i].m_uHashID;
            xStream >> m_pxInputs[i].m_uFlags;
        }
    }
    int iToolsDataSize;
    xStream >> iToolsDataSize;
    if (iToolsDataSize != 0) {
        xStream.Skip(iToolsDataSize);
    }

    SetNeverUpdates(true);
}
























// match: 0x00E813C0
void Asura_ServerEntity_LogicTrigger::Create(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_LogicTrigger *pxTrigger = new Asura_ServerEntity_LogicTrigger(38, uGuid);
    if (pxTrigger != NULL) {
        pxTrigger->ReadFromChunkStream(xStream);
    }
}

// match: 0x00E81490
void Asura_ServerEntity_LogicTrigger::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Asura_Entity::EnumerateProperties(xEnumerator);
    xEnumerator.Enumerate(0x6D018FFD, EvaluateState(), 3u, 1u, "Is Triggered", "Whether this object has been triggered or not.");
}

// match: 0x00E815A0
void Asura_ServerEntity_LogicTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    Asura_ServerEntity_Activatable::WriteToChunkStream(xStream);
    int iVersion = ASURA_SERVERENTITY_LOGICTRIGGER_VERSION_NUMBER;
    xStream << iVersion;
    xStream << m_uType;
    xStream << m_uNumberOfInputs;

    m_xMessageBlockOn.WriteToChunkStream(xStream);
    m_xMessageBlockOff.WriteToChunkStream(xStream);

    xStream << m_uLogicFlags;

    for (unsigned int i = 0u; i < m_uNumberOfInputs; i++) {
        xStream << m_pxInputs[i].m_uHashID;
        Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xBitfieldWrapper(m_pxInputs[i].m_uFlags);
        xBitfieldWrapper.Add(m_pxInputs[i].m_bActive, 1);
        xStream << xBitfieldWrapper;
    }
    {
        int iToolsDataSize = 0;
        xStream << iToolsDataSize;
    }
}
// match: 0x00E81760
bool Asura_ServerEntity_LogicTrigger::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL) {
        return false;
    }
    switch (pxMessage->GetMsgID()) {
    case 20:
    case 21:
        {
            const Asura_Message_Set_Input_State *pxMessageData = static_cast<const Asura_Message_Set_Input_State *>(pxMessage->GetData());
            for (unsigned int i = 0u; i < m_uNumberOfInputs; i++) {
                if (m_pxInputs[i].m_uHashID == pxMessageData->GetInputHash()) {
                    bool bOldState = EvaluateState();
                    m_pxInputs[i].m_bActive = (pxMessage->GetMsgID() == 20) ? 1 : 0;
                    bool bNewState = EvaluateState();
                    if ((m_uLogicFlags & 1) != 0 && bNewState != bOldState) {
                        if (IsActive()) {
                            if (bNewState) {
                                m_xMessageBlockOn.SendMessages(GetGuid(), 0.0f);
                            } else {
                                m_xMessageBlockOff.SendMessages(GetGuid(), 0.0f);
                            }
                        }
                    }
                    break;
                }
            }
            return true;
        }
    case 5:
        {
            if (IsActive()) {
                bool bState = EvaluateState();
                if (bState) {
                    m_xMessageBlockOn.SendMessages(GetGuid(), 0.0f);
                } else {
                    m_xMessageBlockOff.SendMessages(GetGuid(), 0.0f);
                }
            }
            return true;
        }
    default:
        return Asura_ServerEntity_Activatable::HandleMessage(pxMessage);
    }
}

// match: 0x00E81A10
bool Asura_ServerEntity_LogicTrigger::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (uProperty == 0x6D018FFD) {
        xValue = EvaluateState();
        return true;
    } else {
        return Asura_Entity::GetProperty(uProperty, xValue, xAdditionalData);
    }
}



// match: 0x00E81AB0
bool Asura_ServerEntity_LogicTrigger::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return (usClassification == 38) ? true : Asura_Entity::IsBaseOrDerivativeOf(usClassification);
}























































































// match: 0x00E81B30
bool Asura_ServerEntity_LogicTrigger::EvaluateState() const
{
    if (m_uNumberOfInputs == 0u)
        return false;

    bool bResult = false;
    switch (m_uType) {
    case 0:
        bResult = static_cast<bool>(m_pxInputs[0].m_bActive);
        for (unsigned int i = 1u; i < m_uNumberOfInputs; i++) {
            bResult = bResult && (m_pxInputs[i].m_bActive != 0);
        }
        break;
    case 1:
        bResult = static_cast<bool>(m_pxInputs[0].m_bActive);
        for (unsigned int i = 1u; i < m_uNumberOfInputs; i++) {
            bResult = bResult || (m_pxInputs[i].m_bActive != 0);
        }
        break;
    case 2: {
        bResult = static_cast<bool>(m_pxInputs[0].m_bActive);
        for (unsigned int i = 1u; i < m_uNumberOfInputs; i++) {
            if (m_pxInputs[i].m_bActive != 0) bResult = !bResult;


        }
        break; }
    default:







        ASURA_ASSERT(0, "Unexpected logic trigger type");
        break;
    }
    return bResult;
}
