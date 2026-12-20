#include "Sound/Asura_Dialogue.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PrimeSearch.h"
#include "Core/Asura_Timers.h"
#include "Network/Asura_Guid.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "Core/Resources/Asura_ResourceSet.h"
// data: 0x01BE6900
Asura_ResourceSet<Asura_Dialogue_Event, unsigned int, 10> Asura_Dialogue_Storage::s_xEventContainer("Dialogue Events");
// data: 0x01BE7918
Asura_ResourceSet<Asura_Dialogue_Line, unsigned int, 10> Asura_Dialogue_Storage::s_xLineContainer("Dialogue Lines");
// data: 0x01BE8930
Asura_ResourceSet<Asura_Dialogue_Event_Template, unsigned int, 4> Asura_Dialogue_Storage::s_xEventTemplateContainer("Dialogue Event Templates");
// data: 0x01BE8988
Asura_ResourceSet<Asura_Dialogue_Line_Template, unsigned int, 4> Asura_Dialogue_Storage::s_xLineTemplateContainer("Dialogue Line Templates");































// match: 0x0118B590
void Asura_Dialogue_Storage::Shutdown()
{
    s_xEventContainer.Reset();
    s_xLineContainer.Reset();
    s_xEventTemplateContainer.Reset();
    s_xLineTemplateContainer.Reset();
}
// match: 0x0118B600
void Asura_Dialogue_Storage::Reset()
{
    ResetInGameState();
}


// match: 0x0118B650
Asura_Dialogue_Event *Asura_Dialogue_Storage::CreateEventA(const char *szName, bool &bAlreadyExists)
{
    unsigned int uHash = Asura_GetHashID(szName);
    Asura_Dialogue_Event *pxEvent = s_xEventContainer.GetResource(uHash);
    if (pxEvent != NULL) {
        bAlreadyExists = true;
        s_xEventContainer.AddResource(uHash, *pxEvent, false);
    } else {
        bAlreadyExists = false;







        pxEvent = new Asura_Dialogue_Event(szName);
        s_xEventContainer.AddResource(uHash, *pxEvent, true);
    }
    return pxEvent;
}
// match: 0x0118B770
Asura_Dialogue_Line *Asura_Dialogue_Storage::CreateLine(const char *szName, bool &bAlreadyExists)
{
    unsigned int uHash = Asura_GetHashID(szName);
    Asura_Dialogue_Line *pxLine = s_xLineContainer.GetResource(uHash);
    if (pxLine != NULL) {
        bAlreadyExists = true;
        s_xLineContainer.AddResource(uHash, *pxLine, false);
    } else {
        bAlreadyExists = false;







        pxLine = new Asura_Dialogue_Line(szName);
        s_xLineContainer.AddResource(uHash, *pxLine, true);
    }
    return pxLine;
}
// match: 0x0118B890
Asura_Dialogue_Event_Template *Asura_Dialogue_Storage::CreateEventTemplate(const char *szName, bool &bAlreadyExists)
{
    unsigned int uHash = Asura_GetHashID(szName);
    Asura_Dialogue_Event_Template *pxEventTemplate = s_xEventTemplateContainer.GetResource(uHash);
    if (pxEventTemplate != NULL) {
        bAlreadyExists = true;
        s_xEventTemplateContainer.AddResource(uHash, *pxEventTemplate, false);
    } else {
        bAlreadyExists = false;







        pxEventTemplate = new Asura_Dialogue_Event_Template(szName);
        s_xEventTemplateContainer.AddResource(uHash, *pxEventTemplate, true);
    }
    return pxEventTemplate;
}
// match: 0x0118B9B0
Asura_Dialogue_Line_Template *Asura_Dialogue_Storage::CreateLineTemplate(const char *szName, bool &bAlreadyExists)
{
    unsigned int uHash = Asura_GetHashID(szName);
    Asura_Dialogue_Line_Template *pxLineTemplate = s_xLineTemplateContainer.GetResource(uHash);
    if (pxLineTemplate != NULL) {
        bAlreadyExists = true;
        s_xLineTemplateContainer.AddResource(uHash, *pxLineTemplate, false);
    } else {
        bAlreadyExists = false;







        pxLineTemplate = new Asura_Dialogue_Line_Template(szName);
        s_xLineTemplateContainer.AddResource(uHash, *pxLineTemplate, true);
    }
    return pxLineTemplate;
}
// match: 0x0118BAD0
const Asura_Dialogue_Event *Asura_Dialogue_Storage::FindEvent(unsigned int uHashID)
{
    return s_xEventContainer.GetResource(uHashID);
}

