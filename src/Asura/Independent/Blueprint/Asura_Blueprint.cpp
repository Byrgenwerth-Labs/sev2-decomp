#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"


































































// match: 0x00BFE8E0
void Asura_Value::SetValue(const int iValue, const char *szString)
{
    SetValueType(VT_INT);
    m_xValue.m_iValue = iValue;
}




// match: 0x00BFEA70
void Asura_Value::SetValue(const float fValue, const char *szString)
{
    SetValueType(VT_FLOAT);
    m_xValue.m_fValue = fValue;
}




// match: 0x00BFEAE0
void Asura_Value::SetValue(const bool bValue, const char *szString)
{
    SetValueType(VT_BOOL);
    m_xValue.m_bValue = bValue;
}




// match: 0x00BFEB40
void Asura_Value::SetValue(const unsigned int uHashID, const char *szString)
{
    SetValueType(VT_HASH);
    m_xValue.m_uValue = uHashID;
}




// match: 0x00BFEBA0
void Asura_Value::SetValue(const Asura_String &xString)
{
    SetValueType(VT_STRING);
    m_xValue.m_pxStringValue = new Asura_String(xString);
}
// match: 0x00BFEC60
void Asura_Value::SetValue(const Asura_Value &xValue)
{
    Asura_Value::VALUE_TYPE eValueType = xValue.m_eValueType;
    SetValueType(eValueType);

    if (eValueType == VT_STRING) {
        const Asura_String *pxString = xValue.m_xValue.m_pxStringValue;




        m_xValue.m_pxStringValue = (pxString == NULL) ? NULL : new Asura_String(*pxString);
    } else {
        m_xValue = xValue.m_xValue;
    }
}





// match: 0x00BFED80
bool Asura_Value::ConvertToAnyType(Asura_Any_Type &xAnyType) const
{
    switch (GetValueType()) {
    case VT_INT:
        xAnyType = GetIntValue();
        return true;

    case VT_FLOAT:
        xAnyType = GetFloatValue();
        return true;

    case VT_BOOL:
        xAnyType = GetBoolValue();
        return true;

    case VT_HASH:
        xAnyType = Asura_Hash_ID_Wrapper(GetHashIDValue());
        return true;

    default:
        return false;
    }
}























































// match: 0x00BFF000
// stop: CRC relocation CRC differs on $LN/ucIgnore labels; 0 of 336 lines differ (data CRC identical)
void Asura_Value::ApplyOverride(Asura_Blueprint_Override_Type eOverrideType, const Asura_Value &xValue)
{
    switch (eOverrideType) {
    case ABOT_SCALE:
        switch (xValue.GetValueType()) {
        case VT_INT:
        {
            const int iValue = xValue.GetIntValue();
            switch (GetValueType()) {
            case VT_INT:
                SetValue(GetIntValue() * iValue, NULL);
                break;
            case VT_FLOAT:
                SetValue(GetFloatValue() * iValue, NULL);
                break;
            default:
                break;
            }
            break;
        }
        case VT_FLOAT:
        {
            const float fValue = xValue.GetFloatValue();
            switch (GetValueType()) {
            case VT_INT:
                SetValue(Asura_Maths::FloatToInt_Near(static_cast<float>(GetIntValue()) * fValue), NULL);
                break;
            case VT_FLOAT:
                SetValue(GetFloatValue() * fValue, NULL);
                break;


            }
            break;
        }
        default:


















            ASURA_ASSERT(false, "Asura_Value::ApplyOverride - unhandled value type.");
            break;
        }
        break;

    case ABOT_OFFSET:
        switch (xValue.GetValueType()) {
        case VT_INT:
        {
            const int iValue = xValue.GetIntValue();
            switch (GetValueType()) {
            case VT_INT:
                SetValue(GetIntValue() + iValue, NULL);
                break;
            case VT_FLOAT:
                SetValue(GetFloatValue() + iValue, NULL);
                break;


            }
            break;
        }
        case VT_FLOAT:
        {
            const float fValue = xValue.GetFloatValue();
            switch (GetValueType()) {
            case VT_INT:
                SetValue(Asura_Maths::FloatToInt_Near(static_cast<float>(GetIntValue()) + fValue), NULL);
                break;
            case VT_FLOAT:
                SetValue(GetFloatValue() + fValue, NULL);
                break;


            }
            break;
        }
        default:













            ASURA_ASSERT(false, "Asura_Value::ApplyOverride - unhandled value type.");
            break;
        }
        break;

    case ABOT_FIXED:
        switch (xValue.GetValueType()) {
        case VT_INT:
            switch (GetValueType()) {
            case VT_INT:
                SetValue(xValue.GetIntValue(), NULL);
                break;
            case VT_FLOAT:
                SetValue(static_cast<float>(xValue.GetIntValue()), NULL);
                break;


            }
            break;

        case VT_FLOAT:
            switch (GetValueType()) {
            case VT_INT:
                SetValue(Asura_Maths::FloatToInt_Near(xValue.GetFloatValue()), NULL);
                break;
            case VT_FLOAT:
                SetValue(xValue.GetFloatValue(), NULL);
                break;


            }
            break;

        case VT_BOOL:
        case VT_STRING:
            SetValue(xValue);
            break;

        case VT_HASH:
            switch (GetValueType()) {
            case VT_HASH:
                SetValue(xValue.GetHashIDValue(), NULL);
                break;


            }
            break;

        default:





























            ASURA_ASSERT(false, "Asura_Value::ApplyOverride - unhandled value type.");
            break;
        }
        break;

    case ABOT_NONE:
        break;

    default:


        ASURA_ASSERT(false, "Axon_Value_Base::ApplyOverride - unexpected override type");
        break;
    }
}






































































































































































































































































































