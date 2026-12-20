#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Animation_SoundInstance.h"
#include "Animation/Asura_Hierarchy.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_Hash.h"
#include "Core/Resources/Asura_ResourceSet.h"
#include "Core/MetaElements/Asura_MetaTag_Library.h"
#include "Core/MetaElements/Asura_MetaTaggedResource_Library.h"
#include "Core/MetaElements/Asura_MetaTaggedResource_QueryCache.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Primitive_Render.h"

// data: 0x01A2C25C
static const wchar_t *g_wszConsoleVarRenderAllBoundingSpheres = L"Animation.RenderAllBoundingSpheres";
// data: 0x01A2C260
static const wchar_t *g_wszConsoleVarRenderDebugInfoGuid = L"Animation.RenderDebugInfoGuid";
// data: 0x01A2C264
static const wchar_t *g_wszConsoleVarRenderDebugInfoMarkIndex = L"Animation.RenderDebugInfoMarkerIndex";
// data: 0x01A2C268
static const wchar_t *g_wszConsoleVarRenderDebugInfoScreenOffset = L"Animation.RenderDebugInfoScreenOffset";
// data: 0x01A2C26C
static const wchar_t *g_wszConsoleVarRenderBoundingSpheres = L"Animation.RenderBoundingSpheres";
// data: 0x01A2C270
static const wchar_t *g_wszConsoleVarRenderFullDebugInfo = L"Animation.RenderFullDebugInfo";
// data: 0x01A2C274
static const wchar_t *g_wszConsoleVarRenderAnimControllerDebugInfo = L"Animation.RenderAnimControllerDebugInfo";
// data: 0x01A2C278
static const wchar_t *g_wszConsoleVarRenderAllMarkerPoints = L"Animation.RenderAllMarkerPoints";
// data: 0x01A2C27C
static const wchar_t *g_wszConsoleVarRenderMarkerPoint = L"Animation.RenderMarkerPoint";

// data: 0x01A2C280
unsigned int dvs_uRenderDebugInfoGuid = 999u;
// data: 0x01A2C284
int dvs_uRenderDebugInfoMarkerIndex = -1;
// data: 0x01A2C288
bool dvs_bRenderFullAnimDebugInfo = true;
// data: 0x01A2C289
bool dvs_bRenderAnimControllerDebugInfo = true;
// data: 0x01A2C28A
bool Asura_Animation_System::s_bRegisterAnimsWithTagLibrary = true;
// data: 0x01A3F728
wchar_t dvs_wszRenderMarkerPointName[256] = { 0 };
// data: 0x01A3F928
float dvs_fRenderDebugInfoScreenOffset = 0.0f;
// data: 0x01A3F92C
float dvs_fInterpolatedDebugInfoOffset = 0.0f;
// data: 0x01A3F930
bool dvs_bRenderBoundingSpheres = false;
// data: 0x01A3F931
bool dvs_bRenderAllBoundingSpheres = false;
// data: 0x01A3F932
bool dvs_bRenderMarkerPoints = false;

















// data: 0x01A3F938
Asura_ResourceSet<Asura_Hierarchy_Anim,unsigned int,10> Asura_Animation_System::s_xAnimResourceSet("AnimationSet");
// data: 0x01A40950
Asura_ResourceSet<Asura_Hierarchy_Skin,unsigned int,10> Asura_Animation_System::s_xSkinResourceSet("SkinSet");
// data: 0x01A41964
Asura_Collection_HashTable<unsigned int,Asura_Collection_Vector<int> *,Asura_Default_Hash<unsigned int> > Asura_Animation_System::s_xBoneTables(1024u, NULL);




// data: 0x01A41978
Asura_ResizingMempool Asura_Animation_System::s_xSoundInstanceMempool(32u, sizeof(Asura_Animation_SoundInstance), __FILE__, __LINE__);
// data: 0x01A419AC
Asura_MetaTag_Library Asura_Animation_System::s_xMetaTagLibrary;
// data: 0x01A419C0
Asura_MetaTaggedResource_Library<Asura_Hierarchy_Anim> Asura_Animation_System::s_xMetaTaggedResourceLibrary(Asura_Animation_System::s_xMetaTagLibrary, 1024u);
// data: 0x01A41A20
Asura_MetaTaggedResource_QueryCache<Asura_Hierarchy_Anim> Asura_Animation_System::s_xQueryCache(Asura_Animation_System::s_xMetaTaggedResourceLibrary, 1024u);






