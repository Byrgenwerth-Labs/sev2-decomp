#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_String.h"
#include "Core/Axon_Brain.h"
#include "Behaviour/Axon_Behaviour.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity.h"
#include "Network/Asura_Guid.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"

































// data: 0x01E6B32C
const Asura_GuidAndUserData xASURA_GUID_AND_USERDATA_UNSET;
























































































































































































































































































































































































































































































// match: 0x01894170
// Axon_MetaValue::Axon_MetaValue
Axon_MetaValue::Axon_MetaValue()
    : m_iMetaType(METATYPE_BLACKBOARD_VAR_REF), m_xMetaValue(xASURA_BBD_VAR_REF_UNSET)
{
    for (unsigned int u = 0u; u < uMAX_INDIRECTIONS; u++) {

        m_auAdditionalHashID[u] = 0u;
        m_auBPTypeHashID[u] = 0u;




    }
}














// match: 0x01894220
// Axon_MetaValue::Axon_MetaValue
Axon_MetaValue::Axon_MetaValue(const Asura_Any_Type &xDefaultValue, Axon_MetaValue::MetaType eInitialType)
    : m_iMetaType(eInitialType)
{
    switch (eInitialType) {
    case METATYPE_BLACKBOARD_VAR_REF:

        m_xMetaValue = xASURA_BBD_VAR_REF_UNSET;
        break;

    case METATYPE_BLUEPRINT_PARAM_REF:
        m_xMetaValue = xASURA_BP_PARAM_REF_UNSET;
        break;

    case METATYPE_OWNER:
        m_xMetaValue = xASURA_GUID_AND_USERDATA_UNSET;
        break;

    case METATYPE_CONSTANT:
        m_xMetaValue = xDefaultValue;
        break;

    default:
        break;
    }

    for (unsigned int u = 0u; u < uMAX_INDIRECTIONS; u++) {

        m_auAdditionalHashID[u] = 0u;
        m_auBPTypeHashID[u] = 0u;
    }




}
// match: 0x01894360
Axon_MetaValue::Axon_MetaValue(const Axon_MetaValue &xRHS)
{
    operator=(xRHS);
}
// match: 0x018943D0
Axon_MetaValue &Axon_MetaValue::operator=(const Axon_MetaValue &xRHS)
{
    if (this != &xRHS) {

        m_iMetaType = xRHS.m_iMetaType;
        m_xMetaValue = xRHS.m_xMetaValue;















        for (unsigned int u = 0u; u < uMAX_INDIRECTIONS; u++) {

            m_auAdditionalHashID[u] = xRHS.m_auAdditionalHashID[u];
            m_auBPTypeHashID[u] = xRHS.m_auBPTypeHashID[u];
        }

    }
    return *this;
}
// match: 0x018944A0
void Axon_MetaValue::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == uCURRENT_CHUNK_VERSION) {
        unsigned int uNumHashIDs;
        xStream >> m_iMetaType;
        m_xMetaValue.ReadFromChunkStream(xStream);
        unsigned int u;

        xStream >> uNumHashIDs;


        for (u = 0u; u < uNumHashIDs && u < uMAX_INDIRECTIONS; u++) {

            xStream >> m_auAdditionalHashID[u];
        }
        for (; u < uNumHashIDs; u++) {

            unsigned int uHashID;
            xStream >> uHashID;
        }
        for (u = 0u; u < uNumHashIDs && u < uMAX_INDIRECTIONS; u++) {

            xStream >> m_auBPTypeHashID[u];
        }
        for (; u < uNumHashIDs; u++) {

            unsigned int uHashID;
            xStream >> uHashID;
        }
    }
    else if (uVersion == 5u || uVersion == 6u) {

        xStream >> m_iMetaType;
        m_xMetaValue.ReadFromChunkStream(xStream);
        unsigned int uNumHashIDs;
        unsigned int u;
        xStream >> uNumHashIDs;


        for (u = 0u; u < uNumHashIDs && u < uMAX_INDIRECTIONS; u++) {

            xStream >> m_auAdditionalHashID[u];
        }
        for (; u < uNumHashIDs; u++) {

            unsigned int uHashID;
            xStream >> uHashID;
        }
    }
    else if (uVersion == 4u) {
        unsigned int uNumHashIDs;
        xStream >> m_iMetaType;

        if (m_iMetaType == 1) {

            m_iMetaType = 2;

        } else if (m_iMetaType == 2) {

            m_iMetaType = 1;
        }
        m_xMetaValue.ReadFromChunkStream(xStream);

        unsigned int u;
        xStream >> uNumHashIDs;


        for (u = 0u; u < uNumHashIDs && u < uMAX_INDIRECTIONS; u++) {

            xStream >> m_auAdditionalHashID[u];
        }
        for (; u < uNumHashIDs; u++) {

            unsigned int uHashID;
            xStream >> uHashID;
        }
    }
    else if (uVersion == 3u) {
        unsigned int uNumHashIDs;
        xStream >> m_iMetaType;
        m_xMetaValue.ReadFromChunkStream(xStream);

        unsigned int u;
        xStream >> uNumHashIDs;


        for (u = 0u; u < uNumHashIDs && u < uMAX_INDIRECTIONS; u++) {

            xStream >> m_auAdditionalHashID[u];
        }
        for (; u < uNumHashIDs; u++) {

            unsigned int uHashID;
            xStream >> uHashID;
        }
    }
    else if (uVersion == 2u) {

        xStream >> m_iMetaType;
        m_xMetaValue.ReadFromChunkStream(xStream);
        xStream >> m_auAdditionalHashID[0];

    } else if (uVersion == 1u) {

        xStream >> m_iMetaType;

        if (m_iMetaType > 1) {

            m_iMetaType++;
        }
        m_xMetaValue.ReadFromChunkStream(xStream);
        xStream >> m_auAdditionalHashID[0];

    } else if (uVersion == 0u) {

        xStream >> m_iMetaType;

        if (m_iMetaType > 1) {

            m_iMetaType++;
        }
        m_xMetaValue.ReadFromChunkStream(xStream);

    } else {

        ASURA_ASSERTF(false, "Axon_MetaValue::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }


    if (uVersion < 6u) {

        Asura_GuidAndUserData xGnUD;
        if (m_xMetaValue.CopyTo<Asura_GuidAndUserData>(xGnUD)) {

            Axon_BehaviourTree_System::ConvertOldGnUDData(xGnUD.m_iUserData, xGnUD.m_usClassification);
            m_xMetaValue = xGnUD;
        }
    }
}
// match: 0x01894BA0
void Axon_MetaValue::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    xStream << m_iMetaType;
    m_xMetaValue.WriteToChunkStream(xStream);

    xStream << uMAX_INDIRECTIONS;
    for (unsigned int u = 0u; u < uMAX_INDIRECTIONS; u++) {

        xStream << m_auAdditionalHashID[u];
    }
    for (unsigned int u = 0u; u < uMAX_INDIRECTIONS; u++)

        xStream << m_auBPTypeHashID[u];

}

