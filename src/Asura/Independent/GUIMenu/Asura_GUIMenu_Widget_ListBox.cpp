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