// match: 0x0118BB20
const Asura_Dialogue_Line *Asura_Dialogue_Storage::FindLine(unsigned int uHashID)
{
    return s_xLineContainer.GetResource(uHashID);
}
// match: 0x0118BB70
const Asura_Dialogue_Event_Template *Asura_Dialogue_Storage::FindEventTemplate(unsigned int uHashID)
{
    return s_xEventTemplateContainer.GetResource(uHashID);
}
// match: 0x0118BBC0
const Asura_Dialogue_Line_Template *Asura_Dialogue_Storage::FindLineTemplate(unsigned int uHashID)
{
    return s_xLineTemplateContainer.GetResource(uHashID);
}
// match: 0x0118BC10
void Asura_Dialogue_Storage::ResetInGameState()
{
    for (Asura_ResourceSet_Iterator<Asura_Dialogue_Event, unsigned int, 10> xIt(s_xEventContainer); !xIt.Done(); xIt.Next()) {
        xIt.GetCurrent()->ResetInGameState();
    }
}

// match: 0x0118BCD0
void Asura_Dialogue_Storage::ResetInGameStateCallback(unsigned int /*uHash*/, Asura_Dialogue_Event *pxEvent)
{
    pxEvent->ResetInGameState();
}


















































































































































































// match: 0x0118BD20
Asura_Dialogue_EventLine::Asura_Dialogue_EventLine()
{
    m_uLineHash = 0;
    m_fDelay = 0.0f;
    m_ucWeight = 0;
}

// match: 0x0118BDA0
Asura_Dialogue_EventLine::~Asura_Dialogue_EventLine()
{
}


// match: 0x0118BE00
void Asura_Dialogue_EventLine::operator=(const Asura_Dialogue_EventLine &xRhs)
{
    m_uLineHash = xRhs.m_uLineHash;
    m_fDelay = xRhs.m_fDelay;
    m_ucWeight = xRhs.m_ucWeight;
    m_xName = xRhs.m_xName;
}

// match: 0x0118BE90
bool Asura_Dialogue_EventLine::operator==(const Asura_Dialogue_EventLine &xRhs) const
{
    return (m_uLineHash == xRhs.m_uLineHash) && (m_fDelay == xRhs.m_fDelay) && (m_ucWeight == xRhs.m_ucWeight);
}



// match: 0x0118BF30
bool Asura_Dialogue_EventLine::operator!=(const Asura_Dialogue_EventLine &xRhs) const
{
    return !(*this == xRhs);
}

// match: 0x0118BFA0
unsigned int Asura_Dialogue_EventLine::GetLineHash() const
{
    return m_uLineHash;
}

// match: 0x0118BFE0
void Asura_Dialogue_EventLine::SetLineHash(unsigned int uHash)
{
    m_uLineHash = uHash;
}

// match: 0x0118C030
float Asura_Dialogue_EventLine::GetDelay() const
{
    return m_fDelay;
}

// match: 0x0118C070
void Asura_Dialogue_EventLine::SetDelay(float fDelay)
{
    m_fDelay = fDelay;
}

// match: 0x0118C0C0
unsigned char Asura_Dialogue_EventLine::GetWeight() const
{
    return m_ucWeight;
}

// match: 0x0118C100
void Asura_Dialogue_EventLine::SetWeight(unsigned char ucWeight)
{
    m_ucWeight = ucWeight;
}

// match: 0x0118C150
const char *Asura_Dialogue_EventLine::GetName() const
{
    return m_xName.GetString();
}

// match: 0x0118C1B0
bool Asura_Dialogue_EventLine::HasName() const
{
    return !m_xName.IsBlank();
}

// match: 0x0118C210
void Asura_Dialogue_EventLine::SetName(const char *szName)
{
    m_xName = szName;
}














