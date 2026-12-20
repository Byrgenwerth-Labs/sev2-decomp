#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"
#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment.h"
#include "Entity/StaticMessages/Triggers/Asura_Message_SplitterBlock_Output.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// guess: Asura_Message_Cutscene_SetCamera: out-of-line functions in Asura_Message_Cutscene_SetCamera.cpp (2)
// pdbx: 0x23F4A, 4 bytes
// RULE-EXCEPTION: R1, PDB defines distinct class Asura_Message_Cutscene_SetCamera (0x23F4A) here separate from CutsceneController struct (0x1FCDB)
class Asura_Message_Cutscene_SetCamera : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetCameraHashID(unsigned int);
    unsigned int GetCameraHashID() const;
private:
    friend class Asura_ClientEntity_CutsceneController;
    /* 0x0000 */ unsigned int m_uCameraHash;
public:
};

// guess: Asura_Message_SplitterBlock_ActivateOutput: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x23EF1, 4 bytes
class Asura_Message_SplitterBlock_ActivateOutput : public Asura_Message_SplitterBlock_Output {
public:
    static const char *GetName();
};

// guess: Asura_Message_SplitterBlock_DeactivateOutput: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x23EF2, 4 bytes
class Asura_Message_SplitterBlock_DeactivateOutput : public Asura_Message_SplitterBlock_Output {
public:
    static const char *GetName();
};

// guess: Asura_Message_SplitterBlock_TriggerOutput: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x23EF0, 4 bytes
class Asura_Message_SplitterBlock_TriggerOutput : public Asura_Message_SplitterBlock_Output {
public:
    static const char *GetName();
};

// guess: Asura_Msg_Attachment_Destroy: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x24471, 4 bytes
class Asura_Msg_Attachment_Destroy : public Asura_Msg_Attachment {
public:
    typedef Asura_Msg_Attachment PARENT;
};

// guess: Asura_Msg_Attachment_Detach: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x24472, 4 bytes
class Asura_Msg_Attachment_Detach : public Asura_Msg_Attachment {
public:
    typedef Asura_Msg_Attachment PARENT;
};

// guess: Asura_Msg_Attachment_Hide: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x24473, 4 bytes
class Asura_Msg_Attachment_Hide : public Asura_Msg_Attachment {
public:
    typedef Asura_Msg_Attachment PARENT;
};

// guess: Asura_Msg_Attachment_Unhide: read by 1 modules; narrowest common header (2 readers)
// pdbx: 0x24474, 4 bytes
class Asura_Msg_Attachment_Unhide : public Asura_Msg_Attachment {
public:
    typedef Asura_Msg_Attachment PARENT;
};
