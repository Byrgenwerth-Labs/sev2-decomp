#pragma once

class Asura_Physics_ContactCluster {
public:
    unsigned int GetNumberOfContacts() const;
    const Asura_AVector3 &GetContactNormal() const;
    const Asura_AVector3 &GetContactPosition(unsigned int uContact) const;
    void GetAverageContactPosition(Asura_AVector3 &) const;
    const Asura_Physics_ContactCluster *GetNextCluster() const;
    float GetPlanePenetrationConstant() const;
private:
    Asura_Physics_ContactCluster();
    ~Asura_Physics_ContactCluster();
    static Asura_Physics_ContactCluster *Create();
    static void Destroy(Asura_Physics_ContactCluster *pxCluster);
    bool AddContactPosition(const Asura_AVector3 &xBodyPosition, const Asura_AVector3 &xPosition, const Asura_AVector3 &xNormal, float fPenetration);

    Asura_Physics_ContactCluster *m_pxNextCluster;
    unsigned int m_uNumberOfContacts;
    float m_fPlanePenetrationConstant;
    Asura_AVector3 m_xNormal;
    Asura_AVector3 m_axContactPositions[15];
};

class Asura_Physics_ContactCluster_List {
public:
    Asura_Physics_ContactCluster_List();
    ~Asura_Physics_ContactCluster_List();
    void Reset();
    void Destroy();
    const Asura_Physics_ContactCluster *GetFirstCluster() const;
    void AddContactPosition(const Asura_AVector3 &xBodyPosition, const Asura_AVector3 &xPosition, const Asura_AVector3 &xNormal, float fPenetration);
private:
    Asura_Physics_ContactCluster *m_pxClusterHead;
};
