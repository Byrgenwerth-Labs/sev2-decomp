#include "Actor/Sniper2_Actor_Map.h"
#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Sniper2_Enums.h"
#include "Core/Sniper2_Maths.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Objective/Asura_ClientEntity_Objective.h"
#include "Entity/Objective/Asura_ClientEntity_ObjectiveMarker.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "FrontEnd/Sniper2_FrontEnd_InGame.h"
#include "FrontEnd/Sniper2_Frontend_LoadingScreen.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "Interface/Asura_CommandConsole.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"

// data: 0x01E67E38
Sniper2_Actor_Map *Sniper2_Actor_Map::s_pxMap = NULL;


































// match: 0x017187B0
// Sniper2_Actor_Map::Sniper2_Actor_Map
Sniper2_Actor_Map::Sniper2_Actor_Map()
    : m_uMapTextureHash(0u), m_uMenuPageID(GUIMENU_ID_MAP), m_uCurrentMapImage(MAP_IMAGE_OFFICIAL), m_xTLSS(0.0f, 0.0f), m_xBRSS(1.0f, 1.0f), m_xMapTopLeft(0.0f, 0.0f), m_xMapBottomRight(0.0f, 0.0f), m_xMapTopLeftMax(0.0f, 0.0f), m_xMapBottomRightMax(0.0f, 0.0f), m_fMinRange(0.0f), m_fZoomDelta(0.0f), m_fPanDelta(0.0f), m_bCurrentlyDisplayingOfficialMap(true)
{
    Sniper2_Actor_Map::s_pxMap = this;
}
// match: 0x01718950
// Sniper2_Actor_Map::~Sniper2_Actor_Map
Sniper2_Actor_Map::~Sniper2_Actor_Map()
{
    m_xEnemyList.Release();
    m_xObjectivesList.Release();
    m_xPlayerList.Release();
}
// match: 0x017189E0
// Sniper2_Actor_Map::AddCmds
void Sniper2_Actor_Map::AddCmds()
{
    Asura_CommandConsole::AddCmd(L"Sniper2.Map.ZoomIn", Sniper2_Actor_Map::Cmd_ZoomIn);
    Asura_CommandConsole::AddCmd(L"Sniper2.Map.ZoomOut", Sniper2_Actor_Map::Cmd_ZoomOut);
    Asura_CommandConsole::AddCmd(L"Sniper2.Map.PanUp", Sniper2_Actor_Map::Cmd_PanUp);
    Asura_CommandConsole::AddCmd(L"Sniper2.Map.PanDown", Sniper2_Actor_Map::Cmd_PanDown);
    Asura_CommandConsole::AddCmd(L"Sniper2.Map.PanLeft", Sniper2_Actor_Map::Cmd_PanLeft);
    Asura_CommandConsole::AddCmd(L"Sniper2.Map.PanRight", Sniper2_Actor_Map::Cmd_PanRight);
}
// match: 0x01718AB0
// Sniper2_Actor_Map::AddVars
void Sniper2_Actor_Map::AddVars()
{
    if (Sniper2_Actor_Map::s_pxMap != NULL) {
        Asura_CommandConsole::AddVar(L"Sniper2.Map.DisplayingOfficialMap", &Sniper2_Actor_Map::s_pxMap->m_bCurrentlyDisplayingOfficialMap);
    }
}
// match: 0x01718B20
// Sniper2_Actor_Map::Shutdown
void Sniper2_Actor_Map::Shutdown()
{
    if (Sniper2_Actor_Map::s_pxMap != NULL) {
        delete Sniper2_Actor_Map::s_pxMap;
        Sniper2_Actor_Map::s_pxMap = NULL;
    }
}
// match: 0x01718C40
// Sniper2_Actor_Map::Clamp
void Sniper2_Actor_Map::Clamp()
{
    Asura_Vector_2 xDesiredExtents = m_xMapBottomRight - m_xMapTopLeft;
    float fAspectRation = xDesiredExtents.y / xDesiredExtents.x;
    if (m_xMapTopLeftMax.x > m_xMapTopLeft.x) {
        m_xMapTopLeft.x = m_xMapTopLeftMax.x;
    } else { } // RULE-EXCEPTION: R17, the original's empty else (no line entry); without it match.exe --diff gives CRC, $LN base +1
    if (m_xMapBottomRight.x > m_xMapBottomRightMax.x) {
        m_xMapBottomRight.x = m_xMapBottomRightMax.x;
    } else { } // RULE-EXCEPTION: R17, the original's empty else (no line entry); without it match.exe --diff gives CRC, $LN base +1
    if (m_xMapTopLeft.y > m_xMapTopLeftMax.y) {
        m_xMapTopLeft.y = m_xMapTopLeftMax.y;
    }
    if (m_xMapBottomRightMax.y > m_xMapBottomRight.y) {
        m_xMapBottomRight.y = m_xMapBottomRightMax.y;
    }
    Asura_Vector_2 xCurrentExtents = m_xMapBottomRight - m_xMapTopLeft;
    float fCurrentAspectRation = xCurrentExtents.y / xCurrentExtents.x;
    if (fCurrentAspectRation > fAspectRation) {
        float fNewHeight = 1.0f * xDesiredExtents.y / 1.0f;
        if (m_xMapTopLeft.y == m_xMapTopLeftMax.y) {
            m_xMapBottomRight.y = m_xMapTopLeftMax.y + fNewHeight;
        } else {
            m_xMapTopLeft.y = m_xMapBottomRightMax.y - fNewHeight;
        }
        return;
    }
    if (fAspectRation > fCurrentAspectRation) {
        float fNewWidth = 1.0f * xDesiredExtents.x / 1.0f;
        if (m_xMapTopLeft.x == m_xMapTopLeftMax.x) {
            m_xMapBottomRight.x = m_xMapTopLeftMax.x + fNewWidth;
            return;
        }
        m_xMapTopLeft.x = m_xMapBottomRightMax.x - fNewWidth;
    }
}

















