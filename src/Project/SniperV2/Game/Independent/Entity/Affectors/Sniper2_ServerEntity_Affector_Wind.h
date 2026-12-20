#pragma once

#include "Entity/Asura_Entity.h"
#include "Core/Asura_HashedList.h"

class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Vector_3;

// vtable: 0x019EE508
// pdbx: 0x152F8, 96 bytes, vtable 0x019EE508
class Sniper2_ServerEntity_Affector_Wind : public Asura_Entity_Server {
public:
    static Asura_Entity *Create(unsigned int uGuid);
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void PostLoadInitialise();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Update();











    // match: 0x0162BEF0
    virtual bool GetHasCreateMessage() const { return true; }
    // match: 0x0162BF30
    virtual bool CanBeSavedToChunk() const { return true; }
    static Sniper2_ServerEntity_Affector_Wind *FindEntity(unsigned int);
    void SetDirection(Asura_Vector_3 &);
    const Asura_Vector_3 &GetVelocity() const;
    float GetSpeed();
protected:
    Sniper2_ServerEntity_Affector_Wind(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_Affector_Wind();
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    virtual void MakeClientUpdateMessage();
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_Affector_Wind> s_xList;
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
    /* 0x0028 */ float m_fCurrentWindSpeed;
    /* 0x002C */ float m_fLastGustAttempt;
    /* 0x0030 */ float m_fWindSpeedToMoveTo;
    /* 0x0034 */ float m_fBeginDriftWindSpeed;
    /* 0x0038 */ float m_fDriftRateTime;
    /* 0x003C */ float m_fDriftRateTimer;
    /* 0x0040 */ float m_fDriftPauseTimer;
    /* 0x0044 */ bool m_bGusting;
    /* 0x0048 */ Asura_Vector_3 m_xVelocity;
    /* 0x0054 */ Asura_Vector_3 m_xDirection;
    static Sniper2_ServerEntity_Affector_Wind *s_pxWindInstance;
public:
    typedef Asura_Entity_Server PARENT;
};
