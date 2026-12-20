#include "Physics/ForceFields/Asura_Physics_ForceField.h"
#include "Core/Asura_HashedList.h"

// data: 0x01BD19E4
static unsigned int g_uNextGuid = 0u;
// data: 0x01BD19EC
static Asura_Hashed_List<Asura_Physics_ForceField> g_xForceFieldList(4u, false);

// match: 0x01139870
Asura_Physics_ForceField::Asura_Physics_ForceField()
{
    m_uGuid = g_uNextGuid++;
    g_xForceFieldList.AddToList(this, true);
    m_bIsActive = true;
    m_bIsDestroyed = false;
}

// match: 0x01139990
Asura_Physics_ForceField::~Asura_Physics_ForceField()
{
    g_xForceFieldList.RemoveFromList(this);
}










// match: 0x01139A00
// stop: VC9 $T9999/$T10000 temp sort wrap at current PCH symbol count (identical code & reloc CRC)
void Asura_Physics_ForceField::UpdateAll()
{
    Asura_Hashed_List_Deleter_It<Asura_Physics_ForceField> xIterator(&g_xForceFieldList);

    while (!xIterator.Done()) {

        Asura_Physics_ForceField *pxForceField = xIterator.GetCurrent();

        ASURA_ASSERT(pxForceField, "Code bug: invalid force field pointer");

        if (pxForceField->IsActive()) {

            pxForceField->Update();
        }





        xIterator.Next();

        if (pxForceField->IsDestroyed()) {

            delete pxForceField;
        }
    }
}

// match: 0x01139C50
void Asura_Physics_ForceField::ResetAll()
{
    Asura_Hashed_List_Deleter_It<Asura_Physics_ForceField> xIterator(&g_xForceFieldList);
    while (!xIterator.Done()) {
        Asura_Physics_ForceField *pxForceField = xIterator.GetCurrent();
        xIterator.Next();
        delete pxForceField;
    }
    g_uNextGuid = 0u;
}

// match: 0x01139D80
void Asura_Physics_ForceField::DebugRenderAll()
{
    Asura_Hashed_List_Deleter_It<Asura_Physics_ForceField> xIterator(&g_xForceFieldList);
    while (!xIterator.Done()) {
        Asura_Physics_ForceField *pxForceField = xIterator.GetCurrent();
        pxForceField->DebugRender();
        xIterator.Next();
    }
}
