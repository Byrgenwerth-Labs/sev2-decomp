#pragma once

#include "Entity/Asura_Entity.h"
#include "Entity/DynamicLight/Asura_ServerEntity_DynamicLight.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_LightShaft;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Photon;
class Asura_Vector_3;



class Asura_ClientEntity_DynamicLight_State : public Asura_ServerEntity_DynamicLight_State {
public:
    void UpdateCurrentRGB(const Asura_DynamicLight_Parameters &xParams);
    /* 0x0058 */ float m_fRed;
    /* 0x005C */ float m_fGreen;
    /* 0x0060 */ float m_fBlue;
    /* 0x0064 */ float m_fRangeScale;
    /* 0x0068 */ Asura_Vector_3 m_xPos;
    /* 0x0074 */ Asura_Matrix_3x3 m_xOrient;
    /* 0x0098 */ float m_fStrobeTimer;
};
// vtable: 0x0194A640
// vtable: 0x0194A6B0
class Asura_ClientEntity_DynamicLight : public Asura_Entity_Client {
public:
    Asura_ClientEntity_DynamicLight(unsigned short usClassification, unsigned int uGuid);
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    virtual ~Asura_ClientEntity_DynamicLight();
    void ReadFromClientCreateStream(Asura_Chunk_Stream &xStream);
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    void SetParams(const Asura_DynamicLight_Parameters &xNewParams);
    void UpdateParams();
    void MakeClientUpdateMessage();
    virtual void PostCreateInitialise();
    void RenderLightVolume();
    void SetPositionAndOrientation(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xMat);
    void UpdatePositionAfterEntityUpdate();
    void SetState(Asura_ClientEntity_DynamicLight_State *pxState);
    Asura_ClientEntity_DynamicLight_State *GetState();
    bool CastsEnvironmentShadow() const;
    ASURA_DYNAMICLIGHT_TYPE GetDynamicLightType() const;
    const Asura_DynamicLight_Parameters &GetDynamicLightParams() const;
    int GetDynamicLightSourceHandle() const;
    const Asura_Vector_3 &GetDynamicLightPosition() const;
    const Asura_Matrix_3x3 &GetDynamicLightOrientation() const;
    const Asura_Photon *GetPhotonPtr() const;
    void SetCSMStrength(float);
    void SetCSMLimit(float);
protected:
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    virtual bool AllowOverwriteOnLoad() const;
    void UpdateLightShaft();
    void UpdateCorona();
    void UpdateLightColourAndRange();
    void UpdatePosition();
    void SetSleeping(bool bSleep);
    bool ShouldUpdate();
private:
    /* 0x000C */ Asura_ClientEntity_DynamicLight_State m_xState;
    /* 0x00A8 */ Asura_DynamicLight_Parameters m_xParams;
    /* 0x020C */ Asura_Photon *m_pxPhoton;
    /* 0x0210 */ int m_iCoronaHandle;
    /* 0x0214 */ unsigned int m_uLightShaftGUID;
    /* 0x0218 */ Asura_LightShaft *m_pxLightShaft;
public:
    typedef Asura_Entity_Client PARENT;
    // match: 0x00D83E30
    static Asura_Hashed_List<Asura_ClientEntity_DynamicLight> *GetList() { return &s_xList; }
    static Asura_ClientEntity_DynamicLight *FindEntity(unsigned int uGuid);
private:
    static Asura_Hashed_List<Asura_ClientEntity_DynamicLight> s_xList;
};


































// match: 0x00DB8350
inline bool Asura_ClientEntity_DynamicLight::AllowOverwriteOnLoad() const { return true; }


































// match: 0x00D37280
inline Asura_ClientEntity_DynamicLight *Asura_ClientEntity_DynamicLight::FindEntity(unsigned int uGuid)
{
    return s_xList.FindEntity(uGuid, true);
}
