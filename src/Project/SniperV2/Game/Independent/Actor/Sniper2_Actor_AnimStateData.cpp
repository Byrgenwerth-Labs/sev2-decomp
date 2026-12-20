#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PlatformMaths.h"
















// data: 0x01E67A9C
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_NonDirectional> g_xAsura_AbstractClassFactory_Registration25; // dynamic initializer 0x018F1AD0
// data: 0x01E67AA0
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Idle> g_xAsura_AbstractClassFactory_Registration26; // dynamic initializer 0x018F1B30
// data: 0x01E67AA4
static Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Directional> g_xAsura_AbstractClassFactory_Registration27; // dynamic initializer 0x018F1B90

// data: 0x01A044C0
static const char *const g_aszState[11] = {
    "Stand",
    "Crouch",
    "Prone",
    "Cover",
    "Cover.FaceLeft",
    "Cover.FaceRight",
    "Incapacitated",
    "Patrol",
    "CarryingBody",
    "BeingCarried",
    "CrouchHigh",
};

// data: 0x01A044EC
static const char *const g_szMove = "Move";

// data: 0x01A044F0
static const char *const g_aszSpeed[4] = {
    "Idle",
    "Slow",
    "Medium",
    "Fast",
};

// data: 0x01A390E8
static const char *g_aszAiming[4] = {
    "Aim",
    "Cook",
    "AimLow",
    "Neutral",
};

// data: 0x01A04500
static const char *const g_szInvalid = "Invalid State";

#define SAFE_STRCAT(szDst, szSrc, uSize) \
    { if (Asura_StringUtil::GetLength(szDst) + Asura_StringUtil::GetLength(szSrc) + 1 <= uSize) \
    { strcat(szDst, szSrc); } \
    else { \
        *szDst = '\0'; \
        return false; \
    } }

















































































// data: 0x01E67AA8
Asura_TemplateHashTree<Sniper2_Actor_AnimWeaponStateData> Sniper2_Actor_AnimWeaponStateData::s_xHashTree; // dynamic initializer 0x018F1BF0

























// match: 0x016E4C40
// Sniper2_Actor_AnimWeaponStateData::Sniper2_Actor_AnimWeaponStateData
Sniper2_Actor_AnimWeaponStateData::Sniper2_Actor_AnimWeaponStateData()
{
    for (unsigned int uAimingItr = 0u; uAimingItr < 4u; uAimingItr = uAimingItr + 1) {
        for (unsigned int uStateItr = 0u; uStateItr < 11u; uStateItr = uStateItr + 1) {
            for (unsigned int uSpeedItr = 0u; uSpeedItr < 4u; uSpeedItr = uSpeedItr + 1) {
                m_aaapxAnimStateData[uAimingItr][uStateItr][uSpeedItr] = NULL;
            }
        }
    }
}



// match: 0x016E4D00
Sniper2_Actor_AnimWeaponStateData::~Sniper2_Actor_AnimWeaponStateData()
{
    for (unsigned int uAimingItr = 0u; uAimingItr < 4u; uAimingItr = uAimingItr + 1) {
        for (unsigned int uStateItr = 0u; uStateItr < 11u; uStateItr = uStateItr + 1) {
            for (unsigned int uSpeedItr = 0u; uSpeedItr < 4u; uSpeedItr = uSpeedItr + 1) {
                Sniper2_Actor_AnimStateData::GetClassFactory().Destroy(m_aaapxAnimStateData[uAimingItr][uStateItr][uSpeedItr]);
            }
        }
    }
}
 // pdbx: the closing brace's line entry is line 212



















































































// match: 0x016E4E60
Sniper2_Actor_AnimWeaponStateData *Sniper2_Actor_AnimWeaponStateData::GetWeaponDataByHash(const unsigned int uWeaponHash)
{
    Sniper2_Actor_AnimWeaponStateData *pxData = Sniper2_Actor_AnimWeaponStateData::s_xHashTree.GetDataByHash(uWeaponHash, false);












    ASURA_ASSERTF(pxData || uWeaponHash == ASURA_HASH_ID_UNSET, "Unable to get weapon state data for weapon 0x%08x, does common need re-exporting?", uWeaponHash);
    return pxData;
}
// match: 0x016E4F40
void Sniper2_Actor_AnimWeaponStateData::ResetStorage()
{
    Sniper2_Actor_AnimWeaponStateData::s_xHashTree.Reset();
}

// match: 0x016E4F90
Sniper2_Actor_AnimStateData::Sniper2_Actor_AnimStateData()
{
}
// match: 0x016E5790
Sniper2_Actor_AnimStateData::~Sniper2_Actor_AnimStateData()
{
}


// match: 0x016E57D0
const Sniper2_Actor_AnimStateData *Sniper2_Actor_AnimStateData::GetAnimStateData(const unsigned int uWeaponHash, unsigned int uAimingState, unsigned int uMoveState, unsigned int uMoveSpeed)
{

    ASURA_ASSERT(uMoveState < SNIPER2_MOVESTATE_END, "Invalid player anim state.");
    uMoveState = Asura_Maths::Min<unsigned int>(uMoveState, 10);


    ASURA_ASSERT(uMoveSpeed < SNIPER2_MOVESPEED_END, "Invalid player anim speed.");
    uMoveSpeed = Asura_Maths::Min<unsigned int>(uMoveSpeed, 3);


    ASURA_ASSERT(uAimingState < SNIPER2_AIMINGSTATE_END, "Invalid player anim aiming state.");
    uAimingState = Asura_Maths::Min<unsigned int>(uAimingState, 3);



    const Sniper2_Actor_AnimWeaponStateData *pxWeaponData = Sniper2_Actor_AnimWeaponStateData::GetWeaponDataByHash(uWeaponHash);
    ASURA_ASSERTF(pxWeaponData, "GetAnimStateData - failed to find weapon data for weapon 0x%08x", uWeaponHash);
    if (pxWeaponData != NULL) {
        const Sniper2_Actor_AnimStateData *pxData = pxWeaponData->m_aaapxAnimStateData[uAimingState][uMoveState][uMoveSpeed];


        ASURA_ASSERTF(pxData, "no anim state data for weapon 0x%08x and states: %u, %u, %u", uWeaponHash, uAimingState, uMoveState, uMoveSpeed);
        return pxData;
    }
    return NULL;
}


