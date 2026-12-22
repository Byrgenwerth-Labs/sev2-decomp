#include "GUIMenu/Asura_GUIMenu_Widget_ListBox.h"
#include "GUIMenu/Asura_GUIMenu_Element_Animation.h"
#include "GUIMenu/Asura_GUIMenu_Element_Image.h"
#include "GUIMenu/Asura_GUIMenu_Element_Path.h"
#include "GUIMenu/Asura_GUIMenu_Element_Text.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_GUIMenu_Message.h"
#include "GUIMenu/Asura_Profiling_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Time_System.h"
#include "Interface/Asura_Cursor.h"
#include "Rendering/Asura_Render.h"

// data: 0x01A2EB40
static Asura_GUIMenu_Root::ConvertOldStyleFlagsMappings g_axConvertListboxStyleFlags[8] = {
    { Asura_GUIMenu_Widget_ListBox::ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_WIDTH_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_WIDTH },
    { Asura_GUIMenu_Widget_ListBox::ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_HEIGHT_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_HEIGHT },
    { Asura_GUIMenu_Widget_ListBox::ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_MAX_ALLOWED_ENTRIES_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_MAX_ALLOWED_ENTRIES },
    { Asura_GUIMenu_Widget_ListBox::ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_MAX_DISPLAY_ENTRIES_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_MAX_DISPLAY_ENTRIES },
    { Asura_GUIMenu_Widget_ListBox::ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_CONTROL_REPEAT_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_CONTROL_REPEAT },
    { Asura_GUIMenu_Widget_ListBox::ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_FLASH_DETAILS_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_FLASH_DETAILS },
    { Asura_GUIMenu_Widget_ListBox::ASURA_GUIMENU_WIDGET_LISTBOX_LOCAL_FLAG_OFFSET_VECTOR_DEP, Asura_GUIMenu_Root::ASURA_GUIMENU_WIDGET_LISTBOX_STYLE_FLAG_OFFSET_VECTOR },
    { 0, Asura_GUIMenu_Root::ASURA_GUIMENU_STYLE_MAX_FLAGS }
};

// data: 0x01A2EB80
float dbg_fDragMomentum = 1.0f;
// data: 0x01A2EB84
float dbg_fDragFriction = 20.0f;
// data: 0x01A2EB88
float dbg_fMaxDragVelocity = 30.0f;

// data: 0x01A2EB8C
bool Asura_GUIMenu_Widget_ListBox::s_bShouldUpdate = true;
// data: 0x01BACF18
unsigned int Asura_GUIMenu_Widget_ListBox::s_uEntryTemplateCallbackResult = 0;
// data: 0x01BACF08
Asura_GUIMenu_Widget_ListBoxEntry *Asura_GUIMenu_Widget_ListBoxEntry::s_pxPopulationEntry = NULL;
// data: 0x01BACF0C
const Asura_GUIMenu_Widget_ListBoxEntry *Asura_GUIMenu_Widget_ListBoxEntry::s_pxPopulationTemplate = NULL;
// data: 0x01BACF10
unsigned int Asura_GUIMenu_Widget_ListBoxEntry::s_uPopulationItem = 0;
// data: 0x01BACF14
bool Asura_GUIMenu_Widget_ListBoxEntry::s_bVisibileFromCallback = false;














































class Asura_GUIMenu_ListBox_PopulationFuncParser
{
public:

    // match: 0x00FD10E0
    Asura_GUIMenu_ListBox_PopulationFuncParser(const wchar_t *pwszString)
        : m_pwszParseString(pwszString) { }
    // match: 0x00FD1130
    ~Asura_GUIMenu_ListBox_PopulationFuncParser()
    {
        ASURA_ASSERT(!m_pwszParseString[0], "Not all data has been parsed!");
    }
    // match: 0x00FD11D0
    bool GetValue(unsigned int *puOutput)
    {
        if (!m_pwszParseString || !m_pwszParseString[0]) return false;
        // RULE-EXCEPTION: R4, the callee is Asura_StringUtil::GetIntValue(const wchar_t *, int *, bool)
        if (Asura_StringUtil::GetIntValue(m_pwszParseString, reinterpret_cast<int *>(puOutput)))
        {
            SkipToken();
            return true;
        }
        else
        {
            ASURA_ASSERT(false, "Parse error!");
            return false;
        }
    }

    bool GetValue(int *);

    bool GetValue(float *);




























    // match: 0x00FD12D0
    void SkipToken()
    {
        // skip the current token
        while (*m_pwszParseString && *m_pwszParseString != L' ')
        {
            ++m_pwszParseString;
        }

        // skip the whitespace after it
        while (*m_pwszParseString && *m_pwszParseString == L' ')
        {
            ++m_pwszParseString;
        }
    }

protected:
    const wchar_t *m_pwszParseString;
};




// match: 0x00FCFFE0
Asura_GUIMenu_Widget_ListBoxEntry::Asura_GUIMenu_Widget_ListBoxEntry() : m_pxParentListBox(NULL), m_xDisplayAreaInPixels(0.0f, 0.0f, 0.0f, 0.0f)
{
    m_usType = ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY;
}
// match: 0x00FD0110
Asura_GUIMenu_Widget_ListBoxEntry::~Asura_GUIMenu_Widget_ListBoxEntry()
{
}
// match: 0x00FD0170
bool Asura_GUIMenu_Widget_ListBoxEntry::IsEntryTemplate() const
{
    if (m_pxParentListBox)
    {
        for (unsigned int uTemplate = 0; uTemplate < m_pxParentListBox->GetNumEntryTemplates(); ++uTemplate)
        {
            if (m_pxParentListBox->GetEntryTemplate(uTemplate) == this)
            {
                return true;
            }
        }
    }
    return false;
}
// match: 0x00FD02E0
bool Asura_GUIMenu_Widget_ListBoxEntry::IsDefaultEntryTemplate() const
{
    return m_pxParentListBox && m_pxParentListBox->GetDefaultEntryTemplate() == this;
}
// match: 0x00FD0370
Asura_GUIMenu_Element_Base *Asura_GUIMenu_Widget_ListBoxEntry::GetElementToPopulate(Asura_GUIMenu_Element_Base *pxTemplateElement)
{
    // get the current element
    Asura_GUIMenu_Element_Base *pxCurrentElement = static_cast<Asura_GUIMenu_Element_Base *>(GetContainerItem(s_uPopulationItem));
    if (!pxCurrentElement || pxCurrentElement->GetType() != pxTemplateElement->GetType())
    {
        // remove the wrong type
        if (pxCurrentElement)
        {
            RemoveFromThisContainer(pxCurrentElement);
            delete pxCurrentElement;
        }

        // create a new element
        Asura_Bounding_Rectangle xDummy;
        xDummy.MinX = 0.0f;
        xDummy.MaxX = 0.0f;
        xDummy.MinY = 0.0f;
        xDummy.MaxY = 0.0f;

        pxCurrentElement = static_cast<Asura_GUIMenu_Element_Base *>(Asura_GUIMenu_System::Create(pxTemplateElement->GetType(), xDummy, true));


        pxCurrentElement->Copy(pxTemplateElement);


        if (!AddToThisContainer(pxCurrentElement))
        {
            ASURA_ASSERT(false, "Failed to add new element to entry!");
        }
    }

    return pxCurrentElement;
}
// match: 0x00FD05E0
bool Asura_GUIMenu_Widget_ListBoxEntry::IsDifferent(const wchar_t *pwszTextString) const
{
    bool bIsDifferent = false;

    Asura_GUIMenu_Root *pxCurrentElement = GetContainerItem(s_uPopulationItem);

    if (pxCurrentElement && pxCurrentElement->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_TEXT)
    {

        Asura_GUIMenu_Element_Text *pxTextElement = static_cast<Asura_GUIMenu_Element_Text *>(pxCurrentElement);


        if (pwszTextString && pxTextElement->GetText())
        {
            bIsDifferent |= wcscmp(pxTextElement->GetText(), pwszTextString) != 0;
        }
        else
        {

            bIsDifferent |= pwszTextString != pxTextElement->GetText();
        }

    }
    else
    {
        bIsDifferent = true;
    }

    return bIsDifferent;
}
// match: 0x00FD06F0
bool Asura_GUIMenu_Widget_ListBoxEntry::IsDifferent(const unsigned int uSkinID, const unsigned int uAnimID, const unsigned int uAnimFlags) const
{
    bool bIsDifferent = false;

    Asura_GUIMenu_Root *pxCurrentElement = GetContainerItem(s_uPopulationItem);

    if (pxCurrentElement && pxCurrentElement->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_ANIMATION)
    {

        Asura_GUIMenu_Element_Animation *pxAnimElement = static_cast<Asura_GUIMenu_Element_Animation *>(pxCurrentElement);

        bIsDifferent |= uSkinID != pxAnimElement->GetSkinID(0);
        bIsDifferent |= uAnimID != pxAnimElement->GetAnimID();
        bIsDifferent |= uAnimFlags != pxAnimElement->GetAnimFlags();
    }
    else
    {
        bIsDifferent = true;
    }

    return bIsDifferent;
}

// match: 0x00FD0870
bool Asura_GUIMenu_Widget_ListBoxEntry::IsDifferent(const Asura_GUIMenu_ImageDesc &xImageDesc) const
{
    bool bIsDifferent = false;

    Asura_GUIMenu_Root *pxCurrentElement = GetContainerItem(s_uPopulationItem);

    if (pxCurrentElement && pxCurrentElement->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE)
    {

        Asura_GUIMenu_Element_Image *pxImageElement = static_cast<Asura_GUIMenu_Element_Image *>(pxCurrentElement);

        bIsDifferent |= pxImageElement->GetTexture() != xImageDesc.GetTextureID();

        if (!bIsDifferent && xImageDesc.HasTextureCoords())
        {
            bIsDifferent |= pxImageElement->GetUV(0) != xImageDesc.GetTopLeftUV();
            bIsDifferent |= pxImageElement->GetUV(1) != xImageDesc.GetBottomRightUV();
        }

        if (!bIsDifferent && xImageDesc.HasRenderCoords())
        {
            Asura_Vector_2 xRenderPos;
            xRenderPos.x = xImageDesc.GetPosX();
            xRenderPos.y = xImageDesc.GetPosY();

            Asura_Bounding_Rectangle xBounds;
            xBounds.SetTopLeft(xRenderPos);
            xBounds.SetBottomRight(xRenderPos + xImageDesc.GetDims());

            bIsDifferent |= pxImageElement->GetUnscaledLocalBounds() != xBounds;
        }

        if (!bIsDifferent && xImageDesc.HasColour())
        {
            bIsDifferent |= pxImageElement->GetColour() != xImageDesc.GetColour();
        }
    }
    else
    {
        bIsDifferent = true;
    }

    return bIsDifferent;
}
// match: 0x00FD0D50
void Asura_GUIMenu_Widget_ListBoxEntry::AddTextElement(const wchar_t *pwszTextString)
{
    m_bDataChanged = IsDifferent(pwszTextString);

    if (HasDataChanged())
    {
        Asura_GUIMenu_Element_Text *pxTemplateElement = static_cast<Asura_GUIMenu_Element_Text *>(s_pxPopulationTemplate->GetContainerItem(s_uPopulationItem));
        if (pxTemplateElement)
        {
            Asura_GUIMenu_Element_Text *pxTextElement = static_cast<Asura_GUIMenu_Element_Text *>(GetElementToPopulate(pxTemplateElement));
            if (pxTextElement)
            {
                pxTextElement->SetText(pwszTextString);
            }
        }
    }
}
// match: 0x00FD0E50
void Asura_GUIMenu_Widget_ListBoxEntry::AddTextElementCallback(const wchar_t *wszPopulationData)
{
    ASURA_ASSERT((s_pxPopulationEntry != NULL), "Not currently populating a listbox.");
    if (s_pxPopulationEntry)
    {
        s_pxPopulationEntry->AddTextElement(wszPopulationData);
    }
}
// match: 0x00FD0F10
void Asura_GUIMenu_Widget_ListBoxEntry::AddAnimElement(const wchar_t *pwszAnimString)
{
    unsigned int uSkinID = 0;
    unsigned int uAnimID = 0;
    unsigned int uAnimFlags = 0;

    Asura_GUIMenu_ListBox_PopulationFuncParser xParser(pwszAnimString);

    xParser.GetValue(&uSkinID);
    xParser.GetValue(&uAnimID);
    xParser.GetValue(&uAnimFlags);

    m_bDataChanged = IsDifferent(uSkinID, uAnimID, uAnimFlags);

    if (HasDataChanged())
    {
        Asura_GUIMenu_Element_Animation *pxTemplateElement = static_cast<Asura_GUIMenu_Element_Animation *>(s_pxPopulationTemplate->GetContainerItem(s_uPopulationItem));
        if (pxTemplateElement)
        {
            Asura_GUIMenu_Element_Animation *pxAnimElement = static_cast<Asura_GUIMenu_Element_Animation *>(GetElementToPopulate(pxTemplateElement));
            if (pxAnimElement)
            {


                pxAnimElement->SetSkin(uSkinID, 0);
                pxAnimElement->SetAnim(uAnimID, uAnimFlags);
            }
        }
    }
}
// match: 0x00FD1370
void Asura_GUIMenu_Widget_ListBoxEntry::AddAnimElementCallback(const wchar_t *wszPopulationData)
{
    ASURA_ASSERT((s_pxPopulationEntry != NULL), "Not currently populating a listbox.");
    if (s_pxPopulationEntry)
    {
        s_pxPopulationEntry->AddAnimElement(wszPopulationData);
    }
}
// match: 0x00FD1430
void Asura_GUIMenu_Widget_ListBoxEntry::AddImageElement(const Asura_GUIMenu_ImageDesc &xImageDesc)
{
    m_bDataChanged = IsDifferent(xImageDesc);

    if (HasDataChanged())
    {
        Asura_GUIMenu_Element_Image *pxTemplateElement = static_cast<Asura_GUIMenu_Element_Image *>(s_pxPopulationTemplate->GetContainerItem(s_uPopulationItem));
        if (pxTemplateElement)
        {
            Asura_GUIMenu_Element_Image *pxImageElement = static_cast<Asura_GUIMenu_Element_Image *>(GetElementToPopulate(pxTemplateElement));
            if (pxImageElement)
            {
                int iTextureID = xImageDesc.GetTextureID();
                if (iTextureID != -2)
                {
                    pxImageElement->SetTexture(iTextureID);
                }

                if (xImageDesc.HasTextureCoords())
                {
                    pxImageElement->SetUV(0, xImageDesc.GetTopLeftUV());
                    pxImageElement->SetUV(1, xImageDesc.GetBottomRightUV());
                }

                if (xImageDesc.HasRenderCoords())
                {
                    Asura_Vector_2 xRenderPos;
                    xRenderPos.x = xImageDesc.GetPosX();
                    xRenderPos.y = xImageDesc.GetPosY();

                    Asura_Bounding_Rectangle xBounds;
                    xBounds.SetTopLeft(xRenderPos);
                    xBounds.SetBottomRight(xRenderPos + xImageDesc.GetDims());
                    pxImageElement->SetUnscaledLocalBounds(xBounds);
                }

                if (xImageDesc.HasColour())
                {
                    pxImageElement->SetColour(xImageDesc.GetColour());
                }
            }
        }
    }
}

