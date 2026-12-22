#pragma once


















class Asura_Physics_ContactCluster {
public:


    // match: 0x011291A0
    unsigned int GetNumberOfContacts() const {
        return m_uNumberOfContacts;
    }

    // match: 0x011291E0
    const Asura_AVector3 &GetContactNormal() const {
        return m_xNormal;
    }

    // match: 0x01129220
    const Asura_AVector3 &GetContactPosition(unsigned int uContact) const {
        ASURA_ASSERT(uContact < m_uNumberOfContacts, "Code bug: index out of range");
        return m_axContactPositions[uContact];
    }

    void GetAverageContactPosition(Asura_AVector3 &) const;













    // match: 0x01129AB0
    const Asura_Physics_ContactCluster *GetNextCluster() const {
        return m_pxNextCluster;
    }

    // match: 0x0112A130
    float GetPlanePenetrationConstant() const {
        return m_fPlanePenetrationConstant;
    }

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
