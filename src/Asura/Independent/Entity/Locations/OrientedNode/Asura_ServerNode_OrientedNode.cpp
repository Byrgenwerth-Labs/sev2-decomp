#include "Entity/Locations/OrientedNode/Asura_ServerNode_OrientedNode.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_Property.h"
#include "Core/Asura_Any_Type.h"
#include "Debugging/Asura_DebugLineRender.h"






























// match: 0x00DD9EF0
Asura_ServerNode_OrientedNode::Asura_ServerNode_OrientedNode(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerEntity_Node(usClassification, uGuid)
    , m_xOrientCQF(Asura_Maths::IdentityQuat)
{
}

// match: 0x00DDA170
bool Asura_ServerNode_OrientedNode::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == AsuraEntityClass_OrientedNode) {
        return true;
    }
    return Asura_ServerEntity_Node::IsBaseOrDerivativeOf(usClassification);
}
// match: 0x00DDA1E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_ServerNode_OrientedNode::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty) {
    case 0x359CD9F5:
    {
        Asura_Quat xOrientQ;
        GetOrientation(xOrientQ);
        xValue = xOrientQ;
        return true;
    }
    case 0xEDF9833F:
    {
        Asura_Matrix_3x3 xOrientM;
        GetOrientation(xOrientM);
        xValue = xOrientM.GetColumn2();
        return true;
    }
    case 0x288598AB:
    {
        Asura_Matrix_3x3 xOrientM;
        GetOrientation(xOrientM);
        xValue = -xOrientM.GetColumn1();
        return true;
    }
    case 0x8EECF456:
    {
        Asura_Matrix_3x3 xOrientM;
        GetOrientation(xOrientM);
        xValue = xOrientM.GetColumn0();
        return true;
    }
    default:
        return Asura_ServerEntity_Node::GetProperty(uProperty, xValue, xAdditionalData);
    }
}






// match: 0x00DDA540
Asura_Entity *Asura_ServerNode_OrientedNode::Create(unsigned int uGuid)
{
    return new Asura_ServerNode_OrientedNode(AsuraEntityClass_OrientedNode, uGuid);
}

// match: 0x00DDA5F0
void Asura_ServerNode_OrientedNode::RenderDebugInfo()
{
    Asura_ServerEntity_Node::RenderDebugInfo();
    if (!DebugTextPosOnScreen()) {
        return;
    }
    Asura_Quat xOrientQ;
    GetOrientation(xOrientQ);
    Asura_DebugLineRender::AddAxis(GetPosition(), xOrientQ, 1.0f, 1.0f);
}

// match: 0x00DDA750
void Asura_ServerNode_OrientedNode::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Asura_ServerEntity_Node::EnumerateProperties(xEnumerator);

    Asura_Quat xOrientQ;
    GetOrientation(xOrientQ);
    xEnumerator.Enumerate(0x359CD9F5, xOrientQ, 3, 1, "Orientation", "The orientation of this object.");

    Asura_Matrix_3x3 xOrientM;
    GetOrientation(xOrientM);
    xEnumerator.Enumerate(0xEDF9833F, xOrientM.GetColumn2(), 3, 1, "Forward Vector", "The forward vector of this object.");
    xEnumerator.Enumerate(0x288598AB, xOrientM.GetColumn1(), 3, 1, "Up Vector", "The up vector of this object.");
    xEnumerator.Enumerate(0x8EECF456, xOrientM.GetColumn0(), 3, 1, "Right Vector", "The right vector of this object.");
}



























// match: 0x00DDAAF0
void Asura_ServerNode_OrientedNode::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerNode_OrientedNode *pxObject = new Asura_ServerNode_OrientedNode(AsuraEntityClass_OrientedNode, uGuid);
    if (pxObject != NULL) {
        pxObject->ReadFromChunkStream(xStream);
    }
}

// match: 0x00DDABC0
// stop: relocation CRC (bytes exact, ucIgnore/$LN label numbering differs)
void Asura_ServerNode_OrientedNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    Asura_ServerEntity_Node::ReadFromChunkStream(xStream);

    if (iVersion == 1) {
        xStream >> m_xOrientCQF;
        return;
    }
    if (iVersion == 0) {
        Asura_Euler_3 xOrientE;
        xStream >> xOrientE;
        Asura_Quat xOrientQ;
        xOrientQ.FromEuler(xOrientE);
        m_xOrientCQF.FromQuat(xOrientQ);
        return;
    }






    ASURA_ASSERTF(false, "Asura_ServerNode_OrientedNode::ReadFromChunkStream - unhandled chunk version (%d)", iVersion);
}

// match: 0x00DDADF0
void Asura_ServerNode_OrientedNode::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<int>(CURRENT_CHUNK_VERSION);
    Asura_ServerEntity_Node::WriteToChunkStream(xStream);
    xStream << m_xOrientCQF;
}
