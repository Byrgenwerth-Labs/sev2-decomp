#include "Axon_Behaviour.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "Blackboard/Asura_Blackboard.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Axon_Brain.h"
#include "Entity/Asura_Entity.h"
#include "Network/Asura_GUID.h"
#include "Network/Asura_Message.h"



































// match: 0x017F3F50
Axon_Behaviour::Axon_Behaviour(const unsigned int uBehaviourType, Axon_Brain &xBrain)
    : m_uID(Axon_Brain::GetNextBehaviourID()), m_xBrain(xBrain), m_uBehaviourFlags(0u), m_uType(uBehaviourType), m_pxSibling(NULL), m_pxChild(NULL), m_pxStackChild(NULL), m_pxParent(NULL)
{
}
// match: 0x017F4060
Axon_Behaviour::~Axon_Behaviour()
{
    DestroyAllChildren();
}
// match: 0x017F40C0
void Axon_Behaviour::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion == uCURRENT_CHUNK_VERSION || uVersion == 2) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uBehaviourFlags);
        xStream >> xFlagsBitfield;
    }
    else if (uVersion == 1) {
        union V1Flags
        {
            unsigned int m_uFlags;
            struct
            {
                unsigned int m_bActivateCalled : 1;
                unsigned int m_bIsPaused : 1;
                unsigned int m_bDEPRECATED : 1;
                unsigned int m_bIsFinished : 1;
                unsigned int m_bIsInError : 1;
            };
        };
        V1Flags uV1Flags;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(uV1Flags.m_uFlags);
        xStream >> xFlagsBitfield;

        m_bActivateCalled = uV1Flags.m_bActivateCalled;
        m_bIsPaused = uV1Flags.m_bIsPaused;
        m_bIsFinished = uV1Flags.m_bIsFinished;
        m_bIsInError = uV1Flags.m_bIsInError;
    }
    else if (uVersion == 0) { // RULE-EXCEPTION: R17, the original's empty version-0 branch (its skip jump is in the target bytes)


    }
    else {
        ASURA_ASSERTF(false, "Axon_Behaviour::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);






    }
}

// match: 0x017F4340
void Axon_Behaviour::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uBehaviourFlags);
    xFlagsBitfield.Add(m_uBehaviourFlags & 1, 1u);
    xFlagsBitfield.Add(m_uBehaviourFlags >> 1 & 1, 1u);
    xFlagsBitfield.Add(m_uBehaviourFlags >> 2 & 1, 1u);
    xFlagsBitfield.Add(m_uBehaviourFlags >> 3 & 1, 1u);
    xFlagsBitfield.Add(m_uBehaviourFlags >> 4 & 1, 1u);

    xStream << xFlagsBitfield;
}

// match: 0x017F4490
Axon_Behaviour *Axon_Behaviour::ReadTreeFromChunkStream(Axon_Brain *pxBrain, Asura_Chunk_Stream &xStream, bool &bOk)
{
    unsigned int uTreeChunkVersion;
    unsigned int uBehaviourType;
    Axon_Behaviour *pxBehaviour; unsigned int uNumChildren;
    if (!bOk) { return NULL; }


    xStream >> uTreeChunkVersion;
    if (uTreeChunkVersion == uCURRENT_TREE_CHUNK_VERSION) {



        xStream >> uBehaviourType;

        pxBehaviour = pxBrain->CreateBehaviour(uBehaviourType);
        if (pxBehaviour == NULL) {

            bOk = false;
            return NULL;
        }



        xStream >> uNumChildren;
        while (uNumChildren-- && bOk) {

            Axon_Behaviour *pxChild = Axon_Behaviour::ReadTreeFromChunkStream(pxBrain, xStream, bOk);
            if (pxChild != NULL) {

                pxBehaviour->LinkChild(pxChild);

            } else {

                bOk = false;
                return pxBehaviour;
            }
        }

        if (bOk) {


            pxBehaviour->ReadFromChunkStream(xStream);
        }

        return pxBehaviour;

    }
    else {
        ASURA_ASSERTF(false, "Axon_Behaviour::ReadTreeFromChunkStream - unhandled tree chunk version (%u)", uTreeChunkVersion);
        return NULL;
    }
}
// match: 0x017F4700
void Axon_Behaviour::WriteTreeToChunkStream(const Axon_Behaviour *pxBehaviour, Asura_Chunk_Stream &xStream)
{
    Axon_Behaviour *pxChild;
    xStream << uCURRENT_TREE_CHUNK_VERSION;
    xStream << pxBehaviour->GetType();
    xStream << pxBehaviour->GetNumChildren(true);
    pxChild = pxBehaviour->GetChild();
    while (pxChild != NULL) {
        Axon_Behaviour::WriteTreeToChunkStream(pxChild, xStream);
        pxChild = pxChild->GetSibling();
    }
    pxBehaviour->WriteToChunkStream(xStream);
}








