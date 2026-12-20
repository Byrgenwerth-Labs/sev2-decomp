#include "Core/Resources/Asura_Resource_System.h"
#include "Core/Resources/Asura_ResourceSet.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Callback.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_Logfile.h"

#define ASURA_HASH_ID_UNSET 0
#define uASURA_RESOURCE_BANK_HASH_PERMANENT 0x27D854AE

// data: 0x0193B1A8
static const char *const szASURA_RESOURCE_BANK_NAME_PERMANENT = "Permanent";

// data: 0x01B9A498
Asura_Resource_System::ResourceBankNode Asura_Resource_System::s_axResourceBanks[32];
// data: 0x01A2CFCC
int Asura_Resource_System::s_iCurrentResourceBankIndex = -1;
// data: 0x01B9A418
Asura_ResourceSet_Base *Asura_Resource_System::s_axResourceSets[32];
// data: 0x01B9A618
unsigned int Asura_Resource_System::s_uNumResourceSets = 0;

// data: 0x01B9A61C
static bool s_bHaveCreatedConsoleVars = false;
























// match: 0x00CFBC90
bool Asura_Resource_System::ConsoleCmd_Verify(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Memory.ResourceSet._VerifyAll: Verify resource sets");
    }
    else
    {
        for (unsigned int uResourceSetIndex = 0; uResourceSetIndex < s_uNumResourceSets; uResourceSetIndex++)
        {
            s_axResourceSets[uResourceSetIndex]->Verify();
        }
    }
    return true;
}

// match: 0x00CFBD50
bool Asura_Resource_System::ConsoleCmd_OutputEfficiencyReport(bool bHelp)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Memory.ResourceSet._OutputEfficiencyReportAll: Output Efficiency report");
    }
    else
    {
        __Asura_OutputToDebugger("***************************************************************************************************************\n");
        __Asura_OutputToDebugger("|                             |                 | Count of bucket sizes                    | Bucket Size      |\n");
        __Asura_OutputToDebugger("| Resource Set Name           | #Nodes #Buckets | #Empty  #VLow  #Low   #Avg  #High #VHigh | Largest Smallest |\n");
        for (unsigned int uResourceSetIndex = 0; uResourceSetIndex < s_uNumResourceSets; uResourceSetIndex++)
        {
            Asura_ResourceSet_Base *pxSet = GetResourceSetByIndex(uResourceSetIndex);
            Asura_ResourceSet_EfficencyReport xReport;
            pxSet->CreateEfficiencyReport(xReport);
            if (Asura_Maths::GetCeilLog2(pxSet->m_uNumResources) < xReport.m_uLargestBucketSize && xReport.m_uLargestBucketSize > 1)
            {
                __Asura_OutputToDebugger("*%28s | %6d %8d | %6d %6d %5d %6d %6d %6d | %5d** %8d *\n",
                    pxSet->GetName().GetString(), pxSet->m_uNumResources, xReport.m_uNumBuckets,
                    xReport.m_uNumEmptyBuckets, xReport.m_uNumVeryLightBuckets, xReport.m_uNumLightBuckets,
                    xReport.m_uNumAvgBuckets, xReport.m_uNumHeavyBuckets, xReport.m_uNumVeryHeavyBuckets,
                    xReport.m_uLargestBucketSize, xReport.m_uSmallestBucketSize);
            }
            else
            {
                __Asura_OutputToDebugger("|%28s | %6d %8d | %6d %6d %5d %6d %6d %6d | %7d %8d |\n",
                    pxSet->GetName().GetString(), pxSet->m_uNumResources, xReport.m_uNumBuckets,
                    xReport.m_uNumEmptyBuckets, xReport.m_uNumVeryLightBuckets, xReport.m_uNumLightBuckets,
                    xReport.m_uNumAvgBuckets, xReport.m_uNumHeavyBuckets, xReport.m_uNumVeryHeavyBuckets,
                    xReport.m_uLargestBucketSize, xReport.m_uSmallestBucketSize);
            }
        }
        __Asura_OutputToDebugger("***************************************************************************************************************\n");
    }
    return true;
}

// match: 0x00CFBFB0
bool Asura_Resource_System::ConsoleCmd_ResourceSetVerify(bool bHelp, unsigned int uResourceSetIndex)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Memory.ResourceSet.%S._Verify : _Verify resource set", GetResourceSetByIndex(uResourceSetIndex)->GetName().GetString());
    }
    else
    {
        s_axResourceSets[uResourceSetIndex]->Verify();
    }
    return true;
}

