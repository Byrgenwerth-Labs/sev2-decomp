#include "FSFX/Asura_FSFX_System.h"
#include "FSFX/Asura_FSFX_Template.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Rendering/Asura_Render.h"
#include "Debugging/Asura_DebugText.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Interface/Asura_CommandConsole.h"

// data: 0x01BAA798
Asura_ResourceSetWithOverride<Asura_FSFX_Template, 6> Asura_FSFX_System::s_xTemplateContainer("FSFX");
// data: 0x01BAA8D4
Asura_LinkList<Asura_FSFX_Handler *> Asura_FSFX_System::s_xHandlerContainer;
// data: 0x01BAA780
Asura_FSFX_Handler *Asura_FSFX_System::s_pxDefaultHandler = NULL;
// data: 0x01BAA784
float Asura_FSFX_System::m_fX = 0.0f;
// data: 0x01BAA788
float Asura_FSFX_System::m_fY = 0.0f;
// data: 0x01A2E35C
float Asura_FSFX_System::m_fWidth = 1.0f;
// data: 0x01A2E360
float Asura_FSFX_System::m_fHeight = 1.0f;
// data: 0x01BAA778
bool Asura_FSFX_System::m_bPrintRenderedFSFX = false;










// match: 0x00F65C00
void Asura_FSFX_HandlerItem::Reset()
{
    m_fCurrentTime = 0.0f;
    m_fCurrentValue = 0.0f;
    m_fInitialValue = 0.0f;
    m_fSustainValue = 0.0f;
    m_fFinalValue = 0.0f;
    m_fAttackEndTime = 0.0f;
    m_fSustainEndTime = 0.0f;
    m_fDecayEndTime = 0.0f;
}




// match: 0x00F65CE0
void Asura_FSFX_HandlerItem::SetViewport(const float fX, const float fY, const float fWidth, const float fHeight)
{
    m_fX = Asura_Maths::Min<float>(1.0f, fX);
    m_fY = Asura_Maths::Min<float>(1.0f, fY);
    m_fWidth = Asura_Maths::Min<float>(fWidth, 1.0f - m_fX);
    m_fHeight = Asura_Maths::Min<float>(fHeight, 1.0f - m_fY);
}

// match: 0x00F65E10
void Asura_FSFX_HandlerItem::Update(const float fTimeStep)
{
    if (m_fDecayEndTime > m_fCurrentTime)
    {
        m_fCurrentTime += fTimeStep;
        if (m_fAttackEndTime > m_fCurrentTime)
        {
            const float fParametric = m_fCurrentTime / m_fAttackEndTime;
            m_fCurrentValue = Asura_Maths::Lerp(m_fInitialValue, m_fSustainValue, fParametric);
        }
        else if (m_fSustainEndTime > m_fCurrentTime)
        {
            m_fCurrentValue = m_fSustainValue;
        }
        else
        {
            const float fDuration = m_fDecayEndTime - m_fSustainEndTime;
            const float fTime = m_fCurrentTime - m_fSustainEndTime;
            if (fDuration > 0.0f && fDuration > fTime)
            {
                const float fParametric = fTime / fDuration;
                m_fCurrentValue = Asura_Maths::Lerp(m_fSustainValue, m_fFinalValue, fParametric);
            }
            else
            {
                SetValue(m_fFinalValue);
            }
        }
    }
    else
    {
        m_fCurrentValue = m_fFinalValue;
    }
}











// match: 0x00F662A0
void Asura_FSFX_HandlerItem::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    switch (uVersion)
    {
    case 1:
        {
            float fTarget;
            float fValue;
            float fVelocity;
            xStream >> fTarget;
            xStream >> fValue;
            xStream >> fVelocity;
            if (fValue == fTarget)
            {
                SetValue(fTarget);
            }
            else
            {
                const float fTime = Asura_Maths::Abs((fTarget - fVelocity) / fVelocity);
                SetTarget(fTarget, fTime);
            }
            break;
        }
    case 2:
        {
            xStream >> m_fCurrentTime;
            xStream >> m_fCurrentValue;
            xStream >> m_fInitialValue;
            xStream >> m_fSustainValue;
            xStream >> m_fFinalValue;
            xStream >> m_fAttackEndTime;
            xStream >> m_fSustainEndTime;
            xStream >> m_fDecayEndTime;
        }
        break;
    default:
        {









            ASURA_ASSERT(false, "Unexpected version number found.");
        }
        break;
    }
}
// match: 0x00F665A0
void Asura_FSFX_HandlerItem::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 2u;
    xStream << m_fCurrentTime;
    xStream << m_fCurrentValue;
    xStream << m_fInitialValue;
    xStream << m_fSustainValue;
    xStream << m_fFinalValue;
    xStream << m_fAttackEndTime;
    xStream << m_fSustainEndTime;
    xStream << m_fDecayEndTime;
}