// match: 0x017F47E0
bool Axon_Behaviour::Activate()
{
    m_bIsPaused = false;
    m_bIsFinished = false;
    m_bIsInError = false;
    m_bActivateCalled = true;




    return true;
}
// match: 0x017F4870
void Axon_Behaviour::Deactivate()
{
    m_bActivateCalled = false;

    if (IsFinished()) {

        IsInError();
    }











}
// match: 0x017F48F0
void Axon_Behaviour::PerFrameUpdate(const float fTimeslice)
{

}
// match: 0x017F4930
void Axon_Behaviour::Update(const float fTimeslice)
{

}
// match: 0x017F4970
bool Axon_Behaviour::DoCanBeTerminated() const
{
    Axon_Behaviour *pxChild;
    if (!HasActivateBeenCalled()) {
        return true;
    }
    if (!IsFinished()) {
        if (!CanTerminate()) {
            return false;
        }
    }
    pxChild = GetChild();
    while (pxChild != NULL) {
        if (!pxChild->DoCanBeTerminated()) {
            return false;
        }
        pxChild = pxChild->GetSibling();
    }

    return true;
}




// match: 0x017F4A50
void Axon_Behaviour::DoRequestTerminate()
{
    Axon_Behaviour *pxChild;
    if (!HasActivateBeenCalled()) {
        return;
    }
    RequestTerminate();
    pxChild = GetChild();
    while (pxChild != NULL) {

        pxChild->DoRequestTerminate();
        pxChild = pxChild->GetSibling();
    }
}


// match: 0x017F4B00
bool Axon_Behaviour::DoHandleMessage(const Asura_Message *pxMessage)
{
    bool bReturnValue;
    Axon_Behaviour *pxChild;
    if (!HasActivateBeenCalled()) {
        return false;
    }
    bReturnValue = HandleMessage(pxMessage);
    pxChild = m_pxChild;
    while (pxChild != NULL) {
        bReturnValue = bReturnValue | pxChild->DoHandleMessage(pxMessage);
        pxChild = pxChild->m_pxSibling;
    }
    return bReturnValue;
}

// match: 0x017F4BD0
bool Axon_Behaviour::DoActivate()
{
    bool bReturnValue;
    Axon_Behaviour *pxChild;
    if (HasActivateBeenCalled()) {
        return true;
    }
    if (!Activate()) {
        return false;
    }
    bReturnValue = true;
    pxChild = m_pxChild;
    while (pxChild != NULL) {
        bReturnValue = bReturnValue & pxChild->DoActivate();
        pxChild = pxChild->m_pxSibling;
    }
    return bReturnValue;
}



// match: 0x017F4CA0
void Axon_Behaviour::DoDeactivate()
{
    Axon_Behaviour *pxChild;
    if (!HasActivateBeenCalled()) {
        return;
    }
    if (IsPaused()) {
        DoUnpause();
    }

    pxChild = m_pxChild;
    while (pxChild != NULL) {

        pxChild->DoDeactivate();
        pxChild = pxChild->m_pxSibling;
    }

    Deactivate();
}


