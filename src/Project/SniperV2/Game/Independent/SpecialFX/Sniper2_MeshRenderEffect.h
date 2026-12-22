#pragma once

class Asura_Animation;

enum SNIPER2_MESHRENDEREFFECT_TYPE {
    SNIPER2_MESHRENDEREFFECT_INVALID = 0,
    SNIPER2_MESHRENDEREFFECT_XRAY = 1,
    SNIPER2_MESHRENDEREFFECT_TYPE_COUNT = 2
};

















// vtable: 0x019FF4A8
// identity-TODO: vtable 0x019FF4A8 has two _purecall slots through ILT 0x00B111B8.
// The gate splices the import thunk 0x01895F10 directly in both slots.
class Sniper2_MeshRenderEffect {
public:
    static void Initialise();
    static void Shutdown();
    static Sniper2_MeshRenderEffect *Create(SNIPER2_MESHRENDEREFFECT_TYPE);
    void Release();
    virtual void Render(const Asura_Animation &, unsigned int, unsigned int) const = 0;
    virtual SNIPER2_MESHRENDEREFFECT_TYPE GetType() const = 0;
    // match: 0x014DDF10
    bool IsEnabled() const { return m_bEnabled; }
    // match: 0x014DDF50
    bool IsVisible() const { return m_bVisible; }
    void SetEnabled(bool);
    void SetVisible(bool);
protected:
    // match: 0x01695920
    virtual ~Sniper2_MeshRenderEffect() { }
    Sniper2_MeshRenderEffect();
private:
    bool m_bEnabled;
    bool m_bVisible;
    static unsigned int m_auInstanceCounts[SNIPER2_MESHRENDEREFFECT_TYPE_COUNT];
};

// match: 0x01776550
inline void Sniper2_MeshRenderEffect::SetEnabled(bool bEnabled)
{
    m_bEnabled = bEnabled;
}
