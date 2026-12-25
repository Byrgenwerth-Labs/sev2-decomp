#include "GUIMenu/Asura_GUIMenu_Includes.h"
#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Hash.h"
// data: 0x01BAAA00
wchar_t Asura_GUIMenu_ConditionVar::s_awszCmdOutput[256];

































// match: 0x00F79730
// Asura_GUIMenu_ConsoleCmd::Execute
bool Asura_GUIMenu_ConsoleCmd::Execute(const char *szArgumentOverride, void (__cdecl *pfnOutputCallback)(const wchar_t *)) const
{































































    ASURA_ASSERT(m_xConsoleItemName.Compare(ASURA_GUIMENU_CONSOLEVAR_NONE), "invalid command name");
    bool bReturn = false;
    if (m_xConsoleItemName.GetLength()) {
        wchar_t awcBuffer[256];
        const char *szArgs = szArgumentOverride ? szArgumentOverride : m_xConsoleCmdArgs.GetString();
        if (szArgs == NULL) {
            szArgs = "";
        }
        Asura_PrintfToBfr(awcBuffer, L"%S %S", 256, true, m_xConsoleItemName.GetString(), szArgs);
        bool bExecuteSuccess = Asura_CommandConsole::Execute(awcBuffer, &bReturn, pfnOutputCallback);






        ASURA_ASSERTF(bExecuteSuccess, "failed to execute console command %s, perhaps it doesn't exist", m_xConsoleItemName.GetString());
    }
    return bReturn;
}



// match: 0x00F799C0
// Asura_GUIMenu_ConsoleCmd::ReadFromChunkStream
bool Asura_GUIMenu_ConsoleCmd::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 0) {


        ASURA_ASSERTF(false, "GUIMenu Console Command version unknown (%u > %u)", uVersion, 0);
        return false;
    }
    xStream >> m_xConsoleItemName;
    xStream >> m_xConsoleCmdArgs;
    return true;
}
// match: 0x00F79B10
// Asura_GUIMenu_ConsoleCmd::Copy
void Asura_GUIMenu_ConsoleCmd::Copy(const Asura_GUIMenu_ConsoleItem *pxItem)
{
    ASURA_ASSERT(pxItem, "A null pointer is being passed into the copy function for Asura_GUIMenu_ConsoleCmd");
    if (pxItem == NULL) {
        return;
    }
    PARENT::Copy(pxItem);
    m_xConsoleCmdArgs = static_cast<const Asura_GUIMenu_ConsoleCmd *>(pxItem)->m_xConsoleCmdArgs;
}









































// match: 0x00F79BF0
// Asura_GUIMenu_ConsoleVar::Asura_GUIMenu_ConsoleVar
Asura_GUIMenu_ConsoleVar::Asura_GUIMenu_ConsoleVar()
    : m_uConsoleVarNameHash(0), m_eConsoleVarType(Asura_CommandConsole_VarRepository::Var::TYPE_INVALID), m_uVersionCount(0), m_pxConsoleVar(NULL)
{ }



// match: 0x00F79CF0
// Asura_GUIMenu_ConsoleVar::Asura_GUIMenu_ConsoleVar
Asura_GUIMenu_ConsoleVar::Asura_GUIMenu_ConsoleVar(const Asura_GUIMenu_ConsoleVar &xOther)
    : PARENT(xOther), m_uConsoleVarNameHash(xOther.GetHash()), m_eConsoleVarType(xOther.GetType()), m_uVersionCount(0), m_pxConsoleVar(NULL)
{ }



// match: 0x00F79E10
// Asura_GUIMenu_ConsoleVar::Asura_GUIMenu_ConsoleVar
Asura_GUIMenu_ConsoleVar::Asura_GUIMenu_ConsoleVar(const Asura_String &xName)
    : PARENT(xName), m_uConsoleVarNameHash(0), m_eConsoleVarType(Asura_CommandConsole_VarRepository::Var::TYPE_INVALID), m_uVersionCount(0), m_pxConsoleVar(NULL)
{ Update(); }