// match: 0x017F4D60
void Axon_Behaviour::DoPause()
{
    Axon_Behaviour *pxChild;
    if (!HasActivateBeenCalled() || IsPaused()) {

        return;
    }

    pxChild = m_pxChild;
    while (pxChild != NULL) {
        pxChild->DoPause();
        pxChild = pxChild->m_pxSibling;
    }
    Pause();
}

// match: 0x017F4E30
void Axon_Behaviour::DoUnpause()
{
    Axon_Behaviour *pxChild;
    if (!IsPaused()) {
        return;
    }
    Unpause();
    pxChild = m_pxChild;
    while (pxChild != NULL) {
        pxChild->DoUnpause();
        pxChild = pxChild->m_pxSibling;
    }
}



// match: 0x017F4ED0
void Axon_Behaviour::DoPostLoadInitialise()
{
    Axon_Behaviour *pxChild;
    pxChild = m_pxChild;
    while (pxChild != NULL) {
        pxChild->DoPostLoadInitialise();
        pxChild = pxChild->m_pxSibling;
    }
    PostLoadInitialise();
}

// match: 0x017F4F60
void Axon_Behaviour::DoPerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour *pxChild;
    if (!HasActivateBeenCalled()) {
        return;
    }
    pxChild = m_pxChild;
    while (pxChild != NULL) {

        pxChild->DoPerFrameUpdate(fTimeslice);
        pxChild = pxChild->m_pxSibling;
    }
    PerFrameUpdate(fTimeslice);
}
// match: 0x017F5020
void Axon_Behaviour::DoUpdate(const float fTimeslice)
{
    Axon_Behaviour *pxChild;
    if (!HasActivateBeenCalled()) {
        return;
    }
    pxChild = m_pxChild;
    while (pxChild != NULL) {

        pxChild->DoUpdate(fTimeslice);
        pxChild = pxChild->m_pxSibling;
    }
    Update(fTimeslice);
}
// match: 0x017F50F0
Asura_Blackboard *Axon_Behaviour::DoGetBlackboardUp(const unsigned int uBlackboardTemplateHashID) const
{
    Asura_Blackboard *pxBlackboard;
    pxBlackboard = GetBlackboard(uBlackboardTemplateHashID);
    if (pxBlackboard != NULL) {
        return pxBlackboard;
    }
    else if (GetParent()) {
        return GetParent()->DoGetBlackboardUp(uBlackboardTemplateHashID);
    }
    else {
        return GetBrain().GetBlackboard(uBlackboardTemplateHashID);
    }
}





// match: 0x017F51E0
Asura_Blackboard *Axon_Behaviour::DoGetBlackboardDown(const unsigned int uBlackboardTemplateHashID) const
{
    Asura_Blackboard *pxBlackboard;
    Axon_Behaviour *pxChild;
    pxBlackboard = GetBlackboard(uBlackboardTemplateHashID);
    if (pxBlackboard != NULL) {
        return pxBlackboard;
    }
    pxChild = m_pxChild;
    while (pxChild != NULL) {
        pxBlackboard = pxChild->DoGetBlackboardDown(uBlackboardTemplateHashID);
        if (pxBlackboard != NULL) {
            return pxBlackboard;
        }
        pxChild = pxChild->m_pxSibling;
    }

    return NULL;
}


// match: 0x017F52A0
bool Axon_Behaviour::DoGetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_Any_Type &xAnyType) const
{
    if (GetBlackboardVar(xBlackboardVarRef, xAnyType)) {
        return true;
    }
    else if (GetParent()) {
        return GetParent()->DoGetBlackboardVar(xBlackboardVarRef, xAnyType);
    }
    else {
        return GetBrain().GetBlackboardVar(xBlackboardVarRef, xAnyType);
    }
}