// match: 0x00F666B0
int Asura_FSFX_Handler::CompareTemplates(const unsigned int xTemplate1, const unsigned int xTemplate2)
{
    if (xTemplate1 == xTemplate2)
    {
        return 0;
    }
    else
    {
        const Asura_FSFX_Template *pxTemplate1 = Asura_FSFX_System::FindTemplate(xTemplate1);
        const Asura_FSFX_Template *pxTemplate2 = Asura_FSFX_System::FindTemplate(xTemplate2);
        if (pxTemplate2 == NULL || pxTemplate1 == NULL)
        {


            ASURA_ASSERT(false, "Compare Template attempting to access NULL pointer!");
            return 0;
        }
        const int iPriority1 = pxTemplate1->GetPriority();
        const int iPriority2 = pxTemplate2->GetPriority();
        const int iPriorityDifference = iPriority1 - iPriority2;
        if (iPriorityDifference == 0)
        {
            return static_cast<int>(pxTemplate1 - pxTemplate2);
        }
        else
        {
            return iPriorityDifference;
        }
    }
}




// match: 0x00F66830
Asura_FSFX_Handler::Asura_FSFX_Handler(const unsigned int xOwnerGuid)
    : m_xOwnerGuid(xOwnerGuid)
{
}


// match: 0x00F668A0
void Asura_FSFX_Handler::Update()
{
    const float fTime = Asura_Timers::GetFrameTime();

    for (TemplateIterator xIterator(m_xTemplateContainer); !xIterator.Done(); xIterator.Next())
    {
        Asura_FSFX_HandlerItem *pxItem = xIterator.GetCurrent();
        if (pxItem != NULL)
        {
            pxItem->Update(fTime);
        }
    }
}



// match: 0x00F669A0
void Asura_FSFX_Handler::PrintDebugInfo() const
{
    if (Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_FSFX))
    {
        unsigned int uY = 8;
        for (TemplateConstIterator xIterator(m_xTemplateContainer); !xIterator.Done(); xIterator.Next())
        {
            const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(xIterator.GetCurrentKey());
            const Asura_FSFX_HandlerItem *pxItem = xIterator.GetCurrent();
            if (pxItem != NULL && pxTemplate != NULL)
            {
                unsigned int uARGB;
                if (pxItem->GetValue() > 0.0f)
                {
                    uARGB = 0xFFFFFFFF;
                }
                else
                {
                    uARGB = 0x7FFFFFFF;
                }
                Asura_DebugText::AddTextBlock(5, uY++, uARGB, 0, "%s: intensity=%.02f; priority=%i", pxTemplate->GetName(), pxItem->GetValue(), pxTemplate->GetPriority());
                Asura_ListElt<Asura_FSFX_Component *> *pxComponentList = pxTemplate->GetComponentList();
                Asura_FSFX_Component::Platform ePlatform = static_cast<Asura_FSFX_Component::Platform>(Asura_FSFX_Template::Platform_GetPlatformFlag());
                for (const Asura_ListElt<Asura_FSFX_Component *> *pxList = pxComponentList; pxList != NULL; pxList = pxList->Next())
                {
                    const Asura_FSFX_Component *pxComponent = pxList->Data();
                    if (pxComponent->IsPlatformEnabled(ePlatform))
                    {
                        pxComponent->PrintDebugInfo(8, uY++, uARGB);
                    }
                }
            }
        }
    }
}


