// match: 0x01718EE0
// Sniper2_Actor_Map::Cmd_ZoomIn
bool Sniper2_Actor_Map::Cmd_ZoomIn(bool bHelp)
{
    if (bHelp) { return true; }
    if (Sniper2_Actor_Map::s_pxMap != NULL) {
        Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x = Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x + Sniper2_Actor_Map::s_pxMap->m_fZoomDelta;
        Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y = Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y - Sniper2_Actor_Map::s_pxMap->m_fZoomDelta;
        Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x = Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x - Sniper2_Actor_Map::s_pxMap->m_fZoomDelta;
        Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y = Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y + Sniper2_Actor_Map::s_pxMap->m_fZoomDelta;
        Sniper2_Actor_Map::s_pxMap->Clamp();
    }
    return true;
}



// match: 0x01719000
// Sniper2_Actor_Map::Cmd_ZoomOut
bool Sniper2_Actor_Map::Cmd_ZoomOut(bool bHelp)
{
    if (bHelp) { return true; }
    if (Sniper2_Actor_Map::s_pxMap != NULL) {
        Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x = Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x - Sniper2_Actor_Map::s_pxMap->m_fZoomDelta;
        Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y = Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y + Sniper2_Actor_Map::s_pxMap->m_fZoomDelta;
        Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x = Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x + Sniper2_Actor_Map::s_pxMap->m_fZoomDelta;
        Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y = Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y - Sniper2_Actor_Map::s_pxMap->m_fZoomDelta;
        Sniper2_Actor_Map::s_pxMap->Clamp();
    }
    return true;
}



// match: 0x01719120
// Sniper2_Actor_Map::Cmd_PanUp
bool Sniper2_Actor_Map::Cmd_PanUp(bool bHelp)
{
    float fPreviousTL;
    float fPreviousBR;
    if (bHelp) { return true; }
    if (Sniper2_Actor_Map::s_pxMap != NULL) {
        fPreviousTL = Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y;
        fPreviousBR = Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y;
        Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y = Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y + Sniper2_Actor_Map::s_pxMap->m_fPanDelta;
        Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y = Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y + Sniper2_Actor_Map::s_pxMap->m_fPanDelta;
        if (Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y > Sniper2_Actor_Map::s_pxMap->m_xMapTopLeftMax.y) {
            Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y = fPreviousTL;
            Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y = fPreviousBR;
        }
    }
    return true;
}



// match: 0x01719230
// Sniper2_Actor_Map::Cmd_PanDown
bool Sniper2_Actor_Map::Cmd_PanDown(bool bHelp)
{
    float fPreviousTL;
    float fPreviousBR;
    if (bHelp) { return true; }
    if (Sniper2_Actor_Map::s_pxMap != NULL) {
        fPreviousTL = Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y;
        fPreviousBR = Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y;
        Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y = Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y - Sniper2_Actor_Map::s_pxMap->m_fPanDelta;
        Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y = Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y - Sniper2_Actor_Map::s_pxMap->m_fPanDelta;
        if (Sniper2_Actor_Map::s_pxMap->m_xMapBottomRightMax.y > Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y) {
            Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.y = fPreviousTL;
            Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.y = fPreviousBR;
        }
    }
    return true;
}



