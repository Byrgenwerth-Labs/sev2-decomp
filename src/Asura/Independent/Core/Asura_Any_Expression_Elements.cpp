#include "Core/Asura_Any_Expression_Elements.h"
#include "Blackboard/Asura_Blackboard.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PlatformMaths.h"
#include "Core/Asura_String.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Property.h"
#include "Network/Asura_Guid.h"



















// match: 0x00C7BE20
static bool ConvertToFloat(Asura_Any_Type axAnyTypes[], float afResults[], const unsigned int uNumEntries)
{


    for (unsigned int u = 0; u < uNumEntries; u++) {

        switch (axAnyTypes[u].GetType()) {
            case Asura_Any_Types::TYPE_INT:

                afResults[u] = static_cast<float>(*axAnyTypes[u].ToPtr<int>());
                break;
            case Asura_Any_Types::TYPE_FLOAT:

                afResults[u] = *axAnyTypes[u].ToPtr<float>();
                break;
            default:

                return false;
        }
    }

    return true;
}



































// match: 0x00C7ABD0
Asura_Any_Expression_Constant::Asura_Any_Expression_Constant()
{
}
// match: 0x00C7AD30
Asura_Any_Expression_Constant::~Asura_Any_Expression_Constant()
{
}
// match: 0x00C7ADA0
bool Asura_Any_Expression_Constant::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    xResult = m_xValue;

    return true;
}
// match: 0x00C7AEC0
void Asura_Any_Expression_Constant::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCHUNK_VERSION;

    m_xValue.WriteToChunkStream(xStream);
}
// match: 0x00C7AF30
bool Asura_Any_Expression_Constant::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= uCHUNK_VERSION, "Unexpected chunk version");

    m_xValue.ReadFromChunkStream(xStream);

    return true;
}
// match: 0x00C7B040
bool Asura_Any_Expression_Constant::IsValid(const Asura_Any_Expression::Context &xContext) const
{
    if (!Asura_Any_Expression_Node::IsValid(xContext)) {

        return false;
    }
    return m_xValue.GetType() != Asura_Any_Types::TYPE_NONE;
}


// match: 0x00C7B0C0
void Asura_Any_Expression_Constant::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    if (m_xValue.GetType() == Asura_Any_Types::TYPE_NONE) {

        Asura_StringUtil::Copy(szRenderText, "Constant...", uBufferSize);
    }
    else {

        Asura_String xString;
        m_xValue.AppendToString(xString);

        if (m_xValue.GetType() == Asura_Any_Types::TYPE_VECTOR_3) {

            Asura_PrintfToBfr(szRenderText, "(%s)", uBufferSize, true, xString.GetString());
        }
        else {

            Asura_PrintfToBfr(szRenderText, "%s", uBufferSize, true, xString.GetString());
        }
    }
}











































































































































































// match: 0x00C7B200
Asura_Any_Expression_BBDVar::Asura_Any_Expression_BBDVar()
{
}
// match: 0x00C7B3B0
Asura_Any_Expression_BBDVar::~Asura_Any_Expression_BBDVar()
{
}
// match: 0x00C7B410
bool Asura_Any_Expression_BBDVar::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    return GetBBDVarValue(xResult, xContext);
}
// match: 0x00C7B470
void Asura_Any_Expression_BBDVar::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCHUNK_VERSION;

    m_xBBDVar.WriteToChunkStream(xStream);
}
// match: 0x00C7B560
bool Asura_Any_Expression_BBDVar::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCHUNK_VERSION) {

        return false;
    }

    if (!m_xBBDVar.ReadFromChunkStream(xStream)) {

        return false;
    }

    return true;
}
// match: 0x00C7B740
bool Asura_Any_Expression_BBDVar::GetBBDVarValue(Asura_Any_Type &xValue, const Asura_Any_Expression::Context &xContext) const
{
    const Asura_Blackboard *pxBlackboard = xContext.m_xBlackboardFetcher.GetBlackboard(m_xBBDVar.m_uBlackboardTemplateHashID);
    return pxBlackboard != NULL && pxBlackboard->GetVariable(m_xBBDVar.m_uBlackboardVarHashID, xValue);
}
// match: 0x00C7B870
bool Asura_Any_Expression_BBDVar::SetBBDVarValue(const Asura_Any_Type &xValue, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Blackboard *pxBlackboard = xContext.m_xBlackboardFetcher.GetBlackboard(m_xBBDVar.m_uBlackboardTemplateHashID);
    if (pxBlackboard == NULL) {

        return false;
    }


    Asura_Any_Type xDestinationVar;
    pxBlackboard->GetVariable(m_xBBDVar.m_uBlackboardVarHashID, xDestinationVar);
    if (xDestinationVar.GetType() == Asura_Any_Types::TYPE_INT && xValue.GetType() == Asura_Any_Types::TYPE_FLOAT) {

        Asura_Any_Type xIntValue(static_cast<int>(*xValue.ToPtr<float>()));
        return pxBlackboard->SetVariable(m_xBBDVar.m_uBlackboardVarHashID, xIntValue);
    }
    else {

        return pxBlackboard->SetVariable(m_xBBDVar.m_uBlackboardVarHashID, xValue);
    }
}
// match: 0x00C7BAD0
void Asura_Any_Expression_BBDVar::GetBBDVarRef(Asura_Blackboard_Var_Ref &xBBDVar) const
{
    xBBDVar = m_xBBDVar;
}
// match: 0x00C7BB20
bool Asura_Any_Expression_BBDVar::IsValid(const Asura_Any_Expression::Context &xContext) const
{
    if (!Asura_Any_Expression_Node::IsValid(xContext)) {

        return false;
    }
    return m_xBBDVar.m_uBlackboardVarHashID != 0u;
}