// match: 0x00F66CA0
void Asura_FSFX_Handler::Render() const
{
    if (Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_FSFX))
    {
        for (TemplateConstIterator xIterator(m_xTemplateContainer); !xIterator.Done(); xIterator.Next())
        {
            const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(xIterator.GetCurrentKey());
            const Asura_FSFX_HandlerItem *pxItem = xIterator.GetCurrent();
            if (pxItem != NULL && pxTemplate != NULL)
            {
                const float fValue = pxItem->GetValue();
                Asura_FSFX_System::SetViewport(pxItem->GetX(), pxItem->GetY(), pxItem->GetWidth(), pxItem->GetHeight());
                if (fValue > 0.0f)
                {
                    pxTemplate->Render(fValue);
                }
            }
        }
        Asura_Render::AllowFullScreenRendering();
    }
}







// match: 0x00F66F40
void Asura_FSFX_Handler::EnumerateRenderedTemplates(EnumerateTemplateCB pCB, void *pContext, unsigned int uFilter)
{
    if (Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_FSFX))
    {
        for (TemplateConstIterator xIterator(m_xTemplateContainer); !xIterator.Done(); xIterator.Next())
        {
            unsigned int uHash = xIterator.GetCurrentKey();
            const Asura_FSFX_Template *pxTemplate = (uHash != 0) ? Asura_FSFX_System::FindTemplate(uHash) : NULL;
            const Asura_FSFX_HandlerItem *pxItem = xIterator.GetCurrent();
            if (pxItem != NULL && pxTemplate != NULL)
            {
                const float fValue = pxItem->GetValue();
                if (fValue > 0.0f && (uFilter == 0 || uFilter == uHash))
                {
                    pCB(pContext, uHash, fValue, pxTemplate);
                }
            }
        }
    }
}




// match: 0x00F670F0
void Asura_FSFX_Handler::ResetAllTemplates()
{
    m_xTemplateContainer.Reset();
}
// match: 0x00F67150
void Asura_FSFX_Handler::ResetEnvironmentalTemplates(const Asura_FSFX_HandlerItem *pxItemToIgnore)
{
    for (TemplateIterator xIterator(m_xTemplateContainer); !xIterator.Done(); xIterator.Next())
    {
        const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(xIterator.GetCurrentKey());
        if (pxTemplate != NULL && pxTemplate->IsEnvironmentalEffect())
        {
            Asura_FSFX_HandlerItem *pxItem = xIterator.GetCurrent();
            if (pxItem != NULL && pxItem != pxItemToIgnore)
            {
                pxItem->Reset();
            }
        }
    }
}


// match: 0x00F672B0
void Asura_FSFX_Handler::ResetNonEnvironmentalTemplates(const Asura_FSFX_HandlerItem *pxItemToIgnore)
{
    for (TemplateIterator xIterator(m_xTemplateContainer); !xIterator.Done(); xIterator.Next())
    {
        const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(xIterator.GetCurrentKey());
        if (pxTemplate != NULL && !pxTemplate->IsEnvironmentalEffect())
        {
            Asura_FSFX_HandlerItem *pxItem = xIterator.GetCurrent();
            if (pxItem != NULL && pxItem != pxItemToIgnore)
            {
                pxItem->Reset();
            }
        }
    }
}


// match: 0x00F673D0
void Asura_FSFX_Handler::ResetValue(const unsigned int uNameHash)
{
    Asura_FSFX_HandlerItem *pxItem = m_xTemplateContainer.GetData(uNameHash, true);
    if (pxItem != NULL)
    {
        pxItem->Reset();
        const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(uNameHash);
        if (pxTemplate != NULL)
        {
            pxItem->SetViewport(pxTemplate->GetX(), pxTemplate->GetY(), pxTemplate->GetWidth(), pxTemplate->GetHeight());
        }
    }
}

