#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Camera/Asura_Frustum_Planes.h"
#include "Visibility/Asura_Visibility_System.h"
#include "Core/Asura_FunctionSequencer.h"
#include "Core/Asura_Callback.h"
#include "Entity/Asura_Entity_Property.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Classified_List.h"
#include "Core/Asura_ClassifiedList_System.h"
#include "Core/Asura_Handle.h"
#include "Entity/Asura_Entity_System.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Network/Asura_Guid.h"
#include "Collections/Asura_Iterator_ListData.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_Entity_PeriodicClientUpdateList.h"
#include "Core/Asura_HashedList.h"
#include "Blackboard/Asura_Blackboard.h"
#include "Blackboard/Asura_Blackboard_System.h"
#include "Collections/Deprecated/Asura_HashTable.h"
#include "Collections/Deprecated/Asura_HashTree.h"
// match: 0x014B8FA0
// Axon_BehaviourTree_System::Project_CreateBehaviourTreeSystem
Axon_BehaviourTree_System *Axon_BehaviourTree_System::Project_CreateBehaviourTreeSystem()
{
    return new Axon_BehaviourTree_System;
}
// match: 0x014B9140
bool Axon_BehaviourTree_System::Project_ConvertOldGnUDData(const int iOldUserData, unsigned short &usClassification)
{
    switch (iOldUserData)
    {
    case 1000:
        usClassification = SNIPER2_ENTITYCLASS_ACTOR;
        return true;

    case 1001:
        usClassification = SNIPER2_ENTITYCLASS_TACTICALNODE;
        return true;

    default:
        return false;
    }
}