// match: 0x00C7BBA0
void Asura_Any_Expression_BBDVar::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    if (m_xBBDVar.m_uBlackboardVarHashID == 0u) {

        Asura_StringUtil::Copy(szRenderText, "BBD Var...", uBufferSize);
    }
    else {

        Asura_Blackboard *pxBlackboard = xContext.m_xBlackboardFetcher.GetBlackboard(m_xBBDVar.m_uBlackboardTemplateHashID);
        if (pxBlackboard != NULL) {

            const Asura_String *pxName = pxBlackboard->GetVariableName(m_xBBDVar.m_uBlackboardVarHashID);
            if (pxName != NULL) {

                Asura_PrintfToBfr(szRenderText, "%s.%s", uBufferSize, true, pxBlackboard->GetName().GetString(), pxName->GetString());
                return;
            }
        }
        Asura_StringUtil::Copy(szRenderText, "Missing BBD Var", uBufferSize);
    }
}













































































































































































// match: 0x00C7BCF0
bool Asura_Any_Expression_Abs::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type xOperand;
    if (EvaluateOperand(0u, xOperand, xContext)) {

        float fOperand;
        if (ConvertToFloat(&xOperand, &fOperand, 1u)) {

            xResult = fOperand;
            return true;
        }
    }

    return false;
}


// match: 0x00C7BF10
void Asura_Any_Expression_Abs::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "Abs", uBufferSize);
}
























// match: 0x00C7BF80
bool Asura_Any_Expression_Length::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type xOperand;
    EvaluateOperand(0u, xOperand, xContext);

    if (xOperand.GetType() == Asura_Any_Types::TYPE_VECTOR_3) {

        xResult = xOperand.ToPtr<Asura_Vector_3>()->Magnitude();
        return true;
    }
    else {

        return false;
    }
}


// match: 0x00C7C150
void Asura_Any_Expression_Length::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "VectorLength", uBufferSize);
}
























// match: 0x00C7C1C0
bool Asura_Any_Expression_Distance::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (!EvaluateOperand(0u, axOperands[0], xContext) || !EvaluateOperand(1u, axOperands[1], xContext)) {

        return false;
    }


    if (axOperands[0].GetType() == Asura_Any_Types::TYPE_VECTOR_3 && axOperands[1].GetType() == Asura_Any_Types::TYPE_VECTOR_3) {



        const Asura_Vector_3 *const apxVectors[2] = { axOperands[0].ToPtr<Asura_Vector_3>(),

                                                    axOperands[1].ToPtr<Asura_Vector_3>() };

        xResult = (*apxVectors[0] - *apxVectors[1]).Magnitude();
        return true;
    }
    else {

        return false;
    }
}


// match: 0x00C7C3D0
void Asura_Any_Expression_Distance::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "VectorDistance", uBufferSize);
}
























// match: 0x00C7C440
bool Asura_Any_Expression_Angle::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (!EvaluateOperand(0u, axOperands[0], xContext) || !EvaluateOperand(1u, axOperands[1], xContext)) {

        return false;
    }


    if (axOperands[0].GetType() == Asura_Any_Types::TYPE_VECTOR_3 && axOperands[1].GetType() == Asura_Any_Types::TYPE_VECTOR_3) {



        Asura_Vector_3 axVectors[2] = { *axOperands[0].ToPtr<Asura_Vector_3>(),

                                        *axOperands[1].ToPtr<Asura_Vector_3>() };
        axVectors[0].Normalise();
        axVectors[1].Normalise();

        xResult = Asura_Maths::RadToDeg(Asura_Maths::ArcCosine(axVectors[0] * axVectors[1]));
        return true;
    }
    else {

        return false;
    }
}


// match: 0x00C7C720
void Asura_Any_Expression_Angle::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "VectorAngle", uBufferSize);
}
