// match: 0x00BFF6A0
Asura_Blueprint::Asura_Blueprint()
    : m_uHashID(0)
    , m_uParentHashID(0)
    , m_pxParent(NULL)
{
}








// match: 0x00BFF720
Asura_Blueprint::Asura_Blueprint(const Asura_Blueprint &xRhs)
    : m_uHashID(0)
    , m_uParentHashID(0)
    , m_pxParent(NULL)
{
    *this = xRhs;
}
// match: 0x00BFF7B0
const char *Asura_Blueprint::GetIdentifierString() const
{
    static char ls_pszBuffer[11];
    Asura_PrintfToBfr(ls_pszBuffer, "0x%08x", 11, true, m_uHashID);
    return ls_pszBuffer;
}













// match: 0x00BFF820
bool Asura_Blueprint::GetParameterValueByHashID(const unsigned int uParameterHashID, Asura_Value &xValue) const
{
    Asura_Parameter *pxParameter = m_xParameters.GetByHash(uParameterHashID);
    if (pxParameter != NULL) {
        if (pxParameter->GetOverrideType() == ABOT_FIXED || pxParameter->GetOverrideType() == ABOT_NONE) {
            xValue = pxParameter->GetValue();
            return true;
        } else {
            if (m_pxParent != NULL && m_pxParent->GetParameterValueByHashID(uParameterHashID, xValue)) {
                xValue.ApplyOverride(pxParameter->GetOverrideType(), pxParameter->GetValue());
                return true;
            } else {
                return false;
            }
        }
    } else {
        if (m_pxParent != NULL) {
            return m_pxParent->GetParameterValueByHashID(uParameterHashID, xValue);
        } else {
            return false;
        }
    }
}