// match: 0x01894CA0
// Axon_MetaValue::ResolveToValue
bool Axon_MetaValue::ResolveToValue(const Axon_Behaviour &xOwnerBehaviour, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (m_iMetaType == METATYPE_BLACKBOARD_VAR_REF) {

        Asura_Blackboard_Var_Ref xBBVarRef;
        if (m_xMetaValue.CopyTo<Asura_Blackboard_Var_Ref>(xBBVarRef) && xOwnerBehaviour.DoGetBlackboardVar(xBBVarRef, xValue)) {

            Asura_Blueprint_Param_Reference xBPParamRef;
            if (xValue.CopyTo<Asura_Blueprint_Param_Reference>(xBPParamRef)) {


                return xOwnerBehaviour.GetBrain().GetBlueprintParamValue(xBPParamRef, xValue);

            } else {

                return ResolvePropertiesToValue(0u, xValue, xAdditionalData);
            }
        }

        return false;

    } else if (m_iMetaType == METATYPE_BLUEPRINT_PARAM_REF) {


        Asura_Blueprint_Param_Reference xBPParamRef;
        if (m_xMetaValue.CopyTo<Asura_Blueprint_Param_Reference>(xBPParamRef)) {

            return ResolveBPParamsToValue(xOwnerBehaviour, 0u, xBPParamRef, xValue);
        }

        return false;

    } else if (m_iMetaType == METATYPE_OWNER) {


        Asura_GuidAndUserData xOwnerGnT;
        if (m_xMetaValue.CopyTo<Asura_GuidAndUserData>(xOwnerGnT)) {


            xOwnerGnT.m_uGuid = xOwnerBehaviour.GetBrain().GetOwnerGuid();
            xValue = xOwnerGnT;

            return ResolvePropertiesToValue(0u, xValue, xAdditionalData);

        }
        return false;

    } else {

        xValue = m_xMetaValue;
        return true;
    }
}

