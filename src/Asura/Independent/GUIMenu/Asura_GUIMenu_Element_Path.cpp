#include "Asura_GUIMenu_Element_Path.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Maths.h"



























// match: 0x00F8A100
Asura_GUIMenu_Element_Path::Asura_GUIMenu_Element_Path()
    : m_pxPath(NULL)
    , m_fPosition(0.0f)
{
    m_usType = ASURA_GUIMENU_TYPEID_ELEMENT_PATH;
}


// match: 0x00F8A250
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_GUIMenu_Element_Path::~Asura_GUIMenu_Element_Path()
{
    if (m_pxPath != NULL) {
        delete m_pxPath;
        m_pxPath = NULL;
    }
}









// match: 0x00F8A390
void Asura_GUIMenu_Element_Path::Update(float fElapsedTime)
{
    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0; u < uContainerCount; u++) {
        m_ppxContainerParts[u]->Update(fElapsedTime);
    }
}





// match: 0x00F8A450
void Asura_GUIMenu_Element_Path::Render(unsigned int uState)
{
    const unsigned int uContainerCount = GetContainerCount();
    for (unsigned int u = 0; u < uContainerCount; u++) {
        m_ppxContainerParts[u]->Render(uState | m_uStateOverride);
    }
}




// match: 0x00F8A510
Asura_Vector_2 Asura_GUIMenu_Element_Path::GetChildPosOffset() const
{
    return GetCurrentPathPosition(m_fPosition) - GetCurrentPathPosition(0.0f);
}
// match: 0x00F8A5B0
void Asura_GUIMenu_Element_Path::Copy(const Asura_GUIMenu_Root *pxSource)
{
    Asura_GUIMenu_Element_Base::Copy(pxSource);
    const Asura_GUIMenu_Element_Path *pxSourcePath = static_cast<const Asura_GUIMenu_Element_Path *>(pxSource);
    delete m_pxPath;


    m_pxPath = new Asura_Graph<Asura_Vector_2>(*pxSourcePath->m_pxPath);
    m_fPosition = pxSourcePath->m_fPosition;
}

// match: 0x00F8A6F0
void Asura_GUIMenu_Element_Path::CopySpecial(const Asura_GUIMenu_Root *pxSource, Asura_GUIMenu_Root::Copy_Special eCopyType)
{
    Asura_GUIMenu_Root::CopySpecial(pxSource, eCopyType);
    const Asura_GUIMenu_Element_Path *pxSourcePath;
    if (pxSource->GetType() == ASURA_GUIMENU_TYPEID_ELEMENT_PATH) {
        pxSourcePath = static_cast<const Asura_GUIMenu_Element_Path *>(pxSource);
        if (eCopyType == Asura_GUIMenu_Root::COPY_MAIN) {
            if (m_pxPath != NULL) {
                delete m_pxPath;
            }





            m_pxPath = new Asura_Graph<Asura_Vector_2>(*pxSourcePath->m_pxPath);
            m_fPosition = pxSourcePath->m_fPosition;
        }
    }
}



// match: 0x00F8A870
Asura_Vector_2 Asura_GUIMenu_Element_Path::GetCurrentPathPosition(float fPosition) const
{
    Asura_Vector_2 xRetVec;
    if (m_pxPath != NULL) {
        xRetVec = m_pxPath->GetValueAtTime(fPosition);
    } else {
        xRetVec.Zero();
    }

    if (GetUnscaledLocalBounds().GetWidth() <= 0.0f || GetUnscaledLocalBounds().GetHeight() <= 0.0f) {
        xRetVec.Zero();
    } else if (GetScaledWorldBounds().GetWidth() > 0.0f || GetScaledWorldBounds().GetHeight() > 0.0f) {
        xRetVec.x *= GetScaledWorldBounds().GetWidth() / GetUnscaledLocalBounds().GetWidth();
        xRetVec.y *= GetScaledWorldBounds().GetHeight() / GetUnscaledLocalBounds().GetHeight();
    }
    return xRetVec;
}







// match: 0x00F8AB40
float Asura_GUIMenu_Element_Path::GetPathValueNearestPosition(const Asura_Vector_2 &xPos, bool bClamp) const
{
    if (m_pxPath == NULL) {
        return 0.0f;
    }
    if (GetScaledWorldBounds().GetWidth() <= 0.0f || GetScaledWorldBounds().GetHeight() <= 0.0f) {
        return 0.0f;
    }

    Asura_Vector_2 xRelativePos(xPos);
    xRelativePos -= GetScaledWorldPos();
    xRelativePos.x *= GetUnscaledLocalBounds().GetWidth() / GetScaledWorldBounds().GetWidth();
    xRelativePos.y *= GetUnscaledLocalBounds().GetHeight() / GetScaledWorldBounds().GetHeight();

    unsigned int uNumDiscreteSamples = m_pxPath->GetNumDiscreteSamples();
    if (uNumDiscreteSamples >= 1u && uNumDiscreteSamples <= 2u) {
        Asura_Vector_2 xLineStart = m_pxPath->GetValueAtTime(0.0f);
        Asura_Vector_2 xLineEnd = m_pxPath->GetValueAtTime(1.0f);
        Asura_Vector_2 xLine = xLineEnd - xLineStart;
        const float fLineLengthSquared = xLine.MagnitudeSquared();
        float fLambda = 0.0f;
        if (fLineLengthSquared > 0.0f) {
            fLambda = ((xRelativePos - xLineStart) * xLine) / fLineLengthSquared;
            if (bClamp) {
                fLambda = Asura_Maths::ClampToRange<float>(fLambda, 0.0f, 1.0f);
            }
        }
        return fLambda;
    } else {
        float fBestValue = 0.0f;
        float fBestDistanceSquared = LargeFloat;
        for (int i = 0; i <= 100; i++) {
            float fValue = (float)i / 100.0f;
            Asura_Vector_2 xTestPos = m_pxPath->GetValueAtTime(fValue);
            float fDistanceSquared = (xTestPos - xRelativePos).MagnitudeSquared();
            if (fDistanceSquared < fBestDistanceSquared) {
                fBestValue = fValue;
                fBestDistanceSquared = fDistanceSquared;
            }
        }
        return fBestValue;
    }
}





