// match: 0x00F79F30
// Asura_GUIMenu_ConsoleVar::SetName
void Asura_GUIMenu_ConsoleVar::SetName(const Asura_String &xName)
{
    PARENT::SetName(xName);
    Update();
}
// match: 0x00F79FB0
// Asura_GUIMenu_ConsoleVar::GetBoolValue
void Asura_GUIMenu_ConsoleVar::GetBoolValue(bool &bValue) const
{
    bValue = false;
    UpdateConsoleVarPtr();














    ASURA_ASSERT(m_uConsoleVarNameHash != ASURA_GUIMENU_CONSOLEVAR_NONE_HASH, "invalid command name");
    if (m_pxConsoleVar != NULL) {
















        ASURA_ASSERT(m_pxConsoleVar->m_xData.uPtrVal, "var not set???");
        ASURA_ASSERTF(m_pxConsoleVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN, "var %s is not bool type", m_pxConsoleVar->GetName());
        if (m_pxConsoleVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN) {
            bValue = *m_pxConsoleVar->m_xData.pbData;
        }
    }
}



// match: 0x00F7A1E0
// Asura_GUIMenu_ConsoleVar::GetFloatValue
void Asura_GUIMenu_ConsoleVar::GetFloatValue(float &fValue) const
{
    fValue = 0.0f;
    UpdateConsoleVarPtr();















    ASURA_ASSERT(m_uConsoleVarNameHash != ASURA_GUIMENU_CONSOLEVAR_NONE_HASH, "invalid command name");
    if (m_pxConsoleVar != NULL) {

















        ASURA_ASSERT(m_pxConsoleVar->m_xData.uPtrVal, "var not set???");
        ASURA_ASSERTF(m_pxConsoleVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT, "var %s is not float type", m_pxConsoleVar->GetName());
        if (m_pxConsoleVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT) {
            fValue = *m_pxConsoleVar->m_xData.pfData;
        }
    }
}



// match: 0x00F7A3E0
// Asura_GUIMenu_ConsoleVar::GetIntValue
void Asura_GUIMenu_ConsoleVar::GetIntValue(int &iValue) const
{
    iValue = 0;
    UpdateConsoleVarPtr();















    ASURA_ASSERT(m_uConsoleVarNameHash != ASURA_GUIMENU_CONSOLEVAR_NONE_HASH, "invalid command name");
    if (m_pxConsoleVar != NULL) {

















        ASURA_ASSERT(m_pxConsoleVar->m_xData.uPtrVal, "var not set???");
        ASURA_ASSERTF(m_pxConsoleVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_INT, "var %s is not int type", m_pxConsoleVar->GetName());
        if (m_pxConsoleVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_INT) {
            iValue = *m_pxConsoleVar->m_xData.piData;
        }
    }
}




// match: 0x00F7A5D0
// Asura_GUIMenu_ConsoleVar::GetStringValue
void Asura_GUIMenu_ConsoleVar::GetStringValue(wchar_t *wszValue, unsigned int uMaxLength) const
{
    UpdateConsoleVarPtr();













    ASURA_ASSERT(m_uConsoleVarNameHash != ASURA_GUIMENU_CONSOLEVAR_NONE_HASH, "invalid command name");
    if (m_xConsoleItemName.GetLength()) {
        const wchar_t *wszCurVal = Asura_CommandConsole_VarRepository::GetUnicodeStringValue(m_uConsoleVarNameHash);
        if (wszCurVal != NULL) {
            Asura_PrintfToBfr(wszValue, L"%s", uMaxLength + 1, true, wszCurVal);
        } else if (uMaxLength != 0) {
            *wszValue = 0;
        }
    }
}

















// match: 0x00F7A6F0
// Asura_GUIMenu_ConsoleVar::SetBoolValue
void Asura_GUIMenu_ConsoleVar::SetBoolValue(bool bValue) const
{









    ASURA_ASSERT(m_uConsoleVarNameHash != ASURA_GUIMENU_CONSOLEVAR_NONE_HASH, "invalid command name");
    if (m_xConsoleItemName.GetLength()) {
        {
            const bool bOK = Asura_CommandConsole_VarRepository::SetBoolValue(m_xConsoleItemName.GetString(), bValue);











            ASURA_ASSERTF(bOK, "failed  to set var %s", m_xConsoleItemName.GetString());
        }
    }
}

