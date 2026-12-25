#include "Physics/Asura_Physics_Solver.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_BodyState.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_ContactCluster.h"
#include "Physics/Asura_Physics_Environment.h"
#include "Physics/Asura_Physics_Island.h"
#include "Physics/Asura_Physics_Pairing.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Physics/Asura_Physics_Ragdoll_Description.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Physics/Constraints/Asura_Physics_Constraint_List.h"

// data: 0x01A2FD4C
float Asura_Physics_Solver_ConeTwistConstraint::s_fAngularPositionCoefficient = 0.3f;
// data: 0x01A2FD50
float Asura_Physics_Solver_ConeTwistConstraint::s_fAngularVelocityCoefficient = 0.9f;
// data: 0x01A2FD54
float Asura_Physics_Solver_ConeTwistConstraint::s_fLinearPositionCoefficient = 0.9f;
// data: 0x01A2FD58
float Asura_Physics_Solver_ConeTwistConstraint::s_fLinearVelocityCoefficient = 0.9f;

// match: 0x01131CE0
void Asura_Physics_Solver::Initialise()
{
    Platform_Initialise();
}

// match: 0x01131D30
void Asura_Physics_Solver::Reset()
{
}

// match: 0x01131D60
void Asura_Physics_Solver::Shutdown()
{
    Platform_Shutdown();
}

// match: 0x01131DB0
void Asura_Physics_Solver::Begin()
{
    Platform_Begin();
}

// match: 0x01131E00
void Asura_Physics_Solver::End()
{
    Platform_End();
}

// match: 0x01131E50
void Asura_Physics_Solver::BeginFrame()
{
    Platform_BeginFrame();
}

// match: 0x01131EA0
void Asura_Physics_Solver::EndFrame()
{
    Platform_EndFrame();
}



