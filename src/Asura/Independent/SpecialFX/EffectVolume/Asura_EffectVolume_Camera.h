#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"
#include "Collections/Deprecated/Asura_List.h"
#include "SpecialFX/EffectVolume/Asura_EffectVolume_Camera_EntityData.h"
#include "SpecialFX/EffectVolume/Asura_EffectVolume_EffectState.h"

class Asura_EffectVolume_Camera {
public:
    void Initialise();
    void Reset();
    void Shutdown();
    void Update(const Asura_Vector_3 &, unsigned int);

protected:
    void AddNewEffectStateToList(Asura_EffectVolume_EffectState *, float);
    void UpdateAllEffectStates();
    void BlendEffectVolume(unsigned int, float);
    void BlendNewEffectStateToCurrentOnes(Asura_EffectVolume_EffectState *, float);

    typedef Asura_TemplateHashTree<Asura_EffectVolume_Camera_EntityData> EntityDataContainer;
    typedef Asura_TemplateHashTree_Iterator<Asura_EffectVolume_Camera_EntityData> EntityDataIterator;
    typedef Asura_TemplateHashTree_ConstIterator<Asura_EffectVolume_Camera_EntityData> EntityDataConstIterator;
    typedef Asura_List<Asura_EffectVolume_EffectState> EffectStateList;
    typedef Asura_List_It<Asura_EffectVolume_EffectState> EffectStateIterator;
    typedef Asura_List_ConstIt<Asura_EffectVolume_EffectState> EffectStateConstIterator;

private:
    EntityDataContainer m_xEntityDataContainer;
    EffectStateList m_xEffectStateList;

    void CheckForNewEntitiesInCameraRadius(const Asura_Vector_3 &, unsigned int);
    void UpdateCurrentEntities(const Asura_Vector_3 &, unsigned int);
    Asura_EffectVolume_Camera_EntityData *CreateOrGetExistingEntityData(const unsigned int);
    bool DestroyEntityData(const unsigned int);
    Asura_EffectVolume_Camera_EntityData *FindEntityData(const unsigned int);
};






















// match: 0x012195B0
inline Asura_EffectVolume_Camera_EntityData *Asura_EffectVolume_Camera::FindEntityData(const unsigned int uHash)
{
    return m_xEntityDataContainer.GetDataByHash(uHash, true);
}
