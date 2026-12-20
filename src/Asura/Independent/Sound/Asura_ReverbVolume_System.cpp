#include "Sound/Asura_ReverbVolume_System.h"
#include "Sound/Asura_Audio_System.h"

















// match: 0x011B2510
// Asura_ReverbVolume_Handler::Asura_ReverbVolume_Handler
Asura_ReverbVolume_Handler::Asura_ReverbVolume_Handler()
    : m_uZoneHashID(0)
{
}

// match: 0x011B2560
// Asura_ReverbVolume_Handler::~Asura_ReverbVolume_Handler()
Asura_ReverbVolume_Handler::~Asura_ReverbVolume_Handler()
{
}



// match: 0x011B25A0
// Asura_ReverbVolume_Handler::Initialise
void Asura_ReverbVolume_Handler::Initialise()
{
    m_pxReverbVolumeController = new Asura_ReverbVolume_Controller;
}
// match: 0x011B27F0
void Asura_ReverbVolume_Handler::Shutdown()
{
    delete m_pxReverbVolumeController;
    m_pxReverbVolumeController = NULL;
}
// match: 0x011B28B0
void Asura_ReverbVolume_Handler::Reset()
{
    if (m_pxReverbVolumeController) {
        m_pxReverbVolumeController->Reset();
    }
}


// match: 0x011B2910
const Asura_ReverbVolume *Asura_ReverbVolume_Handler::GetReverbVolumeFromPosition(const Asura_Vector_3 &xPosition)
{
    ASURA_ASSERT(m_pxReverbVolumeController, "");
    return static_cast<const Asura_ReverbVolume *>(m_pxReverbVolumeController->GetZoneFromPosition(xPosition));
}

// data: 0x01BE9884
Asura_ReverbVolume_Handler Asura_ReverbVolume_System::s_xHandler;





// match: 0x011B29D0
// Asura_ReverbVolume_System::Initialise
void Asura_ReverbVolume_System::Initialise()
{
    s_xHandler.Initialise();
}

// match: 0x011B2A20
// Asura_ReverbVolume_System::Shutdown
void Asura_ReverbVolume_System::Shutdown()
{
    Asura_ReverbVolume_Handler &xHandler = GetCurrentHandler();
    xHandler.Shutdown();
}

// match: 0x011B2A80
// Asura_ReverbVolume_System::Reset
void Asura_ReverbVolume_System::Reset()
{
    s_xHandler.Reset();
}


















































// match: 0x011B2AD0
// Asura_ReverbVolume_System::Update
void Asura_ReverbVolume_System::Update()
{
    Asura_Vector_3 xListenerPos;
    Asura_Audio_System::GetListenerPosition(&xListenerPos, NULL, 0);

    const Asura_ReverbVolume *pxReverbVolume = GetCurrentHandler().GetReverbVolumeFromPosition(xListenerPos);
    if (pxReverbVolume) {
        unsigned int uReverbType = pxReverbVolume->GetReverbType();
        float fReverbAmount = pxReverbVolume->GetReverbAmount();

        Asura_Audio_System::SetCurrentReverb(uReverbType, fReverbAmount);
    }
}