// match: 0x00FD1670
void Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementOldCallback(const wchar_t *wszPopulationData)
{
    ASURA_ASSERT(false, "image element population function must be updated");
}
// match: 0x00FD1710
void Asura_GUIMenu_Widget_ListBoxEntry::AddImageElementCallback(const Asura_GUIMenu_ImageDesc &xImageDesc)
{
    ASURA_ASSERT((s_pxPopulationEntry != NULL), "Not currently populating a listbox.");
    if (s_pxPopulationEntry)
    {
        s_pxPopulationEntry->AddImageElement(xImageDesc);
    }
}
// match: 0x00FD17D0
bool Asura_GUIMenu_Widget_ListBoxEntry::ShouldUsePopulationFunction(const Asura_GUIMenu_ConsoleCmd *pxPopFunction) const
{
    if (!pxPopFunction) return false;
    if (!pxPopFunction->GetName().GetLength()) return false;




    return true;
}
// match: 0x00FD1850
bool Asura_GUIMenu_Widget_ListBoxEntry::ShouldUpdateDisplayArea() const
{
    bool bRtn = false;

    const unsigned int uMax = GetContainerCount();

    for (unsigned int u = 0; u < uMax && !bRtn; ++u)
    {
        Asura_GUIMenu_Root *pxRoot = GetContainerItem(u);

        if (pxRoot && pxRoot->ShouldUpdateDisplayArea())
        {
            bRtn = true;
        }
    }

    return bRtn;
}
// match: 0x00FD1920
const Asura_Bounding_Rectangle &Asura_GUIMenu_Widget_ListBoxEntry::CalculateDisplayArea()
{
    if (ShouldUpdateDisplayArea() && GetContainerCount())
    {

        m_xDisplayAreaInPixels.Reset();

        Asura_Bounding_Rectangle xChildDisplayArea(0.0f, 0.0f, 0.0f, 0.0f);

        const unsigned int uMax = GetContainerCount();

        for (unsigned int u = 0; u < uMax; ++u)
        {
            Asura_GUIMenu_Root *pxRoot = GetContainerItem(u);


            if (pxRoot && !pxRoot->IsExcludedFromDisplayArea() && !pxRoot->IsHiddenByConditionVar() && !pxRoot->IsRenderingDisabled())
            {
                xChildDisplayArea = pxRoot->CalculateDisplayArea();



                m_xDisplayAreaInPixels.Set(xChildDisplayArea.GetTopLeft());
                m_xDisplayAreaInPixels.Set(xChildDisplayArea.GetBottomRight());
            }

        }


        if (m_pxParentListBox)
        {
            m_xDisplayAreaInPixels.MinX -= m_pxParentListBox->GetEntryDisplayAreaPadding().x;
            m_xDisplayAreaInPixels.MinY -= m_pxParentListBox->GetEntryDisplayAreaPadding().y;

            m_xDisplayAreaInPixels.MaxX += m_pxParentListBox->GetEntryDisplayAreaPadding().x;
            m_xDisplayAreaInPixels.MaxY += m_pxParentListBox->GetEntryDisplayAreaPadding().y;
        }
    }

    return m_xDisplayAreaInPixels;
}


// match: 0x00FD1CD0
void Asura_GUIMenu_Widget_ListBoxEntry::VisibilityCallback(const wchar_t *wszOutput)
{
    if (wszOutput && wszOutput[0] == L'1')
    {
        s_bVisibileFromCallback = true;
    }
    else if (wszOutput && wszOutput[0] == L'0')
    {
        s_bVisibileFromCallback = false;
    }
    else
    {
        ASURA_ASSERT(0, "unhandled data from visibility command");
    }
}

// match: 0x00FD1DB0
// stop: byte-identical; relocation CRC differs on local static ucIgnore scope numbering in switch default assert (ours 58, target 59)
bool Asura_GUIMenu_Widget_ListBoxEntry::PopulateElements(unsigned int uEntry, const Asura_GUIMenu_Widget_ListBoxEntry &xTemplate) {
    char acBuffer[12];

    Asura_PrintfToBfr(acBuffer, "%u", 12, true, uEntry);

    s_pxPopulationEntry = this;
    s_pxPopulationTemplate = &xTemplate;

    bool bValidEntry = false;

    bool bSingleItemListBox = m_pxParentListBox && m_pxParentListBox->IsSingleItemListBox();

    const unsigned int uNumItems = xTemplate.GetContainerCount();
    for (s_uPopulationItem = 0; s_uPopulationItem < uNumItems; ++s_uPopulationItem)
    {
        Asura_GUIMenu_Root *pxTemplateItem = xTemplate.GetContainerItem(s_uPopulationItem);
        Asura_GUIMenu_ConsoleCmd *pxPopFunction = xTemplate.GetPopulationFunctionForItem(pxTemplateItem->GetID());
        Asura_GUIMenu_ConsoleCmd *pxVisFunction = xTemplate.GetVisibilityFunctionForItem(pxTemplateItem->GetID());

        bool bVisible = true;
        if (ShouldUsePopulationFunction(pxVisFunction))
        {
            s_bVisibileFromCallback = false;
            bValidEntry |= pxVisFunction->Execute(acBuffer, VisibilityCallback);
            if (!s_bVisibileFromCallback)
            {
                bVisible = false;
            }
        }

















        if (pxTemplateItem)
        {
            Asura_GUIMenu_Element_Base *pxElement = GetElementToPopulate(static_cast<Asura_GUIMenu_Element_Base *>(pxTemplateItem));
            if (pxElement)
            {


                if (!bSingleItemListBox)
                {
                    pxElement->UpdateHiddenByConditionVar(false);


                    bool bFlagAsVisible = bVisible & !pxElement->IsHiddenByConditionVar();
                    pxElement->SetRenderingDisabledFlag(!bFlagAsVisible, false);
                }
            }
        }
        switch (pxTemplateItem->GetType())
        {
            case ASURA_GUIMENU_TYPEID_ELEMENT_TEXT:
            {
                Asura_GUIMenu_Element_Text *pxTextTemplateItem = static_cast<Asura_GUIMenu_Element_Text *>(pxTemplateItem);

                if (ShouldUsePopulationFunction(pxPopFunction))
                {






























                    bValidEntry |= pxPopFunction->Execute(acBuffer, AddTextElementCallback);


                    if (!bValidEntry && pxTextTemplateItem->GetTextID())
                    {
                        const wchar_t *wszString = pxTextTemplateItem->GetTextUsingTextID();
                        if (wszString)
                        {
                            AddTextElementCallback(wszString);
                            bValidEntry = true;
                        }
                    }
                }

                else
                {

                    Asura_GUIMenu_Element_Text *pxTextTemplate = static_cast<Asura_GUIMenu_Element_Text *>(pxTemplateItem);
                    if (pxTextTemplate->GetText())
                    {
                        AddTextElement(pxTextTemplate->GetText());
                    }
                    else
                    {
                        AddTextElement(pxTextTemplate->GetTextUsingTextID());
                    }
                }

                if (m_pxParentListBox && m_pxParentListBox->GetTextEffectsOnFirstEntryOnly())
                {
                    Asura_GUIMenu_Element_Text *pxTextElement = static_cast<Asura_GUIMenu_Element_Text *>(GetElementToPopulate(static_cast<Asura_GUIMenu_Element_Base *>(pxTemplateItem)));
                    if (pxTextElement)
                    {
                        pxTextElement->SetEnableSpecialEffects(uEntry == 0);
                    }
                }
            }
            break;

            case ASURA_GUIMENU_TYPEID_ELEMENT_ANIMATION:
            {

                if (ShouldUsePopulationFunction(pxPopFunction))
                {

                    bValidEntry |= pxPopFunction->Execute(acBuffer, AddAnimElementCallback);
                }
                else
                {

                    Asura_GUIMenu_Element_Animation *pxAnimTemplate = static_cast<Asura_GUIMenu_Element_Animation *>(pxTemplateItem);
                    wchar_t wszTemp[64];

                    Asura_PrintfToBfr(wszTemp, L"%d %d %d", 64, true, pxAnimTemplate->GetSkinID(0), pxAnimTemplate->GetAnimID(), pxAnimTemplate->GetAnimFlags());

                    AddAnimElement(wszTemp);
                }
            }
            break;

            case ASURA_GUIMENU_TYPEID_ELEMENT_IMAGE:
            {

                if (ShouldUsePopulationFunction(pxPopFunction))
                {

                    bValidEntry |= pxPopFunction->Execute(acBuffer, AddImageElementOldCallback);
                }
                else
                {

                    Asura_GUIMenu_Element_Image *pxImageTemplate = static_cast<Asura_GUIMenu_Element_Image *>(pxTemplateItem);




                    Asura_GUIMenu_ImageDesc xImageDesc(pxImageTemplate->GetTexture(), pxImageTemplate->GetUV(0).u, pxImageTemplate->GetUV(0).v, pxImageTemplate->GetUV(1).u, pxImageTemplate->GetUV(1).v);

                    AddImageElement(xImageDesc);
                }
            }
            break;

            default:
            {




                ASURA_ASSERTF(false, "Unhandled element type in listbox '%s' entry template. Type '%d' is not yet handled.", m_pxParentListBox->GetNameAsChar(), pxTemplateItem->GetType());
            }
        }










    }

    if (bSingleItemListBox == true)
    {


        bool bContinueRendering = false;

        for (s_uPopulationItem = 0; s_uPopulationItem < uNumItems; ++s_uPopulationItem)
        {
            Asura_GUIMenu_Root *pxTemplateItem = xTemplate.GetContainerItem(s_uPopulationItem);

            if (pxTemplateItem)
            {
                Asura_GUIMenu_Element_Base *pxElement = GetElementToPopulate(static_cast<Asura_GUIMenu_Element_Base *>(pxTemplateItem));
                if (pxElement)
                {
                    pxElement->SetRenderingDisabledFlag(!bValidEntry, false);




                    if (!bValidEntry)
                    {
                        if (!pxElement->IsRenderingDisabled())
                        {



                            Asura_GUIMenu_Debug_Event_Log::RecordEvent(0xFFFFFFFF, "Populate: Force display during hide animation: (%s) (%f)", pxElement->GetNameAsChar(), pxElement->GetHideTimer());

                            bContinueRendering = true;
                        }
                    }
                }
            }
        }

        if (!bValidEntry && bContinueRendering == true)
        {
            bValidEntry = true;
        }
    }

    s_pxPopulationEntry = NULL;
    s_pxPopulationTemplate = NULL;
    s_uPopulationItem = 0;

    return bValidEntry;



}
// match: 0x00FD27A0
bool Asura_GUIMenu_Widget_ListBoxEntry::AddToThisContainer(Asura_GUIMenu_Root *pxObject)
{
    if (!PARENT::AddToThisContainer(pxObject))
    {
        return false;
    }




    if (IsEntryTemplate())
    {
        pxObject->GenerateHashID();
        m_pxParentListBox->AddPopulationFunction(pxObject->GetID());
        m_pxParentListBox->AddVisibilityFunction(pxObject->GetID());
    }
    else
    {


        pxObject->ProcessTriggerEvent(Asura_GUIMenu_Trigger::ON_MENU_PAGE_INIT, true);
    }

    return true;
}

