#pragma once

// vtable: 0x01926298
class Asura_Attractor_Data {
public:
    Asura_Attractor_Data();
    virtual ~Asura_Attractor_Data();
    void SetRadius(const float);






































    // match: 0x013B2BD0
    float GetRadius() const { return m_fRadius; }
    void SetType(const unsigned int);
    unsigned int GetType() const;




    // match: 0x013B2C10
    unsigned int GetID() const { return m_uID; }
    void SetID(unsigned int);
    unsigned int GetNumLinks() const;
    unsigned int GetLink(unsigned int) const;
    void SetFlags(unsigned int);
    unsigned int GetFlags() const;
    unsigned int GetGuid() const;
    bool IsDestroyed() const;
    bool IsActive() const;
    void SetActive(bool);

private:
    float m_fRadius;
    unsigned int m_xType;
    unsigned int m_uID;
    unsigned int m_uFlags;

protected:
    unsigned int m_uNumLinks;
    unsigned int *m_puLinks;
};
