#include "Rendering/Asura_Project_Skin_Elements.h"

#include "Core/Asura_Maths.h"
#include "Core/Asura_PlatformMaths.h"
#include "Debugging/Asura_Assert.h"











































































































































































































































































































// match: 0x0168F700
int Asura_Project_Skin_Elements::AllocateDefaultVisibilityFlags(Asura_Animation *pxAnim, bool **ppbFlags)
{
    *ppbFlags = new bool[SNIPER2_NUM_SKIN_ELEMENTS];
    if (*ppbFlags != NULL) {
        for (int i = 0; i < SNIPER2_NUM_SKIN_ELEMENTS; ++i) {
            (*ppbFlags)[i] = GetDefaultElementVisibility(i);
        }
        return SNIPER2_NUM_SKIN_ELEMENTS;
    } else {
        return 0;
    }
}






// match: 0x0168F7D0
bool Asura_Project_Skin_Elements::GetDefaultElementVisibility(const int iElementIndex)
{
    ASURA_ASSERT((0 <= iElementIndex) && (iElementIndex < SNIPER2_NUM_SKIN_ELEMENTS), "");
    return (iElementIndex == SNIPER2_SKIN_ELEMENT_DEFAULT) || (iElementIndex >= SNIPER2_SKIN_ELEMENT_BCV_START);
}



































// match: 0x0168F8B0
SNIPER2_SKIN_ELEMENT Asura_Project_Skin_Elements::GetStandardElementFromBodyPart(SNIPER2_BODY_PART eBodyPart)
{
    return SNIPER2_NUM_SKIN_ELEMENTS;
}

// match: 0x0168F8F0
SNIPER2_SKIN_ELEMENT Asura_Project_Skin_Elements::GetDestroyedElementFromBodyPart(SNIPER2_BODY_PART eBodyPart)
{
    return SNIPER2_NUM_SKIN_ELEMENTS;
}

// match: 0x0168F930
SNIPER2_BODY_PART Asura_Project_Skin_Elements::GetParentBodyPartFromElement(SNIPER2_SKIN_ELEMENT uElement)
{
    return SNIPER2_BODY_PART_ABDOMEN;
}