// match: 0x016E5AF0
const char *Sniper2_Actor_AnimStateData::GetStateText(Sniper2_MovementState eMovementState, bool bTreatCoverAsOneState)
{
    if (eMovementState < SNIPER2_MOVESTATE_END) {
        if (bTreatCoverAsOneState && (eMovementState == SNIPER2_MOVESTATE_COVER_LEFT || eMovementState == SNIPER2_MOVESTATE_COVER_RIGHT)) {
            eMovementState = SNIPER2_MOVESTATE_COVER_MID;
        }
        return g_aszState[eMovementState];
    }
    return g_szInvalid;
}







// match: 0x016E5B60
const char *Sniper2_Actor_AnimStateData::GetStateText(Sniper2_MovementSpeed eMovementSpeed)
{
    if (eMovementSpeed < SNIPER2_MOVESPEED_END) {
        return g_aszSpeed[eMovementSpeed];
    }
    return g_szInvalid;
}


// match: 0x016E5BB0
const char *Sniper2_Actor_AnimStateData::GetStateText(Sniper2_AimingState eAimingState)
{
    if (eAimingState < SNIPER2_AIMINGSTATE_END) {
        return g_aszAiming[eAimingState];
    }
    return g_szInvalid;
}



// match: 0x016E5C00
bool Sniper2_Actor_AnimStateData::GetStateDescription(char *szOutputBuffer, unsigned int uBufferSize, unsigned int uAimingState, unsigned int uMoveState, unsigned int uMoveSpeed)
{
    *szOutputBuffer = '\0';















    ASURA_ASSERT(uMoveState < SNIPER2_MOVESTATE_END, "Invalid player anim state.");
    uMoveState = Asura_Maths::Min<unsigned int>(uMoveState, 10);
    if (uMoveState > 0u) {
        SAFE_STRCAT(szOutputBuffer, g_aszState[uMoveState], uBufferSize);
    }



    ASURA_ASSERT(uMoveSpeed < SNIPER2_MOVESPEED_END, "Invalid player anim speed.");
    uMoveSpeed = Asura_Maths::Min<unsigned int>(uMoveSpeed, 3);
    if (uMoveSpeed > 0u) {
        if (*szOutputBuffer) {
            SAFE_STRCAT(szOutputBuffer, ".", uBufferSize);
        }
        SAFE_STRCAT(szOutputBuffer, g_szMove, uBufferSize);
        if (uMoveSpeed != 2u) {
            if (*szOutputBuffer) {
                SAFE_STRCAT(szOutputBuffer, ".", uBufferSize);
            }
            SAFE_STRCAT(szOutputBuffer, g_aszSpeed[uMoveSpeed], uBufferSize);
        }
    }







    ASURA_ASSERT(uAimingState < SNIPER2_AIMINGSTATE_END, "Invalid player anim aiming state.");
    uAimingState = Asura_Maths::Min<unsigned int>(uAimingState, 3);
    if (uAimingState != 2u) {
        if (*szOutputBuffer) {
            SAFE_STRCAT(szOutputBuffer, ".", uBufferSize);
        }
        SAFE_STRCAT(szOutputBuffer, g_aszAiming[uAimingState], uBufferSize);
    }
    if (!*szOutputBuffer) {
        SAFE_STRCAT(szOutputBuffer, g_aszSpeed[0], uBufferSize);
    }
    return true;
}








// match: 0x016E6110
void Sniper2_Actor_AnimStateData::ResetStorage()
{
    Sniper2_Actor_AnimWeaponStateData::ResetStorage();
}









// match: 0x016E6160
bool Sniper2_Actor_AnimStateData::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uVersion = 0u;
    xStream << uVersion;
    return true;
}











// match: 0x016E61C0
Sniper2_Actor_AnimStateData *Sniper2_Actor_AnimStateData::CreateFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Sniper2_Actor_AnimStateData *pxStateData = NULL;
    Sniper2_Actor_AnimStateData::GetClassFactory().Create(xStream, pxStateData, true);
    return pxStateData;
}


// match: 0x016E6270
bool Sniper2_Actor_AnimStateData::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(0u, 0xFFFFFFFFu)) {
        return false;
    }
    return true;
}












































































































// match: 0x016E6330
// Sniper2_Actor_AnimStateData_Animation::Sniper2_Actor_AnimStateData_Animation
Sniper2_Actor_AnimStateData_Animation::Sniper2_Actor_AnimStateData_Animation()
    : m_uAnimHash(0u)
{
    m_fAnimDurationModifier = 1.0f;
    m_uMovesBPHash = 0u;
    m_uMovesRightFootBPHash = 0u;
    m_uHitReactionBP = 0u;
    m_fMaxRightToLeft = Asura_Maths::Deg90;
    m_fMaxDownToUp = Asura_Maths::Deg90;
} // pdbx: the closing brace's line entry is line 629







































// match: 0x016E66D0
// Sniper2_Actor_AnimStateData_Animation::WriteToChunkStream
bool Sniper2_Actor_AnimStateData_Animation::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uVersion = 2u;
    xStream << uVersion;
    bool bSuccess = Sniper2_Actor_AnimStateData::WriteToChunkStream(xStream);
    if (bSuccess) {

        xStream << m_uAnimHash;
        xStream << m_fAnimDurationModifier;
        xStream << m_uMovesBPHash;
        xStream << m_uMovesRightFootBPHash;
        xStream << m_uHitReactionBP;
        xStream << m_fMaxRightToLeft;
        xStream << m_fMaxDownToUp;
    }

    return bSuccess;
}
// pdbx: overlap: the first line entry of Sniper2_Actor_AnimStateData_Animation::ReadFromChunkStream is line 699, but line 696 is the first free one
// match: 0x016E67E0
// Sniper2_Actor_AnimStateData_Animation::ReadFromChunkStream
bool Sniper2_Actor_AnimStateData_Animation::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    bool bSuccess;
    bSuccess = true;
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    bSuccess = bSuccess & xReadHelper.ReadAndCheckVersion(2u, 0xFFFFFFFFu);
    bSuccess = bSuccess & Sniper2_Actor_AnimStateData::ReadFromChunkStream(xStream);

    if (bSuccess) {

        xReadHelper.Read<unsigned int>(0u, m_uAnimHash);
        xReadHelper.Read<float>(0u, m_fAnimDurationModifier);
        xReadHelper.Read<unsigned int>(0u, m_uMovesBPHash);
        xReadHelper.Read<unsigned int>(0u, m_uMovesRightFootBPHash);
        xReadHelper.Read<unsigned int>(1u, m_uHitReactionBP);
        xReadHelper.Read<float>(2u, m_fMaxRightToLeft);
        xReadHelper.Read<float>(2u, m_fMaxDownToUp);
    }

    return bSuccess;
}









