#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_ContainerRegistry.h"
#include "Entity/Container/Asura_Container_System.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Core/Events/Asura_Event.h"
// data: 0x0195DB14
static const float fDEFAULT_AIR_DRAG = 0.999f;
// data: 0x0195DB18
static const float fDEFAULT_ELASTICITY = 0.5f;
// data: 0x0195DB1C
static const float fDEFAULT_FRICTION = 1.0f;
// data: 0x0195DB20
static const float fDEFAULT_ANGULAR_DRAG = 0.99f;












// data: 0x01BA49BD
Asura_ContainerRegisterContainer<Asura_Container_Mesh> xRegisterContainerMesh(false);
// data: 0x01BA49BE
Asura_ContainerRegisterContainer<Asura_Container_SoundEvent> xRegisterContainerSoundEvent(false);
// data: 0x01BA49BF
Asura_ContainerRegisterContainer<Asura_Container_Collection> xRegisterContainerCollection(false);
// data: 0x01BA49C4
Asura_ContainerRegisterContainer<Asura_Container_Attachment> xRegisterContainerAttachment(false);
// data: 0x01BA49C5
Asura_ContainerRegisterContainer<Asura_Container_PFX> xRegisterContainerPFX(false);
// data: 0x01BA49C6
Asura_ContainerRegisterContainer<Asura_Container_Corona> xRegisterContainerCorona(false);
// data: 0x01BA49C7
Asura_ContainerRegisterContainer<Asura_Container_LightShaft> xRegisterContainerLightShaft(false);
// data: 0x01BA49C8
Asura_ContainerRegisterContainer<Asura_Container_Projector> xRegisterContainerProjector(false);
// data: 0x01BA49C9
Asura_ContainerRegisterContainer<Asura_Container_Photon> xRegisterContainerPhoton(false);
// data: 0x01BA49CA
Asura_ContainerRegisterContainer<Asura_Container_Strobe> xRegisterContainerStrobe(false);
// data: 0x01BA49CB
Asura_ContainerRegisterContainer<Asura_Container_GraphColour> xRegisterContainerGraphColour(false);
// data: 0x01BA49CC
Asura_ContainerRegisterContainer<Asura_Container_Health> xRegisterContainerHealth(false);
// data: 0x01BA49CD
Asura_ContainerRegisterContainer<Asura_Container_Physics> xRegisterContainerPhysics(false);
// data: 0x01BA49CE
Asura_ContainerRegisterContainer<Asura_Container_Blueprint> xRegisterContainerBlueprint(false);
// data: 0x01BA49CF
Asura_ContainerRegisterContainer<Asura_Container_RadialForce> xRegisterContainerRadialForce(false);
// data: 0x01BA49D0
Asura_ContainerRegisterContainer<Asura_Container_LinearForce> xRegisterContainerLinearForce(false);
// data: 0x01BA49D1
Asura_ContainerRegisterContainer<Asura_Container_TwoBodyConstraint> xRegisterContainerTwoBodyConstraint(false);
// data: 0x01BA49D2
Asura_ContainerRegisterContainer<Asura_Container_OneBodyConstraint> xRegisterContainerOneBodyConstraint(false);
// data: 0x01BA49D3
Asura_ContainerRegisterContainer<Asura_Container_WaypointBlocker> xRegisterContainerWaypointBlocker(false);











// match: 0x00EDBF40
// Asura_Container::ReadFromChunkStream
void Asura_Container::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;

    switch (iVersion)
    {


        case 0:
            xStream >> m_uContainerHash;
            m_uBlueprintHash = 0u;
            break;




        case 1:
            xStream >> m_uContainerHash;
            xStream >> m_uBlueprintHash;
            break;




        default:
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container", iVersion);
            break;
    }


}
// pdbx: overlap: the first line entry of Asura_Container::WriteToChunkStream is line 107, but line 109 is the first free one
// match: 0x00EDC0D0
// Asura_Container::WriteToChunkStream
void Asura_Container::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 1;
    xStream << m_uContainerHash;
    xStream << m_uBlueprintHash;
} // pdbx: the closing brace's line entry is line 112












// match: 0x00EDC150
// Asura_Container_Mesh::ReadFromChunkStream
void Asura_Container_Mesh::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    switch (iVersion)
    {
        case 0:
        xStream >> m_uSkinHash;
        xStream >> m_uAnimationHash;
        xStream >> m_iAnimFlags;
        ConvertOldAnimFlags();
        xStream >> m_uRenderFlags;
        xStream >> m_uContainerMeshFlags;
        Asura_Container::ReadFromChunkStream(xStream);
        break;



        case 1:
        xStream >> m_uSkinHash;
        xStream >> m_uAnimationHash;
        xStream >> m_iAnimFlags;
        ConvertOldAnimFlags();
        xStream >> m_uRenderFlags;
        xStream >> m_uContainerMeshFlags;

        xStream >> m_fSelfIlluminationContribution;
        xStream >> m_fSelfIlluminationColourise;

        Asura_Container::ReadFromChunkStream(xStream);
        break;



        case 2:
        xStream >> m_uSkinHash;
        xStream >> m_uAnimationHash;
        xStream >> m_iAnimFlags;
        ConvertOldAnimFlags();
        xStream >> m_uRenderFlags;
        xStream >> m_uContainerMeshFlags;

        xStream >> m_fSelfIlluminationContribution;
        xStream >> m_fSelfIlluminationColourise;

        xStream >> m_uMeshGroupHash;

        Asura_Container::ReadFromChunkStream(xStream);
        break;



        case 3:
        xStream >> m_uSkinHash;
        xStream >> m_uAnimationHash;
        xStream >> m_iAnimFlags;
        ConvertOldAnimFlags();
        xStream >> m_uRenderFlags;
        xStream >> m_uContainerMeshFlags;

        xStream >> m_fSelfIlluminationContribution;
        xStream >> m_fSelfIlluminationColourise;

        xStream >> m_uMeshGroupHash;

        xStream >> m_uCollisionGroupFlags;
        xStream >> m_uCollideWithGroupFlags;

        Asura_Container::ReadFromChunkStream(xStream);
        break;



        case 4:
        xStream >> m_uSkinHash;
        xStream >> m_uAnimationHash;
        xStream >> m_iAnimFlags;
        xStream >> m_uRenderFlags;
        xStream >> m_uContainerMeshFlags;
        xStream >> m_bTween;
        xStream >> m_bAnimatedTween;

        xStream >> m_fSelfIlluminationContribution;
        xStream >> m_fSelfIlluminationColourise;

        xStream >> m_uMeshGroupHash;

        xStream >> m_uCollisionGroupFlags;
        xStream >> m_uCollideWithGroupFlags;

        Asura_Container::ReadFromChunkStream(xStream);
        break;



        case 5:
        xStream >> m_uSkinHash;
        xStream >> m_uAnimationHash;
        xStream >> m_iAnimFlags;
        xStream >> m_uRenderFlags;
        xStream >> m_uContainerMeshFlags;
        xStream >> m_bTween;
        xStream >> m_bAnimatedTween;

        xStream >> m_fSelfIlluminationContribution;
        xStream >> m_fSelfIlluminationColourise;

        xStream >> m_uMeshGroupHash;

        xStream >> m_uCollisionGroupFlags;
        xStream >> m_uCollideWithGroupFlags;

        xStream >> m_fInitialDelayDontRender;

        Asura_Container::ReadFromChunkStream(xStream);
        break;



        case 6:
        xStream >> m_uSkinHash;
        xStream >> m_uAnimationHash;
        xStream >> m_iAnimFlags;
        xStream >> m_uRenderFlags;
        xStream >> m_uContainerMeshFlags;
        xStream >> m_bTween;
        xStream >> m_bAnimatedTween;

        xStream >> m_fSelfIlluminationContribution;
        xStream >> m_fSelfIlluminationColourise;

        xStream >> m_uMeshGroupHash;

        xStream >> m_uCollisionGroupFlags;
        xStream >> m_uCollideWithGroupFlags;

        xStream >> m_fInitialDelayDontRender;
        xStream >> m_fAnimTimeScaleOverride;

        Asura_Container::ReadFromChunkStream(xStream);
        break;



        default:
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Mesh", iVersion);
            break;
    }
} // pdbx: the closing brace's line entry is line 285
// pdbx: overlap: the first line entry of Asura_Container_Mesh::WriteToChunkStream is line 288, but line 289 is the first free one
// match: 0x00EDC890
// Asura_Container_Mesh::WriteToChunkStream
void Asura_Container_Mesh::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 6;
    xStream << m_uSkinHash;
    xStream << m_uAnimationHash;
    xStream << m_iAnimFlags;
    xStream << m_uRenderFlags;
    xStream << m_uContainerMeshFlags;
    xStream << m_bTween;
    xStream << m_bAnimatedTween;
    xStream << m_fSelfIlluminationContribution;
    xStream << m_fSelfIlluminationColourise;
    xStream << m_uMeshGroupHash;
    xStream << m_uCollisionGroupFlags;
    xStream << m_uCollideWithGroupFlags;
    xStream << m_fInitialDelayDontRender;
    xStream << m_fAnimTimeScaleOverride;
    Asura_Container::WriteToChunkStream(xStream);
}
// match: 0x00EDCA10
// Asura_Container_Mesh::ConvertOldAnimFlags
void Asura_Container_Mesh::ConvertOldAnimFlags()
{
    unsigned int uNewFlags = 13u;
    const int iOldFlags = m_iAnimFlags;

    if (iOldFlags & 0x1)
    {
        uNewFlags |= 0x10000;
    }
    if (iOldFlags & 0x4)
    {
        uNewFlags |= 0x20000;
    }
    if (iOldFlags & 0x200)
    {
        uNewFlags |= 0x1C00000;
    }

    m_iAnimFlags = uNewFlags;

    if (iOldFlags & 0x2)
    {
        m_bTween = true;
        m_bAnimatedTween = false;
    }
    else if (iOldFlags & 0x80)
    {
        m_bAnimatedTween = true;
        m_bTween = false;
    }
}














// match: 0x00EDCAF0
// Asura_Container_Mesh::GetCollisionProxy
int Asura_Container_Mesh::GetCollisionProxy() const
{
    return m_uContainerMeshFlags & 15;
}







// match: 0x00EDCB30
// Asura_Container_SoundEvent::ReadFromChunkStream
void Asura_Container_SoundEvent::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 1)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_SoundEvent", iVersion);
            return;
    }
    xStream >> m_uSoundEventHash;
    if (iVersion >= 1) {
        xStream >> m_uSEFlags;
    }
    Asura_Container::ReadFromChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 389
