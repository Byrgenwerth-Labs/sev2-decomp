#pragma once

// pdbx: 0x1C98F, 8 bytes
class Asura_MsgData_DynamicMusic_Trigger {
public:
    /* 0x0000 */ unsigned int m_uTriggerHash;
    /* 0x0004 */ bool m_bHaltAutomation;
};

// pdbx: 0x1C991, 4 bytes
class Asura_MsgData_DynamicMusic_Automation {
public:
    /* 0x0000 */ unsigned int m_uAutomationPreset;
};
