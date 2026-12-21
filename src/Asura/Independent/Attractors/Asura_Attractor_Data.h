#pragma once

// vtable: 0x01926298
class Asura_Attractor_Data {
public:
    Asura_Attractor_Data();
    // match: 0x00C16250
    virtual ~Asura_Attractor_Data() { }
    // match: 0x00C15850
    void SetRadius(const float fRadius) { m_fRadius = fRadius; }






































    // match: 0x013B2BD0
    float GetRadius() const { return m_fRadius; }
    // match: 0x00C158A0
    void SetType(const unsigned int xType) { m_xType = xType; }
    unsigned int GetType() const;




    // match: 0x013B2C10
    unsigned int GetID() const { return m_uID; }
    void SetID(unsigned int);
    unsigned int GetNumLinks() const;
    unsigned int GetLink(unsigned int) const;
    // match: 0x00C16710
    void SetFlags(unsigned int uFlags) { m_uFlags = uFlags; }
    // match: 0x00C16A20
    unsigned int GetFlags() const { return m_uFlags; }
    // match: 0x00C16E10
    unsigned int GetGuid() const { return m_uID; }
    // match: 0x00C16F40
    bool IsDestroyed() const { return false; }
    void SetActive(bool);






    // match: 0x013B4970
    bool IsActive() const { return (m_uFlags & 1u) != 0u; }

private:
    friend class Asura_Chunk_Attractors;
    float m_fRadius;
    unsigned int m_xType;
    unsigned int m_uID;
    unsigned int m_uFlags;

protected:
    unsigned int m_uNumLinks;
    unsigned int *m_puLinks;
};
