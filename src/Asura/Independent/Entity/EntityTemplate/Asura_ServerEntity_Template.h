#pragma once

#include "Collections/Deprecated/Asura_HeapArray.h"
#include "Entity/Asura_Entity.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
struct Asura_TemplateEntityMessage;
class Asura_Vector_3;

// pdbx: 0x1E03A, 128 bytes, vtable 0x01956120
class Asura_ServerEntity_Template : public Asura_Entity_Server {
public:
    typedef Asura_Entity_Server PARENT;
    Asura_ServerEntity_Template(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_Template();
    static Asura_Entity *Create(const unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    // match: 0x00E69E20
    virtual bool HasClientEntities() const { return false; }
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    const Asura_HeapArray<unsigned int> &GetChildGuids() const;
    const Asura_Vector_3 &GetPosition() const;
    static unsigned int GeTemplateVersionNumber();
protected:
    // match: 0x00E69E60
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void OnStatusChanged(Asura_Entity::Status xOldStatus, Asura_Entity::Status xNewStatus);
    void TriggerInput(unsigned int uInput) const;
    void HandleProxyTriggerMessage(const Asura_Message *pxSourceMessage);
    /* 0x0028 */ int m_iNumInputs;
    /* 0x002C */ Asura_TemplateEntityMessage *m_pxInputs;
    /* 0x0030 */ int m_iNumOutputs;
    /* 0x0034 */ Asura_TemplateEntityMessage *m_pxOutputs;
    /* 0x0038 */ Asura_HeapArray<unsigned int> m_xChildGuids;
    /* 0x0040 */ Asura_HeapArray<unsigned int> m_xInitialInputsToTrigger;
    /* 0x0048 */ Asura_Vector_3 m_xPosition;
    /* 0x0054 */ Asura_Matrix_3x3 m_xOrient;
    /* 0x0078 */ bool m_bMaster;
    union {
        /* 0x007C */ unsigned int m_uFlags;
        struct {
            /* 0x007C:0 */ unsigned int m_bSentInitialMessages : 1;
            /* 0x007C:1 */ unsigned int m_bMergeWithEnvironment : 1;
        };
    };
public:
    static Asura_ServerEntity_Template *FindEntity(unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_Template> *GetList();
private:
    static Asura_Hashed_List<Asura_ServerEntity_Template> s_xList;
};