// match: 0x00CFC060
bool Asura_Resource_System::ConsoleCmd_ResourceSetOutputEfficencyReport(bool bHelp, unsigned int uResourceSetIndex)
{
    if (bHelp)
    {
        Asura_CommandConsole::Printf(L"Memory.ResourceSet.%S._OutputEfficiencyReport : Output Efficiency Report on resource set", GetResourceSetByIndex(uResourceSetIndex)->GetName().GetString());
    }
    else
    {
        Asura_ResourceSet_EfficencyReport xReport;
        GetResourceSetByIndex(uResourceSetIndex)->CreateEfficiencyReport(xReport);
        __Asura_OutputToDebugger("*************************************");
        __Asura_OutputToDebugger("Efficiency Report for Resource Set %s\n", GetResourceSetByIndex(uResourceSetIndex)->GetName().GetString());
        __Asura_OutputToDebugger("Contains %d nodes and %d buckets\n", xReport.m_uNumResources, xReport.m_uNumBuckets);
        __Asura_OutputToDebugger("Contains %d empty buckets \n", xReport.m_uNumEmptyBuckets);
        __Asura_OutputToDebugger("Contains %d very light buckets (n < (avg / 2) \n", xReport.m_uNumVeryLightBuckets);
        __Asura_OutputToDebugger("Contains %d light buckets (n < avg) \n", xReport.m_uNumLightBuckets);
        __Asura_OutputToDebugger("Contains %d average buckets (n == avg [%d]) \n", xReport.m_uNumAvgBuckets, xReport.m_uAvgBucketSize);
        __Asura_OutputToDebugger("Contains %d heavy buckets (n > avg) \n", xReport.m_uNumHeavyBuckets);
        __Asura_OutputToDebugger("Contains %d very heavy buckets (n > (avg * 2) \n", xReport.m_uNumVeryHeavyBuckets);
        __Asura_OutputToDebugger("Largest bucket %d, smallest bucket %d\n", xReport.m_uLargestBucketSize, xReport.m_uSmallestBucketSize);
        unsigned int uLog2Nodes = Asura_Maths::GetCeilLog2(xReport.m_uNumResources);
        if (uLog2Nodes < xReport.m_uLargestBucketSize && xReport.m_uLargestBucketSize > 1)
        {
            __Asura_OutputToDebugger("A Binary tree would be %d deep so be quicker to lookup in the worst case\n", uLog2Nodes);
        }
    }
    return true;
}

// match: 0x00CFC290
void Asura_Resource_System::Initialise()
{
    for (int i = 0; i < 32; i++)
    {
        s_axResourceBanks[i].m_xHash = ASURA_HASH_ID_UNSET;
    }
    CreateResourceBank(uASURA_RESOURCE_BANK_HASH_PERMANENT, szASURA_RESOURCE_BANK_NAME_PERMANENT, 1);
}

// match: 0x00CFC320
void Asura_Resource_System::CreateCommandConsoleCommands()
{
    if (!s_bHaveCreatedConsoleVars)
    {
        Asura_CommandConsole_Restrictions xRestrict(2);
        s_bHaveCreatedConsoleVars = true;
        for (unsigned int uResourceSetIndex = 0; uResourceSetIndex < s_uNumResourceSets; uResourceSetIndex++)
        {
            wchar_t xBuffer[512];
            Asura_PrintfToBfr(xBuffer, L"Memory.ResourceSet.%S.__Size", 512, true, s_axResourceSets[uResourceSetIndex]->GetName().GetString());
            Asura_CommandConsole::AddVar(xBuffer, &s_axResourceSets[uResourceSetIndex]->m_uNumResources, 0, 0x7FFFFFFF).MakeReadOnly();
            Asura_PrintfToBfr(xBuffer, L"Memory.ResourceSet.%S._OutputEfficiencyReport", 512, true, s_axResourceSets[uResourceSetIndex]->GetName().GetString());
            Asura_CommandConsole::AddCmd(xBuffer, Asura_Callback_UserData_1Arg<bool, bool, unsigned int>(ConsoleCmd_ResourceSetOutputEfficencyReport, uResourceSetIndex));
            Asura_PrintfToBfr(xBuffer, L"Memory.ResourceSet.%S._Verify", 512, true, s_axResourceSets[uResourceSetIndex]->GetName().GetString());
            Asura_CommandConsole::AddCmd(xBuffer, Asura_Callback_UserData_1Arg<bool, bool, unsigned int>(ConsoleCmd_ResourceSetVerify, uResourceSetIndex));
        }
        Asura_CommandConsole::AddCmd(L"Memory.ResourceSet._VerifyAll", ConsoleCmd_Verify);
        Asura_CommandConsole::AddCmd(L"Memory.ResourceSet._OutputEfficiencyReportAll", ConsoleCmd_OutputEfficiencyReport);
    }
}

