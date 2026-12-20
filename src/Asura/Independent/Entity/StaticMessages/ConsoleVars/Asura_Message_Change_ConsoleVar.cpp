#include "Entity/StaticMessages/ConsoleVars/Asura_Message_Change_ConsoleVar.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01A2E220
const char *g_apszOperationList[4] = {
    "Set",
    "Add",
    "Multiply",
    "Toggle Boolean"
};
// data: 0x01A2E230
const char *g_apszOperationHelp[4] = {
    "Set console variable to specified value.",
    "Add data to console variable (not relevant for Booleans).",
    "Multiply console variable by the float data value (not relevant for Booleans).",
    "Toogle boolean value (only relevant for Booleans, data is ignored)."
};










































































































// match: 0x00F529C0
// Asura_Message_Change_ConsoleVar::Initialise
void Asura_Message_Change_ConsoleVar::Initialise(Asura_StaticMessage *pxMessage)
{
    m_iFlags = 0;
    m_fData = 0.0f;
}


// match: 0x00F52A20
// Asura_Message_Change_ConsoleVar::ReadFromChunkStream
void Asura_Message_Change_ConsoleVar::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_iFlags;
        xStream >> m_fData;
    }
}

// pdbx: globals the PDB places in Asura_Message_Change_ConsoleVar.obj (their lines are not recorded):
//   0x01A2E220  const char *g_apszOperationList[4];
//   0x01A2E230  const char *g_apszOperationHelp[4];
