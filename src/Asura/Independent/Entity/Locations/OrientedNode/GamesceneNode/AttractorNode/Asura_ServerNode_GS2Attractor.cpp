#include "Entity/Locations/OrientedNode/GamesceneNode/AttractorNode/Asura_ServerNode_GS2Attractor.h"

#include "Animation/Asura_AnimationBlend.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourParamsTypes/Axon_BehaviourParams_GS2AttractorEnRoute.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"

// data: 0x01A2D83C
static float dbg_fTimeBetweenPulses = 0.25f;

























// data: 0x01BA2D84
Asura_Hashed_List<Asura_ServerNode_GS2Attractor> Asura_ServerNode_GS2Attractor::s_xList(5);










// match: 0x00DE55E0
Asura_ServerNode_GS2Attractor::Asura_ServerNode_GS2Attractor(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerNode_GS2Node(usClassification, uGuid), m_uGuidMask(0u), m_fPulseTimer(0.0f), m_fAttractRange(0.0f), m_iAttractRangePreference(NONE), m_iAttractType(AXON_GS2_AAT_ANYTHING), m_uSpecificGuid(ASURA_GUID_UNREGISTERED), m_uAttractedGuid(ASURA_GUID_UNREGISTERED), m_uEnRouteBTHashID(0u), m_bUsingBespokeEnRouteBT(false)
{
    SetNeverUpdates(false);

    s_xList.AddToList(this, true);
}
// match: 0x00DE5770
Asura_ServerNode_GS2Attractor::~Asura_ServerNode_GS2Attractor()
{
    if (m_bUsingBespokeEnRouteBT) {

        Axon_BehaviourTree_System::DestroyBT(m_uEnRouteBTHashID);
    }

    s_xList.RemoveFromList(this);
}
// match: 0x00DE5840
void Asura_ServerNode_GS2Attractor::OnEntityActivateMessage()
{
    Asura_Entity_Server::OnEntityActivateMessage();
    SendAttractionPulse();
}
// match: 0x00DE58C0
void Asura_ServerNode_GS2Attractor::OnEntityDeactivateMessage()
{
    CancelAttraction();
    Asura_Entity_Server::OnEntityDeactivateMessage();
}
// match: 0x00DE5940
void Asura_ServerNode_GS2Attractor::Update()
{
    PARENT::Update();

    if (IsEntityActive() && !IsAttractingSomething()) {

        m_fPulseTimer -= Asura_Timers::GetGameTimeSlice();
        if (m_fPulseTimer < 0.0f) {

            SendAttractionPulse();
            m_fPulseTimer = Asura_Random::GetFloat(dbg_fTimeBetweenPulses * 0.9f, dbg_fTimeBetweenPulses * 1.1f);
        }
    }
}
// match: 0x00DE5AC0
bool Asura_ServerNode_GS2Attractor::HandleMessage(const Asura_Message *pxMessage)
{
    bool bHandled = false;

    if (GetBespokeEnRouteBTParams() != NULL) {

        bHandled = GetBespokeEnRouteBTParams()->DoHandleMessage(pxMessage);
    }


    if (m_uAttractedGuid != ASURA_GUID_UNREGISTERED) {

        switch (pxMessage->GetMsgID()) {
        case ASURA_MSG_AXON_GS2_PATHFIND_TO_NODE:
        case ASURA_MSG_AXON_GS2_DONT_STOP_AT_NODE:
        case ASURA_MSG_AXON_GS2_TAKE_LINK:
        case ASURA_MSG_AXON_GS2_LEAVE_NODE:
        case ASURA_MSG_AXON_GS2_EXIT_GAMESCENE:
        case ASURA_MSG_AXON_GS2_ANIM_CHANGE:
        case ASURA_MSG_AXON_GS2_USE_NODE:



            Asura_Network::Forward(pxMessage, m_uAttractedGuid, GetGuid(), false, true);

            bHandled = true;
        }
    }



    return bHandled ? true : PARENT::HandleMessage(pxMessage);
}
// match: 0x00DE5C70
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ServerNode_GS2Attractor::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;


    PARENT::ReadFromChunkStream(xStream);


    if (uVersion == uCURRENT_CHUNK_VERSION) {

        xStream >> m_fAttractRange;
        xStream >> m_iAttractRangePreference;
        xStream >> m_iAttractType;
        xStream >> m_uSpecificGuid;
        xStream >> m_xSpecificBPRef;
        xStream >> m_uAttractedGuid;

        xStream >> m_bUsingBespokeEnRouteBT;
        if (m_bUsingBespokeEnRouteBT) {

            Asura_String xBTName;
            GetDefaultEnRouteBTName(xBTName);

            Axon_BehaviourTree *pxBespokeEnRouteBT = new Axon_BehaviourTree(xBTName);
            bool bOk = false;
            if (pxBespokeEnRouteBT != NULL) {




                m_uEnRouteBTHashID = pxBespokeEnRouteBT->GetHashID();



                if (pxBespokeEnRouteBT->ReadFromChunkStream(xStream)) {

                    pxBespokeEnRouteBT->SetHashID(m_uEnRouteBTHashID);
                    bOk = Axon_BehaviourTree_System::AddBT(pxBespokeEnRouteBT);
                }
            }

            if (!bOk) {

                delete pxBespokeEnRouteBT;
                m_bUsingBespokeEnRouteBT = false;
                m_uEnRouteBTHashID = 0u;
            }
        }
        else {

            xStream >> m_uEnRouteBTHashID;
        }
    }
    else if (uVersion == 4u) {

        xStream >> m_fAttractRange;
        xStream >> m_iAttractType;
        xStream >> m_uSpecificGuid;
        xStream >> m_uAttractedGuid;

        xStream >> m_bUsingBespokeEnRouteBT;
        if (m_bUsingBespokeEnRouteBT) {

            Asura_String xBTName;
            GetDefaultEnRouteBTName(xBTName);

            Axon_BehaviourTree *pxBespokeEnRouteBT = new Axon_BehaviourTree(xBTName);
            bool bOk = false;
            if (pxBespokeEnRouteBT != NULL) {




                m_uEnRouteBTHashID = pxBespokeEnRouteBT->GetHashID();



                if (pxBespokeEnRouteBT->ReadFromChunkStream(xStream)) {

                    pxBespokeEnRouteBT->SetHashID(m_uEnRouteBTHashID);
                    bOk = Axon_BehaviourTree_System::AddBT(pxBespokeEnRouteBT);
                }
            }

            if (!bOk) {

                delete pxBespokeEnRouteBT;
                m_bUsingBespokeEnRouteBT = false;
                m_uEnRouteBTHashID = 0u;
            }
        }
        else {

            xStream >> m_uEnRouteBTHashID;
        }































































































































































































    }
    else {

        ASURA_ASSERTF(false, "Asura_ServerNode_GS2Attractor::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}
// match: 0x00DE61D0
void Asura_ServerNode_GS2Attractor::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{



    xStream << uCURRENT_CHUNK_VERSION;


    PARENT::WriteToChunkStream(xStream);


    xStream << m_fAttractRange;
    xStream << m_iAttractRangePreference;
    xStream << m_iAttractType;
    xStream << m_uSpecificGuid;
    xStream << m_xSpecificBPRef;
    xStream << m_uAttractedGuid;

    xStream << m_bUsingBespokeEnRouteBT;
    if (m_bUsingBespokeEnRouteBT) {

        Axon_BehaviourTree *pxBespokeEnRouteBT = Axon_BehaviourTree_System::GetBT(m_uEnRouteBTHashID);
        if (pxBespokeEnRouteBT != NULL) {

            pxBespokeEnRouteBT->WriteToChunkStream(xStream);
        }
        else {

            ASURA_ASSERT(false, "Asura_ServerNode_GS2Attractor::WriteToChunkStream - we must have a BT to write or the chunk data will be wrong");
            Axon_BehaviourTree xBT;
            xBT.WriteToChunkStream(xStream);
        }
    }
    else {

        xStream << m_uEnRouteBTHashID;
    }


}
// match: 0x00DE63E0
bool Asura_ServerNode_GS2Attractor::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == AsuraEntityClass_GS2Attractor) {

        return true;
    }
    return PARENT::IsBaseOrDerivativeOf(usClassification);
}
// match: 0x00DE6460
Axon_BehaviourTree *Asura_ServerNode_GS2Attractor::GetEnRouteBT() const
{
    return Axon_BehaviourTree_System::GetBT(m_uEnRouteBTHashID);
}
// match: 0x00DE64C0
Axon_BehaviourParams *Asura_ServerNode_GS2Attractor::GetBespokeEnRouteBTParams() const
{
    if (m_bUsingBespokeEnRouteBT) {

        Axon_BehaviourTree *pxBespokeEnRouteBT = Axon_BehaviourTree_System::GetBT(m_uEnRouteBTHashID);
        return pxBespokeEnRouteBT != NULL ? pxBespokeEnRouteBT->GetRootNode() : NULL;
    }
    else {

        return NULL;
    }
}
// match: 0x00DE6560
void Asura_ServerNode_GS2Attractor::StopAttractingMe(const unsigned int uAttractedGuid)
{



    ASURA_ASSERTF(uAttractedGuid == m_uAttractedGuid, "Asura_ServerNode_GS2Attractor::StopAttractingMe - wrong guid requesting (ours: %u, requesting: %u)", m_uAttractedGuid, uAttractedGuid);



    SetAttractedGuid(ASURA_GUID_UNREGISTERED);
    SetEntityActive(false);
}
// match: 0x00DE66B0
Asura_Entity *Asura_ServerNode_GS2Attractor::Create(const unsigned int uGuid)
{
    return new Asura_ServerNode_GS2Attractor(AsuraEntityClass_GS2Attractor, uGuid);
}



















































































// match: 0x00DE67B0
void Asura_ServerNode_GS2Attractor::SendAttractionPulse()
{
    const float fAttractRangeSq = m_fAttractRange * m_fAttractRange;

    if (m_iAttractType == AXON_GS2_AAT_ANYTHING || m_iAttractType == AXON_GS2_AAT_SPECIFIC_BLUEPRINT) {


        if (m_iAttractRangePreference == NONE) {
            enum { GUID_MASK = 3 };


            if (++m_uGuidMask > GUID_MASK) {

                m_uGuidMask = 0u;
            }

            for (Asura_Hashed_List_ConstIt<Asura_ServerEntity_PhysicalObject> xPhyObjIter(Asura_ServerEntity_PhysicalObject::GetList());
                 !xPhyObjIter.Done();
                 xPhyObjIter.Next()) {

                const Asura_ServerEntity_PhysicalObject *const pxPhyObj = xPhyObjIter.GetCurrent();

                const unsigned int uMaskedGuid = pxPhyObj->GetGuid() & GUID_MASK;
                if (uMaskedGuid != m_uGuidMask) {

                    continue;
                }


                if (!pxPhyObj->IsEntityActive() || pxPhyObj->IsDead()) {

                    continue;
                }


                if (m_iAttractType == AXON_GS2_AAT_SPECIFIC_BLUEPRINT) {


                    if (pxPhyObj->GetBlueprintTypeHashID() != m_xSpecificBPRef.m_uBPTypeHashID || pxPhyObj->GetBlueprintHashID() != m_xSpecificBPRef.m_uBPHashID) {

                        continue;
                    }
                }


                if (m_fAttractRange > 0.0f && (pxPhyObj->GetPosition() - GetPosition()).MagnitudeSquared() > fAttractRangeSq) {

                    continue;
                }

                SendAttractionPulseToEntity(pxPhyObj);

                if (IsAttractingSomething()) {

                    break;
                }
            }
        }
        else {


            Asura_Collection_LinkedList<PhyObjAndRange> xSortedPhyObjs;

            for (Asura_Hashed_List_ConstIt<Asura_ServerEntity_PhysicalObject> xPhyObjIter(Asura_ServerEntity_PhysicalObject::GetList());
                 !xPhyObjIter.Done();
                 xPhyObjIter.Next()) {

                const Asura_ServerEntity_PhysicalObject *const pxPhyObj = xPhyObjIter.GetCurrent();


                if (!pxPhyObj->IsEntityActive() || pxPhyObj->IsDead()) {

                    continue;
                }


                if (m_iAttractType == AXON_GS2_AAT_SPECIFIC_BLUEPRINT) {


                    if (pxPhyObj->GetBlueprintTypeHashID() != m_xSpecificBPRef.m_uBPTypeHashID || pxPhyObj->GetBlueprintHashID() != m_xSpecificBPRef.m_uBPHashID) {

                        continue;
                    }
                }


                const float fRangeSq = (pxPhyObj->GetPosition() - GetPosition()).MagnitudeSquared();
                if (m_fAttractRange > 0.0f && fRangeSq > fAttractRangeSq) {

                    continue;
                }


                PhyObjAndRange xPOAR;
                xPOAR.m_pxPhyObj = pxPhyObj;
                xPOAR.m_fRangeSq = fRangeSq;
                if (m_iAttractRangePreference == CLOSEST) {






                    Asura_Collection_LinkedList<PhyObjAndRange>::Iterator xIter = Asura_CollectionHelper_Algorithms::LowerBound(xSortedPhyObjs.GetBegin(), xSortedPhyObjs.GetEnd(), xPOAR, CmpPhyObjAndRanges());
                    xSortedPhyObjs.Insert(xIter, xPOAR);
                }
                else {






                    Asura_Collection_LinkedList<PhyObjAndRange>::Iterator xIter = Asura_CollectionHelper_Algorithms::LowerBound(xSortedPhyObjs.GetBegin(), xSortedPhyObjs.GetEnd(), xPOAR, CmpPhyObjAndRangesReverse());
                    xSortedPhyObjs.Insert(xIter, xPOAR);
                }
            }


            for (Asura_Collection_LinkedList<PhyObjAndRange>::Iterator xPOARIter = xSortedPhyObjs.GetBegin();
                 xPOARIter.IsIterating();
                 xPOARIter.Next()) {

                SendAttractionPulseToEntity(xPOARIter.GetData().m_pxPhyObj);

                if (IsAttractingSomething()) {

                    break;
                }
            }
        }
    }
    else if (m_uSpecificGuid != ASURA_GUID_UNREGISTERED) {


        const Asura_ServerEntity_PhysicalObject *const pxPhyObj = Asura_ServerEntity_PhysicalObject::FindEntity(m_uSpecificGuid);
        if (pxPhyObj != NULL) {


            if (pxPhyObj->IsEntityActive() && !pxPhyObj->IsDead()) {

                if (m_fAttractRange == 0.0f || (pxPhyObj->GetPosition() - GetPosition()).MagnitudeSquared() < fAttractRangeSq) {

                    SendAttractionPulseToEntity(pxPhyObj);
                }
            }
        }
    }
}
// match: 0x00DE7060
void Asura_ServerNode_GS2Attractor::CancelAttraction()
{
    if (!IsAttractingSomething()) { return; }


    const Asura_ServerEntity_PhysicalObject *const pxPhysicalObject = Asura_ServerEntity_PhysicalObject::FindEntity(m_uAttractedGuid);
    if (pxPhysicalObject != NULL && pxPhysicalObject->IsEntityActive() && !pxPhysicalObject->IsDead()) {

        Asura_Message *const pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_GS2_ATTRACTOR_CANCEL, sizeof(Axon_Msg_GS2_Attractor_Node_Cancel), 0, NULL);
        if (pxMessage != NULL) {

            Axon_Msg_GS2_Attractor_Node_Cancel *const pxData = static_cast<Axon_Msg_GS2_Attractor_Node_Cancel *>(pxMessage->GetData());
            pxData->m_uAttractorGuid = GetGuid();
            Send(pxMessage, pxPhysicalObject->GetGuid());
        }
    }

    SetAttractedGuid(ASURA_GUID_UNREGISTERED);
}
// match: 0x00DE71C0
void Asura_ServerNode_GS2Attractor::SendAttractionPulseToEntity(const Asura_ServerEntity_PhysicalObject *const pxPhysicalObject) const
{
    Asura_Message *const pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_GS2_ATTRACTOR_PULSE, sizeof(Axon_Msg_GS2_Attractor_Node_Pulse), 0, NULL);
    if (pxMessage == NULL) { return; }

    Axon_Msg_GS2_Attractor_Node_Pulse *const pxData = static_cast<Axon_Msg_GS2_Attractor_Node_Pulse *>(pxMessage->GetData());
    pxData->m_uAttractorGuid = GetGuid();

    Send(pxMessage, pxPhysicalObject->GetGuid());
}
// match: 0x00DE72A0
void Asura_ServerNode_GS2Attractor::GetDefaultEnRouteBTName(Asura_String &xName)
{
    xName.MakeBlank();









    xName += "GS2 Attractor ";
    xName.Append(GetGuid(), "%u");

    xName += " En-Route BT";
}
