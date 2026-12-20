#pragma once

class Asura_NetMsg;
class Asura_Vector_3;

// pdbx: 0x152CA, 20 bytes
class Sniper2_Message_Wind_ClientCreate {
public:
    // match: 0x0162CBC0
    void SetVelocity(Asura_Vector_3 xVelocity) { m_xVelocity = xVelocity; }
    // match: 0x0162AFA0
    Asura_Vector_3 GetVelocity() const { return m_xVelocity; }
    // match: 0x0162CC20
    void SetMaxSpeed(float fSpeed) { m_fMaxWindSpeed = fSpeed; }
    // match: 0x0162B000
    float GetMaxWindSpeed() const { return m_fMaxWindSpeed; }
    // match: 0x0162CC70
    void SetBlueprintHashID(const unsigned int uHashID) { m_uBlueprintHashID = uHashID; }
    // match: 0x0162B040
    unsigned int GetBlueprintHashID() const { return m_uBlueprintHashID; }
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
    // match: 0x0162CD80
    void SetVelocity(Asura_Vector_3 xVelocity) { m_xVelocity = xVelocity; }
    // match: 0x0162B080
    Asura_Vector_3 GetVelocity() const { return m_xVelocity; }
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x0162DD60
    static unsigned char GetNumFields() { return 1; }
private:
    /* 0x0000 */ Asura_Vector_3 m_xVelocity;
};
