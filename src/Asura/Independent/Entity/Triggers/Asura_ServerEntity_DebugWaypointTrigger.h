#pragma once

#include "Entity/Triggers/Asura_ServerEntity_Trigger.h"
#include "Entity/Asura_Entity_Classification.h"
class Asura_Any_Type;
class Asura_Chunk_Stream;
struct Asura_DebugWaypointTrigger_Message;
class Asura_Entity;
class Asura_Message;
class Asura_NetMsg;
class Asura_Vector_3;

// guess: Asura_Message_DebugWaypoint_Create: read by 10 modules; narrowest common header (10 readers)
// pdbx: 0x14002, 452 bytes
class Asura_Message_DebugWaypoint_Create {
public:
    /* 0x0000 */ unsigned int m_uShapeID;
    /* 0x0004 */ unsigned int m_uAnimID;
    /* 0x0008 */ Asura_Vector_3 m_xPosition;
    /* 0x0014 */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x0038 */ float m_fTriggerRadius;
    /* 0x003C */ float m_fTimeToDisplayString;
    /* 0x0040 */ float m_fR;
    /* 0x0044 */ float m_fG;
    /* 0x0048 */ float m_fB;
    union {
        /* 0x004C */ unsigned int m_uFlags;
        struct {
            /* 0x004C:0 */ unsigned int m_bUseRadiusTriggering : 1;
            /* 0x004C:1 */ unsigned int m_bHidden : 1;
            /* 0x004C:2 */ unsigned int m_bAlwaysShowTitle : 1;
            /* 0x004C:3 */ unsigned int m_bUseLookAtTest : 1;
            /* 0x004C:4 */ unsigned int m_bUseLOSOcclusion : 1;
            /* 0x004C:5 */ unsigned int m_bActive : 1;
            /* 0x004C:6 */ unsigned int m_bSkin : 1;
            /* 0x004C:7 */ unsigned int m_bDisplayOnHUD : 1;
        };
    };
    /* 0x0050 */ char m_szTitle[41];
    /* 0x0079 */ char m_szText[8][41];
};



































// pdbx: 0x13FCA, 4 bytes
class Asura_Message_DebugWaypoint_ClientUpdate {
public:

    // match: 0x00E71120
    unsigned int GetFlags() const { return m_uFlags; }
    void SetFlags(unsigned int);
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);

    // match: 0x00E7EC00
    static unsigned char GetNumFields() { return 1; }
protected:
    /* 0x0000 */ unsigned int m_uFlags;
};




















// vtable: 0x01957AD0
// pdbx: 0x13FF5, 608 bytes
class Asura_ServerEntity_DebugWaypointTrigger : public Asura_ServerEntity_Trigger {
public:
    enum {
        CURRENT_VERSION = 15,
    };
    Asura_ServerEntity_DebugWaypointTrigger(unsigned short usClassification);
    Asura_ServerEntity_DebugWaypointTrigger(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_DebugWaypointTrigger();
    static void Create(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_Entity *Create(unsigned int uGuid);
    virtual void OnDestruction();
    static void SetEnableMessages(bool);
    static bool GetEnableMessages();
    static void AddConsoleCommands();
    static bool GetRenderTriggerShapes();
    float GetTriggerRadius() const;
    void SetTriggerRadius(const float);
    unsigned int GetShapeID() const;
    void SetShape(unsigned int uShape);
    void SetSkin(unsigned int uSkin);
    void SetAnim(unsigned int uAnim);
    static void SetDefaultShapeName(const char *const pszDefaultShapeName);
    static void SetDefaultShapeID(const unsigned int uDefaultShapeID);
    static unsigned int GetDefaultShapeID();
    void SetHidden(const bool);
    // match: 0x014F0540
    static void SetTriggeringGuids(const unsigned int *puGuids, unsigned int uNumGuids) { s_puTriggeringGuids = puGuids; s_uNumTriggeringGuids = uNumGuids; }
protected:
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();








    // match: 0x00E7CAA0
    virtual bool GetHasCreateMessage() const { return true; }
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    virtual void MakeClientUpdateMessage();
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool ShouldTrigger();

    // match: 0x00E7CAE0
    virtual bool IsTriggered() const { return m_bTriggered; }
    virtual void OnTrigger();
    virtual void OnUnTrigger();
    virtual void OnActivation();
    virtual void OnDeactivation();
    void InitData();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    static bool ConsoleCmd_DebugWaypointTriggerEnable(bool bEnable, bool bInterrogate, bool bHelp);
    static unsigned int s_uStringDisplayCount;
    /* 0x0028 */ Asura_String m_xTitleString;
    /* 0x0034 */ Asura_String m_xStringToDisplay[8];
    union {
        /* 0x0094 */ unsigned int m_uChunkedFlags;
        struct {
            /* 0x0094:0 */ unsigned int m_bUseRadiusTriggering : 1;
            /* 0x0094:1 */ unsigned int m_bAlwaysShowTitle : 1;
            /* 0x0094:2 */ unsigned int m_bUseLookAtTest : 1;
            /* 0x0094:3 */ unsigned int m_bUseLOSOcclusion : 1;
            /* 0x0094:4 */ unsigned int m_bSkin : 1;
            /* 0x0094:5 */ unsigned int m_bDisplayOnHUD : 1;
        };
    };
    union {
        /* 0x0098 */ unsigned int m_uUnchunkedFlags;
        struct {
            /* 0x0098:0 */ unsigned int m_bTriggered : 1;
            /* 0x0098:1 */ unsigned int m_bHidden : 1;
        };
    };
    /* 0x009C */ Asura_Message_DebugWaypoint_Create m_xClientData;
    static const unsigned int *s_puTriggeringGuids;
    static unsigned int s_uNumTriggeringGuids;
    static bool s_bEnableMessages;
private:
    void UpdateClientFlags();
    void UpdateClientStrings();
public:
    typedef Asura_ServerEntity_Trigger PARENT;
};
































// pdbx: 0x1400C, 24 bytes
struct Asura_DebugWaypointTrigger_Message {
    /* 0x0000 */ Asura_Vector_2 xScreenPos;
    /* 0x0008 */ float fXOffset;
    /* 0x000C */ float fYOffset;
    /* 0x0010 */ unsigned int uColor;
    /* 0x0014 */ char *szString;
};

// pdbx: 0x14015, 1 bytes
class Asura_DebugWaypointTrigger_Messages {
public:
    static void Reset();
    static void Render();
    static void Render(int iFontHandle);
    static void BufferDebugMessage(const Asura_Vector_3 &xScreenPos, const float fYOffset, unsigned int uColor, char *szString);
    // match: 0x00E7E7D0
    static void SetFont(int iFontHandle) { s_iFontHandle = iFontHandle; }
private:
    static int s_iFontHandle;
    static int s_iNumDebugMessages;
    static Asura_DebugWaypointTrigger_Message s_axDebugMessages[128];
};
