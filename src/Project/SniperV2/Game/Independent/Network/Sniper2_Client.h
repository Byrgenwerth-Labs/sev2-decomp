#pragma once

class Asura_Message;
class Sniper2_EntityDamage_ApplyToEnvironment;

// guess: Sniper2_Client: out-of-line functions in Sniper2_Client.cpp (2)
// pdbx: 0x24CE4, 1 bytes
class Sniper2_Client {
public:
    static void MessageHandler(const Asura_Message *pxMessage);
private:
    Sniper2_Client();
    Sniper2_Client(const Sniper2_Client &);
    ~Sniper2_Client();
    static bool ApplyDamage(const Sniper2_EntityDamage_ApplyToEnvironment &xDamage);
    Sniper2_Client &operator=(const Sniper2_Client &);
};
