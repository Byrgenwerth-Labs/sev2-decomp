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
    friend class Asura_Physics_ContactCluster_List;

    Asura_Physics_ContactCluster();
    ~Asura_Physics_ContactCluster();
    static Asura_Physics_ContactCluster *Create();
    static void Destroy(Asura_Physics_ContactCluster *pxCluster);



    // match: 0x01113550
    bool AddContactPosition(const Asura_AVector3 &xBodyPosition, const Asura_AVector3 &xPosition, const Asura_AVector3 &xNormal, float fPenetration)
    {
        if (m_uNumberOfContacts != 0u)
        {

            if (!xNormal.ApproximatelyEquals(m_xNormal))
            {
                return false;
            }


            if (m_uNumberOfContacts >= 15u)
            {


                return false;
            }

        } else {


            m_xNormal = xNormal;
        }

        m_fPlanePenetrationConstant = Asura_Maths::Max<float>(m_fPlanePenetrationConstant, (xBodyPosition * m_xNormal) + fPenetration);

        bool bNewPoint = true;
        for (unsigned int u = 0; u < m_uNumberOfContacts; ++u)
        {
            if (m_axContactPositions[u].ApproximatelyEquals(xPosition))
            {
                bNewPoint = false;
                break;
            }
        }

        if (bNewPoint)
        {
            m_axContactPositions[m_uNumberOfContacts++] = xPosition;
        }

        return true;

    }

    Asura_Physics_ContactCluster *m_pxNextCluster;
    unsigned int m_uNumberOfContacts;
    float m_fPlanePenetrationConstant;
    Asura_AVector3 m_xNormal;
    Asura_AVector3 m_axContactPositions[15];
};


class Asura_Physics_ContactCluster_List {
public:




    // match: 0x01111B30
    Asura_Physics_ContactCluster_List() : m_pxClusterHead(NULL)
    {
    }
    // match: 0x0110E210
    ~Asura_Physics_ContactCluster_List()
    {
        Destroy();
    }
    // match: 0x0110F020
    void Reset()
    {
        Destroy();
    }
    // match: 0x0110E260
    void Destroy()
    {
        Asura_Physics_ContactCluster *pxCluster = m_pxClusterHead;

        while (pxCluster)
        {
            Asura_Physics_ContactCluster *pxNextCluster = pxCluster->m_pxNextCluster;

            Asura_Physics_ContactCluster::Destroy(pxCluster);

            pxCluster = pxNextCluster;
        }

        m_pxClusterHead = NULL;
    }
    // match: 0x0110F070
    const Asura_Physics_ContactCluster *GetFirstCluster() const
    {
        return m_pxClusterHead;
    }
    // match: 0x01113430
    void AddContactPosition(const Asura_AVector3 &xBodyPosition, const Asura_AVector3 &xPosition, const Asura_AVector3 &xNormal, float fPenetration)
    {
        if (m_pxClusterHead)
        {

            for (Asura_Physics_ContactCluster *pxCluster = m_pxClusterHead; pxCluster; pxCluster = pxCluster->m_pxNextCluster)
            {

                if (pxCluster->AddContactPosition(xBodyPosition, xPosition, xNormal, fPenetration)) { return; }
            }


            Asura_Physics_ContactCluster *pxNewCluster = Asura_Physics_ContactCluster::Create();
            pxNewCluster->AddContactPosition(xBodyPosition, xPosition, xNormal, fPenetration);



            pxNewCluster->m_pxNextCluster = m_pxClusterHead;
            m_pxClusterHead = pxNewCluster;

        } else {


            Asura_Physics_ContactCluster *pxNewCluster = Asura_Physics_ContactCluster::Create();
            pxNewCluster->AddContactPosition(xBodyPosition, xPosition, xNormal, fPenetration);

            m_pxClusterHead = pxNewCluster;
        }
    }
private:
    Asura_Physics_ContactCluster *m_pxClusterHead;
};
