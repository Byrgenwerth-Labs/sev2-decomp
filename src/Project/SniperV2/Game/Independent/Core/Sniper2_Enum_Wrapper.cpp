#include "Core/Asura_Enum_Wrapper.h"
#include "Core/Asura_String.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Vision.h"
#include "Knowledge/Sniper2_Knowledge.h"






















// data: 0x01A33C40
static float dbg_fOverLoadTimeout = 3.0f;
// match: 0x014ED620
bool Asura_Enum_Wrapper::Project_GetValueString(Asura_String &xString)
{
    if (m_uTypeHashID == 0xD36B84F3)
    {
        if (m_iValue < 4)
        {
            xString = s_aszSniper2AIAlertStateStrings[m_iValue];
        }
        else
        {
            xString = "unhandled value";
        }

        return true;
    }

    if (m_uTypeHashID == 0x570A73FA)
    {
        if (m_iValue < 22)
        {
            xString = s_aszSniper2AIDialogueTypeStrings[m_iValue];
        }
        else
        {
            xString = "Unhandled Value";
        }

        return true;
    }

    if (m_uTypeHashID == 0x0A0CF503)
    {
        if (m_iValue < 2)
        {
            xString = s_aszSniper2RouteTypeStringsStrings[m_iValue];
        }
        else
        {
            xString = "unhandled value";
        }

        return true;
    }

    if (m_uTypeHashID == 0xE30ED2C5)
    {
        xString = Sniper2_Sense_Hearing::GetTypeString(m_iValue);
        return true;
    }

    if (m_uTypeHashID == 0xB2256636)
    {
        xString = Sniper2_Sense_Vision::GetTypeString(m_iValue);
        return true;
    }

    if (m_uTypeHashID == 0x022DF815)
    {
        xString = Sniper2_Knowledge::GetStateString(m_iValue);
        return true;
    }

    if (m_uTypeHashID == 0x828A3CF7)
    {
        if (m_iValue < 2)
        {
            xString = s_aszSniper2AITouchTypeStrings[m_iValue];
        }
        else
        {
            xString = "unhandled value";
        }

        return true;
    }

    if (m_uTypeHashID == 0x3E341F83)
    {
        xString = Sniper2_ServerEntity_Actor::GetStanceTypeString(m_iValue);
        return true;
    }
    if (m_uTypeHashID == 0x7F4F7204)
    {
        if (m_iValue < 4)
        {
            xString = s_aszSniper2PosMovementOffsetOperationStrings[m_iValue];
        }
        else
        {
            xString = "unhandled value";
        }

        return true;
    }

    if (m_uTypeHashID == 0xEB47FC16)
    {
        if (m_iValue < 4)
        {
            xString = s_aszSniper2OriMovementOffsetOperationStrings[m_iValue];
        }
        else
        {
            xString = "unhandled value";
        }

        return true;
    }

    if (m_uTypeHashID == 0x5A30839D)
    {
        if (m_iValue < 11)
        {
            xString = s_aszSniper2MovementStateStrings[m_iValue];
        }
        else
        {
            xString = "unhandled value";
        }

        return true;
    }

    if (m_uTypeHashID == 0x5A2EBF53)
    {
        if (m_iValue < 4)
        {
            xString = s_aszSniper2MovementSpeedStrings[m_iValue];
        }
        else
        {
            xString = "unhandled value";
        }

        return true;
    }

    if (m_uTypeHashID == 0x443025F7)
    {
        if (m_iValue < 5)
        {
            xString = s_aszSniper2SquadRoleStrings[m_iValue];
        }
        else
        {
            xString = "unhandled value";
        }

        return true;
    }

    if (m_uTypeHashID == 0xE03CC082)
    {
        if (m_iValue < 4)
        {
            xString = s_aszSniper2AIWeaponTypeStrings[m_iValue];
        }
        else
        {
            xString = "unhandled value";
        }

        return true;
    }

    return false;
}

