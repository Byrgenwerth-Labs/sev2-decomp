#pragma once

#include "Collections/Deprecated/Asura_TemplateTree.h"
#include "Collections/Deprecated/Asura_LinkList.h"
#include "Core/Resources/Asura_ResourceSetWithOverride.h"
#include "FSFX/Asura_FSFX_Template.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_LinkList_It;
template <typename T> class Asura_LinkList_ConstIt;

class Asura_FSFX_HandlerItem {
public:
    // match: 0x00F6ADB0
    Asura_FSFX_HandlerItem() { Reset(); SetViewport(0.0f, 0.0f, 1.0f, 1.0f); }
    // match: 0x00F6ACB0
    // stop: incomplete: caller Asura_TemplateTree::AddNode(Key, Asura_Chunk_Stream &) not yet defined in Asura_TemplateTree.h
    Asura_FSFX_HandlerItem(unsigned int xTemplateHash, Asura_Chunk_Stream &xStream) { ReadFromChunkStream(xStream); }
private:
    Asura_FSFX_HandlerItem(const Asura_FSFX_HandlerItem &);
public:
    void Reset();
    void Update(const float);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    // match: 0x00F661F0
    void SetTarget(const float fValue, const float fTime)
    {
        m_fCurrentTime = 0.0f;
        m_fInitialValue = m_fCurrentValue;
        m_fSustainValue = m_fFinalValue = fValue;
        m_fAttackEndTime = m_fSustainEndTime = m_fDecayEndTime = fTime;
    }
    // match: 0x00F67B50
    void SetTargetAttackSustainDecay(const float fSustainValue, const float fReleaseValue, const float fAttackDuration, const float fSustainDuration, const float fDecayDuration)
    {
        m_fCurrentTime = 0.0f;
        m_fInitialValue = m_fCurrentValue;
        m_fSustainValue = fSustainValue;
        m_fFinalValue = fReleaseValue;
        m_fAttackEndTime = fAttackDuration;
        m_fSustainEndTime = m_fAttackEndTime + fSustainDuration;
        m_fDecayEndTime = m_fSustainEndTime + fDecayDuration;
    }
    // match: 0x00F66180
    void SetValue(const float fValue)
    {
        SetTarget(fValue, 0.0f);
    }
    // match: 0x00F66C60
    float GetValue() const
    {
        return m_fCurrentValue;
    }
    void SetViewport(const float, const float, const float, const float);
    // match: 0x00F66E40
    float GetX() const { return m_fX; }
    // match: 0x00F66E80
    float GetY() const { return m_fY; }
    // match: 0x00F66EC0
    float GetWidth() const { return m_fWidth; }
    // match: 0x00F66F00
    float GetHeight() const { return m_fHeight; }
private:
    float m_fCurrentTime;
    float m_fCurrentValue;
    float m_fInitialValue;
    float m_fSustainValue;
    float m_fFinalValue;
    float m_fAttackEndTime;
    float m_fSustainEndTime;
    float m_fDecayEndTime;
    float m_fX;
    float m_fY;
    float m_fWidth;
    float m_fHeight;
    Asura_FSFX_HandlerItem &operator=(const Asura_FSFX_HandlerItem &);
};

class Asura_FSFX_Handler {
    struct CompareTemplatesFunction {
        template <typename T>
        static int Compare(const T xTemplate1, const T xTemplate2)
        {
            return Asura_FSFX_Handler::CompareTemplates(xTemplate1, xTemplate2);
        }
    };
    friend struct CompareTemplatesFunction;
    typedef void (__cdecl *EnumerateTemplateCB)(void *, unsigned int, float, const Asura_FSFX_Template *);
public:
    Asura_FSFX_Handler(const unsigned int);
    void Update();
    void Render() const;
    void ResetAllTemplates();
    void ResetEnvironmentalTemplates(const Asura_FSFX_HandlerItem *);
    void ResetNonEnvironmentalTemplates(const Asura_FSFX_HandlerItem *);
    void ResetValue(const unsigned int);
    void SetValue(const unsigned int, const float, const float);
    void SetViewport(const unsigned int, const float, const float, const float, const float);
    void SetAttackSustainDecayValues(const unsigned int, const float, const float, const float, const float, const float);
    bool GetValue(const unsigned int, float &);
    bool IsEnviromentalEffectActive(const unsigned int);
    void EnumerateRenderedTemplates(void (__cdecl *)(void *, unsigned int, float, const Asura_FSFX_Template *), void *, unsigned int);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    // match: 0x00F68430
    unsigned int GetOwnerGuid() const { return m_xOwnerGuid; }
    void PrintDebugInfo() const;
    typedef Asura_TemplateTree<unsigned int, Asura_FSFX_HandlerItem, CompareTemplatesFunction> TemplateContainer;
    typedef Asura_TemplateTree_Iterator<unsigned int, Asura_FSFX_HandlerItem, CompareTemplatesFunction> TemplateIterator;
    typedef Asura_TemplateTree_ConstIterator<unsigned int, Asura_FSFX_HandlerItem, CompareTemplatesFunction> TemplateConstIterator;
private:
    unsigned int m_xOwnerGuid;
    Asura_TemplateTree<unsigned int, Asura_FSFX_HandlerItem, CompareTemplatesFunction> m_xTemplateContainer;
    static int CompareTemplates(const unsigned int, const unsigned int);
};

