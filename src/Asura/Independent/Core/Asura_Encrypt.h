#pragma once

class Asura_Encrypt {
public:
    static void TEA_Decrypt(void *, const unsigned int);
    static void TEA_Encrypt(void *, const unsigned int, const bool);
    static void TEA_SetKey(const char *, const unsigned int);
    static void TEA_ResetKey();
private:
    static char s_acTEA_Key[16];
};
