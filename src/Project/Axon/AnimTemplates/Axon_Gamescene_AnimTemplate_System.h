#pragma once

class Asura_MetaTag_Query;
template <typename T> class Asura_MetaTaggedResource_Library;
template <typename T> class Asura_TemplateHashTree;
class Axon_Gamescene_AnimTemplate;

// vtable: 0x019CA258
class Axon_Gamescene_AnimTemplate_System {
public:
    // match: 0x014661B0
    virtual ~Axon_Gamescene_AnimTemplate_System() { } // vtable +0x00
    static Axon_Gamescene_AnimTemplate *GetAnimTemplateByID(const unsigned int uUniqueID);
    static float GetTimeForAnimSequence();
    static void Initialise();
    static Axon_Gamescene_AnimTemplate_System *Project_CreateAnimTemplateSystem();
    static Axon_Gamescene_AnimTemplate_System *GetInstance();
    static void Shutdown();
    static bool AddAnimTemplate(Axon_Gamescene_AnimTemplate *pxTemplate);
    static unsigned int FindMatchingTemplate(const Asura_MetaTag_Query &xQuery);
private:
    static void DeleteAnimTemplate(unsigned int uUniqueID, Axon_Gamescene_AnimTemplate **ppxTemplate);
    static void RegisterTemplateWithResourceLibrary(const Axon_Gamescene_AnimTemplate &xTemplate);
    static void UnregisterTemplateFromResourceLibrary(const Axon_Gamescene_AnimTemplate &xTemplate);
    static Axon_Gamescene_AnimTemplate_System *s_pxThis;
    static Asura_TemplateHashTree<Axon_Gamescene_AnimTemplate *> s_xAnimTemplatePtrTree;
    static Asura_MetaTaggedResource_Library<Axon_Gamescene_AnimTemplate> s_xTemplateLibrary;
};
