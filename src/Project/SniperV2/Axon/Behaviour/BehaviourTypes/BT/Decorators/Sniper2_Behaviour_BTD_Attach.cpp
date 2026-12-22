#include "Sniper2_Behaviour_BTD_Attach.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_Attach.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Network/Asura_Guid.h"
#include "Rendering/Asura_Font_System.h"







































// match: 0x014A7A60
Sniper2_Behaviour_BTD_Attach::Sniper2_Behaviour_BTD_Attach(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTD_ATTACH, xBrain)
    , m_uObject(ASURA_GUID_UNREGISTERED)
    , m_uMarker(0)
{
}
// match: 0x014A7D20
bool Sniper2_Behaviour_BTD_Attach::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTD_ATTACH) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x014A7DA0
bool Sniper2_Behaviour_BTD_Attach::Activate()
{
    if (!PARENT::Activate()) {
        return false;
    }

    if (GetAttachData()) {
        if (!Attach()) {
            SetFinished(true);
            SetInError(true);
            return false;
        }
    } else {
        SetFinished(true);
        SetInError(true);
        return false;
    }

    if (!GetChild()) {
        SetFinished(true);
        return true;
    } else {
        if (GetChild()->Activate()) {
            SetFinished(GetChild()->IsFinished());
            SetInError(GetChild()->IsInError());
            return true;
        } else {
            SetFinished(true);
            SetInError(true);
            return false;
        }
    }
}








// match: 0x014A7F50
void Sniper2_Behaviour_BTD_Attach::Deactivate()
{
    Detach();
    PARENT::Deactivate();
}
// match: 0x014A7FB0
bool Sniper2_Behaviour_BTD_Attach::Attach()
{
    Sniper2_ServerEntity_PhysicalObject *pxOwner = Sniper2_ServerEntity_PhysicalObject::FindEntity(GetBrain().GetOwnerGuid());
    ASURA_ASSERT(pxOwner, "Attach() - failed to get owner");
    if (pxOwner != NULL && pxOwner->GetParentGuid() == ASURA_GUID_UNREGISTERED)
    {
        pxOwner->LinkToParent(m_uObject, m_uMarker, true);
        return true;
    }
    return false;
}




// match: 0x014A80E0
bool Sniper2_Behaviour_BTD_Attach::Detach()
{
    Sniper2_ServerEntity_PhysicalObject *pxOwner = Sniper2_ServerEntity_PhysicalObject::FindEntity(GetBrain().GetOwnerGuid());
    if (pxOwner != NULL && pxOwner->GetParentGuid() != ASURA_GUID_UNREGISTERED)
    {
        pxOwner->UnlinkFromParent();
        return true;
    }
    return false;
}






// match: 0x014A81A0
void Sniper2_Behaviour_BTD_Attach::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION))
    {
        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTD_Attach::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0, m_uObject);
    xReadHelper.Read(0, m_uMarker);
}
// match: 0x014A8310
void Sniper2_Behaviour_BTD_Attach::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uObject;
    xStream << m_uMarker;
}
// match: 0x014A83A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_Behaviour_BTD_Attach::GetAttachData() {
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTD_ATTACH))
    {
        return false;
    }

    const Sniper2_BehaviourParams_BTD_Attach &xAttachParams = static_cast<const Sniper2_BehaviourParams_BTD_Attach &>(xParams);

    Asura_Any_Type xAnyType;
    if (xAttachParams.m_xObject.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty))
    {
        Asura_GuidAndUserData xGnT;
        if (xAnyType.CopyTo(xGnT))
        {
            m_uObject = xGnT.m_uGuid;
            if (xAttachParams.m_xMarker.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty))
            {
                Asura_Hash_ID_Wrapper xHash;
                if (xAnyType.CopyTo(xHash))
                {
                    m_uMarker = xHash.m_uHashID;
                    return true;
                }
                else
                { // RULE-EXCEPTION: R17, original has empty else block (PDB gap L207..217)
                }
            }
            else
            { // RULE-EXCEPTION: R17, original has empty else block (PDB gap L207..217)
            }
        }
    }

    return false;
}













// match: 0x014A85D0
void Sniper2_Behaviour_BTD_Attach::PostLoadInitialise()
{
    PARENT::PostLoadInitialise();

    if (HasActivateBeenCalled())
    {
        if (GetAttachData())
        {
            if (!Attach())
            {
                SetFinished(true);
                SetInError(true);
            }
        }
        else
        {
            SetFinished(true);
            SetInError(true);
        }
    }
}


// match: 0x014A86A0
void Sniper2_Behaviour_BTD_Attach::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2, "D: Attach");
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x014A8770
void Sniper2_Behaviour_BTD_Attach::Update(const float fTimeslice)
{
    PARENT::Update(fTimeslice);

    if (GetChild())
    {
        SetFinished(GetChild()->IsFinished());
        SetInError(GetChild()->IsInError());
    }
    else
    {
        SetFinished(true);
    }
}
