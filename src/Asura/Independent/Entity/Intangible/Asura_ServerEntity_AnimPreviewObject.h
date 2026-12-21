#pragma once

#include "Entity/Asura_Entity_Classification.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_String;

// pdbx: 0x1FBFB, 124 bytes, vtable 0x0194B428
class Asura_ServerEntity_AnimPreviewObject : public Asura_Entity_Server {
public:
    enum {
        CURRENT_CHUNK_VERSION = 3,
    };
    typedef Asura_Entity_Server PARENT;
    typedef Asura_Collection_Vector<Asura_String> AnimCollection;
    typedef Asura_Collection_Vector<unsigned int> SkinCollection;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    unsigned int GetSkinIDByIndex(unsigned int uIndex) const;
    unsigned int GetAnimIDByIndex(unsigned int uIndex) const;
    const char *GetAnimNameByIndex(unsigned int uIndex) const;
    void SetSkinID(unsigned int uSkinID, unsigned int uIndex);
    static Asura_ServerEntity_AnimPreviewObject *FindEntity(unsigned int);
    static Asura_Hashed_List<Asura_ServerEntity_AnimPreviewObject> *GetList();
protected:
    Asura_ServerEntity_AnimPreviewObject(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_AnimPreviewObject();
    /* 0x0028 */ Asura_Collection_Vector<unsigned int> m_xSkinList;
    /* 0x0038 */ Asura_Collection_Vector<Asura_String> m_xAnimList;
    /* 0x0048 */ Asura_Vector_3 m_xPosition;
    /* 0x0054 */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x0078 */ unsigned int m_uCurrentAnimIndex;
    static Asura_Hashed_List<Asura_ServerEntity_AnimPreviewObject> s_xList;
public:
    // match: 0x00DC6540
    virtual bool CanBeSavedToChunk() const { return true; }









public:
    // match: 0x00D78E50
    static Asura_Entity *Create(unsigned int uGuid) { return new Asura_ServerEntity_AnimPreviewObject(AsuraEntityClass_AnimPreviewObject, uGuid); }
};
