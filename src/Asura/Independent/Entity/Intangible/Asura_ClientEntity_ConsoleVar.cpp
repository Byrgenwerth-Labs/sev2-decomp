#include "Entity/Intangible/Asura_ClientEntity_ConsoleVar.h"
#include "Entity/Intangible/Asura_ServerEntity_ConsoleVar.h"
#include "Entity/StaticMessages/ConsoleVars/Asura_Message_Change_ConsoleVar.h"
#include "Core/Asura_HashedList.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include <float.h>




























// data: 0x01BA2B2C
Asura_Hashed_List<Asura_ClientEntity_ConsoleVar> Asura_ClientEntity_ConsoleVar::s_xList(4);





// match: 0x00DC2680
Asura_ClientEntity_ConsoleVar::TYPE Asura_ClientEntity_ConsoleVar::ConvertType(Asura_CommandConsole_VarRepository::Var::TYPE eVarType)
{
    switch (eVarType) {
    case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN:
        return TYPE_BOOLEAN;
    case Asura_CommandConsole_VarRepository::Var::TYPE_INT:
        return TYPE_INT;
    case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT:
        return TYPE_FLOAT;
    default:
        return TYPE_INVALID;
    }
}






// match: 0x00DC2700
Asura_CommandConsole_VarRepository::Var::TYPE Asura_ClientEntity_ConsoleVar::ConvertType(Asura_ClientEntity_ConsoleVar::TYPE eType)
{
    switch (eType) {
    case TYPE_BOOLEAN:

        return Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN;
    case TYPE_INT:

        return Asura_CommandConsole_VarRepository::Var::TYPE_INT;
    case TYPE_FLOAT:

        return Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT;
    default:




        return Asura_CommandConsole_VarRepository::Var::TYPE_INVALID;
    }
}










// match: 0x00DC2780
Asura_ClientEntity_ConsoleVar::Asura_ClientEntity_ConsoleVar(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid), Asura_Entity_Client(usClassification, uGuid), m_szVarName(NULL), m_uVarNameHash(0u), m_bOwnsConsoleVar(false), m_eType(TYPE_INVALID), m_iData(0), m_uFlags(0u)
{
    s_xList.AddToList(this, true);
}
// match: 0x00DC28D0
Asura_ClientEntity_ConsoleVar::~Asura_ClientEntity_ConsoleVar()
{
    RemoveConsoleVar();

    s_xList.RemoveFromList(this);
}




// match: 0x00DC2990
void Asura_ClientEntity_ConsoleVar::ChangeVarName(const char *szVarName, Asura_ClientEntity_ConsoleVar::TYPE eType)
{

    RemoveConsoleVar();

    if (szVarName == NULL || *szVarName == 0) {


        return;
    }


    m_szVarName = Asura_StringUtil::Duplicate(szVarName);
    m_eType = eType;
    m_uVarNameHash = Asura_GetHashID(szVarName);


    AddConsoleVar();
}




// match: 0x00DC2A40
void Asura_ClientEntity_ConsoleVar::RemoveConsoleVar()
{
    if (m_szVarName != NULL) {


        const unsigned int uHash = m_uVarNameHash;

        m_uVarNameHash = 0u;

        if (m_bOwnsConsoleVar) {

            m_bOwnsConsoleVar = false;


            const bool bTransfered = Asura_ClientEntity_ConsoleVar::TransferConsoleVar(uHash, m_iData);
            if (!bTransfered) {
                wchar_t wszBuffer[256];


                Asura_PrintfToBfr(wszBuffer, L"%S", 256u, true, m_szVarName);

                Asura_CommandConsole_VarRepository::Remove(wszBuffer, false);
            }
        }

        delete[] m_szVarName;
        m_szVarName = NULL;

        m_eType = TYPE_INVALID;
    }
}