// match: 0x00F674B0
void Asura_FSFX_Handler::SetValue(const unsigned int uNameHash, const float fValue, const float fTime)
{
    const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(uNameHash);
    if (pxTemplate == NULL)
    {

        ASURA_ASSERT(false, "Cant find FSFX template to SetValue()");
    }
    else
    {
        Asura_FSFX_HandlerItem *pxItem = m_xTemplateContainer.GetData(uNameHash, true);

        if (pxItem == NULL)
        {
            pxItem = m_xTemplateContainer.AddNode(uNameHash);
            pxItem->SetViewport(pxTemplate->GetX(), pxTemplate->GetY(), pxTemplate->GetWidth(), pxTemplate->GetHeight());
        }


        if (fValue > 0.0f && pxTemplate->IsEnvironmentalEffect())
        {

            ResetEnvironmentalTemplates(pxItem);
        }

        if (fTime == 0.0f)
        {
            pxItem->SetValue(fValue);
        }
        else
        {
            pxItem->SetTarget(fValue, fTime);
        }
    }
}
// match: 0x00F67670
void Asura_FSFX_Handler::SetViewport(const unsigned int uNameHash, const float fX, const float fY, const float fWidth, const float fHeight)
{
    const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(uNameHash);
    if (pxTemplate == NULL)
    {

        ASURA_ASSERT(false, "Cant find FSFX template to SetValue()");
    }
    else
    {
        Asura_FSFX_HandlerItem *pxItem = m_xTemplateContainer.GetData(uNameHash, true);

        if (pxItem == NULL)
        {
            pxItem = m_xTemplateContainer.AddNode(uNameHash);
            pxItem->SetValue(0.0f);
        }
        pxItem->SetViewport(fX, fY, fWidth, fHeight);
    }
}

// match: 0x00F677B0
bool Asura_FSFX_Handler::GetValue(const unsigned int uNameHash, float &fReturnValue)
{
    Asura_FSFX_HandlerItem *pxItem = m_xTemplateContainer.GetData(uNameHash, true);
    if (pxItem != NULL)
    {
        fReturnValue = pxItem->GetValue();
        return true;
    }
    fReturnValue = 0.0f;
    return false;
}


// match: 0x00F67850
bool Asura_FSFX_Handler::IsEnviromentalEffectActive(const unsigned int uHashToIgnore)
{
    for (TemplateIterator xIterator(m_xTemplateContainer); !xIterator.Done(); xIterator.Next())
    {
        const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(xIterator.GetCurrentKey());
        if (pxTemplate != NULL && pxTemplate->IsEnvironmentalEffect() && pxTemplate->GetNameHash() != uHashToIgnore)
        {
            Asura_FSFX_HandlerItem *pxItem = xIterator.GetCurrent();
            if (pxItem != NULL && pxItem->GetValue() > 0.0f)
            {
                return true;
            }
        }
    }
    return false;
}



// match: 0x00F679F0
void Asura_FSFX_Handler::SetAttackSustainDecayValues(const unsigned int uNameHash, const float fSustainValue, const float fReleaseValue, const float fAttackDuration, const float fSustainDuration, const float fDecayDuration)
{
    const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(uNameHash);
    if (pxTemplate == NULL)
    {

        ASURA_ASSERT(false, "Cant find FSFX template to SetAttackSustainDecayValues()");
    }
    else
    {
        Asura_FSFX_HandlerItem *pxItem = m_xTemplateContainer.GetData(uNameHash, true);

        if (pxItem == NULL)
        {
            pxItem = m_xTemplateContainer.AddNode(uNameHash);
        }


        if (pxTemplate->IsEnvironmentalEffect())
        {

            ResetEnvironmentalTemplates(pxItem);
        }

        pxItem->SetTargetAttackSustainDecay(fSustainValue, fReleaseValue, fAttackDuration, fSustainDuration, fDecayDuration);
    }
}
// match: 0x00F67C10
void Asura_FSFX_Handler::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    switch (uVersion)
    {
    case 1:
        {
            unsigned int uNumTemplates;
            xStream >> uNumTemplates;
            for (unsigned int u = 0; u < uNumTemplates; ++u)
            {
                unsigned int uHash;
                xStream >> uHash;
                const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(uHash);
                (void)pxTemplate; // RULE-EXCEPTION: R17, PDB local pxTemplate is unused and triggers C4189 under -W4 -WX
                m_xTemplateContainer.AddNode(uHash, xStream);
            }
            break;
        }
    default:
        {







            ASURA_ASSERT(false, "Unexpected version number found.");
        }
        break;
    }
}
// match: 0x00F67DC0
void Asura_FSFX_Handler::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uNumTemplates = m_xTemplateContainer.GetNumberOfNodes();
    xStream << 1u;
    xStream << uNumTemplates;

    for (TemplateConstIterator xIterator(m_xTemplateContainer); !xIterator.Done(); xIterator.Next())
    {
        const Asura_FSFX_Template *pxTemplate = Asura_FSFX_System::FindTemplate(xIterator.GetCurrentKey());
        if (pxTemplate != NULL)
        {
            const Asura_FSFX_HandlerItem *pxItem = xIterator.GetCurrent();
            const unsigned int uHash = pxTemplate->GetNameHash();
            xStream << uHash;
            pxItem->WriteToChunkStream(xStream);
        }
    }
}





















