// match: 0x00FD2890
bool Asura_GUIMenu_Widget_ListBoxEntry::RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject)
{
    if (!PARENT::RemoveFromThisContainer(pxObject))
    {
        return false;
    }


    if (IsEntryTemplate())
    {

        m_pxParentListBox->RemovePopulationFunction(pxObject->GetID());
        m_pxParentListBox->RemoveVisibilityFunction(pxObject->GetID());
    }
    return true;
}
// match: 0x00FD2950
void Asura_GUIMenu_Widget_ListBoxEntry::ChildIDChanged(unsigned int uOldID, unsigned int uNewID)
{
    PARENT::ChildIDChanged(uOldID, uNewID);

    if (IsEntryTemplate())
    {

        m_pxParentListBox->RemapPopulationFunction(uOldID, uNewID);
        m_pxParentListBox->RemapVisibilityFunction(uOldID, uNewID);
    }
}


// match: 0x00FD2A00
Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Widget_ListBoxEntry::GetPopulationFunctionForItem(unsigned int uItem) const
{
    ASURA_ASSERT(IsEntryTemplate(), "Not an entry template: Shouldn't be calling this function!");
    if (!m_pxParentListBox)
    {
        return NULL;
    }

    return m_pxParentListBox->GetPopulationFunctionForItem(uItem);
}
// match: 0x00FD2AE0
Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Widget_ListBoxEntry::GetVisibilityFunctionForItem(unsigned int uItem) const
{
    ASURA_ASSERT(IsEntryTemplate(), "Not an entry template: Shouldn't be calling this function!");
    if (!m_pxParentListBox)
    {
        return NULL;
    }

    return m_pxParentListBox->GetVisibilityFunctionForItem(uItem);
}
// match: 0x00FD2BC0
void Asura_GUIMenu_Widget_ListBoxEntry::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    PARENT::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFF);

    if (uChunkVersion < 1)
    {
        SetUnscaledLocalPos(Asura_Maths::ZeroVector2);
    }

    ReadAllChildObjects(xStream, this);


    if (uChunkVersion < 2)
    {
        for (unsigned int u = 0; u < GetContainerCount(); ++u)
        {
            Asura_GUIMenu_Root *pxRootItem = GetContainerItem(u);
            if (pxRootItem)
            {
                if (pxRootItem->GetType() >= ASURA_GUIMENU_TYPEID_ELEMENT_BEGIN && pxRootItem->GetType() <= ASURA_GUIMENU_TYPEID_ELEMENT_END)
                {
                    Asura_GUIMenu_Element_Base *pxBaseItem = static_cast<Asura_GUIMenu_Element_Base *>(pxRootItem);
                    pxBaseItem->SetClipToParentFlag(true);
                }
            }
        }
    }



    if (!GetParentObject())
    {
        SetParentObject(m_pxParentListBox);
    }
}

































// match: 0x00FD2D50
Asura_GUIMenu_Root *Asura_GUIMenu_Widget_ListBoxEntry::GetParentObjectForIDGeneration() const
{
    return m_pxParentListBox;
}
// match: 0x00FD2D90
void Asura_GUIMenu_Widget_ListBoxEntry::SetParentListBox(Asura_GUIMenu_Widget_ListBox *pxParent) {
    m_pxParentListBox = pxParent;
    SetParentObject(pxParent);
}

// match: 0x00FD2E00
bool Asura_GUIMenu_Widget_ListBoxEntry::GetCropRectForChildren(Asura_Bounding_Rectangle &xBounds) const {
    if (GetParentObject())
    {
        return GetParentObject()->GetCropRectForChildren(xBounds);
    }

    return false;
}


// match: 0x00FD2EA0
Asura_GUIMenu_Widget_ListBox::Asura_GUIMenu_Widget_ListBox()
    : m_fElapsedTime(0.0f),
      m_uButtonRepeatPhase(0),
      m_fCurrentRepeatDelay(0.0f),
      m_fInitialRepeatDelay(0.5f),
      m_fSecondaryRepeatDelay(0.2f),
      m_pxEntries(NULL),
      m_uEntryCount(0),
      m_pxDecImage(NULL),
      m_pxIncImage(NULL),
      m_pxScrollBar(NULL),
      m_bDragging(false),
      m_xFlashColour(1.0f, 1.0f, 1.0f, 1.0f),
      m_fDecFlashTimerCountdown(0.0f),
      m_fIncFlashTimerCountdown(0.0f),
      m_fFlashTimerStartVal(0.1f),
      m_uSelectedIndex(0),
      m_fDisplayListOffset(0.0f),
      m_fPreDragDisplayOffset(0.0f),
      m_fPostDragVelocity(0.0f),
      m_fDisplayTargetOffset(0.0f),
      m_fDisplayScrollOffset(0.0f),
      m_fMoveDir(0.0f),
      m_uMaxAllowedEntries(1),
      m_fEntryOffset(0.0f),
      m_fBoxSizeAgainstOffset(0.0f),
      m_fListEntrySpacing(0.0f),
      m_bDirtyRect(false),
      m_uListBoxFlags(0),
      m_xDisplayAreaInPixels(0.0f, 0.0f, 0.0f, 0.0f),
      m_xEntryDisplayAreaPaddingPixels(0.0f, 0.0f),
      m_xListDisplayAreaPaddingPixels(0.0f, 0.0f),
      m_xOffsetVector(0.0f, 1.0f),
      m_bTextEffectsOnFirstEntryOnly(false),
      m_bUpdatedAtLeastOnce(false),
      m_bHasDragged(false),
      m_pfnEntryEnabledCallback(NULL)
{
    m_usType = ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX;

    m_fDragDelta = 0.0f;
    m_bDropDown = false;
    m_bUpdateConsoleVar = true;

    m_bUpdateEveryFrame = false;






    m_xEntryTemplates.Reserve(1);
    m_xEntryTemplates.PushBack(new Asura_GUIMenu_Widget_ListBoxEntry);
    m_xEntryTemplates[0]->SetParentListBox(this);


}

// match: 0x00FD34A0
Asura_GUIMenu_Widget_ListBox::~Asura_GUIMenu_Widget_ListBox()
{
    DeallocateEntryTemplates();
    DeallocateEntryList();


}