// match: 0x0118C270
Asura_Dialogue_Event::Asura_Dialogue_Event(const char *szName)
    : m_uHashID(Asura_GetHashID(szName)), m_uEventTemplate(0x5C13D641), m_ePlaybackType(ASURA_DPT_CDPLAYERRANDOM)
{
    m_fReplayDelayTime = 0.0f; m_fPlaybackDelayMin = 0.0f; m_fPlaybackDelayMax = 0.0f;
    m_fLastPlayTime = 0.0f; m_iPreviousItem = -1; m_iNextItem = -1;
    m_pxPrimeSearch = NULL;
    m_ucPlayProbability = 100;
    m_ucPriority = 100;
    m_bGlobalEvent = false;
    m_xFilename = "default";
    m_xName = szName;
}
// match: 0x0118C3D0
Asura_Dialogue_Event::~Asura_Dialogue_Event()
{
    for (unsigned int uLine = 0; uLine < GetNumEventLines(); ++uLine) {
        DecrementBufferReferenceCount(uLine);
    }
    delete m_pxPrimeSearch;
}
// match: 0x0118C4A0
int Asura_Dialogue_Event::UpdateNextLineIndexToPlay() const
{
    if (m_ePlaybackType == ASURA_DPT_ALLSEQUENTIAL) {
        return 0;
    }
    int iCurrentLine = m_iNextItem;
    bool bFirstTime = (m_iNextItem == -1 && m_iPreviousItem == -1);
    if (bFirstTime) {
        iCurrentLine = GetFirstTimeLine();
        if (iCurrentLine == -1) {
            return -1;
        }
    }
    if (!IsLineLoadedOrStreamed(iCurrentLine)) {
        iCurrentLine = 0;
        if (!IsLineLoadedOrStreamed(iCurrentLine)) {














            ASURA_ASSERT(false, "Attempting to play dialogue event but the first line is not loaded. (Dynamic load flag code error)");
            return -1;
        }
    }
    DecrementBufferReferenceCount(m_iPreviousItem);
    m_iNextItem = GetNextLineIndexToPlay_Internal();
    IncrementBufferReferenceCount(m_iNextItem);
    m_iPreviousItem = iCurrentLine;
    return iCurrentLine;
}













// match: 0x0118C650
int Asura_Dialogue_Event::GetFirstTimeLine() const
{
    int iLine = 0;
    if (!IsLineLoadedOrStreamed(iLine)) {


        ASURA_ASSERT(false, "Attempting to play dialogue event but the first line is not loaded. (Dynamic load flag code error)");
        iLine = -1;
    }
    return iLine;
}

// match: 0x0118C730
bool Asura_Dialogue_Event::IsLineLoadedOrStreamed(int iEventLine) const
{
    if (iEventLine == -1) {
        return false;
    }
    const Asura_Dialogue_EventLine &xEventLine = GetEventLineByIndex(iEventLine);
    const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(xEventLine.GetLineHash());
    if (pxLine != NULL) {
        const Asura_Dialogue_Line_Template *pxLineTemplate = Asura_Dialogue_Storage::FindLineTemplate(pxLine->GetLineTemplateHash());
        if (pxLineTemplate != NULL && pxLineTemplate->m_bDynamicLoad) {
            Asura_Audio_Buffer *pxBuffer = Asura_Audio_System::GetAudioBuffer(pxLine->GetSoundHash());
            if (pxBuffer != NULL) {
                return pxBuffer->IsLoaded();
            }
        }
    }
    return true;
}











// match: 0x0118C8B0
void Asura_Dialogue_Event::IncrementBufferReferenceCount(int iEventLine) const
{
    if (iEventLine == -1) {
        return;
    }
    const Asura_Dialogue_EventLine &xEventLine = GetEventLineByIndex(iEventLine);
    const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(xEventLine.GetLineHash());
    if (pxLine != NULL) {
        const Asura_Dialogue_Line_Template *pxLineTemplate = Asura_Dialogue_Storage::FindLineTemplate(pxLine->GetLineTemplateHash());
        if (pxLineTemplate != NULL && pxLineTemplate->m_bDynamicLoad) {
            Asura_Audio_Buffer *pxBuffer = Asura_Audio_System::GetAudioBuffer(pxLine->GetSoundHash());
            if (pxBuffer != NULL) {
                if (pxBuffer->IsFlaggedForDynamicLoad()) {
                    pxBuffer->IncrementReferenceCount();
                }
            }
        }
    }
}