// match: 0x01719340
// Sniper2_Actor_Map::Cmd_PanLeft
bool Sniper2_Actor_Map::Cmd_PanLeft(bool bHelp)
{
    float fPreviousTL;
    float fPreviousBR;
    if (bHelp) { return true; }
    if (Sniper2_Actor_Map::s_pxMap != NULL) {
        fPreviousTL = Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x;
        fPreviousBR = Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x;
        Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x = Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x - Sniper2_Actor_Map::s_pxMap->m_fPanDelta;
        Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x = Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x - Sniper2_Actor_Map::s_pxMap->m_fPanDelta;
        if (Sniper2_Actor_Map::s_pxMap->m_xMapTopLeftMax.x > Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x) {
            Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x = fPreviousTL;
            Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x = fPreviousBR;
        }
    }
    return true;
}



// match: 0x01719450
// Sniper2_Actor_Map::Cmd_PanRight
bool Sniper2_Actor_Map::Cmd_PanRight(bool bHelp)
{
    float fPreviousTL;
    float fPreviousBR;
    if (bHelp) { return true; }
    if (Sniper2_Actor_Map::s_pxMap != NULL) {
        fPreviousTL = Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x;
        fPreviousBR = Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x;
        Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x = Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x + Sniper2_Actor_Map::s_pxMap->m_fPanDelta;
        Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x = Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x + Sniper2_Actor_Map::s_pxMap->m_fPanDelta;
        if (Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x > Sniper2_Actor_Map::s_pxMap->m_xMapBottomRightMax.x) {
            Sniper2_Actor_Map::s_pxMap->m_xMapTopLeft.x = fPreviousTL;
            Sniper2_Actor_Map::s_pxMap->m_xMapBottomRight.x = fPreviousBR;
        }
    }
    return true;
}



// match: 0x01719560
// Sniper2_Actor_Map::DoInitialise
void Sniper2_Actor_Map::DoInitialise()
{
    if (Sniper2_Actor_Map::s_pxMap == NULL) {

        Sniper2_Actor_Map::s_pxMap = new Sniper2_Actor_Map;
        Sniper2_Actor_Map::s_pxMap->Initialise();
    }
}
// match: 0x01719620
// Sniper2_Actor_Map::Initialise
void Sniper2_Actor_Map::Initialise()
{
    m_uMapTextureHash = Sniper2_Settings::GetBaseLevelMapHashID();
    InitialiseFromBlueprint();
    InitialiseObjectiveDots();
    InitilaseEnemyDots();
    InitialisePlayerDots();
}















// match: 0x017196E0
// Sniper2_Actor_Map::InitialiseFromBlueprint
void Sniper2_Actor_Map::InitialiseFromBlueprint()
{
    unsigned int xBaseLevelHash;
    const Asura_Blueprint *pxLevel;
    unsigned int uMapBlueprintHash;
    const Asura_Blueprint *pxBlueprint;
    xBaseLevelHash = 0u;
    xBaseLevelHash = Sniper2_Settings::GetBaseMissionHashID();
    pxLevel = Asura_Blueprint_System::GetBlueprintByHashID(0x85253153, xBaseLevelHash);
    if (pxLevel != NULL) {
        uMapBlueprintHash = pxLevel->GetParameterAsHash(0x1A55C, 0u);
        pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x194F7, uMapBlueprintHash);
        if (pxBlueprint != NULL) {
            m_xMapTopLeftMax.x = pxBlueprint->GetParameterAsFloat(0xADD6100A, 0.0f);
            m_xMapTopLeftMax.y = pxBlueprint->GetParameterAsFloat(0xADD6100B, 0.0f);
            m_xMapTopLeft = m_xMapTopLeftMax;
            m_xMapBottomRightMax.x = pxBlueprint->GetParameterAsFloat(0x817A50BF, 0.0f);
            m_xMapBottomRightMax.y = pxBlueprint->GetParameterAsFloat(0x817A50C0, 0.0f);
            m_xMapBottomRight = m_xMapBottomRightMax;
            m_fMinRange = pxBlueprint->GetParameterAsFloat(0x2C57571D, 300.0f);
            m_fZoomDelta = pxBlueprint->GetParameterAsFloat(0x62C403C5, 10.0f);
            m_fPanDelta = pxBlueprint->GetParameterAsFloat(0x62C403C5, 10.0f);
            m_bCurrentlyDisplayingOfficialMap = pxBlueprint->GetParameterAsBool(0xA1307D6A, true);
            m_uCurrentMapImage = m_bCurrentlyDisplayingOfficialMap ? MAP_IMAGE_OFFICIAL : MAP_IMAGE_PAPER;
        }
    }
}