// match: 0x01131EF0
// stop: relocation CRC: last assert ucIgnore scope 189, ours 188 (+1 between L403 and L460); 0 structural line diffs (168/168 exact lines) and no extra S_BLOCK32 in L403..460, remastered matches L405..458 at +17 with the same empty gaps (L417..419, L446..451), 2008/2009 predate ragdolls
void Asura_Physics_Solver::SolveIsland(Asura_Physics_Island *pxIsland)
{

    ASURA_ASSERT(!( (pxIsland->m_pxPairingNode != 0) && (pxIsland->m_pxObjectNode == 0) ), "Code bug: pairing with objects?");
    if (pxIsland->m_pxObjectNode == NULL && pxIsland->GetFirstRagdollNode() == NULL) return;


    if (pxIsland->m_pxPairingNode == NULL && pxIsland->GetFirstRagdollNode() == NULL)
    {
        bool bAllAsleep = true;
        for (Asura_Physics_Island_ObjectNode *pxNode = pxIsland->m_pxObjectNode; pxNode != NULL; pxNode = pxNode->m_pxNextNode)
        {
            const Asura_Physics_RigidBodyInstance *pxInstance = pxNode->m_pxData;

            if (!pxInstance->IsAsleep())
            {
                bAllAsleep = false;
                break;
            }
        }
        if (bAllAsleep) return;
    }











    Asura_Physics_Solver_Data *pxSolver = static_cast<Asura_Physics_Solver_Data *>(static_cast<void *>(Platform_GetSolverBuffer()));

    pxSolver->Reset();


    if (pxIsland->ShouldWakeAllObjects())
    {
        for (Asura_Physics_Island_ObjectNode *pxNode = pxIsland->m_pxObjectNode; pxNode != NULL; pxNode = pxNode->m_pxNextNode)
        {
            pxNode->m_pxData->WakeUp();
        }
    }

    Asura_Physics_Solver_Body *const pxBodies = pxSolver->GetBodiesArray();


    for (Asura_Physics_Island_ObjectNode *pxNode = pxIsland->m_pxObjectNode; pxNode != NULL; pxNode = pxNode->m_pxNextNode)
    {
        Asura_Physics_RigidBodyInstance *pxInstance = pxNode->m_pxData;

        Asura_Physics_Solver_Body &xBody = pxBodies[pxSolver->m_uNumberOfSolverBodies++];

        xBody.Initialise(pxInstance);

    }





    if (pxIsland->m_pxPairingNode != NULL)
    {
        for (Asura_Physics_Island_PairingNode *pxNode = pxIsland->m_pxPairingNode; pxNode != NULL; pxNode = pxNode->m_pxNextNode)
        {
            Asura_Physics_Pairing *pxPairing = pxNode->m_pxData;

            if (pxPairing != NULL)
            {
                pxSolver->FindSolverBody(pxPairing->GetInstanceA(), true);
                pxSolver->FindSolverBody(pxPairing->GetInstanceB(), true);
            }
        }
    }


    if (pxIsland->m_pxSingleBodyConstraintNode != NULL)
    {

        for (Asura_Physics_Island_SingleBodyConstraintNode *pxConstraintNode = pxIsland->m_pxSingleBodyConstraintNode; pxConstraintNode != NULL; pxConstraintNode = pxConstraintNode->m_pxNextNode)
        {
            const Asura_Physics_Constraint_OneBody *const pxConstraint = pxConstraintNode->m_pxData;

            if (pxConstraint != NULL)
            {
                pxSolver->FindSolverBody(pxConstraint->FindRigidBodyInstance(), true);
            }
        }
    }

    if (pxIsland->m_pxTwoBodyConstraintNode != NULL)
    {

        for (Asura_Physics_Island_TwoBodyConstraintNode *pxConstraintNode = pxIsland->m_pxTwoBodyConstraintNode; pxConstraintNode != NULL; pxConstraintNode = pxConstraintNode->m_pxNextNode)
        {
            const Asura_Physics_Constraint_TwoBody *const pxConstraint = pxConstraintNode->m_pxData;

            if (pxConstraint != NULL)
            {
                pxSolver->FindSolverBody(pxConstraint->FindRigidBodyInstanceA(), true);
                pxSolver->FindSolverBody(pxConstraint->FindRigidBodyInstanceB(), true);
            }
        }
    }








    if (pxIsland->GetFirstRagdollNode() != NULL)
    {
        for (Asura_Physics_Island_RagdollNode *pxNode = pxIsland->GetFirstRagdollNode(); pxNode != NULL; pxNode = pxNode->m_pxNextNode)
        {
            Asura_Physics_Ragdoll *const pxRagdoll = pxNode->m_pxData;

            if (pxRagdoll != NULL)
            {
                for (const Asura_Physics_Broadphase_Entry *pxEntry = pxRagdoll->GetCollisionList();
                     pxEntry != NULL; pxEntry = pxEntry->GetNextEntry())
                {
                    if (pxEntry->GetInstance() != NULL)
                    {
                        pxSolver->FindSolverBody(pxEntry->GetInstance(), true);
                    }
                }
            }
        }
    }

    const unsigned int uFirstRagdollBodyIndex = pxSolver->m_uNumberOfSolverBodies;

    if (pxIsland->GetFirstRagdollNode() != NULL)
    {
        for (Asura_Physics_Island_RagdollNode *pxNode = pxIsland->GetFirstRagdollNode(); pxNode != NULL; pxNode = pxNode->m_pxNextNode)
        {
            Asura_Physics_Ragdoll *const pxRagdoll = pxNode->m_pxData;

            if (pxRagdoll != NULL)
            {
                const unsigned int uNumberOfCollisionObjects = pxRagdoll->GetNumberOfObjects();

                for (unsigned int u = 0; u < uNumberOfCollisionObjects; u++)
                {
                    Asura_Physics_Solver_Body &xBody = pxBodies[pxSolver->m_uNumberOfSolverBodies++];
                    xBody.Initialise(&pxRagdoll->m_pxCollisionObjects[u]);

                    unsigned int uBytes = pxSolver->GetDataSize();
                    if (uBytes > (Platform_GetSolverBufferSize() * 3) / 4) break;
                }
            }
        }
    }









    { // PDB block +0x45E..+0x7AB, uBodyIndex
        if (pxIsland->m_pxPairingNode != NULL)
        {
            for (Asura_Physics_Island_PairingNode *pxNode = pxIsland->m_pxPairingNode; pxNode != NULL; pxNode = pxNode->m_pxNextNode)
            {
                Asura_Physics_Pairing *pxPairing = pxNode->m_pxData;


                if (pxPairing != NULL)
                {
                    pxPairing->Update(pxSolver);
                }

                unsigned int uBytes = pxSolver->GetDataSize();
                if (uBytes > (Platform_GetSolverBufferSize() * 3) / 4) break;
            }
        }


        Asura_Physics_Ragdoll_System::FindRagdollContacts(pxIsland, pxSolver);


        if (pxIsland->GetFirstRagdollNode() != NULL)
        {

            Asura_Physics_Solver_Body *pxCurrentRagdollBodies = pxSolver->GetBodiesArray() + uFirstRagdollBodyIndex;

            for (Asura_Physics_Island_RagdollNode *pxNode = pxIsland->GetFirstRagdollNode(); pxNode != NULL; pxNode = pxNode->m_pxNextNode)
            {
                Asura_Physics_Ragdoll *const pxRagdoll = pxNode->m_pxData;

                if (pxRagdoll != NULL)
                {
                    const unsigned int uNumberOfCollisionObjects = pxRagdoll->GetNumberOfObjects();


                    for (unsigned int u = 0; u < uNumberOfCollisionObjects; u++)
                    {
                        AddEnvironmentContacts(pxSolver, &pxRagdoll->m_pxCollisionObjects[u], &pxCurrentRagdollBodies[u]);

                        unsigned int uBytes = pxSolver->GetDataSize();
                        if (uBytes > (Platform_GetSolverBufferSize() * 3) / 4) break;
                    }


                    pxCurrentRagdollBodies += pxRagdoll->GetNumberOfObjects();
                }
            }
        }




        unsigned int uBodyIndex = 0;
        for (Asura_Physics_Island_ObjectNode *pxNode = pxIsland->m_pxObjectNode; pxNode != NULL; pxNode = pxNode->m_pxNextNode)
        {
            Asura_Physics_RigidBodyInstance *pxInstance = pxNode->m_pxData;

            if (pxInstance->IsDynamic() && !pxInstance->IsAsleep())
            {
                pxInstance->m_xContactClusterList.Reset();


                pxInstance->TestForNewContacts();

                { // PDB block +0x691..+0x757, pxCluster
                    for (const Asura_Physics_ContactCluster *pxCluster = pxInstance->m_xContactClusterList.GetFirstCluster(); pxCluster != NULL; pxCluster = pxCluster->GetNextCluster())
                    {
                        ASURA_ASSERT(pxInstance->GetBodyState() == pxBodies[uBodyIndex].m_pxParentBody, "Code bug: body mismatch");
                        AddEnvironmentContacts(pxSolver, pxInstance, &pxBodies[uBodyIndex], pxCluster);
                    } }



                if (pxInstance->IsActor())
                {
                    pxInstance->RelaxPositionConstraints();
                }
            }

            uBodyIndex++;

            unsigned int uBytes = pxSolver->GetDataSize();

            if (uBytes > (Platform_GetSolverBufferSize() * 3) / 4) break;
        }
    }

    Asura_Physics_Solver_ConeTwistConstraint *const pxConeTwistConstraints = pxSolver->GetConeTwistConstraints();


    if (pxIsland->GetFirstRagdollNode() != NULL)
    {

        Asura_Physics_Solver_Body *pxRagdollBodies = pxSolver->GetBodiesArray() + uFirstRagdollBodyIndex;

        for (Asura_Physics_Island_RagdollNode *pxNode = pxIsland->GetFirstRagdollNode(); pxNode != NULL; pxNode = pxNode->m_pxNextNode)
        {
            Asura_Physics_Ragdoll *const pxRagdoll = pxNode->m_pxData;

            if (pxRagdoll != NULL)
            {

                const unsigned int uNumberOfJoints = pxRagdoll->m_pxRagdollDesc->GetNumberOfJoints();

                for (unsigned int u = 0; u < uNumberOfJoints; u++)
                {

                    const Asura_Physics_Ragdoll_Desc_Joint &xJoint = pxRagdoll->m_pxRagdollDesc->GetJoint(u);

                    if (xJoint.IsValid())
                    {
                        Asura_Physics_Solver_ConeTwistConstraint &xContact = pxConeTwistConstraints[pxSolver->m_uNumberOfConeTwistConstraints++];

                        pxRagdoll->SetupConeTwist(xContact, xJoint, pxRagdollBodies);
                    }


                    unsigned int uBytes = pxSolver->GetDataSize();
                    if (uBytes > (Platform_GetSolverBufferSize() * 3) / 4) break;
                }


                pxRagdollBodies += pxRagdoll->GetNumberOfObjects();
            }
        }
    }


    if (pxIsland->m_pxTwoBodyConstraintNode != NULL)
    {

        for (Asura_Physics_Island_TwoBodyConstraintNode *pxConstraintNode = pxIsland->m_pxTwoBodyConstraintNode; pxConstraintNode != NULL; pxConstraintNode = pxConstraintNode->m_pxNextNode)
        {
            Asura_Physics_Constraint_TwoBody *const pxConstraint = pxConstraintNode->m_pxData;

            if (pxConstraint != NULL)
            {
                Asura_Physics_Solver_ConeTwistConstraint &xContact = pxConeTwistConstraints[pxSolver->m_uNumberOfConeTwistConstraints];

                const bool bValid = pxConstraint->SetupConeTwist(xContact, pxSolver);
                if (bValid)
                {
                    pxSolver->m_uNumberOfConeTwistConstraints++;
                }
            }

            unsigned int uBytes = pxSolver->GetDataSize();
            if (uBytes > (Platform_GetSolverBufferSize() * 3) / 4) break;
        }
    }


    Asura_Physics_Solver_SingleBodyConstraint *pxSingleBodyConstraints = pxSolver->GetSingleBodyConstraints();

    if (pxIsland->m_pxSingleBodyConstraintNode != NULL)
    {

        for (Asura_Physics_Island_SingleBodyConstraintNode *pxConstraintNode = pxIsland->m_pxSingleBodyConstraintNode; pxConstraintNode != NULL; pxConstraintNode = pxConstraintNode->m_pxNextNode)
        {
            Asura_Physics_Constraint_OneBody *const pxConstraint = pxConstraintNode->m_pxData;

            if (pxConstraint != NULL)
            {
                Asura_Physics_Solver_SingleBodyConstraint &xContact = pxSingleBodyConstraints[pxSolver->m_uNumberOfSingleBodyConstraints];

                Asura_Physics_Solver_Body *pxBody = pxSolver->FindSolverBody(pxConstraint->FindRigidBodyInstance(), false);

                ASURA_ASSERT(pxBody, "Failed to find solver body referenced by constraint");

                if (pxBody != NULL)
                {
                    pxConstraint->SetupConeTwist(xContact, pxBody);

                    pxSolver->m_uNumberOfSingleBodyConstraints++;
                }
            }

            unsigned int uBytes = pxSolver->GetDataSize();
            if (uBytes > (Platform_GetSolverBufferSize() * 3) / 4) break;
        }
    }



    if (pxIsland->GetFirstRagdollNode() != NULL)
    {

        Asura_Physics_Solver_Body *pxRagdollBodies = pxSolver->GetBodiesArray() + uFirstRagdollBodyIndex;


        for (Asura_Physics_Island_RagdollNode *pxNode = pxIsland->GetFirstRagdollNode(); pxNode != NULL; pxNode = pxNode->m_pxNextNode)
        {
            Asura_Physics_Ragdoll *const pxRagdoll = pxNode->m_pxData;

            if (pxRagdoll != NULL)
            {
                for (Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint> *pxItr = pxRagdoll->GetFirstConstraint(); pxItr != NULL; pxItr = pxItr->GetNext())
                {
                    Asura_Physics_Ragdoll_Constraint &xConstraint = pxItr->GetData();

                    Asura_Physics_Solver_SingleBodyConstraint &xSolverConstraint = pxSingleBodyConstraints[pxSolver->m_uNumberOfSingleBodyConstraints++];

                    pxRagdoll->SetupConstraint(xSolverConstraint, xConstraint, &pxRagdollBodies[pxItr->GetData().GetObjectIndex()]);
                }


                pxRagdollBodies += pxRagdoll->GetNumberOfObjects();
            }
        }
    }






    pxSolver->m_fAngularPositionCoefficient = Asura_Physics_Solver_ConeTwistConstraint::s_fAngularPositionCoefficient;
    pxSolver->m_fAngularVelocityCoefficient = Asura_Physics_Solver_ConeTwistConstraint::s_fAngularVelocityCoefficient;
    pxSolver->m_fLinearPositionCoefficient = Asura_Physics_Solver_ConeTwistConstraint::s_fLinearPositionCoefficient;
    pxSolver->m_fLinearVelocityCoefficient = Asura_Physics_Solver_ConeTwistConstraint::s_fLinearVelocityCoefficient;


    pxSolver->Finalise();

    ASURA_ASSERT(( pxSolver->GetDataSize() < Platform_GetSolverBufferSize() ), "Physics Solver Buffer full, expect broken behaviour");

    if (!Platform_SolveAllContacts(pxSolver))
    {
        Reference_SolveAllContacts(pxSolver);
    }

}
// match: 0x011334B0
void Asura_Physics_Solver::SolveRagdoll(Asura_Physics_Ragdoll *pxRagdoll)
{
    Asura_Physics_Solver_Data *pxSolver = static_cast<Asura_Physics_Solver_Data *>(static_cast<void *>(Platform_GetSolverBuffer()));
    pxSolver->Reset();

    Asura_Physics_Solver_Body *pxBodies = pxSolver->GetBodiesArray();
    const unsigned int uNumberOfCollisionObjects = pxRagdoll->m_pxRagdollDesc->GetNumberOfCollisionObjects();
    for (unsigned int u = 0; u < uNumberOfCollisionObjects; u++)
    {
        Asura_Physics_Solver_Body &xBody = pxBodies[pxSolver->m_uNumberOfSolverBodies++];
        xBody.Initialise(&pxRagdoll->m_pxCollisionObjects[u]);
    }
    {
        for (unsigned int u = 0; u < uNumberOfCollisionObjects; u++)
        {
            AddEnvironmentContacts(pxSolver, &pxRagdoll->m_pxCollisionObjects[u], &pxBodies[u]);
            unsigned int uBytes = pxSolver->GetDataSize();
            if (uBytes > (Platform_GetSolverBufferSize() * 3) / 4) break;



        }
    }
    {
        Asura_Physics_Solver_ConeTwistConstraint *pxConeTwistConstraints = pxSolver->GetConeTwistConstraints();
        const unsigned int uNumberOfJoints = pxRagdoll->m_pxRagdollDesc->GetNumberOfJoints();
        for (unsigned int u = 0; u < uNumberOfJoints; u++)
        {
            const Asura_Physics_Ragdoll_Desc_Joint &xJoint = pxRagdoll->m_pxRagdollDesc->GetJoint(u);
            if (!xJoint.IsValid())
            {
                continue;
            }
            Asura_Physics_Solver_ConeTwistConstraint &xContact = pxConeTwistConstraints[pxSolver->m_uNumberOfConeTwistConstraints++];
            pxRagdoll->SetupConeTwist(xContact, xJoint, pxBodies);
        }
    }

    {
        Asura_Physics_Solver_SingleBodyConstraint *pxSingleBodyConstraints = pxSolver->GetSingleBodyConstraints();
        for (Asura_Physics_Constraint_ListNode<Asura_Physics_Ragdoll_Constraint> *pxItr = pxRagdoll->GetFirstConstraint(); pxItr != NULL; pxItr = pxItr->GetNext())
        {
            Asura_Physics_Ragdoll_Constraint &xConstraint = pxItr->GetData();
            Asura_Physics_Solver_SingleBodyConstraint &xSolverConstraint = pxSingleBodyConstraints[pxSolver->m_uNumberOfSingleBodyConstraints++];
            pxRagdoll->SetupConstraint(xSolverConstraint, xConstraint, &pxBodies[pxItr->GetData().GetObjectIndex()]);
        }
    }

    pxSolver->m_uUseClampedContactSolver = 1;
    pxSolver->Finalise();

    if (!Platform_SolveAllContacts(pxSolver))
    {
        Reference_SolveAllContacts(pxSolver);
    }
}
