// match: 0x0118C9A0
void Asura_Dialogue_Event::DecrementBufferReferenceCount(int iEventLine) const
{
    if (iEventLine == -1) {
        return;
    }
    const Asura_Dialogue_EventLine &xEventLine = GetEventLineByIndex(iEventLine);
    const Asura_Dialogue_Line *pxLine = Asura_Dialogue_Storage::FindLine(xEventLine.GetLineHash());
    if (pxLine != NULL) {
        const Asura_Dialogue_Line_Template *pxLineTemplate = Asura_Dialogue_Storage::FindLineTemplate(pxLine->GetLineTemplateHash());
        if (pxLineTemplate != NULL && pxLineTemplate->m_bDynamicLoad) {
            Asura_Audio_Buffer *pxBuffer = Asura_Audio_System::GetAudioBuffer(pxLine->GetSoundHash());
            if (pxBuffer != NULL) {
                if (pxBuffer->IsFlaggedForDynamicLoad()) {
                    pxBuffer->DecrementReferenceCount();
                }
            }
        }
    }
}











// match: 0x0118CA90
// stop: 100% byte-identical (0 bytes differ); internal ucIgnore scope numbering across 4 asserts differs (relocation CRC 0x4494A706 vs 0xD4E8CA48)
int Asura_Dialogue_Event::GetNextLineIndexToPlay_Internal() const
{
    const unsigned int uNumLines = m_xLines.Size();




    ASURA_ASSERTF(uNumLines, "No items to play in dialogue event %s", m_xName.GetString());
    if (uNumLines == 0) {
        return -1;
    }
    switch (m_ePlaybackType) {
        case ASURA_DPT_ALLSEQUENTIAL:
            return 0;
        case ASURA_DPT_ONEBYONE:
            return (m_iPreviousItem + 1) % uNumLines;
        case ASURA_DPT_RANDOM: {
            unsigned int uTotalWeight = 0;
            for (unsigned int i = 0; i < uNumLines; ++i) {
                uTotalWeight += m_xLines[i].GetWeight();
            }
            if (uTotalWeight == 0) {
                return Asura_Random::GetIntU(0, uNumLines - 1);
            } else {
                int iRandom = Asura_Random::GetIntU(0, uTotalWeight - 1);
                for (unsigned int i = 0; i < uNumLines; ++i) {
                    iRandom -= m_xLines[i].GetWeight();
                    if (iRandom < 0) {
                        return i;
                    }
                }




























                ASURA_ASSERT(false, "Error picking random playable");
                return 0;
            }
        }
        case ASURA_DPT_CDPLAYERRANDOM:


            ASURA_ASSERT(m_pxPrimeSearch, "no object to choose cdplayer-style random item");
            if (uNumLines == 1) {
                return 0;
            } else {
                if (m_pxPrimeSearch->Done()) {
                    m_pxPrimeSearch->Regenerate();
                }
                return m_pxPrimeSearch->GetNext();
            }
    }








    ASURA_ASSERT(false, "function not valid for this playback type");
    return 0;
}


// match: 0x0118CE50
unsigned int Asura_Dialogue_Event::GetNumEventLines() const
{
    return m_xLines.Size();
}

// match: 0x0118CEB0
void Asura_Dialogue_Event::ResetInGameState()
{
    m_iPreviousItem = -1;
    m_fLastPlayTime = 0.0f;
}

// match: 0x0118CF10
bool Asura_Dialogue_Event::CheckPlayProbability() const
{
    return (m_ucPlayProbability == 100) ? true : (Asura_Random::GetInt(1, 100) <= m_ucPlayProbability);
}

// match: 0x0118CFB0
void Asura_Dialogue_Event::UpdateLastPlayedTime() const
{
    m_fLastPlayTime = Asura_Timers::GetLocalScaledTime();
}