// match: 0x017198F0
// Sniper2_Actor_Map::InitilaseEnemyDots
void Sniper2_Actor_Map::InitilaseEnemyDots()
{
    m_xEnemyList.Reserve(Sniper2_Tag::GetList().GetNumEntries());
    Asura_Hashed_List_It<Sniper2_Tag_Actor> xActorListItr(&Sniper2_Tag_Actor::GetList(), true);
    for (; !xActorListItr.Done(); xActorListItr.Next()) {
        const Sniper2_Tag *pxTag = xActorListItr.GetCurrent();
        const Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(pxTag->GetGuid());
        if (pxActor != NULL) {
            Sniper2_Actor_Map::xMTDot xDot;
            xDot.uActorGuid = pxActor->GetGuid();
            xDot.uIcon = MAP_ELEMENTS_ACTOR_ENEMY;
            Asura_AVector3 xAimDir(0.0f, 0.0f, 0.0f);
            pxActor->GetAimDirection(xAimDir);
            Asura_Vector_2 xAim(xAimDir.GetX(), xAimDir.GetZ());
            xDot.xAimDir = xAim;
            Asura_Vector_3 xPosition(pxActor->GetCurrentPosition());
            xDot.xPosition = Asura_Vector_2(xPosition.x, xPosition.z);
            xDot.uColour = 0xFFFFFFFF;
            m_xEnemyList.PushBack(xDot);
        }
    }
    Asura_Hashed_List_It<Sniper2_Tag_Vehicle> xVehicleListItr(&Sniper2_Tag_Vehicle::GetList(), true);
    for (; !xVehicleListItr.Done(); xVehicleListItr.Next()) {
        const Sniper2_Tag *pxTag = xVehicleListItr.GetCurrent();
        const Sniper2_ClientEntity_Vehicle *pxActor = Sniper2_ClientEntity_Vehicle::FindEntity(pxTag->GetGuid());
        if (pxActor != NULL) {
            Sniper2_Actor_Map::xMTDot xDot;
            xDot.uActorGuid = pxActor->GetGuid();
            xDot.uIcon = MAP_ELEMENTS_ACTOR_ENEMY;
            Asura_Vector_3 xAimDir(pxActor->GetCurrentOrientation().GetColumn2());
            Asura_Vector_2 xAim(xAimDir.GetX(), xAimDir.GetZ());
            xDot.xAimDir = xAim;
            Asura_Vector_3 xPosition(pxActor->GetCurrentPosition());
            xDot.xPosition = Asura_Vector_2(xPosition.x, xPosition.z);
            xDot.uColour = 0xFFFFFFFF;
            m_xEnemyList.PushBack(xDot);
        }
    }
}









