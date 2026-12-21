#include "Entity/Triggers/Asura_ServerEntity_VolumeTrigger.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Timers.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Volume/Asura_Volume.h"
#include "Volume/Asura_VolumeGroup.h"
#include "Animation/Asura_Hierarchy.h"























// data: 0x01BA45C8
Asura_Hashed_List<Asura_ServerEntity_VolumeTrigger> Asura_ServerEntity_VolumeTrigger::s_xList(7, false);

// match: 0x00E90900
Asura_ServerEntity_VolumeTrigger::Asura_ServerEntity_VolumeTrigger(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Trigger(usClassification, uGuid)
{
    m_uFlags = 0u;
    m_bTriggerOnce = 1;
    m_uSpecificGuid = 999u;
    m_pxVolumeGroup = new Asura_VolumeGroup;
    m_uParentObjectGuid = 999u;
    m_xPreviousParentObjectPosition.Zero();
    m_xPreviousParentObjectOrient.Identity();
    m_uTriggeringGuid = 999u;
    m_fUntriggerDelay = -1.0f;
    m_fNextUntriggerTime = LargeFloat;
    s_xList.AddToList(this, true);
}

// match: 0x00E90D20
Asura_ServerEntity_VolumeTrigger::~Asura_ServerEntity_VolumeTrigger()
{
    delete m_pxVolumeGroup;
    s_xList.RemoveFromList(this);
}

// match: 0x00E90DF0
void Asura_ServerEntity_VolumeTrigger::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
{
    if (m_bTriggersOnClient)
    {
        Asura_Chunk_Memory_Stream &xStream = Asura_Entity_Server::AcquireCreateStream();
        WriteToClientCreateStream(xStream);
        unsigned int uSize = xStream.GetPosition();
        Asura_Message *pxMessage = Asura_Network::CreateMessage(153, uSize, GetClassification(), xStream.GetStartAddress());
        if (pxMessage != NULL)
        {
            pxMessage->SetToGuid(2u);
            pxMessage->SetFromGuid(GetGuid());
            if (bSendGuaranteed)
            {
                pxMessage->UseGuaranteedDelivery();
            }
            Asura_Network::SendToSpecificMachine(pxMessage, uRequestingClient, true);
        }
    }
}






// match: 0x00E90F30
// stop: 1-byte codegen diff (neg/sbb/add vs sete/movzx on unsigned bitfield bool compare)
bool Asura_ServerEntity_VolumeTrigger::ShouldTrigger()
{
    if (m_bHasAlreadyTriggered)
    {
        return false;
    }

    const unsigned int uOccupierGuid = GetOccupierGuid();
    const bool bVolumeOccupied = (uOccupierGuid != 999u);
    if (bVolumeOccupied == !m_bTriggerOnNotOccupied)
    {
        m_bHasAlreadyTriggered = 1;
        m_uTriggeringGuid = uOccupierGuid;
        if (m_fUntriggerDelay >= 0.0f)
        {
            m_fNextUntriggerTime = Asura_Timers::GetServerAbsoluteTime() + m_fUntriggerDelay;
        }
        else
        {
            m_fNextUntriggerTime = LargeFloat;
        }
        return true;
    }
    return false;
}
// match: 0x00E91050
// stop: 6-byte codegen diff (neg/sbb/neg vs setne/movzx on unsigned bitfield bool compare)
bool Asura_ServerEntity_VolumeTrigger::ShouldUnTrigger()
{
    if (!m_bHasAlreadyTriggered)
    {
        return false;
    }

    const unsigned int uOccupierGuid = GetOccupierGuid();
    const bool bVolumeOccupied = (uOccupierGuid != 999u);
    if (bVolumeOccupied == (m_bTriggerOnNotOccupied != 0))
    {
        return true;
    }
    if (Asura_Timers::GetServerAbsoluteTime() > m_fNextUntriggerTime)
    {
        return true;
    }
    return false;
}
// match: 0x00E91120
void Asura_ServerEntity_VolumeTrigger::OnUnTrigger()
{
    PARENT::OnUnTrigger();
    m_bHasAlreadyTriggered = 0;
    m_uTriggeringGuid = 999u;
    if (m_bTriggerOnce)
    {
        SetEntityActive(false);
    }
}





// match: 0x00E911B0
bool Asura_ServerEntity_VolumeTrigger::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return (usClassification == 78) ? true : Asura_Entity::IsBaseOrDerivativeOf(usClassification);
}
// match: 0x00E91230
bool Asura_ServerEntity_VolumeTrigger::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (uProperty == 0xD136BC23u)
    {
        Asura_GuidAndUserData xGnT(m_uTriggeringGuid, 2);
        xValue = xGnT;
        return true;
    }
    else if (uProperty == 0x1E6BD8B3u)
    {
        xValue = GetNumOccupiers();
        return true;
    }
    else
    {
        return PARENT::GetProperty(uProperty, xValue, xAdditionalData);
    }
}




