// match: 0x00BFFA40
bool Asura_Blueprint::GetParameterValueByIndex(const int iParameterIndex, Asura_Value &xValue) const
{
    const Asura_Parameter *pxParameter = m_xParameters.GetByIndex(iParameterIndex);
    if (pxParameter != NULL) {
        if (pxParameter->GetOverrideType() == ABOT_FIXED || pxParameter->GetOverrideType() == ABOT_NONE) {
            xValue = pxParameter->GetValue();
            return true;
        } else {
            if (m_pxParent != NULL && m_pxParent->GetParameterValueByHashID(pxParameter->GetHashID(), xValue)) {
                xValue.ApplyOverride(pxParameter->GetOverrideType(), pxParameter->GetValue());
                return true;
            } else {
                return false;
            }
        }
    } else {









        ASURA_ASSERT(false, "Asura_Blueprint::GetParameterValueByIndex - bad index");
        return false;
    }
}
// match: 0x00BFFC30
// stop: CRC ucIgnore scope 6 vs 8; bytes identical, target has 2 scopes before assert
void Asura_Blueprint::EstablishLinkage(const unsigned int uTypeHashID)
{
    if (m_uParentHashID == 0) {
        m_pxParent = NULL;
        return;
    }

    m_pxParent = Asura_Blueprint_System::GetBlueprintByHashID(uTypeHashID, m_uParentHashID);

    ASURA_ASSERT(m_pxParent, "Asura_Blueprint::EstablishLinkage - could not find parent");
}
// match: 0x00BFFD20
bool Asura_Blueprint::IsChildOf(const unsigned int uBlueprintTypeHashID, const unsigned int uParentBlueprintHashID, const bool bOnlyDirectChild) const
{
    if (m_uParentHashID == 0 || m_pxParent == NULL) {
        return false;
    } else if (m_uParentHashID == uParentBlueprintHashID) {
        return true;
    } else if (bOnlyDirectChild) {
        return false;
    } else {
        return m_pxParent->IsChildOf(uBlueprintTypeHashID, uParentBlueprintHashID, false);
    }
}







// match: 0x00BFFDD0
int Asura_Blueprint::GetNumParameters(const bool bLookUpHierarchy) const
{
    if (bLookUpHierarchy) {
        int iNumNonOverrideParams = 0;
        for (unsigned int u = 0; u < m_xParameters.GetNumEntries(); ++u) {
            if (m_xParameters.GetByIndex(u)->GetOverrideType() == ABOT_NONE) {
                ++iNumNonOverrideParams;
            }
        }

        return iNumNonOverrideParams + ((m_pxParent != NULL) ? m_pxParent->GetNumParameters(true) : 0);
    } else {
        return m_xParameters.GetNumEntries();
    }
}







// match: 0x00BFFEE0
Asura_Parameter *Asura_Blueprint::GetParameterByIndex(const int iParameterIndex, const bool bLookUpHierarchy) const
{
    if (bLookUpHierarchy) {
        int iRequiredParameterIndex = iParameterIndex;
        for (unsigned int u = 0; u < m_xParameters.GetNumEntries(); ++u) {
            Asura_Parameter *pxParam = m_xParameters.GetByIndex(u);
            if (pxParam->GetOverrideType() == ABOT_NONE) {
                if (iRequiredParameterIndex == 0) {
                    return pxParam;
                }
                --iRequiredParameterIndex;
            }
        }

        return (m_pxParent != NULL) ? m_pxParent->GetParameterByIndex(iRequiredParameterIndex, true) : NULL;
    } else {
        return m_xParameters.GetByIndex(iParameterIndex);
    }
}









// match: 0x00C00000
Asura_Parameter *Asura_Blueprint::GetParameterByHashID(const unsigned int uParameterHashID, const bool bLookUpHierarchy) const
{
    Asura_Parameter *pxParam = m_xParameters.GetByHash(uParameterHashID);
    if (pxParam == NULL && bLookUpHierarchy) {
        const Asura_Blueprint *pxParent = GetParent();
        if (pxParent != NULL) {
            pxParam = pxParent->GetParameterByHashID(uParameterHashID, true);
        }
    }
    return pxParam;
}






// match: 0x00C000E0
float Asura_Blueprint::GetParameterAsFloat(unsigned int uParameterID, float fDefaultValue) const
{
    float fValue = fDefaultValue;
    Asura_Value xTemp;
    if (GetParameterValueByHashID(uParameterID, xTemp)) {
        if (xTemp.GetValueType() == Asura_Value::VT_FLOAT) {
            fValue = xTemp.GetFloatValue();
        } else {








            ASURA_ASSERT(0, "GetBlueprintValue as Float, value was found, but type was unexpected... wrong default value? ");
        }
    }

    return fValue;
}


