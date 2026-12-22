#include "Physics/Asura_Physics_Pairing.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_CCD.h"
#include "Physics/Asura_Physics_CollisionFX_Report.h"
#include "Physics/Asura_Physics_CollisionMesh.h"
#include "Physics/Asura_Physics_Island.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics_RigidBodyDefinition.h"
#include "Physics/Asura_Physics_Solver.h"
#include "Core/Asura_Timers.h"

// data: 0x01993DE8
const float fASURA_PHYSICS_PAIRING_EXTRA_SEPARATION = 0.001f;

// data: 0x01BD16E8
unsigned int Asura_Physics_Pairing::s_uNumberOfActivePairings = 0;

// pdbx: 0x1CFB1, 48 bytes
class PairingVelocityConstraint {
public:
    /* 0x0000 */ Asura_AVector3 m_xRelA;
    /* 0x0010 */ Asura_AVector3 m_xRelB;
    /* 0x0020 */ float m_fRequiredNormalSpeed;
    /* 0x0024 */ float m_fInvNormalDenom;
};

// data: 0x01BD16FC
Asura_MempoolHashListTemplate<Asura_Physics_Pairing> Asura_Physics_Pairing::s_xPairingsList(16);





// match: 0x01103100
Asura_Physics_Pairing *Asura_Physics_Pairing::GetOrCreatePairing(Asura_Physics_RigidBodyInstance *pxInstanceA, Asura_Physics_RigidBodyInstance *pxInstanceB, bool bAssignIslands)
{

    if (pxInstanceA->IsIgnore()) return NULL;
    if (pxInstanceA->m_iHandleToIgnore == pxInstanceB->GetHandle()) return NULL;

    if (pxInstanceB->IsIgnore()) return NULL;
    if (pxInstanceB->m_iHandleToIgnore == pxInstanceA->GetHandle()) return NULL;

    if (!pxInstanceA->CollisionGroupsAllowCollision(pxInstanceB)) return NULL;


    if (!pxInstanceA->m_xBoundingBox.Intersects(pxInstanceB->m_xBoundingBox))
    {
        return NULL;
    }

    unsigned int uHash = pxInstanceA->GetHandle() + (pxInstanceB->GetHandle() << 16);




    bool bNewNodeCreated = false;
    Asura_Physics_Pairing *pxPairing = s_xPairingsList.AddNode(uHash, bNewNodeCreated);


    if (pxPairing == NULL) return NULL;

    pxPairing->m_uLastUpdateStamp = Asura_Physics_System::GetPhysicsUpdateCount();
    pxPairing->m_uPairingHashID = uHash;

    if (bAssignIslands)
    {
        Asura_Physics_Island::AssignSameIsland(pxInstanceA, pxInstanceB, pxPairing);
    }


    if (bNewNodeCreated)
    {
        s_uNumberOfActivePairings++;

        pxPairing->m_pxInstanceA = pxInstanceA;

        pxPairing->m_pxInstanceB = pxInstanceB;

        pxPairing->m_uFXReportStamp = 0xFFFFFFFF;

    } else {


        ASURA_ASSERT(pxPairing->m_pxInstanceA == pxInstanceA, "instance mismatch");
        ASURA_ASSERT(pxPairing->m_pxInstanceB == pxInstanceB, "instance mismatch");
    }



    const float fTotalInvMass = pxInstanceA->GetInvMass(true) + pxInstanceB->GetInvMass(true);

    if (fTotalInvMass > 0.0f)
    {
        pxPairing->m_fMassCoefficient = 1.0f / fTotalInvMass;

    } else {


        ASURA_ASSERT(fTotalInvMass > 0.0f, "Two objects with infinite mass!");

        pxPairing->m_fMassCoefficient = 0.0f;
    }

    return pxPairing;
}


// match: 0x01103840
void Asura_Physics_Pairing::RemoveBrokenParings()
{
    s_xPairingsList.RemoveBrokenParings();
}

// match: 0x01103890
bool Asura_Physics_Pairing::Update(Asura_Physics_Solver_Data *pxSolver)
{
    m_pxSolver = pxSolver;


    if (m_pxInstanceA->IsAsleep() && m_pxInstanceB->IsAsleep()) return false;





    if (m_pxInstanceA->IsIgnore() || m_pxInstanceB->IsIgnore()) return true;


    if (!m_pxInstanceA->m_xBoundingBox.Intersects(m_pxInstanceB->m_xBoundingBox))
    {

        return true;
    }




















    const Asura_CollisionMesh *pxMeshA = m_pxInstanceA->GetDefinition()->GetCollisionMesh();
    const Asura_CollisionMesh *pxMeshB = m_pxInstanceB->GetDefinition()->GetCollisionMesh();

    if (m_pxInstanceA->GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_POLYGONAL && pxMeshA == NULL)
    {
        ASURA_ASSERTF(false, "Physics object set to use POLYGONAL proxy but has no collision mesh. Associated Entity guid is: %d", m_pxInstanceA->GetAssociatedEntityGuid());
        return true;
    }

    if (m_pxInstanceB->GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_POLYGONAL && pxMeshB == NULL)
    {
        ASURA_ASSERTF(false, "Physics object set to use POLYGONAL proxy but has no collision mesh. Associated Entity guid is: %d", m_pxInstanceB->GetAssociatedEntityGuid());
        return true;
    }


    if (m_pxInstanceA->GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_POLYGONAL)
    {
        return !FindContactPoints_MPR_Concave(m_pxInstanceA, m_pxInstanceB);

    } else if (m_pxInstanceB->GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_POLYGONAL) {

        return !FindContactPoints_MPR_Concave(m_pxInstanceB, m_pxInstanceA);
    }
    else if (m_pxInstanceA->GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_OBB &&
        m_pxInstanceB->GetCollisionProxy() == Asura_Physics_RigidBodyInstance::COLLISION_PROXY_OBB &&

        !m_pxInstanceA->IsActor() && !m_pxInstanceB->IsActor())
    {
        return !FindContactPoints_SweptOBBs();
    }
    else return !FindContactPoints_MPR();


}

// match: 0x01103C20
void Asura_Physics_Pairing::OnDeletion(bool bWakeObjects)
{
    s_uNumberOfActivePairings--;

    if (bWakeObjects)
    {
        m_pxInstanceA->WakeUp();
        m_pxInstanceB->WakeUp();
    }















}
// match: 0x01103CA0
bool Asura_Physics_Pairing::UsesInstance(const Asura_Physics_RigidBodyInstance *pxInstance) const
{
    return (pxInstance == m_pxInstanceA || pxInstance == m_pxInstanceB);
}











