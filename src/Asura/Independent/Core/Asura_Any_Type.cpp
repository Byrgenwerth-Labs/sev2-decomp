#include "Core/Asura_Any_Type.h"
#include "Animation/Asura_Animation_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Network/Asura_Network.h"
























































// data: 0x01A45000
Asura_ResizingMempool Asura_Any_Type::s_x8ByteMempool(2048u, 8u, __FILE__, __LINE__);
Asura_ResizingMempool Asura_Any_Type::s_x16ByteMempool(1024u, 16u, __FILE__, __LINE__); // data: 0x01A45034
Asura_ResizingMempool Asura_Any_Type::s_x32ByteMempool(128u, 32u, __FILE__, __LINE__); // data: 0x01A45068
// data: 0x01A4509C
const Asura_Any_Type Asura_Any_Type::s_xEmpty;
// match: 0x00C82590
void Asura_Any_Type::ResetValue() {
    InitialiseToType(static_cast<Asura_Any_Types::Type>(GetType()));
}
// match: 0x00C825F0
void Asura_Any_Type::InitialiseToType(const Asura_Any_Types::Type eType)
{
    switch (eType)
    {
    case Asura_Any_Types::TYPE_INT: *this = 0; break;
    case Asura_Any_Types::TYPE_FLOAT: *this = 0.0f; break;
    case Asura_Any_Types::TYPE_BOOLEAN: *this = false; break;
    case Asura_Any_Types::TYPE_VECTOR_3: *this = Asura_Maths::ZeroVector3; break;
    case Asura_Any_Types::TYPE_BP_REF: *this = xASURA_BP_REF_UNSET; break;
    case Asura_Any_Types::TYPE_BP_PARAM_REF: *this = xASURA_BP_PARAM_REF_UNSET; break;
    case Asura_Any_Types::TYPE_USHORT: *this = static_cast<unsigned short>(0); break;
    case Asura_Any_Types::TYPE_UCHAR: *this = static_cast<unsigned char>(0); break;
    case Asura_Any_Types::TYPE_GUID_WRAPPER: *this = xASURA_GUID_WRAPPER_UNSET; break;
    case Asura_Any_Types::TYPE_HASH_ID_WRAPPER:
        {

            Asura_Hash_ID_Wrapper xHashIDWrapper = xASURA_HASH_ID_WRAPPER_UNSET;
            CopyTo(xHashIDWrapper);
            *this = Asura_Hash_ID_Wrapper(0u, xHashIDWrapper.m_uResourceType);
            break;
        }

    case Asura_Any_Types::TYPE_BLACKBOARD_VAR_REF: *this = Asura_Blackboard_Var_Ref(); break;
    case Asura_Any_Types::TYPE_GUID_AND_TYPE:
        {

            Asura_GuidAndUserData xGnT;
            CopyTo(xGnT);
            *this = Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, xGnT.m_iUserData);
            break;
        }








    case Asura_Any_Types::TYPE_QUAT: *this = Asura_Maths::IdentityQuat; break;

    case Asura_Any_Types::TYPE_ENUM_WRAPPER:
        {
            Asura_Enum_Wrapper xEnumWrapper;
            CopyTo(xEnumWrapper);
            *this = Asura_Enum_Wrapper(0, xEnumWrapper.GetTypeHashID());
            break;
        }

    case Asura_Any_Types::TYPE_ARRAY:
        *this = Asura_Collection_Vector<Asura_Any_Type>();

    default:
        break;






    }
}
// match: 0x00C82B10
void Asura_Any_Type::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{


    unsigned int uVersion;
    xStream >> uVersion;


    if (m_pxAnyBase != NULL)
    {
        AnyBase::Destroy(m_pxAnyBase);


        m_pxAnyBase = NULL;
    }


    if (uVersion == 0u || uVersion == 1u)
    {
        int iType;
        xStream >> iType;
        switch (iType)
        {
        case Asura_Any_Types::TYPE_INT:
            {
                int iValue;
                xStream >> iValue;
                m_pxAnyBase = Any<int>::Create(iValue);
                break;
            }

        case Asura_Any_Types::TYPE_FLOAT:
            {
                float fValue;
                xStream >> fValue;
                m_pxAnyBase = Any<float>::Create(fValue);
                break;
            }

        case Asura_Any_Types::TYPE_BOOLEAN:
            {
                bool bValue;
                xStream >> bValue;
                m_pxAnyBase = Any<bool>::Create(bValue);
                break;
            }

        case 5:
            {
                unsigned int uValue;
                xStream >> uValue;

                Asura_Hash_ID_Wrapper xHashIDWrapper(uValue);
                m_pxAnyBase = Any<Asura_Hash_ID_Wrapper>::Create(xHashIDWrapper);
                break;
            }

        case Asura_Any_Types::TYPE_VECTOR_3:
            {
                Asura_Vector_3 xValue;
                xStream >> xValue;
                m_pxAnyBase = Any<Asura_Vector_3>::Create(xValue);
                break;
            }

        case Asura_Any_Types::TYPE_BP_REF:
            {
                Asura_Blueprint_Reference xValue;
                xStream >> xValue.m_uBPTypeHashID;
                xStream >> xValue.m_uBPHashID;
                m_pxAnyBase = Any<Asura_Blueprint_Reference>::Create(xValue);
                break;
            }

        case Asura_Any_Types::TYPE_BP_PARAM_REF:
            {
                Asura_Blueprint_Param_Reference xValue;
                xStream >> xValue.m_uBPTypeHashID;
                xStream >> xValue.m_uBPHashID;
                xStream >> xValue.m_uBPParamHashID;
                m_pxAnyBase = Any<Asura_Blueprint_Param_Reference>::Create(xValue);
                break;
            }

        case Asura_Any_Types::TYPE_USHORT:
            {
                unsigned short usValue;
                xStream >> usValue;
                m_pxAnyBase = Any<unsigned short>::Create(usValue);
                break;
            }

        case Asura_Any_Types::TYPE_UCHAR:
            {
                unsigned char ucValue;
                xStream >> ucValue;
                m_pxAnyBase = Any<unsigned char>::Create(ucValue);
                break;
            }

        case Asura_Any_Types::TYPE_GUID_WRAPPER:
            {
                unsigned int uGuid;
                xStream >> uGuid;
                m_pxAnyBase = Any<Asura_Guid_Wrapper>::Create(Asura_Guid_Wrapper(uGuid));
                break;
            }

        case Asura_Any_Types::TYPE_HASH_ID_WRAPPER:
            {
                unsigned int uHashID;
                xStream >> uHashID;
                unsigned int uResourceType;
                xStream >> uResourceType;
                if (uVersion == 0u)
                {

                    if (uResourceType == 1u)
                    {
                        uResourceType = static_cast<unsigned int>(ASURA_HASH_RT_DIALOGUEEVENT);
                    }
                }

                m_pxAnyBase = Any<Asura_Hash_ID_Wrapper>::Create(Asura_Hash_ID_Wrapper(uHashID, static_cast<Asura_HashID_ResourceType>(uResourceType)));
                break;
            }


        case Asura_Any_Types::TYPE_BLACKBOARD_VAR_REF:
            {
                Asura_Blackboard_Var_Ref xBlackboardVarRef;
                xStream >> xBlackboardVarRef.m_uBlackboardTemplateHashID;
                xStream >> xBlackboardVarRef.m_uBlackboardVarHashID;
                m_pxAnyBase = Any<Asura_Blackboard_Var_Ref>::Create(xBlackboardVarRef);
                break;
            }

        case Asura_Any_Types::TYPE_GUID_AND_TYPE:
            {
                Asura_GuidAndUserData xGuidAndType;
                xStream >> xGuidAndType.m_uGuid;
                xStream >> xGuidAndType.m_iUserData;
                m_pxAnyBase = Any<Asura_GuidAndUserData>::Create(xGuidAndType);
                break;
            }







        case Asura_Any_Types::TYPE_QUAT:
            {
                Asura_Quat xQuat;
                xStream >> xQuat;
                m_pxAnyBase = Any<Asura_Quat>::Create(xQuat);
                break;
            }

        case Asura_Any_Types::TYPE_ENUM_WRAPPER:
            {
                Asura_Enum_Wrapper xEnumWrapper;
                xStream >> xEnumWrapper.m_iValue;
                xStream >> xEnumWrapper.m_uTypeHashID;
                m_pxAnyBase = Any<Asura_Enum_Wrapper>::Create(xEnumWrapper);
                break;
            }

        case Asura_Any_Types::TYPE_ARRAY:
            {
                Asura_Collection_Vector<Asura_Any_Type> xVector;
                unsigned int uNumElements;
                xStream >> uNumElements;
                xVector.Reserve(uNumElements);
                Asura_Any_Type xElement;
                for (unsigned int u = 0u; u < uNumElements; ++u)
                {
                    xStream >> xElement;
                    xVector.PushBack(xElement);
                }
                m_pxAnyBase = Any<Asura_Collection_Vector<Asura_Any_Type> >::Create(xVector);
                break;
            }

        case Asura_Any_Types::TYPE_NONE:
            break;

        default:

            ASURA_ASSERT(false, "Asura_Any_Type::ReadFromChunkStream - type not recognised");
        }

    }
    else
    {
        ASURA_ASSERTF(false, "Asura_Any_Type::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}
// match: 0x00C83510
void Asura_Any_Type::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    const int iType = GetType();
    xStream << iType;
    switch (iType)
    {
    case Asura_Any_Types::TYPE_INT:
        {
            int iValue = 0;
            CopyTo(iValue);
            xStream << iValue;
            break;
        }

    case Asura_Any_Types::TYPE_FLOAT:
        {
            float fValue = 0.0f;
            CopyTo(fValue);
            xStream << fValue;
            break;
        }

    case Asura_Any_Types::TYPE_BOOLEAN:
        {
            bool bValue = false;
            CopyTo(bValue);
            xStream << bValue;
            break;
        }

    case Asura_Any_Types::TYPE_VECTOR_3:
        {
            Asura_Vector_3 xValue(Asura_Maths::ZeroVector3);
            CopyTo(xValue);
            xStream << xValue;
            break;
        }

    case Asura_Any_Types::TYPE_BP_REF:
        {
            Asura_Blueprint_Reference xValue(xASURA_BP_REF_UNSET);
            CopyTo(xValue);
            xStream << xValue.m_uBPTypeHashID;
            xStream << xValue.m_uBPHashID;
            break;
        }

    case Asura_Any_Types::TYPE_BP_PARAM_REF:
        {
            Asura_Blueprint_Param_Reference xValue(xASURA_BP_PARAM_REF_UNSET);
            CopyTo(xValue);
            xStream << xValue.m_uBPTypeHashID;
            xStream << xValue.m_uBPHashID;
            xStream << xValue.m_uBPParamHashID;
            break;
        }

    case Asura_Any_Types::TYPE_USHORT:
        {
            unsigned short usValue = 0;
            CopyTo(usValue);
            xStream << usValue;
            break;
        }

    case Asura_Any_Types::TYPE_UCHAR:
        {
            unsigned char ucValue = 0;
            CopyTo(ucValue);
            xStream << ucValue;
            break;
        }

    case Asura_Any_Types::TYPE_GUID_WRAPPER:
        {
            Asura_Guid_Wrapper xGuidWrapper = xASURA_GUID_WRAPPER_UNSET;
            CopyTo(xGuidWrapper);
            xStream << xGuidWrapper.m_uGuid;
            break;
        }

    case Asura_Any_Types::TYPE_HASH_ID_WRAPPER:
        {
            Asura_Hash_ID_Wrapper xHashIDWrapper = xASURA_HASH_ID_WRAPPER_UNSET;
            CopyTo(xHashIDWrapper);
            xStream << xHashIDWrapper.m_uHashID;
            xStream << xHashIDWrapper.m_uResourceType;
            break;
        }


    case Asura_Any_Types::TYPE_BLACKBOARD_VAR_REF:
        {
            Asura_Blackboard_Var_Ref xBlackboardVarRef;
            CopyTo(xBlackboardVarRef);
            xStream << xBlackboardVarRef.m_uBlackboardTemplateHashID;
            xStream << xBlackboardVarRef.m_uBlackboardVarHashID;
            break;
        }

    case Asura_Any_Types::TYPE_GUID_AND_TYPE:
        {
            Asura_GuidAndUserData xGuidAndType;
            CopyTo(xGuidAndType);
            xStream << xGuidAndType.m_uGuid;
            xStream << xGuidAndType.m_iUserData;
            break;
        }







    case Asura_Any_Types::TYPE_QUAT:
        {
            Asura_Quat xQuat;
            CopyTo(xQuat);
            xStream << xQuat;
            break;
        }

    case Asura_Any_Types::TYPE_ENUM_WRAPPER:
        {
            Asura_Enum_Wrapper xEnumWrapper;
            CopyTo(xEnumWrapper);
            xStream << xEnumWrapper.m_iValue;
            xStream << xEnumWrapper.m_uTypeHashID;
            break;
        }

    case Asura_Any_Types::TYPE_ARRAY:
        {
            const Asura_Collection_Vector<Asura_Any_Type> *pxVector = ToPtr<Asura_Collection_Vector<Asura_Any_Type> >();
            if (pxVector != NULL)
            {
                const unsigned int uNumElements = pxVector->GetSize();
                xStream << uNumElements;
                for (unsigned int u = 0u; u < uNumElements; ++u)
                {
                    xStream << (*pxVector)[u];
                }
            }
            else
            {
                xStream << 0u;
            }
            break;
        }

    case Asura_Any_Types::TYPE_NONE:
        break;

    default:

        ASURA_ASSERT(false, "Asura_Any_Type::WriteToChunkStream - type not recognised");
    }

}

// match: 0x00C83CA0
void Asura_Any_Type::AppendToString(Asura_String &xString) const
{
    switch (GetType())
    {

    case Asura_Any_Types::TYPE_NONE:
    case Asura_Any_Types::TYPE_UNKNOWN:
        break;


    case Asura_Any_Types::TYPE_INT:
        {
            int i = 0;
            CopyTo(i);
            xString += i;
            break;
        }

    case Asura_Any_Types::TYPE_FLOAT:
        {
            float f = 0.0f;
            CopyTo(f);
            xString.Append(f, "%0.2f");
            break;
        }

    case Asura_Any_Types::TYPE_BOOLEAN:
        {
            bool b = false;
            CopyTo(b);
            xString += b ? "true" : "false";
            break;
        }

    case Asura_Any_Types::TYPE_VECTOR_3:
        {
            Asura_Vector_3 xV3(Asura_Maths::ZeroVector3);
            CopyTo(xV3);
            xString.Append(xV3.x, "%0.2f");
            xString += ", ";
            xString.Append(xV3.y, "%0.2f");
            xString += ", ";
            xString.Append(xV3.z, "%0.2f");
            break;
        }


    case Asura_Any_Types::TYPE_BP_REF:
        {
            Asura_Blueprint_Reference xRef(xASURA_BP_REF_UNSET);
            CopyTo(xRef);
            if (xRef.IsSet())
            {
                if (Asura_Blueprint_System::TypeExists(xRef.m_uBPTypeHashID))
                {



                    Asura_String xTypeString;
                    xTypeString.Append(xRef.m_uBPTypeHashID, "0x08X");

                    xString += xTypeString + ".";

                    const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(xRef.m_uBPTypeHashID, xRef.m_uBPHashID);
                    if (pxBP != NULL)
                    {
                        xString += pxBP->GetIdentifierString();
                    }
                    else
                    {
                        xString += "NOT FOUND";
                    }
                }
                else
                {
                    xString += "NOT FOUND";
                }
            }
            else
            {
                xString += "*unset*";
            }
            break;
        }


    case Asura_Any_Types::TYPE_BP_PARAM_REF:
        {
            Asura_Blueprint_Param_Reference xRef(xASURA_BP_PARAM_REF_UNSET);
            CopyTo(xRef);
            if (xRef.IsSet())
            {
                if (Asura_Blueprint_System::TypeExists(xRef.m_uBPTypeHashID))
                {



                    Asura_String xTypeString;
                    xTypeString.Append(xRef.m_uBPTypeHashID, "0x08X");

                    xString += xTypeString + ".";

                    const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(xRef.m_uBPTypeHashID, xRef.m_uBPHashID);
                    if (pxBP != NULL)
                    {
                        xString += pxBP->GetIdentifierString();
                        xString += ".";

                        const Asura_Parameter *pxParam = pxBP->GetParameterByHashID(xRef.m_uBPParamHashID, true);
                        if (pxParam != NULL)
                        {



                            xString.Append(pxParam->GetHashID(), "0x%08X");

                        }
                        else
                        {
                            xString += "NOT FOUND";
                        }
                    }
                    else
                    {
                        xString += "NOT FOUND";
                    }
                }
                else
                {
                    xString += "NOT FOUND";
                }
            }
            else
            {
                xString += "*unset*";
            }
            break;
        }


    case Asura_Any_Types::TYPE_USHORT:
        {
            unsigned short us = 0;
            CopyTo(us);
            xString.Append(static_cast<unsigned int>(us), "%u");
            break;
        }


    case Asura_Any_Types::TYPE_UCHAR:
        {
            unsigned char uc = 0;
            CopyTo(uc);
            xString.Append(static_cast<unsigned int>(uc), "%u");
            break;
        }


    case Asura_Any_Types::TYPE_GUID_WRAPPER:
        {
            Asura_Guid_Wrapper uGuidWrapper = xASURA_GUID_WRAPPER_UNSET;
            CopyTo(uGuidWrapper);
            if (uGuidWrapper == ASURA_GUID_UNREGISTERED)
            {
                xString += "*unset*";
            }
            else
            {






                xString.Append(uGuidWrapper.m_uGuid, "%u");
            }

            break;
        }


    case Asura_Any_Types::TYPE_HASH_ID_WRAPPER:
        {
            Asura_Hash_ID_Wrapper xWrapper = xASURA_HASH_ID_WRAPPER_UNSET;
            CopyTo(xWrapper);

            if (xWrapper == 0u)
            {
                xString += "*unset*";
            }
            else
            {



































































                xString.Append(xWrapper.m_uHashID, "%08X");
            }


            break;
        }


    case Asura_Any_Types::TYPE_BLACKBOARD_VAR_REF:
        {
            Asura_Blackboard_Var_Ref xBlackboardVarRef;
            CopyTo(xBlackboardVarRef);
            if (xBlackboardVarRef.IsSet())
            {
                const Asura_Blackboard *pxBlackboard = Asura_Blackboard_System::GetBBTemplate(xBlackboardVarRef.m_uBlackboardTemplateHashID);
                if (pxBlackboard != NULL)
                {
                    xString += pxBlackboard->GetName() + ".";
                    const Asura_String *pxVarName = pxBlackboard->GetVariableName(xBlackboardVarRef.m_uBlackboardVarHashID);
                    if (pxVarName != NULL)
                    {
                        xString += *pxVarName;
                    }
                    else
                    {
                        xString += "NOT FOUND";
                    }
                }
                else
                {
                    xString += "NOT FOUND";
                }
            }
            else
            {
                xString += "*unset*";
            }
            break;
        }

    case Asura_Any_Types::TYPE_GUID_AND_TYPE:
        {
            Asura_GuidAndUserData xGuidAndType;
            CopyTo(xGuidAndType);


            bool bFoundClassification = false;













            if (!bFoundClassification)
            {

                xString += Asura_Network::GetEntityClassificationDesc(xGuidAndType.m_usClassification);
            }

            xString += ": ";
            if (xGuidAndType.m_uGuid == ASURA_GUID_UNREGISTERED)
            {
                xString += "*unset*";
            }
            else
            {
                xString.Append(xGuidAndType.m_uGuid, "%u");
            }
            break;
        }


    case Asura_Any_Types::TYPE_QUAT:
        {
            Asura_Quat xQuat(0.0f, 0.0f, 0.0f, 0.0f);
            CopyTo(xQuat);
            xString.Append(xQuat.x, "%0.2f");
            xString += ", ";
            xString.Append(xQuat.y, "%0.2f");
            xString += ", ";
            xString.Append(xQuat.z, "%0.2f");
            xString += ", ";
            xString.Append(xQuat.w, "%0.2f");
            break;
        }

    case Asura_Any_Types::TYPE_ENUM_WRAPPER:
        {
            Asura_Enum_Wrapper xEnumWrapper;
            CopyTo(xEnumWrapper);
            Asura_String xValueString;
            xEnumWrapper.GetValueString(xValueString);
            xString += xValueString;
            break;
        }

    case Asura_Any_Types::TYPE_ARRAY:
        {
            const Asura_Collection_Vector<Asura_Any_Type> *pxVector = ToPtr<Asura_Collection_Vector<Asura_Any_Type> >();
            if (pxVector != NULL)
            {
                const unsigned int uNumElements = pxVector->GetSize();
                if (uNumElements > 0u)
                {
                    xString.Append(uNumElements, "[%u]: ");
                    for (unsigned int u = 0u; u < 3u && u < uNumElements; ++u)
                    {
                        (*pxVector)[u].AppendToString(xString);
                        if (u < 2u)
                        {
                            xString += "; ";
                        }
                    }
                    if (uNumElements > 3u)
                    {
                        xString += " ...";
                    }
                }
                else
                {
                    xString += "*empty*";
                }
            }
            else
            {
                xString += "ERROR";
            }
            break;
        }
    default:
        {
            ASURA_ASSERTF(false, "Asura_Any_Type::AppendToString - missing AppendToString implementation for type %u", GetType());
        }
    }
}

















































































































































































































































































































































































































































































































































































































































// match: 0x00C84C70
void Asura_Any_Type::OldReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iType;
    xStream >> iType;
    switch (iType)
    {
    case Asura_Any_Types::TYPE_INT:
        {
            int iValue;
            xStream >> iValue;
            m_pxAnyBase = Any<int>::Create(iValue);
            break;
        }

    case Asura_Any_Types::TYPE_FLOAT:
        {
            float fValue;
            xStream >> fValue;
            m_pxAnyBase = Any<float>::Create(fValue);
            break;
        }

    case Asura_Any_Types::TYPE_BOOLEAN:
        {
            bool bValue;
            xStream >> bValue;
            m_pxAnyBase = Any<bool>::Create(bValue);
            break;
        }

    case 5:
        {
            unsigned int uValue;
            xStream >> uValue;

            Asura_Hash_ID_Wrapper xHashIDWrapper(uValue);
            m_pxAnyBase = Any<Asura_Hash_ID_Wrapper>::Create(xHashIDWrapper);
            break;
        }

    case Asura_Any_Types::TYPE_VECTOR_3:
        {
            Asura_Vector_3 xValue;
            xStream >> xValue;
            m_pxAnyBase = Any<Asura_Vector_3>::Create(xValue);
            break;
        }

    case Asura_Any_Types::TYPE_BP_REF:
        {
            Asura_Blueprint_Reference xValue;
            xStream >> xValue.m_uBPTypeHashID;
            xStream >> xValue.m_uBPHashID;
            m_pxAnyBase = Any<Asura_Blueprint_Reference>::Create(xValue);
            break;
        }

    case Asura_Any_Types::TYPE_BP_PARAM_REF:
        {
            Asura_Blueprint_Param_Reference xValue;
            xStream >> xValue.m_uBPTypeHashID;
            xStream >> xValue.m_uBPHashID;
            xStream >> xValue.m_uBPParamHashID;
            m_pxAnyBase = Any<Asura_Blueprint_Param_Reference>::Create(xValue);
            break;
        }

    case Asura_Any_Types::TYPE_USHORT:
        {
            unsigned short usValue;
            xStream >> usValue;
            m_pxAnyBase = Any<unsigned short>::Create(usValue);
            break;
        }

    case Asura_Any_Types::TYPE_UCHAR:
        {
            unsigned char ucValue;
            xStream >> ucValue;
            m_pxAnyBase = Any<unsigned char>::Create(ucValue);
            break;
        }

    case Asura_Any_Types::TYPE_GUID_WRAPPER:
        {
            unsigned int uGuid;
            xStream >> uGuid;
            Asura_Guid_Wrapper xGuidWrapper(uGuid);
            m_pxAnyBase = Any<Asura_Guid_Wrapper>::Create(xGuidWrapper);
            break;
        }

    case Asura_Any_Types::TYPE_HASH_ID_WRAPPER:
        {
            unsigned int uHashID;
            xStream >> uHashID;
            Asura_Hash_ID_Wrapper xHashIDWrapper(uHashID);
            m_pxAnyBase = Any<Asura_Hash_ID_Wrapper>::Create(xHashIDWrapper);
            break;
        }

    case Asura_Any_Types::TYPE_NONE:
        break;


    default:
        ASURA_ASSERT(false, "Asura_Any_Type::OldReadFromChunkStream - type not recognised");
    }

}
// match: 0x00C851C0
Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_Any_Type &xValue)
{
    xValue.ReadFromChunkStream(xStream);
    return xStream;
}
// match: 0x00C85220
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_Any_Type &xValue)
{
    xValue.WriteToChunkStream(xStream);
    return xStream;
}