class Asura_FSFX_System {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void Render();
    static bool AddTemplate(Asura_FSFX_Template *const);
    static unsigned int GetNumTemplates();
    static const Asura_FSFX_Template *FindTemplate(const unsigned int);
    static void ClearAllHandlerTemplates();
    static Asura_FSFX_Handler *AddHandler(const unsigned int);
    static Asura_FSFX_Handler *FindHandler(const unsigned int);
    static void RemoveHandler(Asura_FSFX_Handler *const);
    static void EnumerateRenderedTemplates(void (__cdecl *)(void *, unsigned int, float, const Asura_FSFX_Template *), void *, unsigned int);
    static void SetValueInDefaultHandler(const unsigned int, const float, const float);
    static float GetFirstValueFromAllHandlers(const unsigned int);
    // match: 0x00D445B0
    static void SetViewport(const float fX, const float fY, const float fWidth, const float fHeight)
    {
        if (m_fX != fX || m_fY != fY || m_fWidth != fWidth || m_fHeight != fHeight) {
            m_fHeight = fHeight;
            m_fWidth = fWidth;
            m_fY = fY;
            m_fX = fX;
            Platform_SetViewport(m_fX, m_fY, m_fWidth, m_fHeight);
        }
    }
    static void EnableOverrideMap(unsigned int uHash, bool bDisableAllPreviouslyEnabledMaps);
    static void DisableOverrideMap(unsigned int);
    static bool IsOverrideMapEnabled(unsigned int);
    static void DisableAllOverrideMaps();
    static Asura_ResourceSetOverrideMap<Asura_FSFX_Template> *AllocateOverrideMap(unsigned int);
    static Asura_ResourceSetOverrideMap<Asura_FSFX_Template> *GetOverrideMapByHash(unsigned int);
    static void FreeOverrideMap(unsigned int);
    static void FreeAllOverrideMaps();
    static unsigned int GetNumOverrideMaps();
    static unsigned int GetNumEnabledOverrideMaps();
    static unsigned int GetOverride(unsigned int);
    // match: 0x00C2B120
    static Asura_ResourceSetWithOverride<Asura_FSFX_Template, 6> &GetResourceSet() { return s_xTemplateContainer; }
    // match: 0x00F5E8F0
    // Asura_FSFX_System::SetViewportForFinalRender
    static void SetViewportForFinalRender() { Platform_SetViewport(m_fX, m_fY, m_fWidth, m_fHeight); }
    typedef Asura_ListElt<Asura_FSFX_Handler *> HandlerContainerElement;
    typedef Asura_LinkList<Asura_FSFX_Handler *> HandlerContainer;
    typedef Asura_LinkList_It<Asura_FSFX_Handler *> HandlerIterator;
    typedef Asura_LinkList_ConstIt<Asura_FSFX_Handler *> HandlerConstIterator;
    typedef Asura_ResourceSetWithOverride<Asura_FSFX_Template, 6> TemplateContainer;
    typedef Asura_ResourceSetWithOverride_ResourceIterator<Asura_FSFX_Template, 10> TemplateIterator;
    typedef Asura_ResourceSetWithOverride_ConstResourceIterator<Asura_FSFX_Template, 10> TemplateConstIterator;
private:
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static void Platform_BeginRender();
    static void Platform_EndRender();
    static void Platform_SetViewport(const float, const float, const float, const float);
    static void PlatformProject_Initialise();
    static void PlatformProject_Reset();
    static void PlatformProject_Shutdown();
    static Asura_ResourceSetWithOverride<Asura_FSFX_Template, 6> s_xTemplateContainer;
    static Asura_LinkList<Asura_FSFX_Handler *> s_xHandlerContainer;
    static Asura_FSFX_Handler *s_pxDefaultHandler;
    static float m_fX;
    static float m_fY;
    static float m_fWidth;
    static float m_fHeight;
    static bool m_bPrintRenderedFSFX;
};

// match: 0x017764B0
inline void Asura_FSFX_System::EnableOverrideMap(unsigned int uHash, bool bDisableAllPreviouslyEnabledMaps) { s_xTemplateContainer.EnableOverrideMap(uHash, bDisableAllPreviouslyEnabledMaps); }

// match: 0x017745D0
inline void Asura_FSFX_System::DisableAllOverrideMaps() { s_xTemplateContainer.DisableAllOverrideMaps(); }