// pdbx: overlap: the first line entry of Asura_Container_SoundEvent::WriteToChunkStream is line 392, but line 397 is the first free one
// match: 0x00EDCCA0
// Asura_Container_SoundEvent::WriteToChunkStream
void Asura_Container_SoundEvent::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 1;
    xStream << m_uSoundEventHash;
    xStream << m_uSEFlags;
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 399
// pdbx: overlap: the first line entry of Asura_Container_Collection::Asura_Container_Collection is line 406, but line 407 is the first free one
// match: 0x00EDCD30
// Asura_Container_Collection::Asura_Container_Collection
Asura_Container_Collection::Asura_Container_Collection()
    : m_uCollectionFlags(0u)
{
} // pdbx: the closing brace's line entry is line 407
// pdbx: overlap: the first line entry of Asura_Container_Collection::~Asura_Container_Collection is line 410, but line 414 is the first free one
// match: 0x00EDD230
// Asura_Container_Collection::~Asura_Container_Collection
Asura_Container_Collection::~Asura_Container_Collection()
{
    Reset();
} // pdbx: the closing brace's line entry is line 412
// pdbx: overlap: the first line entry of Asura_Container_Collection::Reset is line 415, but line 421 is the first free one
// match: 0x00EDD2D0
// Asura_Container_Collection::Reset
void Asura_Container_Collection::Reset()
{
    m_xCachedData.Reset();
} // pdbx: the closing brace's line entry is line 418
// match: 0x00EDD330
// Asura_Container_Collection::ReadFromChunkStream
void Asura_Container_Collection::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;


    Reset();

    switch (iVersion)
    {
        case 0:
        {


            unsigned int uNumChildren;
            xStream >> uNumChildren;

            if (uNumChildren > 0u)
            {
                m_xChildCollection.Clear();
                m_xChildCollection.Reserve(uNumChildren);


                unsigned int *puArray = new unsigned int[uNumChildren];
                Asura_ReadFromStream_Array_Wrapper<unsigned int> xArray(uNumChildren, puArray);

                xStream >> xArray;

                for (unsigned int u = 0u; u < uNumChildren; u++)
                {
                    m_xChildCollection.PushBack(puArray[u]);
                }

                delete[] puArray;
            }

            break;
        }

        case 1:
        {


            unsigned int uNumChildren;
            xStream >> uNumChildren;

            if (uNumChildren > 0u)
            {
                m_xChildCollection.Clear();
                m_xChildCollection.Reserve(uNumChildren);


                unsigned int *puArray = new unsigned int[uNumChildren];
                Asura_ReadFromStream_Array_Wrapper<unsigned int> xArray(uNumChildren, puArray);

                xStream >> xArray;

                for (unsigned int u = 0u; u < uNumChildren; u++)
                {
                    m_xChildCollection.PushBack(puArray[u]);
                }

                delete[] puArray;
            }

            m_xStateMachine.ReadFromChunkStream(xStream);
            break;
        }

        case 2:

            Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xChildCollection, xStream);
            Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xEventCollection, xStream);
            m_xStateMachine.ReadFromChunkStream(xStream);
            break;

        case 3:


            Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xChildCollection, xStream);
            Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xEventCollection, xStream);
            Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xMeshOnAnimFinishEvent, xStream);
            m_xStateMachine.ReadFromChunkStream(xStream);
            break;

        case 4:


            xStream >> m_uCollectionFlags;

            Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xChildCollection, xStream);
            Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xEventCollection, xStream);
            Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xMeshOnAnimFinishEvent, xStream);
            m_xStateMachine.ReadFromChunkStream(xStream);
            break;

        default:


            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Collection", iVersion);
            break;
    }

    Asura_Container::ReadFromChunkStream(xStream);
}
// pdbx: overlap: the first line entry of Asura_Container_Collection::WriteToChunkStream is line 537, but line 540 is the first free one
// match: 0x00EDD870
// Asura_Container_Collection::WriteToChunkStream
void Asura_Container_Collection::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 4;
    xStream << m_uCollectionFlags;
    Asura_CollectionHelper_Serialisation::WriteToChunkStream<Asura_Collection_Vector<unsigned int> >(m_xChildCollection, xStream);
    Asura_CollectionHelper_Serialisation::WriteToChunkStream<Asura_Collection_Vector<Asura_Event> >(m_xEventCollection, xStream);
    Asura_CollectionHelper_Serialisation::WriteToChunkStream<Asura_Collection_Vector<unsigned int> >(m_xMeshOnAnimFinishEvent, xStream);
    m_xStateMachine.WriteToChunkStream(xStream);
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 548
// pdbx: overlap: the first line entry of Asura_Container_Collection::UpdateCachedData is line 554, but line 553 is the first free one
// match: 0x00EDD940
// Asura_Container_Collection::UpdateCachedData
void Asura_Container_Collection::UpdateCachedData() const
{
    unsigned short usIndex = 0;

    m_xCachedData.m_sHealthIndex = -1;
    m_xCachedData.m_sFirstBlueprint = -1;
    m_xCachedData.m_sLastBlueprint = -1;

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next(), usIndex++)
    {
        const unsigned int uHash = xIterator.GetData();
        const Asura_Container *const pxContainer = Asura_Container_System::FindContainer(uHash);
        if (pxContainer != NULL)
        {
            const unsigned int uClass = pxContainer->GetClassification();
            if (uClass == AsuraContainerClass_Health)
            {
                m_xCachedData.m_sHealthIndex = usIndex;
            }
            else if (uClass == AsuraContainerClass_Blueprint)
            {
                if (m_xCachedData.m_sFirstBlueprint == -1)
                {
                    m_xCachedData.m_sFirstBlueprint = usIndex;
                }
                m_xCachedData.m_sLastBlueprint = usIndex;
            }
        }
    }
}
// pdbx: overlap: the first line entry of Asura_Container_Collection::FindHealthIndex is line 590, but line 590 is the first free one
// match: 0x00EDDAC0
// Asura_Container_Collection::FindHealthIndex
int Asura_Container_Collection::FindHealthIndex() const
{
    if (m_xCachedData.m_sHealthIndex == -2) {
        UpdateCachedData();
    }
    return m_xCachedData.m_sHealthIndex;
} // pdbx: the closing brace's line entry is line 597


// match: 0x00EDDB30
// Asura_Container_Collection::FindBlueprintContainer
const Asura_Container_Blueprint *Asura_Container_Collection::FindBlueprintContainer(unsigned int uBlueprintTypeHash) const
{
    unsigned int uFirst = 0u;
    unsigned int uLast = 0u;

    if (!FindBlueprintIndices(uFirst, uLast))
    {
        return NULL;
    }

    for (unsigned int u = uFirst; u <= uLast; u++)
    {
        const unsigned int uHash = m_xChildCollection[u];
        const Asura_Container *const pxContainer = Asura_Container_System::FindContainer(uHash);
        if (pxContainer != NULL && pxContainer->GetClassification() == AsuraContainerClass_Blueprint)
        {
            const Asura_Container_Blueprint *const pxBPContainer = static_cast<const Asura_Container_Blueprint *>(pxContainer);
            if (uBlueprintTypeHash == 0u || uBlueprintTypeHash == pxBPContainer->GetBlueprintTypeHash())
            {
                return pxBPContainer;
            }
        }
    }

    return NULL;
}
// pdbx: overlap: the first line entry of Asura_Container_Collection::FindBlueprintIndices is line 639, but line 637 is the first free one
// match: 0x00EDDCA0
// Asura_Container_Collection::FindBlueprintIndices
bool Asura_Container_Collection::FindBlueprintIndices(unsigned int &uFirst, unsigned int &uLast) const
{
    if (m_xCachedData.m_sFirstBlueprint == -2) {
        UpdateCachedData();
    }
    if (m_xCachedData.m_sFirstBlueprint < 0) {


        return false;
    }


    uFirst = m_xCachedData.m_sFirstBlueprint;
    uLast = m_xCachedData.m_sLastBlueprint;

    ASURA_ASSERT(m_xChildCollection.IsIndexValid(uFirst), "Invalid first blueprint index");
    ASURA_ASSERT(m_xChildCollection.IsIndexValid(uLast), "Invalid last blueprint index");
    return true;
}


// match: 0x00EDDE20
// Asura_Container_Collection::GetChildMesh
bool Asura_Container_Collection::GetChildMesh(unsigned int uChildIndex, const Asura_Container_Attachment *&pxAttachment, const Asura_Container_Mesh *&pxMesh) const
{
    pxAttachment = NULL;
    pxMesh = NULL;

    const unsigned int uChildHash = GetChildContainerHash(uChildIndex);
    if (uChildHash != 0u)
    {
        const Asura_Container *pxChildContainer = Asura_Container_System::FindContainer(uChildHash);
        if (pxChildContainer != NULL && pxChildContainer->GetClassification() == AsuraContainerClass_Attachment)
        {
            pxAttachment = static_cast<const Asura_Container_Attachment *>(pxChildContainer);
            pxChildContainer = Asura_Container_System::FindContainer(pxAttachment->GetChildContainerHash());
        }

        if (pxChildContainer != NULL && pxChildContainer->GetClassification() == AsuraContainerClass_Mesh)
        {
            pxMesh = static_cast<const Asura_Container_Mesh *>(pxChildContainer);
            return true;
        }
    }

    return false;
}

























































// match: 0x00EDDF20
// Asura_Container_Attachment::Asura_Container_Attachment
Asura_Container_Attachment::Asura_Container_Attachment()
    : m_uChildContainerHash(0u), m_uMarkerPointHash(0u), m_xAttachPosition(Asura_Maths::ZeroVector3), m_xAttachQuat(Asura_Maths::IdentityQuat), m_uAttachmentFlags(1u), m_uCachedChildClass(0u)
{
}











