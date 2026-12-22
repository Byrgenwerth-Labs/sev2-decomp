#include "Core/Asura_Any_Expression.h"
#include "Blackboard/Asura_Blackboard.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Expression_Elements.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_String.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Rendering/Asura_Colour.h"












































// match: 0x00C72540
Asura_Any_Expression::Asura_Any_Expression()
{
    m_pxExpressionTree = NULL;




}

// match: 0x00C72590
Asura_Any_Expression::Asura_Any_Expression(const Asura_Any_Expression &xOther)
{
    m_pxExpressionTree = NULL;



    *this = xOther;
}

// match: 0x00C72600
Asura_Any_Expression::~Asura_Any_Expression()
{



    delete m_pxExpressionTree;
}

// match: 0x00C726B0
void Asura_Any_Expression::Reset()
{
    if (m_pxExpressionTree != NULL)
    {
        delete m_pxExpressionTree;
        m_pxExpressionTree = NULL;
    }





}
// match: 0x00C72770
void Asura_Any_Expression::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCHUNK_VERSION;

    xStream << (m_pxExpressionTree != NULL);

    if (m_pxExpressionTree != NULL)
    {
        WriteTreeToStream(m_pxExpressionTree, xStream);
    }





    xStream << 0;

}
// match: 0x00C72810
bool Asura_Any_Expression::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCHUNK_VERSION)
    {
        ASURA_ASSERT(false, "Unknown expression chunk version (need new code?)");
        return false;
    }

    if (m_pxExpressionTree != NULL)
    {
        delete m_pxExpressionTree;
        m_pxExpressionTree = NULL;
    }


    bool bHasTree;
    xStream >> bHasTree;

    if (bHasTree)
    {
        m_pxExpressionTree = CreateTreeFromStream(xStream);
    }






    xStream.Skip(sizeof(int));


    return true;
}
// match: 0x00C72A00
Asura_Any_Expression &Asura_Any_Expression::operator=(const Asura_Any_Expression &xOther)
{

    Asura_Chunk_Dummy_Stream xDummyStream;
    xOther.WriteToChunkStream(xDummyStream);

    Asura_Chunk_Memory_Stream xStream(xDummyStream.GetPosition(), true);




    xOther.WriteToChunkStream(xStream);
    xStream.SetPosition(0);
    ReadFromChunkStream(xStream);





    return *this;
}

// match: 0x00C72F10
bool Asura_Any_Expression::IsEmpty() const
{
    return m_pxExpressionTree == NULL;
}

// match: 0x00C72F60
bool Asura_Any_Expression::IsValid(const Asura_Any_Expression::Context &xContext) const
{
    return m_pxExpressionTree != NULL && m_pxExpressionTree->IsValid(xContext);
}

// match: 0x00C73010
void Asura_Any_Expression::WriteTreeToStream(Asura_Any_Expression_Node *pxExpression, Asura_Chunk_Stream &xStream)
{
    if (pxExpression == NULL)
    {
        return;
    }



    xStream << pxExpression->GetTypeHash();

    pxExpression->WriteToChunkStream(xStream);

    xStream << pxExpression->GetNumOperands();

    for (unsigned int uChild = 0; uChild < pxExpression->GetNumOperands(); ++uChild)
    {
        Asura_Any_Expression_Node *pxChild = pxExpression->GetOperand(uChild);
        ASURA_ASSERT(pxChild, "Expected operand in expression");

        WriteTreeToStream(pxChild, xStream);
    }
}

// match: 0x00C73190
Asura_Any_Expression_Node *Asura_Any_Expression::CreateTreeFromStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uTypeHash;
    xStream >> uTypeHash;

    Asura_Any_Expression_Node *pxExpression = CreateTreeNode(uTypeHash);
    pxExpression->ReadFromChunkStream(xStream);

    unsigned int uNumChildren;
    xStream >> uNumChildren;

    while (uNumChildren != 0)
    {
        Asura_Any_Expression_Node *pxChild = CreateTreeFromStream(xStream);
        pxExpression->LinkChild(*pxChild);

        --uNumChildren;
    }

    return pxExpression;
}

