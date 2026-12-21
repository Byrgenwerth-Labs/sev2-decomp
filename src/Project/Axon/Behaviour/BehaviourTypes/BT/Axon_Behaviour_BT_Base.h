#pragma once

#include "Behaviour/Axon_Behaviour.h"
// vtable: 0x01A14020
class Axon_Behaviour_BT_Base : public Axon_Behaviour {
    typedef Axon_Behaviour PARENT;
public:
    Axon_Behaviour_BT_Base(const unsigned int, Axon_Brain &);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual bool IsBaseOrDerivativeOf(const unsigned int) const;
    virtual void HandleParams(const Axon_BehaviourParams *);
    // match: 0x0147F820
    virtual void SetBTHashID(const unsigned int uHashID) { m_uBTHashID = uHashID; }
    // match: 0x0147F870
    virtual unsigned int GetBTHashID() const { return m_uBTHashID; }
    // match: 0x0147F8B0
    virtual unsigned int GetParamsUniqueID() const { return m_uBehaviourParamsUniqueID; }
    virtual const Axon_BehaviourParams &GetParams() const;
    virtual const char *GetName() const;
private:
    unsigned int m_uBehaviourParamsUniqueID;
    unsigned int m_uBTHashID;
    mutable const Axon_BehaviourParams *m_pxParams;
    mutable Asura_String m_xName;
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};
