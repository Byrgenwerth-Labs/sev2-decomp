#pragma once

#include "Network/Online/Asura_SinglePlayerStats.h"

// vtable: 0x01991BFC
class Asura_LAN_SinglePlayerStats : public Asura_SinglePlayerStats {
public:
    // match: 0x010CB860
    static unsigned int GetStaticClassHash() { return 0xA842B699u; }
    // match: 0x010CB9A0
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }

    // match: 0x010CB940
    Asura_LAN_SinglePlayerStats() {}
    // match: 0x010CBA60
    virtual ~Asura_LAN_SinglePlayerStats() {}

protected:
    virtual void API_EnterState_StartingGame();
    virtual void API_EnterState_EndingGame();
    virtual bool API_UpdateState_StartingGame();
    virtual bool API_UpdateState_EndingGame();
    virtual void API_Update();
    virtual void API_Abort();
};