// match: 0x01103D20
// stop: SSE-aligned frame $T temp-slot layout diff (exact 3695 bytes)
void Asura_Physics_Pairing::CalculateCollisionResponses(unsigned int uNumberOfContacts, const Asura_AVector3 *pxContactsOnA, const Asura_AVector3 *pxContactsOnB, const Asura_AVector3 &xAxis)
{

    if (m_pxInstanceB->IsActor() && m_pxInstanceA->IsDynamic() && !m_pxInstanceA->IsActor() && m_pxInstanceA->GetActorsDontPushMe())
    {
        CalculateCollisionResponses(m_pxInstanceA, m_pxInstanceB, uNumberOfContacts, pxContactsOnA, xAxis);
        return;

    } else if (m_pxInstanceA->IsActor() && m_pxInstanceB->IsDynamic() && !m_pxInstanceB->IsActor() && m_pxInstanceB->GetActorsDontPushMe()) {

        CalculateCollisionResponses(m_pxInstanceB, m_pxInstanceA, uNumberOfContacts, pxContactsOnB, -xAxis);
        return;
    }

    PairingVelocityConstraint axContact[10];

    Asura_AVector3 xCentreA;
    Asura_AVector3 xCentreB;

    xCentreA.Zero();
    xCentreB.Zero();

    float fNumVerts = 0.0f;

    Asura_AMatrix3x3 xInvInertiaTensorA = m_pxInstanceA->GetInvInertiaTensorDiagonal();
    Asura_AMatrix3x3 xInvInertiaTensorB = m_pxInstanceB->GetInvInertiaTensorDiagonal();


    float fElasticity = Asura_Maths::Sqrt(m_pxInstanceA->GetElasticity() * m_pxInstanceB->GetElasticity());
    float fFriction = Asura_Maths::Sqrt(m_pxInstanceA->GetFriction() * m_pxInstanceB->GetFriction());

    fFriction = Asura_Maths::Min<float>(1.0f, fFriction);
    float fFrictionNormalImpulse = 0.0f;

    for (unsigned int u = 0; u < uNumberOfContacts; u++)
    {
        PairingVelocityConstraint &xContact = axContact[u];

        xContact.m_xRelA = pxContactsOnA[u] - m_pxInstanceA->m_xBodyState.m_xCentreOfMass;
        xContact.m_xRelB = pxContactsOnB[u] - m_pxInstanceB->m_xBodyState.m_xCentreOfMass;

        {
            Asura_AVector3 xDenomA = xContact.m_xRelA ^ xAxis;
            Asura_AVector3 xDenomB = xContact.m_xRelB ^ xAxis;

            xDenomA = xDenomA * xInvInertiaTensorA;
            xDenomB = xDenomB * xInvInertiaTensorB;

            Asura_AVector3 xDenom = (xDenomA ^ xContact.m_xRelA) + (xDenomB ^ xContact.m_xRelB);

            xContact.m_fInvNormalDenom = (m_pxInstanceA->GetInvMass(true) + m_pxInstanceB->GetInvMass(true)) + (xDenom * xAxis);

            if (xContact.m_fInvNormalDenom != 0.0f)
            {
                xContact.m_fInvNormalDenom = 1.0f / xContact.m_fInvNormalDenom;
            }




        }
        Asura_AVector3 xRelVelocity;
        {
            Asura_AVector3 xVelB;

            m_pxInstanceA->CalculateVelocityOfRelativePointOnBody(xContact.m_xRelA, xRelVelocity);
            m_pxInstanceB->CalculateVelocityOfRelativePointOnBody(xContact.m_xRelB, xVelB);

            xRelVelocity -= xVelB;

        }
        float fNormalVelocity = xRelVelocity * xAxis;



        if (fNormalVelocity < 0.0f)
        {
            float fLocalElasticity = fElasticity;


            xContact.m_fRequiredNormalSpeed = -fNormalVelocity * fLocalElasticity;

            fFrictionNormalImpulse += (-fNormalVelocity * (1.0f + fLocalElasticity)) * xContact.m_fInvNormalDenom;

            xCentreA += pxContactsOnA[u];
            xCentreB += pxContactsOnB[u];
            fNumVerts += 1.0f;

        } else {

            xContact.m_fRequiredNormalSpeed = fNormalVelocity;
        }

    }

    if (fNumVerts == 0.0f) return;


    if (ShouldAddCollisionFXReport())
    {
        Asura_AVector3 xCentre = xCentreA + xCentreB;
        xCentre /= (fNumVerts * 2.0f);

        AddCollisionFXReport(xCentre, xAxis);
    }



    const unsigned int uPAIRING_ITERATIONS = 10;
    for (unsigned int uIterations = 0; uIterations < uPAIRING_ITERATIONS; uIterations++)
    {
        bool bSatisfied = true;
        for (unsigned int u = 0; u < uNumberOfContacts; u++)
        {
            PairingVelocityConstraint &xContact = axContact[u];

            if (xContact.m_fInvNormalDenom == 0.0f) continue;



            Asura_AVector3 xRelVelocity;
            {
                Asura_AVector3 xVelB;

                m_pxInstanceA->CalculateVelocityOfRelativePointOnBody(xContact.m_xRelA, xRelVelocity);
                m_pxInstanceB->CalculateVelocityOfRelativePointOnBody(xContact.m_xRelB, xVelB);

                xRelVelocity -= xVelB;
            }
            float fNormalVelocity = xRelVelocity * xAxis;

            {
                float fNumerator = xContact.m_fRequiredNormalSpeed - fNormalVelocity;


                    {
                    bSatisfied = false;

                    float fNormalImpulse = fNumerator * xContact.m_fInvNormalDenom;

                    Asura_AVector3 xImpulse = xAxis * fNormalImpulse;

                    m_pxInstanceA->ApplyImpulseAtRelativePosition(xContact.m_xRelA, xImpulse);

                    xImpulse = -xImpulse;

                    m_pxInstanceB->ApplyImpulseAtRelativePosition(xContact.m_xRelB, xImpulse);
                    }
            }
        }

        if (bSatisfied) break;
    }


    if (m_pxInstanceA->m_xBodyState.m_xAngularVelocity.Magnitude() < 0.0001f)
    {
        m_pxInstanceA->m_xBodyState.m_xAngularVelocity.Zero();
    }
    if (m_pxInstanceA->m_xBodyState.m_xLinearVelocity.Magnitude() < 0.0001f)
    {
        m_pxInstanceA->m_xBodyState.m_xLinearVelocity.Zero();
    }

    if (m_pxInstanceB->m_xBodyState.m_xAngularVelocity.Magnitude() < 0.0001f)
    {
        m_pxInstanceB->m_xBodyState.m_xAngularVelocity.Zero();
    }
    if (m_pxInstanceB->m_xBodyState.m_xLinearVelocity.Magnitude() < 0.0001f)
    {
        m_pxInstanceB->m_xBodyState.m_xLinearVelocity.Zero();
    }



    if (fNumVerts != 0.0f)
    {
        xCentreA /= fNumVerts;
        xCentreB /= fNumVerts;

        Asura_AVector3 xRelA = xCentreA - m_pxInstanceA->m_xBodyState.m_xCentreOfMass;
        Asura_AVector3 xRelB = xCentreB - m_pxInstanceB->m_xBodyState.m_xCentreOfMass;

        Asura_AVector3 xRelVelocity;
        {
            Asura_AVector3 xVelB;

            m_pxInstanceA->CalculateVelocityOfRelativePointOnBody(xRelA, xRelVelocity);
            m_pxInstanceB->CalculateVelocityOfRelativePointOnBody(xRelB, xVelB);

            xRelVelocity -= xVelB;


        }
        float fNormalVelocity = xRelVelocity * xAxis;

        Asura_AVector3 xTangent = xRelVelocity - (xAxis * fNormalVelocity);
        float fTangentialSpeed = xTangent.NormaliseReturningMagnitude();



        {
            Asura_AVector3 xDenomA = xRelA ^ xTangent;
            Asura_AVector3 xDenomB = xRelB ^ xTangent;

            xDenomA = xDenomA * xInvInertiaTensorA;
            xDenomB = xDenomB * xInvInertiaTensorB;

            Asura_AVector3 xDenom = (xDenomA ^ xRelA) + (xDenomB ^ xRelB);

            float fDenominator = (m_pxInstanceA->GetInvMass(true) + m_pxInstanceB->GetInvMass(true)) + (xDenom * xTangent);

            float fFrictionImpulse = fTangentialSpeed / fDenominator;

            fFrictionImpulse = Asura_Maths::Min<float>(fFrictionImpulse, Asura_Maths::Abs(fFrictionNormalImpulse) * fFriction);

            Asura_AVector3 xImpulse = (-xTangent) * fFrictionImpulse;

            m_pxInstanceA->ApplyImpulseAtRelativePosition(xRelA, xImpulse);

            xImpulse = -xImpulse;

            m_pxInstanceB->ApplyImpulseAtRelativePosition(xRelB, xImpulse);

            m_pxInstanceA->m_xBodyState.m_xAngularVelocity = m_pxInstanceA->m_xBodyState.m_xAngularVelocity - (xAxis * (((m_pxInstanceA->m_xBodyState.m_xAngularVelocity * xAxis) * fFriction) * 0.05f));
            m_pxInstanceB->m_xBodyState.m_xAngularVelocity = m_pxInstanceB->m_xBodyState.m_xAngularVelocity - (xAxis * (((m_pxInstanceB->m_xBodyState.m_xAngularVelocity * xAxis) * fFriction) * 0.05f));
        }























        }
}
// match: 0x011052B0
// stop: SSE-aligned frame $T temp-slot layout diff (exact 2392 bytes)
void Asura_Physics_Pairing::CalculateCollisionResponses(Asura_Physics_RigidBodyInstance *m_pxDynamicInstance, Asura_Physics_RigidBodyInstance *m_pxStaticInstance, unsigned int uNumberOfContacts, const Asura_AVector3 *pxContactsOnA, const Asura_AVector3 &xAxis) {
    PairingVelocityConstraint axContact[10];

    Asura_AVector3 xCentreA;
    Asura_AVector3 xCentreB;

    xCentreA.Zero();
    xCentreB.Zero();

    float fNumVerts = 0.0f;

    Asura_AMatrix3x3 xInvInertiaTensorA = m_pxDynamicInstance->GetInvInertiaTensorDiagonal();


    float fElasticity = Asura_Maths::Sqrt(m_pxDynamicInstance->GetElasticity() * m_pxStaticInstance->GetElasticity());
    float fFriction = Asura_Maths::Sqrt(m_pxDynamicInstance->GetFriction() * m_pxStaticInstance->GetFriction());

    fFriction = Asura_Maths::Min<float>(1.0f, fFriction);
    float fFrictionNormalImpulse = 0.0f;

    for (unsigned int u = 0; u < uNumberOfContacts; u++)
    {
        PairingVelocityConstraint &xContact = axContact[u];

        xContact.m_xRelA = pxContactsOnA[u] - m_pxDynamicInstance->m_xBodyState.m_xCentreOfMass;

        {
            Asura_AVector3 xDenomA = xContact.m_xRelA ^ xAxis;

            xDenomA = xDenomA * xInvInertiaTensorA;

            Asura_AVector3 xDenom = xDenomA ^ xContact.m_xRelA;

            xContact.m_fInvNormalDenom = m_pxDynamicInstance->GetInvMass(true) + (xDenom * xAxis);

            if (xContact.m_fInvNormalDenom != 0.0f)
            {
                xContact.m_fInvNormalDenom = 1.0f / xContact.m_fInvNormalDenom;
            }


        }
        Asura_AVector3 xRelVelocity;

        m_pxDynamicInstance->CalculateVelocityOfRelativePointOnBody(xContact.m_xRelA, xRelVelocity);


        float fNormalVelocity = xRelVelocity * xAxis;



        if (fNormalVelocity < 0.0f)
        {
            float fLocalElasticity = fElasticity;


            xContact.m_fRequiredNormalSpeed = -fNormalVelocity * fLocalElasticity;

            fFrictionNormalImpulse += (-fNormalVelocity * (1.0f + fLocalElasticity)) * xContact.m_fInvNormalDenom;

            xCentreA += pxContactsOnA[u];
            fNumVerts += 1.0f;

        } else {

            xContact.m_fRequiredNormalSpeed = fNormalVelocity;
        }

    }

    if (fNumVerts == 0.0f) return;


    if (ShouldAddCollisionFXReport())
    {
        Asura_AVector3 xCentre = xCentreA;
        xCentre /= fNumVerts;

        AddCollisionFXReport(xCentre, xAxis);
    }


    const unsigned int uPAIRING_ITERATIONS = 10;
    for (unsigned int uIterations = 0; uIterations < uPAIRING_ITERATIONS; uIterations++)
    {
        bool bSatisfied = true;
        for (unsigned int u = 0; u < uNumberOfContacts; u++)
        {
            PairingVelocityConstraint &xContact = axContact[u];

            if (xContact.m_fInvNormalDenom == 0.0f) continue;



            Asura_AVector3 xRelVelocity;
            m_pxDynamicInstance->CalculateVelocityOfRelativePointOnBody(xContact.m_xRelA, xRelVelocity);

            float fNormalVelocity = xRelVelocity * xAxis;

            {
                float fNumerator = xContact.m_fRequiredNormalSpeed - fNormalVelocity;


                    {
                    bSatisfied = false;

                    float fNormalImpulse = fNumerator * xContact.m_fInvNormalDenom;

                    Asura_AVector3 xImpulse = xAxis * fNormalImpulse;

                    m_pxDynamicInstance->ApplyImpulseAtRelativePosition(xContact.m_xRelA, xImpulse);


                    }
            }
        }

        if (bSatisfied) break;
    }


    if (m_pxDynamicInstance->m_xBodyState.m_xAngularVelocity.Magnitude() < 0.0001f)
    {
        m_pxDynamicInstance->m_xBodyState.m_xAngularVelocity.Zero();
    }
    if (m_pxDynamicInstance->m_xBodyState.m_xLinearVelocity.Magnitude() < 0.0001f)
    {
        m_pxDynamicInstance->m_xBodyState.m_xLinearVelocity.Zero();
    }





    if (fNumVerts != 0.0f)
    {
        xCentreA /= fNumVerts;

        Asura_AVector3 xRelA = xCentreA - m_pxDynamicInstance->m_xBodyState.m_xCentreOfMass;

        Asura_AVector3 xRelVelocity;

        m_pxDynamicInstance->CalculateVelocityOfRelativePointOnBody(xRelA, xRelVelocity);

        float fNormalVelocity = xRelVelocity * xAxis;

        Asura_AVector3 xTangent = xRelVelocity - (xAxis * fNormalVelocity);
        float fTangentialSpeed = xTangent.NormaliseReturningMagnitude();



        {
            Asura_AVector3 xDenomA = xRelA ^ xTangent;

            xDenomA = xDenomA * xInvInertiaTensorA;

            Asura_AVector3 xDenom = xDenomA ^ xRelA;

            float fDenominator = m_pxDynamicInstance->GetInvMass(true) + (xDenom * xTangent);

            float fFrictionImpulse = fTangentialSpeed / fDenominator;

            fFrictionImpulse = Asura_Maths::Min<float>(fFrictionImpulse, Asura_Maths::Abs(fFrictionNormalImpulse) * fFriction);

            Asura_AVector3 xImpulse = (-xTangent) * fFrictionImpulse;

            m_pxDynamicInstance->ApplyImpulseAtRelativePosition(xRelA, xImpulse);


            m_pxDynamicInstance->m_xBodyState.m_xAngularVelocity = m_pxDynamicInstance->m_xBodyState.m_xAngularVelocity - (xAxis * (((m_pxDynamicInstance->m_xBodyState.m_xAngularVelocity * xAxis) * fFriction) * 0.05f));
        }




        }
}
// match: 0x01105E60
bool Asura_Physics_Pairing::FindContactPoints_SweptOBBs2() {





































































































































    return true;
}
// match: 0x01107820
static bool IntersectionTest(const Asura_Physics_RigidBodyInstance *pxBody1, const Asura_Physics_RigidBodyInstance *pxBody2, Asura_AVector3 &xAxis, float &fSeparation)
{
    Asura_Physics_MPR_Body xBody1(pxBody1);
    Asura_Physics_MPR_Body xBody2(pxBody2);
    return Asura_Physics_CCD::MPR_Test(xBody1, xBody2, xAxis, fSeparation, false);
}
// match: 0x01107900
static bool SweptIntersectionTest(Asura_Physics_RigidBodyInstance *pxBody1, Asura_Physics_RigidBodyInstance *pxBody2, Asura_AVector3 &xAxis, float &fRewindTime, float &fPenetration)
{
    Asura_Physics_MPR_Body xBody1(pxBody1);
    Asura_Physics_MPR_Body xBody2(pxBody2);
    bool bIntersect = Asura_Physics_CCD::Swept_MPR_Test(xBody1, xBody2, xAxis, fRewindTime, fPenetration);



    return bIntersect;






















































































}


