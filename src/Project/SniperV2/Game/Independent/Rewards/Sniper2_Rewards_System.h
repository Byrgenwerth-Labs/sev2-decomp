#pragma once

class Sniper2_Rewards_System {
public:
    static void Initialise();
    static void HandleEvent(unsigned int uEventHash, int iValue);
    static void Update();
    static void ClearRewardPopUpQueue();
};