// match: 0x00EDE0C0
// Asura_Container_Attachment::ReadFromChunkStream
void Asura_Container_Attachment::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;

    m_uAttachmentFlags = 0u;

    switch (iVersion)
    {
        case 0:
            xStream >> m_uChildContainerHash;
            xStream >> m_xAttachPosition;
            xStream >> m_xAttachQuat;
            m_uMarkerPointHash = 0u;
            break;

        case 1:
            xStream >> m_uChildContainerHash;
            xStream >> m_xAttachPosition;
            xStream >> m_xAttachQuat;
            xStream >> m_uMarkerPointHash;
            break;

        case 2:
        {
            bool bAttachToPhysicsObject;
            xStream >> m_uChildContainerHash;
            xStream >> m_xAttachPosition;
            xStream >> m_xAttachQuat;
            xStream >> m_uMarkerPointHash;
            xStream >> bAttachToPhysicsObject;
            xStream.Skip4BytePadding();

            if (bAttachToPhysicsObject)
            {
                m_uAttachmentFlags |= 2;
            }
            break;
        }

        case 3:
        {
            bool bAttachToPhysicsObject;
            bool bPositionTakenFromCentreOfObject;
            xStream >> m_uChildContainerHash;
            xStream >> m_xAttachPosition;
            xStream >> m_xAttachQuat;
            xStream >> m_uMarkerPointHash;
            xStream >> bAttachToPhysicsObject;
            xStream >> bPositionTakenFromCentreOfObject;
            xStream.Skip4BytePadding();

            if (bAttachToPhysicsObject)
            {
                m_uAttachmentFlags |= 2;
            }
            if (bPositionTakenFromCentreOfObject)
            {
                m_uAttachmentFlags |= 4;
            }
            break;
        }

        case 4:
            xStream >> m_uChildContainerHash;
            xStream >> m_xAttachPosition;
            xStream >> m_xAttachQuat;
            xStream >> m_uMarkerPointHash;
            xStream >> m_uAttachmentFlags;
            break;

        default:
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Attachment", iVersion);
            break;
    }

    UpdateHasOffsetFlag();
    Asura_Container::ReadFromChunkStream(xStream);
}
// pdbx: overlap: the first line entry of Asura_Container_Attachment::WriteToChunkStream is line 858, but line 858 is the first free one
// match: 0x00EDE510
// Asura_Container_Attachment::WriteToChunkStream
void Asura_Container_Attachment::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 4;
    xStream << m_uChildContainerHash;
    xStream << m_xAttachPosition;
    xStream << m_xAttachQuat;
    xStream << m_uMarkerPointHash;
    xStream << m_uAttachmentFlags;
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 868


// match: 0x00EDE5D0
// Asura_Container_Attachment::ApplyOffset
void Asura_Container_Attachment::ApplyOffset(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOri, Asura_Vector_3 &xNewPosition, Asura_Matrix_3x3 &xNewOri) const
{

    xNewPosition = m_xAttachPosition * xOri + xPosition;
    m_xAttachQuat.ToMatrix(xNewOri);

    if (!IsOrientationOffsetInWorldSpace()) {

        xNewOri = xOri * xNewOri;
    }
}



// match: 0x00EDE6F0
// Asura_Container_Attachment::GetNumInputs
unsigned int Asura_Container_Attachment::GetNumInputs() const
{
    if (GetChildClassification() == AsuraContainerClass_Collection) {
        const Asura_Container *const pxContainer = Asura_Container_System::FindContainer(m_uChildContainerHash);
        ASURA_ASSERTF(pxContainer, "Container not found (0x%08x)", m_uChildContainerHash);
        if (pxContainer != NULL) {
            return pxContainer->GetNumInputs();
        }
    }
    return 1u;
} // pdbx: the closing brace's line entry is line 905
// pdbx: overlap: the first line entry of Asura_Container_Attachment::GetChildClassification is line 912, but line 914 is the first free one
// match: 0x00EDE810
// Asura_Container_Attachment::GetChildClassification
unsigned int Asura_Container_Attachment::GetChildClassification() const
{
    if (m_uCachedChildClass == 0u && m_uChildContainerHash != 0u) {
        const Asura_Container *const pxContainer = Asura_Container_System::FindContainer(m_uChildContainerHash);
        ASURA_ASSERTF(pxContainer, "Container not found (0x%08x)", m_uChildContainerHash);
        if (pxContainer != NULL) {
            m_uCachedChildClass = pxContainer->GetClassification();
        }
    }
    return m_uCachedChildClass;
} // pdbx: the closing brace's line entry is line 925
// pdbx: overlap: the first line entry of Asura_Container_Attachment::UpdateHasOffsetFlag is line 933, but line 940 is the first free one
// match: 0x00EDE930
// Asura_Container_Attachment::UpdateHasOffsetFlag
void Asura_Container_Attachment::UpdateHasOffsetFlag()
{
    const bool bHasOffset = m_xAttachPosition != Asura_Maths::ZeroVector3 || m_xAttachQuat != Asura_Maths::IdentityQuat;
    if (bHasOffset)
    {
        m_uAttachmentFlags |= 1;
    }
    else
    {
        m_uAttachmentFlags &= ~1;
    }
}
// pdbx: overlap: the first line entry of Asura_Container_PFX::ReadFromChunkStream is line 956, but line 955 is the first free one
// match: 0x00EDEA00
// Asura_Container_PFX::ReadFromChunkStream
void Asura_Container_PFX::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 2)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_PFX", iVersion);
            return;
    }
    Asura_Vector_3 xDummyPos;
    Asura_Matrix_3x3 xDummyOri;
    // unrec +0x00D2: mov eax, dword ptr [edx + 4]
    // unrec +0x00D5: call eax
    if (iVersion >= 1) {
        xStream >> m_uPFXFlags;
    }
    if (iVersion >= 2) {
        xStream >> m_fInitialDelay;
    }
    Asura_Container::ReadFromChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 982
// pdbx: overlap: the first line entry of Asura_Container_PFX::WriteToChunkStream is line 985, but line 992 is the first free one
// match: 0x00EDEBF0
// Asura_Container_PFX::WriteToChunkStream
void Asura_Container_PFX::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 2;
    Asura_Vector_3 xDummyPos(Asura_Maths::ZeroVector3);
    Asura_Matrix_3x3 xDummyOri(Asura_Maths::IdentityMatrix3x3);
    // unrec +0x0061: mov eax, dword ptr [edx + 8]
    // unrec +0x0064: call eax
    xStream << m_uPFXFlags;
    xStream << m_fInitialDelay;
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 997
// pdbx: overlap: the first line entry of Asura_Container_Corona_Param::ResetToDefaults is line 1006, but line 1007 is the first free one
// match: 0x00EDED30
// Asura_Container_Corona_Param::ResetToDefaults
void Asura_Container_Corona_Param::ResetToDefaults()
{
    m_uCoronaTextureHash = 0u;
    m_fCoronaSize = 1.0f;
    m_fCoronaDepth = 2.0f;
    m_xCoronaColour = Asura_RGBA(1.0f, 1.0f, 1.0f, 1.0f);
    m_uCoronaFlags = 6u;
} // pdbx: the closing brace's line entry is line 1013
// pdbx: overlap: the first line entry of Asura_Container_Corona_Param::ReadFromChunkStream is line 1019, but line 1018 is the first free one
// match: 0x00EDEDF0
// Asura_Container_Corona_Param::ReadFromChunkStream
void Asura_Container_Corona_Param::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 0)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Corona_Param", iVersion);
            return;
    }
    xStream >> m_uCoronaTextureHash;
    xStream >> m_fCoronaSize;
    xStream >> m_fCoronaDepth;
    xStream >> m_xCoronaColour;
    xStream >> m_uCoronaFlags;
} // pdbx: the closing brace's line entry is line 1034
// pdbx: overlap: the first line entry of Asura_Container_Corona_Param::WriteToChunkStream is line 1037, but line 1049 is the first free one
// match: 0x00EDEF80
// Asura_Container_Corona_Param::WriteToChunkStream
void Asura_Container_Corona_Param::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    xStream << m_uCoronaTextureHash;
    xStream << m_fCoronaSize;
    xStream << m_fCoronaDepth;
    xStream << m_xCoronaColour;
    xStream << m_uCoronaFlags;
} // pdbx: the closing brace's line entry is line 1044
// pdbx: overlap: the first line entry of Asura_Container_Corona::ReadFromChunkStream is line 1052, but line 1061 is the first free one
// match: 0x00EDF040
// Asura_Container_Corona::ReadFromChunkStream
void Asura_Container_Corona::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 0)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Corona", iVersion);
            return;
    }
    m_xParam.ReadFromChunkStream(xStream);
    Asura_Container::ReadFromChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1065
// pdbx: overlap: the first line entry of Asura_Container_Corona::WriteToChunkStream is line 1068, but line 1089 is the first free one
// match: 0x00EDF190
// Asura_Container_Corona::WriteToChunkStream
void Asura_Container_Corona::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    m_xParam.WriteToChunkStream(xStream);
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1074
// pdbx: overlap: the first line entry of Asura_Container_LightShaft_Param::ResetToDefaults is line 1083, but line 1098 is the first free one
// match: 0x00EDF210
// Asura_Container_LightShaft_Param::ResetToDefaults
void Asura_Container_LightShaft_Param::ResetToDefaults()
{
    m_afRadius[0] = 0.0f;
    m_afRadius[1] = 2.5f;
    m_afDistance[0] = 0.0f;
    m_afDistance[1] = 10.0f;
    // unrec +0x008C: call 0xaee122
    m_axColour[1] = Asura_RGBA(0.0f, 0.0f, 0.0f, 1.0f);
    m_auTextureHash[0] = 0u;
    m_auTextureHash[1] = 0u;
    m_afTextureUScale[0] = 1.0f;
    m_afTextureUScale[1] = 1.0f;
    m_afTextureScrollRate[0] = 0.0f;
    m_afTextureScrollRate[1] = 0.0f;
    m_fDistFadeStart = 150.0f;
    m_fDistFadeRange = 10.0f;
    m_fCloseFadeStart = 0.0f;
    m_fCloseFadeRange = 10.0f;
    m_fCoronaAngleRange = 0.600000024f;
    m_xCoronaParam.ResetToDefaults();
} // pdbx: the closing brace's line entry is line 1109
// pdbx: overlap: the first line entry of Asura_Container_LightShaft_Param::ReadFromChunkStream is line 1115, but line 1123 is the first free one
// match: 0x00EDF400
// Asura_Container_LightShaft_Param::ReadFromChunkStream
void Asura_Container_LightShaft_Param::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int i;
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 1)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_LightShaft_Param", iVersion);
            return;
    }
    i = 0;
    for (; i < 2; i = i + 1) {
        // unrec +0x00C9: lea edx, [ecx + eax*4]
        // unrec +0x00CC: push edx
        // unrec +0x00D0: call 0xaf3131
        // unrec +0x00DB: lea edx, [ecx + eax*4 + 8]
        // unrec +0x00DF: push edx
        // unrec +0x00E3: call 0xaf3131
        // unrec +0x00F1: lea edx, [ecx + eax + 0x10]
        // unrec +0x00F5: push edx
        // unrec +0x00F9: call 0xb2334f
        // unrec +0x0104: lea edx, [ecx + eax*4 + 0x30]
        // unrec +0x0108: push edx
        // unrec +0x010C: call 0xaf3163
        // unrec +0x0117: lea edx, [ecx + eax*4 + 0x38]
        // unrec +0x011B: push edx
        // unrec +0x011F: call 0xaf3131
        // unrec +0x012A: lea edx, [ecx + eax*4 + 0x40]
        // unrec +0x012E: push edx
        // unrec +0x0132: call 0xaf3131
    }
    xStream >> m_fDistFadeStart;
    xStream >> m_fDistFadeRange;
    if (iVersion >= 1) {
        xStream >> m_fCloseFadeStart;
        xStream >> m_fCloseFadeRange;
    }
    xStream >> m_fCoronaAngleRange;
    m_xCoronaParam.ReadFromChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1148