// match: 0x00C7C790
bool Asura_Any_Expression_NOT::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type xOperand;
    if (!EvaluateOperand(0u, xOperand, xContext)) {

        return false;
    }

    if (xOperand.GetType() == Asura_Any_Types::TYPE_BOOLEAN) {

        xResult = !*xOperand.ToPtr<bool>();
        return true;
    }
    else {

        return false;
    }
}


// match: 0x00C7C8E0
void Asura_Any_Expression_NOT::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "NOT", uBufferSize);
}
























// match: 0x00C7C950
bool Asura_Any_Expression_Random::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (!EvaluateOperand(0u, axOperands[0], xContext) || !EvaluateOperand(1u, axOperands[1], xContext)) {

        return false;
    }

    float afFloatOps[2];
    if (ConvertToFloat(axOperands, afFloatOps, 2u)) {


        xResult = Asura_Random::GetFloat(Asura_Maths::Min(afFloatOps[0], afFloatOps[1]), Asura_Maths::Max(afFloatOps[0], afFloatOps[1]));
        return true;
    }
    else {

        return false;
    }
}


// match: 0x00C7CB50
void Asura_Any_Expression_Random::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "Random", uBufferSize);
}
























// match: 0x00C7CBC0
bool Asura_Any_Expression_Ternary::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    bool bConditionalResult;
    Asura_Any_Type xConditionalOperand;
    if (!EvaluateOperand(0u, xConditionalOperand, xContext) || !xConditionalOperand.CopyTo<bool>(bConditionalResult)) {

        return false;
    }

    if (bConditionalResult) {

        return EvaluateOperand(1u, xResult, xContext);
    }
    else {

        return EvaluateOperand(2u, xResult, xContext);
    }
}


// match: 0x00C7CD50
void Asura_Any_Expression_Ternary::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "Condition", uBufferSize);
}





























































// match: 0x00C7CDC0
bool Asura_Any_Expression_Vector::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[3];


    if (!EvaluateOperand(0u, axOperands[0], xContext) || !EvaluateOperand(1u, axOperands[1], xContext) || !EvaluateOperand(2u, axOperands[2], xContext)) {

        return false;
    }
    float afResults[3];

    if (!ConvertToFloat(axOperands, afResults, 3u)) {

        return false;
    }

    xResult = Asura_Vector_3(afResults[0], afResults[1], afResults[2]);
    return true;
}


// match: 0x00C7CFB0
void Asura_Any_Expression_Vector::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "Vector", uBufferSize);
}
























// match: 0x00C7D020
bool Asura_Any_Expression_Normalise::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Vector_3 xVector;
    if (!EvaluateOperand(0u, xResult, xContext) || !xResult.CopyTo<Asura_Vector_3>(xVector)) {

        return false;
    }

    xVector.Normalise();
    xResult = xVector;
    return true;
}


// match: 0x00C7D110
void Asura_Any_Expression_Normalise::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "VectorNormalise", uBufferSize);
}
























// match: 0x00C7D180
bool Asura_Any_Expression_Add::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (!EvaluateOperand(0u, axOperands[0], xContext) || !EvaluateOperand(1u, axOperands[1], xContext)) {

        return false;
    }


    if (axOperands[0].GetType() == Asura_Any_Types::TYPE_VECTOR_3) {

        if (axOperands[1].GetType() == Asura_Any_Types::TYPE_VECTOR_3) {



            const Asura_Vector_3 *const apxVectors[2] = { axOperands[0].ToPtr<Asura_Vector_3>(),

                                                    axOperands[1].ToPtr<Asura_Vector_3>() };

            xResult = *apxVectors[0] + *apxVectors[1];
            return true;
        }
        else {


            return false;
        }
    }
    else if (axOperands[1].GetType() == Asura_Any_Types::TYPE_VECTOR_3) {

        return false;
    }
    else {


        float afFloatOps[2];
        if (ConvertToFloat(axOperands, afFloatOps, 2u)) {
            xResult = afFloatOps[0] + afFloatOps[1];

            return true;
        }
        else {

            return false;
        }
    }
}


// match: 0x00C7D480
void Asura_Any_Expression_Add::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "+", uBufferSize);
}
































































// match: 0x00C7D4F0
bool Asura_Any_Expression_Subtract::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (!EvaluateOperand(0u, axOperands[0], xContext) || !EvaluateOperand(1u, axOperands[1], xContext)) {

        return false;
    }


    if (axOperands[0].GetType() == Asura_Any_Types::TYPE_VECTOR_3) {

        if (axOperands[1].GetType() == Asura_Any_Types::TYPE_VECTOR_3) {



            const Asura_Vector_3 *apxVectors[2] = { axOperands[0].ToPtr<Asura_Vector_3>(),

                                                    axOperands[1].ToPtr<Asura_Vector_3>() };

            xResult = *apxVectors[0] - *apxVectors[1];
            return true;
        }
        else {


            return false;
        }
    }
    else if (axOperands[1].GetType() == Asura_Any_Types::TYPE_VECTOR_3) {

        return false;
    }
    else {


        float afFloatOps[2];
        if (ConvertToFloat(axOperands, afFloatOps, 2u)) {
            xResult = afFloatOps[0] - afFloatOps[1];

            return true;
        }
        else {

            return false;
        }
    }
}


