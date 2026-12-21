#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Sniper2_Enums.h"

class Asura_Vector_2;
struct Sniper2_LoadingScreen_ObjectiveInfo;
struct Sniper2_LoadingScreen_StartPoint;




























// pdbx: 0x24B64, 124 bytes
class Sniper2_Actor_Map {
public:
    struct xMTDot {
        /* 0x0000 */ unsigned int uActorGuid;
        /* 0x0004 */ Asura_Vector_2 xPosition;
        /* 0x000C */ Asura_Vector_2 xAimDir;
        /* 0x0014 */ unsigned int uIcon;
        /* 0x0018 */ unsigned int uColour;
    };
    typedef Sniper2_Actor_Map::xMTDot TRACKER_DOT;
    static void DoInitialise();
    static void AddCmds();
    static void AddVars();
    static void Shutdown();
    static bool Cmd_ZoomIn(bool bHelp);
    static bool Cmd_ZoomOut(bool bHelp);
    static bool Cmd_PanUp(bool bHelp);
    static bool Cmd_PanDown(bool bHelp);
    static bool Cmd_PanLeft(bool bHelp);
    static bool Cmd_PanRight(bool bHelp);
    static void DoRender();
    static void InitialiseLoadingScreenObjectiveDots(const Sniper2_LoadingScreen_ObjectiveInfo &xObjective);
    static void InitialiseLoadingScreenPlayerPositionDots(const Asura_Collection_Vector<Sniper2_LoadingScreen_StartPoint> &xStartPoints);
    // match: 0x0165B720
    static void SetMenuPageID(GUIMENU_ID uMenuPageID)
    {
        if (s_pxMap != NULL) {

            s_pxMap->m_uMenuPageID = uMenuPageID;
        }
    }
private:
    Sniper2_Actor_Map();
    ~Sniper2_Actor_Map();
    void Initialise();
    void InitialiseFromBlueprint();
    void InitilaseEnemyDots();
    void InitialiseObjectiveDots();
    void InitialisePlayerDots();
    void Clamp();
    void CalculateUVs();
    void WorldSpaceToTextureSpace(Asura_Vector_2 &xCoordsToConvert);
    void Render();
    void RenderDots(Asura_Collection_Vector<Sniper2_Actor_Map::xMTDot> &xList);
    void RenderDot(Sniper2_Actor_Map::xMTDot &xDot);
    bool CanRenderDot(const Sniper2_Actor_Map::xMTDot &xDot) const;
    static Sniper2_Actor_Map *s_pxMap;
    /* 0x0000 */ Asura_Collection_Vector<Sniper2_Actor_Map::xMTDot> m_xEnemyList;
    /* 0x0010 */ Asura_Collection_Vector<Sniper2_Actor_Map::xMTDot> m_xObjectivesList;
    /* 0x0020 */ Asura_Collection_Vector<Sniper2_Actor_Map::xMTDot> m_xPlayerList;
    /* 0x0030 */ unsigned int m_uMapTextureHash;
    /* 0x0034 */ GUIMENU_ID m_uMenuPageID;
    /* 0x0038 */ STORED_WIDGETS m_uCurrentMapImage;
    /* 0x003C */ Asura_Vector_2 m_xTLSS;
    /* 0x0044 */ Asura_Vector_2 m_xBRSS;
    /* 0x004C */ Asura_Vector_2 m_xMapTopLeft;
    /* 0x0054 */ Asura_Vector_2 m_xMapBottomRight;
    /* 0x005C */ Asura_Vector_2 m_xMapTopLeftMax;
    /* 0x0064 */ Asura_Vector_2 m_xMapBottomRightMax;
    /* 0x006C */ float m_fMinRange;
    /* 0x0070 */ float m_fZoomDelta;
    /* 0x0074 */ float m_fPanDelta;
    /* 0x0078 */ bool m_bCurrentlyDisplayingOfficialMap;
};

// guess: Sniper2_LoadingScreen_ObjectiveInfo: read by 2 modules; narrowest common header (4 readers)
// pdbx: 0x24B6C, 116 bytes
struct Sniper2_LoadingScreen_ObjectiveInfo {
    /* 0x0000 */ unsigned int m_uObjectiveNumber;
    /* 0x0004 */ unsigned int m_uTextPage;
    /* 0x0008 */ unsigned int m_uTextID;
    /* 0x000C */ unsigned int m_uTargetValue;
    /* 0x0010 */ unsigned int m_uMarkerCount;
    /* 0x0014 */ Asura_Vector_3 m_axMarkerPositions[8];
};
