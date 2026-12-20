#include "Animation/IK/Asura_Animation_IK_Template_System.h"
#include "Animation/IK/Asura_Animation_IK_Template.h"

// data: 0x01A4368C
static bool g_bShuttingDown = false;

// data: 0x01A43690
Asura_TemplateHashTree<Asura_Animation_IK_Template *> Asura_Animation_IK_Template_System::s_xTemplateTree;
















// match: 0x00BDF920
void Asura_Animation_IK_Template_System::Initialise() { }
// match: 0x00BDF950
void Asura_Animation_IK_Template_System::Shutdown()
{
    g_bShuttingDown = true;
    s_xTemplateTree.Traverse(DeleteTemplate);
    s_xTemplateTree.Reset();
    g_bShuttingDown = false;
}
// match: 0x00BDF9C0
void Asura_Animation_IK_Template_System::Reset()
{
    Shutdown();
    Initialise();
}
// match: 0x00BDFA10
void Asura_Animation_IK_Template_System::DeleteTemplate(unsigned int uHash, Asura_Animation_IK_Template **const ppxTemplate)
{
    delete *ppxTemplate;
}
// match: 0x00BDFB10
const Asura_Animation_IK_Template *Asura_Animation_IK_Template_System::FindTemplate(unsigned int uHashID)
{
    Asura_Animation_IK_Template **pxResult = s_xTemplateTree.GetDataByHash(uHashID, true);
    if (pxResult)
        return *pxResult;
    return NULL;
}










// match: 0x00BDFB80
void Asura_Animation_IK_Template_System::AddTemplateToTree(Asura_Animation_IK_Template &xTemplate)
{
    if (s_xTemplateTree.AddNode(xTemplate.GetHashID(), &xTemplate))
        return;

    ASURA_ASSERTF(false, "IK Template 0x%08x already exists in tree", xTemplate.GetHashID());
}
// match: 0x00BDFCC0
void Asura_Animation_IK_Template_System::RemoveTemplateFromTree(const Asura_Animation_IK_Template &xTemplate)
{
    if (g_bShuttingDown)
        return;


    bool bOK = s_xTemplateTree.DeleteNodeByHash(xTemplate.GetHashID());

    ASURA_ASSERT(bOK, "failed to delete node from hash tree");
}
