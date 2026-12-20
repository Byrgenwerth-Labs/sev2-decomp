#pragma once

class Asura_NetMsg;
class Asura_Vector_3;

// pdbx: 0x152CA, 20 bytes
class Sniper2_Message_Wind_ClientCreate {
public:
    void SetVelocity(Asura_Vector_3 xVelocity);
    Asura_Vector_3 GetVelocity() const;
    void SetMaxSpeed(float fSpeed);
    float GetMaxWindSpeed() const;
    void SetBlueprintHashID(const unsigned int uHashID);
    unsigned int GetBlueprintHashID() const;
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x0162D930
    static unsigned char GetNumFields() { return 5; }
private:
    /* 0x0000 */ float m_fMaxWindSpeed;
    /* 0x0004 */ Asura_Vector_3 m_xVelocity;
    /* 0x0010 */ unsigned int m_uBlueprintHashID;
};

// pdbx: 0x152DD, 12 bytes
class Sniper2_Message_Wind_ClientUpdate {
public:
    void SetVelocity(Asura_Vector_3 xVelocity);
    Asura_Vector_3 GetVelocity() const;
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x0162DD60
    static unsigned char GetNumFields() { return 1; }
private:
    /* 0x0000 */ Asura_Vector_3 m_xVelocity;
};
