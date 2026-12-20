#include "Input/Asura_ControlManager.h"
#include "Input/Asura_ControlMap.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Debugging/Asura_DebugOverlay.h"
#include "Debugging/Asura_DebugOverlay_Modes.h"

// data: 0x01BACF90
unsigned int Asura_ControlManager::s_uDefaultControlsUniqueHash = 0;
// data: 0x01BACF94
Asura_ControlMap *Asura_ControlManager::s_pxControlMapToFind = NULL;
// data: 0x01BACF98
unsigned int Asura_ControlManager::s_uFoundStackHash = 0;

// data: 0x01BACFA8
Asura_List<Asura_ControlMap> Asura_ControlManager::s_xOverrideControlMapStack;
// data: 0x01BACFB4
Asura_TemplateHashTree<Asura_List<Asura_ControlMap> > Asura_ControlManager::s_xDefaultStackTree;



























// match: 0x00FF1C90
void Asura_ControlManager::Initialise()
{
    Asura_DebugOverlay::RegisterMode("Controls", ASURA_DO_CONTROLMAPS, DoDebugOverlay, NULL);
}



// match: 0x00FF1CF0
void Asura_ControlManager::Shutdown()
{
    Reset();



    ASURA_ASSERT((s_xDefaultStackTree.GetNumberOfNodes() == 0), "Failed to remove all default control-maps before shutdown.");
    ASURA_ASSERT((s_xOverrideControlMapStack.GetNumEntries() == 0), "Failed to remove all control-map overrides before shutdown.");
}

// match: 0x00FF1E10
void Asura_ControlManager::Reset()
{
}

// match: 0x00FF1E40
void Asura_ControlManager::Update()
{
    Update(s_xOverrideControlMapStack);
    s_xDefaultStackTree.Traverse(Traverse_Update);
}




// match: 0x00FF1EB0
void Asura_ControlManager::DoDebugOverlay(void *const pxIgnore)
{
    unsigned int *puControlStacks = s_xDefaultStackTree.MakeHashList();
    if (puControlStacks != NULL) {
        for (int i = 0; i < s_xDefaultStackTree.GetNumberOfNodes(); ++i) {
            Asura_List<Asura_ControlMap> *pxStack = s_xDefaultStackTree.GetDataByHash(puControlStacks[i], true);
            if (pxStack != NULL) {
                Asura_ControlMap *pxMap = pxStack->GetHeadObject();
                if (pxMap != NULL) {
                    for (unsigned int v = 0; v < pxMap->GetNumMappings(); ++v) {
                        Asura_Vector_2 xPos((float)i * 0.3f + 0.2f, (float)v * 0.03f + 0.3f);
                        while (xPos.y > 0.9f) {
                            xPos.x += 0.1f;
                            xPos.y -= 0.6f;
                        }
                        Asura_DebugOverlay::DrawTextScreen(ASURA_DO_CONTROLMAPS, xPos, 0xFFFFFFFF, "%.3g", pxMap->GetValue(v));
                    }
                }
            }
        }
    }
}







// match: 0x00FF20C0
void Asura_ControlManager::ResetAllControlMapValues()
{
    s_xDefaultStackTree.Traverse(Traverse_Reset);
    Reset(s_xOverrideControlMapStack);
    Update();
    Update();
}






// match: 0x00FF2130
bool Asura_ControlManager::AddDefaultControls(const unsigned int uDefaultControlMapHash, Asura_ControlMap *pxGameControlMap)
{
    Asura_List<Asura_ControlMap> *pxFoundStack = s_xDefaultStackTree.GetDataByHash(uDefaultControlMapHash, true);


    if (pxFoundStack == NULL) {

        Asura_List<Asura_ControlMap> *pxNewStack = s_xDefaultStackTree.AddNode(uDefaultControlMapHash);

        if (pxNewStack == NULL) {

            ASURA_ASSERT(false, "Failed to add a new default control-map stack to our tree.");
            return false;
        } else {

            pxNewStack->AddToList(pxGameControlMap, true);
            pxGameControlMap->ResetValues();

            if (HasOverrideControls()) {

                pxGameControlMap->Deactivate();
            } else {

                pxGameControlMap->Activate();
            }


            return true;
        }
    } else {



        ASURA_ASSERT(false, "Already have a default control-map stack with this hash.");
        return false;
    }
}
// match: 0x00FF22D0
bool Asura_ControlManager::RemoveDefaultControls(const unsigned int uDefaultControlMapHash)
{
    if (s_xDefaultStackTree.DeleteNodeByHash(uDefaultControlMapHash)) {

        return true;
    } else {


        ASURA_ASSERT(false, "Failed to find default control-map stack to delete.");
        return true;
    }
}
// match: 0x00FF23A0
void Asura_ControlManager::AddDefaultControls(Asura_ControlMap *pxGameControlMap)
{
    AddDefaultControls(++s_uDefaultControlsUniqueHash, pxGameControlMap);
}
// match: 0x00FF2410
void Asura_ControlManager::RemoveDefaultControls(Asura_ControlMap *pxGameControlMap)
{
    s_pxControlMapToFind = pxGameControlMap;
    s_uFoundStackHash = 0;

    s_xDefaultStackTree.Traverse(Traverse_FindControlMap);

    if (s_uFoundStackHash == 0) {

        ASURA_ASSERT(false, "Couldn't find control-map to remove.");
    } else if (!s_xDefaultStackTree.DeleteNodeByHash(s_uFoundStackHash)) {


        ASURA_ASSERT(false, "Failed to delete default control-map stack specified.");
    }
}