// match: 0x00F7A860
// Asura_GUIMenu_ConsoleVar::SetFloatValue
void Asura_GUIMenu_ConsoleVar::SetFloatValue(float fValue) const
{









    ASURA_ASSERT(m_uConsoleVarNameHash != ASURA_GUIMENU_CONSOLEVAR_NONE_HASH, "invalid command name");
    if (m_xConsoleItemName.GetLength()) {
        {
            const bool bOK = Asura_CommandConsole_VarRepository::SetFloatValue(m_xConsoleItemName.GetString(), fValue);











            ASURA_ASSERTF(bOK, "failed  to set var %s", m_xConsoleItemName.GetString());
        }
    }
}
// match: 0x00F7A9D0
// Asura_GUIMenu_ConsoleVar::SetIntValue
void Asura_GUIMenu_ConsoleVar::SetIntValue(int iValue) const
{









    ASURA_ASSERT(m_uConsoleVarNameHash != ASURA_GUIMENU_CONSOLEVAR_NONE_HASH, "invalid command name");
    if (m_xConsoleItemName.GetLength()) {
        {
            const bool bOK = Asura_CommandConsole_VarRepository::SetIntValue(m_xConsoleItemName.GetString(), iValue);











            ASURA_ASSERTF(bOK, "failed  to set var %s", m_xConsoleItemName.GetString());
        }
    }
}
// match: 0x00F7AB40
// Asura_GUIMenu_ConsoleVar::SetStringValue
void Asura_GUIMenu_ConsoleVar::SetStringValue(const wchar_t *wszValue) const
{









    ASURA_ASSERT(m_uConsoleVarNameHash != ASURA_GUIMENU_CONSOLEVAR_NONE_HASH, "invalid command name");
    if (m_xConsoleItemName.GetLength()) {
        {
            const bool bOK = Asura_CommandConsole_VarRepository::SetUnicodeStringValue(m_xConsoleItemName.GetString(), wszValue);











            ASURA_ASSERTF(bOK, "failed  to set var %s", m_xConsoleItemName.GetString());
        }
    }
}

// match: 0x00F7ACB0
// Asura_GUIMenu_ConsoleVar::GetStringBufferSize
unsigned int Asura_GUIMenu_ConsoleVar::GetStringBufferSize() const
{
    UpdateConsoleVarPtr();









    ASURA_ASSERT(m_uConsoleVarNameHash != ASURA_GUIMENU_CONSOLEVAR_NONE_HASH, "invalid command name");
    if (m_xConsoleItemName.GetLength()) {
        const Asura_CommandConsole_VarRepository::Var *pxVar = Asura_CommandConsole_VarRepository::Find(m_xConsoleItemName.GetHash());
        if (pxVar != NULL && pxVar->GetType() == Asura_CommandConsole_VarRepository::Var::TYPE_STRING) {
            return pxVar->m_xData.uBfrSize;
        }
    }
    return 0;
}





// match: 0x00F7ADC0
// Asura_GUIMenu_ConsoleVar::ReadFromChunkStream
bool Asura_GUIMenu_ConsoleVar::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 0) {


        ASURA_ASSERTF(false, "GUIMenu Console Var version unknown (%u > %u)", uVersion, 0);
        return false;
    }
    xStream >> m_xConsoleItemName;
    Update();
    return true;
}


// match: 0x00F7AF10
// Asura_GUIMenu_ConsoleVar::WriteToChunkStream
void Asura_GUIMenu_ConsoleVar::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
    if (m_xConsoleItemName.Compare(ASURA_GUIMENU_CONSOLEVAR_NONE, true) == 0) {
        Asura_String xEmpty("");
        xStream << xEmpty;
    } else {
        xStream << m_xConsoleItemName;
    }
}



// match: 0x00F7B000
// Asura_GUIMenu_ConsoleVar::GetChunkSize
int Asura_GUIMenu_ConsoleVar::GetChunkSize() const
{
    int iChunkSize = sizeof(unsigned int);
    if (m_xConsoleItemName.Compare(ASURA_GUIMENU_CONSOLEVAR_NONE, true) == 0) {
        Asura_String xEmpty("");
        iChunkSize += xEmpty.GetSizeInInts() * sizeof(int);
    } else {
        iChunkSize += m_xConsoleItemName.GetSizeInInts() * sizeof(int);
    }
    return iChunkSize;
}
