// match: 0x00FD35D0
void Asura_GUIMenu_Widget_ListBox::Render(unsigned int uState)
{
    if (IsRenderingDisabled()) return;



    unsigned int uDecColBackup = 0xFFFFFFFF;
    unsigned int uIncColBackup = 0xFFFFFFFF;

    if (m_pxDecImage)
    {
        uDecColBackup = m_pxDecImage->GetColour().ToUIntRGBA(false);

        if (m_pxDecImage->GetModifierCount())
        {
            if (m_fDecFlashTimerCountdown > 0.0f)
            {
                m_pxDecImage->SetStateOverride(m_pxDecImage->GetStateOverride() | 4);
            }
            else
            {
                m_pxDecImage->SetStateOverride(m_pxDecImage->GetStateOverride() & ~4);
            }
        }
        else
        {
            if (m_fDecFlashTimerCountdown > 0.0f)
            {
                Asura_RGBA xColour = GetFlashColour();
                m_pxDecImage->SetColour(&xColour);
            }
        }
    }

    if (m_pxIncImage)
    {
        uIncColBackup = m_pxIncImage->GetColour().ToUIntRGBA(false);

        if (m_pxIncImage->GetModifierCount())
        {
            if (m_fIncFlashTimerCountdown > 0.0f)
            {
                m_pxIncImage->SetStateOverride(m_pxIncImage->GetStateOverride() | 4);
            }
            else
            {
                m_pxIncImage->SetStateOverride(m_pxIncImage->GetStateOverride() & ~4);
            }
        }
        else
        {
            if (m_fIncFlashTimerCountdown > 0.0f)
            {
                Asura_RGBA xColour = GetFlashColour();
                m_pxIncImage->SetColour(&xColour);
            }
        }
    }

    if (m_pxScrollBar)
    {
        m_pxScrollBar->SetStateOverride(m_pxScrollBar->GetStateOverride() & ~1);

        if (m_bDragging)
        {
            m_pxScrollBar->SetStateOverride(m_pxScrollBar->GetStateOverride() | 4);
        }
        else
        {
            m_pxScrollBar->SetStateOverride(m_pxScrollBar->GetStateOverride() & ~4);
        }
    }


    PARENT::Render(uState);

    if (m_pxDecImage)
    {
        m_pxDecImage->SetColour(uDecColBackup);
    }
    if (m_pxIncImage)
    {
        m_pxIncImage->SetColour(uIncColBackup);
    }


    for (unsigned int u = 0; u < m_uEntryCount; ++u)
    {
        const Asura_Bounding_Rectangle &xBounds = m_pxEntries[u].GetUnscaledLocalBounds();


        const float fStartPos = (m_xOffsetVector.x > m_xOffsetVector.y) ? xBounds.MinX : xBounds.MinY;
        const float fEndPos = (m_xOffsetVector.x > m_xOffsetVector.y) ? xBounds.MaxX : xBounds.MaxY;
        const float fMaxPos = (m_xOffsetVector.x > m_xOffsetVector.y) ? GetUnscaledLocalBounds().GetWidth() : GetUnscaledLocalBounds().GetHeight();


        if (fEndPos > 0.0f && fMaxPos > fStartPos)
        {


            Asura_GUIMenu_Widget_State eWidgetState = (u == m_uSelectedIndex && GetCurrentState() == ASURA_GUIMENU_WIDGET_STATE_HILIGHTED) ? ASURA_GUIMENU_WIDGET_STATE_HILIGHTED : ASURA_GUIMENU_WIDGET_STATE_DEFAULT;

            if (!IsEntryEnabled(u) && u != m_uSelectedIndex)
            {
                eWidgetState = ASURA_GUIMENU_WIDGET_STATE_DISABLED;
            }
            m_pxEntries[u].SetCurrentState(eWidgetState);
            m_pxEntries[u].SetRenderingDisabledFlag(m_pxEntries[u].IsHiddenByConditionVar(), false);
        }
        else
        {
            m_pxEntries[u].SetRenderingDisabledFlag(true, false);
        }
    }
    for (unsigned int u = 0; u < m_uEntryCount; ++u)
    {
        if (IsSingleItemListBox() && m_uSelectedIndex != u)
        {
            continue;
        }
        m_pxEntries[u].Render(uState);
    }
}
// match: 0x00FD4250
float Asura_GUIMenu_Widget_ListBox::GetTriggerAnimationDuration(Asura_GUIMenu_Trigger::Event_Type eEventType) const
{
    float fLongestDuration = PARENT::GetTriggerAnimationDuration(eEventType);

    for (unsigned int u = 0; u < m_uEntryCount; ++u)
    {
        fLongestDuration = Asura_Maths::Max(fLongestDuration, m_pxEntries[u].GetTriggerAnimationDuration(eEventType));
    }

    return fLongestDuration;
}
// match: 0x00FD4390
void Asura_GUIMenu_Widget_ListBox::ShouldUpdateCallback(const wchar_t *wszOutput)
{
    if (wszOutput && wszOutput[0] == L'1')
    {
        s_bShouldUpdate = true;
    }
    else if (wszOutput && wszOutput[0] == L'0')
    {
        s_bShouldUpdate = false;
    }
    else
    {
        ASURA_ASSERT(0, "unhandled data from visibility command");
    }
}
// match: 0x00FD4470
void Asura_GUIMenu_Widget_ListBox::EntryTemplateCallback(const wchar_t *wszOutput)
{


    if (!wszOutput)
    {
        s_uEntryTemplateCallbackResult = 0;
        return;
    }

    if (!wszOutput[0])
    {
        s_uEntryTemplateCallbackResult = 0;
        return;
    }

    ASURA_ASSERT(wszOutput[1] == 0, "Expected single digit result from entry template callback");

    s_uEntryTemplateCallbackResult = wszOutput[0] - L'0';
}
// match: 0x00FD4560
float Asura_GUIMenu_Widget_ListBox::GetElementSize(unsigned int uElement) const
{
    const Asura_GUIMenu_Widget_ListBoxEntry *pxEntryTemplate = GetEntryTemplate(m_xEntryTemplateIndices[uElement]);
    if (pxEntryTemplate)
    {
        if (m_xOffsetVector.x > m_xOffsetVector.y)
        {
            return pxEntryTemplate->GetUnscaledLocalBounds().GetWidth();
        }
        else
        {
            return pxEntryTemplate->GetUnscaledLocalBounds().GetHeight();
        }
    }
    return 0.0f;
}
// match: 0x00FD4690
float Asura_GUIMenu_Widget_ListBox::CalculateElementOffset(unsigned int uElement) const
{
    float fOffset = 0.0f;



    for (unsigned int u = 0; u < uElement; ++u)
    {
        const Asura_GUIMenu_Widget_ListBoxEntry *pxEntryTemplate = GetEntryTemplateFromEntryIndex_Cached(u);
        if (pxEntryTemplate)
        {
            if (m_xOffsetVector.x > m_xOffsetVector.y)
            {
                fOffset += pxEntryTemplate->GetUnscaledLocalBounds().GetWidth();
            }
            else
            {
                fOffset += pxEntryTemplate->GetUnscaledLocalBounds().GetHeight();
            }
        }

        fOffset += m_fListEntrySpacing;
    }

    fOffset -= m_fDisplayScrollOffset;
    return fOffset;
}
// match: 0x00FD47B0
// stop: byte-identical; relocation CRC differs (match.exe finds no ucIgnore scope / RTC $LN numbering that fits)
void Asura_GUIMenu_Widget_ListBox::Update(float fElapsedTime) {


    m_fElapsedTime = fElapsedTime;


    PARENT::Update(fElapsedTime);


    if (IsHiddenByConditionVar())
    {
        return;
    }

    bool bReallocateEntries = false;

    if (!m_pxEntries)
    {
        bReallocateEntries = true;
    }
    else
    {

        for (unsigned int u = 0; u < m_uEntryCount; ++u)
        {
            if (GetEntryTemplateIndexFromEntryIndex(u) != m_xEntryTemplateIndices[u])
            {
                bReallocateEntries = true;
                break;
            }
        }
    }








    s_bShouldUpdate = true;

    if (!m_bUpdateEveryFrame)
    {
        s_bShouldUpdate = false;
    }

    if (bReallocateEntries)
    {
        AllocateEntryList(GetMaxAllowedEntries());
        s_bShouldUpdate = true;
    }

    if (IsParentPageTransitioningOut() == true)
    {
        return;
    }


    m_xAllowUpdateCommand.Execute(NULL, ShouldUpdateCallback);

    if (!m_bUpdatedAtLeastOnce)
    {
        m_bUpdatedAtLeastOnce = true;
        s_bShouldUpdate = true;
    }

    if (s_bShouldUpdate == true)
    {
        unsigned int uOldCount = m_uEntryCount;
        ClearAllEntries();

        m_bEntryDataChanged = false;

        for (unsigned int u = 0; u < m_uMaxAllowedEntries; ++u)
        {
            const Asura_GUIMenu_Widget_ListBoxEntry *pxEntry = GetEntryTemplateFromEntryIndex_Cached(u);
            ASURA_ASSERT(pxEntry, "Expected entry template");

            if (!m_pxEntries[u].PopulateElements(u, *pxEntry))
            {

                break;
            }


            m_bEntryDataChanged |= m_pxEntries[u].HasDataChanged();


            m_pxEntries[u].Update(fElapsedTime);
            m_uEntryCount++;
        }

        if (m_uEntryCount > 0 && m_uSelectedIndex >= m_uEntryCount)
        {
            m_uSelectedIndex = m_uEntryCount - 1;

            ValidateIndex(true);
            FocusOnSelected(false);
        }
        else if (!bReallocateEntries && uOldCount != m_uEntryCount)
        {
            FocusOnSelected(false);
        }
    }

    if (GetCurrentState() != ASURA_GUIMENU_WIDGET_STATE_DISABLED)
    {
        if (m_bCarousel)
        {


















            m_fDisplayListOffset = (float)(int)m_uSelectedIndex;
            m_fMoveDir = m_fDisplayListOffset - m_fDisplayTargetOffset;
            if (Asura_Maths::Abs(m_fMoveDir) < 1.0f)
            {
                m_fMoveDir = Asura_Maths::Sign(m_fMoveDir);
            }
        }
        if (!m_xProjectSpecificOffset.IsBlank())
        {
            float fProjectOffset = 0.0f;
            m_xProjectSpecificOffset.GetFloatValue(fProjectOffset);

            m_fDisplayListOffset = m_uSelectedIndex - fProjectOffset;
            m_fMoveDir = m_fDisplayListOffset - m_fDisplayTargetOffset;
            if (Asura_Maths::Abs(m_fMoveDir) < 1.0f)
            {
                m_fMoveDir = Asura_Maths::Sign(m_fMoveDir);
            }
        }
        if (m_fMoveDir != 0.0f)
        {
            m_bDirtyRect = true;
            m_fDisplayTargetOffset += 7.0f * fElapsedTime * m_fMoveDir;

            if (m_fMoveDir > 0.0f && m_fDisplayTargetOffset > m_fDisplayListOffset)
            {
                m_fDisplayTargetOffset = m_fDisplayListOffset;
                m_fMoveDir = 0.0f;
            }

            if (0.0f > m_fMoveDir && m_fDisplayListOffset > m_fDisplayTargetOffset)
            {
                m_fDisplayTargetOffset = m_fDisplayListOffset;
                m_fMoveDir = 0.0f;
            }
        }


        if (m_fPostDragVelocity != 0.0f)
        {
            const float fMax = Asura_Maths::Max(((m_xOffsetVector.x > m_xOffsetVector.y) ? GetUnscaledLocalBounds().GetWidth() : GetUnscaledLocalBounds().GetHeight()) - m_xUnscaledLocalBounds.GetHeight(), 0.0f);
            m_fDisplayScrollOffset -= m_fPostDragVelocity;
            m_fDisplayScrollOffset = Asura_Maths::ClampToRange(m_fDisplayScrollOffset, 0.0f, fMax);

            if (m_fPostDragVelocity > 0.0f)
            {
                m_fPostDragVelocity = Asura_Maths::Max(0.0f, m_fPostDragVelocity - dbg_fDragFriction * fElapsedTime);
            }
            else
            {
                m_fPostDragVelocity = Asura_Maths::Min(0.0f, m_fPostDragVelocity + dbg_fDragFriction * fElapsedTime);
            }
        }
    }


    if (m_uEntryCount == 1)
    {
        m_uSelectedIndex = Asura_Maths::ClampToRange<unsigned int>(Asura_Maths::FloatToInt_Near(m_fDisplayListOffset), 0, m_uMaxAllowedEntries - 1);
    }

    if (!m_xCurrentValueVar.IsBlank() && m_bUpdateConsoleVar == true)
    {
        m_xCurrentValueVar.SetIntValue(m_uSelectedIndex);
    }

    UpdateDisplayScrollOffset();

    UpdateIcons();
    UpdateFlashingElements();


    if (HasDataChanged())
    {
        UpdateEntryPositions();

        m_bDirtyRect = false;
    }
}
// match: 0x00FD5390
void Asura_GUIMenu_Widget_ListBox::UpdateDisplayScrollOffset()
{
    m_fDisplayScrollOffset = 0.0f;

    const float fOffset1 = CalculateElementOffset((unsigned int)Asura_Maths::Floor(m_fDisplayTargetOffset));
    const float fOffset2 = CalculateElementOffset((unsigned int)Asura_Maths::Ceil(m_fDisplayTargetOffset));

    float fFrac = m_fDisplayTargetOffset - Asura_Maths::Floor(m_fDisplayTargetOffset);

    m_fDisplayScrollOffset = Asura_Maths::Lerp(fOffset1, fOffset2, fFrac);

    if (m_bCarousel)
    {


        const float fSize1 = GetElementSize((unsigned int)Asura_Maths::Floor(m_fDisplayTargetOffset));
        const float fSize2 = GetElementSize((unsigned int)Asura_Maths::Ceil(m_fDisplayTargetOffset));

        const float fExtent = (m_xOffsetVector.x > m_xOffsetVector.y) ? GetUnscaledLocalBounds().GetWidth() : GetUnscaledLocalBounds().GetHeight();

        m_fDisplayScrollOffset -= fExtent * 0.5f;
        m_fDisplayScrollOffset += Asura_Maths::Lerp(fSize1, fSize2, fFrac) * 0.5f;
    }
}

// match: 0x00FD5930
const Asura_Bounding_Rectangle &Asura_GUIMenu_Widget_ListBox::CalculateDisplayArea()
{
    m_xDisplayAreaInPixels = PARENT::CalculateDisplayArea();


    if (m_uEntryCount)
    {
        m_xDisplayAreaInPixels.Reset();

        for (unsigned int u = 0; u < m_uEntryCount; ++u)
        {
            Asura_Bounding_Rectangle xEntryDisplayArea = m_pxEntries[u].GetScaledWorldBounds();

            m_xDisplayAreaInPixels.Set(xEntryDisplayArea.GetTopLeft());
            m_xDisplayAreaInPixels.Set(xEntryDisplayArea.GetBottomRight());
        }
    }


    m_xDisplayAreaInPixels.MinX -= GetListDisplayAreaPadding().x;
    m_xDisplayAreaInPixels.MinY -= GetListDisplayAreaPadding().y;

    m_xDisplayAreaInPixels.MaxX += GetListDisplayAreaPadding().x;
    m_xDisplayAreaInPixels.MaxY += GetListDisplayAreaPadding().y;

    return m_xDisplayAreaInPixels;
}
// match: 0x00FD5BF0
void Asura_GUIMenu_Widget_ListBox::Copy(const Asura_GUIMenu_Root *pxSource)
{
    PARENT::Copy(pxSource);

    const Asura_GUIMenu_Widget_ListBox *pxSourceListBox = static_cast<const Asura_GUIMenu_Widget_ListBox *>(pxSource);

    SetListEntrySpacing(pxSourceListBox->GetListEntrySpacing());
    SetMaxAllowedEntries(pxSourceListBox->GetMaxAllowedEntries());

    m_xCommandManager.Copy(&pxSourceListBox->m_xCommandManager);



    m_xOffsetVector = pxSourceListBox->m_xOffsetVector;
    SetListDisplayAreaPadding(pxSourceListBox->GetListDisplayAreaPadding());
    SetEntryDisplayAreaPadding(pxSourceListBox->GetEntryDisplayAreaPadding());

    SetFlashColour(pxSourceListBox->m_xFlashColour);
    SetFlashTime(pxSourceListBox->m_fFlashTimerStartVal);

    m_xInitValueVar.Copy(&pxSourceListBox->m_xInitValueVar);
    m_xCurrentValueVar.Copy(&pxSourceListBox->m_xCurrentValueVar);
    m_xProjectSpecificOffset.Copy(&pxSourceListBox->m_xProjectSpecificOffset);
    m_uListBoxFlags = pxSourceListBox->m_uListBoxFlags;
}