// match: 0x00FF2570
Asura_ControlMap *Asura_ControlManager::PushDefaultControls(const unsigned int uDefaultControlMapHash, Asura_ControlMap *pxControlMap)
{
    Asura_List<Asura_ControlMap> *pxStack = s_xDefaultStackTree.GetDataByHash(uDefaultControlMapHash, true);

    if (pxStack == NULL) {

        ASURA_ASSERT(false, "Cannot find default control-map stack to push the specified control-map to.");
        return NULL;
    } else {

        Asura_ControlMap *pxHeadControlMap = pxStack->GetHeadObject();
        if (pxHeadControlMap != NULL) {
            pxHeadControlMap->Deactivate();
        }
        pxControlMap->ResetValues();
        if (HasOverrideControls()) {
            pxControlMap->Deactivate();
        } else {
            pxControlMap->Activate();
        }
        pxStack->AddToList(pxControlMap, true);
        return pxControlMap;
    }
}











// match: 0x00FF26A0
Asura_ControlMap *Asura_ControlManager::PopDefaultControls(const unsigned int uDefaultControlMapHash)
{
    Asura_List<Asura_ControlMap> *pxStack = s_xDefaultStackTree.GetDataByHash(uDefaultControlMapHash, true);

    if (pxStack == NULL) {

        ASURA_ASSERT(false, "Cannot find default control-map stack to pop the specified control-map from.");
        return NULL;
    } else {

        Asura_ControlMap *pxPoppedControlMap = pxStack->PopHeadObject();
        Asura_ControlMap *pxHeadControlMap = pxStack->GetHeadObject();
        pxPoppedControlMap->Deactivate();
        if (pxHeadControlMap != NULL) {
            if (!HasOverrideControls()) {
                pxHeadControlMap->Activate();
            }
        }
        return pxHeadControlMap;
    }
}




// match: 0x00FF27B0
Asura_ControlMap *Asura_ControlManager::PushOverrideControls(Asura_ControlMap *pxControlMap)
{
    Asura_ControlMap *pxHeadControlMap = s_xOverrideControlMapStack.GetHeadObject();
    if (pxHeadControlMap == NULL) {
        s_xDefaultStackTree.Traverse(Traverse_Deactivate);
    } else {
        pxHeadControlMap->Deactivate();
    }

    pxControlMap->ResetValues();
    pxControlMap->Activate();

    s_xOverrideControlMapStack.AddToList(pxControlMap, true);
    return pxControlMap;
}






// match: 0x00FF2860
Asura_ControlMap *Asura_ControlManager::PopOverrideControls(Asura_ControlMap *pxControlMap)
{
    Asura_ControlMap *pxPoppedControlMap = s_xOverrideControlMapStack.PopHeadObject();
    Asura_ControlMap *pxHeadControlMap = s_xOverrideControlMapStack.GetHeadObject();

    ASURA_ASSERT(pxPoppedControlMap == pxControlMap, "Pushed and popped temp controls must match - this is a stack!");


    ASURA_ASSERT(pxPoppedControlMap, "Null control map pointer");
    if (pxPoppedControlMap != NULL) {
        pxPoppedControlMap->Deactivate();
    }
    if (pxHeadControlMap == NULL) {
        s_xDefaultStackTree.Traverse(Traverse_Activate);
    } else {
        pxHeadControlMap->Activate();
    }
    return pxHeadControlMap;
}