// match: 0x00F7B0F0
// Asura_GUIMenu_ConsoleVar::Copy
void Asura_GUIMenu_ConsoleVar::Copy(const Asura_GUIMenu_ConsoleItem *pxItem)
{
    ASURA_ASSERT(pxItem, "A null pointer is being passed into the copy function for Asura_GUIMenu_ConsoleVar");
    if (pxItem == NULL) {
        return;
    }
    PARENT::Copy(pxItem);
    m_eConsoleVarType = static_cast<const Asura_GUIMenu_ConsoleVar *>(pxItem)->GetType();
    m_uConsoleVarNameHash = static_cast<const Asura_GUIMenu_ConsoleVar *>(pxItem)->GetHash();
}
// match: 0x00F7B1D0
// Asura_GUIMenu_ConsoleVar::Update
void Asura_GUIMenu_ConsoleVar::Update()
{
    if (IsBlank()) {
        m_uConsoleVarNameHash = 0;
    } else {
        m_uConsoleVarNameHash = Asura_GetHashID(m_xConsoleItemName.GetString());
        UpdateConsoleVarPtr();
    }
}






// match: 0x00F7B2E0
// Asura_GUIMenu_ConsoleVar::UpdateConsoleVarPtr
void Asura_GUIMenu_ConsoleVar::UpdateConsoleVarPtr() const
{
    if (m_uConsoleVarNameHash != 0) {
        if (m_pxConsoleVar == NULL || m_uVersionCount != Asura_CommandConsole_VarRepository::GetVersionCount()) {
            m_pxConsoleVar = Asura_CommandConsole_VarRepository::Find(GetHash());
            if (m_pxConsoleVar != NULL) {
                m_uVersionCount = Asura_CommandConsole_VarRepository::GetVersionCount();
                m_eConsoleVarType = m_pxConsoleVar->GetType();
            }
        }
    }
}








// match: 0x00F7B3E0
// Asura_GUIMenu_ConsoleVar::BuildDebugStr
Asura_String Asura_GUIMenu_ConsoleVar::BuildDebugStr() const
{
    Asura_String xStr;
    UpdateConsoleVarPtr();
    if (m_pxConsoleVar != NULL && !GetName().IsBlank()) {
        xStr = GetName();
        switch (m_pxConsoleVar->GetType()) {
        case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN:
        {
            bool bVal;
            GetBoolValue(bVal);
            if (bVal) {
                xStr += " True";
            } else {
                xStr += " False";
            }
            break;
        }
        case Asura_CommandConsole_VarRepository::Var::TYPE_INT:
        {
            int iVal;
            GetIntValue(iVal);
            xStr += " " + iVal;
            break;
        }
        case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT:
        {
            float fVal;
            GetFloatValue(fVal);
            xStr += " ";
            xStr += fVal;
            break;
        }
        case Asura_CommandConsole_VarRepository::Var::TYPE_STRING:
            break;
        case Asura_CommandConsole_VarRepository::Var::TYPE_INVALID:
            xStr += " Invalid Type";
            break;
        }
    } else {
        xStr = "(Console Var Error)";
    }
    return xStr;
}




