// match: 0x01105EA0
void Asura_Physics_Pairing::AddContactsToSolver(Asura_Physics_RigidBodyInstance *const pxInstanceA, Asura_Physics_RigidBodyInstance *const pxInstanceB, Asura_AVector3 *const axContactsForA, Asura_AVector3 *const axContactsForB, const unsigned int uNumberOfContacts, const Asura_AVector3 &xAxis, const float fPenetration)
{
    if (ShouldResolveCollision())
    {
        for (unsigned int u = 0; u < uNumberOfContacts; u++)
        {
            Asura_AVector3 xRelA = axContactsForA[u] - pxInstanceA->m_xBodyState.m_xCentreOfMass;
            Asura_AVector3 xRelB = axContactsForB[u] - pxInstanceB->m_xBodyState.m_xCentreOfMass;

            m_pxSolver->AddPairingContact(pxInstanceA, xRelA, pxInstanceB, xRelB, xAxis, fPenetration);
        }
    }


    if (uNumberOfContacts != 0 && ShouldAddCollisionFXReport())
    {


        Asura_AVector3 xCentre;
        xCentre.Zero();

        for (unsigned int u = 0; u < uNumberOfContacts; u++)
        {
            xCentre += axContactsForA[u];
            xCentre += axContactsForB[u];
        }

        xCentre /= static_cast<float>(uNumberOfContacts * 2);

        AddCollisionFXReport(xCentre, xAxis);
    }

}
// match: 0x011060D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Physics_Pairing::FindContactPoints_MPR_Concave(Asura_Physics_RigidBodyInstance *pxPolygonInstance, Asura_Physics_RigidBodyInstance *pxPrimitiveInstance) {
    Asura_AVector3 xVelocityA = pxPolygonInstance->m_xBodyState.m_xCentreOfMass - pxPolygonInstance->m_xBodyState.m_xPreviousCentreOfMass;
    Asura_AVector3 xVelocityB = pxPrimitiveInstance->m_xBodyState.m_xCentreOfMass - pxPrimitiveInstance->m_xBodyState.m_xPreviousCentreOfMass;
    Asura_AVector3 xRelativeVelocity = xVelocityA - xVelocityB;

    float fMinimumSafeDistance = Asura_Maths::Min<float>(pxPolygonInstance->GetDefinition()->GetMinimumRadius(), pxPrimitiveInstance->GetDefinition()->GetMinimumRadius()) * 0.9f;

    bool bDoSweptTest = xRelativeVelocity.Magnitude() > fMinimumSafeDistance;

    Asura_Physics_Tri xImpactTri;

    Asura_AVector3 xAxis;

    float fPenetration = 0.0f;

    bool bHaveIntersection = false;

    if (bDoSweptTest)
    {
        Asura_Physics_MPR_Body xBody2(pxPrimitiveInstance);

        float fRewindTime = 0.0f;

        Asura_Physics_CollisionMesh_Iterator xTriIterator(pxPolygonInstance->GetDefinition()->GetCollisionMesh());
        Asura_Physics_Tri xTri;
        for (xTriIterator.AccessFirstTri(); xTriIterator.GetCurrentTri(xTri); xTriIterator.AccessNextTri())
        {


            xTri.Transform(pxPolygonInstance->m_xBodyState.m_xOrientation, pxPolygonInstance->m_xInstancePosition);

            Asura_AVector3 xTriNormal;
            xTri.GetUnnormalisedNormal(xTriNormal);


            if ((xRelativeVelocity * xTriNormal) <= 0.001f) continue;

            Asura_Physics_MPR_Body xBody1(&xTri);
            float fThisRewindTime;

            Asura_AVector3 xThisAxis;
            bool bHit = Asura_Physics_CCD::Swept_MPR_Test(xBody1, xBody2, xThisAxis, fThisRewindTime, fPenetration);


            if (bHit)
            {
                if (fThisRewindTime > fRewindTime)
                {

                    fRewindTime = fThisRewindTime;





                    xAxis = -xTriNormal;
                    bHaveIntersection = true;



                    xImpactTri = xTri;
                }
            }
        }

        if (bHaveIntersection)
        {

            xAxis.Normalise();

            if (ShouldResolveCollision())
            {
                if (pxPolygonInstance->IsDynamic() && !pxPolygonInstance->IsActor())
                {
                    pxPolygonInstance->m_xBodyState.m_xCentreOfMass += (-xVelocityA) * fRewindTime;
                }
                if (pxPrimitiveInstance->IsDynamic() && !pxPrimitiveInstance->IsActor())
                {
                    pxPrimitiveInstance->m_xBodyState.m_xCentreOfMass += (-xVelocityB) * fRewindTime;
                }
                fPenetration = 0.001f;
            }

            {
                Asura_AVector3 axContactPointsForPrimitive[10];
                Asura_AVector3 axContactPointsForTri[10];


                unsigned int uNumberOfContactPoints = Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(axContactPointsForPrimitive, axContactPointsForTri, pxPrimitiveInstance, xImpactTri, -xAxis);

                AddContactsToSolver(pxPolygonInstance, pxPrimitiveInstance, axContactPointsForTri, axContactPointsForPrimitive, uNumberOfContactPoints, xAxis, fPenetration);
            }
        }
    }
    {



        Asura_Physics_MPR_Body xBody2(pxPrimitiveInstance);

        pxPolygonInstance->CalculateRenderingPosition();
        fPenetration = 0.0f;

        Asura_OBB xOBB(pxPrimitiveInstance->GetHalfExtents(), pxPrimitiveInstance->m_xBodyState.m_xCentreOfMass, pxPrimitiveInstance->GetOrientation());



        Asura_Physics_CollisionMesh_Iterator xTriIterator(pxPolygonInstance->GetDefinition()->GetCollisionMesh());
        Asura_Physics_Tri xTri;
        for (xTriIterator.AccessFirstTri(); xTriIterator.GetCurrentTri(xTri); xTriIterator.AccessNextTri())
        {


            xTri.Transform(pxPolygonInstance->m_xBodyState.m_xOrientation, pxPolygonInstance->m_xInstancePosition);



            Asura_AVector3 xThisAxis;
            float fThisPenetration;
            bool bHit;






            switch (pxPrimitiveInstance->GetCollisionProxy())
            {
            case Asura_Physics_RigidBodyInstance::COLLISION_PROXY_SPHERE:
            {
                Asura_AVector3 xSphereCentre = pxPrimitiveInstance->m_xBodyState.m_xCentreOfMass;
                Asura_AVector3 xContactPoint;
                float fRadius = pxPrimitiveInstance->GetDefinition()->GetMaximumRadius();

                bHit = Asura_Physics_CCD::FindPenetration_SphereVsTri(xTri, xSphereCentre, fRadius, fThisPenetration, xThisAxis, xContactPoint);
                xThisAxis = -xThisAxis;
                break;
            }
            case Asura_Physics_RigidBodyInstance::COLLISION_PROXY_SPHERESTACK:
            {

                Asura_Physics_MPR_Body xBody1(&xTri);
                bHit = Asura_Physics_CCD::MPR_Test(xBody1, xBody2, xThisAxis, fThisPenetration, false);
                fThisPenetration = -fThisPenetration;
                break;
            }
            default:
            {


                bHit = Asura_Physics_CCD::DoesOBBIntersectTri(xOBB, xTri, fThisPenetration, xThisAxis);
                xThisAxis = -xThisAxis;
            }
            }



            if (bHit)
            {
                Asura_AVector3 xTriNormal;
                xTri.GetUnnormalisedNormal(xTriNormal);



                if ((xAxis * xTriNormal) > 0.0f)
                { // RULE-EXCEPTION: R17, target emits the compare with no code depending on it
                }
            }






            if (bHit)
            {
                if (fThisPenetration > fPenetration)
                {

                    fPenetration = fThisPenetration;
                    xAxis = xThisAxis;
                    bHaveIntersection = true;
                    xImpactTri = xTri;
                }


                Asura_AVector3 axContactPointsForPrimitive[10];
                Asura_AVector3 axContactPointsForTri[10];


                unsigned int uNumberOfContactPoints = Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(axContactPointsForPrimitive, axContactPointsForTri, pxPrimitiveInstance, xTri, -xThisAxis);

                AddContactsToSolver(pxPolygonInstance, pxPrimitiveInstance, axContactPointsForTri, axContactPointsForPrimitive, uNumberOfContactPoints, xThisAxis, fThisPenetration);
            }
        }

        if (!bHaveIntersection) return false;

        if (ShouldResolveCollision())
        {
            const float fScaledDistance = (fPenetration + fASURA_PHYSICS_PAIRING_EXTRA_SEPARATION) * m_fMassCoefficient;
            const float fDistanceA = Asura_Maths::Min<float>(pxPolygonInstance->GetInvMass(true) * fScaledDistance, pxPolygonInstance->GetDefinition()->GetMinimumRadius() * 0.5f);
            const float fDistanceB = Asura_Maths::Min<float>(pxPrimitiveInstance->GetInvMass(true) * fScaledDistance, pxPrimitiveInstance->GetDefinition()->GetMinimumRadius() * 0.5f);

            if (pxPolygonInstance->IsActor())
            {
                pxPolygonInstance->m_xBodyState.m_xCentreOfMass += xAxis * fDistanceA;
                pxPolygonInstance->m_xInstancePosition += xAxis * fDistanceA;
            }
            if (pxPrimitiveInstance->IsActor())
            {
                pxPrimitiveInstance->m_xBodyState.m_xCentreOfMass += (-xAxis) * fDistanceB;
            }
        }

    }


    if (pxPolygonInstance == m_pxInstanceA)
    {
        NotifyObjectsOfCollision(xAxis);

    } else {

        NotifyObjectsOfCollision(-xAxis);
    }
    return true;
}
// match: 0x01107030
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Physics_Pairing::FindContactPoints_MPR() {
    Asura_AVector3 xVelocityA = m_pxInstanceA->m_xBodyState.m_xCentreOfMass - m_pxInstanceA->m_xBodyState.m_xPreviousCentreOfMass;
    Asura_AVector3 xVelocityB = m_pxInstanceB->m_xBodyState.m_xCentreOfMass - m_pxInstanceB->m_xBodyState.m_xPreviousCentreOfMass;
    Asura_AVector3 xRelativeVelocity = xVelocityB - xVelocityA;

    float fMinimumSafeDistance = Asura_Maths::Min<float>(m_pxInstanceA->GetDefinition()->GetMinimumRadius(), m_pxInstanceB->GetDefinition()->GetMinimumRadius()) * 0.9f;

    bool bDoSweptTest = xRelativeVelocity.Magnitude() > fMinimumSafeDistance;

    const bool bShouldResolveCollision = ShouldResolveCollision();

    Asura_AVector3 xAxis;
    float fTime = 0.0f;
    float fPenetration = 0.0f;

    bool bSweptIntersect = false;

    if (bDoSweptTest)
    {
        bSweptIntersect = SweptIntersectionTest(m_pxInstanceA, m_pxInstanceB, xAxis, fTime, fPenetration);


        if (!bSweptIntersect) return false;




        const float fEpsilon = 0.00001f;


        if (bShouldResolveCollision && (xRelativeVelocity * xAxis) > -fEpsilon)
        {
            if (m_pxInstanceA->IsDynamic() && !m_pxInstanceA->IsActor())
            {
                m_pxInstanceA->m_xBodyState.m_xCentreOfMass += (-xVelocityA) * fTime;
            }
            if (m_pxInstanceB->IsDynamic() && !m_pxInstanceB->IsActor())
            {
                m_pxInstanceB->m_xBodyState.m_xCentreOfMass += (-xVelocityB) * fTime;
            }
        }

        fPenetration = 0.0f;
    }

    {
        bool bIntersect = IntersectionTest(m_pxInstanceA, m_pxInstanceB, xAxis, fPenetration);

        if (bIntersect)
        {



            fPenetration = -fPenetration;
            const float fScaledDistance = (fPenetration + fASURA_PHYSICS_PAIRING_EXTRA_SEPARATION) * m_fMassCoefficient;

            if (bShouldResolveCollision && m_pxInstanceA->IsActor())
            {
                const float fDistanceA = Asura_Maths::Min<float>(m_pxInstanceA->GetInvMass(true) * fScaledDistance, m_pxInstanceA->GetDefinition()->GetMinimumRadius() * 0.9f);
                m_pxInstanceA->m_xBodyState.m_xCentreOfMass += xAxis * fDistanceA;
            }
            if (bShouldResolveCollision && m_pxInstanceB->IsActor())
            {
                const float fDistanceB = Asura_Maths::Min<float>(m_pxInstanceB->GetInvMass(true) * fScaledDistance, m_pxInstanceB->GetDefinition()->GetMinimumRadius() * 0.9f);
                m_pxInstanceB->m_xBodyState.m_xCentreOfMass += (-xAxis) * fDistanceB;
            }
        }


        if (!bIntersect && !bSweptIntersect) return false;

    }

    Asura_AVector3 axContactPointsForA[10];
    Asura_AVector3 axContactPointsForB[10];


    unsigned int uNumberOfContactPoints = Asura_Physics_CCD::FindContactPointsFromSupportFeatures(axContactPointsForA, axContactPointsForB, m_pxInstanceA, m_pxInstanceB, xAxis);

    if (uNumberOfContactPoints == 0)
    {



        m_pxInstanceA->GetSupportFeature(axContactPointsForA, xAxis);
        m_pxInstanceB->GetSupportFeature(axContactPointsForB, -xAxis);
        uNumberOfContactPoints = 1;
    }

    AddContactsToSolver(m_pxInstanceA, m_pxInstanceB, axContactPointsForA, axContactPointsForB, uNumberOfContactPoints, xAxis, fPenetration);

    NotifyObjectsOfCollision(xAxis);

    return true;
}
// match: 0x011079F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Physics_Pairing::FindContactPoints_SweptOBBs()
{
    const Asura_AMatrix3x3 &xObjectAOrient = m_pxInstanceA->GetOrientation();
    const Asura_AMatrix3x3 &xObjectBOrient = m_pxInstanceB->GetOrientation();













    const unsigned int uNumberOfSeparatingAxes = 15;
    Asura_AVector3 axAxes[15] = {


        xObjectAOrient.GetColumn0() ^ xObjectBOrient.GetColumn0(),
        xObjectAOrient.GetColumn0() ^ xObjectBOrient.GetColumn1(),
        xObjectAOrient.GetColumn0() ^ xObjectBOrient.GetColumn2(),

        xObjectAOrient.GetColumn1() ^ xObjectBOrient.GetColumn0(),
        xObjectAOrient.GetColumn1() ^ xObjectBOrient.GetColumn1(),
        xObjectAOrient.GetColumn1() ^ xObjectBOrient.GetColumn2(),

        xObjectAOrient.GetColumn2() ^ xObjectBOrient.GetColumn0(),
        xObjectAOrient.GetColumn2() ^ xObjectBOrient.GetColumn1(),
        xObjectAOrient.GetColumn2() ^ xObjectBOrient.GetColumn2(),

        xObjectAOrient.GetColumn0(),
        xObjectAOrient.GetColumn1(),
        xObjectAOrient.GetColumn2(),

        xObjectBOrient.GetColumn0(),
        xObjectBOrient.GetColumn1(),
        xObjectBOrient.GetColumn2()
    };
    float afSeparationDistance[15];


    float fOverlapMinTime = 0.0f;
    float fOverlapMaxTime = 1.0f;
    unsigned int uBestAxis = uNumberOfSeparatingAxes;

    Asura_AVector3 xVelocityA = m_pxInstanceA->m_xBodyState.m_xCentreOfMass - m_pxInstanceA->m_xBodyState.m_xPreviousCentreOfMass;

    Asura_AVector3 xVelocityB = m_pxInstanceB->m_xBodyState.m_xCentreOfMass - m_pxInstanceB->m_xBodyState.m_xPreviousCentreOfMass;

    Asura_AVector3 xRelativeVelocity = xVelocityB - xVelocityA;



    Asura_AVector3 xAToB = m_pxInstanceB->m_xBodyState.m_xPreviousCentreOfMass - m_pxInstanceA->m_xBodyState.m_xPreviousCentreOfMass;


    for (unsigned int u = 0; u < uNumberOfSeparatingAxes; u++)
    {
        afSeparationDistance[u] = LargeFloat / 4.0f;

        Asura_AVector3 &xAxis = axAxes[u];






        if (xAxis.MagnitudeSquared() < 0.001f) continue;


        if ((xAxis * xAToB) > 0.0f) xAxis = -xAxis;


        xAxis.Normalise();



        float fCentreA = 0.0f;
        float fExtentsA = 0.0f;

        m_pxInstanceA->GetCentreAndHalfExtentAlongAxis(xAxis, fCentreA, fExtentsA);

        float fCentreB = 0.0f;
        float fExtentsB = 0.0f;

        m_pxInstanceB->GetCentreAndHalfExtentAlongAxis(xAxis, fCentreB, fExtentsB);

        float fRelativeVelocityAlongAxis = xRelativeVelocity * xAxis;

        float fMinkowskiSumMin = (fCentreA - fCentreB) - fExtentsA - fExtentsB;
        float fMinkowskiSumMax = (fCentreA - fCentreB) + fExtentsA + fExtentsB;

        float fRayMin = Asura_Maths::Min<float>(0.0f, -fRelativeVelocityAlongAxis);
        float fRayMax = Asura_Maths::Max<float>(0.0f, -fRelativeVelocityAlongAxis);


        if (fMinkowskiSumMin > fRayMax || fMinkowskiSumMax < fRayMin)
        {

            return false;
        }


        float fTime1 = 0.0f;
        float fTime2 = 1.0f;

        if (Asura_Maths::Abs(fRelativeVelocityAlongAxis) > 0.00001f)
        {
            fTime1 = (fMinkowskiSumMax + fRelativeVelocityAlongAxis) / fRelativeVelocityAlongAxis;
            fTime2 = (fMinkowskiSumMin + fRelativeVelocityAlongAxis) / fRelativeVelocityAlongAxis;
        }


        float fMinTime = Asura_Maths::Min<float>(fTime1, fTime2);
        float fMaxTime = Asura_Maths::Max<float>(fTime1, fTime2);

        if (fMinTime > fOverlapMinTime)
        {
            fOverlapMinTime = fMinTime;
            uBestAxis = u;
        }
        fOverlapMaxTime = Asura_Maths::Min<float>(fOverlapMaxTime, fMaxTime);


        if (fOverlapMinTime > fOverlapMaxTime) return false;

        afSeparationDistance[u] = Asura_Maths::Min<float>(fMinkowskiSumMax, -fMinkowskiSumMin);
    }


    float fMinimumDistance = LargeFloat;

    if (fOverlapMinTime <= 0.0f)
    {
        uBestAxis = uNumberOfSeparatingAxes;

        for (unsigned int u = 0; u < uNumberOfSeparatingAxes; u++)
        {

            if (axAxes[u].MagnitudeSquared() < 0.001f) continue;

            const float f = afSeparationDistance[u];

            if (f > 0.0f && f < fMinimumDistance)
            {
                uBestAxis = u;
                fMinimumDistance = f;

            } else if (f <= 0.0f) {

                return false;
            }
        }
    }


    if (uBestAxis >= uNumberOfSeparatingAxes)
    {

        ASURA_ASSERT(uBestAxis < uNumberOfSeparatingAxes, "Invalid axis");

        return false;
    }


    Asura_AVector3 xAxis = axAxes[uBestAxis];







    Asura_AVector3 axContactPointsForA[10];
    Asura_AVector3 axContactPointsForB[10];



    unsigned int uNumberOfContactPoints = Asura_Physics_CCD::FindContactPointsFromSupportFeatures(axContactPointsForA, axContactPointsForB, m_pxInstanceA, m_pxInstanceB, xAxis);

    if (uNumberOfContactPoints == 0)
    {
        return false;
    }


    float fPenetration = 0.0f;

    if (fOverlapMinTime <= 0.0f)
    {


        fPenetration = fMinimumDistance;


        if (m_pxInstanceA->IsActor() || m_pxInstanceB->IsActor())
        {
            fPenetration += fASURA_PHYSICS_PAIRING_EXTRA_SEPARATION;
        }
    }

    AddContactsToSolver(m_pxInstanceA, m_pxInstanceB, axContactPointsForA, axContactPointsForB, uNumberOfContactPoints, xAxis, fPenetration);

    if (ShouldResolveCollision())
    {

        Asura_AVector3 xImpulseA;
        Asura_AVector3 xImpulseB;

        xImpulseA.Zero();
        xImpulseB.Zero();

        if (fOverlapMinTime >= 1.0f)
        {

            return false;

        } else if (fOverlapMinTime > 0.0f) {


            float fRewindTime = 1.0f - fOverlapMinTime;

            if (m_pxInstanceA->IsDynamic() && !m_pxInstanceA->IsActor())
            {
                xImpulseA = (-xVelocityA) * fRewindTime;
            }
            if (m_pxInstanceB->IsDynamic() && !m_pxInstanceB->IsActor())
            {
                xImpulseB = (-xVelocityB) * fRewindTime;
            }
        }

        if (fPenetration == 0.0f)
        {
            if (m_pxInstanceA->IsDynamic())
            {


                m_pxInstanceA->m_xBodyState.m_xCentreOfMass += xImpulseA;
            }
            if (m_pxInstanceB->IsDynamic())
            {


                m_pxInstanceB->m_xBodyState.m_xCentreOfMass += xImpulseB;
            }
        }
    }

    NotifyObjectsOfCollision(xAxis);


    return true;
}
// match: 0x011089F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Physics_Pairing::FindContactPoints_SweptOBBVsSweptPolygons(Asura_Physics_RigidBodyInstance *pxOBBInstance, Asura_Physics_RigidBodyInstance *pxPolygonInstance) {


    bool bCollisionOccurred = false;
    bool bPenetrationCase = false;

    Asura_OBB xOBB(pxOBBInstance->GetHalfExtents(), pxOBBInstance->m_xBodyState.m_xCentreOfMass, pxOBBInstance->GetOrientation());


    pxPolygonInstance->CalculateRenderingPosition();


    float fTimeToImpact = 1.0f;
    Asura_AVector3 xAxisOfImpact;
    xAxisOfImpact.Zero();
    Asura_Physics_Tri xImpactTri;



    Asura_AVector3 xRelativeVelocity = (pxOBBInstance->m_xBodyState.m_xCentreOfMass - pxOBBInstance->m_xBodyState.m_xPreviousCentreOfMass) - (pxPolygonInstance->m_xBodyState.m_xCentreOfMass - pxPolygonInstance->m_xBodyState.m_xPreviousCentreOfMass);


    xOBB.SetCentre(pxOBBInstance->m_xBodyState.m_xPreviousCentreOfMass + (pxPolygonInstance->m_xBodyState.m_xCentreOfMass - pxPolygonInstance->m_xBodyState.m_xPreviousCentreOfMass));


    if (xRelativeVelocity.MagnitudeSquared() == 0.0f)
    {
        bPenetrationCase = true;
    }

    Asura_Physics_CollisionMesh_Iterator xTriIterator(pxPolygonInstance->GetDefinition()->GetCollisionMesh());
    Asura_Physics_Tri xTri;


    for (xTriIterator.AccessFirstTri(); xTriIterator.GetCurrentTri(xTri); xTriIterator.AccessNextTri())
    {


        xTri.Transform(pxPolygonInstance->m_xBodyState.m_xOrientation, pxPolygonInstance->m_xInstancePosition);



        if (!bPenetrationCase)
        {
            unsigned int uFirstPlane = 0;
            Asura_AVector3 xAxisUsed;
            bool bHitEdge;

            float fHitTime = Asura_Physics_CCD::FindTimeOfIntersection_SweptOBBVsTri(xOBB, xRelativeVelocity, xTri, xAxisUsed, uFirstPlane, bHitEdge, false);

            if (fHitTime <= 0.0f)
            {

                xOBB.SetCentre(pxOBBInstance->m_xBodyState.m_xCentreOfMass);
                bPenetrationCase = true;

            } else if (fHitTime < fTimeToImpact) {


                fTimeToImpact = fHitTime;
                xAxisOfImpact = xAxisUsed;
                xImpactTri = xTri;
            }
        }


        if (bPenetrationCase)
        {
            Asura_AVector3 xNormal;
            float fPenetration;

            if (Asura_Physics_CCD::DoesOBBIntersectTri(xOBB, xTri, fPenetration, xNormal))
            {
                bCollisionOccurred = true;

                Asura_AVector3 axContactPointsForOBB[10];
                Asura_AVector3 axContactPointsForTri[10];
                unsigned int uNumberOfContactPoints = Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(axContactPointsForOBB, axContactPointsForTri, pxOBBInstance, xTri, xNormal);

                Asura_AVector3 xImpulse = (xNormal * (fPenetration + fASURA_PHYSICS_PAIRING_EXTRA_SEPARATION)) * m_fMassCoefficient;

                Asura_AVector3 xImpulseOBB = xImpulse * pxOBBInstance->GetInvMass(true);
                Asura_AVector3 xImpulsePoly = (-xImpulse) * pxPolygonInstance->GetInvMass(true);

                if (m_pxInstanceA == pxOBBInstance)
                {
                    NotifyObjectsOfCollision(xNormal);
                    CalculateCollisionResponses(uNumberOfContactPoints, axContactPointsForOBB, axContactPointsForTri, xNormal);

                } else {

                    NotifyObjectsOfCollision(-xNormal);
                    CalculateCollisionResponses(uNumberOfContactPoints, axContactPointsForTri, axContactPointsForOBB, -xNormal);
                }

                if (pxOBBInstance->IsDynamic())
                {
                    pxOBBInstance->m_xBodyState.m_xCentreOfMass += xImpulseOBB;
                    xOBB.SetCentre(pxOBBInstance->m_xBodyState.m_xCentreOfMass);
                }
                if (pxPolygonInstance->IsDynamic())
                {
                    pxPolygonInstance->m_xBodyState.m_xCentreOfMass += xImpulsePoly;




                    pxPolygonInstance->m_xInstancePosition += xImpulsePoly;
                }
            }
        }
    }


    if (!bPenetrationCase && fTimeToImpact < 1.0f)
    {
        bCollisionOccurred = true;


        float fRewindTime = 1.0f - fTimeToImpact;

        xAxisOfImpact.Normalise();

        Asura_AVector3 axContactPointsForOBB[10];
        Asura_AVector3 axContactPointsForTri[10];
        unsigned int uNumberOfContactPoints = Asura_Physics_CCD::FindContactPoints_PrimitiveVsTri(axContactPointsForOBB, axContactPointsForTri, pxOBBInstance, xImpactTri, xAxisOfImpact);


        if (m_pxInstanceA == pxOBBInstance)
        {
            NotifyObjectsOfCollision(xAxisOfImpact);
            CalculateCollisionResponses(uNumberOfContactPoints, axContactPointsForOBB, axContactPointsForTri, xAxisOfImpact);

        } else {

            NotifyObjectsOfCollision(-xAxisOfImpact);
            CalculateCollisionResponses(uNumberOfContactPoints, axContactPointsForTri, axContactPointsForOBB, -xAxisOfImpact);
        }

        if (m_pxInstanceA->IsDynamic() && !m_pxInstanceA->IsActor())
        {
            Asura_AVector3 xVelocityA = m_pxInstanceA->m_xBodyState.m_xCentreOfMass - m_pxInstanceA->m_xBodyState.m_xPreviousCentreOfMass;


            m_pxInstanceA->m_xBodyState.m_xCentreOfMass -= xVelocityA * fRewindTime;


            m_pxInstanceA->m_xBodyState.m_xCentreOfMass += m_pxInstanceA->m_xBodyState.m_xLinearVelocity * fRewindTime;
        }
        if (m_pxInstanceB->IsDynamic() && !m_pxInstanceB->IsActor())
        {
            Asura_AVector3 xVelocityB = m_pxInstanceB->m_xBodyState.m_xCentreOfMass - m_pxInstanceB->m_xBodyState.m_xPreviousCentreOfMass;


            m_pxInstanceB->m_xBodyState.m_xCentreOfMass -= xVelocityB * fRewindTime;


            m_pxInstanceB->m_xBodyState.m_xCentreOfMass += m_pxInstanceB->m_xBodyState.m_xLinearVelocity * fRewindTime;
        }
    }




    return bCollisionOccurred;
}
// match: 0x01109570
bool Asura_Physics_Pairing::FindContactPoints_SweptOBBVsSweptSphere(Asura_Physics_RigidBodyInstance *pxOBBInstance, Asura_Physics_RigidBodyInstance *pxSphereInstance) {
    bool bCollisionOccurred = false;
    float fPenetration;

    Asura_AVector3 xAxis;

    Asura_OBB xOBB(pxOBBInstance->GetHalfExtents(), pxOBBInstance->GetCentreOfMass(), pxOBBInstance->GetOrientation());

    float fSphereRadius = pxSphereInstance->GetDefinition()->GetMaximumRadius();
    Asura_AVector3 xSphereCentre = pxSphereInstance->m_xBodyState.m_xPreviousCentreOfMass;

    Asura_AVector3 xDisplacement = pxSphereInstance->GetCentreOfMass() - pxSphereInstance->m_xBodyState.m_xPreviousCentreOfMass;
    float fDistance = xDisplacement.NormaliseReturningMagnitude();

    unsigned int uIterations = Asura_Maths::FloatToInt(fDistance / fSphereRadius) + 1;

    fDistance /= uIterations;

    if (fDistance > 0.0f)
    {
        xDisplacement *= fDistance;

    } else {

        xDisplacement.Zero();
    }

    bCollisionOccurred = Asura_Physics_CCD::DoesOBBIntersectSphere(xOBB, xSphereCentre, fSphereRadius, fPenetration, xAxis);




    if (bCollisionOccurred && (xAxis * xDisplacement) < 0.0f) bCollisionOccurred = false;

    while (!bCollisionOccurred && uIterations--)
    {
        xSphereCentre += xDisplacement;
        bCollisionOccurred = Asura_Physics_CCD::DoesOBBIntersectSphere(xOBB, xSphereCentre, fSphereRadius, fPenetration, xAxis);


        if (uIterations != 0 && bCollisionOccurred && (xAxis * xDisplacement) < 0.0f) bCollisionOccurred = false;
    }

    pxSphereInstance->m_xBodyState.m_xCentreOfMass = xSphereCentre;


    if (bCollisionOccurred)
    {
        {
            Asura_AVector3 xRelA = xAxis * fSphereRadius;
            Asura_AVector3 xRelB = (pxSphereInstance->m_xBodyState.m_xCentreOfMass + xAxis * (fSphereRadius - fPenetration)) - pxOBBInstance->m_xBodyState.m_xCentreOfMass;

            m_pxSolver->AddPairingContact(pxSphereInstance, xRelA, pxOBBInstance, xRelB, -xAxis, fPenetration);
        }

        if (m_pxInstanceA == pxOBBInstance)
        {
            NotifyObjectsOfCollision(xAxis);

        } else {

            NotifyObjectsOfCollision(-xAxis);
        }
    }

    return bCollisionOccurred;
}
// match: 0x01109AE0
bool Asura_Physics_Pairing::FindContactPoints_SweptSphereVsSweptPolygons(Asura_Physics_RigidBodyInstance *pxSphereInstance, Asura_Physics_RigidBodyInstance *pxPolygonInstance)
{
    bool bCollisionOccurred = false;
    float fPenetration;

    Asura_AVector3 xAxis;
    Asura_AVector3 xContactPoint;

    float fSphereRadius = pxSphereInstance->GetDefinition()->GetMaximumRadius();
    Asura_AVector3 xSphereCentre = pxSphereInstance->m_xBodyState.m_xPreviousCentreOfMass;

    Asura_AVector3 xDisplacement = pxSphereInstance->GetCentreOfMass() - pxSphereInstance->m_xBodyState.m_xPreviousCentreOfMass;
    float fDistance = xDisplacement.NormaliseReturningMagnitude();

    unsigned int uIterations = Asura_Maths::FloatToInt(fDistance / fSphereRadius) + 1;

    fDistance /= uIterations;

    if (fDistance > 0.0f)
    {
        xDisplacement *= fDistance;

    } else {

        xDisplacement.Zero();
    }

    Asura_Physics_CollisionMesh_Iterator xTriIterator(pxPolygonInstance->GetDefinition()->GetCollisionMesh());
    Asura_Physics_Tri xTri;

    for (xTriIterator.AccessFirstTri(); xTriIterator.GetCurrentTri(xTri); xTriIterator.AccessNextTri())
    {


        xTri.Transform(pxPolygonInstance->m_xBodyState.m_xOrientation, pxPolygonInstance->m_xInstancePosition);

        bool bCollisionWithThisTri = Asura_Physics_CCD::FindPenetration_SphereVsTri(xTri, xSphereCentre, fSphereRadius, fPenetration, xAxis, xContactPoint);

        if (bCollisionWithThisTri && (xAxis * xDisplacement) < 0.0f)
        {
            bCollisionOccurred = true;


            fPenetration *= m_fMassCoefficient;








            if (pxSphereInstance->IsDynamic())
            {
                xSphereCentre += xAxis * Asura_Maths::Max<float>(pxSphereInstance->GetInvMass(true) * fPenetration, fASURA_PHYSICS_PAIRING_EXTRA_SEPARATION);
                pxSphereInstance->m_xBodyState.m_xCentreOfMass = xSphereCentre;
            }

            Asura_AVector3 xContact = xSphereCentre - (xAxis * fSphereRadius);


            if (m_pxInstanceA == pxSphereInstance)
            {
                NotifyObjectsOfCollision(xAxis);
                CalculateCollisionResponses(1, &xContact, &xContact, xAxis);

            } else {

                NotifyObjectsOfCollision(-xAxis);
                CalculateCollisionResponses(1, &xContact, &xContact, -xAxis);
            }
        }

    }




    while (!bCollisionOccurred && uIterations--)
    {
        xSphereCentre += xDisplacement;
        for (xTriIterator.AccessFirstTri(); xTriIterator.GetCurrentTri(xTri); xTriIterator.AccessNextTri())
        {

            xTri.Transform(pxPolygonInstance->m_xBodyState.m_xOrientation, pxPolygonInstance->m_xInstancePosition);

            bool bCollisionWithThisTri = Asura_Physics_CCD::FindPenetration_SphereVsTri(xTri, xSphereCentre, fSphereRadius, fPenetration, xAxis, xContactPoint);

            if (bCollisionWithThisTri && (uIterations == 0 || (xAxis * xDisplacement) < 0.0f))
            {
                bCollisionOccurred = true;


                fPenetration *= m_fMassCoefficient;








                if (pxSphereInstance->IsDynamic())
                {
                    xSphereCentre += xAxis * Asura_Maths::Max<float>(pxSphereInstance->GetInvMass(true) * fPenetration, fASURA_PHYSICS_PAIRING_EXTRA_SEPARATION);
                    pxSphereInstance->m_xBodyState.m_xCentreOfMass = xSphereCentre;
                }

                Asura_AVector3 xContact = xSphereCentre - (xAxis * fSphereRadius);


                if (m_pxInstanceA == pxSphereInstance)
                {
                    NotifyObjectsOfCollision(xAxis);
                    CalculateCollisionResponses(1, &xContact, &xContact, xAxis);

                } else {

                    NotifyObjectsOfCollision(-xAxis);
                    CalculateCollisionResponses(1, &xContact, &xContact, -xAxis);
                }
            }
        }
    }

    pxSphereInstance->m_xBodyState.m_xCentreOfMass = xSphereCentre;




    return bCollisionOccurred;
}
// match: 0x0110A2D0
bool Asura_Physics_Pairing::ShouldResolveCollision() const
{
    return (m_pxInstanceA != NULL && m_pxInstanceB != NULL && m_pxInstanceA->ShouldReactToObjectCollisions() && m_pxInstanceB->ShouldReactToObjectCollisions());
}

