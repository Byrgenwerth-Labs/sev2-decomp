#include "Axon_Behaviour_BTD_Base.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






















// match: 0x01842A90
void Axon_Behaviour_BTD_Base::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_Base::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION)
    { // RULE-EXCEPTION: R17, compiled-out block of the current version: the $LN labels count it, the lines 39..41 leave its gap and the CRC is exact only with it
    }
}
// match: 0x01842BC0
void Axon_Behaviour_BTD_Base::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x01842C30
Axon_Behaviour::CanRunResult Axon_Behaviour_BTD_Base::CanRun()
{
    Axon_Behaviour::CanRunResult eResult = PARENT::CanRun();
    if (eResult != KEEP_EVALUATING) { return eResult; }

    Axon_Behaviour *pxChild = GetChild();
    if (pxChild)
    {
        eResult = pxChild->CanRun();
    }

    return eResult;
}
// match: 0x01842CD0
bool Axon_Behaviour_BTD_Base::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_BASE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