// match: 0x00F7B630
// Asura_GUIMenu_ConditionVar::Asura_GUIMenu_ConditionVar
Asura_GUIMenu_ConditionVar::Asura_GUIMenu_ConditionVar()
{
    m_bUseVar = false;
    m_bUseCachedVar = false;
    m_eCondition = ASURA_GUIMENU_CONDITION_NONE;
}
// match: 0x00F7B730
// stop: relocation CRC: solved as +1 scope before assert #1 (842) and +1 in each of bool/int/float cases (0 $LN diff), 86/86 lines exact; all if/else/cases are braced, all calls ruled out by +0 deltas in cached-var/cmd branches, and none of 5 other builds has code in gaps 788..800/824..841/955..958/993..996/1039..1042
// Asura_GUIMenu_ConditionVar::IsConditionMet
bool Asura_GUIMenu_ConditionVar::IsConditionMet()
{













    bool bVarBlank = m_xVar.IsBlank();

    if (bVarBlank == true) {


        if (m_xCmd.IsBlank() == true) {

            return true;
        }
    }






    const Asura_CommandConsole_VarRepository::Var *pxVar = NULL;
    int iVarType = 0;


    if (!bVarBlank) {

        m_xVar.UpdateConsoleVarPtr();


















        ASURA_ASSERT(m_xVar.GetHash() != ASURA_HASH_ID_UNSET, "Asura_GUIMenu_ConditionVar::IsConditionMet - Console Var Hash Name is UNSET. A programmer should investigate why this is.");

        pxVar = m_xVar.GetConsoleVar();

        ASURA_ASSERTF(pxVar, "Asura_GUIMenu_ConditionVar::IsConditionMet - Failed to find a command console var using Hash of %s.", m_xVar.GetName().GetString());
        if (pxVar == NULL) {

            return true;
        }

        iVarType = pxVar->GetType();


        if (m_bUseCachedVar == true) {

            switch (iVarType) {

            case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN:
            {
                bool bVar;
                m_xVar.GetBoolValue(bVar);
                if (bVar == m_bCachedValue) {

                    return m_bCachedResult;
                }
                break;
            }
            case Asura_CommandConsole_VarRepository::Var::TYPE_INT:
            {
                int iVar;
                m_xVar.GetIntValue(iVar);
                if (iVar == m_iCachedValue) {

                    return m_bCachedResult;
                }
                break;
            }
            case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT:
            {
                float fVar;
                m_xVar.GetFloatValue(fVar);
                if (fVar == m_fCachedValue) {

                    return m_bCachedResult;
                }


                break;
            }
            }
            m_bUseCachedVar = false;
        }



    } else {


        bool bRetVal = m_xCmd.Execute(NULL, CommandCallback);

        if (bRetVal) {


            bool bArg;
            bool bReturn;
            int iArg;
            int iReturn;
            float fArg;
            float fReturn;
            if (Asura_StringUtil::GetBoolValue(m_xValue.GetString(), &bArg) && Asura_StringUtil::GetBoolValue(s_awszCmdOutput, &bReturn)) {

                return IsConditionMet<bool>(bReturn, bArg);

            } else if (Asura_StringUtil::GetIntValue(m_xValue.GetString(), &iArg, false) && Asura_StringUtil::GetIntValue(s_awszCmdOutput, &iReturn, false)) {

                return IsConditionMet<int>(iReturn, iArg);

            } else if (Asura_StringUtil::GetFloatValue(m_xValue.GetString(), &fArg) && Asura_StringUtil::GetFloatValue(s_awszCmdOutput, &fReturn)) {

                return IsConditionMet<float>(fReturn, fArg);

            } else {

                ASURA_ASSERTF(false, "IsConditionMet: Failed to parse value from either test value (%s) or command output (%S), for command '%s'", m_xValue.GetString(), s_awszCmdOutput, m_xCmd.GetName().GetString());
                return true;
            }
        }
        return false;
    }

    switch (iVarType) {









    case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN:
    {
        bool bVar;
        m_xVar.GetBoolValue(bVar);

        bool bCompare;
        if (Asura_StringUtil::GetBoolValue(m_xValue.GetString(), &bCompare)) {


            m_bCachedResult = IsConditionMet<bool>(bVar, bCompare);
            m_bCachedValue = bVar;
            m_bUseCachedVar = true;
            return m_bCachedResult;




        } else {

            if (pxVar != NULL) {

                ASURA_ASSERTF(false, "Failed to get bool value from \"%s\" (variable \"%S\")", m_xValue.GetString(), pxVar->GetName());

            } else {

                ASURA_ASSERTF(false, "Failed to get bool value from \"%s\"", m_xValue.GetString());
            }
        }
        break;
    }








    case Asura_CommandConsole_VarRepository::Var::TYPE_INT:
    {
        int iVar;
        m_xVar.GetIntValue(iVar);

        int iCompare;
        if (Asura_StringUtil::GetIntValue(m_xValue.GetString(), &iCompare, false)) {


            m_bCachedResult = IsConditionMet<int>(iVar, iCompare);
            m_iCachedValue = iVar;
            m_bUseCachedVar = true;
            return m_bCachedResult;




        } else {

            unsigned int uHash = Asura_GetHashID(m_xValue.GetString());

            if (uHash != 0) {

                return IsConditionMet<int>(iVar, uHash);

            } else {

                if (pxVar != NULL) {

                    ASURA_ASSERTF(false, "Failed to get int value from \"%s\" (variable \"%S\")", m_xValue.GetString(), pxVar->GetName());

                } else {

                    ASURA_ASSERTF(false, "Failed to get int value from \"%s\"", m_xValue.GetString());
                }
            }
        }
        break;
    }








    case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT:
    {
        float fVar;
        m_xVar.GetFloatValue(fVar);

        float fCompare;
        if (Asura_StringUtil::GetFloatValue(m_xValue.GetString(), &fCompare)) {


            m_bCachedResult = IsConditionMet<float>(fVar, fCompare);
            m_fCachedValue = fVar;
            m_bUseCachedVar = true;
            return m_bCachedResult;




        } else {

            if (pxVar != NULL) {

                ASURA_ASSERTF(false, "Failed to get float value from \"%s\" (variable \"%S\")", m_xValue.GetString(), pxVar->GetName());

            } else {

                ASURA_ASSERTF(false, "Failed to get float value from \"%s\"", m_xValue.GetString());
            }
        }
        break;
    }
    default:
    {
        ASURA_ASSERT(false, "unsupported variable type");
        break;
    }
    }

    return true;
}
// match: 0x00F7D040
template <typename T>
bool Asura_GUIMenu_ConditionVar::IsConditionMet(T tVarVal, T tCompVal) const
{
    switch (m_eCondition) {
    default:
    {



        ASURA_ASSERT(false, "invalid condition");
        return true;
    }
    case ASURA_GUIMENU_CONDITION_EQUAL:
        return (tVarVal == tCompVal);
    case ASURA_GUIMENU_CONDITION_GREATER:
        return (tVarVal > tCompVal);
    case ASURA_GUIMENU_CONDITION_GREATER_EQUAL:
        return (tVarVal >= tCompVal);
    case ASURA_GUIMENU_CONDITION_LESS:
        return (tVarVal < tCompVal);
    case ASURA_GUIMENU_CONDITION_LESS_EQUAL:
        return (tVarVal <= tCompVal);
    case ASURA_GUIMENU_CONDITION_NOT_EQUAL:
        return (tVarVal != tCompVal);
    }
}


