// match: 0x00F67F10
void Asura_FSFX_System::Initialise()
{
    Platform_Initialise();
    PlatformProject_Initialise();

    if (!Asura_CommandConsole::VarExists(L"Render.FSFX.PrintRenderedFSFX"))
    {
        Asura_CommandConsole::AddVar(L"Render.FSFX.PrintRenderedFSFX", &m_bPrintRenderedFSFX);
    }

    s_pxDefaultHandler = AddHandler(1);
}






// match: 0x00F67FA0
void Asura_FSFX_System::Shutdown()
{
    if (s_pxDefaultHandler != NULL)
    {
        RemoveHandler(s_pxDefaultHandler);
        s_pxDefaultHandler = NULL;
    }

    PlatformProject_Shutdown();
    Platform_Shutdown();

    GetResourceSet().Reset();
}


// match: 0x00F68030
void Asura_FSFX_System::Reset()
{
    PlatformProject_Reset();
    Platform_Reset();

    if (s_pxDefaultHandler != NULL)
    {
        s_pxDefaultHandler->ResetAllTemplates();
    }
}









// match: 0x00F680A0
void Asura_FSFX_System::ClearAllHandlerTemplates()
{
    for (HandlerIterator xIterator(s_xHandlerContainer); !xIterator.Done(); xIterator.Next())
    {
        Asura_FSFX_Handler **ppxHandler = xIterator.GetCurrent();
        Asura_FSFX_Handler *pxHandler = (ppxHandler == NULL) ? NULL : *ppxHandler;
        if (pxHandler != NULL)
        {
            pxHandler->ResetAllTemplates();
        }
    }
}

// match: 0x00F681A0
Asura_FSFX_Handler *Asura_FSFX_System::AddHandler(const unsigned int xOwnerGuid)
{
    Asura_FSFX_Handler *pxHandler = FindHandler(xOwnerGuid);
    if (pxHandler == NULL)
    {

        pxHandler = new Asura_FSFX_Handler(xOwnerGuid);
        s_xHandlerContainer.Push_Back(pxHandler);
        return pxHandler;
    }
    else
    {

        ASURA_ASSERT(false, "Handler already exists");
        return NULL;
    }
}

// match: 0x00F68320
Asura_FSFX_Handler *Asura_FSFX_System::FindHandler(const unsigned int xOwnerGuid)
{
    for (HandlerIterator xIterator(s_xHandlerContainer); !xIterator.Done(); xIterator.Next())
    {
        Asura_FSFX_Handler **ppxHandler = xIterator.GetCurrent();
        Asura_FSFX_Handler *pxHandler = (ppxHandler == NULL) ? NULL : *ppxHandler;
        if (pxHandler != NULL && pxHandler->GetOwnerGuid() == xOwnerGuid)
        {
            return pxHandler;
        }
    }
    return NULL;
}
// match: 0x00F68470
void Asura_FSFX_System::EnumerateRenderedTemplates(void (__cdecl *pCB)(void *, unsigned int, float, const Asura_FSFX_Template *), void *pContext, unsigned int uFilter)
{
    for (HandlerIterator xIterator(s_xHandlerContainer); !xIterator.Done(); xIterator.Next())
    {
        Asura_FSFX_Handler **ppxHandler = xIterator.GetCurrent();
        Asura_FSFX_Handler *pxHandler = (ppxHandler == NULL) ? NULL : *ppxHandler;
        if (pxHandler != NULL)
        {
            pxHandler->EnumerateRenderedTemplates(pCB, pContext, uFilter);
        }
    }
}



// match: 0x00F68580
void Asura_FSFX_System::RemoveHandler(Asura_FSFX_Handler *const pxHandler)
{
    HandlerContainerElement *pxFound = s_xHandlerContainer.Find(pxHandler);
    if (pxFound == NULL)
    {

        ASURA_ASSERT(false, "Cant find FSFX handler to remove");
        return;
    }
    delete pxFound->Data();
    s_xHandlerContainer.Remove(pxFound);
}