// match: 0x00B8AE90
void Asura_Animation_System::Initialise()
{
    Asura_Hierarchy_System::Initialise();

    if (!Asura_CommandConsole::VarExists(g_wszConsoleVarRenderAllMarkerPoints)) {
        Asura_CommandConsole::AddVar(g_wszConsoleVarRenderAllMarkerPoints, &dvs_bRenderMarkerPoints);
    }
    if (!Asura_CommandConsole::VarExists(g_wszConsoleVarRenderMarkerPoint)) {
        dvs_wszRenderMarkerPointName[0] = 0;
        Asura_CommandConsole::AddVar(g_wszConsoleVarRenderMarkerPoint, dvs_wszRenderMarkerPointName, 256u);
    }
    if (!Asura_CommandConsole::VarExists(g_wszConsoleVarRenderDebugInfoGuid)) {
        Asura_CommandConsole::AddVar(g_wszConsoleVarRenderDebugInfoGuid, &dvs_uRenderDebugInfoGuid, 0u, 0x7FFFFFFFu);
        Asura_CommandConsole::AddVar(g_wszConsoleVarRenderDebugInfoMarkIndex, &dvs_uRenderDebugInfoMarkerIndex, -1, 0x7FFFFFFF);
        Asura_CommandConsole::AddVar(g_wszConsoleVarRenderBoundingSpheres, &dvs_bRenderBoundingSpheres);
        Asura_CommandConsole::AddVar(g_wszConsoleVarRenderAllBoundingSpheres, &dvs_bRenderAllBoundingSpheres);
        Asura_CommandConsole::AddVar(g_wszConsoleVarRenderFullDebugInfo, &dvs_bRenderFullAnimDebugInfo);
        Asura_CommandConsole::AddVar(g_wszConsoleVarRenderAnimControllerDebugInfo, &dvs_bRenderAnimControllerDebugInfo);
        Asura_CommandConsole::AddVar(g_wszConsoleVarRenderDebugInfoScreenOffset, &dvs_fRenderDebugInfoScreenOffset, 0.0f, 10.0f);
    }

    Asura_Primitive_Render::RegisterCategory("AnimationDebug", true);
}




















// match: 0x00B8B050
void Asura_Animation_System::Shutdown()
{
    Asura_Animation_System::ReleaseAll();
    Asura_Hierarchy_System::Shutdown();

    if (Asura_CommandConsole::VarExists(g_wszConsoleVarRenderAllMarkerPoints)) {
        Asura_CommandConsole::RemoveVar(g_wszConsoleVarRenderAllMarkerPoints, false);
    }
    if (Asura_CommandConsole::VarExists(g_wszConsoleVarRenderMarkerPoint)) {
        Asura_CommandConsole::RemoveVar(g_wszConsoleVarRenderMarkerPoint, false);
    }
    if (Asura_CommandConsole::VarExists(g_wszConsoleVarRenderDebugInfoGuid)) {
        Asura_CommandConsole::RemoveVar(g_wszConsoleVarRenderDebugInfoGuid, false);
        Asura_CommandConsole::RemoveVar(g_wszConsoleVarRenderBoundingSpheres, false);
        Asura_CommandConsole::RemoveVar(g_wszConsoleVarRenderAnimControllerDebugInfo, false);
    }
}













// match: 0x00B8B150
void Asura_Animation_System::Reset()
{
    Asura_Animation_System::ReleaseAll();
    Asura_Hierarchy_System::Reset();
    Asura_Animation_System::s_xSoundInstanceMempool.Reset();
}






// match: 0x00B8B1B0
void Asura_Animation_System::ReleaseSkins()
{
}










// match: 0x00B8B1E0
void Asura_Animation_System::ReleaseBoneTables()
{
    for (BoneLookupTableCollection::Iterator xIterator = Asura_Animation_System::s_xBoneTables.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
        Asura_Collection_Vector<int> *pxTable = xIterator.GetData();
        delete pxTable;
    }
    Asura_Animation_System::s_xBoneTables.Clear();
}


// match: 0x00B8B370
void Asura_Animation_System::ReleaseAll()
{
    Asura_Animation_System::s_xQueryCache.Clear();
    Asura_Animation_System::ReleaseSkins();
    Asura_Animation_System::ReleaseBoneTables();
}











// match: 0x00B8B3D0
Asura_Animation_SoundInstance *Asura_Animation_System::AllocateSoundInstance()
{
    Asura_Animation_SoundInstance *pxSoundInstance = static_cast<Asura_Animation_SoundInstance *>(Asura_Animation_System::s_xSoundInstanceMempool.Allocate());
    if (pxSoundInstance != NULL) {
        pxSoundInstance->Initialise();
    }
    return pxSoundInstance;
}

