#pragma once

class Asura_ResizingMempool;

class Asura_Physics_RigidBody_ContactVertex {
public:
    Asura_AVector3 m_xPosition;
    Asura_AVector3 m_xPrevPosition;
    Asura_AVector3 m_xNormal;
    Asura_Physics_RigidBody_ContactVertex *m_pxNext;
};

class Asura_Physics_Contact {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static Asura_Physics_Contact *Create();
    static void Destroy(Asura_Physics_Contact *pxContact);
    bool IsBroken();
    Asura_Physics_RigidBody_ContactVertex &GetContactVertex();
    Asura_Physics_RigidBody_ContactVertex *GetContactVertexPointer();
    const Asura_AVector3 &GetContactPosition() const;
    float GetMaxPenetration() const;
    unsigned int GetEnvironmentFace() const;
    unsigned int GetObjectFace() const;
    unsigned int GetObjectEdge() const;
    void SetContactPosition(const Asura_AVector3 &);
    void SetMaxPenetration(const float);
    void DecayPenetration();
    void SetEnvironmentFace(unsigned int);
    void SetObjectFace(unsigned int);
    void SetObjectEdge(unsigned int);
    void SetBrokenStatus(bool);
private:
    static Asura_ResizingMempool *s_pxContactPool;
    Asura_Physics_Contact();
    ~Asura_Physics_Contact();
    Asura_AVector3 m_xContactPosition;
    Asura_Physics_RigidBody_ContactVertex m_xVertex;
    float m_fMaxPenetration;
    bool m_bBroken;
    union {
        unsigned int m_uEnvironmentFaceIndex;
        unsigned int m_uObjectFaceIndex;
        unsigned int m_uObjectEdgeIndex;
    };
public:
    Asura_Physics_Contact *m_pxPrev;
    Asura_Physics_Contact *m_pxNext;
};