// match: 0x01719F80
// Sniper2_Actor_Map::InitialiseObjectiveDots
void Sniper2_Actor_Map::InitialiseObjectiveDots()
{
    m_xObjectivesList.Reserve(Asura_ClientEntity_Objective::GetSortedList()->GetNumEntries() << 3);
    for (Asura_List_ConstIt<Asura_ClientEntity_Objective> xIt(Asura_ClientEntity_Objective::GetSortedList()); !xIt.Done(); xIt.Next()) {
        const Asura_ClientEntity_Objective *pxObjective = xIt.GetCurrent();
        if (pxObjective != NULL && pxObjective->IsReady() && pxObjective->IsEntityActive()) {
            unsigned int uCounter = 0;
            unsigned int uMarker = ASURA_GUID_UNREGISTERED;
            do {
                STORED_WIDGETS uIndicatorToDisplay = NUM_STORED_WIDGETS;
                uMarker = pxObjective->GetMarker(uCounter++);
                const Asura_ClientEntity_ObjectiveMarker *pxMarker = Asura_ClientEntity_ObjectiveMarker::FindEntity(uMarker);
                if (pxMarker != NULL && pxMarker->IsEntityActive()) {
                    if (pxObjective->HasBreadcrumbs() && pxMarker->IsBreadcrumb()) {
                        if (uMarker == pxObjective->GetCurrentVolumeMarker()) {
                            uIndicatorToDisplay = MAP_ELEMENTS_BREADCRUMB;
                        }
                    } else {
                        uIndicatorToDisplay = MAP_ELEMENTS_OBJECTIVE;
                    }
                }
                if (uIndicatorToDisplay < NUM_STORED_WIDGETS) {
                    if (pxMarker != NULL) {
                        Sniper2_Actor_Map::xMTDot xDot;
                        xDot.uActorGuid = pxObjective->GetGuid();
                        xDot.uIcon = uIndicatorToDisplay;
                        xDot.xAimDir = Asura_Vector_2(0.0f, 0.0f);
                        xDot.uColour = 0xFFFFFFFF;
                        Asura_Vector_3 xMarkerPosition(pxMarker->GetCurrentPosition());
                        xDot.xPosition = Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.z);
                        m_xObjectivesList.PushBack(xDot);
                    }
                }
            } while (uCounter < 8);
        }
    }
}





















// match: 0x0171A2B0
// Sniper2_Actor_Map::InitialiseLoadingScreenObjectiveDots
void Sniper2_Actor_Map::InitialiseLoadingScreenObjectiveDots(const Sniper2_LoadingScreen_ObjectiveInfo &xObjective)
{
    if (Sniper2_Actor_Map::s_pxMap != NULL) {
        Sniper2_Actor_Map::s_pxMap->m_xObjectivesList.Reserve(xObjective.m_uMarkerCount);
        for (unsigned int uMarker = 0; uMarker < xObjective.m_uMarkerCount; uMarker++) {
            Sniper2_Actor_Map::xMTDot xDot;
            xDot.uActorGuid = ASURA_GUID_UNREGISTERED;
            xDot.uIcon = MAP_ELEMENTS_OBJECTIVE;
            xDot.xAimDir = Asura_Vector_2(0.0f, 0.0f);
            xDot.uColour = 0xFFFFFFFF;
            Asura_Vector_3 xMarkerPosition(xObjective.m_axMarkerPositions[uMarker]);
            xDot.xPosition = Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.z);
            Sniper2_Actor_Map::s_pxMap->m_xObjectivesList.PushBack(xDot);
        }
    }
}





// match: 0x0171A450
// Sniper2_Actor_Map::InitialiseLoadingScreenPlayerPositionDots
void Sniper2_Actor_Map::InitialiseLoadingScreenPlayerPositionDots(const Asura_Collection_Vector<Sniper2_LoadingScreen_StartPoint> &xStartPoints)
{
    if (Sniper2_Actor_Map::s_pxMap != NULL) {
        if (Sniper2_Actor_Map::s_pxMap->m_xPlayerList.GetCapacity() > 0) {
            Sniper2_Actor_Map::s_pxMap->m_xPlayerList.Release();
        }
        Sniper2_Actor_Map::s_pxMap->m_xPlayerList.Reserve(xStartPoints.GetSize());
        for (unsigned int u = 0; u < xStartPoints.GetSize(); u++) {
            const Sniper2_LoadingScreen_StartPoint &xStartPoint = xStartPoints[u];
            Sniper2_Actor_Map::xMTDot xDot;
            xDot.uActorGuid = ASURA_GUID_UNREGISTERED;
            xDot.uIcon = (xStartPoint.m_ePlayerSlot != SNIPER2_PLAYER_SNIPER) + MAP_ELEMENTS_ACTOR_PLAYER;
            Asura_Vector_3 xAim(xStartPoint.m_xAimDirection);
            xDot.xAimDir = Asura_Vector_2(xAim.x, xAim.z);
            xDot.uColour = 0xFFFFFFFF;
            Asura_Vector_3 xMarkerPosition(xStartPoint.m_xPosition);
            xDot.xPosition = Asura_Vector_2(xMarkerPosition.x, xMarkerPosition.z);
            Sniper2_Actor_Map::s_pxMap->m_xPlayerList.PushBack(xDot);
        }
    }
}








