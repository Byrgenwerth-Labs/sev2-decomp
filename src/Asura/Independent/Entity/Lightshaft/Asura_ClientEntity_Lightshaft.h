#pragma once

#include "Entity/Asura_Entity.h"
#include "Entity/Lightshaft/Asura_ServerEntity_Lightshaft.h"

template <typename T> class Asura_Hashed_List;
class Asura_LightShaft;
class Asura_Message;

// pdbx: 0x1FB25, 256 bytes
class Asura_ClientEntity_LightShaft : public Asura_Entity_Client {
public:
    Asura_ClientEntity_LightShaft(unsigned short usClassification, unsigned int uGuid);
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    virtual ~Asura_ClientEntity_LightShaft();
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    void SetParams(const Asura_LightShaft_Parameters &xNewParams);
    void MakeClientUpdateMessage();
    Asura_LightShaft *GetLightShaft();
    void AttachToLight();
    void DetachFromLight();
protected:
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    virtual bool AllowOverwriteOnLoad() const;
public:
    typedef Asura_Entity_Client PARENT;
private:
    /* 0x000C */ Asura_LightShaft_Parameters m_xParams;
    /* 0x00DC */ bool m_bAttachedToLight;
    /* 0x00E0 */ Asura_LightShaft *m_pxLightShaft;
public:
    static Asura_Hashed_List<Asura_ClientEntity_LightShaft> *GetList();
    static Asura_ClientEntity_LightShaft *FindEntity(unsigned int uGuid);
private:
    static Asura_Hashed_List<Asura_ClientEntity_LightShaft> s_xList;
};