// match: 0x00DC2BC0
bool Asura_ClientEntity_ConsoleVar::RemoveOwnedVar(const wchar_t *wszVarName, Asura_CommandConsole_VarRepository::Var::TYPE eType, const Asura_CommandConsole_VarRepository::Var::Data &xData, Asura_CommandConsole::REMOVE eRemove)
{
    if (wszVarName == NULL || *wszVarName == 0)

        return false;


    if (eType == Asura_CommandConsole_VarRepository::Var::TYPE_INVALID) {

        return false;
    }

    char szBuffer[256];
    Asura_PrintfToBfr(szBuffer, "%S", 256u, true, wszVarName);

    const unsigned int uVarNameHash = Asura_GetHashID(szBuffer);
    if (uVarNameHash == 0u) {

        return false;
    }

    {
    Asura_Hashed_List_It<Asura_ClientEntity_ConsoleVar> xIt(Asura_ClientEntity_ConsoleVar::GetList(), true);
    for (; !xIt.Done(); xIt.Next()) {


        Asura_ClientEntity_ConsoleVar *pxCurrent = xIt.GetCurrent();
        if (pxCurrent == NULL) continue;



        if (pxCurrent->m_uVarNameHash == uVarNameHash && pxCurrent->m_bOwnsConsoleVar && pxCurrent->m_eType != TYPE_INVALID) {


            if (Asura_ClientEntity_ConsoleVar::ConvertType(pxCurrent->m_eType) != eType) {


                ASURA_ASSERTF(0, "Type differs between code and tools, for console variable (%s).", szBuffer);


            }
            Asura_CommandConsole_VarRepository::Var *pxVar = pxCurrent->GetVar();
            if (pxVar != NULL) {


                if (Asura_CommandConsole_VarRepository::Remove(wszVarName, false)) {


                    pxCurrent->m_bOwnsConsoleVar = false;
                    return true;
                } else {


                    ASURA_ASSERTF(false, "Couldn't remove ConsoleVar %s, still owned.", wszVarName);
                    return false;
                }
            }


            ASURA_ASSERT(0, "Couldn't find ConsoleVar entity's console variable.");
            return false;
        }
    }
    }

    return false;
}





// match: 0x00DC3090
bool Asura_ClientEntity_ConsoleVar::TransferConsoleVar(unsigned int uHash, int iData)
{
    if (uHash != 0u) {

        Asura_Hashed_List_It<Asura_ClientEntity_ConsoleVar> xIt(Asura_ClientEntity_ConsoleVar::GetList(), true);
        for (; !xIt.Done(); xIt.Next()) {


            Asura_ClientEntity_ConsoleVar *pxCurrent = xIt.GetCurrent();
            if (pxCurrent == NULL) continue;





            if (!pxCurrent->IsDestroyed() && pxCurrent->m_uVarNameHash == uHash && !pxCurrent->m_bOwnsConsoleVar && pxCurrent->m_szVarName != NULL && pxCurrent->m_eType != TYPE_INVALID) {


                pxCurrent->m_bOwnsConsoleVar = true;
                pxCurrent->m_iData = iData;


                Asura_CommandConsole_VarRepository::Var *pxVar = pxCurrent->GetVar();
                if (pxVar != NULL) {

                    ASURA_ASSERT(ConvertType(pxVar->GetType()) == pxCurrent->m_eType, "Transfered Console Var, but type is different!");

                    switch (pxCurrent->m_eType) {
                    case TYPE_BOOLEAN:

                        pxVar->m_xData.pbData = &pxCurrent->m_bData;
                        break;

                    case TYPE_INT:
                        pxVar->m_xData.piData = &pxCurrent->m_iData;
                        break;


                    default:
                        pxVar->m_xData.pfData = &pxCurrent->m_fData;
                        break;
                    }

                }
                return true;
            }
        }
    }

    return false;
}





