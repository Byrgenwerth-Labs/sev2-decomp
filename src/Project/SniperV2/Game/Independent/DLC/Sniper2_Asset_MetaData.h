#pragma once

#include "Network/DLC/Asura_DLC_Asset.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
// vtable: 0x019D67D8
template <typename T>
class Sniper2_Asset_MetaData : public Asura_DLC_Asset<T> {
    typedef Asura_DLC_Asset<T> PARENT;
public:
    static const T *GetEntryByBPHash(unsigned int uHash);
private:
    unsigned int GetUIntParam(unsigned int) const;
};



















// match: 0x015084D0
template <typename T>
const T *Sniper2_Asset_MetaData<T>::GetEntryByBPHash(unsigned int uHash)
{
    typename Asura_Collection_LinkedList<T *>::ConstIterator xItr = PARENT::GetList().BeginIteration();
    while (!xItr.IsDone()) {
        T *pxAsset = xItr.GetData();
        if (pxAsset != NULL && pxAsset->GetBlueprintHash() == uHash) {
            return pxAsset;
        }
        xItr.Next();
    }
    return NULL;
}