// match: 0x00E91350
void Asura_ServerEntity_VolumeTrigger::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
    xStream >> iVersion;

    ASURA_ASSERT(iVersion <= iASURA_VOLUME_TRIGGER_CHUNK_VERSION_SERVER, "Unexpected volume trigger chunk version");

    PARENT::ReadFromChunkStream(xStream);

    xStream >> xBitfield;
    xStream >> m_uSpecificGuid;

    if (iVersion >= 1)
    {
        xStream >> m_uParentObjectGuid;
    }
    if (iVersion >= 2)
    {
        xStream >> m_xPreviousParentObjectPosition;
        xStream >> m_xPreviousParentObjectOrient;
    }
    if (iVersion >= 3)
    {
        xStream >> m_uTriggeringGuid;
    }
    if (iVersion < 4)
    {
        bool bActive;
        xStream >> bActive;
    }
    if (iVersion >= 5)
    {
        xStream >> m_fUntriggerDelay;
        float fDelta;
        xStream >> fDelta;
        m_fNextUntriggerTime = Asura_Timers::GetServerAbsoluteTime() + fDelta;
    }

    m_pxVolumeGroup->ReadFromChunkStream(xStream);
}



// match: 0x00E915A0
void Asura_ServerEntity_VolumeTrigger::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{
    PARENT::WriteToClientCreateStream(xStream);
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
    xFlagsBitfield.Add(m_bHasAlreadyTriggered, 1u);
    xFlagsBitfield.Add(m_bTriggerOnce, 1u);
    xFlagsBitfield.Add(m_bTriggerOnNotOccupied, 1u);
    xFlagsBitfield.Add(m_bTriggersOnClient, 1u);
    xFlagsBitfield.Add(m_bRotateWithParent, 1u);
    xStream << xFlagsBitfield;
    xStream << m_uSpecificGuid;
    xStream << m_fUntriggerDelay;
    m_pxVolumeGroup->WriteToChunkStream(xStream, false, NULL);
}






// match: 0x00E91730
void Asura_ServerEntity_VolumeTrigger::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const int iVersion = iASURA_VOLUME_TRIGGER_CHUNK_VERSION_SERVER;
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
    xFlagsBitfield.Add(m_bHasAlreadyTriggered, 1u);
    xFlagsBitfield.Add(m_bTriggerOnce, 1u);
    xFlagsBitfield.Add(m_bTriggerOnNotOccupied, 1u);
    xFlagsBitfield.Add(m_bTriggersOnClient, 1u);
    xFlagsBitfield.Add(m_bRotateWithParent, 1u);

    xStream << iVersion;
    PARENT::WriteToChunkStream(xStream);
    xStream << xFlagsBitfield;
    xStream << m_uSpecificGuid;
    xStream << m_uParentObjectGuid;
    xStream << m_xPreviousParentObjectPosition;
    xStream << m_xPreviousParentObjectOrient;
    xStream << m_uTriggeringGuid;
    xStream << m_fUntriggerDelay;

    const float fDelta = m_fNextUntriggerTime - Asura_Timers::GetServerAbsoluteTime();
    xStream << fDelta;

    m_pxVolumeGroup->WriteToChunkStream(xStream, false, NULL);
}








// match: 0x00E91940
void Asura_ServerEntity_VolumeTrigger::Update()
{
    if (ShouldSkipUpdate())
    {
        return;
    }



    if (m_uParentObjectGuid != 999u)
    {
        Asura_ServerEntity_PhysicalObject *pxParentObject = Asura_ServerEntity_PhysicalObject::FindEntity(m_uParentObjectGuid);
        ASURA_ASSERT(pxParentObject, "Could not find parent object from guid when updating volume trigger position");

        if (pxParentObject != NULL)
        {
            Asura_Vector_3 xParentPosition(pxParentObject->GetPosition());
            if (m_bRotateWithParent)
            {
                Asura_Quat xParentOrient;
                xParentOrient.FromMatrix(pxParentObject->GetOrientation());
                if (xParentOrient != m_xPreviousParentObjectOrient || xParentPosition != m_xPreviousParentObjectPosition)
                {
                    Asura_Quat xInvPrevOrient = m_xPreviousParentObjectOrient;
                    xInvPrevOrient.Invert();
                    Asura_Quat xRelQuat = xParentOrient * xInvPrevOrient;
                    Asura_Vector_3 xRelPos = xParentPosition - xRelQuat.RotateVector(m_xPreviousParentObjectPosition);
                    m_pxVolumeGroup->MoveVolumes(xRelQuat, xRelPos);

                    m_xPreviousParentObjectPosition = xParentPosition;
                    m_xPreviousParentObjectOrient = xParentOrient;
                }
            }
            else if (xParentPosition != m_xPreviousParentObjectPosition)
            {
                Asura_Vector_3 xOffset = xParentPosition - m_xPreviousParentObjectPosition;
                m_pxVolumeGroup->DisplaceVolumes(xOffset);

                m_xPreviousParentObjectPosition = xParentPosition;
            }
        }
    }

    PARENT::Update();
}