// pdbx: overlap: the first line entry of Asura_Container_LightShaft_Param::WriteToChunkStream is line 1151, but line 1179 is the first free one
// match: 0x00EDF660
// Asura_Container_LightShaft_Param::WriteToChunkStream
void Asura_Container_LightShaft_Param::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    int i;
    xStream << 1;
    i = 0;
    for (; i < 2; i = i + 1) {
        xStream << m_afRadius[i];
        xStream << m_afDistance[i];
        // unrec +0x007D: lea edx, [ecx + eax + 0x10]
        // unrec +0x0081: push edx
        // unrec +0x0085: call 0xae7980
        xStream << m_auTextureHash[i];
        xStream << m_afTextureUScale[i];
        xStream << m_afTextureScrollRate[i];
    }
    xStream << m_fDistFadeStart;
    xStream << m_fDistFadeRange;
    xStream << m_fCloseFadeStart;
    xStream << m_fCloseFadeRange;
    xStream << m_fCoronaAngleRange;
    m_xCoronaParam.WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1172
// pdbx: overlap: the first line entry of Asura_Container_LightShaft::ReadFromChunkStream is line 1181, but line 1205 is the first free one
// match: 0x00EDF800
// Asura_Container_LightShaft::ReadFromChunkStream
void Asura_Container_LightShaft::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 0)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_LightShaft", iVersion);
            return;
    }
    m_xParam.ReadFromChunkStream(xStream);
    Asura_Container::ReadFromChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1194
// pdbx: overlap: the first line entry of Asura_Container_LightShaft::WriteToChunkStream is line 1197, but line 1233 is the first free one
// match: 0x00EDF950
// Asura_Container_LightShaft::WriteToChunkStream
void Asura_Container_LightShaft::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    m_xParam.WriteToChunkStream(xStream);
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1203
// pdbx: overlap: the first line entry of Asura_Container_Projector_Param::ResetToDefaults is line 1212, but line 1242 is the first free one
// match: 0x00EDF9D0
// Asura_Container_Projector_Param::ResetToDefaults
void Asura_Container_Projector_Param::ResetToDefaults()
{
    m_uTextureHash = 0u;
    m_uDetailTextureHash = 0u;
    m_fFoV = Asura_Maths::Deg90 / 2.0f;
    m_fMinRange = 1.0f;
    m_fMaxRange = 20.0f;
    m_fParallelScale = 1.0f;
    m_afRGB[0] = 1.0f;
    m_afRGB[1] = 1.0f;
    m_afRGB[2] = 1.0f;
    m_fInnerFoV = Asura_Maths::Deg90 / 4.0f;
    m_fFalloffInnerRatio = 0.0f;
    m_fFalloffPower = 1.0f;
    m_fUScrollSpeed = 0.0f;
    m_fVScrollSpeed = 0.0f;
    m_fUScrollRange = 0.0f;
    m_fVScrollRange = 0.0f;
    m_fDetailTextureScaleX = 4.0f;
    m_fDetailTextureScaleY = 4.0f;
    m_fUVAspect = 1.0f;
    m_uFlags = 0u;
    m_fDistFadeStart = 150.0f;
    m_fDistFadeRange = 10.0f;
} // pdbx: the closing brace's line entry is line 1250
// pdbx: overlap: the first line entry of Asura_Container_Projector_Param::ReadFromChunkStream is line 1257, but line 1270 is the first free one
// match: 0x00EDFBC0
// Asura_Container_Projector_Param::ReadFromChunkStream
void Asura_Container_Projector_Param::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 3)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Projector_Param", iVersion);
            return;
    }
    xStream >> m_uTextureHash;
    xStream >> m_uDetailTextureHash;
    xStream >> m_fFoV;
    xStream >> m_fMinRange;
    xStream >> m_fMaxRange;
    xStream >> m_fParallelScale;
    xStream >> m_afRGB[0];
    xStream >> m_afRGB[1];
    xStream >> m_afRGB[2];
    xStream >> m_fInnerFoV;
    xStream >> m_fFalloffInnerRatio;
    xStream >> m_fFalloffPower;
    xStream >> m_fUScrollSpeed;
    xStream >> m_fVScrollSpeed;
    xStream >> m_fUScrollRange;
    xStream >> m_fVScrollRange;
    if (iVersion == 0) {
        xStream >> m_fDetailTextureScaleX;
        m_fDetailTextureScaleY = m_fDetailTextureScaleX;
    } else {
        xStream >> m_fDetailTextureScaleX;
        xStream >> m_fDetailTextureScaleY;
    }
    xStream >> m_fUVAspect;
    if (iVersion < 2) {
        xStream.Skip(24u);
    }
    xStream >> m_uFlags;
    if (iVersion < 3) {
        const unsigned int uOldType = m_uFlags & 255;
        if (uOldType > 6u) {
            m_uFlags = 0u;
        } else {
            if (uOldType != 2u) {
                m_uFlags = m_uFlags & 0xFFFFFF00;
            }
        }
    }
    xStream >> m_fDistFadeStart;
    xStream >> m_fDistFadeRange;
} // pdbx: the closing brace's line entry is line 1332
// pdbx: overlap: the first line entry of Asura_Container_Projector_Param::WriteToChunkStream is line 1335, but line 1337 is the first free one
// match: 0x00EDFF30
// Asura_Container_Projector_Param::WriteToChunkStream
void Asura_Container_Projector_Param::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 3;
    xStream << m_uTextureHash;
    xStream << m_uDetailTextureHash;
    xStream << m_fFoV;
    xStream << m_fMinRange;
    xStream << m_fMaxRange;
    xStream << m_fParallelScale;
    xStream << m_afRGB[0];
    xStream << m_afRGB[1];
    xStream << m_afRGB[2];

    xStream << m_fInnerFoV;
    xStream << m_fFalloffInnerRatio;
    xStream << m_fFalloffPower;


    xStream << m_fUScrollSpeed;
    xStream << m_fVScrollSpeed;
    xStream << m_fUScrollRange;
    xStream << m_fVScrollRange;


    xStream << m_fDetailTextureScaleX;
    xStream << m_fDetailTextureScaleY;
    xStream << m_fUVAspect;


    xStream << m_uFlags;


    xStream << m_fDistFadeStart;
    xStream << m_fDistFadeRange;
}




// match: 0x00EE0170
// Asura_Container_Projector::ReadFromChunkStream
void Asura_Container_Projector::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 1)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Projector", iVersion);
            return;
    }
    m_xParam.ReadFromChunkStream(xStream);
    if (iVersion >= 1) {
        m_xShadowParam.ReadFromChunkStream(xStream);
    } else {
        m_xShadowParam.m_uFlags = 0u;
    }
    Asura_Container::ReadFromChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1405
// pdbx: overlap: the first line entry of Asura_Container_Projector::WriteToChunkStream is line 1408, but line 1411 is the first free one
// match: 0x00EE02F0
// Asura_Container_Projector::WriteToChunkStream
void Asura_Container_Projector::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 1;
    m_xParam.WriteToChunkStream(xStream);
    m_xShadowParam.WriteToChunkStream(xStream);
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1415
// pdbx: overlap: the first line entry of Asura_Container_Photon_Param::ResetToDefaults is line 1424, but line 1421 is the first free one
// match: 0x00EE0380
// Asura_Container_Photon_Param::ResetToDefaults
void Asura_Container_Photon_Param::ResetToDefaults()
{
    m_afRGB[0] = 1.0f;
    m_afRGB[1] = 1.0f;
    m_afRGB[2] = 1.0f;

    m_fPhotonRange = 10.0f;


    m_xLightVolume.Reset();
    m_xLightVolumeOrient.Identity();


    m_fLimitingAngleInner = Asura_Maths::Deg180;
    m_fLimitingAngleOuter = Asura_Maths::DegToRad(200.0f);


    m_uProjCubeTextureHash = 0u;
    m_uProjCubeBlurredTextureHash = 0u;

    m_fProjCubeLerpDist = 5.0f;


    m_fFalloffInnerRatio = 0.0f;
    m_fFalloffPower = 1.0f;


    m_uFlags = 8u;


    m_fDistFadeStart = 150.0f;
    m_fDistFadeRange = 10.0f;
}


// match: 0x00EE0530
// Asura_Container_Photon_Param::ReadFromChunkStream
void Asura_Container_Photon_Param::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 0)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Photon_Param", iVersion);
            return;
    }
    xStream >> m_afRGB[0];
    xStream >> m_afRGB[1];
    xStream >> m_afRGB[2];
    xStream >> m_fPhotonRange;
    xStream >> m_xLightVolume;
    xStream >> m_xLightVolumeOrient;
    xStream >> m_fLimitingAngleInner;
    xStream >> m_fLimitingAngleOuter;
    xStream >> m_uProjCubeTextureHash;
    xStream >> m_uProjCubeBlurredTextureHash;
    xStream >> m_fProjCubeLerpDist;


    xStream >> m_fFalloffInnerRatio;
    xStream >> m_fFalloffPower;


    xStream >> m_uFlags;


    xStream >> m_fDistFadeStart;
    xStream >> m_fDistFadeRange;
} // pdbx: the closing brace's line entry is line 1505
// pdbx: overlap: the first line entry of Asura_Container_Photon_Param::WriteToChunkStream is line 1508, but line 1506 is the first free one
// match: 0x00EE0790
// Asura_Container_Photon_Param::WriteToChunkStream
void Asura_Container_Photon_Param::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    xStream << m_afRGB[0];
    xStream << m_afRGB[1];
    xStream << m_afRGB[2];

    xStream << m_fPhotonRange;


    xStream << m_xLightVolume;
    xStream << m_xLightVolumeOrient;


    xStream << m_fLimitingAngleInner;
    xStream << m_fLimitingAngleOuter;


    xStream << m_uProjCubeTextureHash;
    xStream << m_uProjCubeBlurredTextureHash;

    xStream << m_fProjCubeLerpDist;


    xStream << m_fFalloffInnerRatio;
    xStream << m_fFalloffPower;


    xStream << m_uFlags;


    xStream << m_fDistFadeStart;
    xStream << m_fDistFadeRange;
}




// match: 0x00EE0940
// Asura_Container_Photon::ReadFromChunkStream
void Asura_Container_Photon::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 1)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Photon", iVersion);
            return;
    }
    m_xParam.ReadFromChunkStream(xStream);
    if (iVersion >= 1) {
        m_xShadowParam.ReadFromChunkStream(xStream);
    } else {
        m_xShadowParam.m_uFlags = 0u;
    }
    Asura_Container::ReadFromChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1573
