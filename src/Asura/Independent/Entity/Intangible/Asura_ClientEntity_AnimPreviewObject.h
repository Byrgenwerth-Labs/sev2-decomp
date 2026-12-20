#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Entity/Asura_Entity_Renderable.h"

class Asura_Animation;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_String;

// guess: Asura_ClientEntity_AnimPreviewObject: out-of-line functions in Asura_ClientEntity_AnimPreviewObject.cpp (17)
// pdbx: 0x1FC49, 212 bytes
class Asura_ClientEntity_AnimPreviewObject : public Asura_Entity_Renderable {
public:
    typedef Asura_Entity_Renderable PARENT;
    virtual void Update();
    virtual void Render();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const;
    virtual void SetTexturePriority();
    virtual void RenderShadow();
    virtual bool HasShadow();
    void NextAnim();
    void PrevAnim();
    void TogglePauseAnim();
    static Asura_ClientEntity_AnimPreviewObject *GetPreviewObjectNearCamera(const float fTestDistance);
    static Asura_Entity *CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_ClientEntity_AnimPreviewObject *FindEntity(unsigned int);
    static Asura_Hashed_List<Asura_ClientEntity_AnimPreviewObject> *GetList();
protected:
    Asura_ClientEntity_AnimPreviewObject(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ClientEntity_AnimPreviewObject();
    unsigned int GetSkinIDByIndex(unsigned int uIndex) const;
    unsigned int GetAnimIDByIndex(unsigned int uIndex) const;
    const char *GetAnimNameByIndex(unsigned int uIndex) const;
    /* 0x0058 */ Asura_Collection_Vector<unsigned int> m_xSkinList;
    /* 0x0068 */ Asura_Collection_Vector<Asura_String> m_xAnimList;
    /* 0x0078 */ Asura_Animation *m_pxAnimation;
    /* 0x007C */ Asura_Vector_3 m_xPosition;
    /* 0x0088 */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x00AC */ unsigned int m_uCurrentAnimIndex;
    /* 0x00B0 */ bool m_bPaused;
    /* 0x00B4 */ unsigned int m_uAnimControllerID;
    static Asura_Hashed_List<Asura_ClientEntity_AnimPreviewObject> s_xList;
};
