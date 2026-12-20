#pragma once

#include "Core/Asura_Handle.h"
#include "Core/Asura_String.h"
#include "Core/Asura_TextureFlags.h"

#define ASURA_TEXTURE_NONE -1
#define ASURA_TEXTURE_INVALID -2
#define ASURA_TEXTURE_UNUSED -1
#define ASURA_TEXTURE_NOT_LOADED 0
#define ASURA_TEXTURE_LOADED_PERMANENT 1
#define ASURA_TEXTURE_RESETTABLE_GROUP_COMMON 2
#define ASURA_TEXTURE_RESETTABLE_GROUP_DEFAULT 3
#define ASURA_TEXTURE_RESETTABLE_GROUP_CUTSCENE_DATA 4
#define ASURA_TEXTURE_RESETTABLE_GROUP01 5
#define ASURA_TEXTURE_RESETTABLE_GROUP02 6
#define ASURA_TEXTURE_RESETTABLE_GROUP03 7

class Asura_Mutex;
class Asura_Stream;
class Asura_String;
template<class T> class Asura_TemplateHashTree;

struct Asura_TextureTreeData {
    int m_iTextureID;
    unsigned int m_uInternalHash;
    Asura_String m_xFilename;
    int m_iFileSize;
};

class Asura_Texture_Management {
public:
    static void Initialise();
    static void Shutdown();
    static void Reset(int);
    static void Reset();
    static void NewConversionList(int);
    static void LoadTextureFromResourceFile(int, int, const char *, int, unsigned int);
    static int AddTexture(const Asura_String &, bool *);
    static int AddTexture(const char *, bool *);
    static int AddTexture(const Asura_String &, int, unsigned int);
    static int AddTexture(const char *, int, unsigned int);
    static int AddTextureWithResetGroup(const Asura_String &, unsigned int, bool *);
    static int AddTextureWithResetGroup(const char *, unsigned int, bool *);
    static int ConvertIndex(int);
    static int GetLastAddedTexID();
    static int GetTextureIndex(const char *);

    static const Asura_String *GetTextureName(int);
    static int GetNumberOfTextures();


    static void AddTextureFlags(int, int);
    static bool IsTextureIDValid(int);

    static int GetTextureLoadState(int);
    static void SetTextureLoadState(const int, const int);
    static bool IsTextureFMV(int);
    static bool IsTextureAd(int);
    static void MakeNameList(const Asura_String **);
    static void LoadTextures();
    static void UnloadTextures();
    static void DestroyTexture(int);
    static void ReloadTexture(int);



































































































































// match: 0x00CF0EE0
    static int GetTextureIndex(const Asura_String &name) { return GetTextureIndex(name.GetString()); }
    // match: 0x00C55F10
    // Asura_Texture_Management::GetTextureFlags
    static int GetTextureFlags(int i)
    {
        if (i == -1) {
            return 0;
        }
        return TextureFlags[i];
    }

    // match: 0x00C55F60
    // Asura_Texture_Management::SetTextureFlags
    static void SetTextureFlags(int iTexID, int iFlags)
    {
        if (iTexID >= 0 && iTexID < 2048) {
            TextureFlags[iTexID] = iFlags;
        }
        else {


            ASURA_ASSERT(false, "Invalid parameter passed to Asura_Texture_Management::SetTextureFlags().");
        }
    }
































    // match: 0x00C56020
    // Asura_Texture_Management::IsTextureLoaded
    static bool IsTextureLoaded(int textureIndex)
    {
        if (textureIndex == -1) {
            return false;
        }
        return Loaded[textureIndex] > 0;
    }





























































    // match: 0x00C64410
    static unsigned int GetTextureResetGroup() { return s_uCurResetGroup; }
    static void SetTextureResetGroup(unsigned int);
    static bool LoadAsuraFileUsingResetGroup(const char *, unsigned int);
    static unsigned int GetHashIDFromIndex(int);
    static int GetIndexFromHashID(unsigned int);
    static void DumpRegisteredTextures(const char *, const char *);
    static void WriteResetGroupReport(unsigned int, Asura_Stream &);
    static bool IsTextureCubemap(const int);
    static int GetTextureFileSize(int);
    static void SetTextureFileSize(int, int);

private:
    static Asura_TextureTreeData *GetTextureTreeDataFromID(int);
    static unsigned int GetInternalHash(unsigned int, unsigned int);
    static unsigned int GetInternalHash(const char *, unsigned int);
    static bool MakeNameListCallback(unsigned int, Asura_TextureTreeData *, void *);
    static void LoadTexturesCallback(unsigned int, Asura_TextureTreeData *);
    static bool GetTextureTreeDataCallback(unsigned int, Asura_TextureTreeData *, void *);
    static void DumpSingleTexture(unsigned int, Asura_TextureTreeData *);

    static Asura_Mutex s_xMutex;
    static Asura_TemplateHashTree<Asura_TextureTreeData> *s_pxTextureTree;
    static Asura_Handle_List *s_pxTextureHandleList;
    static int NumberOfTextures;
    static int Loaded[2048];
    static int TextureFlags[2048];
    static bool s_bTexturesAddedSinceLastLoad;
    static int s_iLastAddedTextureID;
    static int *ConversionList;
    static int ConversionListSize;
    static unsigned int s_uCurResetGroup;

    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_Reset();
    static void Platform_LoadTexture(const Asura_String &, int);
    static void Platform_LoadTextureFromResource(int, int, int, unsigned int);
    static void Platform_DestroyTexture(int);
    static bool Platform_IsTextureCubemap(const int);
    static void PlatformProject_Initialise();
};

// match: 0x00CEC9C0
inline unsigned int Asura_Texture_Management::GetInternalHash(const char *szName, unsigned int uLoadGroup)
{
    return GetInternalHash(Asura_GetHashID_IgnoreExtension(szName), uLoadGroup);
}

// match: 0x00CECA20
inline unsigned int Asura_Texture_Management::GetInternalHash(unsigned int uBaseHash, unsigned int /*uLoadGroup*/)
{
    return uBaseHash;
}

// match: 0x00C2A9A0
inline int Asura_Texture_Management::AddTexture(const char *szName, bool *pbWasNew)
{
    return AddTextureWithResetGroup(szName, s_uCurResetGroup, pbWasNew);
}

// match: 0x00F85550
inline int Asura_Texture_Management::AddTextureWithResetGroup(const Asura_String &xName, unsigned int uGroup, bool *pbWasNew)
{
    return AddTextureWithResetGroup(xName.GetString(), uGroup, pbWasNew);
}

// match: 0x00F854F0
inline int Asura_Texture_Management::AddTexture(const Asura_String &xName, bool *pbWasNew)
{
    return AddTextureWithResetGroup(xName, s_uCurResetGroup, pbWasNew);
}

// match: 0x00C2AA00
inline int Asura_Texture_Management::GetTextureIndex(const char *pszName)
{
    return GetIndexFromHashID(Asura_GetHashID_IgnoreExtension(pszName));
}
