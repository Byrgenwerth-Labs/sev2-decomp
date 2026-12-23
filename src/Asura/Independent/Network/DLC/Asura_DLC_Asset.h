#pragma once
#include "Core/Asura_MemoryManagement_DebugOff.h"
#include "Network/DLC/Asura_DLC_NamedObject.h"
#include "Network/DLC/Asura_DLC_RetailUnit.h"
#include "Network/Asura_NetTransport_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Encrypt.h"
#include "Blueprint/Asura_Blueprint_System.h"
class Asura_Blueprint;
class Asura_DLC_RetailUnit;
template <typename T> class Asura_Collection_LinkedList;
// vtable: 0x019D67EC
template <typename T>
class Asura_DLC_Asset : public Asura_DLC_NamedObject {
    typedef Asura_DLC_NamedObject PARENT;
public:
    virtual ~Asura_DLC_Asset();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void ReadFromBuffer(Asura_Chunk_Stream &);
    virtual bool IsOwned() const;
    unsigned int GetDLCRetailUnitHash() const;
    const Asura_DLC_RetailUnit *GetDLCRetailUnit() const;
    unsigned int GetBlueprintHash() const;
    const Asura_Blueprint *GetBlueprint() const;
    static const T *GetEntryByIndex(unsigned int);
    static void Cleanup();
    static const T *GetEntryByHash(unsigned int);
    static unsigned int GetNumEntries();
    static void CreateAsset(Asura_Chunk_Stream &);
protected:
    Asura_DLC_Asset();
    static bool AddAssetToList(T *);
    static const Asura_Collection_LinkedList<T *> &GetList();
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
    unsigned int m_uDLCRetailUnitHash;
    unsigned int m_uBlueprintHash;
    bool m_bDefaultAsset;
    static T *s_pxDefaultAsset;
    static Asura_Collection_LinkedList<T *> s_xAssetList;
};




// match: 0x014E33E0
template <typename T>
Asura_DLC_Asset<T>::~Asura_DLC_Asset()
{
    typename Asura_Collection_LinkedList<T *>::Iterator xIt = s_xAssetList.FindIterator(static_cast<T *>(this));

    if (!xIt.IsDone()) {
        s_xAssetList.Erase(xIt);
    }

    if (this == s_pxDefaultAsset) {
        s_pxDefaultAsset = NULL;
    }
}

// match: 0x014E2E50
template <typename T>
inline void Asura_DLC_Asset<T>::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    unsigned short usChecksum;


    xStream >> usChecksum;


    unsigned int uDataBlobSize = 0;
    xStream >> uDataBlobSize;

    void *pDataBlob = Asura_Allocate(uDataBlobSize, __FILE__, __LINE__, 0);

    if (!pDataBlob) {

        return;
    }

    xStream.Read(uDataBlobSize, pDataBlob);


    Asura_Encrypt::TEA_ResetKey();
    Asura_Encrypt::TEA_Decrypt(pDataBlob, uDataBlobSize);

    if (usChecksum != Asura_NetTransport_System::ComputeChecksum(pDataBlob, uDataBlobSize)) {

        ASURA_ASSERT(false, "DLC Asset header checksum mismatch");
        Asura_Deallocate(pDataBlob, __FILE__, __LINE__);
        return;
    }


    Asura_Chunk_Memory_Stream xMemStream(uDataBlobSize, pDataBlob);

    ReadFromBuffer(xMemStream);

    Asura_Deallocate(pDataBlob, __FILE__, __LINE__);
}
// match: 0x014E3230
template <typename T>
inline void Asura_DLC_Asset<T>::ReadFromBuffer(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    PARENT::ReadFromChunkStream(xStream);
    xStream >> m_uDLCRetailUnitHash;
    xStream >> m_uBlueprintHash;
    if (iVersion >= 2) {
        xStream >> m_bDefaultAsset;
    }
    if (s_pxDefaultAsset == NULL && m_bDefaultAsset) {
        s_pxDefaultAsset = static_cast<T *>(this);
    }
}