// match: 0x00C7D7F0
void Asura_Any_Expression_Subtract::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "-", uBufferSize);
}
































































// match: 0x00C7D860
bool Asura_Any_Expression_Multiply::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (!EvaluateOperand(0u, axOperands[0], xContext) || !EvaluateOperand(1u, axOperands[1], xContext)) {

        return false;
    }

    const int aiOperandTypes[2] = { axOperands[0].GetType(), axOperands[1].GetType() };
    if (aiOperandTypes[0] == Asura_Any_Types::TYPE_VECTOR_3) {

        if (aiOperandTypes[1] == Asura_Any_Types::TYPE_VECTOR_3) {




            const Asura_Vector_3 *const apxVectorOps[2] = { axOperands[0].ToPtr<Asura_Vector_3>(),

                                                          axOperands[1].ToPtr<Asura_Vector_3>() };

            xResult = *apxVectorOps[0] * *apxVectorOps[1];
        }
        else {


            const Asura_Vector_3 *const pxVectorOp0 = axOperands[0].ToPtr<Asura_Vector_3>();
            float fFloatOp1;

            if (!ConvertToFloat(&axOperands[1], &fFloatOp1, 1u)) {

                return false;
            }

            xResult = *pxVectorOp0 * fFloatOp1;
        }
    }
    else if (aiOperandTypes[1] == Asura_Any_Types::TYPE_VECTOR_3) {



        float fFloatOp0;
        if (!ConvertToFloat(&axOperands[0], &fFloatOp0, 1u)) {
            return false;
        }

        const Asura_Vector_3 *const pxVectorOp1 = axOperands[1].ToPtr<Asura_Vector_3>();


        xResult = *pxVectorOp1 * fFloatOp0;
    }
    else {



        float afFloatOps[2];
        if (!ConvertToFloat(axOperands, afFloatOps, 2u)) {
            return false;
        }

        xResult = afFloatOps[0] * afFloatOps[1];
    }

    return true;
}


// match: 0x00C7DC20
void Asura_Any_Expression_Multiply::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "*", uBufferSize);
}

































































































// match: 0x00C7DC90
bool Asura_Any_Expression_Divide::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (!EvaluateOperand(0u, axOperands[0], xContext) || !EvaluateOperand(1u, axOperands[1], xContext)) {

        return false;
    }

    const int aiOperandTypes[2] = { axOperands[0].GetType(), axOperands[1].GetType() };
    if (aiOperandTypes[0] == Asura_Any_Types::TYPE_VECTOR_3) {


        if (aiOperandTypes[1] == Asura_Any_Types::TYPE_VECTOR_3) {


            return false;
        }
        else {


            const Asura_Vector_3 *const pxVectorOp0 = axOperands[0].ToPtr<Asura_Vector_3>();
            float fFloatOp1;

            if (!ConvertToFloat(&axOperands[1], &fFloatOp1, 1u)) {

                return false;
            }

            if (fFloatOp1 == 0.0f) {

                return false;
            }

            xResult = *pxVectorOp0 / fFloatOp1;
        }
    }
    else if (aiOperandTypes[1] == Asura_Any_Types::TYPE_VECTOR_3) {


        return false;
    }
    else {



        float afFloatOps[2];
        if (!ConvertToFloat(axOperands, afFloatOps, 2u)) {
            return false;
        }

        if (afFloatOps[1] == 0.0f) {

            return false;
        }

        xResult = afFloatOps[0] / afFloatOps[1];
    }

    return true;
}


// match: 0x00C7E030
void Asura_Any_Expression_Divide::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "/", uBufferSize);
}






















































// match: 0x00C7E0A0
bool Asura_Any_Expression_AND::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (!EvaluateOperand(0u, axOperands[0], xContext) || !EvaluateOperand(1u, axOperands[1], xContext)) {

        return false;
    }


    if (axOperands[0].GetType() != Asura_Any_Types::TYPE_BOOLEAN || axOperands[1].GetType() != Asura_Any_Types::TYPE_BOOLEAN) {

        return false;
    }

    xResult = *axOperands[0].ToPtr<bool>() && *axOperands[1].ToPtr<bool>();

    return true;
}


// match: 0x00C7E280
void Asura_Any_Expression_AND::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "AND", uBufferSize);
}























