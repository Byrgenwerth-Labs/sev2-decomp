#pragma once

#include "Network/DLC/Asura_DLC_Asset.h"

template <typename T>
class Sniper2_Asset_MetaData : public Asura_DLC_Asset<T> {
    typedef Asura_DLC_Asset<T> PARENT;
public:
    static const T *GetEntryByBPHash(unsigned int);
private:
    unsigned int GetUIntParam(unsigned int) const;
};
