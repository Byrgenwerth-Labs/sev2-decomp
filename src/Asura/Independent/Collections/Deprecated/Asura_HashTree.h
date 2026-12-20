#pragma once

#include "Collections/Deprecated/Asura_TemplateTree.h"

template <class DATA>
class Asura_TemplateHashTree : public Asura_TemplateTree<unsigned int, DATA, Asura_TemplateTree_DefaultCompareFunction> {
    typedef Asura_TemplateTree<unsigned int, DATA, Asura_TemplateTree_DefaultCompareFunction> PARENT;
public:
    Asura_TemplateHashTree() : PARENT() { }
    DATA *GetDataByName(const char *) const;
    DATA *GetDataByHash(const unsigned int uHash, const bool bSearchParents = true) const { return PARENT::GetData(uHash, bSearchParents); }
    bool DeleteNodeByHash(const unsigned int uHash) { return PARENT::DeleteNode(uHash); }
    bool ReplaceHash(const unsigned int, const unsigned int);
    unsigned int *MakeHashList() const;
};
