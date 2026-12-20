#pragma once

#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Core/Asura_HashedList.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"

class Asura_Blueprint;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_ClientEntity_Objective;
class Asura_Message;
class Asura_NetMsg;
class Asura_Objective_MessageBlock;

// guess: ASURA_OBJECTIVE_STATE: read by 21 modules; narrowest common header (21 readers)
// pdbx: 0x11A58, 4 bytes
enum ASURA_OBJECTIVE_STATE {
    ASURA_OBJECTIVE_PENDING = 0,
    ASURA_OBJECTIVE_READY = 1,
    ASURA_OBJECTIVE_COMPLETE = 2,
    ASURA_OBJECTIVE_FAILED = 3,
    ASURA_OBJECTIVE_SKIPPED = 4,
    ASURA_OBJECTIVE_NUM_STATES = 5,
};

static const unsigned int uASURA_OBJECTIVE_NUM_MARKERS = 8;
// vtable: 0x0194FD90
// pdbx: 0x11B20, 116 bytes, vtable 0x0194FD90
class Asura_ServerEntity_Objective : public Asura_Entity_Server {
    friend class Asura_Message_Objective_ClientUpdate;
public:
    typedef Asura_Entity_Server PARENT;
    Asura_ServerEntity_Objective(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_Objective();
    static Asura_Entity *Create(unsigned int uGuid);
    static void Create(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static const Asura_Hashed_List<Asura_ServerEntity_Objective> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x00E072B0
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Update();
    // match: 0x00E072F0
    virtual bool GetHasCreateMessage() const { return true; }
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const; // vtable +0x7C
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    // match: 0x00E09260
    ASURA_OBJECTIVE_STATE GetObjectiveState() const { return m_eObjectiveState; }
    unsigned int GetTextHash() const;
    unsigned int GetTextPage() const;
    unsigned int GetObjectiveNumber() const;
    // match: 0x00E092A0
    unsigned int GetTargetValue() const { return m_uTargetValue; }
    // match: 0x00E09390
    unsigned int GetCurrentValue() const { return m_uCurrentValue; }
    // match: 0x00E093D0
    bool IsUpdatingTimer() const { return m_bUpdatingTimer; }
    // match: 0x00E09410
    float GetEndTime() const { return m_fObjectiveEndTime; }
    // match: 0x00E09450
    float GetObjectiveTime() const { return m_fObjectiveTime; }
    void IncrementValue();
    void SetTargetValue(unsigned int);
    unsigned int GetMarker(unsigned int uIndex) const;
    const Asura_Collection_Vector<unsigned int> &GetMarkers() const;
    unsigned int GetNumMarkers() const;
protected:
    virtual void MakeClientUpdateMessage();
    virtual void OnEntityActivateMessage();
    virtual void RequestObjectiveState(ASURA_OBJECTIVE_STATE eObjectiveState); // vtable +0x80
    void CalculateClientTimer();
    void UpdateClientTimer();
    /* 0x0028 */ ASURA_OBJECTIVE_STATE m_eObjectiveState;
    /* 0x002C */ unsigned int m_uTextHash;
    /* 0x0030 */ unsigned int m_uTextPage;
    /* 0x0034 */ unsigned int m_uObjectiveNumber;
    /* 0x0038 */ unsigned int m_uCurrentValue;
    /* 0x003C */ unsigned int m_uTargetValue;
    /* 0x0040 */ float m_fObjectiveTime;
    /* 0x0044 */ float m_fObjectiveEndTime;
    /* 0x0048 */ float m_fCurrentTime;
    /* 0x004C */ float m_fCurrentGameTimeScale;
    /* 0x0050 */ float m_fTimerSpeed;
    /* 0x0054 */ bool m_bTimerCountingUp;
    /* 0x0055 */ bool m_bCompleteOnTimer;
    /* 0x0056 */ bool m_bUpdatingTimer;
    /* 0x0057 */ bool m_bDisplayPermanently;
    /* 0x0058 */ bool m_bDisplayOnUpdate;
    /* 0x005C */ Asura_Collection_Vector<unsigned int> m_xMarkers;
    /* 0x006C */ Asura_Objective_MessageBlock *m_pxMessageBlocks;
    /* 0x0070 */ unsigned int m_uNumMessageBlocks;
    static const unsigned int uCURRENT_CHUNK_VERSION = 7;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION = 0;
private:
    static Asura_Hashed_List<Asura_ServerEntity_Objective> s_xList;
};

// pdbx: 0x11B49, 24 bytes
class Asura_Message_Objective_ClientUpdate {
public:
    void FillInObjective(const Asura_ServerEntity_Objective *pxObjective);
    void FillOutObjective(Asura_ClientEntity_Objective *pxObjective) const;
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x00E096D0
    static unsigned char GetNumFields() { return 6; }
private:
    /* 0x0000 */ unsigned char m_ucObjectiveState;
    /* 0x0004 */ unsigned int m_uCurrentValue;
    /* 0x0008 */ bool m_bUpdatingTimer;
    /* 0x000C */ float m_fObjectiveEndTime;
    /* 0x0010 */ float m_fAssociatedTimeScale;
    /* 0x0014 */ float m_fObjectiveTime;
};

// match: 0x00E0A130
static Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_Collection_Vector<unsigned int> &xVector)
{
    Asura_CollectionHelper_Serialisation::ReadFromChunkStream(xVector, xStream);
    return xStream;
}

// match: 0x00E08B30
static Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_Collection_Vector<unsigned int> &xVector)
{
    Asura_CollectionHelper_Serialisation::WriteToChunkStream(xVector, xStream);
    return xStream;
}

// guess: Asura_Objective_MessageBlock: out-of-line functions in Asura_ServerEntity_Objective.cpp (1)
// pdbx: 0x11B3D, 12 bytes
class Asura_Objective_MessageBlock {
public:
    Asura_Objective_MessageBlock();
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ float m_fTime;
    /* 0x0008 */ Asura_Entity_StaticMessageBlock m_xMessageBlock;
    union {
        /* 0x000A */ unsigned short m_usFlags;
        struct {
            /* 0x000A:0 */ unsigned short m_bActive : 1;
            /* 0x000A:1 */ unsigned short m_bTimeLeft : 1;
            /* 0x000A:2 */ unsigned short m_usSpareBits : 14;
        };
    };
};

// match: 0x00E03DE0
static Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_Collection_Vector<unsigned int> &xMarkers)
{
    Asura_CollectionHelper_Serialisation::ReadFromChunkStream<Asura_Collection_Vector<unsigned int> >(xMarkers, xStream);
    return xStream;
}