// match: 0x014EDAD0
void Asura_Enum_Wrapper::Project_EnumerateStringTypePairs(Asura_Enum_Wrapper::TypeEnumerator &xEnumerator)
{
    xEnumerator.Enumerate(0xD36B84F3, s_szSniper2AIAlertStateDescription);
    xEnumerator.Enumerate(0x0A0CF503, s_szSniper2AIRouteTypeDescription);
    xEnumerator.Enumerate(0x022DF815, "Sniper2 AI Knowledge State");
    xEnumerator.Enumerate(0xE30ED2C5, "Sniper2 AI Sound Type");
    xEnumerator.Enumerate(0xB2256636, "Sniper2 AI Vision Type");
    xEnumerator.Enumerate(0x828A3CF7, s_szSniper2AITouchTypeDescription);
    xEnumerator.Enumerate(0x3E341F83, "Sniper2 Actor Stance Type");
    xEnumerator.Enumerate(0x443025F7, "Sniper2 Squad Role");
    xEnumerator.Enumerate(0xE03CC082, s_szSniper2AIWeaponTypeDescription);

    xEnumerator.Enumerate(0x7F4F7204, s_szSniper2PosMovementOffsetOperationDescription);
    xEnumerator.Enumerate(0xEB47FC16, s_szSniper2OriMovementOffsetOperationDescription);
    xEnumerator.Enumerate(0x5A30839D, s_szSniper2MovementStateDescription);
    xEnumerator.Enumerate(0x5A2EBF53, s_szSniper2MovementSpeedDescription);

    xEnumerator.Enumerate(0x570A73FA, s_szSniper2AIDialogueTypeDescription);
}
// match: 0x014EDF50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Enum_Wrapper::Project_EnumerateStringValuePairs(const unsigned int uTypeHashID, Asura_Enum_Wrapper::ValueEnumerator &xEnumerator) {
    if (uTypeHashID == 0x570A73FA)
    {
        for (int i = 0; i < 22; i++)
        {
            xEnumerator.Enumerate(i, s_aszSniper2AIDialogueTypeStrings[i]);
        }

        return true;
    }

    if (uTypeHashID == 0xD36B84F3)
    {
        for (int i = 0; i < 4; i++)
        {
            xEnumerator.Enumerate(i, s_aszSniper2AIAlertStateStrings[i]);
        }

        return true;
    }

    if (uTypeHashID == 0x0A0CF503)
    {
        for (int i = 0; i < 2; i++)
        {
            xEnumerator.Enumerate(i, s_aszSniper2RouteTypeStringsStrings[i]);
        }

        return true;
    }

    if (uTypeHashID == 0xE30ED2C5)
    {
        for (int i = 0; i < 5; i++)
        {
            xEnumerator.Enumerate(i, Sniper2_Sense_Hearing::GetTypeString(i));
        }

        int iLastProjectSoundType = SNIPER2_SOUND_TYPE_MAX;
        for (int j = SNIPER2_SOUND_TYPE_LOUD_FOOTSTEP; j < iLastProjectSoundType; j++)
        {
            xEnumerator.Enumerate(j, Sniper2_Sense_Hearing::GetTypeString(j));
        }
        return true;
    }

    if (uTypeHashID == 0xB2256636)
    {
        for (int i = 0; i < 4; i++)
        {
            xEnumerator.Enumerate(i, Sniper2_Sense_Vision::GetTypeString(i));
        }
        return true;
    }

    if (uTypeHashID == 0x022DF815)
    {
        for (int i = 0; i < 4; i++)
        {
            xEnumerator.Enumerate(i, Sniper2_Knowledge::GetStateString(i));
        }
        return true;
    }

    if (uTypeHashID == 0x828A3CF7)
    {
        for (int i = 0; i < 2; i++)
        {
            xEnumerator.Enumerate(i, s_aszSniper2AITouchTypeStrings[i]);
        }
        return true;
    }

    if (uTypeHashID == 0x3E341F83)
    {
        for (int i = 0; i < 4; i++)
        {
            xEnumerator.Enumerate(i, Sniper2_ServerEntity_Actor::GetStanceTypeString(i));
        }
        return true;
    }

    if (uTypeHashID == 0x7F4F7204)
    {
        for (int i = 0; i < 4; i++)
        {
            xEnumerator.Enumerate(i, s_aszSniper2PosMovementOffsetOperationStrings[i]);
        }
        return true;
    }

    if (uTypeHashID == 0xEB47FC16)
    {
        for (int i = 0; i < 4; i++)
        {
            xEnumerator.Enumerate(i, s_aszSniper2OriMovementOffsetOperationStrings[i]);
        }
        return true;
    }

    if (uTypeHashID == 0x5A30839D)
    {
        for (int i = 0; i < 11; i++)
        {
            xEnumerator.Enumerate(i, s_aszSniper2MovementStateStrings[i]);
        }
        return true;
    }

    if (uTypeHashID == 0x5A2EBF53)
    {
        for (int i = 0; i < 4; i++)
        {
            xEnumerator.Enumerate(i, s_aszSniper2MovementSpeedStrings[i]);
        }
        return true;
    }

    if (uTypeHashID == 0x443025F7)
    {
        for (int i = 0; i < 5; i++)
        {
            xEnumerator.Enumerate(i, s_aszSniper2SquadRoleStrings[i]);
        }
        return true;
    }

    if (uTypeHashID == 0xE03CC082)
    {
        for (int i = 0; i < 4; i++)
        {
            xEnumerator.Enumerate(i, s_aszSniper2AIWeaponTypeStrings[i]);
        }
        return true;
    }

    return false;
}