// match: 0x014E3090
template <typename T>
inline bool Asura_DLC_Asset<T>::IsOwned() const
{




    const Asura_DLC_RetailUnit *pxRetailUnit = GetDLCRetailUnit();

    if (!pxRetailUnit) {




        return false;
    }


    if (pxRetailUnit->IsOwned()) {
        return true;
    }

    return false;

}
































































// match: 0x017A7770
template <typename T>
unsigned int Asura_DLC_Asset<T>::GetDLCRetailUnitHash() const
{
    return m_uDLCRetailUnitHash;
}
// match: 0x014E35B0
template <typename T> const Asura_DLC_RetailUnit *Asura_DLC_Asset<T>::GetDLCRetailUnit() const
{
    return Asura_DLC_RetailUnit::GetRetailUnitByHash(m_uDLCRetailUnitHash);
}
// match: 0x015085B0
template <typename T> unsigned int Asura_DLC_Asset<T>::GetBlueprintHash() const
{
    return m_uBlueprintHash;
}
// match: 0x017A73F0
template <typename T> const Asura_Blueprint *Asura_DLC_Asset<T>::GetBlueprint() const
{

    const unsigned int uBlueprintTypeHash = GetDLCRetailUnitHash();



    const Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(uBlueprintTypeHash, GetBlueprintHash());

    return pxBP;
}
























// match: 0x015015B0
template <typename T>
const T *Asura_DLC_Asset<T>::GetEntryByIndex(unsigned int uIndex)
{







    if (uIndex >= s_xAssetList.GetSize()) {

        return NULL;
    }

    typename Asura_Collection_LinkedList<T *>::ConstIterator xItr(s_xAssetList.BeginIteration());

    while (uIndex--) {

        xItr.Next();
    }


    if (xItr.IsIterating()) {

        return xItr.GetData();
    }
    return NULL;
}
// match: 0x01678E50
template <typename T>
void Asura_DLC_Asset<T>::Cleanup()
{
    while (s_xAssetList.GetFront()) {


        T *pxTemp = *s_xAssetList.GetFront();
        delete pxTemp;
    }

    s_xAssetList.Clear();
}
// match: 0x014E3830
template <typename T>
const T *Asura_DLC_Asset<T>::GetEntryByHash(unsigned int uHash)
{
    typename Asura_Collection_LinkedList<T *>::ConstIterator xItr = GetList().BeginIteration();

    while (!xItr.IsDone()) {

        T *pxAsset = xItr.GetData();

        if (pxAsset && pxAsset->GetHashID() == uHash) {

            return pxAsset;
        }
        xItr.Next();
    }

    return s_pxDefaultAsset;
}
// match: 0x015016B0
template <typename T> unsigned int Asura_DLC_Asset<T>::GetNumEntries()
{
    return GetList().GetSize();
}
















// match: 0x014E2D10
template <typename T>
void Asura_DLC_Asset<T>::CreateAsset(Asura_Chunk_Stream &xStream)
{

    T *pxTemp = new T;
    if (pxTemp) {

        pxTemp->ReadFromChunkStream(xStream);

        AddAssetToList(pxTemp);
    }
}
// match: 0x014E3610
template <typename T>
Asura_DLC_Asset<T>::Asura_DLC_Asset()
    : m_uDLCRetailUnitHash(0),
      m_uBlueprintHash(0),
      m_bDefaultAsset(false)

{
}
// match: 0x014E3690
template <typename T>
bool Asura_DLC_Asset<T>::AddAssetToList(T *pxAsset) {
    if (pxAsset) {

        const unsigned int uHash = pxAsset->GetHashID();
        const T *pxExisting = GetEntryByHash(uHash);

        if (pxExisting) {


            delete pxAsset;



















            return false;
        }

        s_xAssetList.PushBack(pxAsset);

        return true;
    }

    return false;
}
// match: 0x014E3910
template <typename T>
const Asura_Collection_LinkedList<T *> &Asura_DLC_Asset<T>::GetList()
{
    return s_xAssetList;
}
#include "Core/Asura_MemoryManagement_DebugOn.h"
