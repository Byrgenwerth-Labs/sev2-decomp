#pragma once

#include "Entity/Asura_Entity_Renderable.h"
#include "Collections/Deprecated/Asura_List.h"
class Asura_Chunk_Memory_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Vector_3;
class Asura_VolumeGroup;
// vtable: 0x0194FAC0
// vtable: 0x0194FB30
// pdbx: 0x11BB2, 132 bytes
class Asura_ClientEntity_ObjectiveMarker : public Asura_Entity_Renderable {
public:
    virtual ~Asura_ClientEntity_ObjectiveMarker();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime); // vtable +0x40
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();




















    // match: 0x00E05A70
    virtual void Render()
    {
        ASURA_ASSERT(0, "Asura_ClientEntity_ObjectiveMarker::Render must be overriden if added to render list");
    }
    virtual void OnCreate(); // vtable +0x44
    void SetPosition(const Asura_Vector_3 &xPosition);
    void SetRange(float fRange);
    void SetAttachToGuid(unsigned int uAttachToGuid);
    // match: 0x016F6650
    unsigned int GetAttachedEntityGuid() const { return m_uAttachToGuid; }
    float GetRange() const;
    bool IsBreadcrumb() const;
    bool CanActivateFromVolume(const Asura_Vector_3 &xPosition);
    // match: 0x00E04290
    static Asura_ClientEntity_ObjectiveMarker *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    static Asura_Hashed_List<Asura_ClientEntity_ObjectiveMarker> *GetList();
    typedef void __cdecl MarkerPositionUpdateCallback(Asura_ClientEntity_ObjectiveMarker &);
    static void SetPositionUpdateCallback(void (__cdecl *)(Asura_ClientEntity_ObjectiveMarker &));
protected:
    Asura_ClientEntity_ObjectiveMarker(unsigned short usClassification);
    /* 0x0058 */ unsigned int m_uAttachToGuid;
    /* 0x005C */ float m_fRange;
    /* 0x0060 */ bool m_bInitialised;
    /* 0x0064 */ Asura_VolumeGroup *m_pxVolumeGroup;
private:
    static Asura_Hashed_List<Asura_ClientEntity_ObjectiveMarker> s_xList;
public:
    typedef Asura_Entity_Renderable PARENT;
private:
    static void (__cdecl *s_pfnPositionUpdateCallback)(Asura_ClientEntity_ObjectiveMarker &);
};
