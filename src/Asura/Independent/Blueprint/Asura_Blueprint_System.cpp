#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Graph_Store.h"
#include "Core/Asura_String.h"





































// match: 0x00C05F10
Asura_BlueprintType::Asura_BlueprintType()
{
}

// match: 0x00C062D0
Asura_BlueprintType::~Asura_BlueprintType()
{
    for (BlueprintCollection::Iterator xBPIter = m_xBlueprints.GetBegin(); xBPIter.IsIterating(); xBPIter.Next()) {
        delete xBPIter.GetData();
    }
}






// data: 0x01A4424C
const Asura_Blueprint_Reference xASURA_BP_REF_UNSET(0, 0);
// data: 0x01A44254
const Asura_Blueprint_Param_Reference xASURA_BP_PARAM_REF_UNSET(0, 0, 0);
// data: 0x01A44260
Asura_Blueprint_System::TypeCollection Asura_Blueprint_System::s_xBlueprintTypes(128);

// match: 0x00C064C0
void Asura_Blueprint_System::Initialise()
{
    for (TypeCollection::Iterator xTypeIter = s_xBlueprintTypes.GetBegin(); xTypeIter.IsIterating(); xTypeIter.Next()) {
        delete xTypeIter.GetData();
    }
    s_xBlueprintTypes.Clear();
}



// match: 0x00C06640
void Asura_Blueprint_System::Shutdown()
{
    for (TypeCollection::Iterator xTypeIter = s_xBlueprintTypes.GetBegin(); xTypeIter.IsIterating(); xTypeIter.Next()) {
        delete xTypeIter.GetData();
    }
    s_xBlueprintTypes.Clear();
}



// match: 0x00C06750
void Asura_Blueprint_System::Reset()
{
    Shutdown();
    Initialise();
}

// match: 0x00C067A0
Asura_Blueprint *Asura_Blueprint_System::GetBlueprintByHashID(const unsigned int uTypeHashID, const unsigned int uBlueprintHashID)
{
    if (uTypeHashID == 0 || uBlueprintHashID == 0) {
        return NULL;
    }
    Asura_BlueprintType **ppxType = s_xBlueprintTypes.Find(uTypeHashID);
    if (ppxType != NULL) {
        Asura_Blueprint **ppxResult = (*ppxType)->m_xBlueprints.Find(uBlueprintHashID);
        if (ppxResult != NULL) {
            return *ppxResult;
        }
    }
    return NULL;
}





// match: 0x00C06840
unsigned int Asura_Blueprint_System::GetNumTypes()
{
    return s_xBlueprintTypes.GetSize();
}
// match: 0x00C06890
bool Asura_Blueprint_System::TypeExists(const unsigned int uTypeHashID)
{
    return s_xBlueprintTypes.Contains(uTypeHashID);
}

// match: 0x00C068E0
unsigned int Asura_Blueprint_System::GetNumBlueprintsInType(const unsigned int uTypeHashID)
{
    Asura_BlueprintType **ppxType = s_xBlueprintTypes.Find(uTypeHashID);
    if (ppxType != NULL) {
        return (*ppxType)->m_xBlueprints.GetSize();
    } else {



        ASURA_ASSERT(false, "Asura_Blueprint_System::GetNumBlueprintsInType - bad type hash ID");
        return 0;
    }
}

// match: 0x00C069B0
unsigned int Asura_Blueprint_System::GetNumRootBlueprintsInType(const unsigned int uTypeHashID)
{
    unsigned int uRootBlueprintCount = 0;
    for (Asura_Blueprint_ConstIterator xBPIter(uTypeHashID); !xBPIter.Done(); xBPIter.Next()) {
        if (xBPIter.GetCurrent()->GetParentHashID() == 0) {
            ++uRootBlueprintCount;
        }
    }
    return uRootBlueprintCount;
}

