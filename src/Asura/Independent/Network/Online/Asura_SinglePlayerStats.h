#pragma once

#include "Core/Asura_ClassFactory.h"

class Asura_SinglePlayerStats {
public:
    typedef Asura_AbstractClassFactory<Asura_SinglePlayerStats> ClassFactory;

    enum STATE {
        IDLE = 0,
        STARTING = 1,
        ENDING = 2
    };

    virtual unsigned int GetClassHash() const = 0;
    virtual Asura_SinglePlayerStats *Duplicate() const;
    static Asura_AbstractClassFactory<Asura_SinglePlayerStats> &GetClassFactory();
    virtual ~Asura_SinglePlayerStats();

    static bool StartGame();
    static bool EndGame();
    static void Update();
    static void AddConsoleCmdsAndVars();
    static Asura_SinglePlayerStats::STATE GetState();
    static const char *GetStateDebugText(Asura_SinglePlayerStats::STATE);

protected:
    Asura_SinglePlayerStats();
    static bool GetStartGameQueued();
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