// match: 0x011337C0
void Asura_Physics_Solver::AddEnvironmentContacts(Asura_Physics_Solver_Data *pxSolver, Asura_Physics_Ragdoll_CollisionObject *pxInstance, Asura_Physics_Solver_Body *pxBody)
{
    ASURA_ASSERT(pxSolver->m_uNumberOfConeTwistConstraints == 0, "Environment contacts must be added before ConeTwist constraints");
    ASURA_ASSERT(pxSolver->m_uNumberOfSingleBodyConstraints == 0, "Environment contacts must be added before SingleBody constraints");

    ASURA_ASSERT(pxInstance->GetBodyState() == pxBody->m_pxParentBody, "Ragdoll - solver Body mismatch");

    Asura_Physics_Solver_SingleBodyContact *const pxSingleBodyContacts = pxSolver->GetSingleBodyContacts();
    const Asura_AVector3 &xInstancePosition = pxInstance->GetPosition();
    for (const Asura_Physics_ContactCluster *pxCluster = pxInstance->m_xContactClusterList.GetFirstCluster(); pxCluster != NULL; pxCluster = pxCluster->GetNextCluster())
    {
        const Asura_AVector3 &xNormal = pxCluster->GetContactNormal();
        const float fPenetration = pxCluster->GetPlanePenetrationConstant() - (xInstancePosition * xNormal);
        const unsigned int uNumberOfContacts = pxCluster->GetNumberOfContacts();
        for (unsigned int v = 0; v < uNumberOfContacts; v++)
        {
            Asura_AVector3 xRel = pxCluster->GetContactPosition(v) - xInstancePosition;
            Asura_Physics_Solver_SingleBodyContact &xContact = pxSingleBodyContacts[pxSolver->m_uNumberOfSingleBodyContacts++];
            AddContact(xContact, pxBody, xRel, xNormal, fPenetration);
            xContact.m_bSolveClamped = true;
        }
    }
}