// match: 0x017F5390
bool Axon_Behaviour::DoSetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, const Asura_Any_Type &xAnyType)
{
    if (SetBlackboardVar(xBlackboardVarRef, xAnyType)) {
        return true;
    }
    else if (GetParent()) {
        return GetParent()->DoSetBlackboardVar(xBlackboardVarRef, xAnyType);
    }
    else {
        return GetBrain().SetBlackboardVar(xBlackboardVarRef, xAnyType);
    }
}







// match: 0x017F5480
bool Axon_Behaviour::DoGetBlackboardVarName(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_String &xName) const
{
    if (GetBlackboardVarName(xBlackboardVarRef, xName)) {
        return true;
    }
    else if (GetParent()) {
        return GetParent()->DoGetBlackboardVarName(xBlackboardVarRef, xName);
    }
    else {
        return GetBrain().GetBlackboardVarName(xBlackboardVarRef, xName);
    }
}






// match: 0x017F5570
unsigned int Axon_Behaviour::DoGetNumActiveBehaviours(const Axon_Behaviour &xRootBehaviour)
{
    unsigned int uNumBehaviours;
    Axon_Behaviour *pxChild;
    if (!xRootBehaviour.HasActivateBeenCalled()) {
        return 0u;
    }

    uNumBehaviours = 1u;
    pxChild = xRootBehaviour.GetChild();

    while (pxChild != NULL) {
        uNumBehaviours = Axon_Behaviour::DoGetNumActiveBehaviours(*pxChild) + uNumBehaviours;
        pxChild = pxChild->m_pxSibling;
    }
    return uNumBehaviours;
}




// match: 0x017F5610
void Axon_Behaviour::DoGetMinTextXOffset(const Axon_Behaviour &xRootBehaviour, float &fTextXOffset, float &fMinTextXOffset, unsigned int &uCurrentBehaviourIndex, const unsigned int uMaxBehavioursToRender)
{
    if (!xRootBehaviour.HasActivateBeenCalled()) {
        return;
    }
    const bool bRender = uCurrentBehaviourIndex-- <= uMaxBehavioursToRender;
    if (bRender) {
        fMinTextXOffset = Asura_Maths::Min<float>(fTextXOffset, fMinTextXOffset);
    }
    fTextXOffset = fTextXOffset + 20.0f;
    Axon_Behaviour *pxChild;
    pxChild = xRootBehaviour.GetChild();
    while (pxChild != NULL) {
        Axon_Behaviour::DoGetMinTextXOffset(*pxChild, fTextXOffset, fMinTextXOffset, uCurrentBehaviourIndex, uMaxBehavioursToRender);
        pxChild = pxChild->m_pxSibling;
    }
    fTextXOffset = fTextXOffset - 20.0f;
}

// match: 0x017F5750
void Axon_Behaviour::DoRenderDebugInfo(Asura_Vector_2 &xTextPos, unsigned int &uCurrentBehaviourIndex, const unsigned int uMaxBehavioursToRender)
{
    Axon_Behaviour *pxChild;
    if (!HasActivateBeenCalled()) {
        return;
    }
    if (uCurrentBehaviourIndex-- <= uMaxBehavioursToRender) {


        RenderDebugInfo(xTextPos);
    }
    xTextPos.x = xTextPos.x + 20.0f;
    pxChild = m_pxChild;
    while (pxChild != NULL) {
        pxChild->DoRenderDebugInfo(xTextPos, uCurrentBehaviourIndex, uMaxBehavioursToRender);
        pxChild = pxChild->m_pxSibling;
    }
    xTextPos.x = xTextPos.x - 20.0f;
}






































































