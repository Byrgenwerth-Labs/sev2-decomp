#pragma once

#include "Core/Asura_ClassFactory.h"
// vtable: 0x01990CBC
class Asura_SinglePlayerStats {
public:
    typedef Asura_AbstractClassFactory<Asura_SinglePlayerStats> ClassFactory;

    enum STATE {
        IDLE = 0,
        STARTING = 1,
        ENDING = 2
    };

    virtual unsigned int GetClassHash() const = 0;
    // match: 0x010BE090
    virtual Asura_SinglePlayerStats *Duplicate() const
    {
        Asura_SinglePlayerStats *pxNewClass;
        if (GetClassFactory().Create(*this, pxNewClass)) {
            return pxNewClass;
        } else {
            return NULL;
        }
    }
    // match: 0x010BE150
    static Asura_AbstractClassFactory<Asura_SinglePlayerStats> &GetClassFactory()
    {
        static Asura_AbstractClassFactory<Asura_SinglePlayerStats> xClassFactory;
        return xClassFactory;
    }
    virtual ~Asura_SinglePlayerStats();

    static bool StartGame();
    static bool EndGame();
    static void Update();
    static void AddConsoleCmdsAndVars();
    // match: 0x010BE580
    static Asura_SinglePlayerStats::STATE GetState() { return s_eState; }
    static const char *GetStateDebugText(Asura_SinglePlayerStats::STATE);

protected:
    Asura_SinglePlayerStats();
    // match: 0x010BE5C0
    static bool GetStartGameQueued() { return s_bStartGameQueued; }
    virtual void API_EnterState_StartingGame() = 0;
    virtual void API_EnterState_EndingGame() = 0;
    virtual bool API_UpdateState_StartingGame() = 0;
    virtual bool API_UpdateState_EndingGame() = 0;
    virtual void API_Update() = 0;
    virtual void API_Abort() = 0;

private:
    static void SetState(Asura_SinglePlayerStats::STATE);
    static void SetPlayAgain(bool);
    static void SetStartGameQueued(bool);
    static void UpdateDebugOutput();

    static Asura_SinglePlayerStats *s_pxInstance;
    static Asura_SinglePlayerStats::STATE s_eState;
    static bool s_bShowDebugOutput;
    static bool s_bStartGameQueued;
};