// match: 0x01133BC0
void Asura_Physics_Solver::AddEnvironmentContacts(Asura_Physics_Solver_Data *pxSolver, Asura_Physics_RigidBodyInstance *pxInstance, Asura_Physics_Solver_Body *pxBody, const Asura_Physics_ContactCluster *pxCluster)
{
    ASURA_ASSERT(pxSolver->m_uNumberOfConeTwistConstraints == 0, "Environment contacts must be added before ConeTwist constraints");
    ASURA_ASSERT(pxSolver->m_uNumberOfSingleBodyConstraints == 0, "Environment contacts must be added before SingleBody constraints");

    ASURA_ASSERT(pxInstance->GetBodyState() == pxBody->m_pxParentBody, "Rigidbody - solver Body mismatch");

    Asura_AVector3 xCentreOfMass;
    if (pxInstance->IsActor() && pxInstance->GetActorMoveAsVehicle())
    {
        pxInstance->CalculateRenderingPosition();
        xCentreOfMass = pxInstance->m_xInstancePosition;
    }
    else
    {
        xCentreOfMass = pxInstance->m_xBodyState.m_xCentreOfMass;
    }

    const Asura_AVector3 &xNormal = pxCluster->GetContactNormal();
    const float fPenetration = pxCluster->GetPlanePenetrationConstant() - (pxInstance->m_xBodyState.m_xCentreOfMass * xNormal);
    const unsigned int uNumberOfContacts = pxCluster->GetNumberOfContacts();

    Asura_Physics_Solver_SingleBodyContact *pxSingleBodyContacts = pxSolver->GetSingleBodyContacts();
    for (unsigned int u = 0; u < uNumberOfContacts; u++)
    {
        Asura_AVector3 xRel = pxCluster->GetContactPosition(u) - xCentreOfMass;
        Asura_Physics_Solver_SingleBodyContact &xContact = pxSingleBodyContacts[pxSolver->m_uNumberOfSingleBodyContacts++];
        AddContact(xContact, pxBody, xRel, xNormal, fPenetration);
        const unsigned int uBytes = pxSolver->GetDataSize();
        if (uBytes > (Platform_GetSolverBufferSize() * 3) / 4)
        {
            return;
        }
    }
}






