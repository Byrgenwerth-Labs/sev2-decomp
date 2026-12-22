#pragma once

#include "Collections/Asura_Collection_Vector.h"
class Asura_Blueprint;


















// pdbx: 0x24B56, 1 bytes
class Sniper2_Actor_PlayerLoadoutSelector {
    friend class Sniper2_FrontEnd_LoadingScreen; // guess: AddConsoleVars takes the addresses of the private statics
public:
    static void Initialise();
    static void Update();
    static void Reset();
    static const wchar_t *GetRifleName();
    static unsigned int GetRifleTextureHash();
    static unsigned int GetRifleDescriptionHash();
    static bool GetRifleNew();
    static const wchar_t *GetPistolName();
    static unsigned int GetPistolTextureHash();
    static unsigned int GetPistolDescriptionHash();
    static bool GetPistolNew();
    static const wchar_t *GetSecondaryName();
    static unsigned int GetSecondaryTextureHash();
    static unsigned int GetSecondaryDescriptionHash();
    static bool GetSecondaryNew();
    static const wchar_t *GetItemName(int iValue);
    static unsigned int GetItemTextureHash(int iValue);
    static unsigned int GetItemDescriptionHash(int iValue);
    // match: 0x0165C2F0
    static unsigned int GetRemainingItemCount() { return s_uRemainingItemCount; }
    static unsigned int GetItemCount(int iValue);
    static bool GetItemNew(int iValue);
    // match: 0x0165DDB0
    static bool HasRemainingItemCountChanged() { return s_uRemainingItemCount != s_uPreviousRemainingItemCount; }
    static bool CanSelectItem(int iValue);
    static bool CanSelectRifles();
    static bool CanSelectPistols();
    static bool CanSelectSecondaryWeapons();
    // match: 0x0165BE70
    static unsigned int GetRifleCount() { return s_xRifleList.GetSize(); }
    // match: 0x0165C170
    static unsigned int GetSecondaryCount() { return s_xSecondaryWeaponList.GetSize(); }
    // match: 0x0165BFF0
    static unsigned int GetPistolCount() { return s_xPistolList.GetSize(); }
    // match: 0x0165B970
    static unsigned int GetNumberOfItems() { return s_xItemsList.GetSize(); }
    static unsigned int GetPlayerLoadout() { return s_uPlayerLoudout; } // match: 0x01684220
    static unsigned int GetRifleOverride() { return s_xRifleList.GetSize() > 0 ? s_xRifleList[s_uCurrentRifle] : 0u; } // match: 0x01684260
    static unsigned int GetPistolOverride() { return s_xPistolList.GetSize() > 0 ? s_xPistolList[s_uCurrentPistol] : 0u; } // match: 0x016842F0
    static unsigned int GetSMGOverride() { return s_xSecondaryWeaponList.GetSize() > 0 ? s_xSecondaryWeaponList[s_uCurrentSecondaryWeapon] : 0u; } // match: 0x01684380
    // match: 0x0165DFE0
    static unsigned int GetItemOverride(unsigned int uItemIndex) { return uItemIndex < s_xItemsList.GetSize() ? s_xItemsList[uItemIndex] : 0u; }
    static unsigned int GetItemCountOverride(unsigned int uItemCount);
    static unsigned int GetNumberOfItemsSelectedByPlayer();
    static unsigned int GetNumberOfAvailableItems() { return s_xItemsList.GetSize(); } // match: 0x01684410
    static unsigned int GetTotalPlayerItemQuantity() { return (s_uMaxItemCount - s_uRemainingItemCount) != 0 ? s_uMaxItemCount - s_uRemainingItemCount : 0u; } // match: 0x01684460
    static unsigned int GetBinoculars() { return s_uBinoculars; } // match: 0x016844D0
    static unsigned int GetRocks() { return s_uRocks; } // match: 0x01684510
private:
    static void InitialiseListOfAvaiableInventory(const Asura_Blueprint &xLoudout);
    static void FilterWeaponListOnUnlocks(Asura_Collection_Vector<unsigned int> &xList);
    static void InitialiseDefaultLoadout(const Asura_Blueprint &xLoudout);
    static unsigned int s_uPlayerLoudout;
    static Asura_Collection_Vector<unsigned int> s_xRifleList;
    static Asura_Collection_Vector<unsigned int> s_xPistolList;
    static Asura_Collection_Vector<unsigned int> s_xSecondaryWeaponList;
    static Asura_Collection_Vector<unsigned int> s_xItemsList;
    static unsigned int s_uBinoculars;
    static unsigned int s_uRocks;
    static unsigned int s_uCurrentRifle;
    static unsigned int s_uCurrentPistol;
    static unsigned int s_uCurrentSecondaryWeapon;
    static unsigned int s_uMaxItemCount;
    static unsigned int s_uRemainingItemCount;
    static unsigned int s_uPreviousRemainingItemCount;
    static unsigned int s_uCurrentItem;
    static unsigned int s_uItemCount_1;
    static unsigned int s_uItemCount_2;
    static unsigned int s_uItemCount_3;
    static unsigned int s_uItemCount_4;
    static unsigned int s_uItemCount_5;
    static unsigned int s_uItemCount_6;
};