// match: 0x00B8B520
void Asura_Animation_System::DeallocateSoundInstance(Asura_Animation_SoundInstance *pxSoundInstance)
{
    Asura_Animation_System::s_xSoundInstanceMempool.Deallocate(pxSoundInstance);
}


// match: 0x00B8B570
bool Asura_Animation_System::NewAnimation(const char *szAnimName, Asura_Hierarchy_Anim *&pxAnim)
{
    const unsigned int uHash = Asura_GetHashID(szAnimName);
    pxAnim = Asura_Animation_System::GetAnimByHash(uHash);
    if (pxAnim == NULL) {





        pxAnim = new Asura_Hierarchy_Anim;
        Asura_Animation_System::s_xAnimResourceSet.AddResource(uHash, *pxAnim, true);
        return true;
    } else {
        return false;
    }
}









































// match: 0x00B8B730
bool Asura_Animation_System::NewSkin(const char *szSkinName, Asura_Hierarchy_Skin *&pxSkin)
{
    const unsigned int uHash = Asura_GetHashID(szSkinName);
    pxSkin = Asura_Animation_System::GetSkinByHash(uHash);
    if (pxSkin == NULL) {
        pxSkin = Asura_Hierarchy_System::Project_AllocateSkin();
        if (pxSkin != NULL) {
            pxSkin->Name = szSkinName;
            pxSkin->m_uNameHashID = uHash;
            Asura_Animation_System::s_xSkinResourceSet.AddResource(uHash, *pxSkin, true);
            return true;
        }
        return false;
    } else {
        return false;
    }
}












































// match: 0x00B8B810
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
const Asura_Collection_Vector<int> *Asura_Animation_System::GetBoneLookupTable(const Asura_Hierarchy_Skin *pxSkin, const Asura_Hierarchy_Anim *pxAnim)
{
    if (pxSkin == NULL || pxAnim == NULL) return NULL;
    if (pxAnim->GetBoneHierarchyHash() == pxSkin->GetBoneHierarchyHash()) {
        return NULL;
    }
    if (!pxAnim->GetBoneHierarchyHash()) {
        return NULL;
    }
    if (!pxSkin->GetBoneHierarchyHash()) {
        return NULL;
    }
    const unsigned int uCombinedHash = pxSkin->GetHashID() + pxAnim->GetHashID();
    Asura_Collection_Vector<int> **ppxExistingTable = Asura_Animation_System::s_xBoneTables.Find(uCombinedHash);
    if (ppxExistingTable != NULL) {
        return *ppxExistingTable;
    } else {
        Asura_Collection_Vector<int> *pxNewTable = new Asura_Collection_Vector<int>();
        if (pxNewTable != NULL) {
            pxNewTable->Reserve(pxSkin->NumberOfBones);
            for (int i = 0; i < pxSkin->NumberOfBones; ++i) {
                pxNewTable->InsertIndex(i, pxAnim->GetBoneIDFromHash(pxSkin->GetBoneHashID(i)));
            }
            if (Asura_Animation_System::s_xBoneTables.Insert(uCombinedHash, pxNewTable)) {
                return pxNewTable;
            } else {
                delete pxNewTable;
                return NULL;
            }
        }
        return NULL;
    }
}














































// match: 0x00B8BC20
void Asura_Animation_System::SetPrintDebugInfoGuid(unsigned int uGuid)
{
    dvs_uRenderDebugInfoGuid = uGuid;
    dvs_fRenderDebugInfoScreenOffset = 0.0f;
}


// match: 0x00B8BC70
unsigned int Asura_Animation_System::GetDebugInfoGuid()
{
    return dvs_uRenderDebugInfoGuid;
}




// match: 0x00B8BCB0
float Asura_Animation_System::GetDebugInfoScreenOffset()
{
    return dvs_fInterpolatedDebugInfoOffset;
}




// match: 0x00B8BCF0
void Asura_Animation_System::SetDebugInfoScreenOffset(float fOffset)
{
    if (fOffset < 0.0f) {
        fOffset = 0.0f;
    }
    if (fOffset > 10.0f) {
        fOffset = 10.0f;
    }
    dvs_fRenderDebugInfoScreenOffset = fOffset;
}
// match: 0x00B8BD80
void Asura_Animation_System::SetPrintFullDebugInfo(bool bFull)
{
    dvs_bRenderFullAnimDebugInfo = bFull;
}



// match: 0x00B8BDC0
bool Asura_Animation_System::GetPrintFullDebugInfo()
{
    return dvs_bRenderFullAnimDebugInfo;
}