// match: 0x0118D010
bool Asura_Dialogue_Event::CheckReplayDelayTime() const
{
    return (Asura_Timers::GetLocalScaledTime() - m_fLastPlayTime) >= m_fReplayDelayTime;
}



// match: 0x0118D0A0
const char *Asura_Dialogue_Event::GetFilename() const
{
    return m_xFilename.GetString();
}

// match: 0x0118D0F0
const char *Asura_Dialogue_Event::GetName() const
{
    return m_xName.GetString();
}

































































































































































// match: 0x0118D150
const Asura_Dialogue_EventLine &Asura_Dialogue_Event::GetEventLineByIndex(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < m_xLines.Size(), "invalid event line index");
    return m_xLines[uIndex];
}
// match: 0x0118D220
const Asura_Dialogue_EventLine *Asura_Dialogue_Event::GetEventLinePointerByIndex(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < m_xLines.Size(), "invalid event line index");
    return &m_xLines[uIndex];
}
















// match: 0x0118D2F0
Asura_Dialogue_Line::Asura_Dialogue_Line(const char *szName)
    : m_xCharacterID(0)
    , m_wszText(NULL)
    , m_uSoundHash(0)
    , m_uFaceAnimationHash(0)
    , m_uAnimation(0)
    , m_fSoundLength(0.0f)
    , m_bAlwaysShowSubtitle(false)
    , m_xCharacterName("none")
    , m_wszLipSyncText(NULL)
    , m_xTemplateName("default")
    , m_xName(szName)
    , m_uLineTemplate(0x5C13D641)
{
    Asura_String xTemp("sounds/dialogue/english/");
    xTemp += szName;
    xTemp += ".wav";
    m_uSoundHash = Asura_GetHashID(xTemp.GetString());
    m_uHashID = Asura_GetHashID(szName);
}






// match: 0x0118D4C0
Asura_Dialogue_Line::~Asura_Dialogue_Line()
{
    Asura_Dialogue_System::RemoveCurrentDialogueLine(this);
    if (m_wszLipSyncText != NULL) {
        delete[] m_wszLipSyncText;
    }
    if (m_xLocalisedText.Size()) {
        for (unsigned int i = 0; i < m_xLocalisedText.Size(); ++i) {
            delete[] m_xLocalisedText[i].m_wszText;
        }
    } else {
        delete[] m_wszText;
    }
}















































































































































































// match: 0x0118D630
Asura_Dialogue_Event_Template::Asura_Dialogue_Event_Template(const char *szName)
    : m_fGain(1.0f)
    , m_fInnerRange(5.0f)
    , m_fOuterRange(30.0f)
    , m_fMinGain(0.0f)
    , m_uFlags(0)
    , m_uMixerPreset(0)
    , m_uDSPChain(0)
    , m_uIntroSoundEvent(0)
    , m_uDuringSoundEvent(0)
    , m_uOutroSoundEvent(0)
    , m_xName(szName)
    , m_xMixingChannelName("Speech")
    , m_pxMixingChannel(NULL)
    , m_uMixerHash(0)
{
    m_uHashID = Asura_GetHashID(szName);
    m_uFlags |= 8;
    m_uFlags |= 16;
    m_uFlags |= 32;
}






// match: 0x0118D7B0
Asura_Dialogue_Event_Template::~Asura_Dialogue_Event_Template()
{
}

// match: 0x0118D810
const Asura_Sound_Mixer_Channel *Asura_Dialogue_Event_Template::GetMixerChannel() const
{
    if (m_pxMixingChannel != NULL)
        return m_pxMixingChannel;
    if (m_uMixerHash != 0) {
        m_pxMixingChannel = Asura_Sound_Mixer_System::FindChannel(m_uMixerHash);
        if (m_pxMixingChannel == NULL) {




            ASURA_ASSERTF(m_pxMixingChannel, "Failed to get mixer %s for dialogue template %s", m_xMixingChannelName.GetString(), m_xName.GetString());
            m_uMixerHash = 0;
        }
    }
    return m_pxMixingChannel;
}





