// match: 0x00C072B0
Asura_Blueprint *Asura_Blueprint_System::GetRootBlueprint(const unsigned int uTypeHashID, const unsigned int uIndex)
{
    ASURA_ASSERT(uIndex < GetNumBlueprintsInType( uTypeHashID ), "Asura_Blueprint_System::GetRootBlueprint - bad index");
    unsigned int uRootBlueprintCount = 0;
    for (Asura_Blueprint_Iterator xBPIter(uTypeHashID); !xBPIter.Done(); xBPIter.Next()) {
        Asura_Blueprint *pxBP = xBPIter.GetCurrent();
        if (pxBP->GetParentHashID() == 0) {
            if (uRootBlueprintCount == uIndex) {
                return pxBP;
            }
            ++uRootBlueprintCount;
        }
    }
    return NULL;
}




// match: 0x00C07BF0
unsigned int Asura_Blueprint_System::GetNumChildBlueprints(const unsigned int uTypeHashID, const unsigned int uParentBlueprintHashID, const bool bOnlyDirectChildren)
{
    unsigned int uChildBlueprintCount = 0;
    for (Asura_Blueprint_ConstIterator xBPIter(uTypeHashID); !xBPIter.Done(); xBPIter.Next()) {
        if (xBPIter.GetCurrent()->IsChildOf(uTypeHashID, uParentBlueprintHashID, bOnlyDirectChildren)) {
            ++uChildBlueprintCount;
        }
    }
    return uChildBlueprintCount;
}



// match: 0x00C07CF0
Asura_Blueprint *Asura_Blueprint_System::GetChildBlueprint(const unsigned int uTypeHashID, const unsigned int uParentBlueprintHashID, const bool bOnlyDirectChildren, const unsigned int uIndex)
{
    ASURA_ASSERT(uIndex < GetNumBlueprintsInType( uTypeHashID ), "Asura_Blueprint_System::GetChildBlueprint - bad index");
    unsigned int uChildBlueprintCount = 0;
    for (Asura_Blueprint_Iterator xBPIter(uTypeHashID); !xBPIter.Done(); xBPIter.Next()) {
        Asura_Blueprint *pxBP = xBPIter.GetCurrent();
        if (pxBP->IsChildOf(uTypeHashID, uParentBlueprintHashID, bOnlyDirectChildren)) {
            if (uChildBlueprintCount == uIndex) {
                return pxBP;
            }
            ++uChildBlueprintCount;
        }
    }
    return NULL;
}



// match: 0x00C07E80
int Asura_Blueprint_System::GetGraphDataType(const unsigned int uTypeHashID, const unsigned int uGraphHashID)
{
    Asura_BlueprintType *pxType = GetType(uTypeHashID);
    if (pxType != NULL) {
        Asura_GraphStoreNode *pxNode = pxType->m_xGraphStore.GetGraphStoreNode(uGraphHashID);
        if (pxNode != NULL) {
            return pxNode->GetNodeDataType();
        }
    }
    return 0;
}

// match: 0x00C07FA0
void Asura_Blueprint_System::EstablishAllLinkage(const unsigned int uTypeHashID)
{
    for (Asura_Blueprint_Iterator xBPIter(uTypeHashID); !xBPIter.Done(); xBPIter.Next()) {
        xBPIter.GetCurrent()->EstablishLinkage(uTypeHashID);
    }
}



















































































































































































































































































































// match: 0x00C08070
bool Asura_Blueprint_System::AppendTypeName(Asura_String &xString, const unsigned int uTypeHashID)
{
    if (uTypeHashID == 0) {
        xString += "*unset*";
        return true;
    }

    Asura_BlueprintType **ppxType = s_xBlueprintTypes.Find(uTypeHashID);
    if (ppxType != NULL) {
        xString.Append(uTypeHashID, "0x%08X");
        return true;
    }

    xString += "NOT FOUND";
    return false;
}

// match: 0x00C08120
bool Asura_Blueprint_System::AppendBlueprintName(Asura_String &xString, const unsigned int uTypeHashID, const unsigned int uBPHashID, const bool bFullName)
{
    if (uTypeHashID == 0 || uBPHashID == 0) {
        xString += "*unset*";
        return true;
    }
    const Asura_Blueprint *pxBlueprint = GetBlueprintByHashID(uTypeHashID, uBPHashID);
    if (pxBlueprint != NULL) {
        pxBlueprint->AppendName(xString, bFullName);
        return true;
    }

    xString += "NOT FOUND";
    return false;
}
















