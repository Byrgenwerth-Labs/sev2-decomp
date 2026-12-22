#pragma once

#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
class Asura_Message;
class Asura_Vector_3;
class Sniper2_EntityDamage_ApplyExit_ToEntity;
// vtable: 0x019EB048
// vtable: 0x019EB0B8
// pdbx: 0x24A12, 336 bytes
class Sniper2_ClientEntity_Container : public Asura_ClientEntity_Container {
public:
    typedef Asura_ClientEntity_Container PARENT;
    Sniper2_ClientEntity_Container();
    virtual ~Sniper2_ClientEntity_Container();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    void SetIgnoredForSurfaceReorientation(bool bIgnore);
    // match: 0x01536020
    bool IsIgnoredForSurfaceReorientation() const { return m_bIgnoreForSurfaceReorientation; }
    bool IsIgnoredForMoves() const;
    // match: 0x01721930
    bool IsIgnoredForCover() const { return m_bIgnoreForCover; }
    virtual void ProcessProjectCreateMessageData(unsigned int uNumBytes, const void *pData);
    virtual void PostChangeInitialisation();
    const Asura_ClientContainerInstance_Mesh *FindFromUniqueID_Mesh(unsigned int uUniqueID) const;
    Asura_ClientContainerInstance_Mesh *FindFromUniqueID_Mesh(unsigned int uUniqueID);
    virtual void GetBulletImpactCamPreferredInitialDirection(Asura_Vector_3 &xPreferredDir, const Asura_Vector_3 &xImpactPos) const; // vtable +0x50
protected:
    void UpdateIgnoredForSurfaceReorientation();
    virtual void ApplyExitEffect(const Sniper2_EntityDamage_ApplyExit_ToEntity &xExitEffect); // vtable +0x54
    /* 0x012C */ int m_iBottleIndex;
    /* 0x0130 */ bool m_bIgnoreForSurfaceReorientation;
    /* 0x0131 */ bool m_bIgnoreForMoves;
    /* 0x0132 */ bool m_bIgnoreForCover;
public:
    // match: 0x01455C70
    static Sniper2_ClientEntity_Container *FindEntity(unsigned int uGuid) {
        return static_cast<Sniper2_ClientEntity_Container *>(Asura_ClientEntity_Container::FindEntity(uGuid));
    }
};

// match: 0x017218F0
inline bool Sniper2_ClientEntity_Container::IsIgnoredForMoves() const { return m_bIgnoreForMoves; }







































// vtable: 0x019EB130
class Sniper2_Container_Functor_SetSurfaceReorientationFlag : public Asura_Container_ClientFunctor_NonConst {
public:
    // match: 0x01600CD0
    Sniper2_Container_Functor_SetSurfaceReorientationFlag(bool bIgnore) : m_bIgnoreForSurfaceReorientation(bIgnore) {}
    virtual void Process(Asura_ClientContainerInstance *pxEntry);
private:
    void ProcessMesh(Asura_ClientContainerInstance_Mesh *pxMeshInstance);
    /* 0x0008 */ bool m_bIgnoreForSurfaceReorientation;
};

// guess: Sniper2_DetailedLOS_BoneSurfaceIntersection: read by 3 modules; narrowest common header (12 readers)
// pdbx: 0xD26C, 40 bytes
struct Sniper2_DetailedLOS_BoneSurfaceIntersection {
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Vector_3 m_xNormal;
    /* 0x0018 */ unsigned int m_uSurface;
    /* 0x001C */ int m_iBoneID;
    /* 0x0020 */ float m_fDistanceToIntersection;
    /* 0x0024 */ bool m_bIsExit;
};

void Sniper2_Container_RegisterProjectContainerTypeOverides();