// match: 0x00C732C0
Asura_Any_Expression_Node *Asura_Any_Expression::CreateTreeNode(unsigned int uType)
{
    Asura_Any_Expression_Node *pxNewNode = NULL;

    switch (uType)
    {

    case uEXPRESSION_TYPE_ABS: pxNewNode = new Asura_Any_Expression_Abs; break;
    case uEXPRESSION_TYPE_ANGLE: pxNewNode = new Asura_Any_Expression_Angle; break;
    case uEXPRESSION_TYPE_DISTANCE: pxNewNode = new Asura_Any_Expression_Distance; break;
    case uEXPRESSION_TYPE_LENGTH: pxNewNode = new Asura_Any_Expression_Length; break;
    case uEXPRESSION_TYPE_NORMALISE: pxNewNode = new Asura_Any_Expression_Normalise; break;
    case uEXPRESSION_TYPE_NOT: pxNewNode = new Asura_Any_Expression_NOT; break;
    case uEXPRESSION_TYPE_RANDOM: pxNewNode = new Asura_Any_Expression_Random; break;
    case uEXPRESSION_TYPE_TERNARY: pxNewNode = new Asura_Any_Expression_Ternary; break;
    case uEXPRESSION_TYPE_VECTOR: pxNewNode = new Asura_Any_Expression_Vector; break;


    case uEXPRESSION_TYPE_ADD: pxNewNode = new Asura_Any_Expression_Add; break;
    case uEXPRESSION_TYPE_AND: pxNewNode = new Asura_Any_Expression_AND; break;
    case uEXPRESSION_TYPE_DIVIDE: pxNewNode = new Asura_Any_Expression_Divide; break;
    case uEXPRESSION_TYPE_MULTIPLY: pxNewNode = new Asura_Any_Expression_Multiply; break;
    case uEXPRESSION_TYPE_OR: pxNewNode = new Asura_Any_Expression_OR; break;
    case uEXPRESSION_TYPE_SUBTRACT: pxNewNode = new Asura_Any_Expression_Subtract; break;


    case uEXPRESSION_TYPE_EQUIVALENCE: pxNewNode = new Asura_Any_Expression_Equivalence; break;
    case uEXPRESSION_TYPE_GREATERTHAN: pxNewNode = new Asura_Any_Expression_GreaterThan; break;
    case uEXPRESSION_TYPE_GREATERTHANEQUALS: pxNewNode = new Asura_Any_Expression_GreaterThanEquals; break;
    case uEXPRESSION_TYPE_INEQUIVALENCE: pxNewNode = new Asura_Any_Expression_Inequivalence; break;
    case uEXPRESSION_TYPE_LESSTHAN: pxNewNode = new Asura_Any_Expression_LessThan; break;
    case uEXPRESSION_TYPE_LESSTHANEQUALS: pxNewNode = new Asura_Any_Expression_LessThanEquals; break;


    case uEXPRESSION_TYPE_ASSIGN: pxNewNode = new Asura_Any_Expression_Assign; break;
    case uEXPRESSION_TYPE_BBDVAR: pxNewNode = new Asura_Any_Expression_BBDVar; break;
    case uEXPRESSION_TYPE_BPPARAM: pxNewNode = new Asura_Any_Expression_BPParam; break;
    case uEXPRESSION_TYPE_BLANK: pxNewNode = new Asura_Any_Expression_Blank; break;
    case uEXPRESSION_TYPE_CONSTANT: pxNewNode = new Asura_Any_Expression_Constant; break;
    case uEXPRESSION_TYPE_PROPERTY: pxNewNode = new Asura_Any_Expression_Property; break;

    default:
    {
        ASURA_ASSERTF(false, "CreateTreeNode - unhandled type (%u)", uType);
    }


    }
    return pxNewNode;
}

// match: 0x00C787A0
bool Asura_Any_Expression::Evaluate(Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    return m_pxExpressionTree != NULL && m_pxExpressionTree->Evaluate(xResult, xContext);
}