// match: 0x00C00340
int Asura_Blueprint::GetParameterAsInt(unsigned int uParameterID, int iDefaultValue) const
{
    int iValue = iDefaultValue;
    Asura_Value xTemp;
    if (GetParameterValueByHashID(uParameterID, xTemp)) {
        if (xTemp.GetValueType() == Asura_Value::VT_INT) {
            iValue = xTemp.GetIntValue();
        } else {








            ASURA_ASSERT(0, "GetBlueprintValue as Int, value was found, but type was unexpected... wrong default value? ");
        }
    }

    return iValue;
}

// match: 0x00C00490
unsigned int Asura_Blueprint::GetParameterAsUInt(unsigned int uParameterID, unsigned int uDefaultValue) const
{
    unsigned int uValue = uDefaultValue;
    Asura_Value xTemp;
    if (GetParameterValueByHashID(uParameterID, xTemp)) {
        if (xTemp.GetValueType() == Asura_Value::VT_INT) {
            uValue = xTemp.GetIntValue();
        } else {








            ASURA_ASSERT(0, "GetBlueprintValue as UInt, value was found, but type was unexpected... wrong default value? ");
        }
    }

    return uValue;
}

// match: 0x00C005E0
bool Asura_Blueprint::GetParameterAsBool(unsigned int uParameterID, bool bDefaultValue) const
{
    bool bValue = bDefaultValue;
    Asura_Value xTemp;
    if (GetParameterValueByHashID(uParameterID, xTemp)) {
        if (xTemp.GetValueType() == Asura_Value::VT_BOOL) {
            bValue = xTemp.GetBoolValue();
        } else {








            ASURA_ASSERT(0, "GetBlueprintValue as Bool, value was found, but type was unexpected... wrong default value? ");
        }
    }

    return bValue;
}

// match: 0x00C00730
Asura_String Asura_Blueprint::GetParameterAsString(unsigned int uParameterID, const char *szDefaultValue) const
{
    Asura_String xValue(szDefaultValue);
    Asura_Value xTemp;
    if (GetParameterValueByHashID(uParameterID, xTemp)) {
        if (xTemp.GetValueType() == Asura_Value::VT_STRING) {
            xValue = xTemp.GetStringValue();
        } else {








            ASURA_ASSERT(0, "GetBlueprintValue as String, value was found, but type was unexpected... wrong default value? ");
        }
    }

    return xValue;
}

// match: 0x00C00940
unsigned int Asura_Blueprint::GetParameterAsHash(unsigned int uParameterID, unsigned int uDefaultValue) const
{
    unsigned int uValue = uDefaultValue;
    Asura_Value xTemp;
    if (GetParameterValueByHashID(uParameterID, xTemp)) {
        if (xTemp.GetValueType() == Asura_Value::VT_HASH) {
            uValue = xTemp.GetHashIDValue();
        } else {








            ASURA_ASSERT(0, "GetBlueprintValue as Hash, value was found, but type was unexpected... wrong default value? ");
        }
    }

    return uValue;
}




























































































































































// match: 0x00C00A90
void Asura_Blueprint::AppendName(Asura_String &xName, const bool bFullName) const
{
    if (bFullName) {
        Asura_String xParentNames;
        Asura_Blueprint *pxParentBlueprint = GetParent();
        while (pxParentBlueprint != NULL) {
            xParentNames.Prepend(".");

            Asura_String xHashIDString;
            xHashIDString.Append(pxParentBlueprint->GetHashID(), "0x%08X");
            xParentNames.Prepend(xHashIDString);

            pxParentBlueprint = pxParentBlueprint->GetParent();
        }

        xName += xParentNames;
    }

    Asura_String xHashIDString;
    xHashIDString.Append(GetHashID(), "0x%08X");
    xName += xHashIDString;
}










// match: 0x00C00CB0
void Asura_Blueprint::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const bool bHasToolsData)
{
    unsigned int uVersion;
    xStream >> uVersion;
    xStream >> m_uHashID;
    xStream >> m_uParentHashID;
    if (bHasToolsData) {
        Asura_String xDummyString;
        xStream >> xDummyString;
    }

    int iNumParameters;
    xStream >> iNumParameters;

    if (iNumParameters > 0) {
        m_xParameters.Preallocate(iNumParameters);
        for (int i = 0; i < iNumParameters; ++i) {
            Asura_Parameter xParameter;
            ReadParameterFromStream(uVersion, xStream, xParameter, bHasToolsData);
            m_xParameters.AddEntryWithPreallocation(xParameter);
        }
    }
}








