#include "Sniper2_Moves.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"

































// match: 0x015BC7D0
Sniper2_Move_MantleOn::Sniper2_Move_MantleOn(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_MANTLEON;
}
// match: 0x015BC990
bool Sniper2_Move_MantleOn::Start(const Asura_Msg_Move *pxStartMsg)
{
    return PARENT::Start(pxStartMsg, false);
}
// match: 0x015BC9F0
void Sniper2_Move_MantleOn::Finish()
{
    PARENT::Finish();
}