// match: 0x00C78850
void Asura_Any_Expression::GetExpressionString(char *szBuffer, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext) const
{
    if (szBuffer == NULL)
    {
        return;
    }

    szBuffer[0] = '\0';
    if (m_pxExpressionTree != NULL)
    {
        GetExpressionString_Internal(m_pxExpressionTree, szBuffer, uBufferSize, xContext);
    }
    else
    {
        Asura_StringUtil::Copy(szBuffer, "*unset*", uBufferSize);
    }
}
// match: 0x00C788F0
void Asura_Any_Expression::GetExpressionString_Internal(Asura_Any_Expression_Node *pxExpressionTree, char *szBuffer, unsigned int uBufferSize, const Asura_Any_Expression::Context &xContext)
{


    Asura_Any_Expression_Walker xWalker(pxExpressionTree, Asura_Any_Expression_Walker::EXPRESSION_WALK_READ_ORDER);

    while (!xWalker.IsDone())
    {
        Asura_Any_Expression_Node *pxCurrent = xWalker.GetCurrent(false);
        char szSubString[128];

        pxCurrent->GetRenderText(szSubString, 128, xContext);

        Asura_PrintfToBfr(szBuffer, "%s %s", uBufferSize, true, szBuffer, szSubString);

        if (pxCurrent->IsFunction())
        {

            Asura_PrintfToBfr(szBuffer, "%s(", uBufferSize, true, szBuffer);


            for (unsigned int uOp = 0; uOp < pxCurrent->GetNumOperands(); ++uOp)
            {
                char szSubString2[128];
                szSubString2[0] = '\0';
                GetExpressionString_Internal(pxCurrent->GetOperand(uOp), szSubString2, 128, xContext);

                if (uOp > 0)
                {
                    Asura_PrintfToBfr(szBuffer, "%s,%s", uBufferSize, true, szBuffer, szSubString2);
                }
                else
                {
                    Asura_PrintfToBfr(szBuffer, "%s %s", uBufferSize, true, szBuffer, szSubString2);
                }
            }


            Asura_PrintfToBfr(szBuffer, "%s)", uBufferSize, true, szBuffer);

            xWalker.Next_SkipChildren();
        }
        else
        {
            xWalker.Next();
        }
    }
}


















































































































































































































































































































































































// match: 0x00C78BE0
Asura_Any_Expression_Node::Asura_Any_Expression_Node()
{
    m_pxParentExpr = NULL;
    m_pxChildExpr = NULL;
    m_pxSiblingExpr = NULL;






}
// match: 0x00C78CC0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_Any_Expression_Node::~Asura_Any_Expression_Node() {

    Unlink();


    Asura_Any_Expression_Node *pxNextChild = m_pxChildExpr;
    while (pxNextChild != NULL)
    {
        Asura_Any_Expression_Node *pxToDelete = pxNextChild;
        pxNextChild = pxNextChild->m_pxSiblingExpr;
        delete pxToDelete;
    }
}

// match: 0x00C78DB0
bool Asura_Any_Expression_Node::EvaluateOperand(unsigned int uOperand, Asura_Any_Type &xResult, const Asura_Any_Expression::Context &xContext) const
{
    ASURA_ASSERT(uOperand <= GetNumOperands(), "Invalid operand");
    ASURA_ASSERT(m_pxChildExpr, "No children");

    Asura_Any_Expression_Node *pxChild = m_pxChildExpr;
    while (uOperand != 0 && pxChild != NULL)
    {
        --uOperand;
        pxChild = pxChild->m_pxSiblingExpr;
    }

    if (pxChild != NULL)
    {
        return pxChild->Evaluate(xResult, xContext);
    }
    else
    {
        return false;
    }
}
// match: 0x00C78F40
const Asura_Any_Expression_Node *Asura_Any_Expression_Node::GetOperand(unsigned int uOperand) const
{
    Asura_Any_Expression_Node *pxChild = m_pxChildExpr;
    while (uOperand != 0 && pxChild != NULL)
    {
        --uOperand;
        pxChild = pxChild->m_pxSiblingExpr;
    }

    return pxChild;
}
// match: 0x00C78FB0
Asura_Any_Expression_Node *Asura_Any_Expression_Node::GetOperand(unsigned int uOperand)
{
    Asura_Any_Expression_Node *pxChild = m_pxChildExpr;
    while (uOperand != 0 && pxChild != NULL)
    {
        --uOperand;
        pxChild = pxChild->m_pxSiblingExpr;
    }

    return pxChild;
}