// pdbx: overlap: the first line entry of Asura_Container_Photon::WriteToChunkStream is line 1576, but line 1579 is the first free one
// match: 0x00EE0AC0
// Asura_Container_Photon::WriteToChunkStream
void Asura_Container_Photon::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 1;
    m_xParam.WriteToChunkStream(xStream);
    m_xShadowParam.WriteToChunkStream(xStream);
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1583
// match: 0x00EE0B50
// Asura_Container_Strobe::Asura_Container_Strobe
Asura_Container_Strobe::Asura_Container_Strobe()
{
    m_fMinTimeOff = 1.0f;
    m_fMaxTimeOff = 1.0f;
    m_fMinTimeOn = 1.0f;
    m_fMaxTimeOn = 1.0f;
} // pdbx: the closing brace's line entry is line 1594
// pdbx: overlap: the first line entry of Asura_Container_Strobe::ReadFromChunkStream is line 1600, but line 1598 is the first free one
// match: 0x00EE0CC0
// Asura_Container_Strobe::ReadFromChunkStream
void Asura_Container_Strobe::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 0)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Strobe", iVersion);
            return;
    }
    xStream >> m_fMinTimeOff;
    xStream >> m_fMaxTimeOff;
    xStream >> m_fMinTimeOn;
    xStream >> m_fMaxTimeOn;
    Asura_Container::ReadFromChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1616
// pdbx: overlap: the first line entry of Asura_Container_Strobe::WriteToChunkStream is line 1619, but line 1629 is the first free one
// match: 0x00EE0E50
// Asura_Container_Strobe::WriteToChunkStream
void Asura_Container_Strobe::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    xStream << m_fMinTimeOff;
    xStream << m_fMaxTimeOff;
    xStream << m_fMinTimeOn;
    xStream << m_fMaxTimeOn;
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1628
// pdbx: overlap: the first line entry of Asura_Container_GraphColour_Param::Asura_Container_GraphColour_Param is line 1636, but line 1641 is the first free one
// match: 0x00EE0F10
// Asura_Container_GraphColour_Param::Asura_Container_GraphColour_Param
Asura_Container_GraphColour_Param::Asura_Container_GraphColour_Param()
{
    ResetToDefaults(false);
} // pdbx: the closing brace's line entry is line 1645
// pdbx: overlap: the first line entry of Asura_Container_GraphColour_Param::ResetToDefaults is line 1648, but line 1648 is the first free one
// match: 0x00EE0F80
// Asura_Container_GraphColour_Param::ResetToDefaults
void Asura_Container_GraphColour_Param::ResetToDefaults(bool bInitialiseGraphs)
{
    m_uFlags = 8u;
    m_fGraphDuration = 10.0f;
    if (bInitialiseGraphs) {
        Asura_RGBA xColour(1.0f, 1.0f, 1.0f, 1.0f);
        // unrec +0x0074: sub esp, 0x10
        // unrec +0x0077: mov ecx, esp
        // unrec +0x007D: call 0xb01b14
        // unrec +0x0082: sub esp, 0x10
        // unrec +0x0085: mov ecx, esp
        // unrec +0x008B: call 0xb01b14
        // unrec +0x0098: call 0xb2113a
        m_xFlickerGraph.Initialise(16u, 0.0f, 0.0f, 0.0f, 1.0f);
        m_xColourRangeGraph.SetClampingValues(true, false, 0.0f, 1.0f);
        m_xFlickerGraph.SetClampingValues(true, false, 0.0f, 1.0f);
    }
} // pdbx: the closing brace's line entry is line 1662
// pdbx: overlap: the first line entry of Asura_Container_GraphColour_Param::ReadFromChunkStream is line 1668, but line 1670 is the first free one
// match: 0x00EE1110
// Asura_Container_GraphColour_Param::ReadFromChunkStream
void Asura_Container_GraphColour_Param::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 0)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_GraphColour_Param", iVersion);
            return;
    }
    xStream >> m_uFlags;
    xStream >> m_fGraphDuration;
    m_xColourRangeGraph.ReadFromChunkStream(xStream);
    m_xFlickerGraph.ReadFromChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1683
// pdbx: overlap: the first line entry of Asura_Container_GraphColour_Param::WriteToChunkStream is line 1686, but line 1700 is the first free one
// match: 0x00EE1280
// Asura_Container_GraphColour_Param::WriteToChunkStream
void Asura_Container_GraphColour_Param::WriteToChunkStream(Asura_Chunk_Stream &xStream, bool bExporting) const
{
    xStream << 0;
    xStream << m_uFlags;
    xStream << m_fGraphDuration;
    m_xColourRangeGraph.WriteToChunkStream(xStream, bExporting, false);
    m_xFlickerGraph.WriteToChunkStream(xStream, bExporting, false);
} // pdbx: the closing brace's line entry is line 1695
// pdbx: overlap: the first line entry of Asura_Container_GraphColour::ReadFromChunkStream is line 1703, but line 1711 is the first free one
// match: 0x00EE1340
// Asura_Container_GraphColour::ReadFromChunkStream
void Asura_Container_GraphColour::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 0)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_GraphColour", iVersion);
            return;
    }
    m_xParam.ReadFromChunkStream(xStream);
    Asura_Container::ReadFromChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1716
// pdbx: overlap: the first line entry of Asura_Container_GraphColour::WriteToChunkStream is line 1719, but line 1739 is the first free one
// match: 0x00EE1490
// Asura_Container_GraphColour::WriteToChunkStream
void Asura_Container_GraphColour::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    m_xParam.WriteToChunkStream(xStream, true);
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1726
// pdbx: overlap: the first line entry of Asura_Container_Health::Asura_Container_Health is line 1736, but line 1748 is the first free one
// match: 0x00EE1510
// Asura_Container_Health::Asura_Container_Health
Asura_Container_Health::Asura_Container_Health()
{
    m_fInitialHealth = 100.0f;
    m_fMaxHealth = 100.0f;
    m_fEnergyAbsorption = 1.0f;
} // pdbx: the closing brace's line entry is line 1737
// pdbx: overlap: the first line entry of Asura_Container_Health::ReadFromChunkStream is line 1749, but line 1757 is the first free one
// match: 0x00EE1670
// Asura_Container_Health::ReadFromChunkStream
void Asura_Container_Health::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    switch (iVersion)
    {
        case 0:
            xStream >> m_fInitialHealth;
            xStream >> m_fMaxHealth;
            m_fEnergyAbsorption = 1.0f;
            Asura_Container::ReadFromChunkStream(xStream);
            break;

        case 1:
        xStream >> m_fInitialHealth;
        xStream >> m_fMaxHealth;
        xStream >> m_fEnergyAbsorption;
        Asura_Container::ReadFromChunkStream(xStream);
            break;

        default:
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Health", iVersion);
            break;
    }
} // pdbx: the closing brace's line entry is line 1781
// pdbx: overlap: the first line entry of Asura_Container_Health::WriteToChunkStream is line 1784, but line 1792 is the first free one
// match: 0x00EE1850
// Asura_Container_Health::WriteToChunkStream
void Asura_Container_Health::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 1;
    xStream << m_fInitialHealth;
    xStream << m_fMaxHealth;
    xStream << m_fEnergyAbsorption;
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1792
// match: 0x00EE1900
// Asura_Container_Physics_Param::ResetToDefaults
void Asura_Container_Physics_Param::ResetToDefaults()
{
    m_fGravityScale = 1.0f;
    m_fElasticity = fDEFAULT_ELASTICITY;
    m_fFriction = fDEFAULT_FRICTION;
    m_fDrag = 1.0f - fDEFAULT_AIR_DRAG;
    m_fAngularDrag = 1.0f - fDEFAULT_ANGULAR_DRAG;
    m_fMass = 1.0f;
}


// match: 0x00EE19C0
// Asura_Container_Physics_Param::ReadFromChunkStream
void Asura_Container_Physics_Param::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 0)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Physics_Param", iVersion);
            return;
    }
    xStream >> m_fGravityScale;
    xStream >> m_fElasticity;
    xStream >> m_fFriction;
    xStream >> m_fDrag;
    xStream >> m_fAngularDrag;
    xStream >> m_fMass;
} // pdbx: the closing brace's line entry is line 1836
// pdbx: overlap: the first line entry of Asura_Container_Physics_Param::WriteToChunkStream is line 1839, but line 1847 is the first free one
// match: 0x00EE1B60
// Asura_Container_Physics_Param::WriteToChunkStream
void Asura_Container_Physics_Param::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    xStream << m_fGravityScale;
    xStream << m_fElasticity;
    xStream << m_fFriction;
    xStream << m_fDrag;
    xStream << m_fAngularDrag;
    xStream << m_fMass;
} // pdbx: the closing brace's line entry is line 1848
// pdbx: overlap: the first line entry of Asura_Container_Physics::ReadFromChunkStream is line 1856, but line 1860 is the first free one
// match: 0x00EE1C40
// Asura_Container_Physics::ReadFromChunkStream
void Asura_Container_Physics::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    if (iVersion < 0 || iVersion > 0)
    {
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Physics", iVersion);
            return;
    }
    m_xParam.ReadFromChunkStream(xStream);
    Asura_Container::ReadFromChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1869
// pdbx: overlap: the first line entry of Asura_Container_Physics::WriteToChunkStream is line 1872, but line 1888 is the first free one
// match: 0x00EE1D90
// Asura_Container_Physics::WriteToChunkStream
void Asura_Container_Physics::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    m_xParam.WriteToChunkStream(xStream);
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1878
// pdbx: overlap: the first line entry of Asura_Container_Blueprint::ReadFromChunkStream is line 1894, but line 1897 is the first free one
// match: 0x00EE1E10
// Asura_Container_Blueprint::ReadFromChunkStream
void Asura_Container_Blueprint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    switch (iVersion)
    {
        case 0:
        {
            unsigned int uBlueprintHash;
            xStream >> m_uBlueprintTypeHash;
            xStream >> uBlueprintHash;
            Asura_Container::ReadFromChunkStream(xStream);
            m_uBlueprintHash = uBlueprintHash;
            break;
        }

        case 1:
        xStream >> m_uBlueprintTypeHash;
        Asura_Container::ReadFromChunkStream(xStream);
            break;

        default:
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Blueprint", iVersion);
            break;
    }
} // pdbx: the closing brace's line entry is line 1926
// pdbx: overlap: the first line entry of Asura_Container_Blueprint::WriteToChunkStream is line 1929, but line 1931 is the first free one
// match: 0x00EE1FE0
// Asura_Container_Blueprint::WriteToChunkStream
void Asura_Container_Blueprint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 1;
    xStream << m_uBlueprintTypeHash;
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 1935
// match: 0x00EE2060
// Asura_Container_RadialForce::Asura_Container_RadialForce
Asura_Container_RadialForce::Asura_Container_RadialForce()
    : m_uRadialForceFlags(0u)
{
    m_fInitialDelay = 0.0f;
    m_fRepeatInterval = 0.0f;
} // pdbx: the closing brace's line entry is line 1946