// match: 0x0110A380
bool Asura_Physics_Pairing::ShouldAddCollisionFXReport()
{



    if (m_uFXReportStamp == Asura_Timers::GetFrameNumber()) return false;


    return (m_pxInstanceA->GetReportObjectCollisionFX() || m_pxInstanceB->GetReportObjectCollisionFX());
}
// match: 0x0110A430
void Asura_Physics_Pairing::AddCollisionFXReport(const Asura_AVector3 &xPosition, const Asura_AVector3 &xCollisionAxis)
{


    m_uFXReportStamp = Asura_Timers::GetFrameNumber();

    Asura_AVector3 xRel = m_pxInstanceA->m_xBodyState.m_xLinearVelocity - m_pxInstanceB->m_xBodyState.m_xLinearVelocity;






    xRel /= Asura_Physics_System::GetTimeSlice();




    Asura_Physics_CollisionFX_Report_System::AddReport(xPosition, xRel, m_pxInstanceA->GetAssociatedEntityGuid(), m_pxInstanceA->GetHandle(), m_pxInstanceB->GetAssociatedEntityGuid(), m_pxInstanceB->GetHandle(), xCollisionAxis);
}

// match: 0x0110A560
void Asura_Physics_Pairing::NotifyObjectsOfCollision(const Asura_AVector3 &xAxis)
{
    if (m_pxInstanceA->IsAsleep() && m_pxInstanceB->ShouldWakePartner()) m_pxInstanceA->WakeUp();
    if (m_pxInstanceB->IsAsleep() && m_pxInstanceA->ShouldWakePartner()) m_pxInstanceB->WakeUp();

    if (m_pxInstanceB->IsWideAwake())
    {
        m_pxInstanceA->m_bHasAwakePartner = 1;
    }
    if (m_pxInstanceA->IsWideAwake())
    {
        m_pxInstanceB->m_bHasAwakePartner = 1;
    }

    m_pxInstanceA->AddObjectCollisionReport(m_pxInstanceB);
    m_pxInstanceB->AddObjectCollisionReport(m_pxInstanceA);


    float fGravityADotAxis = m_pxInstanceA->GetGravityDirection() * xAxis;
    float fGravityBDotAxis = m_pxInstanceB->GetGravityDirection() * xAxis;
    static const float fVERTICAL_BOUNDARY = 0.707106769f;



    if (fGravityADotAxis < -fVERTICAL_BOUNDARY)
    {

        if (m_pxInstanceA->IsDynamic())
        {
            m_pxInstanceA->m_bIsInContactWithFloor = 1;
            m_pxInstanceA->m_bIsSupported = 1;




            const float fJumpADotAxis = m_pxInstanceA->m_xJumpVelocity * xAxis;
            if (fJumpADotAxis < 0.0f)
            {

                m_pxInstanceA->m_xJumpVelocity.Zero();
            }
        }

        if (m_pxInstanceB->HasOwnRestFrame() && !m_pxInstanceA->HasOwnRestFrame())
        {
            m_pxInstanceA->LinkToRestFrame(m_pxInstanceB->m_pxRestFrame);
        }
    }


    if (fGravityBDotAxis > fVERTICAL_BOUNDARY)
    {

        if (m_pxInstanceB->IsDynamic())
        {
            m_pxInstanceB->m_bIsInContactWithFloor = 1;
            m_pxInstanceB->m_bIsSupported = 1;

            const float fJumpBDotAxis = m_pxInstanceB->m_xJumpVelocity * xAxis;
            if (fJumpBDotAxis > 0.0f)
            {

                m_pxInstanceB->m_xJumpVelocity.Zero();
            }
        }

        if (m_pxInstanceA->HasOwnRestFrame() && !m_pxInstanceB->HasOwnRestFrame())
        {
            m_pxInstanceB->LinkToRestFrame(m_pxInstanceA->m_pxRestFrame);
        }
    }
}






















































// match: 0x0110A9F0
bool Asura_Physics_Pairing::IsBroken() const
{





    return m_uLastUpdateStamp != Asura_Physics_System::GetPhysicsUpdateCount();
}
