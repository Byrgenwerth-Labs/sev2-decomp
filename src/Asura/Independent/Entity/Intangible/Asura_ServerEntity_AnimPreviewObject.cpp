#include "Entity/Intangible/Asura_ServerEntity_AnimPreviewObject.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_String.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"


















// data: 0x01BA2B5C
Asura_Hashed_List<Asura_ServerEntity_AnimPreviewObject> Asura_ServerEntity_AnimPreviewObject::s_xList(5, false);





// match: 0x00DC6420
Asura_ServerEntity_AnimPreviewObject::Asura_ServerEntity_AnimPreviewObject(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , m_xSkinList(), m_xAnimList()
    , m_xPosition(Asura_Maths::ZeroVector3)
    , m_xOrientation(Asura_Maths::IdentityMatrix3x3)
    , m_uCurrentAnimIndex(0)
{

    m_xSkinList.Reserve(3);
    m_xSkinList.Assign(3, 0);

    SetNeverUpdateClient();
    SetNeverUpdates(true);

    s_xList.AddToList(this, true);
}


// match: 0x00DC65F0
Asura_ServerEntity_AnimPreviewObject::~Asura_ServerEntity_AnimPreviewObject()
{
    s_xList.RemoveFromList(this);
}


// match: 0x00DC6680
void Asura_ServerEntity_AnimPreviewObject::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_CHUNK_VERSION;

    Asura_Entity_Server::WriteToChunkStream(xStream);

    xStream << m_xPosition;
    xStream << m_xOrientation;
    Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xAnimList, xStream);
    Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xSkinList, xStream);
}



// match: 0x00DC6740
void Asura_ServerEntity_AnimPreviewObject::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    xReadHelper.ReadAndCheckVersion(CURRENT_CHUNK_VERSION);

    Asura_Entity_Server::ReadFromChunkStream(xStream);


    if (xReadHelper.GetVersion() < 3) {

        unsigned int uOldSkinID = 0;
        xReadHelper.ReadOld<unsigned int>(0, 3, uOldSkinID);
        SetSkinID(uOldSkinID, 0);
    }

    xReadHelper.Read<Asura_Vector_3>(0, m_xPosition);
    xReadHelper.Read<Asura_Matrix_3x3>(0, m_xOrientation);


    if (xReadHelper.GetVersion() == 1) {


        Asura_Collection_Vector<unsigned int> xHashIDList;
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(xHashIDList, xStream);

        m_xAnimList.Reserve(xHashIDList.GetSize());


        for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > xConstIt(xHashIDList.BeginIteration());
             !xConstIt.IsDone(); xConstIt.Next()) {




            const Asura_Hierarchy_Anim *pxAnim = Asura_Animation_System::GetAnimByHash(xConstIt.GetData());


            if (pxAnim != NULL) {

                m_xAnimList.PushBack(pxAnim->GetName());
            }
        }
    }

    if (xReadHelper.GetVersion() >= 2) {

        m_xAnimList.Clear();
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xAnimList, xStream);
    }

    if (xReadHelper.GetVersion() >= 3) {

        m_xSkinList.Clear();
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xSkinList, xStream);
    }
}


// match: 0x00DC6A20
unsigned int Asura_ServerEntity_AnimPreviewObject::GetSkinIDByIndex(unsigned int uIndex) const
{
    if (uIndex < m_xSkinList.GetSize()) {

        return m_xSkinList[uIndex];

    } else {

        return 0;
    }
}



// match: 0x00DC6AA0
unsigned int Asura_ServerEntity_AnimPreviewObject::GetAnimIDByIndex(unsigned int uIndex) const
{
    if (uIndex < m_xAnimList.GetSize()) {

        return m_xAnimList[uIndex].GetHash();

    } else {

        return 0;
    }
}


// match: 0x00DC6B20
const char *Asura_ServerEntity_AnimPreviewObject::GetAnimNameByIndex(unsigned int uIndex) const
{
    if (uIndex < m_xAnimList.GetSize()) {

        return m_xAnimList[uIndex].GetString();

    } else {

        return "*UNKNOWN*";
    }
}

// match: 0x00DC6BB0
void Asura_ServerEntity_AnimPreviewObject::SetSkinID(unsigned int uSkinID, unsigned int uIndex)
{
    if (m_xSkinList.GetCapacity() < uIndex + 1) {

        m_xSkinList.Reserve(uIndex + 1);
    }

    while (m_xSkinList.GetSize() < m_xSkinList.GetCapacity()) {

        m_xSkinList.PushBack(0);
    }

    m_xSkinList[uIndex] = uSkinID;
}
