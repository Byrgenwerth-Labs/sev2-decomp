#pragma once

#include "Animation/Asura_Hierarchy_BodyPart_ProjectEnumeration.h"

class Asura_Chunk_Header;
class Asura_Hierarchy_BodyType;
class Asura_Hierarchy_BodyPart;
class Asura_Hierarchy_DeathType;
class Asura_Hierarchy_Skin;
class Asura_NameTree;
class Asura_String;
struct Tools_IniFile;















class Asura_Hierarchy_BodyPart_System {
    friend class Asura_Chunk_DeathAnimFilenames;
public:
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void LoadAnimations();
    static unsigned int GetDeathAnimation(const Asura_Hierarchy_Skin *, const char *, AsuraDeathType);
    static unsigned int GetDeathAnimation(unsigned int, const char *, AsuraDeathType);
    static int GetBodyPartID(const Asura_Hierarchy_Skin *, const char *);
    static int GetBodyPartID(unsigned int, const char *);

    static int GetChunkBufferSize();
    static void LoadFromChunk(const Asura_Chunk_Header *, const char *&);
    static void FillInChunkBuffer(char *&);
    static void LoadFromIniFile(Tools_IniFile *);

private:
    static const Asura_Hierarchy_BodyType *GetBodyTypeForSkin(unsigned int);
    static void LoadAnimation(const Asura_String &, int);

    // addr: 0x01A42230
    static int s_iNumberOfBodyTypes;
    // addr: 0x01A42234
    static Asura_Hierarchy_BodyType *s_pxBodyTypes;
    // addr: 0x01A42238
    static Asura_NameTree *s_pxAnimationTree;
};
















class Asura_Hierarchy_BodyType {
public:
    Asura_Hierarchy_BodyType();
    ~Asura_Hierarchy_BodyType();
    const Asura_Hierarchy_BodyPart *GetBodyPart(unsigned int) const;
    bool UsedBySkin(unsigned int) const;

    int GetChunkBufferSize();
    void LoadFromChunk(const Asura_Chunk_Header *, const char *&);
    void FillInChunkBuffer(char *&);
    void LoadFromIniFile(Tools_IniFile *);

private:
    int m_iNumberOfSkins;
    unsigned int *m_puSkins;
    int m_iNumberOfBodyParts;
    Asura_Hierarchy_BodyPart *m_pxBodyParts;
};
















class Asura_Hierarchy_BodyPart {
public:
    Asura_Hierarchy_BodyPart();
    ~Asura_Hierarchy_BodyPart();

    const Asura_Hierarchy_DeathType *GetDeathType(AsuraDeathType) const;
    // match: 0x00BC6430
    int GetBodyPartType() const { return m_iBodyPartType; }
    bool ContainsSection(unsigned int) const;

    int GetChunkBufferSize();
    void LoadFromChunk(const Asura_Chunk_Header *, const char *&);
    void FillInChunkBuffer(char *&);
    void LoadFromIniFile(Tools_IniFile *);

private:
    int m_iBodyPartType;
    int m_iNumberOfSections;
    unsigned int *m_puSections;
    int m_iNumberOfDeathTypes;
    Asura_Hierarchy_DeathType *m_pxDeathTypes;
};












class Asura_Hierarchy_DeathType {
public:
    Asura_Hierarchy_DeathType();
    ~Asura_Hierarchy_DeathType();

    unsigned int PickAnimation() const;
    // match: 0x00BC6AE0
    int GetDeathType() const { return m_iDeathType; }

    int GetChunkBufferSize();
    void LoadFromChunk(const Asura_Chunk_Header *, const char *&);
    void FillInChunkBuffer(char *&);
    void LoadFromIniFile(Tools_IniFile *);

private:
    int m_iDeathType;
    int m_iNumberOfAnimations;
    unsigned int *m_puAnimations;
};