// match: 0x017F5890
Axon_Behaviour *Axon_Behaviour::CreateChildWithType(const unsigned int uChildType, const Asura_Message *pxMessage, const bool bIncludeActivation)
{
    Axon_Behaviour *pxNewBehaviour = m_xBrain.CreateBehaviour(uChildType);
    ASURA_ASSERTF(pxNewBehaviour, "Axon_Behaviour::CreateChildWithType - could not create new behaviour with type %u", uChildType);
    if (pxNewBehaviour != NULL) {

        LinkChild(pxNewBehaviour);
        if (!bIncludeActivation || pxNewBehaviour->DoActivate()) {

            if (pxMessage != NULL) {

                pxNewBehaviour->DoHandleMessage(pxMessage);
            }

            return pxNewBehaviour;

        }
        else {
            UnlinkChild(pxNewBehaviour);
            m_xBrain.DestroyBehaviour(pxNewBehaviour);
        }
    }

    return NULL;
}
// match: 0x017F5A20
void Axon_Behaviour::DestroyChildWithType(const unsigned int uChildType, const bool bIncludeDeactivation, const bool bFullTreeSearch)
{
    Axon_Behaviour *pxBehaviour;
    pxBehaviour = Axon_Behaviour::GetChildWithType(this, uChildType, bFullTreeSearch);
    if (pxBehaviour != NULL) {
        if (bIncludeDeactivation) {

            pxBehaviour->DoDeactivate();
        }
        UnlinkChildWithType(this, uChildType, bFullTreeSearch);
        m_xBrain.DestroyBehaviour(pxBehaviour);
    }
}
// match: 0x017F5B10
void Axon_Behaviour::DestroyChildWithID(const unsigned int uChildID, const bool bIncludeDeactivation)
{
    Axon_Behaviour *pxBehaviour;
    pxBehaviour = GetChildWithID(uChildID);
    if (pxBehaviour != NULL) {
        if (bIncludeDeactivation) {

            pxBehaviour->DoDeactivate();
        }
        UnlinkChildWithID(uChildID);
        m_xBrain.DestroyBehaviour(pxBehaviour);
    }
}
// match: 0x017F5BF0
void Axon_Behaviour::DestroyAllChildren()
{
    Axon_Behaviour *pxChildBehaviour;
    pxChildBehaviour = GetChild();
    while (pxChildBehaviour != NULL) {
        pxChildBehaviour->DoDeactivate();
        pxChildBehaviour = pxChildBehaviour->GetSibling();
    }
    DoDestroyChildren();
}



// match: 0x017F5C70
void Axon_Behaviour::LinkChild(Axon_Behaviour *pxChildBehaviour)
{
    pxChildBehaviour->LinkParent(this);

    if (m_pxChild != NULL) {

        m_pxChild->LinkSibling(pxChildBehaviour);

        return;
    }
    m_pxChild = pxChildBehaviour;

}
// match: 0x017F5D00
void Axon_Behaviour::LinkSibling(Axon_Behaviour *pxSiblingBehaviour)
{
    if (m_pxSibling != NULL) {

        m_pxSibling->LinkSibling(pxSiblingBehaviour);

        return;
    }
    m_pxSibling = pxSiblingBehaviour;

}
// match: 0x017F5D80
void Axon_Behaviour::LinkParent(Axon_Behaviour *pxParentBehaviour)
{
    ASURA_ASSERT(!m_pxParent, "LinkParent() - parent already linked.");
    m_pxParent = pxParentBehaviour;
}
// match: 0x017F5E40
unsigned int Axon_Behaviour::GetNumChildren(const bool bOnlyDirectChildren) const
{
    unsigned int uChildren;
    Axon_Behaviour *pxChild;
    uChildren = 0u;
    pxChild = GetChild();
    while (pxChild != NULL) {
        uChildren = uChildren + 1;
        if (!bOnlyDirectChildren) {
            uChildren = pxChild->GetNumChildren(false) + uChildren;
        }
        pxChild = pxChild->GetSibling();
    }
    return uChildren;
}




