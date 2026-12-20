#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;
namespace Asura_Navigation { class NavigationFunctor; }
namespace Asura_Navigation { class NavigationFunctorParams; }

// vtable: 0x01A20F08
// pdbx: 0x48DE, 48 bytes, vtable 0x01A20F08
class Axon_BehaviourParams_BTD_ModifyPathFind : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_ModifyPathFind(const unsigned int uBehaviourType);
    virtual ~Axon_BehaviourParams_BTD_ModifyPathFind();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;























    // match: 0x0186DE30
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0186DE80
    static const char *GetTypeNameStatic() { return "Modify Path Find"; }
    /* 0x0020 */ int m_iPathFindFunctorType;
    /* 0x0024 */ int m_iPathFindFunctorParamsType;
    /* 0x0028 */ Asura_Navigation::NavigationFunctorParams *m_pxPFFParams;
    /* 0x002C */ int m_iRefineFunctorType;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    Asura_Navigation::NavigationFunctor *CreateNavigationFunctor(const int iType);
    void DestroyNavigationFunctor(Asura_Navigation::NavigationFunctor *pxFunctor);
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
};