// match: 0x00C7E2F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Any_Expression_OR::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (!EvaluateOperand(0u, axOperands[0], xContext) || !EvaluateOperand(1u, axOperands[1], xContext)) {

        return false;
    }


    if (axOperands[0].GetType() != Asura_Any_Types::TYPE_BOOLEAN || axOperands[1].GetType() != Asura_Any_Types::TYPE_BOOLEAN) {

        return false;
    }

    xResult = *axOperands[0].ToPtr<bool>() || *axOperands[1].ToPtr<bool>();

    return true;
}


// match: 0x00C7E4D0
void Asura_Any_Expression_OR::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "OR", uBufferSize);
}
























// match: 0x00C7E540
bool Asura_Any_Expression_Equivalence::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (EvaluateOperand(0u, axOperands[0], xContext) && EvaluateOperand(1u, axOperands[1], xContext)) {

        xResult = axOperands[0] == axOperands[1];
        return true;
    }

    return false;
}


// match: 0x00C7E740
void Asura_Any_Expression_Equivalence::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "==", uBufferSize);
}































// match: 0x00C7E7B0
bool Asura_Any_Expression_Inequivalence::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (EvaluateOperand(0u, axOperands[0], xContext) && EvaluateOperand(1u, axOperands[1], xContext)) {

        xResult = !(axOperands[0] == axOperands[1]);
        return true;
    }

    return false;
}


// match: 0x00C7E910
void Asura_Any_Expression_Inequivalence::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "!=", uBufferSize);
}































// match: 0x00C7E980
bool Asura_Any_Expression_GreaterThan::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (EvaluateOperand(0u, axOperands[0], xContext) && EvaluateOperand(1u, axOperands[1], xContext)) {

        float afOperands[2];
        if (ConvertToFloat(axOperands, afOperands, 2u)) {

            xResult = afOperands[0] > afOperands[1];
            return true;
        }
    }

    return false;
}


// match: 0x00C7EB30
void Asura_Any_Expression_GreaterThan::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, ">", uBufferSize);
}
























// match: 0x00C7EBA0
bool Asura_Any_Expression_GreaterThanEquals::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (EvaluateOperand(0u, axOperands[0], xContext) && EvaluateOperand(1u, axOperands[1], xContext)) {

        float afOperands[2];
        if (ConvertToFloat(axOperands, afOperands, 2u)) {

            xResult = afOperands[0] >= afOperands[1];
            return true;
        }
    }

    return false;
}


// match: 0x00C7ED50
void Asura_Any_Expression_GreaterThanEquals::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, ">=", uBufferSize);
}
























// match: 0x00C7EDC0
bool Asura_Any_Expression_LessThan::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (EvaluateOperand(0u, axOperands[0], xContext) && EvaluateOperand(1u, axOperands[1], xContext)) {

        float afOperands[2];
        if (ConvertToFloat(axOperands, afOperands, 2u)) {

            xResult = afOperands[0] < afOperands[1];
            return true;
        }
    }

    return false;
}


// match: 0x00C7EF70
void Asura_Any_Expression_LessThan::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "<", uBufferSize);
}
























// match: 0x00C7EFE0
bool Asura_Any_Expression_LessThanEquals::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Type axOperands[2];
    if (EvaluateOperand(0u, axOperands[0], xContext) && EvaluateOperand(1u, axOperands[1], xContext)) {

        float afOperands[2];
        if (ConvertToFloat(axOperands, afOperands, 2u)) {

            xResult = afOperands[0] <= afOperands[1];
            return true;
        }
    }

    return false;
}


// match: 0x00C7F190
void Asura_Any_Expression_LessThanEquals::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "<=", uBufferSize);
}

























// match: 0x00C7F200
bool Asura_Any_Expression_Assign::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{



    Asura_Any_Type xOperand2;
    if (!EvaluateOperand(1u, xOperand2, xContext)) {

        return false;
    }


    const Asura_Any_Expression_Node *pxOperand1 = GetOperand(0u);
    if (pxOperand1 == NULL) {

        return false;
    }

    if (pxOperand1->GetTypeHash() == uEXPRESSION_TYPE_BBDVAR) {

        const Asura_Any_Expression_BBDVar *pxBBDVarElement = static_cast<const Asura_Any_Expression_BBDVar *>(pxOperand1);
        return pxBBDVarElement->SetBBDVarValue(xOperand2, xContext);
    }
    else if (pxOperand1->GetTypeHash() == uEXPRESSION_TYPE_PROPERTY) {

        const Asura_Any_Expression_Property *pxPropElement = static_cast<const Asura_Any_Expression_Property *>(pxOperand1);
        return pxPropElement->SetPropertyValue(xOperand2, xContext);
    }

    return false;
}


// match: 0x00C7F3E0
void Asura_Any_Expression_Assign::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "=", uBufferSize);
}

