// match: 0x00F68780
void Asura_FSFX_System::SetValueInDefaultHandler(const unsigned int uTemplateHash, const float fValue, const float fTime)
{
    ASURA_ASSERT(s_pxDefaultHandler, "");
    if (s_pxDefaultHandler != NULL)
    {
        s_pxDefaultHandler->SetValue(uTemplateHash, fValue, fTime);
    }
}









// match: 0x00F68850
float Asura_FSFX_System::GetFirstValueFromAllHandlers(const unsigned int uTemplateHash)
{
    for (HandlerIterator xIterator(s_xHandlerContainer); !xIterator.Done(); xIterator.Next())
    {
        Asura_FSFX_Handler **ppxHandler = xIterator.GetCurrent();
        Asura_FSFX_Handler *pxHandler = (ppxHandler == NULL) ? NULL : *ppxHandler;
        if (pxHandler != NULL)
        {
            float fReturnValue;
            bool bSuccess = pxHandler->GetValue(uTemplateHash, fReturnValue);
            if (bSuccess)
            {
                return fReturnValue;
            }
        }
    }
    return 0.0f;
}











// match: 0x00F68990
void Asura_FSFX_System::Update()
{
    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX())
    {
        Asura_CPUProfile_Renderer::SetName(4, "SpecialFX - FSFX Update");
        Asura_CPUProfile_Renderer::StartProfile(4);
    }
    for (HandlerIterator xIterator(s_xHandlerContainer); !xIterator.Done(); xIterator.Next())
    {
        Asura_FSFX_Handler **ppxHandler = xIterator.GetCurrent();
        Asura_FSFX_Handler *pxHandler = (ppxHandler == NULL) ? NULL : *ppxHandler;
        if (pxHandler != NULL)
        {
            pxHandler->Update();
        }
    }
    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX())
    {
        Asura_CPUProfile_Renderer::StopProfile(4);
    }
}





// match: 0x00F68AE0
void Asura_FSFX_System::Render()
{
    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX())
    {
        Asura_CPUProfile_Renderer::SetName(5, "SpecialFX - FSFX Render");
        Asura_CPUProfile_Renderer::StartProfile(5);
    }
    Platform_BeginRender();
    m_fX = 0.0f;
    m_fY = 0.0f;
    m_fWidth = 1.0f;
    m_fHeight = 1.0f;
    {
        for (HandlerIterator xIterator(s_xHandlerContainer); !xIterator.Done(); xIterator.Next())
        {
            Asura_FSFX_Handler **ppxHandler = xIterator.GetCurrent();
            Asura_FSFX_Handler *pxHandler = (ppxHandler == NULL) ? NULL : *ppxHandler;
            if (pxHandler != NULL)
            {
                pxHandler->Render();
                if (m_bPrintRenderedFSFX)
                {
                    pxHandler->PrintDebugInfo();
                }
            }
        }
    }
    SetViewport(0.0f, 0.0f, 1.0f, 1.0f);
    Platform_EndRender();

    if (Asura_CPUProfile_Renderer::IsDetailedSpecialFX())
    {
        Asura_CPUProfile_Renderer::StopProfile(5);
    }
}















// match: 0x00F68CD0
bool Asura_FSFX_System::AddTemplate(Asura_FSFX_Template *const pxTemplate)
{
    if (pxTemplate == NULL)
    {
        ASURA_ASSERT(false, "No template specified when adding to FSFX system.");
        return false;
    }
    else
    {
        const unsigned int uTemplateHash = pxTemplate->GetNameHash();
        Asura_FSFX_Template *pxExistingTemplate = s_xTemplateContainer.GetResource(uTemplateHash);
        if (pxExistingTemplate != NULL)
        {
            delete pxTemplate;
            return s_xTemplateContainer.AddResource(uTemplateHash, *pxExistingTemplate, false);
        }
        else
        {
            return s_xTemplateContainer.AddResource(uTemplateHash, *pxTemplate, true);
        }
    }
}






















































































// match: 0x00F68E40
const Asura_FSFX_Template *Asura_FSFX_System::FindTemplate(const unsigned int uTemplateHash)
{
    const Asura_FSFX_Template *pxTemplate = s_xTemplateContainer.GetResource(uTemplateHash);
    return pxTemplate;
}