// match: 0x00DC3340
bool Asura_ClientEntity_ConsoleVar::GetNumberOfReferences(unsigned int uVarNameHash, int &iNumber)
{
    bool bOwner;
    bOwner = false;
    iNumber = 0;
    if (uVarNameHash != 0u) {
        Asura_Hashed_List_It<Asura_ClientEntity_ConsoleVar> xIt(Asura_ClientEntity_ConsoleVar::GetList(), true);
        for (; !xIt.Done(); xIt.Next()) {
            Asura_ClientEntity_ConsoleVar *pxCurrent = xIt.GetCurrent();
            if (pxCurrent == NULL) continue;
            if (pxCurrent->m_uVarNameHash == uVarNameHash) {
                iNumber++;
                if (pxCurrent->m_bOwnsConsoleVar) {
                    bOwner = true;
                }
            }
        }
    }
    return bOwner;
}






























































// match: 0x00DC3460
void Asura_ClientEntity_ConsoleVar::AddConsoleVar()
{
    if (m_eType == TYPE_INVALID) {

        return;
    }

    if (m_szVarName != NULL) {

        Asura_CommandConsole_VarRepository::Var *pxVar = GetVar();
        if (pxVar != NULL) {





            if (Asura_ClientEntity_ConsoleVar::ConvertType(pxVar->GetType()) != m_eType) {



                m_eType = Asura_ClientEntity_ConsoleVar::ConvertType(pxVar->GetType());
                ASURA_ASSERTF(0, "Console variable (%s) already exists and has different type!", m_szVarName);

            }
            CopyValueToThis();

            }
            else {

        Asura_CommandConsole_VarRepository::Var::Data xData = GetDefaultData(m_eType);

        wchar_t wszBuffer[256];
        Asura_PrintfToBfr(wszBuffer, L"%S", 256u, true, m_szVarName);

        Asura_CommandConsole::VarBase &xVar = Asura_CommandConsole_VarRepository::Add(wszBuffer, Asura_ClientEntity_ConsoleVar::ConvertType(m_eType), xData, Asura_CommandConsole::REMOVE_AT_SHUTDOWN, true);

        ASURA_ASSERT(xVar.IsValid(), "Failed to add console variable");
        if (!xVar.IsValid()) {

            m_eType = TYPE_INVALID;
        }


        m_bOwnsConsoleVar = xVar.IsValid();
        }
    }
}




// match: 0x00DC3790
Asura_CommandConsole_VarRepository::Var::Data Asura_ClientEntity_ConsoleVar::GetDefaultData(Asura_ClientEntity_ConsoleVar::TYPE eNewType)
{
    Asura_CommandConsole_VarRepository::Var::Data xData;

    if (eNewType == TYPE_BOOLEAN) {

        xData.pbData = &m_bData;
        xData.iLowerLimit = 0;
        xData.iUpperLimit = 1;
        m_bData = false;

    } else if (eNewType == TYPE_INT) {

        xData.piData = &m_iData;
        xData.iLowerLimit = 0x80000000;
        xData.iUpperLimit = 0x7FFFFFFF;
        m_iData = 0;

    } else if (eNewType == TYPE_FLOAT) {

        ASURA_ASSERT(eNewType == TYPE_FLOAT, "Error unknown console var type!");

        xData.pfData = &m_fData;
        xData.fLowerLimit = -FLT_MAX;
        xData.fUpperLimit = FLT_MAX;
        m_fData = 0.0f;
    }

    return xData;
}





// match: 0x00DC39B0
void Asura_ClientEntity_ConsoleVar::CopyValueToThis()
{
    if (m_bOwnsConsoleVar) {


        return;
    }

    Asura_CommandConsole_VarRepository::Var *pxVar = GetVar();
    if (pxVar != NULL) {


        const Asura_CommandConsole_VarRepository::Var::Data &xData = pxVar->m_xData;
        switch (m_eType) {


        case TYPE_BOOLEAN:
            m_bData = (xData.pbData != NULL) ? *xData.pbData : false;
            break;

        case TYPE_INT:
            m_iData = (xData.piData != NULL) ? *xData.piData : 0;
            break;

        case TYPE_FLOAT:
            m_fData = (xData.pfData != NULL) ? *xData.pfData : 0.0f;
            break;
        }
    }


}