// match: 0x016E6960
// Sniper2_Actor_AnimStateData_NonDirectional::Sniper2_Actor_AnimStateData_NonDirectional
Sniper2_Actor_AnimStateData_NonDirectional::Sniper2_Actor_AnimStateData_NonDirectional()
    : m_uWeaponHoldAnimHash(0u), m_uWeaponLoweredAnimHash(0u)
{
    m_fWeaponLoweredMinTimer = 0.0f;
    m_fWeaponLoweredMaxTimer = 0.0f;
    m_uAimDownUpAnimHash = 0u;
    m_uAimRightLeftAnimHash = 0u;
    m_uLookDownUpAnimHash = 0u;
    m_uFidgetAnimTemplateID = 0xFFFFFFFF;
} // pdbx: the closing brace's line entry is line 733












































// match: 0x016E6D90
// Sniper2_Actor_AnimStateData_NonDirectional::WriteToChunkStream
bool Sniper2_Actor_AnimStateData_NonDirectional::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uVersion = 1u;
    xStream << uVersion;
    bool bSuccess = Sniper2_Actor_AnimStateData_Animation::WriteToChunkStream(xStream);
    if (bSuccess) {

        xStream << m_uWeaponHoldAnimHash;
        xStream << m_uWeaponLoweredAnimHash;
        xStream << m_fWeaponLoweredMinTimer;
        xStream << m_fWeaponLoweredMaxTimer;
        xStream << m_uAimDownUpAnimHash;
        xStream << m_uAimRightLeftAnimHash;
        xStream << m_uLookDownUpAnimHash;
        xStream << m_uFidgetAnimTemplateID;
    }

    return bSuccess;
}
// pdbx: overlap: the first line entry of Sniper2_Actor_AnimStateData_NonDirectional::ReadFromChunkStream is line 809, but line 806 is the first free one
// match: 0x016E6EB0
// Sniper2_Actor_AnimStateData_NonDirectional::ReadFromChunkStream
bool Sniper2_Actor_AnimStateData_NonDirectional::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    bool bSuccess;
    bSuccess = true;
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    bSuccess = bSuccess & xReadHelper.ReadAndCheckVersion(1u, 0xFFFFFFFFu);
    bSuccess = bSuccess & Sniper2_Actor_AnimStateData_Animation::ReadFromChunkStream(xStream);

    if (bSuccess) {

        xReadHelper.Read<unsigned int>(0u, m_uWeaponHoldAnimHash);
        xReadHelper.Read<unsigned int>(0u, m_uWeaponLoweredAnimHash);
        xReadHelper.Read<float>(0u, m_fWeaponLoweredMinTimer);
        xReadHelper.Read<float>(0u, m_fWeaponLoweredMaxTimer);
        xReadHelper.Read<unsigned int>(0u, m_uAimDownUpAnimHash);
        xReadHelper.Read<unsigned int>(0u, m_uAimRightLeftAnimHash);
        xReadHelper.Read<unsigned int>(0u, m_uLookDownUpAnimHash);
        xReadHelper.Read<unsigned int>(1u, m_uFidgetAnimTemplateID);
    }

    return bSuccess;
}







// match: 0x016E7050
// Sniper2_Actor_AnimStateData_Idle::Sniper2_Actor_AnimStateData_Idle
Sniper2_Actor_AnimStateData_Idle::Sniper2_Actor_AnimStateData_Idle()
    : m_uTurn45LeftAnimHash(0u), m_uTurn45RightAnimHash(0u), m_uTurn90LeftAnimHash(0u), m_uTurn90RightAnimHash(0u), m_uTurn180LeftAnimHash(0u), m_uTurn180RightAnimHash(0u)
{
}








































// match: 0x016E73E0
// Sniper2_Actor_AnimStateData_Idle::WriteToChunkStream
bool Sniper2_Actor_AnimStateData_Idle::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uVersion = 1u;
    xStream << uVersion;
    bool bSuccess = Sniper2_Actor_AnimStateData_NonDirectional::WriteToChunkStream(xStream);
    if (bSuccess) {

        xStream << m_uTurn45LeftAnimHash;
        xStream << m_uTurn45RightAnimHash;
        xStream << m_uTurn90LeftAnimHash;
        xStream << m_uTurn90RightAnimHash;
        xStream << m_uTurn180LeftAnimHash;
        xStream << m_uTurn180RightAnimHash;
    }

    return bSuccess;
}
// pdbx: overlap: the first line entry of Sniper2_Actor_AnimStateData_Idle::ReadFromChunkStream is line 906, but line 903 is the first free one
// match: 0x016E74D0
// Sniper2_Actor_AnimStateData_Idle::ReadFromChunkStream
bool Sniper2_Actor_AnimStateData_Idle::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    bool bSuccess;
    bSuccess = true;
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    bSuccess = bSuccess & xReadHelper.ReadAndCheckVersion(1u, 0xFFFFFFFFu);
    bSuccess = bSuccess & Sniper2_Actor_AnimStateData_NonDirectional::ReadFromChunkStream(xStream);
    if (bSuccess) {

        xReadHelper.Read<unsigned int>(0u, m_uTurn45LeftAnimHash);
        xReadHelper.Read<unsigned int>(0u, m_uTurn45RightAnimHash);
        xReadHelper.Read<unsigned int>(0u, m_uTurn90LeftAnimHash);
        xReadHelper.Read<unsigned int>(0u, m_uTurn90RightAnimHash);
        xReadHelper.Read<unsigned int>(0u, m_uTurn180LeftAnimHash);
        xReadHelper.Read<unsigned int>(0u, m_uTurn180RightAnimHash);

        unsigned int uFidgetAnimTemplateID;
        xReadHelper.ReadOld<unsigned int>(0u, 1u, uFidgetAnimTemplateID);
    }

    return bSuccess;
}