// match: 0x00FD5F90
void Asura_GUIMenu_Widget_ListBox::UpdateEntryPositions()
{
    for (unsigned int u = 0; u < m_uEntryCount; ++u)
    {
        const float fScroll = CalculateElementOffset(u);
        const Asura_GUIMenu_Widget_ListBoxEntry *pxEntryTemplate = GetEntryTemplateFromEntryIndex_Cached(u);

        m_pxEntries[u].SetUnscaledLocalPos(m_xOffsetVector * fScroll + pxEntryTemplate->GetUnscaledLocalPos());
    }

    SetScaledWorldBounds(GetScaledWorldBounds());
}
// match: 0x00FD60C0
void Asura_GUIMenu_Widget_ListBox::UpdateIcons()
{
    bool bDisableDisplayDec = false;
    bool bDisableDisplayInc = false;

    if (m_pxScrollBar)
    {
        float fMax = GetMaxListOffset();

        if (!m_bCarousel || !m_bLoopSelection)
        {
            if (m_uSelectedIndex == 0)
            {
                bDisableDisplayDec = true;
            }
            if (GetMaxAllowedEntries() && m_uSelectedIndex == GetMaxAllowedEntries() - 1)
            {
                bDisableDisplayInc = true;
            }
        }
        float fVal = 0.0f;
        if (m_bCarousel)
        {
            if (m_uEntryCount)
            {
                fVal = (float)m_uSelectedIndex / (float)(m_uEntryCount - 1);
            }
        }
        else
        {
            if (fMax > 0.0f)
            {
                fVal = m_fDisplayTargetOffset / fMax;
            }
        }

        m_pxScrollBar->SetCurrentPathValue(fVal);
    }
    else
    if (!m_bCarousel || !m_bLoopSelection)
    {
        if (m_uSelectedIndex == 0)
        {
            bDisableDisplayDec = true;
        }
        if (m_uSelectedIndex >= m_uMaxAllowedEntries - 1)
        {
            bDisableDisplayInc = true;
        }
    }
    if (m_fDecFlashTimerCountdown > 0.0f)
    {
        bDisableDisplayDec = false;
    }
    if (m_fIncFlashTimerCountdown > 0.0f)
    {
        bDisableDisplayInc = false;
    }

    if (m_pxDecImage)
    {
        if (m_pxDecImage->GetModifierCount())
        {
            if (bDisableDisplayDec)
            {
                m_pxDecImage->SetStateOverride(m_pxDecImage->GetStateOverride() | 1);
            }
            else
            {
                m_pxDecImage->SetStateOverride(m_pxDecImage->GetStateOverride() & ~1);
            }
        }
        else
        {
            m_pxDecImage->SetRenderingDisabledFlag(bDisableDisplayDec | m_pxDecImage->IsHiddenByConditionVar(), false);
        }
    }
    if (m_pxIncImage)
    {
        if (m_pxIncImage->GetModifierCount())
        {
            if (bDisableDisplayInc)
            {
                m_pxIncImage->SetStateOverride(m_pxIncImage->GetStateOverride() | 1);
            }
            else
            {
                m_pxIncImage->SetStateOverride(m_pxIncImage->GetStateOverride() & ~1);
            }
        }
        else
        {
            m_pxIncImage->SetRenderingDisabledFlag(bDisableDisplayInc | m_pxIncImage->IsHiddenByConditionVar(), false);
        }
    }
}
// match: 0x00FD6490
void Asura_GUIMenu_Widget_ListBox::UpdateFlashingElements()
{
    if (m_fDecFlashTimerCountdown > 0.0f)
    {
        m_fDecFlashTimerCountdown -= m_fElapsedTime;
    }

    if (m_fIncFlashTimerCountdown > 0.0f)
    {
        m_fIncFlashTimerCountdown -= m_fElapsedTime;
    }
}
// match: 0x00FD6550
void Asura_GUIMenu_Widget_ListBox::StartDecrementFlash()
{
    m_fDecFlashTimerCountdown = GetFlashTime();
}
// match: 0x00FD65F0
void Asura_GUIMenu_Widget_ListBox::StartIncrementFlash()
{
    m_fIncFlashTimerCountdown = GetFlashTime();
}
// match: 0x00FD6650
void Asura_GUIMenu_Widget_ListBox::SetName(const Asura_String &xName)
{
    PARENT::SetName(xName);

    Asura_String xTemplateName(xName);
    xTemplateName += "_DefaultEntry";

    Asura_GUIMenu_Widget_ListBoxEntry *pxEntry = GetDefaultEntryTemplate();
    ASURA_ASSERT(pxEntry, "Expected entry template");

    pxEntry->SetName(xTemplateName);
}


// match: 0x00FD67A0
void Asura_GUIMenu_Widget_ListBox::SetName(const char *szName)
{
    PARENT::SetName(szName);

    char szTemp[128];
    Asura_PrintfToBfr(szTemp, "%s_DefaultEntry", 128, true, szName);

    Asura_GUIMenu_Widget_ListBoxEntry *pxEntry = GetDefaultEntryTemplate();
    ASURA_ASSERT(pxEntry, "Expected entry template");

    pxEntry->SetName(szTemp);
}