// match: 0x00C79020
unsigned int Asura_Any_Expression_Node::GetNumOperands() const
{
    return 0;
}
// match: 0x00C79060
void Asura_Any_Expression_Node::Unlink()
{
    if (m_pxParentExpr != NULL)
    {
        m_pxParentExpr->UnlinkChild(*this);
    }
}
// match: 0x00C790D0
void Asura_Any_Expression_Node::LinkSibling(Asura_Any_Expression_Node &xSibling)
{
    if (m_pxSiblingExpr != NULL)
    {
        m_pxSiblingExpr->LinkSibling(xSibling);
    }
    else
    {
        m_pxSiblingExpr = &xSibling;
    }
}
// match: 0x00C79150
void Asura_Any_Expression_Node::UnlinkSibling(Asura_Any_Expression_Node &xSibling)
{
    if (m_pxSiblingExpr == &xSibling)
    {
        m_pxSiblingExpr = xSibling.m_pxSiblingExpr;
        xSibling.m_pxSiblingExpr = NULL;
    }
    else if (m_pxSiblingExpr != NULL)
    {
        m_pxSiblingExpr->UnlinkSibling(xSibling);
    }
}
// match: 0x00C791F0
void Asura_Any_Expression_Node::LinkChild(Asura_Any_Expression_Node &xNewChild)
{
    xNewChild.m_pxParentExpr = this;

    if (m_pxChildExpr != NULL)
    {
        m_pxChildExpr->LinkSibling(xNewChild);
    }
    else
    {
        m_pxChildExpr = &xNewChild;
    }
}
// match: 0x00C79270
void Asura_Any_Expression_Node::UnlinkChild(Asura_Any_Expression_Node &xOldChild)
{
    xOldChild.m_pxParentExpr = NULL;

    if (m_pxChildExpr == &xOldChild)
    {
        m_pxChildExpr = xOldChild.m_pxSiblingExpr;
        xOldChild.m_pxSiblingExpr = NULL;
    }
    else if (m_pxChildExpr != NULL)
    {
        m_pxChildExpr->UnlinkSibling(xOldChild);
    }
}
// match: 0x00C79310
void Asura_Any_Expression_Node::LinkChildBefore(Asura_Any_Expression_Node &xNewChild, Asura_Any_Expression_Node &xExistingChild)
{
    xNewChild.m_pxParentExpr = this;

    Asura_Any_Expression_Node *pxPrevChild = NULL;
    Asura_Any_Expression_Node *pxChild = m_pxChildExpr;
    while (pxChild != &xExistingChild)
    {
        pxPrevChild = pxChild;
        pxChild = pxChild->m_pxSiblingExpr;
    }

    if (pxPrevChild != NULL)
    {
        LinkChildAfter(xNewChild, *pxPrevChild);
    }
    else
    {

        xNewChild.m_pxSiblingExpr = m_pxChildExpr;
        m_pxChildExpr = &xNewChild;
    }
}
// match: 0x00C793D0
void Asura_Any_Expression_Node::LinkChildAfter(Asura_Any_Expression_Node &xNewChild, Asura_Any_Expression_Node &xExistingChild)
{
    xNewChild.m_pxParentExpr = this;

    xNewChild.m_pxSiblingExpr = xExistingChild.m_pxSiblingExpr;
    xExistingChild.m_pxSiblingExpr = &xNewChild;
}
// match: 0x00C79430
void Asura_Any_Expression_Node::ReplaceChild(Asura_Any_Expression_Node &xNewChild, Asura_Any_Expression_Node &xExistingChild)
{
    LinkChildAfter(xNewChild, xExistingChild);
    UnlinkChild(xExistingChild);
}
// match: 0x00C794A0
bool Asura_Any_Expression_Node::IsValid(const Asura_Any_Expression::Context &xContext) const
{
    Asura_Any_Expression_Node *pxChild = m_pxChildExpr;

    while (pxChild != NULL)
    {
        if (!pxChild->IsValid(xContext))
        {
            return false;
        }
        pxChild = pxChild->m_pxSiblingExpr;
    }
    return true;
}
// match: 0x00C79540
bool Asura_Any_Expression_Node::HasParent() const
{
    return m_pxParentExpr != NULL;
}
// match: 0x00C79590
Asura_Any_Expression_Node &Asura_Any_Expression_Node::operator=(const Asura_Any_Expression_Node &xOther)
{

    Asura_Chunk_Dummy_Stream xDummyStream;
    xOther.WriteToChunkStream(xDummyStream);

    Asura_Chunk_Memory_Stream xStream(xDummyStream.GetPosition(), true);




    xOther.WriteToChunkStream(xStream);
    xStream.SetPosition(0);
    ReadFromChunkStream(xStream);







    return *this;
}













































































































