// match: 0x00F7C420
// Asura_GUIMenu_ConditionVar::ReadFromChunkStream
bool Asura_GUIMenu_ConditionVar::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 1) {


        ASURA_ASSERTF(false, "GUIMenu Console Command version unknown (%u > %u)", uVersion, 1);
        return false;
    }
    if (m_xVar.ReadFromChunkStream(xStream)) {
        if (uVersion >= 1) {
            m_xCmd.ReadFromChunkStream(xStream);
        }
        xStream >> m_xValue;
        unsigned int uCondition;
        xStream >> uCondition;
        m_eCondition = static_cast<Asura_GUIMenu_Display_Condition>(uCondition);
        m_bUseVar = m_xVar.IsBlank();
        return true;
    }
    return false;
}








// match: 0x00F7C5E0
// Asura_GUIMenu_ConditionVar::Copy
void Asura_GUIMenu_ConditionVar::Copy(const Asura_GUIMenu_ConditionVar *pxCondVar)
{
    m_xVar.Copy(&pxCondVar->m_xVar);
    m_xCmd.Copy(&pxCondVar->m_xCmd);
    m_xValue = pxCondVar->m_xValue;
    m_eCondition = pxCondVar->m_eCondition;
}




























































// match: 0x00F7C6A0
// Asura_GUIMenu_ConditionVar::CommandCallback
void Asura_GUIMenu_ConditionVar::CommandCallback(const wchar_t *pwszInput)
{
    const wchar_t awszFormatString[3] = L"%s";
    Asura_PrintfToBfr(s_awszCmdOutput, awszFormatString, 255, true, pwszInput);
}