// match: 0x00FD6910
bool Asura_GUIMenu_Widget_ListBox::HandleInputAutoRepeat(bool bHeldValue)
{
    bool bRetVal = bHeldValue;

    if (bHeldValue == true)
    {
        switch (m_uButtonRepeatPhase)
        {
            case 1:
                m_fCurrentRepeatDelay -= m_fElapsedTime;
                if (0.0f > m_fCurrentRepeatDelay)
                {
                    m_fCurrentRepeatDelay += m_fSecondaryRepeatDelay;
                    m_uButtonRepeatPhase++;
                }
                else
                {
                    bRetVal = false;
                }
                break;

            case 2:
                m_fCurrentRepeatDelay -= m_fElapsedTime;
                if (0.0f > m_fCurrentRepeatDelay)
                {
                    m_fCurrentRepeatDelay += m_fSecondaryRepeatDelay;
                }
                else
                {
                    bRetVal = false;
                }
                break;

            default:

                m_uButtonRepeatPhase++;
                m_fCurrentRepeatDelay = m_fInitialRepeatDelay;
        }

    }
    else
    {
        m_uButtonRepeatPhase = 0;
        m_fCurrentRepeatDelay = 0.0f;
    }

    return bRetVal;
}
// match: 0x00FD6B00
float Asura_GUIMenu_Widget_ListBox::GetMaxListOffset() const
{
    float fOffset = 0.0f;



    for (unsigned int u = 0; u < m_uEntryCount; ++u)
    {
        const Asura_GUIMenu_Widget_ListBoxEntry *pxEntryTemplate = GetEntryTemplateFromEntryIndex_Cached(u);
        if (pxEntryTemplate)
        {
            if (m_xOffsetVector.x > m_xOffsetVector.y)
            {
                fOffset += pxEntryTemplate->GetUnscaledLocalBounds().GetWidth();
            }
            else
            {
                fOffset += pxEntryTemplate->GetUnscaledLocalBounds().GetHeight();
            }
        }
        fOffset += m_fListEntrySpacing;
    }

    return fOffset;
}
// match: 0x00FD6C10
// stop: byte-identical; relocation CRC differs (match.exe finds no ucIgnore scope / RTC $LN numbering that fits)
unsigned int Asura_GUIMenu_Widget_ListBox::ProcessInputActivity(const Asura_GUIMenu_Input &xInput) {
    unsigned int uButtonsTrapped = 0;
    const unsigned int uButtonPresses = xInput.m_uButtonPresses;

    bool bDecPressed = false;
    bool bIncPressed = false;
    unsigned int uButtonsToTrap = 0;
    if (m_xOffsetVector.y > 0.7f)
    {

        bDecPressed = (uButtonPresses & 0x8000) || (uButtonPresses & 0x1);


        bIncPressed = (uButtonPresses & 0x10000) || (uButtonPresses & 0x2);


        uButtonsToTrap = uButtonPresses & 0x18003;
    }
    else if (-0.7f > m_xOffsetVector.y)
    {

        bDecPressed = (uButtonPresses & 0x10000) || (uButtonPresses & 0x2);

        bIncPressed = (uButtonPresses & 0x8000) || (uButtonPresses & 0x1);

        uButtonsToTrap = uButtonPresses & 0x18003;
    }
    else if (m_xOffsetVector.x > 0.7f)
    {

        bDecPressed = (uButtonPresses & 0x20000) || (uButtonPresses & 0x4);

        bIncPressed = (uButtonPresses & 0x40000) || (uButtonPresses & 0x8);

        uButtonsToTrap = uButtonPresses & 0x6000C;
    }
    else if (-0.7f > m_xOffsetVector.x)
    {

        bDecPressed = (uButtonPresses & 0x40000) || (uButtonPresses & 0x8);

        bIncPressed = (uButtonPresses & 0x20000) || (uButtonPresses & 0x4);

        uButtonsToTrap = uButtonPresses & 0x6000C;
    }
    else
    {
        ASURA_ASSERT(0, "listbox stuck - no valid direction");
    }

    bool bPressed = bDecPressed | bIncPressed;

    if (!HandleInputAutoRepeat(bPressed))
    {
        bDecPressed = false;
        bIncPressed = false;
        uButtonsTrapped |= uButtonsToTrap;
    }



    if (xInput.m_bUseCursor && (uButtonPresses & 0x40000000) && !(uButtonsTrapped & 0x40000000))
    {


        if (!Asura_Cursor::IsTouchScreen() && m_pxScrollBar && m_pxScrollBar->ContainsPos(xInput.m_xCursorPos))
        {
            m_fDragDelta = 0.0f;

            uButtonsTrapped |= 0x40000000;





            unsigned short usContainerPartsCount = m_pxScrollBar->GetContainerCount();

            for (unsigned int u = 0; u < usContainerPartsCount; ++u)
            {


                if (m_pxScrollBar->GetContainerItem(u) && m_pxScrollBar->GetContainerItem(u)->ContainsPos(xInput.m_xCursorPos))
                {

                    float fPosition = m_pxScrollBar->GetPathValueNearestPosition(xInput.m_xCursorPos, false);
                    m_fDragDelta = m_pxScrollBar->GetCurrentPathValue() - fPosition;
                }
            }

            m_bDragging = true;
        }

        if (m_pxDecImage && m_pxDecImage->ContainsPos(xInput.m_xCursorPos))
        {
            uButtonsTrapped |= 0x40000000;
            bDecPressed = true;
        }
        else if (m_pxIncImage && m_pxIncImage->ContainsPos(xInput.m_xCursorPos))
        {
            uButtonsTrapped |= 0x40000000;
            bIncPressed = true;
        }
        else
        {



            if (m_uMaxAllowedEntries == 1 && !m_xCommandManager.GetButtonSettingsCount())
            {
                uButtonsTrapped |= 0x40000000;
                bIncPressed = true;
            }
        }
    }


    if (xInput.m_bIsDragging && Asura_Cursor::IsTouchScreen() && !IsSingleItemListBox())
    {
        const Asura_GUIMenu_Widget_ListBoxEntry *pxEntry = GetDefaultEntryTemplate();
        float fSpeed = (m_xOffsetVector.x > m_xOffsetVector.y) ? pxEntry->GetUnscaledLocalBounds().GetWidth() : pxEntry->GetScaledWorldBounds().GetHeight();
        fSpeed += GetListEntrySpacing();


        m_fPostDragVelocity = 0.0f;
        if (!xInput.m_bWasDragging)
        {
            m_fPreDragDisplayOffset = m_fDisplayListOffset;
            m_bHasDragged = false;
        }
        const float fDrag = (m_xOffsetVector * xInput.GetDrag()) / fSpeed;
        if (Asura_Maths::Abs(fDrag) >= 1.0f)
        {
            m_bHasDragged = true;
        }



        float fMax = (m_xOffsetVector.x > m_xOffsetVector.y) ? GetUnscaledLocalBounds().GetWidth() / (pxEntry->GetUnscaledLocalBounds().GetWidth() + GetListEntrySpacing()) : GetUnscaledLocalBounds().GetHeight() / (pxEntry->GetUnscaledLocalBounds().GetHeight() + GetListEntrySpacing());

        fMax = Asura_Maths::Floor(fMax - 2.0f);
        fMax = m_uEntryCount - fMax;

        if (fMax > 0.0f)
        {
            m_fDisplayListOffset = m_fPreDragDisplayOffset - fDrag;
            m_fDisplayListOffset = Asura_Maths::ClampToRange(m_fDisplayListOffset, 0.0f, fMax);
            m_fMoveDir = m_fDisplayListOffset - m_fDisplayTargetOffset;
            m_fDisplayTargetOffset = m_fDisplayListOffset;
        }
    }







    else
    if (xInput.m_bWasDragging)
    {

        m_fPostDragVelocity = m_xOffsetVector * xInput.GetCursorVelocity() * dbg_fDragMomentum;
        m_fPostDragVelocity = Asura_Maths::ClampToRange(m_fPostDragVelocity, -dbg_fMaxDragVelocity, dbg_fMaxDragVelocity);
    }

    if (m_bDragging)
    {

        bool bMouseButtonDragging = (uButtonPresses & 0x40000000) || (uButtonPresses & 0x80000000);

        if (xInput.m_bUseCursor && bMouseButtonDragging == true && m_pxScrollBar)
        {
            float fPosition = m_pxScrollBar->GetPathValueNearestPosition(xInput.m_xCursorPos, false);

            fPosition += m_fDragDelta;

            fPosition = Asura_Maths::ClampToRange(fPosition, 0.0f, 1.0f);

            if (m_bCarousel)
            {
                if (m_uEntryCount)
                {
                    m_uSelectedIndex = Asura_Maths::ClampToRange<int>(Asura_Maths::FloatToInt_Near((m_uEntryCount - 1) * fPosition), 0, m_uEntryCount - 1);
                }
            }
            else
            {

                const Asura_GUIMenu_Widget_ListBoxEntry *pxEntry = GetDefaultEntryTemplate();

                float fMax = (m_xOffsetVector.x > m_xOffsetVector.y) ? GetUnscaledLocalBounds().GetWidth() / (pxEntry->GetUnscaledLocalBounds().GetWidth() + GetListEntrySpacing()) : GetUnscaledLocalBounds().GetHeight() / (pxEntry->GetUnscaledLocalBounds().GetHeight() + GetListEntrySpacing());

                fMax = Asura_Maths::Floor(fMax - 2.0f);

                if (m_uEntryCount < fMax)
                {
                    m_fDisplayListOffset = 0.0f;
                }
                else
                {
                    m_fDisplayListOffset = (m_uEntryCount - fMax) * fPosition;
                }

                if (!m_bAllowSubScroll)
                {
                    m_fDisplayListOffset = (float)Asura_Maths::FloatToInt_Near(m_fDisplayListOffset);
                }
                m_fMoveDir = m_fDisplayListOffset - m_fDisplayTargetOffset;
            }
        }
        else
        {
            m_bDragging = false;
        }
    }
    else
    {

        if (m_fMoveDir == 0.0f)
        {




            if (Asura_GUIMenu_System::IsActionRequested(Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_MOUSE_WHEEL_UP))
            {

                if (m_fDisplayListOffset > 0.0f)
                {
                    float fDelta = 1.0f;
                    if (m_bAllowSubScroll && m_fEntryOffset > m_fBoxSizeAgainstOffset)
                    {
                        fDelta = m_fBoxSizeAgainstOffset / m_fEntryOffset;
                    }
                    m_fDisplayListOffset = Asura_Maths::Max(m_fDisplayListOffset - fDelta, 0.0f);
                    m_fMoveDir = -1.0f;
                    StartDecrementFlash();
                }
            }
            else
            if (Asura_GUIMenu_System::IsActionRequested(Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_MOUSE_WHEEL_DOWN))
            {

                if (m_uEntryCount)
                {
                    const Asura_Bounding_Rectangle &xBounds = m_pxEntries[m_uEntryCount - 1].GetUnscaledLocalBounds();
                    const float fEndPos = (m_xOffsetVector.x > m_xOffsetVector.y) ? xBounds.MaxX : xBounds.MaxY;
                    const float fMaxPos = (m_xOffsetVector.x > m_xOffsetVector.y) ? GetUnscaledLocalBounds().GetWidth() : GetUnscaledLocalBounds().GetHeight();
                    if (fEndPos > fMaxPos)
                    {
                        float fDelta = 1.0f;
                        if (m_bAllowSubScroll && m_fEntryOffset > m_fBoxSizeAgainstOffset)
                        {
                            fDelta = m_fBoxSizeAgainstOffset / m_fEntryOffset;
                        }
                        m_fDisplayListOffset = Asura_Maths::Min(m_fDisplayListOffset + fDelta, (float)(m_uEntryCount - 1));
                        m_fMoveDir = 1.0f;
                        StartIncrementFlash();
                    }
                }
            }
        }
    }


    if (bDecPressed)
    {


        if (m_uMaxAllowedEntries == 1 && m_uEntryCount == 1 && !m_bLoopSelection && m_bAllowSubScroll)
        {
            StartDecrementFlash();
            if (m_fDisplayListOffset > 0.0f)
            {
                float fDelta = 1.0f;
                fDelta = -(GetMaxListOffset() / 20.0f);
                m_fDisplayListOffset = Asura_Maths::Max(m_fDisplayListOffset + fDelta, 0.0f);
                m_fMoveDir = fDelta;
            }
        } else
        if (m_uSelectedIndex > 0 || m_bLoopSelection)
        {
            StartDecrementFlash();
            if (m_uSelectedIndex == 0)
            {
                m_uSelectedIndex = m_uEntryCount - 1;
                m_fDisplayListOffset = (float)m_uSelectedIndex;
                m_fMoveDir = m_fDisplayListOffset - m_fDisplayTargetOffset;

                ValidateIndex(bDecPressed);

                if (IsSingleItemListBox())
                {

                    m_fDisplayTargetOffset = m_fDisplayListOffset;
                    m_fMoveDir = 0.0f;
                }
            }
            else
            {
                m_uSelectedIndex--;


                ValidateIndex(bDecPressed);


                if (!m_bCarousel && m_uSelectedIndex < (unsigned int)Asura_Maths::FloatToInt_Near(m_fDisplayListOffset))
                {
                    m_bDirtyRect = true;

                    m_fDisplayListOffset -= 1.0f;

                    m_fMoveDir = -1.0f;
                    if (0.0f > m_fDisplayListOffset)
                    {
                        m_fDisplayListOffset = 0.0f;
                        m_fMoveDir = 0.0f;
                    }
                    if (IsSingleItemListBox())
                    {

                        m_fDisplayTargetOffset = m_fDisplayListOffset;
                        m_fMoveDir = 0.0f;
                    }
                }
            }


            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_NAVIGATE);

            if (GetFlag(0x80) == true)
            {
                Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFF, GetID(), 1, ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX, m_uSelectedIndex);
            }
            uButtonsTrapped |= 0x8000;
        }
        else if (!GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_UP))
        {

            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_FAILURE);
            uButtonsTrapped |= uButtonsToTrap;
        }
    } else
    if (bIncPressed)
    {
        if ((m_uEntryCount > 0 && m_uSelectedIndex < m_uEntryCount - 1) || m_bLoopSelection || m_bAllowSubScroll)
        {
            StartIncrementFlash();



            if (m_uMaxAllowedEntries == 1 && m_uEntryCount == 1 && !m_bLoopSelection && m_bAllowSubScroll)
            {
                float fMax = GetMaxListOffset();
                if (fMax > m_fDisplayListOffset)
                {
                    float fDelta = 1.0f;
                    fDelta = fMax / 20.0f;
                    m_fDisplayListOffset = Asura_Maths::Min(m_fDisplayListOffset + fDelta, fMax);
                    m_fMoveDir = fDelta;
                }
            } else
            if (m_uSelectedIndex == m_uEntryCount - 1)
            {
                if (m_bLoopSelection)
                {
                    m_uSelectedIndex = 0;

                    m_fDisplayListOffset = 0.0f;
                    m_fMoveDir = m_fDisplayListOffset - m_fDisplayTargetOffset;

                    if (IsSingleItemListBox())
                    {

                        m_fDisplayTargetOffset = m_fDisplayListOffset;
                        m_fMoveDir = 0.0f;
                    }


                    ValidateIndex(bDecPressed);
                }
            }
            else
            {
                m_uSelectedIndex++;


                ValidateIndex(bDecPressed);

                if (!m_bCarousel)
                {
                    const Asura_Bounding_Rectangle &xBounds = m_pxEntries[m_uSelectedIndex].GetUnscaledLocalBounds();
                    const float fEndPos = (m_xOffsetVector.x > m_xOffsetVector.y) ? xBounds.MaxX : xBounds.MaxY;
                    const float fMaxPos = (m_xOffsetVector.x > m_xOffsetVector.y) ? GetUnscaledLocalBounds().GetWidth() : GetUnscaledLocalBounds().GetHeight();

                    if (fEndPos > fMaxPos)
                    {
                        m_bDirtyRect = true;

                        m_fDisplayListOffset += 1.0f;

                        m_fMoveDir = 1.0f;

                        if (IsSingleItemListBox())
                        {

                            m_fDisplayTargetOffset = m_fDisplayListOffset;
                            m_fMoveDir = 0.0f;
                        }
                    }
                }
            }


            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_NAVIGATE);

            if (GetFlag(0x80) == true)
            {
                Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFF, GetID(), 1, ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX, m_uSelectedIndex);
            }
            uButtonsTrapped |= 0x10000;
        }
        else if (!GetNavExitID(ASURA_GUIMENU_UI_NAV_EXIT_DOWN))
        {

            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_FAILURE);
            uButtonsTrapped |= uButtonsToTrap;
        }
    }




    bool bClicked = false;
    if (Asura_Cursor::IsTouchScreen())
    {
        bClicked = !bIncPressed && !bDecPressed && !xInput.m_bIsDragging && xInput.m_bWasDragging && !m_bHasDragged;
    }
    else
    {
        bClicked = !bIncPressed && !bDecPressed && !m_bHasDragged && (uButtonPresses & 0x40000000);
    }

    if (bClicked && xInput.m_bUseCursor && ContainsPos(xInput.m_xCursorPos))
    {
        for (unsigned int u = 0; u < m_uEntryCount; ++u)
        {
            if (m_pxEntries[u].ContainsPos(xInput.m_xCursorPos))
            {
                if (m_bDropDown == true)
                {
                    if (!m_bCarousel)
                    {
                        m_uSelectedIndex = u;
                    }
                    if (m_uSelectedIndex == u)
                    {
                        uButtonsTrapped |= 0x40000000;
                        m_xCommandManager.Execute(16, m_uSelectedIndex, true);
                    }
                }
                else
                {







                    if (m_uSelectedIndex == u)
                    {
                        uButtonsTrapped |= 0x40000000;
                        m_xCommandManager.Execute(16, m_uSelectedIndex, true);
                    }
                    else if (!m_bCarousel)
                    {
                        m_uSelectedIndex = u;
                    }
                }

                break;
            }
        }
    }


    if (uButtonsTrapped == 0)
    {
        unsigned int uParentButtonsTrapped = PARENT::ProcessInputActivity(xInput);

        uButtonsTrapped |= uParentButtonsTrapped;
    }

    return uButtonsTrapped;
}



// match: 0x00FD8AF0
Asura_GUIMenu_Widget_Base *Asura_GUIMenu_Widget_ListBox::FindSelectableWidgetAtPos(const Asura_Vector_2 &xPos)
{
    if (IsSelectable())
    {
        for (unsigned int u = 0; u < m_uEntryCount; ++u)
        {
            if (m_fDisplayTargetOffset - 0.5f < u)
            {
                if (m_pxEntries[u].ContainsPos(xPos))
                {
                    return this;
                }
            }
        }
    }
    return PARENT::FindSelectableWidgetAtPos(xPos);
}



// match: 0x00FD8C20
bool Asura_GUIMenu_Widget_ListBox::OnInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    PARENT::OnInit(pxMessage);

    m_bUpdatedAtLeastOnce = false;

    if (!m_xInitValueVar.IsBlank())
    {
        int iInitVal;
        m_xInitValueVar.GetIntValue(iInitVal);
        m_uSelectedIndex = Asura_Maths::Min<unsigned int>(iInitVal, m_uEntryCount - 1);

        ValidateIndex(false);
        FocusOnSelected(false);
    }
    else if (m_bAllowSubScroll)
    {
        m_uSelectedIndex = 0;
        FocusOnSelected(false);
    }



    if (m_pxEntries)
    {
        for (unsigned int u = 0; u < m_uMaxAllowedEntries; ++u)
        {
            m_pxEntries[u].SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_DEFAULT);
        }
    }

    Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFF, GetID(), 2, ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX, 0);
    return true;
}

// match: 0x00FD8E10
bool Asura_GUIMenu_Widget_ListBox::OnDeInit(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (GetFlag(0x40) == true)
    {
        Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFF, GetID(), 1, ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX, m_uSelectedIndex);
    }
    return true;
}


// match: 0x00FD8EA0
bool Asura_GUIMenu_Widget_ListBox::OnDataChange(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (pxMessage->uFromID != GetID())
    {

        if (pxMessage->WidgetType == ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX)
        {
            switch ((pxMessage->uActionType >> 16) & 0xFFFF)
            {
                case 1:
                    ClearAllEntries();
                    break;

                case 2:
                    Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFF, GetID(), 1, ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX, m_uSelectedIndex);
                    break;

                case 3:
                    if (pxMessage->uData < m_uEntryCount)
                    {
                        m_uSelectedIndex = pxMessage->uData;
                        FocusOnSelected(false);
                    }
            }
        }
    }



    return true;
}


// match: 0x00FD8FD0
void Asura_GUIMenu_Widget_ListBox::FocusOnSelected(bool bUpdateImmediately)
{

}

// match: 0x00FD9010
bool Asura_GUIMenu_Widget_ListBox::OnDataRequest(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    if (pxMessage->uFromID != GetID())
    {
        Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFF, GetID(), 1, ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX, m_uSelectedIndex);
    }
    return true;
}