// match: 0x01133F20
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Physics_Solver::AddContact(Asura_Physics_Solver_SingleBodyContact &xContact, Asura_Physics_Solver_Body *pxBody, const Asura_AVector3 &xRel, const Asura_AVector3 &xNormal, float fPenetration)
{
    fPenetration = Asura_Maths::Max<float>(fPenetration, 0.0f);

    bool bInelastic = false;
    const float fElasticity = bInelastic ? 0.0f : pxBody->m_fElasticity;

    const Asura_AMatrix3x3 &xInvInertiaTensor = pxBody->m_xInvInertiaTensor;

    xContact.m_pxBody = pxBody;

    xContact.m_xRel = xRel;
    xContact.m_xNormal = xNormal;

    Asura_AVector3 xVelocity;
    xVelocity = pxBody->m_xLinearVelocity + (pxBody->m_xAngularVelocity ^ xRel);

    const float fNormalVelocity = xVelocity * xNormal;


    xContact.m_fInvJacobianDiagonal_Normal = Asura_Physics_Solver_SingleBodyContact::CalculateJacobian(xRel, xNormal, xInvInertiaTensor, pxBody->m_fInvMass);

    xContact.m_fPenetration = fPenetration * 0.4f;
    xContact.m_fRestitution = Asura_Maths::Max<float>(0.0f, -fNormalVelocity * fElasticity);



    if (xContact.m_fRestitution > xContact.m_fPenetration) {

        xContact.m_fPenetration = 0.0f;
    }




    Asura_AVector3 xTangent = xVelocity - (xNormal * fNormalVelocity);

    float fTangentialSpeed = xTangent.NormaliseReturningMagnitude();


    if (fTangentialSpeed > 0.0f) { // RULE-EXCEPTION: R17, the target jumps over the else from here (+0x1F1, line 660); lines 658 and 659 have no entry


    } else {







        if (xNormal.GetZ() == 0.0f && xNormal.GetX() == 0.0f) {

            xTangent = Asura_AVector3(-xNormal.GetY(), xNormal.GetX(), 0.0f);

        } else {

            xTangent = Asura_AVector3(xNormal.GetZ(), 0.0f, -xNormal.GetX());
        }
        xTangent.Normalise();
    }

    Asura_AVector3 xBinormal = xTangent ^ xNormal;


    xContact.m_fInvJacobianDiagonal_Tangent = Asura_Physics_Solver_SingleBodyContact::CalculateJacobian(xRel, xTangent, xInvInertiaTensor, pxBody->m_fInvMass);
    xContact.m_xTangent = xTangent;

    xContact.m_fInvJacobianDiagonal_Binormal = Asura_Physics_Solver_SingleBodyContact::CalculateJacobian(xRel, xBinormal, xInvInertiaTensor, pxBody->m_fInvMass);
    xContact.m_xBinormal = xBinormal;


    xContact.m_xAngularComponent_Normal = (xRel ^ xNormal) * xInvInertiaTensor;
    xContact.m_xAngularComponent_Tangent = (xRel ^ xTangent) * xInvInertiaTensor;
    xContact.m_xAngularComponent_Binormal = (xRel ^ xBinormal) * xInvInertiaTensor;

    xContact.m_fAccumulatedImpulse_Normal = 0.0f;
    xContact.m_fAccumulatedImpulse_Tangent = 0.0f;
    xContact.m_fAccumulatedImpulse_Binormal = 0.0f;

    xContact.m_fAccumulatedSeparationImpulse_Normal = 0.0f;

    xContact.m_bSolveClamped = false;
}
// match: 0x011345D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Physics_Solver_Data::AddPairingContact(Asura_Physics_Solver_Body *pxBodyA, const Asura_AVector3 &xRelA, Asura_Physics_Solver_Body *pxBodyB, const Asura_AVector3 &xRelB, const Asura_AVector3 &xNormal, float fPenetration)
{
    ASURA_ASSERT(m_uNumberOfSingleBodyContacts == 0, "Pairing contacts must be added before SingleBody contacts");
    ASURA_ASSERT(m_uNumberOfConeTwistConstraints == 0, "Pairing contacts must be added before ConeTwist constraints");
    ASURA_ASSERT(m_uNumberOfSingleBodyConstraints == 0, "Pairing contacts must be added before SingleBody constraints");

    fPenetration = Asura_Maths::Max<float>(fPenetration, 0.0f);

    bool bInelastic = false;
    const float fElasticity = bInelastic ? 0.0f : (pxBodyA->m_fElasticity * pxBodyB->m_fElasticity);

    const Asura_AMatrix3x3 &xInvInertiaTensorA = pxBodyA->m_xInvInertiaTensor;
    const Asura_AMatrix3x3 &xInvInertiaTensorB = pxBodyB->m_xInvInertiaTensor;

    Asura_Physics_Solver_PairingContact *pxPairingContacts = GetPairingContactsArray();

    Asura_Physics_Solver_PairingContact &xContact = pxPairingContacts[m_uNumberOfPairingContacts++];

    xContact.m_pxBodyA = pxBodyA;
    xContact.m_pxBodyB = pxBodyB;

    xContact.m_xRelA = xRelA;
    xContact.m_xRelB = xRelB;
    xContact.m_xNormal = xNormal;

    Asura_AVector3 xVelocity;
    xVelocity = pxBodyA->m_xLinearVelocity + (pxBodyA->m_xAngularVelocity ^ xRelA);
    xVelocity -= pxBodyB->m_xLinearVelocity + (pxBodyB->m_xAngularVelocity ^ xRelB);

    const float fNormalVelocity = xVelocity * xNormal;


    xContact.m_fInvJacobianDiagonal_Normal = Asura_Physics_Solver_PairingContact::CalculateJacobian(xRelA, xRelB, xNormal, xInvInertiaTensorA, pxBodyA->m_fInvMass, xInvInertiaTensorB, pxBodyB->m_fInvMass);

    xContact.m_fPenetration = fPenetration * 0.4f;
    xContact.m_fRestitution = Asura_Maths::Max<float>(0.0f, -fNormalVelocity * fElasticity);



    if (xContact.m_fRestitution > xContact.m_fPenetration) {

        xContact.m_fPenetration = 0.0f;
    }




    Asura_AVector3 xTangent = xVelocity - (xNormal * fNormalVelocity);

    float fTangentialSpeed = xTangent.NormaliseReturningMagnitude();

    if (fTangentialSpeed > 0.000001f) { // RULE-EXCEPTION: R17, the target jumps over the else from here (+0x385, line 757); lines 755 and 756 have no entry


    } else {







        if (xNormal.GetZ() == 0.0f && xNormal.GetX() == 0.0f) {

            xTangent = Asura_AVector3(-xNormal.GetY(), xNormal.GetX(), 0.0f);

        } else {

            xTangent = Asura_AVector3(xNormal.GetZ(), 0.0f, -xNormal.GetX());
        }
        xTangent.Normalise();
    }

    Asura_AVector3 xBinormal = xTangent ^ xNormal;


    xContact.m_fInvJacobianDiagonal_Tangent = Asura_Physics_Solver_PairingContact::CalculateJacobian(xRelA, xRelB, xTangent, xInvInertiaTensorA, pxBodyA->m_fInvMass, xInvInertiaTensorB, pxBodyB->m_fInvMass);
    xContact.m_xTangent = xTangent;

    xContact.m_fInvJacobianDiagonal_Binormal = Asura_Physics_Solver_PairingContact::CalculateJacobian(xRelA, xRelB, xBinormal, xInvInertiaTensorA, pxBodyA->m_fInvMass, xInvInertiaTensorB, pxBodyB->m_fInvMass);
    xContact.m_xBinormal = xBinormal;


    xContact.m_xAngularComponentBodyA_Normal = (xRelA ^ xNormal) * xInvInertiaTensorA;
    xContact.m_xAngularComponentBodyA_Tangent = (xRelA ^ xTangent) * xInvInertiaTensorA;
    xContact.m_xAngularComponentBodyA_Binormal = (xRelA ^ xBinormal) * xInvInertiaTensorA;

    xContact.m_xAngularComponentBodyB_Normal = (xRelB ^ xNormal) * xInvInertiaTensorB;
    xContact.m_xAngularComponentBodyB_Tangent = (xRelB ^ xTangent) * xInvInertiaTensorB;
    xContact.m_xAngularComponentBodyB_Binormal = (xRelB ^ xBinormal) * xInvInertiaTensorB;


    xContact.m_fAccumulatedImpulse_Normal = 0.0f;
    xContact.m_fAccumulatedImpulse_Tangent = 0.0f;
    xContact.m_fAccumulatedImpulse_Binormal = 0.0f;

    xContact.m_fAccumulatedSeparationImpulse_Normal = 0.0f;
}
// match: 0x01135020
void Asura_Physics_Solver::Reference_SolveAllContacts(Asura_Physics_Solver_Data *pxSolver)
{
    unsigned int uNumberOfSolverBodies = pxSolver->m_uNumberOfSolverBodies;
    unsigned int uNumberOfPairingContacts = pxSolver->m_uNumberOfPairingContacts;
    unsigned int uNumberOfSingleBodyContacts = pxSolver->m_uNumberOfSingleBodyContacts;
    unsigned int uNumberOfConeTwistConstraints = pxSolver->m_uNumberOfConeTwistConstraints;
    unsigned int uNumberOfSingleBodyConstraints = pxSolver->m_uNumberOfSingleBodyConstraints;

    if (uNumberOfPairingContacts == 0 && uNumberOfSingleBodyContacts == 0 && uNumberOfConeTwistConstraints == 0 && uNumberOfSingleBodyConstraints == 0)
    {
        return;
    }

    Asura_Physics_Solver_Body *pxBodies = static_cast<Asura_Physics_Solver_Body *>(static_cast<void *>(pxSolver + 1));
    Asura_Physics_Solver_PairingContact *pxPairingContacts = static_cast<Asura_Physics_Solver_PairingContact *>(static_cast<void *>(pxBodies + uNumberOfSolverBodies));
    Asura_Physics_Solver_SingleBodyContact *pxSingleBodyContacts = static_cast<Asura_Physics_Solver_SingleBodyContact *>(static_cast<void *>(pxPairingContacts + uNumberOfPairingContacts));
    Asura_Physics_Solver_ConeTwistConstraint *pxConeTwistConstraints = static_cast<Asura_Physics_Solver_ConeTwistConstraint *>(static_cast<void *>(pxSingleBodyContacts + uNumberOfSingleBodyContacts));
    Asura_Physics_Solver_SingleBodyConstraint *pxSingleBodyConeTwistConstraints = static_cast<Asura_Physics_Solver_SingleBodyConstraint *>(static_cast<void *>(pxConeTwistConstraints + uNumberOfConeTwistConstraints));

    for (unsigned int u = 0; u < uNumberOfConeTwistConstraints; u++)
    {
        pxConeTwistConstraints[u].CalculateJacobians();
    }
    for (unsigned int u = 0; u < uNumberOfSingleBodyConstraints; u++)
    {
        pxSingleBodyConeTwistConstraints[u].CalculateJacobians();
    }

    const unsigned int uNumberOfIterations = 20;
    for (unsigned int uIterations = 0; uIterations < uNumberOfIterations; uIterations++)
    {
        for (unsigned int u = 0; u < uNumberOfConeTwistConstraints; u++)
        {
            Asura_Physics_Solver_ConeTwistConstraint::Solve(pxConeTwistConstraints[u]);
        }
        for (unsigned int u = 0; u < uNumberOfSingleBodyConstraints; u++)
        {
            Asura_Physics_Solver_SingleBodyConstraint::Solve(pxSingleBodyConeTwistConstraints[u]);
        }
        for (unsigned int u = 0; u < uNumberOfPairingContacts; u++)
        {
            Asura_Physics_Solver_PairingContact &xContact = pxPairingContacts[u];
            Asura_Physics_Solver_PairingContact::Solve_LowPenetration(xContact);
        }
        for (unsigned int u = 0; u < uNumberOfSingleBodyContacts; u++)
        {
            Asura_Physics_Solver_SingleBodyContact &xContact = pxSingleBodyContacts[u];
            Asura_Physics_Solver_SingleBodyContact::Solve(xContact);
        }
        for (unsigned int u = 0; u < uNumberOfPairingContacts; u++)
        {
            Asura_Physics_Solver_PairingContact &xContact = pxPairingContacts[u];
            if (xContact.m_fPenetration >= fHIGH_PENETRATION_THRESHOLD)
            {
                Asura_Physics_Solver_PairingContact::Solve_HighPenetration(xContact);
            }
        }
        for (unsigned int u = 0; u < uNumberOfSingleBodyContacts; u++)
        {
            Asura_Physics_Solver_SingleBodyContact &xContact = pxSingleBodyContacts[u];
            if (!xContact.m_bSolveClamped && xContact.m_fPenetration >= fHIGH_PENETRATION_THRESHOLD)
            {
                Asura_Physics_Solver_SingleBodyContact::Solve_HighPenetration(xContact);
            }
        }
    }

    for (unsigned int u = 0; u < uNumberOfSolverBodies; u++)
    {
        pxBodies[u].WriteBack();
    }
}