// match: 0x00C796F0
Asura_Any_Expression_Walker::Asura_Any_Expression_Walker(Asura_Any_Expression_Node *pxExpressionTree, Asura_Any_Expression_Walker::EXPRESSION_WALK_TYPE eWalkType)
{
    ASURA_ASSERT(pxExpressionTree, "No expression provided to expression walker");

    m_eWalkType = eWalkType;

    m_pxRoot = pxExpressionTree;
    m_pxCurrent = NULL;


    if (eWalkType == EXPRESSION_WALK_READ_ORDER)
    {
        m_pxCurrent = Recurse_Down(m_pxRoot);
    }
    else if (eWalkType == EXPRESSION_WALK_BREADTH_FIRST)
    {
        m_pxCurrent = m_pxRoot;
    }
}
// match: 0x00C79810
Asura_Any_Expression_Walker::~Asura_Any_Expression_Walker()
{
    m_xSearchQueue.Clear();
}
// match: 0x00C79870
Asura_Any_Expression_Node *Asura_Any_Expression_Walker::GetCurrent(bool bProgress)
{
    Asura_Any_Expression_Node *pxRet = m_pxCurrent;

    if (bProgress)
    {
        Next();
    }

    return pxRet;
}
// match: 0x00C798E0
void Asura_Any_Expression_Walker::Next()
{
    if (m_pxCurrent == NULL)
    {
        return;
    }

    if (m_eWalkType == EXPRESSION_WALK_READ_ORDER)
    {
        if (m_pxCurrent->IsFunction())
        {

            if (m_pxCurrent->m_pxChildExpr != NULL)
            {
                m_pxCurrent = Recurse_Down(m_pxCurrent->m_pxChildExpr);
                return;
            }
        }
        else
        {

            if (m_pxCurrent->m_pxChildExpr != NULL && m_pxCurrent->m_pxChildExpr->m_pxSiblingExpr != NULL)
            {
                m_pxCurrent = Recurse_Down(m_pxCurrent->m_pxChildExpr->m_pxSiblingExpr);
                return;
            }
        }


        m_pxCurrent = Recurse_Up(m_pxCurrent);
    }
    else if (m_eWalkType == EXPRESSION_WALK_BREADTH_FIRST)
    {


        Asura_Any_Expression_Node *pxChild = m_pxCurrent->m_pxChildExpr;

        while (pxChild != NULL)
        {
            m_xSearchQueue.PushBack(pxChild);

            pxChild = pxChild->m_pxSiblingExpr;
        }



        if (m_xSearchQueue.IsEmpty())
        {
            m_pxCurrent = NULL;
        }
        else
        {
            m_pxCurrent = *m_xSearchQueue.GetBack();
            m_xSearchQueue.PopBack();
        }
    }
}

// match: 0x00C79A90
void Asura_Any_Expression_Walker::Next_SkipChildren()
{
    if (m_pxCurrent == NULL)
    {
        return;
    }

    if (m_eWalkType == EXPRESSION_WALK_READ_ORDER)
    {
        m_pxCurrent = Recurse_Up(m_pxCurrent);
    }
    else if (m_eWalkType == EXPRESSION_WALK_BREADTH_FIRST)
    {


        if (m_xSearchQueue.IsEmpty())
        {
            m_pxCurrent = NULL;
        }
        else
        {
            m_pxCurrent = *m_xSearchQueue.GetBack();
            m_xSearchQueue.PopBack();
        }
    }
}

// match: 0x00C79B60
Asura_Any_Expression_Node *Asura_Any_Expression_Walker::Recurse_Down(Asura_Any_Expression_Node *pxStart)
{
    ASURA_ASSERT(m_eWalkType == EXPRESSION_WALK_READ_ORDER, "This function should only be called for read order tree walking");



    if (m_eWalkType == EXPRESSION_WALK_READ_ORDER)
    {
        if (pxStart->IsFunction())
        {
            return pxStart;
        }

        if (pxStart->m_pxChildExpr == NULL)
        {
            return pxStart;
        }

        return Recurse_Down(pxStart->m_pxChildExpr);
    }

    return NULL;
}
// match: 0x00C79C70
Asura_Any_Expression_Node *Asura_Any_Expression_Walker::Recurse_Up(Asura_Any_Expression_Node *pxStart)
{
    ASURA_ASSERT(m_eWalkType == EXPRESSION_WALK_READ_ORDER, "This function should only be called for read order tree walking");



    if (m_eWalkType == EXPRESSION_WALK_READ_ORDER)
    {
        if (pxStart == m_pxRoot)
        {

            return NULL;
        }

        if (pxStart->m_pxParentExpr == NULL)
        {

            return NULL;
        }

        if (pxStart->m_pxParentExpr->IsFunction())
        {

            if (pxStart->m_pxSiblingExpr != NULL)
            {

                return Recurse_Down(pxStart->m_pxSiblingExpr);
            }
            else
            {

                return Recurse_Up(pxStart->m_pxParentExpr);
            }
        }



        if (pxStart->m_pxParentExpr->m_pxChildExpr == pxStart)
        {

            return pxStart->m_pxParentExpr;
        }

        return Recurse_Up(pxStart->m_pxParentExpr);
    }

    return NULL;
}
// match: 0x00C79DF0
bool Asura_Any_Expression_Walker::IsDone()
{
    return m_pxCurrent == NULL;
}