// match: 0x00FD90A0
bool Asura_GUIMenu_Widget_ListBox::OnClicked(const Asura_Message_GUIMenu_Notify *pxMessage)
{

    if (GetFlag(0x80) == true && pxMessage->uData == 16)
    {
        Asura_GUIMenu_System::DispatchMessageA(0xFFFFFFFF, GetID(), 1, ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX, m_uSelectedIndex);


        Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_NAVIGATE);
    }
    else
    {
        Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_ACCEPT);
    }


    m_xCommandManager.Execute(pxMessage->uData, m_uSelectedIndex, true);

    return true;
}


// match: 0x00FD9190
bool Asura_GUIMenu_Widget_ListBox::OnRollIn(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_ON);
    return true;
}


// match: 0x00FD91F0
bool Asura_GUIMenu_Widget_ListBox::OnRollOut(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    SetCurrentState(ASURA_GUIMENU_WIDGET_STATE_ROLL_OFF);
    return true;
}


// match: 0x00FD9250
bool Asura_GUIMenu_Widget_ListBox::OnEnable(const Asura_Message_GUIMenu_Notify *pxMessage)
{
    Asura_GUIMenu_Widget_State eNewState;

    if (pxMessage->uData)
    {
        if (IsFocusedObject())
        {
            eNewState = ASURA_GUIMENU_WIDGET_STATE_HILIGHTED;
        }
        else
        {
            eNewState = ASURA_GUIMENU_WIDGET_STATE_DEFAULT;
        }
    }
    else
    {
        eNewState = ASURA_GUIMENU_WIDGET_STATE_DISABLED;
    }

    SetCurrentState(eNewState);

    return true;

}


// match: 0x00FD92F0
void Asura_GUIMenu_Widget_ListBox::SetMaxAllowedEntries(unsigned int uMaxEntries)
{
    if (m_pxEntries && uMaxEntries != GetMaxAllowedEntries())
    {
        AllocateEntryList(uMaxEntries);
    }

    m_uMaxAllowedEntries = uMaxEntries;

    m_bDirtyRect = true;
}


// match: 0x00FD9390
void Asura_GUIMenu_Widget_ListBox::SetSelectedIndex(unsigned int uSelected)
{
    m_uSelectedIndex = uSelected;

    if (!m_bCarousel)
    {
        FocusOnSelected(false);
    }
}
// match: 0x00FD9410
bool Asura_GUIMenu_Widget_ListBox::IsSingleItemListBox() const
{



    const float fMaxPos = (m_xOffsetVector.x > m_xOffsetVector.y) ? GetUnscaledLocalBounds().GetWidth() : GetUnscaledLocalBounds().GetHeight();

    const Asura_GUIMenu_Widget_ListBoxEntry *pxEntry = GetDefaultEntryTemplate();
    if (pxEntry)
    {
        if (m_xOffsetVector.x > m_xOffsetVector.y)
        {
            return pxEntry->GetUnscaledLocalBounds().MinX + pxEntry->GetUnscaledLocalBounds().GetWidth() * 2.0f > fMaxPos;
        }
        else
        {
            return pxEntry->GetUnscaledLocalBounds().MinY + pxEntry->GetUnscaledLocalBounds().GetHeight() * 2.0f > fMaxPos;
        }
    }
    return false;
}
// match: 0x00FD9610
void Asura_GUIMenu_Widget_ListBox::SetListEntrySpacing(float fSpacing)
{
    m_fListEntrySpacing = fSpacing;
}
// match: 0x00FD9660
void Asura_GUIMenu_Widget_ListBox::SetOffsetVector(const Asura_Vector_2 &xOffsetVector)
{
    m_xOffsetVector = xOffsetVector;
}
// match: 0x00FD96C0
unsigned int Asura_GUIMenu_Widget_ListBox::GetMaxAllowedEntries() const
{
    return m_uMaxAllowedEntries;
}

// match: 0x00FD9700
void Asura_GUIMenu_Widget_ListBox::SetUnscaledLocalBounds(const Asura_Bounding_Rectangle &xBounds)
{
    PARENT::SetUnscaledLocalBounds(xBounds);
}

// match: 0x00FD9760
float Asura_GUIMenu_Widget_ListBox::GetInitialControlRepeatDelay()
{
    return m_fInitialRepeatDelay;
}
// match: 0x00FD97A0
float Asura_GUIMenu_Widget_ListBox::GetSecondaryControlRepeatDelay()
{
    return m_fSecondaryRepeatDelay;
}
// match: 0x00FD97E0
const Asura_GUIMenu_Element_Image *Asura_GUIMenu_Widget_ListBox::GetDecImage() const
{
    return m_pxDecImage;
}
// match: 0x00FD9820
void Asura_GUIMenu_Widget_ListBox::SetDecImage(Asura_GUIMenu_Element_Image *pxDecImage)
{
    m_pxDecImage = pxDecImage;
}
// match: 0x00FD9870
const Asura_GUIMenu_Element_Image *Asura_GUIMenu_Widget_ListBox::GetIncImage() const
{
    return m_pxIncImage;
}
// match: 0x00FD98B0
void Asura_GUIMenu_Widget_ListBox::SetIncImage(Asura_GUIMenu_Element_Image *pxIncImage)
{
    m_pxIncImage = pxIncImage;
}
// match: 0x00FD9900
const Asura_GUIMenu_Element_Path *Asura_GUIMenu_Widget_ListBox::GetScrollBar() const
{
    return m_pxScrollBar;
}
// match: 0x00FD9940
void Asura_GUIMenu_Widget_ListBox::SetScrollBar(Asura_GUIMenu_Element_Path *pxScrollBar)
{

    ASURA_ASSERT(pxScrollBar == NULL || pxScrollBar->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_PATH, "Asura_GUIMenu_Widget_ListBox::SetScrollBar not a valid scrollbar object");
    m_pxScrollBar = pxScrollBar;
}
// match: 0x00FD9A10
bool Asura_GUIMenu_Widget_ListBox::RemoveFromThisContainer(Asura_GUIMenu_Root *pxObject)
{

    if (m_pxDecImage == pxObject) m_pxDecImage = NULL;
    if (m_pxIncImage == pxObject) m_pxIncImage = NULL;
    if (m_pxScrollBar == pxObject) m_pxScrollBar = NULL;

    return PARENT::RemoveFromThisContainer(pxObject);
}





























































// match: 0x00FD9AD0
Asura_GUIMenu_Root *Asura_GUIMenu_Widget_ListBox::GetResizeChild(const unsigned int u)
{
    Asura_GUIMenu_Root *pxRtn = NULL;




    unsigned int uChildCount = PARENT::GetResizeChildCount();

    if (u < uChildCount)
    {

        pxRtn = PARENT::GetResizeChild(u);
    }
    else if (u < uChildCount + m_uEntryCount)
    {

        pxRtn = &m_pxEntries[u - uChildCount];
    }
    else
    {

        pxRtn = GetEntryTemplate(u - (uChildCount + m_uEntryCount));
    }

    ASURA_ASSERT(pxRtn, "resize child index out of range");

    return pxRtn;
}
// match: 0x00FD9C10
unsigned int Asura_GUIMenu_Widget_ListBox::GetResizeChildCount() const
{

    unsigned int uCount = GetNumEntryTemplates() + m_uEntryCount;

    uCount += PARENT::GetResizeChildCount();

    return uCount;
}
// match: 0x00FD9C90
void Asura_GUIMenu_Widget_ListBox::FixForScrollbar()
{



    if (m_pxDecImage && m_pxIncImage && m_pxScrollBar && m_pxScrollBar->GetActiveGraphPointer() && m_pxScrollBar->GetActiveGraphPointer()->GetNumDiscreteSamples() == 2)
    {






        Asura_Bounding_Rectangle xDecUnscaledBounds = m_pxDecImage->GetUnscaledLocalBounds();
        Asura_Bounding_Rectangle xIncUnscaledBounds = m_pxIncImage->GetUnscaledLocalBounds();

        Asura_Vector_2 xTopLeftPos;

        Asura_Bounding_Rectangle xNewUnscaledBounds = m_pxScrollBar->GetUnscaledLocalBounds();

        xNewUnscaledBounds.MinY = xDecUnscaledBounds.MaxY - 14.0f;
        xNewUnscaledBounds.MaxY = xIncUnscaledBounds.MinY + 14.0f;

        m_pxScrollBar->SetUnscaledLocalBounds(xNewUnscaledBounds);

        m_pxScrollBar->FixUpForScrollbar();
    }
}
// match: 0x00FD9F10
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_GUIMenu_Widget_ListBox::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion) {
    float fWidth = 0.0f;
    float fHeight = 0.0f;
    unsigned int uMaxAllowed;

    PARENT::ReadFromChunkStream(xStream, pxParentObject, 0xFFFFFFFF);

    ReadAllChildObjects(xStream, this);


    if (uChunkVersion < 6)
    {
        xStream >> fWidth;
        xStream >> fHeight;
    }
    xStream >> uMaxAllowed;
    if (uChunkVersion >= 19)
    {
        xStream >> m_fListEntrySpacing;
    }
    else
    {
        xStream.Skip(4);
    }

    m_xCommandManager.ReadFromChunkStream(xStream);

    unsigned int uNumTemplates = 0;

    DeallocateEntryTemplates();

    if (uChunkVersion < 19)
    {
        uNumTemplates = 1;

        m_xEntryTemplates.Reserve(1);
        m_xEntryTemplates.PushBack(new Asura_GUIMenu_Widget_ListBoxEntry);
        unsigned int uJunkType = 0;
        unsigned int uTemplateVersion = m_xEntryTemplates[0]->ReadLocalChunkHeader(xStream, uJunkType);
        ASURA_ASSERT((uJunkType == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY), "Entry template is incorrect type!");
        m_xEntryTemplates[0]->SetParentListBox(this);
        m_xEntryTemplates[0]->ReadFromChunkStream(xStream, NULL, uTemplateVersion);
    }
    else
    {
        xStream >> uNumTemplates;

        m_xEntryTemplates.Reserve(uNumTemplates);

        for (unsigned int uTemplate = 0; uTemplate < uNumTemplates; ++uTemplate)
        {
            m_xEntryTemplates.PushBack(new Asura_GUIMenu_Widget_ListBoxEntry);

            unsigned int uJunkType = 0;
            unsigned int uTemplateVersion = m_xEntryTemplates[uTemplate]->ReadLocalChunkHeader(xStream, uJunkType);
            ASURA_ASSERT((uJunkType == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY), "Entry template is incorrect type!");
            m_xEntryTemplates[uTemplate]->SetParentListBox(this);
            m_xEntryTemplates[uTemplate]->ReadFromChunkStream(xStream, NULL, uTemplateVersion);
        }
    }


    ASURA_ASSERT(uChunkVersion >= 11, "Chunk version for guimenu list box is too old");


    unsigned int uFunctionCountToRead;
    xStream >> uFunctionCountToRead;

    for (unsigned int u = 0; u < uFunctionCountToRead; ++u)
    {


        unsigned int uID;
        xStream >> uID;


        Asura_GUIMenu_ConsoleCmd *pxPopFunc = m_xPopulationFunctionTree.GetDataByHash(uID);
        if (pxPopFunc)
        {
            pxPopFunc->ReadFromChunkStream(xStream);
        }
        else
        {

            ASURA_ASSERTF(pxPopFunc, "Failed to find population function for item with ID 0x%x\nPopulation function data for this item will be lost!", uID);





            Asura_GUIMenu_ConsoleCmd xDummy;
            xDummy.ReadFromChunkStream(xStream);
        }
    }

    for (unsigned int u = 0; u < uFunctionCountToRead; ++u)
    {


        unsigned int uID;
        xStream >> uID;


        Asura_GUIMenu_ConsoleCmd *pxVisFunc = m_xVisibilityFunctionTree.GetDataByHash(uID);

        if (pxVisFunc)
        {
            pxVisFunc->ReadFromChunkStream(xStream);
        }
        else
        {

            ASURA_ASSERTF(0, "Failed to find visibility function for item with ID 0x%x\nVisibility function data for this item will be lost!", uID);





            Asura_GUIMenu_ConsoleCmd xDummy;
            xDummy.ReadFromChunkStream(xStream);
        }
    }

    xStream >> m_fInitialRepeatDelay;
    xStream >> m_fSecondaryRepeatDelay;

    if (uChunkVersion >= 3 && uChunkVersion <= 11)
    {
        bool bLoop;
        xStream >> bLoop;
        m_bLoopSelection = bLoop;
    }
    else if (uChunkVersion >= 12)
    {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlags(m_uListBoxFlags);
        xStream >> xFlags;
    }

    if (uChunkVersion < 16)
    {


        m_bUpdateEveryFrame = true;
    }

    if (uChunkVersion >= 17)
    {
        if (uChunkVersion < 19)
        {
            xStream.Skip(4);
        }
    }

    if (uChunkVersion >= 5)
    {
        unsigned int uHashDecID;
        unsigned int uHashIncID;
        unsigned int uScrHash;
        Asura_GUIMenu_Root *pxTempRoot;
        xStream >> uHashDecID;
        xStream >> uHashIncID;
        xStream >> uScrHash;

        pxTempRoot = FindContainerItemByID(uHashDecID);
        SetDecImage(static_cast<Asura_GUIMenu_Element_Image *>(pxTempRoot));

        pxTempRoot = FindContainerItemByID(uHashIncID);
        SetIncImage(static_cast<Asura_GUIMenu_Element_Image *>(pxTempRoot));

        pxTempRoot = FindContainerItemByID(uScrHash);
        if (!pxTempRoot || pxTempRoot->GetType() == Asura_GUIMenu_Root::ASURA_GUIMENU_TYPEID_ELEMENT_PATH)
        {
            SetScrollBar(static_cast<Asura_GUIMenu_Element_Path *>(pxTempRoot));
        }
    }


    if (uChunkVersion < 6)
    {
        m_xUnscaledLocalBounds.MaxX = fWidth + m_xUnscaledLocalBounds.MinX;
        m_xUnscaledLocalBounds.MaxY = fHeight + m_xUnscaledLocalBounds.MinY;
    }

    if (uChunkVersion >= 7)
    {
        xStream >> m_xOffsetVector;
    }

    if (uChunkVersion >= 13)
    {
        xStream >> m_xEntryDisplayAreaPaddingPixels;
        xStream >> m_xListDisplayAreaPaddingPixels;
    }

    if (uChunkVersion >= 8)
    {
        xStream >> m_xFlashColour;

        xStream >> m_fFlashTimerStartVal;
    }

    if (uChunkVersion >= 9)
    {

        m_xInitValueVar.ReadFromChunkStream(xStream);
    }

    if (uChunkVersion >= 10)
    {

        m_xCurrentValueVar.ReadFromChunkStream(xStream);
    }

    if (uChunkVersion >= 18)
    {
        m_xProjectSpecificOffset.ReadFromChunkStream(xStream);
    }

    if (uChunkVersion >= 14)
    {
        xStream >> m_bTextEffectsOnFirstEntryOnly;
    }

    if (uChunkVersion >= 15)
    {
        m_xAllowUpdateCommand.ReadFromChunkStream(xStream);
    }

    if (uChunkVersion >= 19)
    {
        m_xTemplateLookupFunction.ReadFromChunkStream(xStream);
        m_xSelectedTemplateLookupFunction.ReadFromChunkStream(xStream);
    }













    SetMaxAllowedEntries(uMaxAllowed);
}



































































































































































































































































































































