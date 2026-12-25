#include "FSFX/Asura_FSFX_Template.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





























































// match: 0x00F6DC60
Asura_FSFX_Template::Asura_FSFX_Template()
{
    m_iPriority = 5;
    m_bIsEnvironmentalEffect = true;

    m_fX = 0.0f;
    m_fY = 0.0f;
    m_fWidth = 1.0f;
    m_fHeight = 1.0f;
}

// match: 0x00F6DD30
Asura_FSFX_Template::~Asura_FSFX_Template()
{
    ClearComponentList();
}








// match: 0x00F6DDA0
void Asura_FSFX_Template::Render(const float fIntensity) const
{
    Asura_FSFX_Component::Platform ePlatform = static_cast<Asura_FSFX_Component::Platform>(Platform_GetPlatformFlag());

    for (Asura_ListElt<Asura_FSFX_Component *> *pxList = m_xComponentList.Front(); pxList != 0; pxList = pxList->Next())
    {
        Asura_FSFX_Component *const pxComp = pxList->Data();
        if (pxComp->IsPlatformEnabled(ePlatform))
        {
            pxComp->Platform_Render(fIntensity);
        }
    }
}



// match: 0x00F6DE70
void Asura_FSFX_Template::ClearComponentList()
{
    for (Asura_ListElt<Asura_FSFX_Component *> *pxList = m_xComponentList.Front(); pxList != 0; pxList = pxList->Next())
    {
        delete pxList->Data();
    }
    m_xComponentList.Clear();
}

// match: 0x00F6DF60
Asura_ListElt<Asura_FSFX_Component *> *Asura_FSFX_Template::GetComponentList() const
{
    return m_xComponentList.Front();
}
























































// match: 0x00F6DFC0
void Asura_FSFX_Template::SetViewport(const float fX, const float fY, const float fWidth, const float fHeight)
{
    m_fX = Asura_Maths::Min(1.0f, fX);
    m_fY = Asura_Maths::Min(1.0f, fY);
    m_fWidth = Asura_Maths::Min(fWidth, 1.0f - m_fX);
    m_fHeight = Asura_Maths::Min(fHeight, 1.0f - m_fY);
}





// match: 0x00F6E0F0
// stop: relocation CRC: ucIgnore scope 20, ours 19 (+1 before assert at line 259); all if/else/for are braced and all 3 calls match across FSFX; remastered/avp0820/avp0802/rw126 show only the #ifdef on m_xName/SkipString (200..212) and no code in any gap before 259
void Asura_FSFX_Template::ReadFromChunkStream(Asura_Chunk_Stream &xStream, const int iVersion)
{
    ClearComponentList();


    xStream >> m_xNameHash;




    xStream >> m_xName;








    if (iVersion >= 2)
    {
        xStream >> m_iPriority;
    }

    if (iVersion >= 3)
    {
        xStream >> m_bIsEnvironmentalEffect;
    }

    if (iVersion >= 4)
    {
        xStream >> m_fX;
        xStream >> m_fY;
        xStream >> m_fWidth;
        xStream >> m_fHeight;
    }
    else
    {
        m_fX = 0.0f;
        m_fY = 0.0f;
        m_fWidth = 1.0f;
        m_fHeight = 1.0f;
    }





    int iNumComponents;
    xStream >> iNumComponents;

    for (int i = 0; i < iNumComponents; ++i)
    {
        int iType;
        xStream >> iType;

        Asura_FSFX_Component *const pxComponent = Asura_FSFX_Component::CreateOfType(static_cast<Asura_FSFX_Component::Type>(iType));

        if (!pxComponent)
        {







            ASURA_ASSERTF(0, "FSFX Component type %d not recognised in template '%s'. Skipping block", iType, m_xName.GetString());

            int iComponentVersion;
            int iSize;
            int iSupportedPlatforms;
            xStream >> iComponentVersion;
            xStream >> iSize;
            xStream >> iSupportedPlatforms;
            xStream.Skip(iSize);
        }
        else
        {
            pxComponent->Deserialize(xStream);
            m_xComponentList.Push_Back(pxComponent);
        }
    }
}
