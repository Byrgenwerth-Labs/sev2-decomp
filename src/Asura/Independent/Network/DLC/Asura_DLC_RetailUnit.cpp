#include "Network/DLC/Asura_DLC_RetailUnit.h"
#include "Network/Asura_DLC_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Hash.h"

















// data: 0x01BCF64C
Asura_Collection_LinkedList<Asura_DLC_RetailUnit *> Asura_DLC_RetailUnit::s_xDLCRetailUnitList;

// match: 0x010CD0E0
Asura_DLC_RetailUnit::Asura_DLC_RetailUnit()
    : m_uBPTypeHash(0)
{
}

// match: 0x010CD2E0
Asura_DLC_RetailUnit::~Asura_DLC_RetailUnit()
{
    Asura_Collection_LinkedList<Asura_DLC_RetailUnit *>::Iterator xIt = s_xDLCRetailUnitList.FindIterator(this);
    if (!xIt.IsDone()) {
        s_xDLCRetailUnitList.Erase(xIt);
    }
}

// match: 0x010CD3B0
void Asura_DLC_RetailUnit::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    PARENT::ReadFromChunkStream(xStream);
    xStream >> m_uBPTypeHash;
}

// match: 0x010CD470
void Asura_DLC_RetailUnit::DestroyDLCRetailUnits()
{
    while (s_xDLCRetailUnitList.GetFront()) {
        Asura_DLC_RetailUnit *pxTemp = *s_xDLCRetailUnitList.GetFront();
        delete pxTemp;
    }
    s_xDLCRetailUnitList.Clear();
}

// match: 0x010CD550
const Asura_DLC_RetailUnit *Asura_DLC_RetailUnit::GetRetailUnitByHash(unsigned int uHash)
{
    Asura_Collection_LinkedList<Asura_DLC_RetailUnit *>::ConstIterator xItr = s_xDLCRetailUnitList.BeginIteration();
    while (!xItr.IsDone()) {
        const unsigned int uRetailUnitHash = xItr.GetData()->GetBlueprintTypeHash();
        if (uRetailUnitHash == uHash) {
            return xItr.GetData();
        }
        xItr.Next();
    }
    return NULL;
}

// match: 0x010CD680
void Asura_DLC_RetailUnit::PostLoadInitialise()
{
    Asura_Collection_LinkedList<Asura_DLC_RetailUnit *>::ConstIterator xItr = s_xDLCRetailUnitList.BeginIteration();
    while (!xItr.IsDone()) {
        const unsigned int uRetailUnitHash = xItr.GetData()->GetBlueprintTypeHash();
        xItr.GetData()->Platform_SetIDFromBlueprint(uRetailUnitHash);
        xItr.Next();
    }
}

// match: 0x010CD770
void Asura_DLC_RetailUnit::LoadStringTables()
{
    Asura_Collection_LinkedList<Asura_DLC_RetailUnit *>::ConstIterator xItr = s_xDLCRetailUnitList.BeginIteration();
    while (!xItr.IsDone()) {
        const unsigned int uRetailUnitHash = xItr.GetData()->GetBlueprintTypeHash();
        const Asura_Blueprint *pxTempBP = Asura_Blueprint_System::GetRootBlueprint(uRetailUnitHash, 0);
        if (pxTempBP) {
            Asura_Value xValue;
            if (pxTempBP->GetParameterValueByHashID(0xA7193E5D, xValue)) {
                unsigned int uPageHash = Asura_GetHashID(xValue.GetStringValue());
                char szFilename[256];
                Asura_PrintfToBfr(szFilename, "%s\\%s", sizeof(szFilename), true, xValue.GetStringValue(), xValue.GetStringValue());
                Asura_GUIMenu_System::LoadMenuText(szFilename, uPageHash, -1, false);
            }
        }
        xItr.Next();
    }
}

// match: 0x010CD960
bool Asura_DLC_RetailUnit::AddRetailUnitToList(Asura_DLC_RetailUnit *pxRetailUnit)
{
    if (!pxRetailUnit) {
        return false;
    }

    Asura_Collection_LinkedList<Asura_DLC_RetailUnit *>::ConstIterator xItr = s_xDLCRetailUnitList.BeginIteration();
    while (!xItr.IsDone()) {
        const unsigned int uRetailUnitHash = xItr.GetData()->GetBlueprintTypeHash();
        if (uRetailUnitHash == pxRetailUnit->GetBlueprintTypeHash()) {
            return false;
        }
        xItr.Next();
    }

    s_xDLCRetailUnitList.PushBack(pxRetailUnit);
    return true;
}
