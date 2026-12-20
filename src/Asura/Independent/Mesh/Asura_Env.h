#pragma once

#include <limits.h>

class Asura_Matrix_3x3;
class Asura_Vector_3;

// pdbx: 0x14109, 52 bytes
class Asura_Environment_StartPosition {
public:
    /* 0x0000 */ Asura_Vector_3 Position;
    /* 0x000C */ Asura_Matrix_3x3 Orientation;
    /* 0x0030 */ int TeamNumber;
};

// pdbx: 0x140E3, 12 bytes
class Asura_Environment_Module {
public:
































    // match: 0x00C27CC0
    Asura_Environment_Module()
    {
        m_uRegion = 0u;
        m_uReqdRegions = 1u;
        m_uModuleFlags = 0u;
    }




    // match: 0x00C27340
    ~Asura_Environment_Module()
    {
    }
    /* 0x0000 */ unsigned int m_uRegion;
    /* 0x0004 */ unsigned int m_uReqdRegions;
    /* 0x0008 */ unsigned int m_uModuleFlags;
};

// pdbx: 0x140FE, 40 bytes
class Asura_Environment {
public:


























    // match: 0x010318E0
    Asura_Environment()
    {
        Valid = false;
        m_iNumberOfModules = 0;
        Modules = NULL;
        NumberOfStartPositions = 0;
        StartPositions = NULL;
        m_uReqdRegionsThisFrame = 0;
        m_uVisRegionsThisFrame = 0;
    }

    // match: 0x01031250
    ~Asura_Environment()
    {
        delete[] Modules;
        delete[] StartPositions;
    }
    const Asura_Vector_3 &GetStartPosition(int iIndex) const;
    const Asura_Matrix_3x3 &GetStartOrientation(int iIndex) const;
    int GetNumberOfStartPositions() const;
    int GetStartTeamNumber(int) const;
    bool DataIsValid() const;




































































































































    // match: 0x00C27AC0
    void CreateModules(int numberOfModules)
    {
        ASURA_ASSERT(!Valid, "Created modules twice!");
        Valid = true;
        ASURA_ASSERTF(numberOfModules <= SHRT_MAX, "Too many modules in environment. %d modules, maximum is %d.", numberOfModules, SHRT_MAX);
        Modules = new Asura_Environment_Module[numberOfModules];
        m_iNumberOfModules = numberOfModules;
    }
    void SetModuleRegion(int, unsigned int);
    unsigned int GetModuleRegion(int) const;
    unsigned int GetRequiredRegions(int) const;
    void SetRequiredRegions(int, unsigned int);





















    // match: 0x01030C90
    void ResetReqdAndVisRgnsForThisFrame()
    {
        m_uReqdRegionsThisFrame = 0;
        m_uVisRegionsThisFrame = 0;
    }
    void AddReqdRgnsForThisFrame(int);
    void AddVisRgnsForThisFrame(int);
    unsigned int GetReqdRgnsForThisFrame() const;
    unsigned int GetVisRgnsForThisFrame() const;
    unsigned int GetModuleFlags(int) const;
    bool IsSceneryModule(int) const;
    bool IsExteriorModule(int) const;
    bool IsNeverCameraModule(int) const;
    /* 0x0000 */ Asura_String Name;
    /* 0x000C */ int m_iNumberOfModules;
    /* 0x0010 */ Asura_Environment_Module *Modules;
    /* 0x0014 */ int NumberOfStartPositions;
    /* 0x0018 */ Asura_Environment_StartPosition *StartPositions;
    /* 0x001C */ bool Valid;
private:
    /* 0x0020 */ unsigned int m_uReqdRegionsThisFrame;
    /* 0x0024 */ unsigned int m_uVisRegionsThisFrame;
};