// match: 0x00C081D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Blueprint_System::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const bool bHasToolsData)
{

    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion == 3) {


        int iNumBlueprintTypes;
        xStream >> iNumBlueprintTypes;

        for (int iListIndex = 0; iListIndex < iNumBlueprintTypes; ++iListIndex) {




            unsigned int uTypeHashID;
            xStream >> uTypeHashID;
            if (bHasToolsData) {





                Asura_String xDummyString;
                xStream >> xDummyString;

            }


            Asura_BlueprintType **ppxExistingType = s_xBlueprintTypes.Find(uTypeHashID);
            if (ppxExistingType != NULL) {

                delete *ppxExistingType;
                s_xBlueprintTypes.Erase(uTypeHashID);
            }

            Asura_BlueprintType *pxBlueprintType = new Asura_BlueprintType;
            if (pxBlueprintType == NULL || !s_xBlueprintTypes.Insert(uTypeHashID, pxBlueprintType)) {
                return;
            }









            int iNumBlueprints;
            xStream >> iNumBlueprints;
            pxBlueprintType->m_xBlueprints.SetNumBuckets(Asura_Maths::GetCeilPow2(iNumBlueprints));

            for (int i = 0; i < iNumBlueprints; ++i) {


                unsigned int uBPHashID;
                xStream >> uBPHashID;
                Asura_Blueprint *pxBP = new Asura_Blueprint;
                if (pxBP != NULL) {

                    pxBP->ReadFromChunkStream(xStream, bHasToolsData);
                    if (!pxBlueprintType->m_xBlueprints.Insert(uBPHashID, pxBP)) {

                        delete pxBP;
                        return;
                    }
                } else {
                    return;
                }
            }

            pxBlueprintType->m_xGraphStore.ReadFromChunkStream(xStream);


            EstablishAllLinkage(uTypeHashID);
        }
    } else if (uVersion == 2) {



        int iNumBlueprintTypes;
        xStream >> iNumBlueprintTypes;

        for (int iListIndex = 0; iListIndex < iNumBlueprintTypes; ++iListIndex) {







            unsigned int uTypeHashID;
            xStream >> uTypeHashID;




            Asura_String xDummyString;
            xStream >> xDummyString;



            Asura_BlueprintType **ppxExistingType = s_xBlueprintTypes.Find(uTypeHashID);
            if (ppxExistingType != NULL) {

                delete *ppxExistingType;
                s_xBlueprintTypes.Erase(uTypeHashID);
            }

            Asura_BlueprintType *pxBlueprintType = new Asura_BlueprintType;
            if (pxBlueprintType == NULL || !s_xBlueprintTypes.Insert(uTypeHashID, pxBlueprintType)) {
                return;
            }









            int iNumBlueprints;
            xStream >> iNumBlueprints;
            pxBlueprintType->m_xBlueprints.SetNumBuckets(Asura_Maths::GetCeilPow2(iNumBlueprints));

            for (int i = 0; i < iNumBlueprints; ++i) {


                unsigned int uBPHashID;
                xStream >> uBPHashID;
                Asura_Blueprint *pxBP = new Asura_Blueprint;
                if (pxBP != NULL) {


                    pxBP->ReadFromChunkStream(xStream, true);
                    if (!pxBlueprintType->m_xBlueprints.Insert(uBPHashID, pxBP)) {

                        delete pxBP;
                        return;
                    }
                } else {
                    return;
                }
            }

            pxBlueprintType->m_xGraphStore.ReadFromChunkStream(xStream);


            EstablishAllLinkage(uTypeHashID);
        }
    } else if (uVersion == 1) {



        int iNumBlueprintTypes;
        xStream >> iNumBlueprintTypes;

        for (int iListIndex = 0; iListIndex < iNumBlueprintTypes; ++iListIndex) {







            unsigned int uTypeHashID;
            xStream >> uTypeHashID;




            Asura_String xDummyString;
            xStream >> xDummyString;



            Asura_BlueprintType **ppxExistingType = s_xBlueprintTypes.Find(uTypeHashID);
            if (ppxExistingType != NULL) {

                delete *ppxExistingType;
                s_xBlueprintTypes.Erase(uTypeHashID);
            }

            Asura_BlueprintType *pxBlueprintType = new Asura_BlueprintType;
            if (pxBlueprintType == NULL || !s_xBlueprintTypes.Insert(uTypeHashID, pxBlueprintType)) {
                return;
            }









            int iNumBlueprints;
            xStream >> iNumBlueprints;
            pxBlueprintType->m_xBlueprints.SetNumBuckets(Asura_Maths::GetCeilPow2(iNumBlueprints));

            for (int i = 0; i < iNumBlueprints; ++i) {


                unsigned int uBPHashID;
                xStream >> uBPHashID;
                Asura_Blueprint *pxBP = new Asura_Blueprint;
                if (pxBP != NULL) {


                    pxBP->ReadFromChunkStream(xStream, true);
                    if (!pxBlueprintType->m_xBlueprints.Insert(uBPHashID, pxBP)) {

                        delete pxBP;
                        return;
                    }
                } else {
                    return;
                }
            }


            EstablishAllLinkage(uTypeHashID);
        }
    } else if (uVersion == 0) {



        int iNumBlueprintTypes;
        xStream >> iNumBlueprintTypes;

        for (int iListIndex = 0; iListIndex < iNumBlueprintTypes; ++iListIndex) {







            int iNumBlueprints;
            unsigned int uTypeHashID;
            xStream >> uTypeHashID;
            xStream >> iNumBlueprints;




            Asura_String xDummyString;
            xStream >> xDummyString;



            Asura_BlueprintType **ppxExistingType = s_xBlueprintTypes.Find(uTypeHashID);
            if (ppxExistingType != NULL) {

                delete *ppxExistingType;
                s_xBlueprintTypes.Erase(uTypeHashID);
            }

            Asura_BlueprintType *pxBlueprintType = new Asura_BlueprintType;
            if (pxBlueprintType == NULL || !s_xBlueprintTypes.Insert(uTypeHashID, pxBlueprintType)) {
                return;
            }









            pxBlueprintType->m_xBlueprints.SetNumBuckets(Asura_Maths::GetCeilPow2(iNumBlueprints));

            for (int i = 0; i < iNumBlueprints; ++i) {

                Asura_Blueprint *pxBP = new Asura_Blueprint;
                if (pxBP != NULL) {


                    pxBP->ReadFromChunkStream(xStream, true);
                    if (!pxBlueprintType->m_xBlueprints.Insert(pxBP->GetHashID(), pxBP)) {

                        delete pxBP;
                        return;
                    }
                } else {
                    return;
                }
            }


            EstablishAllLinkage(uTypeHashID);
        }
    } else {




        ASURA_ASSERTF(false, "Asura_Blueprint_System::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}

// match: 0x00C09420
Asura_BlueprintType *Asura_Blueprint_System::GetType(const unsigned int uTypeHashID)
{
    Asura_BlueprintType **ppxType = s_xBlueprintTypes.Find(uTypeHashID);
    if (ppxType != NULL) {
        return *ppxType;
    } else {
        return NULL;
    }
}

// match: 0x00C09490
unsigned int Asura_Blueprint_System::GetTypeByIndex(unsigned int uIndex)
{
    Asura_Blueprint_Type_Iterator xIter;
    while (!xIter.Done() && uIndex--) {
        xIter.Next();
    }
    return xIter.GetCurrentHash();
}

// match: 0x00C09560
Asura_Blueprint *Asura_Blueprint_System::GetBlueprintByIndex(const unsigned int uTypeHashID, unsigned int uIndex)
{
    if (uTypeHashID == 0) {
        return NULL;
    }
    Asura_Blueprint_Iterator xIter(uTypeHashID);
    while (!xIter.Done() && uIndex--) {
        xIter.Next();
    }
    return xIter.GetCurrent();
}
