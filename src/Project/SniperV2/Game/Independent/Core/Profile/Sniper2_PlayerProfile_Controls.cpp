#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Profile/Sniper2_PlayerProfile_Controls.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Sniper2_Game_Core.h"
#include "Network/Sniper2_Player.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"















// match: 0x015096B0
// Sniper2_ControlsSettings::Sniper2_ControlsSettings
Sniper2_ControlsSettings::Sniper2_ControlsSettings()
{
}
// match: 0x015096F0
void Sniper2_ControlsSettings::SetLocalToDefaults()
{
    m_eControlLayout = CONTROL_LAYOUT_A;
    m_bInvertYAxis = false;

    ResetSensitivity();

    Platform_SetLocalToDefaults();
}
// match: 0x01509760
void Sniper2_ControlsSettings::ResetSensitivity()
{
    m_fXAxisSensitivity = GetDefaultXSensitivity();
    m_fYAxisSensitivity = GetDefaultYSensitivity();
}
// match: 0x01509870
void Sniper2_ControlsSettings::AddConsoleCommands()
{

}
// match: 0x015098B0
void Sniper2_ControlsSettings::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    switch (iVersion) {
    case 3:
        {
            int iControlLayout;

            xStream >> iControlLayout;
            m_eControlLayout = static_cast<CONTROL_LAYOUT>(iControlLayout);
            xStream >> m_bInvertYAxis;
            xStream >> m_fXAxisSensitivity;
            xStream >> m_fYAxisSensitivity;

            if ((m_fXAxisSensitivity < GetMinXSensitivity()) || (m_fXAxisSensitivity > GetMaxXSensitivity()))

            {
                m_fXAxisSensitivity = GetDefaultXSensitivity();
            }

            if ((m_fYAxisSensitivity < GetMinYSensitivity()) || (m_fYAxisSensitivity > GetMaxYSensitivity()))

            {
                m_fYAxisSensitivity = GetDefaultYSensitivity();
            }

            break;
        }
    case 2:
        {
            int iControlLayout;
            xStream >> iControlLayout;
            m_eControlLayout = static_cast<CONTROL_LAYOUT>(iControlLayout);
            xStream >> m_bInvertYAxis;
            xStream >> m_fXAxisSensitivity;
            xStream >> m_fYAxisSensitivity;

            ResetSensitivity();

            break;
        }
    case 1:
        {
            int iControlLayout;
            xStream >> iControlLayout;
            m_eControlLayout = static_cast<CONTROL_LAYOUT>(iControlLayout);
            xStream >> m_bInvertYAxis;
            xStream >> m_fXAxisSensitivity;

            ResetSensitivity();

            break;
        }
    default:
        {

            ASURA_ASSERT((iVersion <= CURRENT_CHUNK_VERSION) && (iVersion > INVALID_CHUNK_VERSION), "Unhandled Game General Settings Cloud Version.");
        }
        break;
    }
}
// match: 0x01509D20
void Sniper2_ControlsSettings::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << CURRENT_CHUNK_VERSION;

    xStream << m_eControlLayout;
    xStream << m_bInvertYAxis;
    xStream << m_fXAxisSensitivity;
    xStream << m_fYAxisSensitivity;
}
// match: 0x01509DD0
void Sniper2_ControlsSettings::ApplySettings()
{
    if (Sniper2_Game_Core::GetPlayer() && Sniper2_Game_Core::GetPlayer()->GetInputHandler()) {

        Sniper2_Game_Core::GetPlayer()->GetInputHandler()->ResetControlMappings();
    }
}