// match: 0x00F7C780
// Asura_GUIMenu_ConditionVarManager::Asura_GUIMenu_ConditionVarManager
Asura_GUIMenu_ConditionVarManager::Asura_GUIMenu_ConditionVarManager()
{
    m_eOperator = ASURA_GUIMENU_LOGIC_AND;
    m_uNumConditionVars = 0;
    m_pxConditionVars = NULL;
    m_bForcedHidden = false;
}



// match: 0x00F7C7F0
// Asura_GUIMenu_ConditionVarManager::~Asura_GUIMenu_ConditionVarManager
Asura_GUIMenu_ConditionVarManager::~Asura_GUIMenu_ConditionVarManager()
{ delete[] m_pxConditionVars; }
// match: 0x00F7C890
// stop: relocation CRC: ucIgnore scope 31, ours 28; three more scopes before the assert, no PDB block or line entry shows whose
// Asura_GUIMenu_ConditionVarManager::IsConditionMet
bool Asura_GUIMenu_ConditionVarManager::IsConditionMet() const
{
    if (m_bForcedHidden) {
        return false;
    }
    if (m_uNumConditionVars == 0) {
        return true;
    }
    bool bResult = true;
    switch (m_eOperator) {
    case ASURA_GUIMENU_LOGIC_AND:

        for (unsigned int i = 0; i < m_uNumConditionVars; ++i) {
            if (!m_pxConditionVars[i].IsConditionMet()) {
                bResult = false;
                break;
            }
        }
        break;

    case ASURA_GUIMENU_LOGIC_OR:

        bResult = false;
        for (unsigned int i = 0; i < m_uNumConditionVars; ++i) {
            if (m_pxConditionVars[i].IsConditionMet()) {
                bResult = true;
                break;
            }
        }
        break;

    case ASURA_GUIMENU_LOGIC_XOR:

        bResult = false;
        for (unsigned int i = 0; i < m_uNumConditionVars; ++i) {
            if (m_pxConditionVars[i].IsVarBlank() && m_pxConditionVars[i].IsCmdBlank())
                continue;
            if (m_pxConditionVars[i].IsConditionMet()) {
                bResult = !bResult;
            }
        }
        break;

    default:
















        ASURA_ASSERT(0, "Unknown logic type.");
        break;
    }
    return bResult;
}

// match: 0x00F7CBA0
// Asura_GUIMenu_ConditionVarManager::Copy
void Asura_GUIMenu_ConditionVarManager::Copy(const Asura_GUIMenu_ConditionVarManager *pxManager)
{
    m_eOperator = pxManager->m_eOperator;
    m_uNumConditionVars = pxManager->m_uNumConditionVars;
    delete[] m_pxConditionVars;

    m_pxConditionVars = m_uNumConditionVars ? new Asura_GUIMenu_ConditionVar[m_uNumConditionVars] : NULL;
    for (unsigned int i = 0; i < m_uNumConditionVars; ++i) {
        m_pxConditionVars[i].Copy(&pxManager->m_pxConditionVars[i]);
    }
}


// match: 0x00F7CDA0
// Asura_GUIMenu_ConditionVarManager::ReadFromChunkStream
bool Asura_GUIMenu_ConditionVarManager::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 1) {


        ASURA_ASSERTF(false, "GUIMenu condition var manager  version unknown (%u > %u)", uVersion, 1);
        return false;
    }
    unsigned int uOperator;
    xStream >> uOperator;
    m_eOperator = static_cast<Asura_GUIMenu_LogicalOperator>(uOperator);
    xStream >> m_uNumConditionVars;
    if (m_uNumConditionVars != 0) {
        m_pxConditionVars = new Asura_GUIMenu_ConditionVar[m_uNumConditionVars];
    }
    for (unsigned int i = 0; i < m_uNumConditionVars; ++i) {
        if (!m_pxConditionVars[i].ReadFromChunkStream(xStream)) {
            return false;
        }
    }
    return true;
}