// match: 0x016E7680
// Sniper2_Actor_AnimStateData_Directional::Sniper2_Actor_AnimStateData_Directional
Sniper2_Actor_AnimStateData_Directional::Sniper2_Actor_AnimStateData_Directional()
    : m_uBlendTemplateHash(0u), m_uNumBlendRegions(0u), m_uFidgetAnimTemplateID(0xFFFFFFFF)
{
    for (int i = 0; i < 4; i = i + 1) { m_apxRegions[i] = NULL; }
}



// match: 0x016E7940
Sniper2_Actor_AnimStateData_Directional::~Sniper2_Actor_AnimStateData_Directional()
{
    for (unsigned int u = 0u; u < m_uNumBlendRegions; u = u + 1) {
        delete m_apxRegions[u];
    }
}

































// match: 0x016E7A90
// Sniper2_Actor_AnimStateData_Directional::WriteToChunkStream
bool Sniper2_Actor_AnimStateData_Directional::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uVersion = 1u;
    xStream << uVersion;
    bool bSuccess = Sniper2_Actor_AnimStateData::WriteToChunkStream(xStream);
    unsigned int u;
    if (bSuccess) {
        xStream << m_uBlendTemplateHash;
        xStream << m_uNumBlendRegions;

        u = 0u;
        for (; u < m_uNumBlendRegions; u = u + 1) {
            bSuccess = bSuccess & m_apxRegions[u]->WriteToChunkStream(xStream);
        }

        xStream << m_uFidgetAnimTemplateID;
    }

    return bSuccess;
}
// pdbx: overlap: the first line entry of Sniper2_Actor_AnimStateData_Directional::ReadFromChunkStream is line 1009, but line 1006 is the first free one
// match: 0x016E7BA0
// Sniper2_Actor_AnimStateData_Directional::ReadFromChunkStream
bool Sniper2_Actor_AnimStateData_Directional::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    bool bSuccess;
    bSuccess = true;
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    bSuccess = bSuccess & xReadHelper.ReadAndCheckVersion(1u, 0xFFFFFFFFu);
    bSuccess = bSuccess & Sniper2_Actor_AnimStateData::ReadFromChunkStream(xStream);
    if (bSuccess) {

        xReadHelper.Read<unsigned int>(0u, m_uBlendTemplateHash);
        xReadHelper.Read<unsigned int>(0u, m_uNumBlendRegions);





        ASURA_ASSERT(m_uNumBlendRegions <= SNIPER2_ACTOR_ANIMSTATEDATA_MAX_BLEND_REGIONS, "Too many blend regions in chunk data, who's been messing with my code!");
        for (unsigned int u = 0u; u < m_uNumBlendRegions; u = u + 1) {
            if (m_uNumBlendRegions <= 4u) {


                m_apxRegions[u] = new Sniper2_Actor_AnimStateData_Directional_Region(*this);
                bSuccess = bSuccess & m_apxRegions[u]->ReadFromChunkStream(xStream);

            } else {

                Sniper2_Actor_AnimStateData_Directional_Region xDummy(*this);
                bSuccess = bSuccess & xDummy.ReadFromChunkStream(xStream);
            }
        }
        if (m_uNumBlendRegions > 4u) {

            m_uNumBlendRegions = 4u;
        }

        xReadHelper.Read<unsigned int>(1u, m_uFidgetAnimTemplateID);
    }

    return bSuccess;
}
// match: 0x016E7E70
// Sniper2_Actor_AnimStateData_Directional::GetBlendRegion
const Sniper2_Actor_AnimStateData_Directional_Region *Sniper2_Actor_AnimStateData_Directional::GetBlendRegion(unsigned int uBlendRegion) const
{
    ASURA_ASSERT(uBlendRegion < m_uNumBlendRegions, "Invalid index for region.");
    if (uBlendRegion < m_uNumBlendRegions) {
        return m_apxRegions[uBlendRegion];
    } else {
        return NULL;
    }

}















// match: 0x016E7F40
// Sniper2_Actor_AnimStateData_Directional_Region::Sniper2_Actor_AnimStateData_Directional_Region
Sniper2_Actor_AnimStateData_Directional_Region::Sniper2_Actor_AnimStateData_Directional_Region(const Sniper2_Actor_AnimStateData_Directional &xParent)
    : m_xParent(xParent)
{
    m_fTweenAngleACW = 0.0f; m_fTweenAngleCW = 0.0f; m_uNumAnims = 0u;
    m_uWeaponHoldAnimHash = 0u; m_uWeaponLoweredAnimHash = 0u; m_fWeaponLoweredMinTimer = 0.0f; m_fWeaponLoweredMaxTimer = 0.0f;
    m_uAimDownUpAnimHash = 0u; m_uAimRightLeftAnimHash = 0u; m_uLookDownUpAnimHash = 0u; m_uBankLeftAnimHash = 0u; m_uBankRightAnimHash = 0u;
    for (unsigned int u = 0u; u < 5u; u = u + 1) {
        m_afAngle[u] = 0.0f; m_auTweenOnAnimFlags[u] = 0u; m_apxAnimData[u] = NULL;
    }
}
// match: 0x016E80A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_Actor_AnimStateData_Directional_Region::~Sniper2_Actor_AnimStateData_Directional_Region() {
    for (unsigned int u = 0u; u < m_uNumAnims; u = u + 1) {
        delete m_apxAnimData[u];
    }
}





















































































