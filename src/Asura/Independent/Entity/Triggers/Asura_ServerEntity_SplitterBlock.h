#pragma once

#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"

class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_Message;
struct Asura_SplitterBlockOutput;

// pdbx: 0x1E110, 68 bytes, vtable 0x01959158
class Asura_ServerEntity_SplitterBlock : public Asura_ServerEntity_Activatable {
public:
    typedef Asura_ServerEntity_Activatable PARENT;
    Asura_ServerEntity_SplitterBlock(unsigned short usClassification);
    Asura_ServerEntity_SplitterBlock(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_SplitterBlock();
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    unsigned int GetNumberOfOutputs() const;
    const Asura_SplitterBlockOutput *GetOutputs() const;
    Asura_SplitterBlockOutput *GetOutputs();
    bool HasTimerArray() const;
    // match: 0x00E8B830
    bool NeedsTimerArray() const { return (m_uNumberOfOutputs != 0) && (m_uSplitterFlags & 4) && !(m_uSplitterFlags & 0x100); }
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_Entity *Create(const unsigned int uGuid);
protected:
    virtual void OnTrigger();
    virtual void OnDeactivation();
    void TriggerOutput(int iIndex, bool bDelayOutput);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0028 */ float m_fOutputMinDelayTime;
    /* 0x002C */ float m_fOutputMaxDelayTime;
    /* 0x0030 */ unsigned int m_uSplitterFlags;
    /* 0x0034 */ unsigned int m_uNumberOfOutputs;
    /* 0x0038 */ Asura_SplitterBlockOutput *m_pxOutputs;
    /* 0x003C */ float *m_pfOutputTimers;
    /* 0x0040 */ unsigned int m_uNextOutputToTrigger;
};

// guess: Asura_SplitterBlockOutput: out-of-line functions in Asura_ServerEntity_SplitterBlock.cpp (1)
// pdbx: 0x1E115, 8 bytes
struct Asura_SplitterBlockOutput {
    void SetDefaultValues();
    /* 0x0000 */ Asura_Entity_StaticMessageBlock m_xMessageBlock;
    union {
        /* 0x0002 */ unsigned short m_usFlags;
        struct {
            /* 0x0002:0 */ unsigned short m_bActive : 1;
            /* 0x0002:1 */ unsigned short m_usSpareBits : 15;
        };
    };
    /* 0x0004 */ unsigned int m_uWeight;
};
