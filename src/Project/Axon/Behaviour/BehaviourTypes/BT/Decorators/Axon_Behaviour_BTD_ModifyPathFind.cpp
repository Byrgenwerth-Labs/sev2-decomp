#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_ModifyPathFind.h"

#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

#include "Rendering/Asura_Font_System.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"

























// match: 0x018474D0
Axon_Behaviour_BTD_ModifyPathFind::Axon_Behaviour_BTD_ModifyPathFind(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_MODIFY_PATH_FIND, xBrain)
{
}
// match: 0x01847600
bool Axon_Behaviour_BTD_ModifyPathFind::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_MODIFY_PATH_FIND) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01847680
bool Axon_Behaviour_BTD_ModifyPathFind::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    if (!GetChild()) {

        SetFinished(true);
        return true;
    }
    else if (GetChild()->Activate()) {

        SetFinished(GetChild()->IsFinished());
        SetInError(GetChild()->IsInError());
        return true;
    }
    else {

        SetFinished(true);
        SetInError(true);
        return false;
    }
}
// match: 0x018477B0
void Axon_Behaviour_BTD_ModifyPathFind::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_ModifyPathFind::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2) { // RULE-EXCEPTION: R17, target checks uVersion == 2 before else if (uVersion == 1)


    } else if (uVersion == 1) {

        unsigned int uDummy;
        xStream >> uDummy;
        xStream >> uDummy;
        int iDummy;
        xStream >> iDummy;
        unsigned int uPathFindModParamsUniqueID;

        xStream >> uPathFindModParamsUniqueID;
    }
    else if (uVersion == 0) {

        unsigned int uFunctorMode;
        xStream >> uFunctorMode;
        unsigned int uPrevFunctorMode;

        xStream >> uPrevFunctorMode;
    }
}
// match: 0x018479F0
void Axon_Behaviour_BTD_ModifyPathFind::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}

// match: 0x01847A60
void Axon_Behaviour_BTD_ModifyPathFind::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002, "D: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x01847B50
void Axon_Behaviour_BTD_ModifyPathFind::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (GetChild()) {

        SetFinished(GetChild()->IsFinished());
        SetInError(GetChild()->IsInError());

    } else {

        SetFinished(true);
    }
}