// match: 0x017F5EF0
Axon_Behaviour *Axon_Behaviour::GetSiblingWithID(const unsigned int uBehaviourID) const
{
    if (m_pxSibling != NULL) {
        if (m_pxSibling->GetID() == uBehaviourID) {
            return m_pxSibling;
        } else {
            return m_pxSibling->GetSiblingWithID(uBehaviourID);
        }
    }
    return NULL;
}




// match: 0x017F5FC0
Axon_Behaviour *Axon_Behaviour::GetChildWithID(const unsigned int uBehaviourID) const
{
    Axon_Behaviour *pxBehaviour;
    Axon_Behaviour *pxChildBehaviour;
    if (m_pxChild != NULL) {
        if (m_pxChild->GetID() == uBehaviourID) {
            return m_pxChild;
        }
        pxBehaviour = m_pxChild->GetSiblingWithID(uBehaviourID);
        if (pxBehaviour != NULL) {
            return pxBehaviour;
        }
        pxChildBehaviour = m_pxChild;
        while (pxChildBehaviour != NULL) {
            pxBehaviour = pxChildBehaviour->GetChildWithID(uBehaviourID);
            if (pxBehaviour != NULL) {
                return pxBehaviour;
            }

            pxChildBehaviour = pxChildBehaviour->m_pxSibling;
        }
    }

    return NULL;
}





// match: 0x017F60A0
Axon_Behaviour *Axon_Behaviour::GetSiblingWithType(const unsigned int uBehaviourType) const
{
    if (m_pxSibling != NULL) {
        if (m_pxSibling->GetType() == uBehaviourType) {
            return m_pxSibling;

        } else {

            return m_pxSibling->GetSiblingWithType(uBehaviourType);
        }
    }
    return NULL;
}


// match: 0x017F6130
Axon_Behaviour *Axon_Behaviour::GetParentWithType(const unsigned int uBehaviourType) const
{
    if (m_pxParent == NULL) {
        return NULL;
    }
    if (m_pxParent->GetType() == uBehaviourType) {
        return m_pxParent;
    }
    return m_pxParent->GetParentWithType(uBehaviourType);
}
// match: 0x017F61C0
Axon_Behaviour *Axon_Behaviour::GetChildWithType(const Axon_Behaviour *pxStartBehaviour, const unsigned int uBehaviourType, const bool bFullTreeSearch)
{
    Axon_Behaviour *pxBehaviour;
    Axon_Behaviour *pxChildBehaviour;
    if (pxStartBehaviour->m_pxChild != NULL) {
        if (pxStartBehaviour->m_pxChild->GetType() == uBehaviourType) {
            return pxStartBehaviour->m_pxChild;
        }
        pxBehaviour = pxStartBehaviour->m_pxChild->GetSiblingWithType(uBehaviourType);
        if (pxBehaviour != NULL) {
            return pxBehaviour;
        }
        if (bFullTreeSearch) {
            pxChildBehaviour = pxStartBehaviour->m_pxChild;
            while (pxChildBehaviour != NULL) {
                pxBehaviour = Axon_Behaviour::GetChildWithType(pxChildBehaviour, uBehaviourType, true);
                if (pxBehaviour != NULL) {
                    return pxBehaviour;
                }
                pxChildBehaviour = pxChildBehaviour->m_pxSibling;
            }
        }
    }
    return NULL;
}





// match: 0x017F62B0
Axon_Behaviour *Axon_Behaviour::GetSiblingWithParamsUniqueID(const unsigned int uParamsUniqueID) const
{
    if (m_pxSibling != NULL) {
        if (m_pxSibling->GetParamsUniqueID() == uParamsUniqueID) {
            return m_pxSibling;

        } else {

            return m_pxSibling->GetSiblingWithParamsUniqueID(uParamsUniqueID);
        }
    }
    return NULL;
}