// match: 0x00C00F70
Asura_Blueprint &Asura_Blueprint::operator=(const Asura_Blueprint &xRhs)
{
    if (this != &xRhs) {
        m_uHashID = xRhs.m_uHashID;
        m_uParentHashID = xRhs.m_uParentHashID;
        m_pxParent = xRhs.m_pxParent;

        const int iNumParameters = xRhs.GetNumParameters(false);
        if (iNumParameters > 0) {
            m_xParameters.Preallocate(iNumParameters);
            for (int i = 0; i < iNumParameters; ++i) {
                m_xParameters.AddEntryWithPreallocation(*xRhs.GetParameterByIndex(i, false));
            }
        } else {
            m_xParameters.Clear();
        }
    }

    return *this;
}




















// match: 0x00C01080
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Blueprint::ReadParameterFromStream(const int iChunkVersion, Asura_Chunk_Stream &xStream, Asura_Parameter &xParameter, const bool bHasToolsData)
{
    int iTemplateVersion = 0;

    if (iChunkVersion == 10) {
        unsigned int uHashID;
        xStream >> uHashID;
        xParameter.SetHashID(uHashID);

        if (bHasToolsData) {
            Asura_String xDummyString;
            xStream >> xDummyString;
            xStream >> xDummyString;
        }

        int iOverrideType;
        xStream >> iOverrideType;
        xParameter.SetOverrideType(static_cast<Asura_Blueprint_Override_Type>(iOverrideType));

        unsigned int uTemplate;
        xStream >> uTemplate;
        xParameter.SetTemplate(uTemplate);

        xStream >> iTemplateVersion;

        Asura_Value xValue;
        int iValueType;
        xStream >> iValueType;
        switch (iValueType) {
        default:










            ASURA_ASSERT(false, "Asura_Blueprint::ReadFromChunkStream - bad value type");

        case Asura_Value::VT_INT:
        {
            int iValue;
            xStream >> iValue;
            if (bHasToolsData) {
                unsigned int uToolsStringHash;
                xStream >> uToolsStringHash;
                if (uToolsStringHash != 0) {
                    Asura_String xString;
                    xStream >> xString;
                    xValue.SetValue(iValue, xString.GetString());
                } else {
                    xValue.SetValue(iValue, NULL);
                }
            } else {
                xValue.SetValue(iValue, NULL);
            }
            break;
        }

        case Asura_Value::VT_FLOAT:
        {
            float fValue;
            xStream >> fValue;
            if (bHasToolsData) {
                unsigned int uToolsStringHash;
                xStream >> uToolsStringHash;
                if (uToolsStringHash != 0) {
                    Asura_String xString;
                    xStream >> xString;
                    xValue.SetValue(fValue, xString.GetString());
                } else {
                    xValue.SetValue(fValue, NULL);
                }
            } else {
                xValue.SetValue(fValue, NULL);
            }
            break;
        }

        case Asura_Value::VT_BOOL:
        {
            bool bValue;
            xStream >> bValue;
            if (bHasToolsData) {
                unsigned int uToolsStringHash;
                xStream >> uToolsStringHash;
                if (uToolsStringHash != 0) {
                    Asura_String xString;
                    xStream >> xString;
                    xValue.SetValue(bValue, xString.GetString());
                } else {
                    xValue.SetValue(bValue, NULL);
                }
            } else {
                xValue.SetValue(bValue, NULL);
            }
            break;
        }

        case Asura_Value::VT_HASH:
        {
            unsigned int uValue;
            xStream >> uValue;
            if (bHasToolsData) {
                unsigned int uToolsStringHash;
                xStream >> uToolsStringHash;
                if (uToolsStringHash != 0) {
                    Asura_String xString;
                    xStream >> xString;
                    xValue.SetValue(uValue, xString.GetString());
                } else {
                    xValue.SetValue(uValue, NULL);
                }
            } else {
                xValue.SetValue(uValue, NULL);
            }
            break;
        }

        case Asura_Value::VT_STRING:
        {
            unsigned int uLength;
            xStream >> uLength;
            if (uLength > 0) {


























                char *szTemp = new char[uLength];
                xStream.Read(uLength, szTemp);
                xStream.Skip4BytePadding();
                xValue.SetValue(Asura_String(szTemp, uLength));
                delete[] szTemp;
            } else {
                xValue.SetValue(Asura_String());
            }
            break;
        }
        }

        xParameter.SetValue(xValue);
    } else if (iChunkVersion == 9) {
        unsigned int uHashID;
        xStream >> uHashID;
        xParameter.SetHashID(uHashID);

        {
            Asura_String xDummyString;
            xStream >> xDummyString;
            xStream >> xDummyString;
        }

        int iOverrideType;
        xStream >> iOverrideType;
        xParameter.SetOverrideType(static_cast<Asura_Blueprint_Override_Type>(iOverrideType));

        unsigned int uTemplate;
        xStream >> uTemplate;
        xParameter.SetTemplate(uTemplate);

        xStream >> iTemplateVersion;

        Asura_Value xValue;
        int iValueType;
        xStream >> iValueType;
        switch (iValueType) {
        default:












            ASURA_ASSERT(false, "Asura_Blueprint::ReadFromChunkStream - bad value type");

        case Asura_Value::VT_INT:
        {
            int iValue;
            xStream >> iValue;
            xValue.SetValue(iValue, NULL);
            break;
        }

        case Asura_Value::VT_FLOAT:
        {
            float fValue;
            xStream >> fValue;
            xValue.SetValue(fValue, NULL);
            break;
        }

        case Asura_Value::VT_BOOL:
        {
            bool bValue;
            xStream >> bValue;
            xValue.SetValue(bValue, NULL);
            break;
        }

        case Asura_Value::VT_HASH:
        {
            unsigned int uValue;
            xStream >> uValue;
            unsigned int uToolsStringHash;
            xStream >> uToolsStringHash;
            if (uToolsStringHash != 0) {
                Asura_String xString;
                xStream >> xString;
                xValue.SetValue(uValue, xString.GetString());
            } else {
                xValue.SetValue(uValue, NULL);
            }
            break;
        }

        case Asura_Value::VT_STRING:
        {
            unsigned int uLength;
            xStream >> uLength;
            if (uLength > 0) {


                char *szTemp = new char[uLength];
                xStream.Read(uLength, szTemp);
                xStream.Skip4BytePadding();
                xValue.SetValue(Asura_String(szTemp, uLength));
                delete[] szTemp;
            } else {
                xValue.SetValue(Asura_String());
            }
            break;
        }
        }

        xParameter.SetValue(xValue);
    } else if (iChunkVersion == 8) {
        unsigned int uHashID;
        xStream >> uHashID;
        xParameter.SetHashID(uHashID);

        {
            Asura_String xDummyString;
            xStream >> xDummyString;
            xStream >> xDummyString;
        }

        int iOverrideType;
        xStream >> iOverrideType;
        xParameter.SetOverrideType(static_cast<Asura_Blueprint_Override_Type>(iOverrideType));

        unsigned int uTemplate;
        xStream >> uTemplate;
        xParameter.SetTemplate(uTemplate);

        Asura_Value xValue;
        int iValueType;
        xStream >> iValueType;
        switch (iValueType) {
        default:












            ASURA_ASSERT(false, "Asura_Blueprint::ReadFromChunkStream - bad value type");

        case Asura_Value::VT_INT:
        {
            int iValue;
            xStream >> iValue;
            xValue.SetValue(iValue, NULL);
            break;
        }

        case Asura_Value::VT_FLOAT:
        {
            float fValue;
            xStream >> fValue;
            xValue.SetValue(fValue, NULL);
            break;
        }

        case Asura_Value::VT_BOOL:
        {
            bool bValue;
            xStream >> bValue;
            xValue.SetValue(bValue, NULL);
            break;
        }

        case Asura_Value::VT_HASH:
        {
            unsigned int uValue;
            xStream >> uValue;
            unsigned int uToolsStringHash;
            xStream >> uToolsStringHash;
            if (uToolsStringHash != 0) {
                Asura_String xString;
                xStream >> xString;
                xValue.SetValue(uValue, xString.GetString());
            } else {
                xValue.SetValue(uValue, NULL);
            }
            break;
        }

        case Asura_Value::VT_STRING:
        {
            unsigned int uLength;
            xStream >> uLength;
            if (uLength > 0) {


                char *szTemp = new char[uLength];
                xStream.Read(uLength, szTemp);
                xStream.Skip4BytePadding();
                xValue.SetValue(Asura_String(szTemp, uLength));
                delete[] szTemp;
            } else {
                xValue.SetValue(Asura_String());
            }
            break;
        }
        }

        xParameter.SetValue(xValue);
    } else if (iChunkVersion == 7 || iChunkVersion == 6) {
        unsigned int uHashID;
        xStream >> uHashID;
        xParameter.SetHashID(uHashID);

        {
            Asura_String xDummyString;
            xStream >> xDummyString;
            xStream >> xDummyString;
        }

        int iOverrideType;
        xStream >> iOverrideType;
        xParameter.SetOverrideType(static_cast<Asura_Blueprint_Override_Type>(iOverrideType));

        unsigned int uTemplate;
        xStream >> uTemplate;
        xParameter.SetTemplate(uTemplate);

        Asura_Value xValue;
        int iValueType;
        xStream >> iValueType;
        switch (iValueType) {
        default:












            ASURA_ASSERT(false, "Asura_Blueprint::ReadFromChunkStream - bad value type");

        case Asura_Value::VT_INT:
        {
            int iValue;
            xStream >> iValue;
            xValue.SetValue(iValue, NULL);
            break;
        }

        case Asura_Value::VT_FLOAT:
        {
            float fValue;
            xStream >> fValue;
            xValue.SetValue(fValue, NULL);
            break;
        }

        case Asura_Value::VT_BOOL:
        {
            bool bValue;
            xStream >> bValue;
            xValue.SetValue(bValue, NULL);
            break;
        }

        case Asura_Value::VT_HASH:
        {
            unsigned int uValue;
            xStream >> uValue;
            unsigned int uToolsStringHash;
            xStream >> uToolsStringHash;
            if (uToolsStringHash != 0) {
                Asura_String xString;
                xStream >> xString;
                xValue.SetValue(uValue, xString.GetString());
            } else {
                xValue.SetValue(uValue, NULL);
            }
            break;
        }
        }

        xParameter.SetValue(xValue);
    } else if (iChunkVersion == 5) {
        unsigned int uHashID;
        xStream >> uHashID;
        xParameter.SetHashID(uHashID);

        {
            Asura_String xDummyString;
            xStream >> xDummyString;
            xStream >> xDummyString;
        }

        int iOverrideType;
        xStream >> iOverrideType;
        xParameter.SetOverrideType(static_cast<Asura_Blueprint_Override_Type>(iOverrideType));

        unsigned int uTemplate;
        xStream >> uTemplate;
        xParameter.SetTemplate(uTemplate);

        unsigned int uArraySize;
        xStream >> uArraySize;

        for (unsigned int j = 0; j < uArraySize; ++j) {
            Asura_Value xValue;
            int iValueType;
            xStream >> iValueType;
            switch (iValueType) {
            default:









                ASURA_ASSERT(false, "Asura_Blueprint::ReadFromChunkStream - bad value type");

            case Asura_Value::VT_INT:
            {
                int iValue;
                xStream >> iValue;
                xValue.SetValue(iValue, NULL);
                break;
            }

            case Asura_Value::VT_FLOAT:
            {
                float fValue;
                xStream >> fValue;
                xValue.SetValue(fValue, NULL);
                break;
            }

            case Asura_Value::VT_BOOL:
            {
                bool bValue;
                xStream >> bValue;
                xValue.SetValue(bValue, NULL);
                break;
            }

            case Asura_Value::VT_HASH:
            {
                unsigned int uValue;
                xStream >> uValue;
                unsigned int uToolsStringHash;
                xStream >> uToolsStringHash;
                if (uToolsStringHash != 0) {
                    Asura_String xString;
                    xStream >> xString;
                    xValue.SetValue(uValue, xString.GetString());
                } else {
                    xValue.SetValue(uValue, NULL);
                }
                break;
            }
            }

            xParameter.SetValue(xValue);
        }
    } else {























































































































































































































































































































































        ASURA_ASSERTF(false, "Asura_Blueprint::ReadParameterFromStream - unhandled chunk version (%d)", iChunkVersion);
    }
}