// match: 0x00C7F450
Asura_Any_Expression_Blank::Asura_Any_Expression_Blank()
{
}
// match: 0x00C7F780
bool Asura_Any_Expression_Blank::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{

    return false;
}


// match: 0x00C7F7C0
void Asura_Any_Expression_Blank::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "...", uBufferSize);
}



















































// match: 0x00C7F830
Asura_Any_Expression_Property::Asura_Any_Expression_Property()
    : m_uPropertySource(ENTITY_INSTANCE), m_uInstanceGuid(ASURA_GUID_UNREGISTERED) {
    for (unsigned int u = 0; u < uMAX_PROPERTIES; u++) {

        m_auPropertyHashID[u] = 0u;
        m_aePropertyType[u] = Asura_Any_Types::TYPE_NONE;
    }





}
// match: 0x00C7FA80
bool Asura_Any_Expression_Property::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    switch (m_uPropertySource) {
        case BBD_VAR: {


            const Asura_Blackboard *pxBlackboard = xContext.m_xBlackboardFetcher.GetBlackboard(m_xBBDVarRef.m_uBlackboardTemplateHashID);
            if (pxBlackboard == NULL) return false;

            Asura_Any_Type xObject;
            Asura_GuidAndUserData xGnUD;
            if (!pxBlackboard->GetVariable(m_xBBDVarRef.m_uBlackboardVarHashID, xObject) || !xObject.CopyTo<Asura_GuidAndUserData>(xGnUD)) {

                return false;
            }

            const Asura_Entity_Server *pxServerEntity = Asura_Entity_Server::FindEntity(xGnUD.m_uGuid, true);
            if (pxServerEntity == NULL || !pxServerEntity->GetProperty(m_auPropertyHashID[0], xResult, Asura_Any_Type::s_xEmpty)) {

                return false;
            }
            return GetProperty(1u, xResult, Asura_Any_Type::s_xEmpty);
        }


        case ENTITY_INSTANCE: {

            const bool bIsPlayerGuid = m_uInstanceGuid >= ASURA_GUID_CLIENT_START && m_uInstanceGuid <= ASURA_GUID_CLIENT_END;
            const bool bIsServerGuid = m_uInstanceGuid == ASURA_GUID_SERVER;
            if (bIsPlayerGuid || bIsServerGuid) {

                if (!Asura_Property_Interface::GetProperty(m_uInstanceGuid, m_auPropertyHashID[0], xResult, Asura_Any_Type::s_xEmpty)) {

                    return false;
                }
            }
            else {

                Asura_Entity_Server *pxServerEntity = Asura_Entity_Server::FindEntity(m_uInstanceGuid, true);
                if (pxServerEntity == NULL || !pxServerEntity->GetProperty(m_auPropertyHashID[0], xResult, Asura_Any_Type::s_xEmpty)) {

                    return false;
                }
            }
            return GetProperty(1u, xResult, Asura_Any_Type::s_xEmpty);
        }

        case OWNER: {

            Asura_Entity_Server *pxServerEntity = Asura_Entity_Server::FindEntity(xContext.m_uOwnerGuid, true);
            if (pxServerEntity == NULL || !pxServerEntity->GetProperty(m_auPropertyHashID[0], xResult, Asura_Any_Type::s_xEmpty)) {

                return false;
            }
            return GetProperty(1u, xResult, Asura_Any_Type::s_xEmpty);
        }

        case GAME_SERVER:

            if (!Asura_Property_Interface::GetProperty(ASURA_GUID_SERVER, m_auPropertyHashID[0], xResult, Asura_Any_Type::s_xEmpty)) {

                return false;
            }
            return GetProperty(1u, xResult, Asura_Any_Type::s_xEmpty);


        case PLAYER:

            if (!Asura_Property_Interface::GetProperty(ASURA_GUID_PLAYER, m_auPropertyHashID[0], xResult, Asura_Any_Type::s_xEmpty)) {

                return false;
            }
            return GetProperty(1u, xResult, Asura_Any_Type::s_xEmpty);


        default:
            return false;
    }
}