// match: 0x016E8180
// Sniper2_Actor_AnimStateData_Directional_Region::WriteToChunkStream
bool Sniper2_Actor_AnimStateData_Directional_Region::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    bool bSuccess;
    unsigned int u;
    xStream << 0;
    xStream << m_fTweenAngleACW;
    xStream << m_fTweenAngleCW;
    xStream << m_uNumAnims;
    xStream << m_uWeaponHoldAnimHash;
    xStream << m_uWeaponLoweredAnimHash;

    xStream << m_fWeaponLoweredMinTimer;
    xStream << m_fWeaponLoweredMaxTimer;

    xStream << m_uAimDownUpAnimHash;
    xStream << m_uAimRightLeftAnimHash;
    xStream << m_uLookDownUpAnimHash;

    xStream << m_uBankLeftAnimHash;
    xStream << m_uBankRightAnimHash;
    bSuccess = true;
    u = 0u;
    for (; u < m_uNumAnims; u = u + 1) {
        xStream << m_afAngle[u];
        xStream << m_auTweenOnAnimFlags[u];
        bSuccess = bSuccess & m_apxAnimData[u]->WriteToChunkStream(xStream);
    }
    return bSuccess;
}



// match: 0x016E8370
bool Sniper2_Actor_AnimStateData_Directional_Region::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    bool bSuccess;
    bSuccess = true;
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    bSuccess = bSuccess & xReadHelper.ReadAndCheckVersion(0u, 0xFFFFFFFFu);
    if (bSuccess) {
        xReadHelper.Read<float>(0u, m_fTweenAngleACW);
        xReadHelper.Read<float>(0u, m_fTweenAngleCW);
        xReadHelper.Read<unsigned int>(0u, m_uNumAnims);
        xReadHelper.Read<unsigned int>(0u, m_uWeaponHoldAnimHash);
        xReadHelper.Read<unsigned int>(0u, m_uWeaponLoweredAnimHash);
        xReadHelper.Read<float>(0u, m_fWeaponLoweredMinTimer);
        xReadHelper.Read<float>(0u, m_fWeaponLoweredMaxTimer);
        xReadHelper.Read<unsigned int>(0u, m_uAimDownUpAnimHash);
        xReadHelper.Read<unsigned int>(0u, m_uAimRightLeftAnimHash);
        xReadHelper.Read<unsigned int>(0u, m_uLookDownUpAnimHash);

        xReadHelper.Read<unsigned int>(0u, m_uBankLeftAnimHash);
        xReadHelper.Read<unsigned int>(0u, m_uBankRightAnimHash);








        ASURA_ASSERT(m_uNumAnims <= SNIPER2_ACTOR_ANIMSTATEDATA_MAX_ANIMS_PER_REGION, "Too many anims in blend region in chunk data, who's been messing with my code!");
        for (unsigned int u = 0u; u < m_uNumAnims; u = u + 1) {
            if (m_uNumAnims <= 5u) {
                xReadHelper.Read<float>(0u, m_afAngle[u]);
                xReadHelper.Read<unsigned int>(0u, m_auTweenOnAnimFlags[u]);


                m_apxAnimData[u] = new Sniper2_Actor_AnimStateData_RegionAngle(*this);
                bSuccess = bSuccess & m_apxAnimData[u]->ReadFromChunkStream(xStream);
            } else {
                float fDummy; unsigned int uDummy;
                Sniper2_Actor_AnimStateData_RegionAngle xDummy(*this);
                xReadHelper.Read<float>(0u, fDummy); xReadHelper.Read<unsigned int>(0u, uDummy);
                bSuccess = bSuccess & xDummy.ReadFromChunkStream(xStream);
            }
        }
        if (m_uNumAnims > 5u) { m_uNumAnims = 5u; }
    }
    return bSuccess;
}








// match: 0x016E8F50
float Sniper2_Actor_AnimStateData_Directional_Region::GetAngle(const unsigned int uAnimItr) const
{
    ASURA_ASSERT(uAnimItr < m_uNumAnims, "Invalid index for region angle.");
    if (uAnimItr < m_uNumAnims) {
        return m_afAngle[uAnimItr];
    } else {
        return 0.0f;
    }
}



// match: 0x016E9020
unsigned int Sniper2_Actor_AnimStateData_Directional_Region::GetTweenOnAnimFlags(const unsigned int uAnimItr) const
{
    ASURA_ASSERT(uAnimItr < m_uNumAnims, "Invalid index for region angle.");
    if (uAnimItr < m_uNumAnims) {
        return m_auTweenOnAnimFlags[uAnimItr];
    } else {
        return 0u;
    }
}




// match: 0x016E90F0
const Sniper2_Actor_AnimStateData_RegionAngle *Sniper2_Actor_AnimStateData_Directional_Region::GetAnimData(const unsigned int uAnimItr) const
{
    ASURA_ASSERT(uAnimItr < m_uNumAnims, "Invalid index for region angle.");
    if (uAnimItr < m_uNumAnims) {
        return m_apxAnimData[uAnimItr];
    } else {
        return NULL;
    }
}





// match: 0x016E91C0
// Sniper2_Actor_AnimStateData_RegionAngle::Sniper2_Actor_AnimStateData_RegionAngle
Sniper2_Actor_AnimStateData_RegionAngle::Sniper2_Actor_AnimStateData_RegionAngle(const Sniper2_Actor_AnimStateData_Directional_Region &xParent)
    : m_xParent(xParent)
{
}











// match: 0x016E9230
// Sniper2_Actor_AnimStateData_RegionAngle::WriteToChunkStream
bool Sniper2_Actor_AnimStateData_RegionAngle::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uVersion = 0u;
    xStream << uVersion;
    bool bSuccess = Sniper2_Actor_AnimStateData_Animation::WriteToChunkStream(xStream);
    return bSuccess;
}
// pdbx: overlap: the first line entry of Sniper2_Actor_AnimStateData_RegionAngle::ReadFromChunkStream is line 1342, but line 1339 is the first free one
// match: 0x016E92B0
// Sniper2_Actor_AnimStateData_RegionAngle::ReadFromChunkStream
bool Sniper2_Actor_AnimStateData_RegionAngle::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    bool bSuccess;
    bSuccess = true;
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    bSuccess = bSuccess & xReadHelper.ReadAndCheckVersion(0u, 0xFFFFFFFFu);
    bSuccess = bSuccess & Sniper2_Actor_AnimStateData_Animation::ReadFromChunkStream(xStream);



    return bSuccess;
}

