#include "SpecialFX/EffectVolume/Asura_EffectVolume_Camera.h"
#include "Entity/Triggers/EffectVolume/Asura_ClientEntity_EffectVolume.h"
#include "Entity/Triggers/EffectVolume/Asura_EffectVolume_EntityParameters.h"
#include "Collections/Deprecated/Asura_LinkList.h"


























// match: 0x012190C0
void Asura_EffectVolume_Camera::Update(const Asura_Vector_3 &xPosition, unsigned int uCameraIndex)
{
    CheckForNewEntitiesInCameraRadius(xPosition, uCameraIndex);
    UpdateCurrentEntities(xPosition, uCameraIndex);
    UpdateAllEffectStates();
}








// match: 0x01219140
void Asura_EffectVolume_Camera::CheckForNewEntitiesInCameraRadius(const Asura_Vector_3 &xPosition, unsigned int uCameraIndex)
{
    for (Asura_Hashed_List_It<Asura_ClientEntity_EffectVolume> xIter(Asura_ClientEntity_EffectVolume::GetList(), true); !xIter.Done(); xIter.Next()) {
        Asura_ClientEntity_EffectVolume *pxCurrent = xIter.GetCurrent();
        if (pxCurrent->IsEntityActive()) {
            bool bIsPositionWithinVolume = pxCurrent->GetData().IsPositionWithinVolume(xPosition) || pxCurrent->GetData().IsPositionWithinTransitionVolume(xPosition);
            if (bIsPositionWithinVolume) {
                Asura_EffectVolume_Camera_EntityData *pxEntityData = CreateOrGetExistingEntityData(pxCurrent->GetGuid());
                pxEntityData->SetPriority(pxCurrent->GetData().GetPriority());
            }
        }
    }
}










































// match: 0x012194D0
Asura_EffectVolume_Camera_EntityData *Asura_EffectVolume_Camera::CreateOrGetExistingEntityData(const unsigned int uHash)
{
    Asura_EffectVolume_Camera_EntityData *pxEntityData = FindEntityData(uHash);
    if (pxEntityData == NULL) {
        pxEntityData = m_xEntityDataContainer.AddNode(uHash);
        if (pxEntityData != NULL) {
            pxEntityData->SetGuid(uHash);
        }
    }

    return pxEntityData;
}









// match: 0x01219610
void Asura_EffectVolume_Camera::UpdateCurrentEntities(const Asura_Vector_3 &xPosition, unsigned int uCameraIndex)
{
    typedef Asura_LinkList<Asura_EffectVolume_Camera_EntityData *> PriorityList;
    typedef Asura_ListElt<Asura_EffectVolume_Camera_EntityData *> PriorityListItem;

    PriorityList xPriorityDataContainer;
    for (EntityDataIterator xIt(m_xEntityDataContainer); !xIt.Done(); xIt.Next()) {
        Asura_EffectVolume_Camera_EntityData *pxEntityData = xIt.GetCurrent();
        if (pxEntityData != NULL) {
            pxEntityData->Update(xPosition);
            xPriorityDataContainer.Insert(pxEntityData, Asura_EffectVolume_Camera_EntityData::CompareEntityDataPriority);
        }
    }

    float fReduceStrength = 0.0f;
    for (PriorityListItem *pxItem = xPriorityDataContainer.Back(); pxItem != NULL; pxItem = pxItem->Prev()) {
        Asura_EffectVolume_Camera_EntityData *pxEntityData = pxItem->Data();
        if (pxEntityData != NULL) {
            float fStrengthBeforeReduction = pxEntityData->GetCurrentStrength();
            pxEntityData->ReduceCurrentStrength(fReduceStrength);
            fReduceStrength += fStrengthBeforeReduction;
            fReduceStrength = Asura_Maths::ClampToRange<float>(fReduceStrength, 0.0f, 1.0f);
        }
    }

    for (PriorityListItem *pxItem = xPriorityDataContainer.Front(); pxItem != NULL; pxItem = pxItem->Next()) {
        Asura_EffectVolume_Camera_EntityData *pxEntityData = pxItem->Data();
        if (pxEntityData != NULL) {
            BlendEffectVolume(pxEntityData->GetGuid(), pxEntityData->GetCurrentStrength());
            if (!pxEntityData->IsKeepingAlive()) {
                m_xEntityDataContainer.DeleteNodeByHash(pxEntityData->GetGuid());
            }
        }
    }
}





