// match: 0x00C7FF30
bool Asura_Any_Expression_Property::SetPropertyValue(const Asura_Any_Type &xValue, const Asura_Any_Expression::Context &xContext) const {

    Asura_Any_Type xConvertedValue;
    if (m_aePropertyType[0] == Asura_Any_Types::TYPE_INT && xValue.GetType() == Asura_Any_Types::TYPE_FLOAT) {

        xConvertedValue = static_cast<int>(*xValue.ToPtr<float>());
    }
    else {

        xConvertedValue = xValue;
    }

    switch (m_uPropertySource) {
        case BBD_VAR: {


            const Asura_Blackboard *pxBlackboard = xContext.m_xBlackboardFetcher.GetBlackboard(m_xBBDVarRef.m_uBlackboardTemplateHashID);
            if (pxBlackboard == NULL) return false;

            Asura_Any_Type xObject;
            Asura_GuidAndUserData xGnUD;
            if (!pxBlackboard->GetVariable(m_xBBDVarRef.m_uBlackboardVarHashID, xObject) || !xObject.CopyTo<Asura_GuidAndUserData>(xGnUD)) {

                return false;
            }

            return SetProperty(0u, xGnUD, xConvertedValue, Asura_Any_Type::s_xEmpty);
        }


        case ENTITY_INSTANCE: {

            const bool bIsPlayerGuid = m_uInstanceGuid >= ASURA_GUID_CLIENT_START && m_uInstanceGuid <= ASURA_GUID_CLIENT_END;
            const bool bIsServerGuid = m_uInstanceGuid == ASURA_GUID_SERVER;
            if (bIsPlayerGuid || bIsServerGuid) {

                return SetPropertyValueFromSpecialGuid(m_uInstanceGuid, xConvertedValue, xContext);
            }
            else {

                Asura_GuidAndUserData xGnUD(m_uInstanceGuid);
                return SetProperty(0u, xGnUD, xConvertedValue, Asura_Any_Type::s_xEmpty);
            }
        }

        case OWNER: {

            Asura_GuidAndUserData xGnUD(xContext.m_uOwnerGuid);
            return SetProperty(0u, xGnUD, xConvertedValue, Asura_Any_Type::s_xEmpty);
        }

        case GAME_SERVER:

            return SetPropertyValueFromSpecialGuid(ASURA_GUID_SERVER, xConvertedValue, xContext);


        case PLAYER:

            return SetPropertyValueFromSpecialGuid(ASURA_GUID_PLAYER, xConvertedValue, xContext);


        default:
            return false;
    }
}
// match: 0x00C803F0
bool Asura_Any_Expression_Property::IsValid(const Asura_Any_Expression::Context &xContext) const
{
    if (!m_auPropertyHashID) {

        return false;
    }

    switch (m_uPropertySource) {

        case BBD_VAR:
            return m_xBBDVarRef.IsSet();

        case ENTITY_INSTANCE:
            return m_uInstanceGuid != ASURA_GUID_UNREGISTERED;


        case OWNER:
            return true;


        case GAME_SERVER:
        case PLAYER:
            return true;

        default:
            return false;
    }
}
// match: 0x00C80620
void Asura_Any_Expression_Property::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    xStream << uMAX_PROPERTIES;

    xStream << m_uPropertySource;

    for (unsigned int u = 0; u < uMAX_PROPERTIES; u++) {

        xStream << m_auPropertyHashID[u];
    }

    xStream << m_uInstanceGuid;
    m_xBBDVarRef.WriteToChunkStream(xStream);

    for (unsigned int u = 0; u < uMAX_PROPERTIES; u++) {

        xStream << m_aePropertyType[u];
    }

    for (unsigned int u = 0; u < uMAX_PROPERTIES; u++) {




        xStream << Asura_String("");

    }




    xStream << static_cast<unsigned short>(0);
}

// match: 0x00C80790
bool Asura_Any_Expression_Property::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        return false;
    }

    unsigned int uMaxProperties = 1u;
    xReadHelper.Read<unsigned int>(1u, uMaxProperties);

    xReadHelper.Read(0u, m_uPropertySource);
    for (unsigned int u = 0; u < uMaxProperties; u++) {

        xReadHelper.Read(0u, m_auPropertyHashID[u]);
    }
    xReadHelper.Read(0u, m_uInstanceGuid);
    m_xBBDVarRef.ReadFromChunkStream(xStream);

    for (unsigned int u = 0; u < uMaxProperties; u++) {

        int iTemp;
        xReadHelper.Read<int>(0u, iTemp);
        m_aePropertyType[u] = static_cast<Asura_Any_Types::Type>(iTemp);
    }

    for (unsigned int u = 0; u < uMaxProperties; u++) {






        xReadHelper.SkipString(0u);
    }





    xReadHelper.Skip(2u, 2u);


    return true;
}


// match: 0x00C809A0
bool Asura_Any_Expression_Property::GetProperty(const unsigned int uPropertyIndex, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (uPropertyIndex == uMAX_PROPERTIES || m_auPropertyHashID[uPropertyIndex] == 0u) {


        return true;
    }


    Asura_GuidAndUserData xGnUD;
    if (xValue.CopyTo<Asura_GuidAndUserData>(xGnUD)) {

        const Asura_Entity_Server *pxServerEntity = Asura_Entity_Server::FindEntity(xGnUD.m_uGuid, true);
        if (pxServerEntity != NULL && pxServerEntity->GetProperty(m_auPropertyHashID[uPropertyIndex], xValue, xAdditionalData)) {

            return GetProperty(uPropertyIndex + 1, xValue, xAdditionalData);
        }
    }

    return false;
}