// pdbx: globals the PDB places in Sniper2_Actor_AnimStateData.obj (their lines are not recorded):
//   0x01A044C0  const char *const g_aszState[11];
//   0x01A044EC  const char *const g_szMove;
//   0x01A044F0  const char *const g_aszSpeed[4];
//   0x01A04500  const char *const g_szInvalid;
//   0x01A04504  const float LargeFloat;
//   0x01A04508  const float Pi;
//   0x01A0450C  const float fSQRT_2;
//   0x01A39098  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A3909C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A390A0  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A390A4  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A390A8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A390AC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A390B0  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A390B4  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A390B8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A390BC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A390C0  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A390C4  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A390C8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A390CC  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A390D0  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A390D4  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A390D8  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A390DC  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A390E0  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A390E4  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A390E8  const char *g_aszAiming[4];
//   0x01E67A94  const float Deg90;
//   0x01E67A98  const float fONE_OVER_SQRT_2;

// pdbx: functions the PDB places in Sniper2_Actor_AnimStateData.obj whose lines are in other files (or that have none):
//   0x016EB2B0  Asura_TemplateHashTree<Sniper2_Actor_AnimWeaponStateData>::Asura_TemplateHashTree<Sniper2_Actor_AnimWeaponStateData>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:873
//   0x016E9390  Asura_TemplateHashTree<Sniper2_Actor_AnimWeaponStateData>::GetDataByHash  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtree.h:876
//   0x016EB310  Asura_TemplateTree<unsigned int,Sniper2_Actor_AnimWeaponStateData,Asura_TemplateTree_DefaultCompareFunction>::Asura_TemplateTree<unsigned int,Sniper2_Actor_AnimWeaponStateData,Asura_TemplateTree_DefaultCompareFunction>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:258
//   0x016EB450  Asura_TemplateTree<unsigned int,Sniper2_Actor_AnimWeaponStateData,Asura_TemplateTree_DefaultCompareFunction>::~Asura_TemplateTree<unsigned int,Sniper2_Actor_AnimWeaponStateData,Asura_TemplateTree_DefaultCompareFunction>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:262
//   0x016E93F0  Asura_TemplateTree<unsigned int,Sniper2_Actor_AnimWeaponStateData,Asura_TemplateTree_DefaultCompareFunction>::Reset  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:278
//   0x016E94C0  Asura_TemplateTree<unsigned int,Sniper2_Actor_AnimWeaponStateData,Asura_TemplateTree_DefaultCompareFunction>::GetData  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:285
//   0x016E95C0  Asura_TemplateTree<unsigned int,Sniper2_Actor_AnimWeaponStateData,Asura_TemplateTree_DefaultCompareFunction>::FreeAll  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:706
//   0x016E9810  Asura_TemplateTree<unsigned int,Sniper2_Actor_AnimWeaponStateData,Asura_TemplateTree_DefaultCompareFunction>::FreeAllRecursive  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:734
//   0x016E98F0  Asura_TemplateTree<unsigned int,Sniper2_Actor_AnimWeaponStateData,Asura_TemplateTree_DefaultCompareFunction>::FindNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_templatetree.h:748
//   0x016EA260  Asura_ClassFactory_Base::Create_Internal<Sniper2_Actor_AnimStateData>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:378
//   0x016E9F40  Asura_ClassFactory_Base::Create_Internal<Sniper2_Actor_AnimStateData>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:415
//   0x016E9B70  Asura_ClassFactory_Base::Create_Internal<Sniper2_Actor_AnimStateData>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:448
//   0x016EA1A0  Asura_ClassFactory_Base::Destroy_Internal<Sniper2_Actor_AnimStateData>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:569
//   0x016EA5E0  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_NonDirectional>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:594
//   0x016EABF0  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Idle>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:594
//   0x016EAFE0  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Directional>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:594
//   0x016EA680  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_NonDirectional>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:595
//   0x016EAC90  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Idle>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:595
//   0x016EB080  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Directional>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:595
//   0x016E9460  Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData>::Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:622
//   0x016E9AA0  Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData>::Destroy<Sniper2_Actor_AnimStateData>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:638
//   0x016EA4C0  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_NonDirectional>::Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_NonDirectional>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:658
//   0x016EAAD0  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Idle>::Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Idle>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:658
//   0x016EAEC0  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Directional>::Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Directional>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:658
//   0x016EA9F0  Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData>::RegisterCreation  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:690
//   0x016E9A30  Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:716
//   0x016E99C0  Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:724
//   0x018F1A30  Asura_Maths::`dynamic initializer for 'Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x016EAA60  Asura_Maths::Max<unsigned short>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x016E9B00  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x016E97A0  Asura_Maths::GetCeilLog2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:131
//   0x018F1A80  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x016E4DE0  Sniper2_Actor_AnimStateData::GetClassFactory  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:118
//   0x016E4FE0  Sniper2_Actor_AnimStateData::Duplicate  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:118
//   0x016E50A0  Sniper2_Actor_AnimStateData::GetAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:123
//   0x016E50E0  Sniper2_Actor_AnimStateData::GetAnimDurationModifier  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:124
//   0x016E5120  Sniper2_Actor_AnimStateData::GetWeaponHoldAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:126
//   0x016E5160  Sniper2_Actor_AnimStateData::GetWeaponLoweredAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:127
//   0x016E51A0  Sniper2_Actor_AnimStateData::GetWeaponLoweredMinTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:129
//   0x016E51E0  Sniper2_Actor_AnimStateData::GetWeaponLoweredMaxTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:130
//   0x016E5220  Sniper2_Actor_AnimStateData::GetAimDownUpAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:132
//   0x016E5260  Sniper2_Actor_AnimStateData::GetAimRightLeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:133
//   0x016E52A0  Sniper2_Actor_AnimStateData::GetLookDownUpAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:134
//   0x016E52E0  Sniper2_Actor_AnimStateData::GetMovesBPHashID  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:136
//   0x016E5320  Sniper2_Actor_AnimStateData::GetMovesRightFootBPHashID  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:137
//   0x016E5360  Sniper2_Actor_AnimStateData::GetBankLeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:139
//   0x016E53A0  Sniper2_Actor_AnimStateData::GetBankRightAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:140
//   0x016E53E0  Sniper2_Actor_AnimStateData::GetTurn45LeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:142
//   0x016E5420  Sniper2_Actor_AnimStateData::GetTurn45RightAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:143
//   0x016E5460  Sniper2_Actor_AnimStateData::GetTurn90LeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:144
//   0x016E54A0  Sniper2_Actor_AnimStateData::GetTurn90RightAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:145
//   0x016E54E0  Sniper2_Actor_AnimStateData::GetTurn180LeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:146
//   0x016E5520  Sniper2_Actor_AnimStateData::GetTurn180RightAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:147
//   0x016E5560  Sniper2_Actor_AnimStateData::GetAimMaxRightLeft  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:149
//   0x016E55A0  Sniper2_Actor_AnimStateData::GetAimMaxDownUp  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:150
//   0x016E55E0  Sniper2_Actor_AnimStateData::GetFidgetAnimTemplateID  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:152
//   0x016E5620  Sniper2_Actor_AnimStateData::GetHitReactionBPHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:153
//   0x016E5660  Sniper2_Actor_AnimStateData::GetAnimBlendTemplateBlueprintHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:155
//   0x016E56A0  Sniper2_Actor_AnimStateData::GetNumBlendRegions  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:156
//   0x016E56E0  Sniper2_Actor_AnimStateData::GetBlendRegion  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:158
//   0x016E6670  Sniper2_Actor_AnimStateData_Animation::~Sniper2_Actor_AnimStateData_Animation  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:213
//   0x016E6400  Sniper2_Actor_AnimStateData_Animation::GetAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:223
//   0x016E6440  Sniper2_Actor_AnimStateData_Animation::GetAnimDurationModifier  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:224
//   0x016E6480  Sniper2_Actor_AnimStateData_Animation::GetMovesBPHashID  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:226
//   0x016E64C0  Sniper2_Actor_AnimStateData_Animation::GetMovesRightFootBPHashID  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:227
//   0x016E6500  Sniper2_Actor_AnimStateData_Animation::GetHitReactionBPHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:228
//   0x016E6540  Sniper2_Actor_AnimStateData_Animation::GetAimMaxRightLeft  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:230
//   0x016E6580  Sniper2_Actor_AnimStateData_Animation::GetAimMaxDownUp  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:231
//   0x016E65C0  Sniper2_Actor_AnimStateData_Animation::IsDirectional  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:233
//   0x016E6A30  Sniper2_Actor_AnimStateData_NonDirectional::GetClassHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:260
//   0x016E6A80  Sniper2_Actor_AnimStateData_NonDirectional::GetStaticClassHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:260
//   0x016E6D30  Sniper2_Actor_AnimStateData_NonDirectional::~Sniper2_Actor_AnimStateData_NonDirectional  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:264
//   0x016E6AC0  Sniper2_Actor_AnimStateData_NonDirectional::GetWeaponHoldAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:271
//   0x016E6B00  Sniper2_Actor_AnimStateData_NonDirectional::GetWeaponLoweredAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:272
//   0x016E6B40  Sniper2_Actor_AnimStateData_NonDirectional::GetWeaponLoweredMinTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:274
//   0x016E6B80  Sniper2_Actor_AnimStateData_NonDirectional::GetWeaponLoweredMaxTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:275
//   0x016E6BC0  Sniper2_Actor_AnimStateData_NonDirectional::GetAimDownUpAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:277
//   0x016E6C00  Sniper2_Actor_AnimStateData_NonDirectional::GetAimRightLeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:278
//   0x016E6C40  Sniper2_Actor_AnimStateData_NonDirectional::GetLookDownUpAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:279
//   0x016E6C80  Sniper2_Actor_AnimStateData_NonDirectional::GetFidgetAnimTemplateID  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:281
//   0x016E7100  Sniper2_Actor_AnimStateData_Idle::GetClassHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:311
//   0x016E7150  Sniper2_Actor_AnimStateData_Idle::GetStaticClassHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:311
//   0x016E7380  Sniper2_Actor_AnimStateData_Idle::~Sniper2_Actor_AnimStateData_Idle  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:315
//   0x016E7190  Sniper2_Actor_AnimStateData_Idle::GetTurn45LeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:322
//   0x016E71D0  Sniper2_Actor_AnimStateData_Idle::GetTurn45RightAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:323
//   0x016E7210  Sniper2_Actor_AnimStateData_Idle::GetTurn90LeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:324
//   0x016E7250  Sniper2_Actor_AnimStateData_Idle::GetTurn90RightAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:325
//   0x016E7290  Sniper2_Actor_AnimStateData_Idle::GetTurn180LeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:326
//   0x016E72D0  Sniper2_Actor_AnimStateData_Idle::GetTurn180RightAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:327
//   0x016E7740  Sniper2_Actor_AnimStateData_Directional::GetClassHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:354
//   0x016E7790  Sniper2_Actor_AnimStateData_Directional::GetStaticClassHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:354
//   0x016E77D0  Sniper2_Actor_AnimStateData_Directional::GetAnimBlendTemplateBlueprintHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:365
//   0x016E7810  Sniper2_Actor_AnimStateData_Directional::GetNumBlendRegions  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:366
//   0x016E7850  Sniper2_Actor_AnimStateData_Directional::IsDirectional  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:368
//   0x016E7890  Sniper2_Actor_AnimStateData_Directional::GetFidgetAnimTemplateID  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:370
//   0x016E88D0  Sniper2_Actor_AnimStateData_Directional_Region::GetWeaponHoldAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:417
//   0x016E8970  Sniper2_Actor_AnimStateData_Directional_Region::GetWeaponLoweredAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:418
//   0x016E8A10  Sniper2_Actor_AnimStateData_Directional_Region::GetWeaponLoweredMinTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:420
//   0x016E8AB0  Sniper2_Actor_AnimStateData_Directional_Region::GetWeaponLoweredMaxTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:421
//   0x016E8B50  Sniper2_Actor_AnimStateData_Directional_Region::GetAimDownUpAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:423
//   0x016E8BF0  Sniper2_Actor_AnimStateData_Directional_Region::GetAimRightLeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:424
//   0x016E8C90  Sniper2_Actor_AnimStateData_Directional_Region::GetLookDownUpAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:425
//   0x016E8D30  Sniper2_Actor_AnimStateData_Directional_Region::GetBankLeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:427
//   0x016E8DD0  Sniper2_Actor_AnimStateData_Directional_Region::GetBankRightAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:428
//   0x016E8E70  Sniper2_Actor_AnimStateData_Directional_Region::GetFidgetAnimTemplateID  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:430
//   0x016E87E0  Sniper2_Actor_AnimStateData_RegionAngle::GetClassHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:472
//   0x016E8830  Sniper2_Actor_AnimStateData_RegionAngle::GetStaticClassHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:472
//   0x016E8780  Sniper2_Actor_AnimStateData_RegionAngle::~Sniper2_Actor_AnimStateData_RegionAngle  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:476
//   0x016E8870  Sniper2_Actor_AnimStateData_RegionAngle::GetWeaponHoldAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:483
//   0x016E8910  Sniper2_Actor_AnimStateData_RegionAngle::GetWeaponLoweredAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:484
//   0x016E89B0  Sniper2_Actor_AnimStateData_RegionAngle::GetWeaponLoweredMinTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:486
//   0x016E8A50  Sniper2_Actor_AnimStateData_RegionAngle::GetWeaponLoweredMaxTimer  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:487
//   0x016E8AF0  Sniper2_Actor_AnimStateData_RegionAngle::GetAimDownUpAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:489
//   0x016E8B90  Sniper2_Actor_AnimStateData_RegionAngle::GetAimRightLeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:490
//   0x016E8C30  Sniper2_Actor_AnimStateData_RegionAngle::GetLookDownUpAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:491
//   0x016E8CD0  Sniper2_Actor_AnimStateData_RegionAngle::GetBankLeftAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:493
//   0x016E8D70  Sniper2_Actor_AnimStateData_RegionAngle::GetBankRightAnimHash  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:494
//   0x016E8E10  Sniper2_Actor_AnimStateData_RegionAngle::GetFidgetAnimTemplateID  c:\sourcecode\asura_root\project\sniperv2\game\independent\actor\sniper2_actor_animstatedata.h:496
//   0x016E5720  Sniper2_Actor_AnimStateData::`scalar deleting destructor'  (no line entries)
//   0x016E6600  Sniper2_Actor_AnimStateData_Animation::`scalar deleting destructor'  (no line entries)
//   0x016E6CC0  Sniper2_Actor_AnimStateData_NonDirectional::`scalar deleting destructor'  (no line entries)
//   0x016E7310  Sniper2_Actor_AnimStateData_Idle::`scalar deleting destructor'  (no line entries)
//   0x016E78D0  Sniper2_Actor_AnimStateData_Directional::`scalar deleting destructor'  (no line entries)
//   0x016E7A20  Sniper2_Actor_AnimStateData_Directional_Region::`scalar deleting destructor'  (no line entries)
//   0x016E8EE0  Sniper2_Actor_AnimStateData_RegionAngle::`scalar deleting destructor'  (no line entries)
//   0x016EA730  Sniper2_Actor_AnimStateData_NonDirectional::Sniper2_Actor_AnimStateData_NonDirectional  (no line entries)
//   0x016EA810  Sniper2_Actor_AnimStateData_Animation::Sniper2_Actor_AnimStateData_Animation  (no line entries)
//   0x016EA8E0  Sniper2_Actor_AnimStateData::Sniper2_Actor_AnimStateData  (no line entries)
//   0x016EA930  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_NonDirectional>::`scalar deleting destructor'  (no line entries)
//   0x016EA9A0  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_NonDirectional>::~Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_NonDirectional>  (no line entries)
//   0x016EAD40  Sniper2_Actor_AnimStateData_Idle::Sniper2_Actor_AnimStateData_Idle  (no line entries)
//   0x016EAE00  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Idle>::`scalar deleting destructor'  (no line entries)
//   0x016EAE70  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Idle>::~Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Idle>  (no line entries)
//   0x016EB130  Sniper2_Actor_AnimStateData_Directional::Sniper2_Actor_AnimStateData_Directional  (no line entries)
//   0x016EB1F0  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Directional>::`scalar deleting destructor'  (no line entries)
//   0x016EB260  Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Directional>::~Asura_AbstractClassFactory_CreationFunctor<Sniper2_Actor_AnimStateData_Directional>  (no line entries)
//   0x016EB3B0  Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData>::~Asura_AbstractClassFactory<Sniper2_Actor_AnimStateData>  (no line entries)
//   0x016EB400  Asura_TemplateHashTree<Sniper2_Actor_AnimWeaponStateData>::~Asura_TemplateHashTree<Sniper2_Actor_AnimWeaponStateData>  (no line entries)
//   0x019106B0  `Sniper2_Actor_AnimStateData::GetClassFactory'::`2'::`dynamic atexit destructor for 'xClassFactory''  (no line entries)
//   0x01910700  `dynamic atexit destructor for 'g_xAsura_AbstractClassFactory_Registration25''  (no line entries)
//   0x01910750  `dynamic atexit destructor for 'g_xAsura_AbstractClassFactory_Registration26''  (no line entries)
//   0x019107A0  `dynamic atexit destructor for 'g_xAsura_AbstractClassFactory_Registration27''  (no line entries)
//   0x019107F0  `dynamic atexit destructor for 'Sniper2_Actor_AnimWeaponStateData::s_xHashTree''  (no line entries)
