#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;
namespace Asura_Navigation { class NavigationFunctor; }
namespace Asura_Navigation { class NavigationFunctorParams; }

// pdbx: 0x16B88, 144 bytes, vtable 0x019D3444
class Sniper2_BehaviourParams_BTC_CanChoosePosition : public Axon_BehaviourParams_BTC_Base {
public:
    enum {
        eCURRENT_CHUNK_VERSION = 0,
    };
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Sniper2_BehaviourParams_BTC_CanChoosePosition(const unsigned int uBehaviourType);
    virtual ~Sniper2_BehaviourParams_BTC_CanChoosePosition();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x014B5740
    // stop: .rtc$IMZ/.rtc$TMZ EXTRA (target module has no .rtc contribution; first-COMDAT association unresolved)
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x014B5790
    // stop: .rtc$IMZ/.rtc$TMZ EXTRA (target module has no .rtc contribution; first-COMDAT association unresolved)
    static const char *GetTypeNameStatic() { return "Can Choose Position"; }
    /* 0x0044 */ int m_iSearchFunctorType;
    /* 0x0048 */ int m_iSearchFunctorParamsType;
    /* 0x004C */ Asura_Navigation::NavigationFunctorParams *m_pxSFParams;
    /* 0x0050 */ Axon_MetaValue m_xBasePosition;
    /* 0x0070 */ Axon_MetaValue m_xResultantPosition;
private:
    Asura_Navigation::NavigationFunctor *CreateNavigationFunctor(const int iType) const;
    void DestroyNavigationFunctor(Asura_Navigation::NavigationFunctor *pxFunctor) const;
public:
};