// match: 0x00DC3B20
bool Asura_ClientEntity_ConsoleVar::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage != NULL) {
        if (pxMessage->GetMsgID() == ASURA_MSG_CHANGE_CONSOLEVAR) {
            const Asura_Message_Change_ConsoleVar *pxData = static_cast<const Asura_Message_Change_ConsoleVar *>(pxMessage->GetData());
            if (pxData != NULL) {
                HandleMessage_Change(pxData);
            }
            return true;
        }
    }
    return Asura_Entity::HandleMessage(pxMessage);
}




// match: 0x00DC3BD0
void Asura_ClientEntity_ConsoleVar::HandleMessage_Change(const Asura_Message_Change_ConsoleVar *pxData)
{
    ASURA_ASSERT(m_eType != TYPE_INVALID, "Sent message to an invalid console variable! Perhaps wrong type or a string?");
    if (m_eType == TYPE_INVALID) {

        return;
    }


    Asura_CommandConsole_VarRepository::Var *pxVar = GetVar();
    if (pxVar == NULL) {

        ASURA_ASSERT(0, "HandleMessage_Change: Failed to find console variable.");
        return;
    }


    if (pxVar->IsReadOnly()) {

        ASURA_ASSERT(0, "HandleMessage_Change: console variable is read only!");
        return;
    }


    const unsigned int uRestrictions = pxVar->GetRestrictions();
    if (uRestrictions != 0u) {

        if (!Asura_CommandConsole::Project_CheckRestrictions(uRestrictions, false)) {

            ASURA_ASSERT(0, "HandleMessage_Change: console variable is restricted!");
            return;
        }
    }


    ASURA_ASSERT(ConvertType(pxVar->GetType()) == m_eType, "Console Variable has unexpected type!");

    const int iOperation = pxData->GetFlags() & Asura_Message_Change_ConsoleVar::FLAG_OPERATION_MASK;
    const float fData = pxData->GetData();

    switch (iOperation) {

    case Asura_Message_Change_ConsoleVar::FLAG_OPERATION_SET:
        Asura_ClientEntity_ConsoleVar::DoSetOperation(pxVar, fData);
        break;

    case Asura_Message_Change_ConsoleVar::FLAG_OPERATION_ADD:
        Asura_ClientEntity_ConsoleVar::DoAddOperation(pxVar, fData);
        break;

    case Asura_Message_Change_ConsoleVar::FLAG_OPERATION_MULTIPLY:
        Asura_ClientEntity_ConsoleVar::DoMultiplyOperation(pxVar, fData);
        break;

    case Asura_Message_Change_ConsoleVar::FLAG_OPERATION_TOGGLE_BOOLEAN:
        Asura_ClientEntity_ConsoleVar::DoToggleBoolean(pxVar);
        break;

    default:
        ASURA_ASSERT(0, "Asura_ClientEntity_ConsoleVar: Unknown operation!");
        break;
    }
}





// match: 0x00DC40B0
void Asura_ClientEntity_ConsoleVar::SetBoolean(Asura_CommandConsole_VarRepository::Var *pxVar, bool bNewValue)
{
    
    
    if (pxVar != NULL) if (pxVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN && pxVar->m_xData.pbData != NULL) {

        const bool bOld = *pxVar->m_xData.pbData;
        if (bOld != bNewValue) {

            *pxVar->m_xData.pbData = bNewValue;
            pxVar->SetModified();
        }

        return;
    }
    ASURA_ASSERT(0, "Failed to set boolean console variable!");

}