// match: 0x00EE21C0
// Asura_Container_RadialForce::ReadFromChunkStream
void Asura_Container_RadialForce::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uBlueprintHash;
    int iVersion = -1;
    xStream >> iVersion;
    switch (iVersion)
    {
        case 0:
        xStream >> m_uRadialForceFlags;
        xStream >> uBlueprintHash;

        Asura_Container::ReadFromChunkStream(xStream);
        m_uBlueprintHash = uBlueprintHash;
        break;





        case 1:
        xStream >> m_uRadialForceFlags;
        xStream >> uBlueprintHash;
        xStream >> m_fInitialDelay;

        Asura_Container::ReadFromChunkStream(xStream);
        m_uBlueprintHash = uBlueprintHash;
        break;



        case 2:
        xStream >> m_uRadialForceFlags;
        xStream >> m_fInitialDelay;

        Asura_Container::ReadFromChunkStream(xStream);
        break;



        case 3:
        xStream >> m_uRadialForceFlags;
        xStream >> m_fInitialDelay;
        xStream >> m_fRepeatInterval;

        Asura_Container::ReadFromChunkStream(xStream);
        break;



        default:
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_RadialForce", iVersion);
            break;
    }
} // pdbx: the closing brace's line entry is line 2016
// pdbx: overlap: the first line entry of Asura_Container_RadialForce::WriteToChunkStream is line 2019, but line 2020 is the first free one
// match: 0x00EE2480
// Asura_Container_RadialForce::WriteToChunkStream
void Asura_Container_RadialForce::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 3;
    xStream << m_uRadialForceFlags;
    xStream << m_fInitialDelay;
    xStream << m_fRepeatInterval;
    Asura_Container::WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 2026



// match: 0x00EE2530
// Asura_Container_LinearForce::Asura_Container_LinearForce
Asura_Container_LinearForce::Asura_Container_LinearForce()
    : m_uLinearForceFlags(0u)
{
    m_fInitialDelay = 0.0f;
    m_fRepeatInterval = 0.100000001f;
    m_fSphericalVolumeRadius = 5.0f;
} // pdbx: the closing brace's line entry is line 2040
// pdbx: overlap: the first line entry of Asura_Container_LinearForce::~Asura_Container_LinearForce is line 2044, but line 2043 is the first free one
// match: 0x00EE2660
// Asura_Container_LinearForce::~Asura_Container_LinearForce
Asura_Container_LinearForce::~Asura_Container_LinearForce()
{
} // pdbx: the closing brace's line entry is line 2045




// match: 0x00EE26D0
// Asura_Container_LinearForce::ReadFromChunkStream
void Asura_Container_LinearForce::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    Asura_Container::ReadFromChunkStream(xStream);
    switch (iVersion)
    {
        case 0:
        xStream >> m_uLinearForceFlags;
        xStream >> m_fInitialDelay;
        xStream >> m_fRepeatInterval;
        xStream >> m_fSphericalVolumeRadius;
        m_xVolumeGroup.ReadFromChunkStream(xStream);
            break;

        default:
            ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_LinearForce", iVersion);
            break;
    }
} // pdbx: the closing brace's line entry is line 2081
// pdbx: overlap: the first line entry of Asura_Container_LinearForce::WriteToChunkStream is line 2084, but line 2085 is the first free one
// match: 0x00EE2870
// Asura_Container_LinearForce::WriteToChunkStream
void Asura_Container_LinearForce::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Asura_Container::WriteToChunkStream(xStream);
    xStream << m_uLinearForceFlags;
    xStream << m_fInitialDelay;
    xStream << m_fRepeatInterval;
    xStream << m_fSphericalVolumeRadius;
    m_xVolumeGroup.WriteToChunkStream(xStream, false, NULL);
} // pdbx: the closing brace's line entry is line 2093














// match: 0x00EE2940
// Asura_Container_Constraint_Param::Asura_Container_Constraint_Param
Asura_Container_Constraint_Param::Asura_Container_Constraint_Param()
{
    m_fHealth = 0.0f;
    m_fImpulseThreshold = 20.0f;
    m_fSeparationLimit = 0.00100000005f;
    m_fSwingLimitX = Pi;
    m_fSwingLimitY = Pi;
    m_fTwistLimitZ = Pi;
    m_uFlags = 0u;
} // pdbx: the closing brace's line entry is line 2117
// pdbx: overlap: the first line entry of Asura_Container_Constraint_Param::ReadFromChunkStream is line 2121, but line 2124 is the first free one
// match: 0x00EE2A00
// Asura_Container_Constraint_Param::ReadFromChunkStream
void Asura_Container_Constraint_Param::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    if (iVersion == 0) {
        xStream >> m_fHealth;
        xStream >> m_fImpulseThreshold;
        xStream >> m_fSeparationLimit;
        xStream >> m_fSwingLimitX;
        xStream >> m_fSwingLimitY;
        xStream >> m_fTwistLimitZ;
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;
    }
    else
    {
        ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_Constraint_Param", iVersion);
    }
} // pdbx: the closing brace's line entry is line 2141
// pdbx: overlap: the first line entry of Asura_Container_Constraint_Param::WriteToChunkStream is line 2144, but line 2153 is the first free one
// match: 0x00EE2BD0
// Asura_Container_Constraint_Param::WriteToChunkStream
void Asura_Container_Constraint_Param::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    xStream << m_fHealth;
    xStream << m_fImpulseThreshold;
    xStream << m_fSeparationLimit;
    xStream << m_fSwingLimitX;
    xStream << m_fSwingLimitY;
    xStream << m_fTwistLimitZ;
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
    xFlagsBitfield.Add(m_uFlags & 1, 1u);
    xFlagsBitfield.Add(m_uFlags >> 1 & 1, 1u);
    xFlagsBitfield.Add(m_uFlags >> 2 & 1, 1u);
    xFlagsBitfield.Add(m_uFlags >> 3 & 1, 1u);
    xFlagsBitfield.Add(m_uFlags >> 4 & 1, 1u);
    xFlagsBitfield.Add(m_uFlags >> 5 & 1, 1u);
    xFlagsBitfield.Add(m_uFlags >> 6 & 1, 1u);
    xStream << xFlagsBitfield;
} // pdbx: the closing brace's line entry is line 2165
// pdbx: overlap: the first line entry of Asura_Container_Constraint_Param::CopyToConstraint is line 2169, but line 2175 is the first free one
// match: 0x00EE2DE0
// Asura_Container_Constraint_Param::CopyToConstraint
void Asura_Container_Constraint_Param::CopyToConstraint(Asura_Physics_Constraint *pxConstraint, float fCurrentHealth) const
{
    if (pxConstraint != NULL)
    {
        if (fCurrentHealth < 0.0f)
        {
            pxConstraint->m_fHealth = 0.0f;
            pxConstraint->m_bDestroyed = true;
            pxConstraint->m_bIsValid = false;
        }
        else
        {
            pxConstraint->m_fHealth = fCurrentHealth;
        }
        pxConstraint->m_fImpulseThreshold = m_fImpulseThreshold;
        pxConstraint->m_fLOSSphereRadius = 0.0f;
        pxConstraint->m_fSeparationLimit = m_fSeparationLimit;
        pxConstraint->m_fSwingLimitX = m_fSwingLimitX;
        pxConstraint->m_fSwingLimitY = m_fSwingLimitY;
        pxConstraint->m_fTwistLimitZ = m_fTwistLimitZ;
        pxConstraint->m_uFlags = m_uFlags;
    }
}
// pdbx: overlap: the first line entry of Asura_Container_TwoBodyConstraint::Asura_Container_TwoBodyConstraint is line 2200, but line 2197 is the first free one
// match: 0x00EE2EF0
// Asura_Container_TwoBodyConstraint::Asura_Container_TwoBodyConstraint
Asura_Container_TwoBodyConstraint::Asura_Container_TwoBodyConstraint()
    : m_uMeshGroupAHash(0u), m_uMeshGroupBHash(0u)
{
} // pdbx: the closing brace's line entry is line 2201
// pdbx: overlap: the first line entry of Asura_Container_TwoBodyConstraint::~Asura_Container_TwoBodyConstraint is line 2204, but line 2204 is the first free one
// match: 0x00EE3120
// Asura_Container_TwoBodyConstraint::~Asura_Container_TwoBodyConstraint
Asura_Container_TwoBodyConstraint::~Asura_Container_TwoBodyConstraint()
{
} // pdbx: the closing brace's line entry is line 2205


// match: 0x00EE3180
// Asura_Container_TwoBodyConstraint::ReadFromChunkStream
void Asura_Container_TwoBodyConstraint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    Asura_Container::ReadFromChunkStream(xStream);
    if (iVersion == 0) {
        xStream >> m_uMeshGroupAHash;
        xStream >> m_uMeshGroupBHash;

        m_xParam.ReadFromChunkStream(xStream);
    }
    else
    {
        ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_TwoBodyConstraint", iVersion);
    }
} // pdbx: the closing brace's line entry is line 2233
// pdbx: overlap: the first line entry of Asura_Container_TwoBodyConstraint::WriteToChunkStream is line 2236, but line 2239 is the first free one
// match: 0x00EE32F0
// Asura_Container_TwoBodyConstraint::WriteToChunkStream
void Asura_Container_TwoBodyConstraint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Asura_Container::WriteToChunkStream(xStream);
    xStream << m_uMeshGroupAHash;
    xStream << m_uMeshGroupBHash;
    m_xParam.WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 2244
// pdbx: overlap: the first line entry of Asura_Container_OneBodyConstraint::Asura_Container_OneBodyConstraint is line 2253, but line 2250 is the first free one
// match: 0x00EE3390
// Asura_Container_OneBodyConstraint::Asura_Container_OneBodyConstraint
Asura_Container_OneBodyConstraint::Asura_Container_OneBodyConstraint()
    : m_uMeshGroupHash(0u)
{
} // pdbx: the closing brace's line entry is line 2254
// pdbx: overlap: the first line entry of Asura_Container_OneBodyConstraint::~Asura_Container_OneBodyConstraint is line 2257, but line 2257 is the first free one
// match: 0x00EE3470
// Asura_Container_OneBodyConstraint::~Asura_Container_OneBodyConstraint
Asura_Container_OneBodyConstraint::~Asura_Container_OneBodyConstraint()
{
} // pdbx: the closing brace's line entry is line 2258


