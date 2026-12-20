#pragma once

#include "Core/MetaElements/Asura_MetaTag.h"

class Asura_MetaTag_Library {
public:
    const Asura_MetaTag *FindMetaTag(const unsigned int) const;
    Asura_MetaTag *FindMetaTag(const unsigned int);
};
