#pragma once

#include "Sound/Asura_ReverbVolume.h"



























class Asura_ReverbVolume_Handler {
public:
    Asura_ReverbVolume_Handler();
    ~Asura_ReverbVolume_Handler();
    void Initialise();
    void Reset();
    void Shutdown();
    const Asura_ReverbVolume *GetReverbVolumeFromPosition(const Asura_Vector_3 &);
    unsigned int GetZoneHashID() const;
    void SetZoneHashID(unsigned int);
    // match: 0x00C56590
    // Asura_ReverbVolume_Handler::GetReverbVolumeController
    Asura_ReverbVolume_Controller *GetReverbVolumeController() { return m_pxReverbVolumeController; }

protected:
    unsigned int m_uZoneHashID;
    Asura_ReverbVolume_Controller *m_pxReverbVolumeController;
};






class Asura_ReverbVolume_System {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void Update();
    // match: 0x00C56540
    // Asura_ReverbVolume_System::GetReverbVolumeController
    static Asura_ReverbVolume_Controller *GetReverbVolumeController() { return GetCurrentHandler().GetReverbVolumeController(); }













    // match: 0x00C565D0
    // Asura_ReverbVolume_System::GetCurrentHandler
    static Asura_ReverbVolume_Handler &GetCurrentHandler() { return s_xHandler; }

protected:
    static Asura_ReverbVolume_Handler s_xHandler;
};