// match: 0x00F8B110
void Asura_GUIMenu_Element_Path::SetCurrentPathValue(float fPosition)
{
    m_fPosition = fPosition;
    SetScaledWorldBounds(GetScaledWorldBounds());
}



// match: 0x00F8B1A0
void Asura_GUIMenu_Element_Path::SetPointArray(const Asura_Vector_2 *pxPointArray, unsigned int uPointCount)
{
    unsigned int i;
    float fStep = 1.0f / (float)(uPointCount - 1);

    ASURA_ASSERT(uPointCount >= 2, "Asura_GUIMenu_Element_Path::SetPointArray - uPointCount < 2, needs to be 2 or more points");
    if (m_pxPath != NULL) {
        delete m_pxPath;
    }

    m_pxPath = new Asura_Graph<Asura_Vector_2>(uPointCount, pxPointArray[0], pxPointArray[uPointCount - 1], 0.0f, 1.0f);
    for (i = 1; i < uPointCount - 1; i++) {
        m_pxPath->AddPoint(pxPointArray[i], fStep * i);
    }
    m_pxPath->Update();
}





// match: 0x00F8B410
unsigned int Asura_GUIMenu_Element_Path::GetNumberOfPoints() const
{
    if (m_pxPath == NULL) {
        return 0;
    }
    return m_pxPath->GetNumberOfSplinePoints() - 2;
}





// match: 0x00F8B480
Asura_Vector_2 Asura_GUIMenu_Element_Path::GetPoint(unsigned int uIndex) const
{
    ASURA_ASSERT(m_pxPath, "No path");
    const Asura_Graph_Point<Asura_Vector_2> *pxPoint = m_pxPath->GetControlPoints();
    pxPoint = pxPoint->GetNext();


    ASURA_ASSERT(pxPoint && pxPoint->GetNext(), "");
    for (unsigned int i = 0; i < uIndex; i++) {
        pxPoint = pxPoint->GetNext();


        ASURA_ASSERT(pxPoint->GetNext(), "Reached end of point list");
    }
    return pxPoint->GetValue();
}


// match: 0x00F8B670
void Asura_GUIMenu_Element_Path::FixUpForScrollbar()
{
    if (GetParentObject() && GetParentObject()->GetType() == ASURA_GUIMENU_TYPEID_WIDGET_LISTBOX && m_pxPath != NULL && m_pxPath->GetNumDiscreteSamples() == 2u) {
        float fMinY = 1000000.0f;
        float fMaxY = -10000000.0f;
        for (unsigned int u = 0; u < m_usContainerPartsCount; u++) {
            Asura_Bounding_Rectangle xUnscaledBounds = m_ppxContainerParts[u]->GetUnscaledLocalBounds();
            if (xUnscaledBounds.MinY < fMinY) {
                fMinY = xUnscaledBounds.MinY;
            }
            if (xUnscaledBounds.MaxY > fMaxY) {
                fMaxY = xUnscaledBounds.MaxY;
            }
        }
        float fCentreY = (fMaxY - fMinY) * 0.5f;
        Asura_Vector_2 xPointA = m_pxPath->GetDiscreteSample(0u);
        xPointA.y = fCentreY;
        Asura_Bounding_Rectangle xUnscaledBounds = GetUnscaledLocalBounds();
        Asura_Vector_2 xPointB = m_pxPath->GetDiscreteSample(1u);
        xPointB.y = xUnscaledBounds.GetHeight() - fCentreY;
        m_pxPath->Initialise(2, xPointA, xPointB, 0.0f, 1.0f);
    }
}


















// match: 0x00F8B950
void Asura_GUIMenu_Element_Path::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_GUIMenu_Root *pxParentObject, unsigned int uChunkVersion)
{
    Asura_GUIMenu_Element_Base::ReadFromChunkStream(xStream, pxParentObject, 0xffffffffu);
    delete m_pxPath;
    if (uChunkVersion > 0u) {


        m_pxPath = new Asura_Graph<Asura_Vector_2>(xStream);
    } else {
        Asura_Graph<Asura_Vector_3> xOldPath(xStream);
        m_pxPath = NULL;












        ASURA_ASSERT(0, "this version of path not supported outside of tools - please re-export");
    }
    ReadAllChildObjects(xStream, this);
    if (uChunkVersion == 0u) {
        for (unsigned int u = 0; u < m_usContainerPartsCount; u++) {
            Asura_GUIMenu_Root *pxRootItem = m_ppxContainerParts[u];
            pxRootItem->SetUnscaledLocalPos(pxRootItem->GetUnscaledLocalPos() + GetCurrentPathPosition(0.0f));
        }
    }
}

// match: 0x00F8BBE0
Asura_Graph<Asura_Vector_2> *Asura_GUIMenu_Element_Path::GetActiveGraphPointer()
{
    return m_pxPath;
}

// match: 0x00F8BC20
void Asura_GUIMenu_Element_Path::SetActiveGraphPointer(Asura_Graph<Asura_Vector_2> *pxPath)
{
    m_pxPath = pxPath;
}