// match: 0x00DC4200
void Asura_ClientEntity_ConsoleVar::SetInteger(Asura_CommandConsole_VarRepository::Var *pxVar, int iNewValue)
{
    
    
    if (pxVar != NULL) if (pxVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_INT && pxVar->m_xData.piData != NULL) {

        const int iOld = *pxVar->m_xData.piData;
        const int iNew = Asura_Maths::ClampToRange<int>(iNewValue, pxVar->m_xData.iLowerLimit, pxVar->m_xData.iUpperLimit);
        if (iOld != iNew) {

            *pxVar->m_xData.piData = iNew;
            pxVar->SetModified();
        }

        return;
    }
    ASURA_ASSERT(0, "Failed to set integer console variable!");

}





// match: 0x00DC4320
void Asura_ClientEntity_ConsoleVar::SetFloat(Asura_CommandConsole_VarRepository::Var *pxVar, float fNewValue)
{
    
    
    if (pxVar != NULL) if (pxVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT && pxVar->m_xData.pfData != NULL) {

        const float fOld = *pxVar->m_xData.pfData;
        const float fNew = Asura_Maths::ClampToRange<float>(fNewValue, pxVar->m_xData.fLowerLimit, pxVar->m_xData.fUpperLimit);
        if (fOld != fNew) {

            *pxVar->m_xData.pfData = fNew;
            pxVar->SetModified();
        }

        return;
    }
    ASURA_ASSERT(0, "Failed to set float console variable!");

}



// match: 0x00DC4450
void Asura_ClientEntity_ConsoleVar::DoSetOperation(Asura_CommandConsole_VarRepository::Var *pxVar, float fData)
{
    if (pxVar == NULL) return;


    switch (Asura_ClientEntity_ConsoleVar::ConvertType(pxVar->GetType())) {
    default:


        ASURA_ASSERT(0, "DoSetOperation: Unknown or invalid console variable type!");
        return;

    case TYPE_BOOLEAN:
        Asura_ClientEntity_ConsoleVar::SetBoolean(pxVar, fData == 0.0f ? false : true);
        return;

    case TYPE_INT:
        Asura_ClientEntity_ConsoleVar::SetInteger(pxVar, Asura_Maths::FloatToInt_Near(fData));
        return;

    case TYPE_FLOAT:
        Asura_ClientEntity_ConsoleVar::SetFloat(pxVar, fData);
        return;
    }
}



// match: 0x00DC4650
void Asura_ClientEntity_ConsoleVar::DoAddOperation(Asura_CommandConsole_VarRepository::Var *pxVar, float fData)
{
    if (pxVar == NULL) return;


    switch (Asura_ClientEntity_ConsoleVar::ConvertType(pxVar->GetType())) {
    default:


        ASURA_ASSERT(0, "DoAddOperation: Unknown or invalid console variable type!");
        return;

    case TYPE_BOOLEAN:
        ASURA_ASSERT(0, "DoAddOperation: Add is invalid operation for boolean type.");
        return;

    case TYPE_INT:
        {
            const int iOldValue = (pxVar->m_xData.piData != NULL) ? *pxVar->m_xData.piData : 0;
            Asura_ClientEntity_ConsoleVar::SetInteger(pxVar, Asura_Maths::FloatToInt_Near(fData) + iOldValue);

            return;
        }
    case TYPE_FLOAT:
        {
            const float fOldValue = (pxVar->m_xData.pfData != NULL) ? *pxVar->m_xData.pfData : 0.0f;
            Asura_ClientEntity_ConsoleVar::SetFloat(pxVar, fOldValue + fData);
            return;
        }
    }
}



