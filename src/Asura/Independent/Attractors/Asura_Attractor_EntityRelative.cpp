#include "Attractors/Asura_Attractor_EntityRelative.h"
#include "Core/Asura_Timers.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Network/Asura_Network.h"
#include "Animation/Asura_Hierarchy.h"













// match: 0x013B3C10
Asura_Attractor_EntityRelative::Asura_Attractor_EntityRelative()
{
    m_uFrameStamp = 0xFFFFFFFF;
    m_bPositionValid = false;
}
// match: 0x013B3D80
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Attractor_EntityRelative::UpdatePosition()
{
    unsigned int uFrame = Asura_Timers::GetFrameNumber();
    if (uFrame == m_uFrameStamp) {

        return m_bPositionValid;
    }

    m_bPositionValid = false;
    m_uFrameStamp = uFrame;



    if (Asura_Network::IsServer()) {

        Asura_ServerEntity_PhysicalObject *pxEntity = Asura_ServerEntity_PhysicalObject::FindEntity(m_uParentGuid);

        if (pxEntity != NULL) {

            GetNode(0)->SetPosition((m_axRelativePosition[0] * pxEntity->GetOrientation()) + pxEntity->GetPosition());
            GetNode(1)->SetPosition((m_axRelativePosition[1] * pxEntity->GetOrientation()) + pxEntity->GetPosition());
            m_bPositionValid = true;
        }
    } else if (Asura_Network::IsClient()) {

        Asura_ClientEntity_PhysicalObject *pxEntity = Asura_ClientEntity_PhysicalObject::FindEntity(m_uParentGuid);

        if (pxEntity != NULL) {

            GetNode(0)->SetPosition((m_axRelativePosition[0] * pxEntity->GetCurrentOrientation()) + pxEntity->GetCurrentPosition());
            GetNode(1)->SetPosition((m_axRelativePosition[1] * pxEntity->GetCurrentOrientation()) + pxEntity->GetCurrentPosition());
            m_bPositionValid = true;
        }
    }


    return m_bPositionValid;
}


// match: 0x013B4070
void Asura_Attractor_EntityRelative::GetNormal(Asura_Vector_3 &xNormal) const
{
    Asura_Attractor_Compiled::GetNormal(xNormal);

    if (Asura_Network::IsServer()) {

        const Asura_ServerEntity_PhysicalObject *pxEntity = Asura_ServerEntity_PhysicalObject::FindEntity(m_uParentGuid);

        if (pxEntity != NULL) {

            xNormal = xNormal * pxEntity->GetOrientation();
        }
    } else if (Asura_Network::IsClient()) {

        const Asura_ClientEntity_PhysicalObject *pxEntity = Asura_ClientEntity_PhysicalObject::FindEntity(m_uParentGuid);

        if (pxEntity != NULL) {

            xNormal = xNormal * pxEntity->GetCurrentOrientation();
        }
    }
}