// match: 0x00CFC610
void Asura_Resource_System::Shutdown()
{
    AssertOnRemainingProjectResourceBanks();
    DestroyAllResourceBanks();
    s_bHaveCreatedConsoleVars = false;
}











































// match: 0x00CFC670
bool Asura_Resource_System::CreateResourceBank(const unsigned int uBankHash, const char *szBankName, const unsigned int uTextureResetGroup)
{


    ASURA_ASSERT(FindResourceBankIndex(uBankHash) == -1, "Resource bank already exists");

    int iSpareIndex = FindResourceBankIndex(ASURA_HASH_ID_UNSET);
    if (iSpareIndex >= 0)
    {
        s_axResourceBanks[iSpareIndex].m_xHash = uBankHash;
        s_axResourceBanks[iSpareIndex].m_uTextureResetGroup = uTextureResetGroup;
        s_axResourceBanks[iSpareIndex].m_szBankName = szBankName;
        s_iCurrentResourceBankIndex = iSpareIndex;
        Asura_Texture_Management::SetTextureResetGroup(uTextureResetGroup);
        return true;
    }
    else
    {






        ASURA_ASSERT(0, "Currently limited to 32 Resource Banks, adding more is non trivial");
        return false;
    }
}

// match: 0x00CFC860
bool Asura_Resource_System::DestroyResourceBank(const unsigned int uBankHash)
{
    int iBankIndex = FindResourceBankIndex(uBankHash);
    if (iBankIndex >= 0)
    {
        for (unsigned int uResourceSetIndex = 0; uResourceSetIndex < s_uNumResourceSets; uResourceSetIndex++)
        {
            s_axResourceSets[uResourceSetIndex]->DestroyResourceBank(iBankIndex);
        }
        Asura_Texture_Management::Reset(s_axResourceBanks[iBankIndex].m_uTextureResetGroup);
        if (s_iCurrentResourceBankIndex == iBankIndex)
        {
            s_iCurrentResourceBankIndex = -1;
        }
        s_axResourceBanks[iBankIndex].m_xHash = ASURA_HASH_ID_UNSET;
        return true;
    }
    return false;
}




















// match: 0x00CFC970
void Asura_Resource_System::AssertOnRemainingProjectResourceBanks()
{
    for (int i = 31; i >= 0; i--)
    {
        ASURA_ASSERTF(s_axResourceBanks[i].m_xHash == ASURA_HASH_ID_UNSET || s_axResourceBanks[i].m_xHash == uASURA_RESOURCE_BANK_HASH_PERMANENT,
            "Project created resource bank 0x%08x(%s) has not been destroyed",
            s_axResourceBanks[i].m_xHash, s_axResourceBanks[i].m_szBankName);
    }
}

// match: 0x00CFCA90
void Asura_Resource_System::DestroyAllResourceBanks()
{
    for (int i = 31; i >= 0; i--)
    {
        if (s_axResourceBanks[i].m_xHash != ASURA_HASH_ID_UNSET)
        {
            DestroyResourceBank(s_axResourceBanks[i].m_xHash);
        }
    }
}














// match: 0x00CFCB20
void Asura_Resource_System::AddResourceSet(Asura_ResourceSet_Base &xSet)
{
    if (s_uNumResourceSets < 32)
    {
        s_axResourceSets[s_uNumResourceSets++] = &xSet;
    }
    else
    {
        ASURA_ASSERT(0, "Increase ASURA_RESOURCE_MAX_SETS");
    }
}










// match: 0x00CFCC00
void Asura_Resource_System::RemoveResourceSet(Asura_ResourceSet_Base &xResourceSet)
{
    int i = FindResourceSetIndex(&xResourceSet);
    if (i >= 0)
    {
        s_axResourceSets[i] = s_axResourceSets[--s_uNumResourceSets];
    }
    else
    {

        ASURA_ASSERTF(0, "Trying to remove non existent Resource Set", xResourceSet.GetName().GetString());
    }
}