// match: 0x00C02EC0
unsigned int Asura_Blueprint::EnumerateParameters(const char *szBaseText, const unsigned int uNumDigits, Asura_Blueprint_ParameterEnumerator &xEnumerator) const
{
    char szParameterName[256];
    unsigned int uCount = 0;
    xEnumerator.BeginEnumeration();

    for (;;) {
        unsigned int uParameterHash;
        Asura_Value xValue;

        Asura_PrintfToBfr(szParameterName, xEnumerator.GetParameterFormat(), 256, true, szBaseText, uNumDigits, uCount + 1);
        uParameterHash = Asura_GetHashID(szParameterName);

        if (GetParameterValueByHashID(uParameterHash, xValue)) {
            if (xEnumerator.Enumerate(uCount, szParameterName, xValue)) {
                ++uCount;
            } else {

















                ASURA_ASSERTF(false, "Failed to enumerate parameter %d \"%s\".", uCount, szParameterName);
                xEnumerator.EndEnumeration(false);
                return uCount;
            }
        } else {
            xEnumerator.EndEnumeration(true);
            return uCount;
        }
    }
}













// match: 0x00C031D0
unsigned int Asura_Blueprint::CountEnumeratedParameters(const char *szBaseText, const unsigned int uNumDigits) const
{
    Asura_Blueprint_DummyParameterEnumerator xDummyEnumerator;
    return EnumerateParameters(szBaseText, uNumDigits, xDummyEnumerator);
}