// match: 0x00EE34D0
// Asura_Container_OneBodyConstraint::ReadFromChunkStream
void Asura_Container_OneBodyConstraint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    Asura_Container::ReadFromChunkStream(xStream);
    if (iVersion == 0) {
        xStream >> m_uMeshGroupHash;

        m_xParam.ReadFromChunkStream(xStream);
    }
    else
    {
        ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_OneBodyConstraint", iVersion);
    }
} // pdbx: the closing brace's line entry is line 2285
// pdbx: overlap: the first line entry of Asura_Container_OneBodyConstraint::WriteToChunkStream is line 2288, but line 2291 is the first free one
// match: 0x00EE3630
// Asura_Container_OneBodyConstraint::WriteToChunkStream
void Asura_Container_OneBodyConstraint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Asura_Container::WriteToChunkStream(xStream);
    xStream << m_uMeshGroupHash;
    m_xParam.WriteToChunkStream(xStream);
} // pdbx: the closing brace's line entry is line 2295
// pdbx: overlap: the first line entry of Asura_Container_WaypointBlocker::Asura_Container_WaypointBlocker is line 2302, but line 2301 is the first free one
// match: 0x00EE36C0
// Asura_Container_WaypointBlocker::Asura_Container_WaypointBlocker
Asura_Container_WaypointBlocker::Asura_Container_WaypointBlocker()
    : m_uWaypointBlockerFlags(0u)
{
} // pdbx: the closing brace's line entry is line 2303
// pdbx: overlap: the first line entry of Asura_Container_WaypointBlocker::~Asura_Container_WaypointBlocker is line 2306, but line 2308 is the first free one
// match: 0x00EE3860
// Asura_Container_WaypointBlocker::~Asura_Container_WaypointBlocker
Asura_Container_WaypointBlocker::~Asura_Container_WaypointBlocker()
{
} // pdbx: the closing brace's line entry is line 2307
// pdbx: overlap: the first line entry of Asura_Container_WaypointBlocker::ReadFromChunkStream is line 2310, but line 2314 is the first free one
// match: 0x00EE38D0
// Asura_Container_WaypointBlocker::ReadFromChunkStream
void Asura_Container_WaypointBlocker::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion = -1;
    xStream >> iVersion;
    Asura_Container::ReadFromChunkStream(xStream);
    if (iVersion == 0) {
        xStream >> m_uWaypointBlockerFlags;
        m_xVolumeGroup.ReadFromChunkStream(xStream);
    }
    else
    {
        ASURA_ASSERTF(0, "Unknown chunk version (%d) in Asura_Container_WaypointBlocker", iVersion);
    }
} // pdbx: the closing brace's line entry is line 2325
// pdbx: overlap: the first line entry of Asura_Container_WaypointBlocker::WriteToChunkStream is line 2328, but line 2339 is the first free one
// match: 0x00EE3A30
// Asura_Container_WaypointBlocker::WriteToChunkStream
void Asura_Container_WaypointBlocker::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0;
    Asura_Container::WriteToChunkStream(xStream);
    xStream << m_uWaypointBlockerFlags;
    m_xVolumeGroup.WriteToChunkStream(xStream, false, NULL);
} // pdbx: the closing brace's line entry is line 2335

// pdbx: globals the PDB places in Asura_Container.obj (their lines are not recorded):
//   0x0195DB10  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x0195DB14  const float fDEFAULT_AIR_DRAG;
//   0x0195DB18  const float fDEFAULT_ELASTICITY;
//   0x0195DB1C  const float fDEFAULT_FRICTION;
//   0x0195DB20  const float fDEFAULT_ANGULAR_DRAG;
//   0x0195DB24  const float LargeFloat;
//   0x0195DB28  const float Pi;
//   0x0195DB2C  const float fSQRT_2;
//   0x01BA49C0  const float fONE_OVER_SQRT_2;
//   0x01BA49D4  const float Asura_Maths::Deg90;
//   0x01BA49D8  const float Asura_Maths::Deg180;
//   0x01BA49DC  const float DegToRadConstant;