// match: 0x0171A660
// Sniper2_Actor_Map::InitialisePlayerDots
void Sniper2_Actor_Map::InitialisePlayerDots()
{
    if (Sniper2_Settings::IsMultiPlayer()) {
        m_xPlayerList.Reserve(Sniper2_ClientEntity_PlayerInfo::GetList()->GetNumEntries());
    } else {
        m_xPlayerList.Reserve(1u);
    }
    Asura_Hashed_List_ConstIt<Sniper2_ClientEntity_PlayerInfo> xIt(Sniper2_ClientEntity_PlayerInfo::GetList(), true);
    while (!xIt.Done()) {
        const Sniper2_ClientEntity_PlayerInfo *pxPlayerInfo = xIt.GetCurrent();
        xIt.Next();
        const Sniper2_ClientEntity_Actor *pxPlayer = Sniper2_ClientEntity_Actor::FindEntity(pxPlayerInfo->GetPuppetGuid());
        if (pxPlayer != NULL) {
            Sniper2_Actor_Map::xMTDot xDot;
            xDot.uActorGuid = pxPlayer->GetGuid();
            xDot.uIcon = pxPlayer->IsLocalPlayer() ? MAP_ELEMENTS_ACTOR_PLAYER : MAP_ELEMENTS_ACTOR_BUDDY;
            Asura_AVector3 xAimDir(0.0f, 0.0f, 0.0f);
            pxPlayer->GetAimDirection(xAimDir);
            Asura_Vector_2 xAim(xAimDir.GetX(), xAimDir.GetZ());
            xDot.xAimDir = xAim;
            Asura_Vector_3 xPosition(pxPlayer->GetCurrentPosition());
            xDot.xPosition = Asura_Vector_2(xPosition.x, xPosition.z);
            xDot.uColour = 0xFFFFFFFF;
            m_xPlayerList.PushBack(xDot);
        }
    }
}








// match: 0x0171A970
// Sniper2_Actor_Map::DoRender
void Sniper2_Actor_Map::DoRender()
{
    if (Sniper2_Actor_Map::s_pxMap != NULL) {
        Sniper2_Actor_Map::s_pxMap->Render();
    }
}
// match: 0x0171A9D0
// Sniper2_Actor_Map::Render
void Sniper2_Actor_Map::Render()
{
    Asura_GUIMenu_Root *pxImage = Sniper2_FrontEnd_InGame::GetGUIMenuElement(m_uCurrentMapImage, m_uMenuPageID, false, true);
    if (pxImage != NULL) {
        if (pxImage->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE) {
            Asura_GUIMenu_Element_Image *pxMapBG = static_cast<Asura_GUIMenu_Element_Image *>(pxImage);
            CalculateUVs();
            pxMapBG->SetUV(0u, m_xTLSS.x, m_xTLSS.y);
            pxMapBG->SetUV(1u, m_xBRSS.x, m_xBRSS.y);
            pxMapBG->SetTexture(Asura_Texture_Management::GetIndexFromHashID(m_uMapTextureHash));
            pxMapBG->Render(0u, pxImage->GetScaledWorldBounds());
        }
    }
    RenderDots(m_xEnemyList);
    RenderDots(m_xObjectivesList);
    RenderDots(m_xPlayerList);
}



// match: 0x0171AB50
// Sniper2_Actor_Map::RenderDots
void Sniper2_Actor_Map::RenderDots(Asura_Collection_Vector<Sniper2_Actor_Map::xMTDot> &xList)
{
    for (unsigned int u = 0; u < xList.GetSize(); u++) {
        Sniper2_Actor_Map::xMTDot *pxDot = &xList[u];
        if (pxDot != NULL) {
            if (CanRenderDot(*pxDot)) {
                RenderDot(*pxDot);
            }
        }
    }
}