// match: 0x0118D960
Asura_Dialogue_Line_Template::Asura_Dialogue_Line_Template(const char *szName)
    : m_bStreamed(false)
    , m_bDynamicLoad(false)
    , m_xName(szName)
    , m_usCompressionQualityPS3(2)
    , m_usCompressionQuality360(2)
    , m_usCompressionQualityPC(2)
{
    m_uHashID = Asura_GetHashID(szName);
}




// match: 0x0118DA20
Asura_Dialogue_Line_Template::~Asura_Dialogue_Line_Template()
{
}




// match: 0x0118DA80
Asura_Dialogue_CharacterMappingList::Asura_Dialogue_CharacterMappingList(const Asura_Dialogue_CharacterMappingList *pxCopy)
{
    m_xMappings.SetSize(pxCopy->m_xMappings.Size());
    for (unsigned int uEntry = 0; uEntry < pxCopy->m_xMappings.Size(); ++uEntry) {
        m_xMappings[uEntry] = pxCopy->m_xMappings[uEntry];
    }
}


// match: 0x0118DB40
Asura_Dialogue_CharacterMappingList &Asura_Dialogue_CharacterMappingList::operator=(const Asura_Dialogue_CharacterMappingList &xRHS)
{
    if (this != &xRHS) {
        m_xMappings.SetSize(xRHS.m_xMappings.Size());
        for (unsigned int uEntry = 0; uEntry < xRHS.m_xMappings.Size(); ++uEntry) {
            m_xMappings[uEntry] = xRHS.m_xMappings[uEntry];
        }
    }
    return *this;
}




// match: 0x0118DC00
bool Asura_Dialogue_CharacterMappingList::SharesGUID(const Asura_Dialogue_CharacterMappingList *pxOtherMapping) const
{
    for (unsigned int uEntry = 0; uEntry < m_xMappings.Size(); ++uEntry) {
        if (pxOtherMapping->UsesGUID(m_xMappings[uEntry].m_uCharacterGuid)) {
            return true;
        }
    }
    return false;
}


// match: 0x0118DCA0
bool Asura_Dialogue_CharacterMappingList::UsesGUID(const unsigned int xGUID) const
{
    for (unsigned int uEntry = 0; uEntry < m_xMappings.Size(); ++uEntry) {
        if (m_xMappings[uEntry].m_uCharacterGuid == xGUID) {
            return true;
        }
    }
    return false;
}


// match: 0x0118DD40
unsigned int Asura_Dialogue_CharacterMappingList::GetGuidForCharacter(unsigned int uCharacter) const
{
    for (unsigned int uEntry = 0; uEntry < m_xMappings.Size(); ++uEntry) {
        if (m_xMappings[uEntry].m_uCharacterHashID == uCharacter) {
            return m_xMappings[uEntry].m_uCharacterGuid;
        }
    }
    return ASURA_GUID_UNREGISTERED;
}



// match: 0x0118DDF0
void Asura_Dialogue_CharacterMappingList::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<unsigned int>(0);
    xStream << m_xMappings.Size();
    for (unsigned int uEntry = 0; uEntry < m_xMappings.Size(); ++uEntry) {
        xStream << m_xMappings[uEntry].m_uCharacterHashID;
        xStream << m_xMappings[uEntry].m_uCharacterGuid;
    }
}



// match: 0x0118DEC0
bool Asura_Dialogue_CharacterMappingList::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion != 0) {
        return false;
    }
    unsigned int uNumMappings;
    xStream >> uNumMappings;
    m_xMappings.SetSize(uNumMappings);
    for (unsigned int uEntry = 0; uEntry < m_xMappings.Size(); ++uEntry) {
        xStream >> m_xMappings[uEntry].m_uCharacterHashID;
        xStream >> m_xMappings[uEntry].m_uCharacterGuid;
    }
    return true;
}








// match: 0x0118E000
bool Asura_Dialogue_CharacterMappingList::MappingExists(unsigned int uCharacter) const
{
    for (unsigned int uEntry = 0; uEntry < m_xMappings.Size(); ++uEntry) {
        if (m_xMappings[uEntry].m_uCharacterHashID == uCharacter) {
            return true;
        }
    }
    return false;
}