// match: 0x00C035D0
unsigned int Asura_Blueprint::CountEnumeratedParameters(const unsigned int uBaseHash, const unsigned int uNumDigits) const
{
    Asura_Blueprint_DummyParameterEnumerator_ByHash xDummyEnumerator;
    return EnumerateParameters(uBaseHash, uNumDigits, xDummyEnumerator);
}









// match: 0x00C03990
unsigned int Asura_Blueprint::EnumerateParameters(const unsigned int uBaseHash, const unsigned int uNumDigits, Asura_Blueprint_ParameterEnumerator_ByHash &xEnumerator) const
{
    ASURA_ASSERT(uNumDigits < 8, "How many parameters are you expecting to enumerate?");
    char szExtension[8];
    unsigned int uCount = 0;
    xEnumerator.BeginEnumeration();

    for (;;) {
        unsigned int uParameterHash;
        Asura_Value xValue;

        Asura_PrintfToBfr(szExtension, "%0*d", 8, true, uNumDigits, uCount + 1);
        uParameterHash = Asura_ConcatenateHashID(uBaseHash, szExtension);

        if (GetParameterValueByHashID(uParameterHash, xValue)) {
            if (xEnumerator.Enumerate(uCount, uParameterHash, xValue)) {
                ++uCount;
            } else {














                ASURA_ASSERT(false, "Failed to enumerate parameter.");
                xEnumerator.EndEnumeration(false);
                return uCount;
            }
        } else {
            xEnumerator.EndEnumeration(true);
            return uCount;
        }
    }
}





// match: 0x00C03C70
void Asura_Blueprint::EnumerateParameters(Asura_BPP_Enumerator &xEnumerator) const
{
    xEnumerator.BeginEnumeration();
    const Asura_Blueprint *pxBlueprint = this;
    while (pxBlueprint != NULL) {
        for (unsigned int u = 0; u < pxBlueprint->m_xParameters.GetNumEntries(); ++u) {
            xEnumerator.Enumerate(pxBlueprint->m_xParameters.GetList()[u]);
        }
        pxBlueprint = pxBlueprint->GetParent();
    }
    xEnumerator.EndEnumeration();
}