// match: 0x0171AC10
// Sniper2_Actor_Map::RenderDot
void Sniper2_Actor_Map::RenderDot(Sniper2_Actor_Map::xMTDot &xDot)
{
    Asura_GUIMenu_Root *pxMapGroup = Sniper2_FrontEnd_InGame::GetGUIMenuElement(MAP, m_uMenuPageID, false, true);
    Asura_GUIMenu_Root *pxDotImage = Sniper2_FrontEnd_InGame::GetGUIMenuElement(static_cast<STORED_WIDGETS>(xDot.uIcon), m_uMenuPageID, false, true);
    Asura_GUIMenu_Root *pxMapBG = Sniper2_FrontEnd_InGame::GetGUIMenuElement(m_uCurrentMapImage, m_uMenuPageID, false, true);
    if (pxMapGroup != NULL && pxMapGroup->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_CUSTOM && pxMapBG != NULL && pxMapBG->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE && pxDotImage != NULL && pxDotImage->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE) {
        Asura_GUIMenu_Element_Image *pxMapImage = static_cast<Asura_GUIMenu_Element_Image *>(pxMapBG);
        Asura_GUIMenu_Element_Image *pxActorIcon = static_cast<Asura_GUIMenu_Element_Image *>(pxDotImage);
        Asura_Vector_2 xMapPosition(xDot.xPosition.x, xDot.xPosition.y);
        xMapPosition -= m_xMapTopLeft;
        Asura_Vector_2 xExtents = m_xMapBottomRight - m_xMapTopLeft;
        float fWSRangeX = xMapPosition.x / xExtents.x;
        float fWSRangeY = xMapPosition.y / xExtents.y;
        float fPosX = (pxMapGroup->GetScaledWorldBounds().GetBottomRight().x - pxMapGroup->GetScaledWorldBounds().GetTopLeft().x) * fWSRangeX;
        float fPosY = (pxMapGroup->GetScaledWorldBounds().GetBottomRight().y - pxMapGroup->GetScaledWorldBounds().GetTopLeft().y) * fWSRangeY;
        fPosX += pxMapGroup->GetScaledWorldBounds().GetTopLeft().x;
        fPosY += pxMapGroup->GetScaledWorldBounds().GetTopLeft().y;
        Asura_Vector_2 xTopLeft(fPosX, fPosY);
        Sniper2_Maths::RotateAround2DPoint(pxMapGroup->GetScaledWorldBounds().CalculateCentre(), xTopLeft, pxMapImage->GetRotation());
        xTopLeft.x -= pxActorIcon->GetScaledWorldBounds().GetWidth() / 2.0f;
        xTopLeft.y -= pxActorIcon->GetScaledWorldBounds().GetHeight() / 2.0f;
        Asura_Vector_2 xAim(xDot.xAimDir.x, xDot.xAimDir.y);
        xAim.Normalise();
        Asura_Vector_2 xUp(0.0f, 1.0f);
        Asura_Vector_2 xRight(-1.0f, 0.0f);
        float fAngle = 0.0f;
        float fDot = xRight * xAim;
        if (0.0f > fDot) {
            fAngle = Asura_Maths::ArcCosine(xUp * xAim);
        } else {
            fAngle = Asura_Maths::ArcCosine(xUp * xAim);
            fAngle = -fAngle;
        }
        pxActorIcon->Reposition(xTopLeft.x, xTopLeft.y);
        pxActorIcon->SetRotation(fAngle);
        pxActorIcon->SetColour(xDot.uColour);
        pxActorIcon->Render(0u, pxActorIcon->GetScaledWorldBounds());
    }
}
























// match: 0x0171B4A0
// Sniper2_Actor_Map::CanRenderDot
bool Sniper2_Actor_Map::CanRenderDot(const Sniper2_Actor_Map::xMTDot &xDot) const
{
    bool bRender = true;
    if (m_xMapTopLeft.x > xDot.xPosition.x || xDot.xPosition.y > m_xMapTopLeft.y || xDot.xPosition.x > m_xMapBottomRight.x || m_xMapBottomRight.y > xDot.xPosition.y) {
        bRender = false;
    }
    return bRender;
}





// match: 0x0171B540
// Sniper2_Actor_Map::CalculateUVs
void Sniper2_Actor_Map::CalculateUVs()
{
    m_xTLSS = m_xMapTopLeft;
    m_xBRSS = m_xMapBottomRight;
    WorldSpaceToTextureSpace(m_xTLSS);
    WorldSpaceToTextureSpace(m_xBRSS);
}
// match: 0x0171B5E0
// Sniper2_Actor_Map::WorldSpaceToTextureSpace
void Sniper2_Actor_Map::WorldSpaceToTextureSpace(Asura_Vector_2 &xCoordsToConvert)
{
    Asura_Vector_2 xExtents = m_xMapBottomRightMax - m_xMapTopLeftMax;

    xCoordsToConvert -= m_xMapTopLeftMax;
    xCoordsToConvert.x = 1.0f / xExtents.x * xCoordsToConvert.x;
    xCoordsToConvert.y = 1.0f / xExtents.y * xCoordsToConvert.y;

}












































































































































































































































