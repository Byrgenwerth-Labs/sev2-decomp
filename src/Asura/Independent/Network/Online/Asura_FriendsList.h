#pragma once

#include "Core/Asura_ClassFactory.h"
#include "Network/Online/API/Asura_NetAPIManager.h"
class Asura_Lobby_Player;

// vtable: 0x01988C50
class Asura_FriendsList {
public:
    typedef Asura_AbstractClassFactory<Asura_FriendsList> ClassFactory;

    virtual unsigned int GetClassHash() const = 0;

    // match: 0x01092B50
    virtual Asura_FriendsList *Duplicate() const
    {
        Asura_FriendsList *pxNewClass;
        if (GetClassFactory().Create(*this, pxNewClass))
        {
            return pxNewClass;
        }
        else
        {
            return NULL;
        }
    }

    // match: 0x01092C10
    static Asura_AbstractClassFactory<Asura_FriendsList> &GetClassFactory()
    {
        static Asura_AbstractClassFactory<Asura_FriendsList> xClassFactory;
        return xClassFactory;
    }

    virtual ~Asura_FriendsList();

    static void Initialise();
    static void Shutdown();
    static void Refresh();
    static void ShowFriendsGUI();
    static bool IsFriendsGUIActive();
    static void FriendsGUIDeactivated();
    // match: 0x010A8C70
    static bool IsPlayerAFriend(const Asura_Lobby_Player &xPlayer) { return s_pxInstance->API_IsPlayerAFriend(xPlayer); }
    // match: 0x0108FA80
    static bool IsPlayerBlocked(const Asura_Lobby_Player &xPlayer) { return s_pxInstance->API_IsPlayerBlocked(xPlayer); }
protected:
    Asura_FriendsList();
    virtual void API_Initialise() = 0;
    virtual void API_Shutdown() = 0;
    virtual void API_Refresh() = 0;
    virtual bool API_ShowFriendsGUI() = 0;
    virtual bool API_IsPlayerAFriend(const Asura_Lobby_Player &) = 0;
    virtual bool API_IsPlayerBlocked(const Asura_Lobby_Player &) = 0;

    static bool s_bFriendsGUIActive;
    static Asura_FriendsList *s_pxInstance;
};