// match: 0x01894F20
// Axon_MetaValue::SetValue
bool Axon_MetaValue::SetValue(Axon_Behaviour &xOwnerBehaviour, const Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (m_iMetaType == METATYPE_BLACKBOARD_VAR_REF) {

        Asura_Blackboard_Var_Ref xBBVarRef;
        Asura_Any_Type xFetchedValue;
        if (m_xMetaValue.CopyTo<Asura_Blackboard_Var_Ref>(xBBVarRef) && xOwnerBehaviour.DoGetBlackboardVar(xBBVarRef, xFetchedValue)) {

            Asura_Blueprint_Param_Reference xBPParamRef;
            if (xFetchedValue.CopyTo<Asura_Blueprint_Param_Reference>(xBPParamRef)) {


                return false;
            } else {
                if (uMAX_INDIRECTIONS > 0 && m_auAdditionalHashID[0] != 0u) {


                    Asura_GuidAndUserData xBBVarGnT;
                    if (xFetchedValue.CopyTo<Asura_GuidAndUserData>(xBBVarGnT)) {

                        return SetPropertyValue(0u, xBBVarGnT, xValue, xAdditionalData);
                    }

                } else {


                    return xOwnerBehaviour.DoSetBlackboardVar(xBBVarRef, xValue);
                }
            }
        }
        return false;

    } else if (m_iMetaType == METATYPE_BLUEPRINT_PARAM_REF) {


        return false;

    } else if (m_iMetaType == METATYPE_OWNER) {

        if (uMAX_INDIRECTIONS > 0 && m_auAdditionalHashID[0] != 0u) {


            Asura_GuidAndUserData xOwnerGnT;
            if (m_xMetaValue.CopyTo<Asura_GuidAndUserData>(xOwnerGnT)) {


                xOwnerGnT.m_uGuid = xOwnerBehaviour.GetBrain().GetOwnerGuid();
                return SetPropertyValue(0u, xOwnerGnT, xValue, xAdditionalData);
            }

        }
        return false;

    } else {


        return false;
    }
}































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// match: 0x01895230
// Axon_MetaValue::ResolvePropertiesToValue
bool Axon_MetaValue::ResolvePropertiesToValue(const unsigned int uIndex, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (uIndex == uMAX_INDIRECTIONS || m_auAdditionalHashID[uIndex] == 0u)


        return true;



    Asura_GuidAndUserData xGnT;
    if (xValue.CopyTo<Asura_GuidAndUserData>(xGnT)) {

        const Asura_Entity_Server *pxServerEntity = Asura_Entity_Server::FindEntity(xGnT.m_uGuid, true);
        if (pxServerEntity != NULL && pxServerEntity->GetProperty(m_auAdditionalHashID[uIndex], xValue, xAdditionalData)) {

            return ResolvePropertiesToValue(uIndex + 1, xValue, xAdditionalData);

        }
    }
    return false;
}


// match: 0x01895370
// Axon_MetaValue::ResolveBPParamsToValue
bool Axon_MetaValue::ResolveBPParamsToValue(const Axon_Behaviour &xOwnerBehaviour, const unsigned int uIndex, const Asura_Blueprint_Param_Reference &xBPParamRef, Asura_Any_Type &xValue) const
{
    static const unsigned int uBLUEPRINT_TVT_BLUEPRINT = 0x7523AA93u;
    Asura_Parameter xBPParam;
    if (!xOwnerBehaviour.GetBrain().GetBlueprintParam(xBPParamRef, xBPParam)) {

        return false;
    }

    const bool bGotValue = xOwnerBehaviour.GetBrain().GetBlueprintParamValue(xBPParamRef, xValue);

    if (xBPParam.GetTemplate() != uBLUEPRINT_TVT_BLUEPRINT) {

        return bGotValue;
    }


    if (uIndex == uMAX_INDIRECTIONS) {

        return false;
    }
    if (m_auBPTypeHashID[uIndex] == 0u) {

        return false;
    }

    Asura_Blueprint_Param_Reference xNextBPParamRef;
    xNextBPParamRef.m_uBPTypeHashID = m_auBPTypeHashID[uIndex];
    Asura_Hash_ID_Wrapper xWrapper;
    if (!xValue.CopyTo<Asura_Hash_ID_Wrapper>(xWrapper)) {

        return false;
    }
    xNextBPParamRef.m_uBPHashID = xWrapper;
    xNextBPParamRef.m_uBPParamHashID = m_auAdditionalHashID[uIndex];
    return ResolveBPParamsToValue(xOwnerBehaviour, uIndex + 1, xNextBPParamRef, xValue);
}


// match: 0x01895620
// Axon_MetaValue::SetPropertyValue
bool Axon_MetaValue::SetPropertyValue(const unsigned int uIndex, const Asura_GuidAndUserData &xGnT, const Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    Asura_Entity_Server *pxServerEntity = Asura_Entity_Server::FindEntity(xGnT.m_uGuid, true);
    if (pxServerEntity != NULL) {

        if (uIndex + 1 >= uMAX_INDIRECTIONS || m_auAdditionalHashID[uIndex + 1] == 0u) {


            return pxServerEntity->SetProperty(m_auAdditionalHashID[uIndex], xValue, xAdditionalData);

        } else {


            Asura_GuidAndUserData xNextGnT;
            if (xValue.CopyTo<Asura_GuidAndUserData>(xNextGnT)) {

                return SetPropertyValue(uIndex + 1, xNextGnT, xValue, xAdditionalData);
            }

        }
    }
    return false;
}
// match: 0x01895770
Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Axon_MetaValue &xValue)
{
    xValue.ReadFromChunkStream(xStream);
    return xStream;
}
// match: 0x018957D0
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Axon_MetaValue &xValue)
{
    xValue.WriteToChunkStream(xStream);
    return xStream;
}
