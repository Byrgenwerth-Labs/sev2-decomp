#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"

class Asura_Animation_IK_Template;

class Asura_Animation_IK_Template_System {
    friend class Asura_Animation_IK_Template;
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static const Asura_Animation_IK_Template *FindTemplate(unsigned int);
private:
    static void DeleteTemplate(unsigned int, Asura_Animation_IK_Template **const);
    static void AddTemplateToTree(Asura_Animation_IK_Template &);
    static void RemoveTemplateFromTree(const Asura_Animation_IK_Template &);
    static Asura_TemplateHashTree<Asura_Animation_IK_Template *> s_xTemplateTree;
};