// match: 0x00E91DA0
void Asura_ServerEntity_VolumeTrigger::OnActivation()
{
    if (m_bTriggersOnClient)
    {
        Asura_Message *pxMessage = Asura_Network::CreateMessage(3, 0u, 0, NULL);
        pxMessage->To = 2u;
        pxMessage->From = GetGuid();
        Asura_Network::Send(pxMessage, true, true);
    }
    PARENT::OnActivation();
}

// match: 0x00E91E50
void Asura_ServerEntity_VolumeTrigger::OnDeactivation()
{
    if (m_bTriggersOnClient)
    {
        Asura_Message *pxMessage = Asura_Network::CreateMessage(4, 0u, 0, NULL);
        pxMessage->To = 2u;
        pxMessage->From = GetGuid();
        Asura_Network::Send(pxMessage, true, true);
    }
    PARENT::OnDeactivation();
}


// match: 0x00E91F00
void Asura_ServerEntity_VolumeTrigger::OnDestruction()
{
    if (m_bTriggersOnClient)
    {
        Asura_Message *pxMessage = Asura_Network::CreateMessage(2, 0u, 0, NULL);
        pxMessage->To = 2u;
        pxMessage->From = GetGuid();
        Asura_Network::Send(pxMessage, true, true);
    }
    PARENT::OnDestruction();
}


// match: 0x00E91FB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ServerEntity_VolumeTrigger::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    PARENT::EnumerateProperties(xEnumerator);
    Asura_GuidAndUserData xGnT(m_uTriggeringGuid, 2);
    xEnumerator.Enumerate(0xD136BC23u, xGnT, 3u, 1u, "Triggering Object", "The object that triggered this volume (if any).");
    xEnumerator.Enumerate(0x1E6BD8B3u, 0, 3u, 1u, "Number Of Occupiers", "The number of entities inside the volume.");
}















// match: 0x00E921B0
void Asura_ServerEntity_VolumeTrigger::UpdatePreviousParentObjectPosition()
{
    if (m_uParentObjectGuid == 999u)
    {
        return;
    }

    Asura_ServerEntity_PhysicalObject *pxParentObject = Asura_ServerEntity_PhysicalObject::FindEntity(m_uParentObjectGuid);
    if (pxParentObject != NULL)
    {
        m_xPreviousParentObjectPosition = pxParentObject->GetPosition();
        m_xPreviousParentObjectOrient.FromMatrix(pxParentObject->GetOrientation());
    }
}
// match: 0x00E92280
void Asura_ServerEntity_VolumeTrigger::RenderDebugInfo()
{
    Asura_Entity::RenderDebugInfo();
    if (m_pxVolumeGroup != NULL)
    {
        for (unsigned int u = 0; u < m_pxVolumeGroup->GetNumberOfVolumes(); ++u)
        {
            Asura_Volume *pxVolume = m_pxVolumeGroup->GetVolume(u);
            if (pxVolume != NULL)
            {
                pxVolume->DebugRender(IsTriggered() ? 0xFF00FF00u : 0xFF0000FFu);
            }
        }
    }
}
// match: 0x00E92380
void Asura_ServerEntity_VolumeTrigger::DoRenderDebugInfo()
{
    Asura_Hashed_List_It<Asura_ServerEntity_VolumeTrigger> xVTIt(Asura_ServerEntity_VolumeTrigger::GetList(), true);
    while (!xVTIt.Done())
    {
        Asura_Entity *pxEntity = xVTIt.GetCurrent();
        xVTIt.Next();
        if (pxEntity != NULL && !pxEntity->IsDestroyed())
        {
            pxEntity->RenderDebugInfo();
        }
    }
}