// match: 0x017F6360
Axon_Behaviour *Axon_Behaviour::GetChildWithParamsUniqueID(const unsigned int uParamsUniqueID) const
{
    Axon_Behaviour *pxBehaviour;
    Axon_Behaviour *pxChildBehaviour;
    if (m_pxChild != NULL) {
        if (m_pxChild->GetParamsUniqueID() == uParamsUniqueID) {
            return m_pxChild;
        }
        pxBehaviour = m_pxChild->GetSiblingWithParamsUniqueID(uParamsUniqueID);
        if (pxBehaviour != NULL) {
            return pxBehaviour;
        }

        pxChildBehaviour = m_pxChild;
        while (pxChildBehaviour != NULL) {

            pxBehaviour = pxChildBehaviour->GetChildWithParamsUniqueID(uParamsUniqueID);
            if (pxBehaviour != NULL) {

                return pxBehaviour;
            }

            pxChildBehaviour = pxChildBehaviour->m_pxSibling;
        }
    }

    return NULL;
}


// match: 0x017F6450
bool Axon_Behaviour::UnlinkSibling(Axon_Behaviour *pxSiblingBehaviour)
{
    if (m_pxSibling != NULL) {
        if (m_pxSibling == pxSiblingBehaviour) {
            m_pxSibling = m_pxSibling->GetSibling();
            pxSiblingBehaviour->m_pxSibling = NULL;
            return true;

        } else {

            return m_pxSibling->UnlinkSibling(pxSiblingBehaviour);
        }
    }
    return false;
}


// match: 0x017F6500
bool Axon_Behaviour::UnlinkChild(Axon_Behaviour *pxChildBehaviour)
{
    Axon_Behaviour *pxBehaviour;
    if (m_pxChild != NULL) {
        if (m_pxChild == pxChildBehaviour) {
            m_pxChild = m_pxChild->GetSibling();
            pxChildBehaviour->m_pxSibling = NULL;
            return true;
        }
        if (m_pxChild->UnlinkSibling(pxChildBehaviour)) {

            return true;
        }

        pxBehaviour = m_pxChild;
        while (pxBehaviour != NULL) {

            if (pxBehaviour->UnlinkChild(pxChildBehaviour)) {

                return true;
            }

            pxBehaviour = pxBehaviour->m_pxSibling;
        }
    }

    return false;
}


// match: 0x017F65F0
Axon_Behaviour *Axon_Behaviour::UnlinkSiblingWithID(const unsigned int uBehaviourID)
{
    Axon_Behaviour *pxUnlinkedBehaviour;
    if (m_pxSibling != NULL) {
        if (m_pxSibling->GetID() == uBehaviourID) {
            pxUnlinkedBehaviour = m_pxSibling;
            m_pxSibling = m_pxSibling->GetSibling();
            pxUnlinkedBehaviour->m_pxSibling = NULL;
            return pxUnlinkedBehaviour;
        } else {

            return m_pxSibling->UnlinkSiblingWithID(uBehaviourID);
        }
    }
    return NULL;
}


// match: 0x017F66B0
Axon_Behaviour *Axon_Behaviour::UnlinkChildWithID(const unsigned int uBehaviourID)
{
    Axon_Behaviour *pxUnlinkedBehaviour;
    Axon_Behaviour *pxChildBehaviour;
    if (m_pxChild != NULL) {
        pxUnlinkedBehaviour = NULL;
        if (m_pxChild->GetID() == uBehaviourID) {
            pxUnlinkedBehaviour = m_pxChild;
            m_pxChild = m_pxChild->GetSibling();
            pxUnlinkedBehaviour->m_pxSibling = NULL;
            return pxUnlinkedBehaviour;
        }
        pxUnlinkedBehaviour = m_pxChild->UnlinkSiblingWithID(uBehaviourID);
        if (pxUnlinkedBehaviour != NULL) {
            return pxUnlinkedBehaviour;
        }

        pxChildBehaviour = m_pxChild;
        while (pxChildBehaviour != NULL) {

            pxUnlinkedBehaviour = pxChildBehaviour->UnlinkChildWithID(uBehaviourID);
            if (pxUnlinkedBehaviour != NULL) {

                return pxUnlinkedBehaviour;
            }

            pxChildBehaviour = pxChildBehaviour->m_pxSibling;
        }
    }

    return NULL;
}


