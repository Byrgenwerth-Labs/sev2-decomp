#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
































// match: 0x015B7A10
Sniper2_Move_ClimbUp::Sniper2_Move_ClimbUp(Asura_Movement_System &xParentSystem)
    : PARENT(xParentSystem, GetStaticHash())
{
    m_eMoveType = Sniper2_Actor_MoveTestsHandler::SNIPER2_CLIMB_UP;
}
// match: 0x015B7BD0
bool Sniper2_Move_ClimbUp::Start(const Asura_Msg_Move *pxStartMsg)
{
    return PARENT::Start(pxStartMsg, false);
}
// match: 0x015B7C30
void Sniper2_Move_ClimbUp::Finish()
{
    PARENT::Finish();
}
