#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Entity/Locations/OrientedNode/Asura_ServerNode_OrientedNode.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Vector_3;
// guess: SNIPER_FOV_SECTOR: read by 7 modules; narrowest common header (7 readers)
// pdbx: 0x154A3, 4 bytes
enum SNIPER_FOV_SECTOR {
    SNIPER_FOV_SECTOR_NNE = 0,
    SNIPER_FOV_SECTOR_ENE = 1,
    SNIPER_FOV_SECTOR_ESE = 2,
    SNIPER_FOV_SECTOR_SSE = 3,
    SNIPER_FOV_SECTOR_SSW = 4,
    SNIPER_FOV_SECTOR_WSW = 5,
    SNIPER_FOV_SECTOR_WNW = 6,
    SNIPER_FOV_SECTOR_NNW = 7,
    MAX_SNIPER_FOV_SECTORS = 8,
};

// guess: SNIPER_FOV_SECTOR_POSTURE: read by 7 modules; narrowest common header (7 readers)
// pdbx: 0x154A5, 4 bytes
enum SNIPER_FOV_SECTOR_POSTURE {
    SNIPER_FOV_STAND = 0,
    SNIPER_FOV_CROUCH = 1,
    SNIPER_FOV_PRONE = 2,
    NUMBER_OF_FOV_POSTURES = 3,
};

// guess: Sniper_Point_FOV_Sector: read by 7 modules; narrowest common header (7 readers)
// pdbx: 0x15507, 32 bytes
struct Sniper_Point_FOV_Sector {
    /* 0x0000 */ int iSectorNo;
    /* 0x0004 */ bool bActive;
    /* 0x0008 */ Asura_Vector_3 xFOVDir1;
    /* 0x0014 */ Asura_Vector_3 xFOVDir2;
};
// vtable: 0x019ECF78
class Sniper2_ServerNode_SniperPoint : public Asura_ServerNode_OrientedNode {
public:
    typedef Asura_ServerNode_OrientedNode PARENT;
    Sniper2_ServerNode_SniperPoint(unsigned int uGuid);
    virtual ~Sniper2_ServerNode_SniperPoint();
    static void CreateFromChunkStream(unsigned int uGUID, Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;




























    // match: 0x0150EAC0
    static Asura_Entity *Create(unsigned int uGuid) { return new Sniper2_ServerNode_SniperPoint(uGuid); }
    static Sniper2_ServerNode_SniperPoint *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); } // match: 0x014823E0
    static const Asura_Hashed_List<Sniper2_ServerNode_SniperPoint> *GetList();
    // match: 0x0149ADA0
    float GetExposure() const { return m_fExposure; }
    bool GetRandomDirectionInSector(SNIPER_FOV_SECTOR_POSTURE ePosture, const int iSectorNo, Asura_Vector_3 &xDirection);
    bool HasActiveSectorsForPosture(const SNIPER_FOV_SECTOR_POSTURE ePosture) const;
    bool HasPostureForSectorWithThisDirection(const SNIPER_FOV_SECTOR_POSTURE ePosture, const Asura_Vector_3 &xDirection, SNIPER_FOV_SECTOR &eSector) const;
    SNIPER_FOV_SECTOR GetRandomActiveSector(const SNIPER_FOV_SECTOR_POSTURE ePosture, const Asura_Vector_3 &xDirection) const;
    bool CanUsePostureInSector(const SNIPER_FOV_SECTOR_POSTURE ePosture, const int iSectorNo) const;
    float GetHeightModForPosture(const SNIPER_FOV_SECTOR_POSTURE ePosture) const;
    SNIPER_FOV_SECTOR_POSTURE GetLowestPostureInStartSector() const;
    bool IsTargetVisibleFromThisSniperPoint(const unsigned int uTargetGuid, const unsigned int uOccupierGuid, SNIPER_FOV_SECTOR &eSector, SNIPER_FOV_SECTOR_POSTURE &ePosture) const;
    bool IsTargetVisibleFromLinkedSniperPoint(const unsigned int uTargetGuid, unsigned int &uLinkedSniperPointGuid, SNIPER_FOV_SECTOR &eSector, SNIPER_FOV_SECTOR_POSTURE &ePosture) const;
    float GetScore() const;
    void IncrementNumberOfKillsAtThisPoint();
    void IncrementNumberOfBotDeathsAtThisPoint();
    unsigned int GetNumLinkedSniperPoints() const;
    unsigned int GetLinkedSniperPointGuid(const unsigned int uIndex) const;
    static Sniper2_ActorStance GetActorStanceEnumFromSniperPointPosture(const SNIPER_FOV_SECTOR_POSTURE ePosture);
    static SNIPER_FOV_SECTOR_POSTURE GetSniperPointPostureFromActorStanceEnum(const Sniper2_ActorStance eStance);
protected:
    void CalculateFOVSectors(const SNIPER_FOV_SECTOR_POSTURE ePosture, const Asura_Vector_3 &xPosition);
    bool AdjustFeildOfView(const SNIPER_FOV_SECTOR_POSTURE ePosture, const int iAngle, Asura_Vector_3 &xAdjustDir);
    void GenerateSectors(Sniper_Point_FOV_Sector *pxSector, const bool bPostureActive);
    SNIPER_FOV_SECTOR IsTargetPositionWithinActiveSector(const SNIPER_FOV_SECTOR_POSTURE ePosture, const Asura_Vector_3 &xTargetPosition) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 10;
public:
private:
    /* 0x0050 */ int m_uNumberOfKillsAtThisPoint;
    /* 0x0054 */ int m_uNumberOfBotDeathsAtThisPoint;
    /* 0x0058 */ float m_fBaseScore;
    /* 0x005C */ float m_fExposure;
    /* 0x0060 */ float m_fDesirablity;
    /* 0x0064 */ float m_fEffectRadius;
    /* 0x0068 */ unsigned int m_uWaypointID;
    /* 0x006C */ bool m_bUserDisabledSectors;
    /* 0x006D */ bool m_bDisableSector[8];
    /* 0x0075 */ bool m_bDisablePosture[3];
    /* 0x0078 */ Sniper_Point_FOV_Sector m_xSectors[3][8];
    /* 0x0378 */ unsigned int m_uLinkedPointsGuid[10];
    static Asura_Hashed_List<Sniper2_ServerNode_SniperPoint> s_xList;
};