// match: 0x017F67C0
Axon_Behaviour *Axon_Behaviour::UnlinkSiblingWithType(const unsigned int uBehaviourType)
{
    Axon_Behaviour *pxUnlinkedBehaviour;
    if (m_pxSibling != NULL) {
        if (m_pxSibling->GetType() == uBehaviourType) {
            pxUnlinkedBehaviour = m_pxSibling;
            m_pxSibling = m_pxSibling->GetSibling();
            pxUnlinkedBehaviour->m_pxSibling = NULL;
            return pxUnlinkedBehaviour;
        } else {

            return m_pxSibling->UnlinkSiblingWithType(uBehaviourType);
        }
    }
    return NULL;
}


// match: 0x017F6880
Axon_Behaviour *Axon_Behaviour::UnlinkChildWithType(Axon_Behaviour *pxStartBehaviour, const unsigned int uBehaviourType, const bool bFullTreeSearch)
{
    Axon_Behaviour *pxUnlinkedBehaviour;
    Axon_Behaviour *pxChildBehaviour;
    if (pxStartBehaviour->m_pxChild != NULL) {
        pxUnlinkedBehaviour = NULL;
        if (pxStartBehaviour->m_pxChild->GetType() == uBehaviourType) {
            pxUnlinkedBehaviour = pxStartBehaviour->m_pxChild;
            pxStartBehaviour->m_pxChild = pxStartBehaviour->m_pxChild->GetSibling();
            pxUnlinkedBehaviour->m_pxSibling = NULL;
            return pxUnlinkedBehaviour;
        }
        pxUnlinkedBehaviour = pxStartBehaviour->m_pxChild->UnlinkSiblingWithType(uBehaviourType);
        if (pxUnlinkedBehaviour != NULL) {
            return pxUnlinkedBehaviour;
        }
        if (bFullTreeSearch) {
            pxChildBehaviour = pxStartBehaviour->m_pxChild;
            while (pxChildBehaviour != NULL) {
                pxUnlinkedBehaviour = pxChildBehaviour->UnlinkChildWithType(pxChildBehaviour, uBehaviourType, true);
                if (pxUnlinkedBehaviour != NULL) {
                    return pxUnlinkedBehaviour;
                }

                pxChildBehaviour = pxChildBehaviour->m_pxSibling;
            }
        }
    }

    return NULL;
}






// match: 0x017F69A0
void Axon_Behaviour::SetFinished(const bool bFinished)
{
    m_bIsFinished = bFinished;

    if (m_bIsFinished && m_bRequestUpdateOnFinish) {

        m_xBrain.RequestBehaviourUpdate();
    }
}
// match: 0x017F6A40
void Axon_Behaviour::DoDestroyChildren()
{
    Axon_Behaviour *pxChildBehaviour;
    pxChildBehaviour = GetChild();
    while (pxChildBehaviour != NULL) {
        pxChildBehaviour->DoDestroyChildren();
        UnlinkChild(pxChildBehaviour);
        m_xBrain.DestroyBehaviour(pxChildBehaviour);
        pxChildBehaviour = GetChild();
    }
}


// match: 0x017F6B20
unsigned int Axon_Behaviour::GetParamsUniqueID() const
{
    return 0u;
}
// match: 0x017F6B60
const Axon_BehaviourParams &Axon_Behaviour::GetParams() const
{
    return Axon_BehaviourParams::s_xEmptyParams;
}
