#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Activatable.h"

class Asura_Chunk_Stream;
class Asura_Message;

// pdbx: 0x15BA5, 40 bytes, vtable 0x019574B0
class Asura_ServerEntity_CameraVolume : public Asura_ServerEntity_Activatable {
public:
    typedef Asura_ServerEntity_Activatable PARENT;
    virtual ~Asura_ServerEntity_CameraVolume();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    virtual void OnActivation();
    virtual void OnDeactivation();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    Asura_ServerEntity_CameraVolume(unsigned short usClassification, bool bActive);
    Asura_ServerEntity_CameraVolume(unsigned short usClassification, unsigned int uGuid);
    void SetActiveFlagAndUpdateClient(bool bActive);
private:
    void SetActive(const bool);
    static int s_iCurrentChunkVersion;
};
