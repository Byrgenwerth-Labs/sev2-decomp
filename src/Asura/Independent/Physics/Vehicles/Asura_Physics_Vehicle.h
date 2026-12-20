#pragma once

#include "Core/Asura_HashedList.h"

class Asura_Physics_Vehicle {
public:
    Asura_Physics_Vehicle();
    virtual ~Asura_Physics_Vehicle();
    unsigned int GetGuid() const;
    // match: 0x010D76A0
    bool IsDestroyed() const { return false; }
    virtual void Update();
    virtual void DebuggingRender();

private:
    unsigned int m_uGuid;
    static unsigned int s_uNextGuid;
    static Asura_Hashed_List<Asura_Physics_Vehicle> s_xVehicleList;

public:
    // match: 0x010CF2E0
    static Asura_Hashed_List<Asura_Physics_Vehicle> &GetVehicleList() { return s_xVehicleList; }
};
