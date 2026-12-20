#pragma once

class Asura_Environment_StartPosition;
class Asura_Matrix_3x3;
class Asura_Vector_3;

// pdbx: 0x140E3, 12 bytes
class Asura_Environment_Module {
public:
    Asura_Environment_Module();
    ~Asura_Environment_Module();
    /* 0x0000 */ unsigned int m_uRegion;
    /* 0x0004 */ unsigned int m_uReqdRegions;
    /* 0x0008 */ unsigned int m_uModuleFlags;
};

// pdbx: 0x140FE, 40 bytes
class Asura_Environment {
public:
    Asura_Environment();
    ~Asura_Environment();
    const Asura_Vector_3 &GetStartPosition(int iIndex) const;
    const Asura_Matrix_3x3 &GetStartOrientation(int iIndex) const;
    int GetNumberOfStartPositions() const;
    int GetStartTeamNumber(int) const;
    bool DataIsValid() const;
    void CreateModules(int numberOfModules);
    void SetModuleRegion(int, unsigned int);
    unsigned int GetModuleRegion(int) const;
    unsigned int GetRequiredRegions(int) const;
    void SetRequiredRegions(int, unsigned int);
    void ResetReqdAndVisRgnsForThisFrame();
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