// match: 0x00FF29C0
bool Asura_ControlManager::RemoveOverrideControls(Asura_ControlMap *pxControlMap)
{
    if (s_xOverrideControlMapStack.FindObject(pxControlMap)) {

        Asura_ControlMap *pxHeadControlMap = s_xOverrideControlMapStack.GetHeadObject();

        s_xOverrideControlMapStack.RemoveFromList(pxControlMap);

        if (pxControlMap == pxHeadControlMap) {


            pxHeadControlMap = s_xOverrideControlMapStack.GetHeadObject();

            if (pxHeadControlMap == NULL) {

                s_xDefaultStackTree.Traverse(Traverse_Activate);

            } else {

                pxHeadControlMap->Activate();
            }
        }


        return true;
    } else {
        ASURA_ASSERT(false, "Cannot find control-map to remove from the override stack.");
        return false;
    }
}

// match: 0x00FF2AF0
void Asura_ControlManager::Traverse_FindControlMap(unsigned int uDefaultControlMapHash, Asura_List<Asura_ControlMap> *pxStack)
{
    if (pxStack != NULL) {
        if (pxStack->FindObject(s_pxControlMapToFind)) {
            s_uFoundStackHash = uDefaultControlMapHash;
        }
    }
}
// match: 0x00FF2B60
void Asura_ControlManager::Traverse_Reset(unsigned int uDefaultControlMapHash, Asura_List<Asura_ControlMap> *pxStack)
{
    if (pxStack != NULL) {
        Reset(*pxStack);
    }
}


// match: 0x00FF2BC0
void Asura_ControlManager::Traverse_Activate(unsigned int uDefaultControlMapHash, Asura_List<Asura_ControlMap> *pxStack)
{
    if (pxStack != NULL) {
        Activate(*pxStack);
    }
}


// match: 0x00FF2C20
void Asura_ControlManager::Traverse_Update(unsigned int uDefaultControlMapHash, Asura_List<Asura_ControlMap> *pxStack)
{
    if (pxStack != NULL) {
        Update(*pxStack);
    }
}


// match: 0x00FF2C80
void Asura_ControlManager::Traverse_Deactivate(unsigned int uDefaultControlMapHash, Asura_List<Asura_ControlMap> *pxStack)
{
    if (pxStack != NULL) {
        Deactivate(*pxStack);
    }
}

// match: 0x00FF2CE0
void Asura_ControlManager::Reset(Asura_List<Asura_ControlMap> &xStack)
{
    for (Asura_List_It<Asura_ControlMap> xIt(&xStack); !xIt.Done(); xIt.Next()) {
        Asura_ControlMap *pxControlMap = xIt.GetCurrent();
        if (pxControlMap != NULL) {
            pxControlMap->ResetValues();
        }
    }
}




// match: 0x00FF2DB0
void Asura_ControlManager::Activate(Asura_List<Asura_ControlMap> &xStack)
{
    for (Asura_List_It<Asura_ControlMap> xIt(&xStack); !xIt.Done(); xIt.Next()) {
        Asura_ControlMap *pxControlMap = xIt.GetCurrent();
        if (pxControlMap != NULL) {
            pxControlMap->Activate();
        }
    }
}



// match: 0x00FF2E80
void Asura_ControlManager::Update(Asura_List<Asura_ControlMap> &xStack)
{
    for (Asura_List_It<Asura_ControlMap> xIt(&xStack); !xIt.Done(); xIt.Next()) {
        Asura_ControlMap *pxControlMap = xIt.GetCurrent();
        if (pxControlMap != NULL) {
            pxControlMap->Update();
        }
    }
}



// match: 0x00FF2F50
void Asura_ControlManager::Deactivate(Asura_List<Asura_ControlMap> &xStack)
{
    for (Asura_List_It<Asura_ControlMap> xIt(&xStack); !xIt.Done(); xIt.Next()) {
        Asura_ControlMap *pxControlMap = xIt.GetCurrent();
        if (pxControlMap != NULL) {
            pxControlMap->Deactivate();
        }
    }
}



// match: 0x00FF3020
const Asura_ControlMap *Asura_ControlManager::GetCurrentControlMap(const unsigned int uDefaultControlMapHash)
{
    if (s_xOverrideControlMapStack.GetNumEntries() == 0) {
        const Asura_List<Asura_ControlMap> *pxStack = s_xDefaultStackTree.GetDataByHash(uDefaultControlMapHash, true);
        return (pxStack == NULL) ? NULL : pxStack->GetHeadObject();
    } else {
        return s_xOverrideControlMapStack.GetHeadObject();
    }
}




// match: 0x00FF30D0
const Asura_ControlMap *Asura_ControlManager::GetCurrentOverrideControlMap()
{
    if (s_xOverrideControlMapStack.GetNumEntries() == 0) {
        return NULL;
    } else {
        return s_xOverrideControlMapStack.GetHeadObject();
    }
}