// pdbx: functions the PDB places in Asura_Container.obj whose lines are in other files (or that have none):
//   0x00EE4050  Asura_Collection_Vector<Asura_Event>::Asura_Collection_Vector<Asura_Event>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:262
//   0x00EE40D0  Asura_Collection_Vector<Asura_Event>::~Asura_Collection_Vector<Asura_Event>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x00EE4BD0  Asura_Collection_Vector<Asura_Event>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x00EE4CF0  Asura_Collection_Vector<Asura_Event>::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x00EE4DC0  Asura_Collection_Vector<Asura_Event>::BeginSaveIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:447
//   0x00EE5370  Asura_Collection_Vector<Asura_Event>::InsertIndexReturningData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:456
//   0x00EE4F00  Asura_Collection_Vector<Asura_Event>::InsertIndex  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:500
//   0x00EE4D60  Asura_Collection_Vector<Asura_Event>::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:560
//   0x00EE4F70  Asura_Collection_Vector<Asura_Event>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x00EE5000  Asura_Collection_Vector<Asura_Event>::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x00EE50F0  Asura_Collection_Vector<Asura_Event>::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x00EE5190  Asura_Collection_Vector<Asura_Event>::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x00EE5230  Asura_Collection_Vector<Asura_Event>::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x00EE4A40  Asura_CollectionHelper_Serialisation::Implementation::BeginReadingCollection<Asura_Collection_Vector<Asura_Event> >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:840
//   0x00EE5600  Asura_CollectionHelper_Algorithms::Shift<Asura_Event *,Asura_Event>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:620
//   0x00EE5510  Asura_CollectionHelper_Allocation::AllocateArray<Asura_Event>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00EE5580  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_Event>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x00EE5290  Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Event> > >::Create<Asura_Collection_Vector<Asura_Event> const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00EE4AB0  Asura_CollectionHelper_Serialisation::Implementation::InsertReadDataIntoCollection<Asura_Collection_Vector<Asura_Event>,Asura_Event>::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:64
//   0x00EE4B10  Asura_CollectionHelper_Serialisation::Implementation::EndReadingCollection<Asura_Collection_Vector<Asura_Event> >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:113
//   0x00EE4B50  Asura_CollectionHelper_Serialisation::Implementation::BeginWritingCollection<Asura_Collection_Vector<Asura_Event> >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:127
//   0x00EE4B90  Asura_CollectionHelper_Serialisation::Implementation::EndWritingCollection<Asura_Collection_Vector<Asura_Event> >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:141
//   0x00EE4430  Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy<Asura_Event,Asura_Event>::SerialisationPolicy<Asura_Event,Asura_Event>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:168
//   0x00EE4880  Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy<Asura_Event,Asura_Event>::ReadData  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:171
//   0x00EE4940  Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy<Asura_Event,Asura_Event>::WriteData  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:177
//   0x00EE4A00  Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy<Asura_Event,Asura_Event>::GetStream  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:182
//   0x00EE4480  Asura_CollectionHelper_Serialisation::Implementation::ReadFromChunkStream<Asura_Collection_Vector<Asura_Event>,Asura_Event,Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy<Asura_Event,Asura_Event> >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:378
//   0x00EE4710  Asura_CollectionHelper_Serialisation::Implementation::WriteToChunkStream<Asura_Collection_Vector<Asura_Event>,Asura_Event,Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy<Asura_Event,Asura_Event> >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:444
//   0x00EE4130  Asura_CollectionHelper_Serialisation::ReadFromChunkStream<Asura_Collection_Vector<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:492
//   0x00EE41F0  Asura_CollectionHelper_Serialisation::ReadFromChunkStream<Asura_Collection_Vector<Asura_Event> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:492
//   0x00EE42B0  Asura_CollectionHelper_Serialisation::WriteToChunkStream<Asura_Collection_Vector<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:506
//   0x00EE4370  Asura_CollectionHelper_Serialisation::WriteToChunkStream<Asura_Collection_Vector<Asura_Event> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:506
//   0x00EE3C60  Asura_Graph<Asura_RGBA>::SetClampingValues  c:\sourcecode\asura_root\asura\independent\core\asura_graph.h:669
//   0x00EE3E00  Asura_Graph<Asura_RGBA>::Update  c:\sourcecode\asura_root\asura\independent\core\asura_graph.h:715
//   0x00EE3EF0  Asura_Graph<Asura_RGBA>::ApplyClamp  c:\sourcecode\asura_root\asura\independent\core\asura_graph.h:1126
//   0x018C35E0  Asura_Maths::`dynamic initializer for 'Asura_Maths::Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x018C3630  Asura_Maths::`dynamic initializer for 'Asura_Maths::Deg180''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:163
//   0x018C3680  Asura_Maths::`dynamic initializer for 'DegToRadConstant''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:167
//   0x00EE3AC0  Asura_Maths::Lerp  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:385
//   0x00EE48E0  operator>>  c:\sourcecode\asura_root\asura\independent\core\events\asura_event.h:300
//   0x00EE49A0  operator<<  c:\sourcecode\asura_root\asura\independent\core\events\asura_event.h:306
//   0x00EDCDF0  Asura_Container::Asura_Container  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:71
//   0x00EDD020  Asura_Container::~Asura_Container  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:73
//   0x00EDCE70  Asura_Container::GetBlueprintTypeHash  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:81
//   0x00EDCEB0  Asura_Container::GetNumInputs  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:84
//   0x00EDCEF0  Asura_Container::ShouldBlockWaypointLinks  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:91
//   0x00EDCF30  Asura_Container::ShouldBlockLinksForAll  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:93
//   0x00EDCF70  Asura_Container::ShouldBlockWaypointLinksAtRuntime  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:94
//   0x00EE5940  Asura_Container_Mesh::Asura_Container_Mesh  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:251
//   0x00EE5A70  Asura_Container_Mesh::ShouldBlockWaypointLinks  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:345
//   0x00EE5AC0  Asura_Container_Mesh::ShouldBlockLinksForAll  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:346
//   0x00EE5B10  Asura_Container_Mesh::ShouldBlockWaypointLinksAtRuntime  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:347
//   0x00EE5D30  Asura_Container_SoundEvent::Asura_Container_SoundEvent  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:420
//   0x00EDD060  Asura_Container_Collection::GetNumInputs  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:512
//   0x00EDD100  Asura_Container_Collection::CachedChildData::CachedChildData  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:597
//   0x00EDD160  Asura_Container_Collection::CachedChildData::Reset  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:600
//   0x00EDE6A0  Asura_Container_Attachment::IsOrientationOffsetInWorldSpace  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:657
//   0x00EE61A0  Asura_Container_PFX::Asura_Container_PFX  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:709
//   0x00EE6480  Asura_Container_Corona_Param::Asura_Container_Corona_Param  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:759
//   0x00EE6720  Asura_Container_LightShaft_Param::Asura_Container_LightShaft_Param  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:822
//   0x00EE69F0  Asura_Container_Projector_Param::Asura_Container_Projector_Param  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:907
//   0x00EE6CA0  Asura_Container_Photon_Param::Asura_Container_Photon_Param  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:1018
//   0x00EE7410  Asura_Container_Physics_Param::Asura_Container_Physics_Param  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:1243
//   0x00EE73A0  Asura_Container_Physics::Asura_Container_Physics  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:1273
//   0x00EE7640  Asura_Container_Blueprint::Asura_Container_Blueprint  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:1305
//   0x00EE76B0  Asura_Container_Blueprint::GetBlueprintTypeHash  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:1310
//   0x00EE2F70  Asura_Container_BaseConstraint::Asura_Container_BaseConstraint  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:1492
//   0x00EE3050  Asura_Container_BaseConstraint::~Asura_Container_BaseConstraint  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:1493
//   0x00EE3740  Asura_Container_WaypointBlocker::ShouldBlockLinksForAll  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:1598
//   0x00EE3790  Asura_Container_WaypointBlocker::ShouldBlockWaypointLinks  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:1602
//   0x00EE5830  Asura_ContainerRegisterContainer<Asura_Container_Mesh>::Asura_ContainerRegisterContainer<Asura_Container_Mesh>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE5C20  Asura_ContainerRegisterContainer<Asura_Container_SoundEvent>::Asura_ContainerRegisterContainer<Asura_Container_SoundEvent>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE5E70  Asura_ContainerRegisterContainer<Asura_Container_Collection>::Asura_ContainerRegisterContainer<Asura_Container_Collection>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE5F80  Asura_ContainerRegisterContainer<Asura_Container_Attachment>::Asura_ContainerRegisterContainer<Asura_Container_Attachment>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE6090  Asura_ContainerRegisterContainer<Asura_Container_PFX>::Asura_ContainerRegisterContainer<Asura_Container_PFX>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE6300  Asura_ContainerRegisterContainer<Asura_Container_Corona>::Asura_ContainerRegisterContainer<Asura_Container_Corona>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE65A0  Asura_ContainerRegisterContainer<Asura_Container_LightShaft>::Asura_ContainerRegisterContainer<Asura_Container_LightShaft>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE6860  Asura_ContainerRegisterContainer<Asura_Container_Projector>::Asura_ContainerRegisterContainer<Asura_Container_Projector>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE6B10  Asura_ContainerRegisterContainer<Asura_Container_Photon>::Asura_ContainerRegisterContainer<Asura_Container_Photon>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE6DC0  Asura_ContainerRegisterContainer<Asura_Container_Strobe>::Asura_ContainerRegisterContainer<Asura_Container_Strobe>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE6ED0  Asura_ContainerRegisterContainer<Asura_Container_GraphColour>::Asura_ContainerRegisterContainer<Asura_Container_GraphColour>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE7180  Asura_ContainerRegisterContainer<Asura_Container_Health>::Asura_ContainerRegisterContainer<Asura_Container_Health>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE7290  Asura_ContainerRegisterContainer<Asura_Container_Physics>::Asura_ContainerRegisterContainer<Asura_Container_Physics>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE7530  Asura_ContainerRegisterContainer<Asura_Container_Blueprint>::Asura_ContainerRegisterContainer<Asura_Container_Blueprint>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE77B0  Asura_ContainerRegisterContainer<Asura_Container_RadialForce>::Asura_ContainerRegisterContainer<Asura_Container_RadialForce>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE78C0  Asura_ContainerRegisterContainer<Asura_Container_LinearForce>::Asura_ContainerRegisterContainer<Asura_Container_LinearForce>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE79D0  Asura_ContainerRegisterContainer<Asura_Container_TwoBodyConstraint>::Asura_ContainerRegisterContainer<Asura_Container_TwoBodyConstraint>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE7AE0  Asura_ContainerRegisterContainer<Asura_Container_OneBodyConstraint>::Asura_ContainerRegisterContainer<Asura_Container_OneBodyConstraint>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE7BF0  Asura_ContainerRegisterContainer<Asura_Container_WaypointBlocker>::Asura_ContainerRegisterContainer<Asura_Container_WaypointBlocker>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:105
//   0x00EE58A0  Asura_ContainerRegisterContainer<Asura_Container_Mesh>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE5C90  Asura_ContainerRegisterContainer<Asura_Container_SoundEvent>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE5EE0  Asura_ContainerRegisterContainer<Asura_Container_Collection>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE5FF0  Asura_ContainerRegisterContainer<Asura_Container_Attachment>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE6100  Asura_ContainerRegisterContainer<Asura_Container_PFX>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE6370  Asura_ContainerRegisterContainer<Asura_Container_Corona>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE6610  Asura_ContainerRegisterContainer<Asura_Container_LightShaft>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE68D0  Asura_ContainerRegisterContainer<Asura_Container_Projector>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE6B80  Asura_ContainerRegisterContainer<Asura_Container_Photon>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE6E30  Asura_ContainerRegisterContainer<Asura_Container_Strobe>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE6F40  Asura_ContainerRegisterContainer<Asura_Container_GraphColour>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE71F0  Asura_ContainerRegisterContainer<Asura_Container_Health>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE7300  Asura_ContainerRegisterContainer<Asura_Container_Physics>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE75A0  Asura_ContainerRegisterContainer<Asura_Container_Blueprint>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE7820  Asura_ContainerRegisterContainer<Asura_Container_RadialForce>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE7930  Asura_ContainerRegisterContainer<Asura_Container_LinearForce>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE7A40  Asura_ContainerRegisterContainer<Asura_Container_TwoBodyConstraint>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE7B50  Asura_ContainerRegisterContainer<Asura_Container_OneBodyConstraint>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EE7C60  Asura_ContainerRegisterContainer<Asura_Container_WaypointBlocker>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:110
//   0x00EDD0C0  Asura_ContainerStateMachine::GetNumInputs  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:157
//   0x00EE04F0  Asura_Maths::DegToRad  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:44
//   0x00EE4E20  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00EE4E90  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00EE3E70  Asura_Maths::FloatToInt_Chop  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:291
//   0x018C36D0  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x00EDCFB0  Asura_Container::`scalar deleting destructor'  (no line entries)
//   0x00EDD1C0  Asura_Container_Collection::`scalar deleting destructor'  (no line entries)
//   0x00EDE000  Asura_Container_Attachment::`scalar deleting destructor'  (no line entries)
//   0x00EDE070  Asura_Container_Attachment::~Asura_Container_Attachment  (no line entries)
//   0x00EE0C00  Asura_Container_Strobe::`scalar deleting destructor'  (no line entries)
//   0x00EE0C70  Asura_Container_Strobe::~Asura_Container_Strobe  (no line entries)
//   0x00EE15B0  Asura_Container_Health::`scalar deleting destructor'  (no line entries)
//   0x00EE1620  Asura_Container_Health::~Asura_Container_Health  (no line entries)
//   0x00EE2100  Asura_Container_RadialForce::`scalar deleting destructor'  (no line entries)
//   0x00EE2170  Asura_Container_RadialForce::~Asura_Container_RadialForce  (no line entries)
//   0x00EE25F0  Asura_Container_LinearForce::`scalar deleting destructor'  (no line entries)
//   0x00EE2FE0  Asura_Container_BaseConstraint::`scalar deleting destructor'  (no line entries)
//   0x00EE30B0  Asura_Container_TwoBodyConstraint::`scalar deleting destructor'  (no line entries)
//   0x00EE3400  Asura_Container_OneBodyConstraint::`scalar deleting destructor'  (no line entries)
//   0x00EE37F0  Asura_Container_WaypointBlocker::`scalar deleting destructor'  (no line entries)
//   0x00EE5300  Asura_Event::`scalar deleting destructor'  (no line entries)
//   0x00EE5B60  Asura_Container_Mesh::`scalar deleting destructor'  (no line entries)
//   0x00EE5BD0  Asura_Container_Mesh::~Asura_Container_Mesh  (no line entries)
//   0x00EE5DB0  Asura_Container_SoundEvent::`scalar deleting destructor'  (no line entries)
//   0x00EE5E20  Asura_Container_SoundEvent::~Asura_Container_SoundEvent  (no line entries)
//   0x00EE6230  Asura_Container_PFX::`scalar deleting destructor'  (no line entries)
//   0x00EE62A0  Asura_Container_PFX::~Asura_Container_PFX  (no line entries)
//   0x00EE6410  Asura_Container_Corona::Asura_Container_Corona  (no line entries)
//   0x00EE64E0  Asura_Container_Corona::`scalar deleting destructor'  (no line entries)
//   0x00EE6550  Asura_Container_Corona::~Asura_Container_Corona  (no line entries)
//   0x00EE66B0  Asura_Container_LightShaft::Asura_Container_LightShaft  (no line entries)
//   0x00EE67A0  Asura_Container_LightShaft::`scalar deleting destructor'  (no line entries)
//   0x00EE6810  Asura_Container_LightShaft::~Asura_Container_LightShaft  (no line entries)
//   0x00EE6970  Asura_Container_Projector::Asura_Container_Projector  (no line entries)
//   0x00EE6A50  Asura_Container_Projector::`scalar deleting destructor'  (no line entries)
//   0x00EE6AC0  Asura_Container_Projector::~Asura_Container_Projector  (no line entries)
//   0x00EE6C20  Asura_Container_Photon::Asura_Container_Photon  (no line entries)
//   0x00EE6D00  Asura_Container_Photon::`scalar deleting destructor'  (no line entries)
//   0x00EE6D70  Asura_Container_Photon::~Asura_Container_Photon  (no line entries)
//   0x00EE6FE0  Asura_Container_GraphColour::Asura_Container_GraphColour  (no line entries)
//   0x00EE7050  Asura_Container_GraphColour::`scalar deleting destructor'  (no line entries)
//   0x00EE70C0  Asura_Container_GraphColour::~Asura_Container_GraphColour  (no line entries)
//   0x00EE7120  Asura_Container_GraphColour_Param::~Asura_Container_GraphColour_Param  (no line entries)
//   0x00EE7470  Asura_Container_Physics::`scalar deleting destructor'  (no line entries)
//   0x00EE74E0  Asura_Container_Physics::~Asura_Container_Physics  (no line entries)
//   0x00EE76F0  Asura_Container_Blueprint::`scalar deleting destructor'  (no line entries)
//   0x00EE7760  Asura_Container_Blueprint::~Asura_Container_Blueprint  (no line entries)
