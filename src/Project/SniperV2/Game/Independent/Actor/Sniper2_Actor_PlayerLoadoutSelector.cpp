#include "Actor/Sniper2_Actor_PlayerLoadoutSelector.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Core/Sniper2_Settings.h"
#include "Network/Online/Asura_Lobby.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Core/Sniper2_TacticalNavigation.h"














// data: 0x01E67FE0
Asura_Collection_Vector<unsigned int> Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList;
// data: 0x01E67FF0
Asura_Collection_Vector<unsigned int> Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList;
// data: 0x01E68000
Asura_Collection_Vector<unsigned int> Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList;
// data: 0x01E68010
Asura_Collection_Vector<unsigned int> Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList;


















// match: 0x0173BA00
void Sniper2_Actor_PlayerLoadoutSelector::Initialise()
{
    
    unsigned int xBaseLevelHash = 0;
    xBaseLevelHash = Sniper2_Settings::GetBaseMissionHashID();
    const Asura_Blueprint *pxLevel = Asura_Blueprint_System::GetBlueprintByHashID(0x85253153, xBaseLevelHash);
    
    
    int iPlayerSlot = 0;
    
    if (Sniper2_Settings::IsAsymmetricalCoop()) {
        
        const Asura_Lobby *pxLobby;
        if (!Sniper2_Settings::GetIsServer()) {
            
            iPlayerSlot = 1;
        }
        const Asura_Lobby_Player *pxLobbyPlayer;
        
        pxLobby = Asura_Lobby_System::GetLobby();
        pxLobbyPlayer = pxLobby ? pxLobby->FindLocalPlayer() : NULL;
        if (pxLobbyPlayer != NULL) {
            
            
            const Sniper2_Lobby_Player_Data *pxPlayerData = reinterpret_cast<const Sniper2_Lobby_Player_Data *>(pxLobbyPlayer->GetProjectClientData()); // RULE-EXCEPTION: R4, GetProjectClientData returns const unsigned char *
            if (pxPlayerData != NULL) {
                
                iPlayerSlot = pxPlayerData->m_cReqPlayerSlot;
            }
        }
    }
    
    
    const Asura_Blueprint *pxLoudout = NULL;
    const Asura_Blueprint *pxAvailabilityLoudout = NULL;
    if (pxLevel != NULL) {
        
        unsigned int uLoudOutPlayerIdentifier = 0xBA638D9;
        unsigned int uAvailableLoudOutPlayerIdentifier = 0xCA66A2F0;
        
        if (iPlayerSlot == 1) {
            
            uLoudOutPlayerIdentifier = 0xBA638DA;
            uAvailableLoudOutPlayerIdentifier = 0xCA66A2F1;
        }
        
        
        unsigned int uLoudOut = pxLevel->GetParameterAsHash(uLoudOutPlayerIdentifier, 0);
        pxLoudout = Asura_Blueprint_System::GetBlueprintByHashID(0x1410F8A8, uLoudOut);
        
        
        unsigned int uAvaiablitityLoudout = pxLevel->GetParameterAsHash(uAvailableLoudOutPlayerIdentifier, 0);
        pxAvailabilityLoudout = Asura_Blueprint_System::GetBlueprintByHashID(0x1410F8A8, uAvaiablitityLoudout);
        
    }
    if (!pxLevel || !pxLoudout || !pxAvailabilityLoudout) {
        
        if (iPlayerSlot == 0) {
            
            
            pxLoudout = Asura_Blueprint_System::GetBlueprintByHashID(0x1410F8A8, 0x906AE0BC);
            pxAvailabilityLoudout = Asura_Blueprint_System::GetBlueprintByHashID(0x1410F8A8, 0xF276EDA8);
        }
        else {
            
            
            pxLoudout = Asura_Blueprint_System::GetBlueprintByHashID(0x1410F8A8, 0x5F3A1B5C);
            pxAvailabilityLoudout = Asura_Blueprint_System::GetBlueprintByHashID(0x1410F8A8, 0x49EB0715);
        }
    }
    
    ASURA_ASSERT(pxLoudout, "Failed to get default loudout BP. Default player loadout values will be undefined.");
    ASURA_ASSERT(pxAvailabilityLoudout, "Failed to get inventory available loudout BP. Cannot populate available weapons lists.");
    
    if (pxAvailabilityLoudout != NULL) {
        
        Sniper2_Actor_PlayerLoadoutSelector::InitialiseListOfAvaiableInventory(*pxAvailabilityLoudout);
    }
    
    if (pxLoudout != NULL) {
        
        Sniper2_Actor_PlayerLoadoutSelector::InitialiseDefaultLoadout(*pxLoudout);
    }
    
    
    Sniper2_Actor_PlayerLoadoutSelector::Update();
}
// match: 0x0173BD20
void Sniper2_Actor_PlayerLoadoutSelector::Update()
{
    Sniper2_Actor_PlayerLoadoutSelector::s_uPreviousRemainingItemCount = Sniper2_Actor_PlayerLoadoutSelector::s_uRemainingItemCount;
    
    unsigned int uCurrentItemCount;
    uCurrentItemCount = Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_1;
    uCurrentItemCount += Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_2;
    uCurrentItemCount += Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_3;
    uCurrentItemCount += Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_4;
    uCurrentItemCount += Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_5;
    uCurrentItemCount += Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_6;
    
    
    if (static_cast<int>(Sniper2_Actor_PlayerLoadoutSelector::s_uMaxItemCount - uCurrentItemCount) < 0) {
        
        Sniper2_Actor_PlayerLoadoutSelector::s_uRemainingItemCount = 0;
    }
    else {
        
        Sniper2_Actor_PlayerLoadoutSelector::s_uRemainingItemCount = Sniper2_Actor_PlayerLoadoutSelector::s_uMaxItemCount - uCurrentItemCount;
        if (Sniper2_Actor_PlayerLoadoutSelector::s_uRemainingItemCount > Sniper2_Actor_PlayerLoadoutSelector::s_uMaxItemCount) {
            
            Sniper2_Actor_PlayerLoadoutSelector::s_uRemainingItemCount = Sniper2_Actor_PlayerLoadoutSelector::s_uMaxItemCount;
        }
    }
    
}
// match: 0x0173BE00
void Sniper2_Actor_PlayerLoadoutSelector::Reset()
{
    Sniper2_Actor_PlayerLoadoutSelector::s_uPlayerLoudout = 0;
    
    Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList.Release();
    Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList.Release();
    Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList.Release();
    Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList.Release();
    
    Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_1 = 0;
    Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_2 = 0;
    Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_3 = 0;
    Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_4 = 0;
    Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_5 = 0;
    Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_6 = 0;
}
// match: 0x0173BED0
const wchar_t *Sniper2_Actor_PlayerLoadoutSelector::GetRifleName()
{
    const wchar_t *szName = NULL;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle < Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList.GetSize()) {
        
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList[Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle]);
        
        if (pxBP != NULL) {
            
            Asura_String xStringTable = pxBP->GetParameterAsString(0xA7193E5D, NULL);
            unsigned int uStringTable = xStringTable.GetHash();
            unsigned int uVisibleName = pxBP->GetParameterAsHash(0x7D3E1FD, 0);
            
            if (Asura_HashedLocalisedText::IsValidString(uStringTable, uVisibleName)) {
                
                szName = Asura_HashedLocalisedText::GetString(uStringTable, uVisibleName);
            }
        }
    }
    
    return szName;
}
// match: 0x0173C030
bool Sniper2_Actor_PlayerLoadoutSelector::GetRifleNew()
{
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle < Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList.GetSize()) {
        
        return Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().IsWeaponNewlyUnlocked(Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList[Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle]);
    }
    
    return false;
}
// match: 0x0173C0C0
unsigned int Sniper2_Actor_PlayerLoadoutSelector::GetRifleTextureHash()
{
    unsigned int uRifleTextureHash = 0;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle < Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList.GetSize()) {
        
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList[Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle]);
        
        if (pxBP != NULL) {
            
            uRifleTextureHash = pxBP->GetParameterAsHash(0x602B7D68, 0);
        }
    }
    
    return uRifleTextureHash;
}
// match: 0x0173C170
unsigned int Sniper2_Actor_PlayerLoadoutSelector::GetRifleDescriptionHash()
{
    unsigned int uRifleDescriptionHash = 0;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle < Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList.GetSize()) {
        
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList[Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle]);
        
        if (pxBP != NULL) {
            
            uRifleDescriptionHash = pxBP->GetParameterAsHash(0xDAB15A59, 0);
        }
    }
    
    return uRifleDescriptionHash;
}
// match: 0x0173C220
const wchar_t *Sniper2_Actor_PlayerLoadoutSelector::GetPistolName()
{
    const wchar_t *szName = NULL;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentPistol < Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList.GetSize()) {
        
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList[Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentPistol]);
        
        if (pxBP != NULL) {
            
            Asura_String xStringTable = pxBP->GetParameterAsString(0xA7193E5D, NULL);
            unsigned int uStringTable = xStringTable.GetHash();
            unsigned int uVisibleName = pxBP->GetParameterAsHash(0x7D3E1FD, 0);
            
            if (Asura_HashedLocalisedText::IsValidString(uStringTable, uVisibleName)) {
                
                szName = Asura_HashedLocalisedText::GetString(uStringTable, uVisibleName);
            }
        }
    }
    
    return szName;
}
// match: 0x0173C380
bool Sniper2_Actor_PlayerLoadoutSelector::GetPistolNew()
{
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle < Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList.GetSize()) {
        
        return Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().IsWeaponNewlyUnlocked(Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList[Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle]);
    }
    
    return false;
}
// match: 0x0173C410
unsigned int Sniper2_Actor_PlayerLoadoutSelector::GetPistolTextureHash()
{
    unsigned int uPistolTextureHash = 0;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentPistol < Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList.GetSize()) {
        
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList[Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentPistol]);
        
        if (pxBP != NULL) {
            
            uPistolTextureHash = pxBP->GetParameterAsHash(0x602B7D68, 0);
        }
    }
    
    return uPistolTextureHash;
}
// match: 0x0173C4C0
unsigned int Sniper2_Actor_PlayerLoadoutSelector::GetPistolDescriptionHash()
{
    unsigned int uPistolDescriptionHash = 0;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentPistol < Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList.GetSize()) {
        
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList[Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentPistol]);
        
        if (pxBP != NULL) {
            
            uPistolDescriptionHash = pxBP->GetParameterAsHash(0xDAB15A59, 0);
        }
    }
    
    return uPistolDescriptionHash;
}
// match: 0x0173C570
const wchar_t *Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryName()
{
    const wchar_t *szName = NULL;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentSecondaryWeapon < Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList.GetSize()) {
        
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList[Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentSecondaryWeapon]);
        
        if (pxBP != NULL) {
            
            Asura_String xStringTable = pxBP->GetParameterAsString(0xA7193E5D, NULL);
            unsigned int uStringTable = xStringTable.GetHash();
            unsigned int uVisibleName = pxBP->GetParameterAsHash(0x7D3E1FD, 0);
            
            if (Asura_HashedLocalisedText::IsValidString(uStringTable, uVisibleName)) {
                
                szName = Asura_HashedLocalisedText::GetString(uStringTable, uVisibleName);
            }
        }
    }
    
    return szName;
}
// match: 0x0173C6D0
bool Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryNew()
{
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle < Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList.GetSize()) {
        
        return Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().IsWeaponNewlyUnlocked(Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList[Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle]);
    }
    
    return false;
}
// match: 0x0173C760
unsigned int Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryTextureHash()
{
    unsigned int uSecondaryTextureHash = 0;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentSecondaryWeapon < Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList.GetSize()) {
        
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList[Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentSecondaryWeapon]);
        
        if (pxBP != NULL) {
            
            uSecondaryTextureHash = pxBP->GetParameterAsHash(0x602B7D68, 0);
        }
    }
    
    return uSecondaryTextureHash;
}
// match: 0x0173C810
unsigned int Sniper2_Actor_PlayerLoadoutSelector::GetSecondaryDescriptionHash()
{
    unsigned int uSecondaryDescriptionHash = 0;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentSecondaryWeapon < Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList.GetSize()) {
        
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x9372777F, Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList[Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentSecondaryWeapon]);
        
        if (pxBP != NULL) {
            
            uSecondaryDescriptionHash = pxBP->GetParameterAsHash(0xDAB15A59, 0);
        }
    }
    
    return uSecondaryDescriptionHash;
}
// match: 0x0173C8C0
const wchar_t *Sniper2_Actor_PlayerLoadoutSelector::GetItemName(int iValue)
{
    const wchar_t *szName = NULL;
    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList.GetSize()) {
        
        const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList[iValue]);
        if (pxBlueprint != NULL) {
            
            Asura_String xStringTable = pxBlueprint->GetParameterAsString(0xA7193E5D, NULL);
            unsigned int uStringTable = xStringTable.GetHash();
            unsigned int uVisibleName = pxBlueprint->GetParameterAsHash(0x7D3E1FD, 0);
            
            if (Asura_HashedLocalisedText::IsValidString(uStringTable, uVisibleName)) {
                
                szName = Asura_HashedLocalisedText::GetString(uStringTable, uVisibleName);
            }
        }
    }
    
    return szName;
}
// match: 0x0173CA10
bool Sniper2_Actor_PlayerLoadoutSelector::GetItemNew(int iValue)
{
    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList.GetSize()) {
        
        return Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().IsWeaponNewlyUnlocked(Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList[iValue]);
    }
    
    return false;
}
// match: 0x0173CAA0
unsigned int Sniper2_Actor_PlayerLoadoutSelector::GetItemTextureHash(int iValue)
{
    unsigned int uItemTextureHash = 0;
    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList.GetSize()) {
        
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList[iValue]);
        
        if (pxBP != NULL) {
            
            uItemTextureHash = pxBP->GetParameterAsHash(0x4C52EA51, 0);
        }
    }
    
    return uItemTextureHash;
}
// match: 0x0173CB50
unsigned int Sniper2_Actor_PlayerLoadoutSelector::GetItemDescriptionHash(int iValue)
{
    unsigned int uItemDescriptionHash = 0;
    if (static_cast<unsigned int>(iValue) < Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList.GetSize()) {
        
        const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0x2D6282F8, Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList[iValue]);
        
        if (pxBP != NULL) {
            
            uItemDescriptionHash = pxBP->GetParameterAsHash(0x5AAC58D0, 0);
        }
    }
    
    return uItemDescriptionHash;
}
// match: 0x0173CC00
unsigned int Sniper2_Actor_PlayerLoadoutSelector::GetItemCount(int iValue)
{
    unsigned int uItemCount = 0;
    switch (iValue) {
    
    case 1:
    
        uItemCount = Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_1;
        break;
    
    case 2:
    
        uItemCount = Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_2;
        break;
    
    case 3:
    
        uItemCount = Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_3;
        break;
    
    case 4:
    
        uItemCount = Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_4;
        break;
    
    case 5:
    
        uItemCount = Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_5;
        break;
    
    case 6:
    
        uItemCount = Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_6;
        break;
    }
    
    
    return uItemCount;
}
// match: 0x0173CCE0
bool Sniper2_Actor_PlayerLoadoutSelector::CanSelectItem(int iValue)
{
    return (static_cast<unsigned int>(iValue) <= Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList.GetSize()) ? true : false;
}
// match: 0x0173CD40
bool Sniper2_Actor_PlayerLoadoutSelector::CanSelectRifles()
{
    return (Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList.GetSize() > 0) ? true : false;
}
// match: 0x0173CDA0
bool Sniper2_Actor_PlayerLoadoutSelector::CanSelectPistols()
{
    return (Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList.GetSize() > 0) ? true : false;
}
// match: 0x0173CE00
bool Sniper2_Actor_PlayerLoadoutSelector::CanSelectSecondaryWeapons()
{
    return (Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList.GetSize() > 0) ? true : false;
}
// match: 0x0173CE60
unsigned int Sniper2_Actor_PlayerLoadoutSelector::GetItemCountOverride(unsigned int uItemCount)
{
    switch (uItemCount) {
    
    case 0:
    
        return Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_1;
    
    case 1:
    
        return Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_2;
    
    case 2:
    
        return Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_3;
    
    case 3:
    
        return Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_4;
    
    case 4:
    
        return Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_5;
    
    case 5:
    
        return Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_6;
    
    default:
    
        return 0;
    }
    
}
// match: 0x0173CF10
unsigned int Sniper2_Actor_PlayerLoadoutSelector::GetNumberOfItemsSelectedByPlayer()
{
    unsigned int uNumberOfItems = 0;
    
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_1 > 0) uNumberOfItems++;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_2 > 0) uNumberOfItems++;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_3 > 0) uNumberOfItems++;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_4 > 0) uNumberOfItems++;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_5 > 0) uNumberOfItems++;
    if (Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_6 > 0) uNumberOfItems++;
    
    return uNumberOfItems;
}
// match: 0x0173CFE0
void Sniper2_Actor_PlayerLoadoutSelector::InitialiseListOfAvaiableInventory(const Asura_Blueprint &xLoudout)
{
    Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList.Release();
    Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList.Release();
    Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList.Release();
    Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList.Release();
    
    xLoudout.EnumerateParamsIntoCollection<unsigned int>("Rifle", 2, Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList);
    Sniper2_Actor_PlayerLoadoutSelector::FilterWeaponListOnUnlocks(Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList);
    
    xLoudout.EnumerateParamsIntoCollection<unsigned int>("Pistol", 2, Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList);
    Sniper2_Actor_PlayerLoadoutSelector::FilterWeaponListOnUnlocks(Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList);
    
    xLoudout.EnumerateParamsIntoCollection<unsigned int>("SMG", 2, Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList);
    Sniper2_Actor_PlayerLoadoutSelector::FilterWeaponListOnUnlocks(Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList);
    
    xLoudout.EnumerateParamsIntoCollection<unsigned int>("Item", 2, Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList);
    Sniper2_Actor_PlayerLoadoutSelector::FilterWeaponListOnUnlocks(Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList);
    
    
    Sniper2_Actor_PlayerLoadoutSelector::s_uMaxItemCount = xLoudout.GetParameterAsInt(0xC2707C31, 10);
    
    
    Sniper2_Actor_PlayerLoadoutSelector::s_uBinoculars = xLoudout.GetParameterAsHash(0x596652B, 0);
    
    
    Sniper2_Actor_PlayerLoadoutSelector::s_uRocks = xLoudout.GetParameterAsHash(0x357F65, 0);
}
// match: 0x0173D140
void Sniper2_Actor_PlayerLoadoutSelector::FilterWeaponListOnUnlocks(Asura_Collection_Vector<unsigned int> &xList)
{
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIterator = xList.GetBegin(); !xIterator.IsDone(); ) {
        
        if (Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().IsWeaponUnlocked(xIterator.GetData())) {
            
            xIterator.Next();
        }
        else {
            
            xList.Erase(xIterator);
        }
    }
}
// match: 0x0173D230
void Sniper2_Actor_PlayerLoadoutSelector::InitialiseDefaultLoadout(const Asura_Blueprint &xLoudout)
{
    
    Sniper2_Actor_PlayerLoadoutSelector::s_uPlayerLoudout = xLoudout.GetHashID();
    
    
    if (Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList.GetSize() > 0) {
        
        
        unsigned int uRifle = xLoudout.GetParameterAsHash(auSNIPER2_BLUEPRINT_PARAM_LOADOUT_WEAPON[0], 0);
        
        
        bool bLocatedDefault = false;
        for (unsigned int u = 0; u < Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList.GetSize(); u++) {
            
            if (Sniper2_Actor_PlayerLoadoutSelector::s_xRifleList[u] == uRifle) {
                
                Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle = u;
                bLocatedDefault = true;
                break;
            }
        }
        
        if (!bLocatedDefault) {
            
            Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle = 0;
        }
    }
    
    
    if (Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList.GetSize() > 0) {
        
        
        unsigned int uPistol = xLoudout.GetParameterAsHash(auSNIPER2_BLUEPRINT_PARAM_LOADOUT_WEAPON[1], 0);
        
        
        bool bLocatedDefault = false;
        for (unsigned int u = 0; u < Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList.GetSize(); u++) {
            
            if (Sniper2_Actor_PlayerLoadoutSelector::s_xPistolList[u] == uPistol) {
                
                Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentPistol = u;
                bLocatedDefault = true;
                break;
            }
        }
        
        if (!bLocatedDefault) {
            
            Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentPistol = 0;
        }
    }
    
    if (Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList.GetSize() > 0) {
        
        
        unsigned int uSMG = xLoudout.GetParameterAsHash(auSNIPER2_BLUEPRINT_PARAM_LOADOUT_WEAPON[2], 0);
        
        
        bool bLocatedDefault = false;
        for (unsigned int u = 0; u < Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList.GetSize(); u++) {
            
            if (Sniper2_Actor_PlayerLoadoutSelector::s_xSecondaryWeaponList[u] == uSMG) {
                
                Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentSecondaryWeapon = u;
                bLocatedDefault = true;
                break;
            }
        }
        
        if (!bLocatedDefault) {
            
            Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentSecondaryWeapon = 0;
        }
    }
    
    Asura_Collection_Vector<unsigned int> xItemsFromLoudout;
    xLoudout.EnumerateParamsIntoCollection<unsigned int>("Item", 2, xItemsFromLoudout);
    Asura_Collection_Vector<unsigned int> xItemCountsFromLoudout;
    xLoudout.EnumerateParamsIntoCollection<unsigned int>("ItemCount", 2, xItemCountsFromLoudout);
    
    for (unsigned int uAvaiableItem = 0; uAvaiableItem < Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList.GetSize(); uAvaiableItem++) {
        
        unsigned int uItemCount = 0;
        
        for (unsigned int uDefaultItem = 0; uDefaultItem < xItemsFromLoudout.GetSize(); uDefaultItem++) {
            
            if (xItemsFromLoudout[uDefaultItem] == Sniper2_Actor_PlayerLoadoutSelector::s_xItemsList[uAvaiableItem]) {
                
                if (uDefaultItem < xItemCountsFromLoudout.GetSize()) {
                    
                    uItemCount = xItemCountsFromLoudout[uDefaultItem];
                }
                else {
                    
                    ASURA_ASSERT(0, "There are more item counts than items in the loadout BP");
                }
                
                break;
            }
        }
        
        
        switch (uAvaiableItem) {
        case 0:
        
        
            Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_1 = uItemCount;
            break;
        
        case 1:
        
            Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_2 = uItemCount;
            break;
        
        case 2:
        
            Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_3 = uItemCount;
            break;
        
        case 3:
        
            Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_4 = uItemCount;
            break;
        
        case 4:
        
            Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_5 = uItemCount;
            break;
        
        case 5:
        
            Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_6 = uItemCount;
            break;
        default:
            break;
        }
        
        
        
    }
    
    xItemsFromLoudout.Release();
    xItemCountsFromLoudout.Release();
}
// data: 0x01A39B3C
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uRemainingItemCount = 10;
// data: 0x01E67F8C
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uPlayerLoudout;
// data: 0x01E67F90
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uBinoculars;
// data: 0x01E67F94
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uRocks;
// data: 0x01E67F98
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentRifle;
// data: 0x01E67F9C
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentPistol;
// data: 0x01E67FA0
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentSecondaryWeapon;
// data: 0x01E67FA4
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uMaxItemCount;
// data: 0x01E67FA8
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uPreviousRemainingItemCount;
// data: 0x01E67FAC
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uCurrentItem;
// data: 0x01E67FB0
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_1;
// data: 0x01E67FB4
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_2;
// data: 0x01E67FB8
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_3;
// data: 0x01E67FBC
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_4;
// data: 0x01E67FC0
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_5;
// data: 0x01E67FC4
unsigned int Sniper2_Actor_PlayerLoadoutSelector::s_uItemCount_6;