// match: 0x00FDAC10
void Asura_GUIMenu_Widget_ListBox::ClearAllEntries()
{
    m_uEntryCount = 0;
}


// match: 0x00FDAC60
void Asura_GUIMenu_Widget_ListBox::AllocateEntryList(unsigned int uNewListSize)
{
    m_xEntryTemplateIndices.Clear();

    Asura_GUIMenu_Widget_ListBoxEntry *pxList = new Asura_GUIMenu_Widget_ListBoxEntry[uNewListSize];
    ASURA_ASSERT(pxList != NULL, "Asura_GUIMenu_Widget_ListBox::AllocateEntryList - Failed to allocate entry widgets");

    for (unsigned int u = 0; u < uNewListSize; ++u)
    {



        if (!m_xEntryTemplateIndices.GetCapacity())
        {
            m_xEntryTemplateIndices.Reserve(GetMaxAllowedEntries());
        }


        const unsigned int uEntryTemplate = GetEntryTemplateIndexFromEntryIndex(u);
        ASURA_ASSERT(uEntryTemplate < 255, "Expected value to fit in a char, but it doesn't");
        m_xEntryTemplateIndices.PushBack(static_cast<unsigned char>(uEntryTemplate));

        const Asura_GUIMenu_Widget_ListBoxEntry *pxTemplate = GetEntryTemplate(uEntryTemplate);

        ASURA_ASSERT(pxTemplate, "Expected template");

        Asura_GUIMenu_System::InitTypeInstance(ASURA_GUIMENU_TYPEID_WIDGET_LISTBOXENTRY, &pxList[u], pxTemplate->GetUnscaledLocalBounds(), true);
        pxList[u].SetParentListBox(this);


        pxList[u].CopyModifiers(*pxTemplate);
        pxList[u].CopyAnimators(*pxTemplate);
        pxList[u].SetScalingFlags(pxTemplate->GetScalingFlags());
        pxList[u].SetPosMode(0, pxTemplate->GetPosMode(0));
        pxList[u].SetPosMode(1, pxTemplate->GetPosMode(1));
        pxList[u].CopySpecial(pxTemplate, Asura_GUIMenu_Root::COPY_DISP_CONDS);
    }


    DeallocateEntryList();


    m_pxEntries = pxList;
}


// match: 0x00FDB140
void Asura_GUIMenu_Widget_ListBox::DeallocateEntryList()
{
    if (m_pxEntries)
    {
        ClearAllEntries();

        delete[] m_pxEntries;
        m_pxEntries = NULL;
    }
}
// match: 0x00FDB270
void Asura_GUIMenu_Widget_ListBox::DeallocateEntryTemplates()
{
    while (!m_xEntryTemplates.IsEmpty())
    {
        delete *m_xEntryTemplates.GetFront();
        m_xEntryTemplates.PopFront();
    }
}

// match: 0x00FDB360
Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Widget_ListBox::GetPopulationFunctionForItem(unsigned int uItem)
{
    return m_xPopulationFunctionTree.GetDataByHash(uItem);
}


// match: 0x00FDB3C0
Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Widget_ListBox::AddPopulationFunction(unsigned int uItem)
{
    ASURA_ASSERTF(!m_xPopulationFunctionTree.GetDataByHash(uItem), "Population for item '%x' already exists.", uItem);
    return m_xPopulationFunctionTree.AddNode(uItem);
}


// match: 0x00FDB4B0
void Asura_GUIMenu_Widget_ListBox::RemovePopulationFunction(unsigned int uItem)
{
    m_xPopulationFunctionTree.DeleteNodeByHash(uItem);
}


// match: 0x00FDB510
void Asura_GUIMenu_Widget_ListBox::RemapPopulationFunction(unsigned int uOldID, unsigned int uNewID)
{
    m_xPopulationFunctionTree.ReplaceHash(uOldID, uNewID);
}

// match: 0x00FDB580
Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Widget_ListBox::GetVisibilityFunctionForItem(unsigned int uItem)
{
    return m_xVisibilityFunctionTree.GetDataByHash(uItem);
}


// match: 0x00FDB5E0
Asura_GUIMenu_ConsoleCmd *Asura_GUIMenu_Widget_ListBox::AddVisibilityFunction(unsigned int uItem)
{
    ASURA_ASSERTF(!m_xVisibilityFunctionTree.GetDataByHash(uItem), "Visibility for item '%x' already exists.", uItem);
    return m_xVisibilityFunctionTree.AddNode(uItem);
}


// match: 0x00FDB6D0
void Asura_GUIMenu_Widget_ListBox::RemoveVisibilityFunction(unsigned int uItem)
{
    m_xVisibilityFunctionTree.DeleteNodeByHash(uItem);
}


// match: 0x00FDB730
void Asura_GUIMenu_Widget_ListBox::RemapVisibilityFunction(unsigned int uOldID, unsigned int uNewID)
{
    m_xVisibilityFunctionTree.ReplaceHash(uOldID, uNewID);
}
// match: 0x00FDB7A0
const Asura_GUIMenu_Widget_ListBoxEntry *Asura_GUIMenu_Widget_ListBox::GetEntryTemplateFromEntryIndex(unsigned int uEntry) const
{
    return m_xEntryTemplates[GetEntryTemplateIndexFromEntryIndex(uEntry)];
}
// match: 0x00FDB810
unsigned int Asura_GUIMenu_Widget_ListBox::GetEntryTemplateIndexFromEntryIndex(unsigned int uEntry) const
{


    char szEntry[8];
    Asura_PrintfToBfr(szEntry, "%u", sizeof(szEntry), true, uEntry);

    if (uEntry == m_uSelectedIndex)
    {
        if (!m_xSelectedTemplateLookupFunction.Execute(szEntry, EntryTemplateCallback))
        {
            if (!m_xTemplateLookupFunction.Execute(szEntry, EntryTemplateCallback))
            {
                s_uEntryTemplateCallbackResult = 0;
            }
        }
    }
    else
    {
        if (!m_xTemplateLookupFunction.Execute(szEntry, EntryTemplateCallback))
        {
            s_uEntryTemplateCallbackResult = 0;
        }
    }

    if (s_uEntryTemplateCallbackResult >= m_xEntryTemplates.GetSize())
    {
        return 0;
    }

    return s_uEntryTemplateCallbackResult;
}

// match: 0x00FDB990
const Asura_GUIMenu_Widget_ListBoxEntry *Asura_GUIMenu_Widget_ListBox::GetEntryTemplateFromEntryIndex_Cached(unsigned int uEntry) const
{


    if (uEntry < m_xEntryTemplateIndices.GetSize())
    {
        return GetEntryTemplate(m_xEntryTemplateIndices[uEntry]);
    }
    return GetDefaultEntryTemplate();
}
// match: 0x00FDBA30
void Asura_GUIMenu_Widget_ListBox::ProcessTriggerEvent(Asura_GUIMenu_Trigger::Event_Type eEvent, bool bPassToChildren)
{
    PARENT::ProcessTriggerEvent(eEvent, bPassToChildren);


    bool bUpdateEntryList = false;

    switch (eEvent)
    {
        case Asura_GUIMenu_Trigger::ENTER_STATE_MENU_PAGE_ACTIVE:
        case Asura_GUIMenu_Trigger::EXIT_STATE_MENU_PAGE_ACTIVE:
        case Asura_GUIMenu_Trigger::ON_TRANS_IN:
        case Asura_GUIMenu_Trigger::ON_TRANS_OUT:
        case Asura_GUIMenu_Trigger::ON_TRANS_BACK_IN:
        case Asura_GUIMenu_Trigger::ON_TRANS_BACK_OUT:
        case Asura_GUIMenu_Trigger::ENTER_HIDE:
        case Asura_GUIMenu_Trigger::EXIT_HIDE:
        case Asura_GUIMenu_Trigger::ON_MENU_PAGE_INIT:



            bUpdateEntryList = true;
            break;
        default:
            bUpdateEntryList = false;
    }


    if (bUpdateEntryList == true)
    {
        if (!m_pxEntries)
        {
            AllocateEntryList(GetMaxAllowedEntries());
        }

        if (m_pxEntries)
        {
            for (unsigned int u = 0; u < m_uMaxAllowedEntries; ++u)
            {
                m_pxEntries[u].ProcessTriggerEvent(eEvent, true);
            }
        }
    }
}





// match: 0x00FDBB80
bool Asura_GUIMenu_Widget_ListBox::ValidateIndex(bool bDec)
{


    unsigned int uLoopCounter = 0;

    const unsigned int uOriginalIndex = m_uSelectedIndex;



    while (m_pfnEntryEnabledCallback && !m_pfnEntryEnabledCallback(m_uSelectedIndex) && uLoopCounter < m_uEntryCount - 1)
    {

        if (bDec)
        {
            if (m_uSelectedIndex > 0)
            {
                m_uSelectedIndex--;
            }
            else
            {
                m_uSelectedIndex = m_bLoopSelection ? m_uEntryCount - 1 : 0;
            }

        }
        else
        {
            m_uSelectedIndex++;

            if (m_uSelectedIndex > m_uEntryCount - 1)
            {
                m_uSelectedIndex = m_bLoopSelection ? 0 : m_uEntryCount - 1;
            }
        }


        uLoopCounter++;
    }

    if (m_pfnEntryEnabledCallback && !m_pfnEntryEnabledCallback(m_uSelectedIndex) && !m_bLoopSelection)
    {

        if (bDec)
        {
            if (m_uSelectedIndex + 1 < m_uEntryCount && m_pfnEntryEnabledCallback(m_uSelectedIndex + 1))
            {
                m_uSelectedIndex++;
            }
        }
        else
        {
            if (m_uSelectedIndex > 0 && m_pfnEntryEnabledCallback(m_uSelectedIndex - 1))
            {
                m_uSelectedIndex--;
            }
        }
    }


    if (m_uSelectedIndex != uOriginalIndex)
    {
        return true;
    }

    return false;
}
