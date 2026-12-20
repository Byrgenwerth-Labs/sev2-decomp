#pragma once

// vtable: 0x019958C8
class Asura_Physics_ForceField {
public:
    Asura_Physics_ForceField();
    virtual ~Asura_Physics_ForceField();
    // match: 0x01139FF0
    unsigned int GetGuid() const { return m_uGuid; }
    // match: 0x01139BC0
    bool IsDestroyed() const { return static_cast<bool>(m_bIsDestroyed); }
    // match: 0x01139C00
    bool IsActive() const { return static_cast<bool>(m_bIsActive); }
    // match: 0x00DCA890
    void SetActive(bool bActive) { m_bIsActive = bActive; }
    virtual void Update() = 0;
    virtual void DebugRender() = 0;
    static void UpdateAll();
    static void ResetAll();
    static void DebugRenderAll();
private:
    unsigned int m_uGuid;
    unsigned int m_bIsDestroyed : 1;
    unsigned int m_bIsActive : 1;
};