// match: 0x00C80AE0
bool Asura_Any_Expression_Property::SetPropertyValueFromSpecialGuid(const unsigned int uGuid, const Asura_Any_Type &xValue, const Asura_Any_Expression::Context &xContext) const
{
    if (uMAX_PROPERTIES > 1 && m_auPropertyHashID[1] != 0u) {



        Asura_Any_Type xIntermediateProperty;
        Asura_GuidAndUserData xGnUD;
        if (Asura_Property_Interface::GetProperty(uGuid, m_auPropertyHashID[0], xIntermediateProperty, Asura_Any_Type::s_xEmpty) && xIntermediateProperty.CopyTo<Asura_GuidAndUserData>(xGnUD)) {


            return SetProperty(1u, xGnUD, xValue, Asura_Any_Type::s_xEmpty);
        }
    }
    else {


        return Asura_Property_Interface::SetProperty(uGuid, m_auPropertyHashID[0], xValue, Asura_Any_Type::s_xEmpty);
    }

    return false;
}



// match: 0x00C80C70
bool Asura_Any_Expression_Property::SetProperty(const unsigned int uPropertyIndex, const Asura_GuidAndUserData &xGAndUD, const Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    Asura_Entity_Server *pxServerEntity = Asura_Entity_Server::FindEntity(xGAndUD.m_uGuid, true);
    if (pxServerEntity == NULL) {

        return false;
    }

    const unsigned int uNextPropertyIndex = uPropertyIndex + 1;
    if (uNextPropertyIndex < uMAX_PROPERTIES && m_auPropertyHashID[uNextPropertyIndex] != 0u) {



        Asura_Any_Type xNextIntermediateProperty;
        Asura_GuidAndUserData xNextGAndUD;

        if (pxServerEntity->GetProperty(m_auPropertyHashID[uPropertyIndex], xNextIntermediateProperty, Asura_Any_Type::s_xEmpty) && xNextIntermediateProperty.CopyTo<Asura_GuidAndUserData>(xNextGAndUD)) {

            return SetProperty(uNextPropertyIndex, xNextGAndUD, xValue, Asura_Any_Type::s_xEmpty);
        }
    }
    else {


        return pxServerEntity->SetProperty(m_auPropertyHashID[uPropertyIndex], xValue, Asura_Any_Type::s_xEmpty);
    }

    return false;
}

















































































































































































































































































































































































































































































































































































































































































































































































































































































// match: 0x00C80E70
void Asura_Any_Expression_Property::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "Property...", uBufferSize);
}































// match: 0x00C80EE0
Asura_Any_Expression_BPParam::Asura_Any_Expression_BPParam()
{



}
// match: 0x00C81130
bool Asura_Any_Expression_BPParam::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    const Asura_Entity_Server *pxServerEntity = Asura_Entity_Server::FindEntity(xContext.m_uOwnerGuid, true);
    if (pxServerEntity != NULL) {


        return pxServerEntity->GetProperty(ASURA_ENT_PROP_BP_PARAM, xResult, m_xBPParamRef);
    }
    else {



        const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(m_xBPParamRef.m_uBPTypeHashID, m_xBPParamRef.m_uBPHashID);
        if (pxBlueprint != NULL) {

            Asura_Value xValue;
            if (pxBlueprint->GetParameterValueByHashID(m_xBPParamRef.m_uBPParamHashID, xValue)) {

                return xValue.ConvertToAnyType(xResult);
            }
        }
    }

    return false;
}
// match: 0x00C812C0
bool Asura_Any_Expression_BPParam::IsValid(const Asura_Any_Expression::Context &xContext) const
{
    return m_xBPParamRef.IsSet();
}
// match: 0x00C813A0
void Asura_Any_Expression_BPParam::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCHUNK_VERSION;

    xStream << m_xBPParamRef.m_uBPTypeHashID;
    xStream << m_xBPParamRef.m_uBPHashID;
    xStream << m_xBPParamRef.m_uBPParamHashID;




    xStream << 0;
}

// match: 0x00C81440
bool Asura_Any_Expression_BPParam::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > uCHUNK_VERSION) {

        return false;
    }

    xStream >> m_xBPParamRef.m_uBPTypeHashID;
    xStream >> m_xBPParamRef.m_uBPHashID;
    xStream >> m_xBPParamRef.m_uBPParamHashID;






    xStream.Skip(4u);


    return true;
}








































































































































































































































































































































































































// match: 0x00C81540
void Asura_Any_Expression_BPParam::GetRenderText(char *szRenderText, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    Asura_StringUtil::Copy(szRenderText, "BP Param...", uBufferSize);
}