// match: 0x01219AE0
void Asura_EffectVolume_Camera::BlendEffectVolume(unsigned int uEffectVolumeGuid, float fEffectVolumeStrength)
{
    Asura_ClientEntity_EffectVolume *pxEntity = Asura_ClientEntity_EffectVolume::FindEntity(uEffectVolumeGuid);
    if (pxEntity != NULL) {
        Asura_EffectVolume_EntityParameters &xData = pxEntity->GetData();
        unsigned int uNumOfEffects = xData.GetNumOfEffects();
        for (unsigned int u = 0; u < uNumOfEffects; ++u) {
            Asura_EffectVolume_Effect *pxEffect = xData.GetEffect(u);
            if (pxEffect != NULL) {
                Asura_EffectVolume_EffectState *pxEffectState = pxEffect->CreateEffectState();
                if (pxEffectState != NULL) {
                    BlendNewEffectStateToCurrentOnes(pxEffectState, fEffectVolumeStrength);
                }
            }
        }
    }
}

















// match: 0x01219C40
void Asura_EffectVolume_Camera::Initialise()
{
}

// match: 0x01219C80
void Asura_EffectVolume_Camera::Reset()
{
    m_xEntityDataContainer.Reset();
    m_xEffectStateList.ClearList();
}

// match: 0x01219CE0
void Asura_EffectVolume_Camera::Shutdown()
{
    Reset();
}

// match: 0x01219D30
void Asura_EffectVolume_Camera::BlendNewEffectStateToCurrentOnes(Asura_EffectVolume_EffectState *pxNewEffectState, float fStrength)
{
    for (EffectStateIterator xIt(&m_xEffectStateList); !xIt.Done(); xIt.Next()) {
        Asura_EffectVolume_EffectState *pxEffectState = xIt.GetCurrent();
        if (pxEffectState->GetEffectTypeHash() == pxNewEffectState->GetEffectTypeHash()) {
            bool bBlendSucceeded = pxEffectState->Blend(*pxNewEffectState, fStrength);
            if (bBlendSucceeded) {
                delete pxNewEffectState;
                return;
            }
        }
    }

    AddNewEffectStateToList(pxNewEffectState, fStrength);
}






// match: 0x01219F10
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_EffectVolume_Camera::AddNewEffectStateToList(Asura_EffectVolume_EffectState *pxNewEffectState, float fStrength)
{
    switch (pxNewEffectState->GetEffectTypeHash()) {
    case 0x2A7B5F72: {
        Asura_EffectVolume_EffectState_FSFX *pxCurrentFSFX = static_cast<Asura_EffectVolume_EffectState_FSFX *>(pxNewEffectState);
        pxCurrentFSFX->BlendStrengthOnly(fStrength);
        break;
    }
    case 0x857FD94B: {
        bool bSomFogAlreadyExistsInTheList = false;
        for (EffectStateIterator xIt(&m_xEffectStateList); !xIt.Done(); xIt.Next()) {
            Asura_EffectVolume_EffectState *pxEffectState = xIt.GetCurrent();
            if (pxEffectState->GetEffectTypeHash() == 0x857FD94B) {
                bSomFogAlreadyExistsInTheList = true;
                break;
            }
        }

        if (!bSomFogAlreadyExistsInTheList) {





















            Asura_EffectVolume_EffectState_Fog *pxFog = new Asura_EffectVolume_EffectState_Fog();
            pxFog->InitialiseToCurrentExistingFog();
            pxFog->Blend(*pxNewEffectState, fStrength);
            m_xEffectStateList.AddToList(pxFog, true);
            delete pxNewEffectState;
            return;
        }
        break;
    }
    case 0x7FB62060: {
        break;
    }
    case 0x16277601: {
        Asura_EffectVolume_EffectState_Weather *pxCurrentWeather = static_cast<Asura_EffectVolume_EffectState_Weather *>(pxNewEffectState);
        pxCurrentWeather->Blend(*pxNewEffectState, fStrength);
        break;
    }
    case 0x47E1FAF2: {
        Asura_EffectVolume_EffectState_Shelter *pxCurrentShelter = static_cast<Asura_EffectVolume_EffectState_Shelter *>(pxNewEffectState);
        pxCurrentShelter->Blend(*pxNewEffectState, fStrength);
        break;
    }
    case 0x857FFDCF: {
        Asura_EffectVolume_EffectState_PFX *pxCurrentPFX = static_cast<Asura_EffectVolume_EffectState_PFX *>(pxNewEffectState);
        pxCurrentPFX->Blend(*pxNewEffectState, fStrength);
        break;
    }
    default: {

















        ASURA_ASSERTF(false, "Unknown Effect State (Hash = 0x%08x) in Effect Volume", pxNewEffectState->GetEffectTypeHash());
        break;
    }
    }

    m_xEffectStateList.AddToList(pxNewEffectState, true);
}

// match: 0x0121A320
void Asura_EffectVolume_Camera::UpdateAllEffectStates()
{
    EffectStateIterator xIter(&m_xEffectStateList);
    while (!xIter.Done()) {
        Asura_EffectVolume_EffectState *pxEffectState = xIter.GetCurrent();
        pxEffectState->ApplyToCamera(0u);
        xIter.DeleteCurrent();
        delete pxEffectState;
    }
}
