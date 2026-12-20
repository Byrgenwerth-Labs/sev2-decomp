#pragma once

#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Vector_3;

// pdbx: 0x1E35B, 128 bytes, vtable 0x019642E8
class Asura_ServerEntity_FMVSpeaker : public Asura_ServerEntity_ActivatableWithPosition {
    friend class Asura_ServerEntity_FMVController;
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    typedef Asura_ServerEntity_ActivatableWithPosition PARENT;
    Asura_ServerEntity_FMVSpeaker(unsigned short usClassification, unsigned int uGuid);
private:
    Asura_ServerEntity_FMVSpeaker();
public:
    virtual ~Asura_ServerEntity_FMVSpeaker();
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    // match: 0x00F38370
    static Asura_ServerEntity_FMVSpeaker *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid); }
    static Asura_Hashed_List<Asura_ServerEntity_FMVSpeaker> *GetList();
protected:
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    /* 0x0058 */ float m_fInnerRange;
    /* 0x005C */ float m_fOuterRange;
public:
private:
    /* 0x0060 */ Asura_TemplateTree<unsigned int,unsigned int,Asura_TemplateTree_FastCompareFunction31Bit> m_xLinkedControllerGuids;
    static int GuidCompareFunction(const unsigned int, const unsigned int);
    void AddLinkedController(unsigned int uGuid);
    void RemoveLinkedController(unsigned int uGuid);
    void SetPosition(const Asura_Vector_3 &);
    static Asura_Hashed_List<Asura_ServerEntity_FMVSpeaker> s_xList;
};