// match: 0x00DC4880
void Asura_ClientEntity_ConsoleVar::DoMultiplyOperation(Asura_CommandConsole_VarRepository::Var *pxVar, float fData)
{
    if (pxVar == NULL) return;


    switch (Asura_ClientEntity_ConsoleVar::ConvertType(pxVar->GetType())) {
    default:


        ASURA_ASSERT(0, "DoMultiplyOperation: Unknown or invalid console variable type!");
        return;

    case TYPE_BOOLEAN:
        ASURA_ASSERT(0, "DoMultiplyOperation: Multiply is invalid operation for boolean type.");
        return;


    case TYPE_INT:
        {
            const int iOldValue = (pxVar->m_xData.piData != NULL) ? *pxVar->m_xData.piData : 0;
            Asura_ClientEntity_ConsoleVar::SetInteger(pxVar, Asura_Maths::FloatToInt_Near(static_cast<float>(iOldValue) * fData));

            return;
        }
    case TYPE_FLOAT:
        {
            const float fOldValue = (pxVar->m_xData.pfData != NULL) ? *pxVar->m_xData.pfData : 0.0f;
            Asura_ClientEntity_ConsoleVar::SetFloat(pxVar, fOldValue * fData);
            return;
        }
    }
}



// match: 0x00DC4AC0
void Asura_ClientEntity_ConsoleVar::DoToggleBoolean(Asura_CommandConsole_VarRepository::Var *pxVar)
{
    if (pxVar == NULL) return;


    switch (Asura_ClientEntity_ConsoleVar::ConvertType(pxVar->GetType())) {
    default:


        ASURA_ASSERT(0, "DoToggleBoolean: Unknown or invalid console variable type!");
        return;

    case TYPE_BOOLEAN:
        {
            const bool bOldValue = (pxVar->m_xData.pbData != NULL) ? *pxVar->m_xData.pbData : false;
            Asura_ClientEntity_ConsoleVar::SetBoolean(pxVar, !bOldValue);

            return;
        }
    case TYPE_INT:
        {

            const int iOldValue = (pxVar->m_xData.piData != NULL) ? *pxVar->m_xData.piData : 0;
            Asura_ClientEntity_ConsoleVar::SetInteger(pxVar, iOldValue == 0);

            return;
        }
    case TYPE_FLOAT:
        {

            const float fOldValue = (pxVar->m_xData.pfData != NULL) ? *pxVar->m_xData.pfData : 0.0f;
            Asura_ClientEntity_ConsoleVar::SetFloat(pxVar, (fOldValue == 0.0f) ? 1.0f : 0.0f);
            return;
        }
    }
}



// match: 0x00DC4D20
Asura_Entity *Asura_ClientEntity_ConsoleVar::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ClientEntity_ConsoleVar *pxEntity = new Asura_ClientEntity_ConsoleVar(74, uGuid);
    if (pxEntity != NULL) {

        pxEntity->ReadFromChunkStream(xStream);
        return pxEntity;
    }

    return NULL;
}




// match: 0x00DC4E50
void Asura_ClientEntity_ConsoleVar::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    int iVersion = -1;
    xStream >> iVersion;


    Asura_Entity_Server::SkipDataInChunkStream(xStream, NULL);


    ASURA_ASSERT(iVersion>=0 && iVersion<=Asura_ServerEntity_ConsoleVar::CURRENT_CHUNK_VERSION, "Asura_ClientEntity_ConsoleVar: Invalid chunk version");

    if (iVersion >= 0) {


        int iType = -1;
        xStream >> iType;
        m_eType = static_cast<Asura_ClientEntity_ConsoleVar::TYPE>(iType);


        unsigned int uLength = 0u;
        xStream >> uLength;


        ASURA_ASSERT(uLength<256, "Asura_ClientEntity_ConsoleVar: Error: String too long!");
        ASURA_ASSERT(!m_szVarName, "Asura_ClientEntity_ConsoleVar: Memory leak!");

        if (uLength > 0u) {

            m_szVarName = new char[uLength + 1];
            for (unsigned int u = 0u; u < uLength; u++) {

                xStream >> m_szVarName[u];
            }


            xStream.Skip4BytePadding();


            m_szVarName[uLength] = 0;

            m_uVarNameHash = Asura_GetHashID(m_szVarName);
        }
    }

    if (iVersion >= 1) {

        unsigned int uEntityToTrackGuid;
        xStream >> uEntityToTrackGuid;
        xStream >> m_uFlags;
    }


    AddConsoleVar();
}