// match: 0x01139070
void Asura_Physics_Solver_Body::Initialise(Asura_Physics_RigidBodyInstance *pxBody)
{
    m_xInvInertiaTensor = pxBody->GetInvInertiaTensorDiagonal();
    pxBody->GetVelocitiesOfBody(m_xLinearVelocity, m_xAngularVelocity);
    m_xSeparationLinearVelocity.Zero();
    m_xSeparationAngularVelocity.Zero();
    m_fInvMass = pxBody->GetInvMass(true);
    m_fElasticity = pxBody->GetElasticity();
    m_fFriction = pxBody->GetFriction();
    m_pxParentBody = pxBody->GetBodyState();
}

// match: 0x011391D0
void Asura_Physics_Solver_Body::Initialise(Asura_Physics_Ragdoll_CollisionObject *pxObject)
{
    m_xInvInertiaTensor = pxObject->GetWorldInvInertiaTensor();
    m_xLinearVelocity = pxObject->GetLinearVelocity();
    m_xAngularVelocity = pxObject->GetAngularVelocity();
    m_xSeparationLinearVelocity.Zero();
    m_xSeparationAngularVelocity.Zero();
    m_fInvMass = pxObject->GetInvMass();
    m_fElasticity = 0.0f;
    m_fFriction = 4.0f;
    m_pxParentBody = pxObject->GetBodyState();
}

// match: 0x011392D0
void Asura_Physics_Solver_Body::WriteBack()
{
    if (m_fInvMass == 0.0f)
    {
        return;
    }
    m_pxParentBody->m_xLinearVelocity = m_xLinearVelocity;
    m_pxParentBody->m_xAngularVelocity = m_xAngularVelocity;
    m_pxParentBody->Integrate(m_xSeparationLinearVelocity, m_xSeparationAngularVelocity);
}
