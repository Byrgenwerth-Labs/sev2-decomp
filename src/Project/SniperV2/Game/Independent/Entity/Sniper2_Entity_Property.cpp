#include "Entity/Sniper2_Entity_Property.h"
#include "Core/Asura_Any_Type.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Core/Sniper2_Game_Core.h"
#include "Network/Sniper2_Player.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"



























// match: 0x0150F290
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Property_Interface::EnumerateProperties(const unsigned int uGuid, Asura_Ent_Prop_Enumerator &xEnumerator)
{
    switch (uGuid) {
    case 1000:
    case 1001:
    case 1002:
    case 1003:
    {

        Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = Sniper2_ServerEntity_PlayerInfo::FindEntity(uGuid);
        if (pxPlayerInfo != NULL) {

            pxPlayerInfo->EnumerateProperties(xEnumerator);
        }










        break;
    }


    case 0:
        xEnumerator.Enumerate(0x966A02E1, 0, 3u, 1u, "AI THREAT STATE", "The AI Threat state");


        xEnumerator.Enumerate(0xF32D60E1, false, 3u, 1u, "IS THE PLAYER DEAD", "The players condition");








    }
}


// match: 0x0150F4C0
bool Sniper2_GetEntityProperty(const unsigned int uEntityGuid, const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData)
{
    if (uEntityGuid == 0) {

        switch (uProperty) {
        case 0x966A02E1:
        {

            Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();

            if (pxPlayer != NULL) {

                xOutputValue = static_cast<int>(pxPlayer->GetGeneralAIThreatState());
                return true;
            }
            return false;
        }
        case 0xF32D60E1:
        {
            Sniper2_Player *pxPlayer = Sniper2_Game_Core::GetPlayer();
            if (pxPlayer != NULL) {

                Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(pxPlayer->GetPuppetGuid());

                if (pxClient != NULL) {

                    xOutputValue = pxClient->IsDead();
                    return true;
                }
            }
            return false;
        }
        }
        return false;
    }

    return false;
}
