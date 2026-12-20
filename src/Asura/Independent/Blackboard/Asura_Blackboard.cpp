#include "Blackboard/Asura_Blackboard.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "Core/Axon_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"

























































// match: 0x013CF410
Asura_Blackboard::Asura_Blackboard()
    : m_uTemplateHashID(0u)
{
}

// match: 0x013CF490
const Asura_Any_Type *Asura_Blackboard::GetVariable(const unsigned int uHashID) const
{
    Asura_Blackboard::ValueAndName *pxVN = m_xValues.GetDataByHash(uHashID, true);
    if (pxVN != NULL) {
        return &pxVN->m_xValue;
    }
    return NULL;
}

// match: 0x013CF500
const Asura_String *Asura_Blackboard::GetVariableName(const unsigned int uHashID) const
{
    Asura_Blackboard::ValueAndName *pxVN = m_xValues.GetDataByHash(uHashID, true);
    if (pxVN != NULL) {
        return &pxVN->m_xName;
    }
    return NULL;
}


// match: 0x013CF580
bool Asura_Blackboard::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == 7u) {
        xStream >> m_uTemplateHashID;
        xStream >> m_xRoot;
        xStream >> m_xName;

        Asura_String xDummy;
        xStream >> xDummy;

        unsigned int uHashID;
        int iNumVars;
        xStream >> iNumVars;

        Asura_Blackboard::ValueAndName xVN;
        for (int i = 0; i < iNumVars; ++i) {
            xStream >> uHashID;
            xVN.m_xValue.ReadFromChunkStream(xStream);
            xStream >> xVN.m_xName;
            m_xValues.AddNode(uHashID, xVN);
        }
    } else if (uVersion == 6u) {
        xStream >> m_uTemplateHashID;
        xStream >> m_xRoot;
        xStream >> m_xName;

        Asura_String xDummy;
        xStream >> xDummy;

        unsigned int uHashID;
        int iNumVars;
        xStream >> iNumVars;

        Asura_Blackboard::ValueAndName xVN;
        for (int i = 0; i < iNumVars; ++i) {
            xStream >> uHashID;
            xVN.m_xValue.ReadFromChunkStream(xStream);
            xStream >> xVN.m_xName;

            Asura_GuidAndUserData xGnUD;
            if (xVN.m_xValue.CopyTo<Asura_GuidAndUserData>(xGnUD)) {
                Axon_BehaviourTree_System::ConvertOldGnUDData(xGnUD.m_iUserData, xGnUD.m_usClassification);
                xVN.m_xValue = xGnUD;
            }

            m_xValues.AddNode(uHashID, xVN);
        }
    } else if (uVersion == 5u) {
        xStream >> m_uTemplateHashID;

        unsigned int uInstanceHashID;
        xStream >> uInstanceHashID;
        xStream >> m_xRoot;
        xStream >> m_xName;

        Asura_String xDummy;
        xStream >> xDummy;

        unsigned int uHashID;
        int iNumVars;
        xStream >> iNumVars;

        Asura_Blackboard::ValueAndName xVN;
        for (int i = 0; i < iNumVars; ++i) {
            xStream >> uHashID;
            xVN.m_xValue.ReadFromChunkStream(xStream);
            xStream >> xVN.m_xName;

            Asura_GuidAndUserData xGnUD;
            if (xVN.m_xValue.CopyTo<Asura_GuidAndUserData>(xGnUD)) {
                Axon_BehaviourTree_System::ConvertOldGnUDData(xGnUD.m_iUserData, xGnUD.m_usClassification);
                xVN.m_xValue = xGnUD;
            }

            m_xValues.AddNode(uHashID, xVN);
        }
    } else {



















































































































































































































































        ASURA_ASSERTF(false, "Asura_Blackboard::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return false;
    }

    return true;
}

// match: 0x013CFCA0
bool Asura_Blackboard::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_uTemplateHashID;
    xStream << m_xRoot;
    xStream << m_xName;

    Asura_String xDummy("dummy");
    xStream << xDummy;

    xStream << m_xValues.GetNumberOfNodes();
    for (Asura_TemplateHashTree_ConstIterator<Asura_Blackboard::ValueAndName> xVNIter(m_xValues); !xVNIter.Done(); xVNIter.Next()) {
        xStream << xVNIter.GetCurrentHash();
        const Asura_Blackboard::ValueAndName &xVN = *xVNIter.GetCurrent();
        xVN.m_xValue.WriteToChunkStream(xStream);
        xStream << xVN.m_xName;
    }

    return true;
}

// match: 0x013CFEB0
void Asura_Blackboard::RenderDebugInfo()
{
    const unsigned int uFontFlags = 4098u;
    const float fLineHeight = Asura_Font_System::GetFontHeight() * 0.5f;
    Asura_Vector_2 &xRenderPos = Axon_System::GetTextRenderPos();

    Asura_Font_System::Print(xRenderPos.x, xRenderPos.y, 0.5f, 0xFFFFFFFFu, uFontFlags, "Blackboard '%s':", m_xName.GetString());
    xRenderPos.y += fLineHeight;

    for (Asura_TemplateHashTree_ConstIterator<Asura_Blackboard::ValueAndName> xVNIter(m_xValues); !xVNIter.Done(); xVNIter.Next()) {
        const Asura_Blackboard::ValueAndName &xVN = *xVNIter.GetCurrent();
        Asura_String xValueString("");
        xVN.m_xValue.AppendToString(xValueString);
        Asura_Font_System::Print(xRenderPos.x, xRenderPos.y, 0.5f, 0xFFFFFFFFu, uFontFlags, "Value '%s': %s", xVN.m_xName.GetString(), xValueString.GetString());
        xRenderPos.y += fLineHeight;
    }
}
