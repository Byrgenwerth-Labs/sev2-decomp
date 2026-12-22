#pragma once
#include "Entity/Spawners/Asura_ClientEntity_StartPoint.h" // guess: the start point getters below need the complete types; every unit that reads this header reads it
#include "Entity/Spawners/Asura_ServerEntity_StartPoint.h" // guess: as above
#include "Network/Asura_Network.h" // guess: the start point getters below call Asura_Network::IsServer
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

    // match: 0x0168DC30
    template <class T> const T *GetStartPointEntity(int iIndex) const
    {
        int iStartPointCount = 0;
        for (Asura_Hashed_List_ConstIt<T> xIt(T::GetList(), true); !xIt.Done(); xIt.Next())
        {
            const T *pxStartPoint = xIt.GetCurrent();
            if (pxStartPoint->IsEntityActive())
            {
                if (iStartPointCount == iIndex)
                {
                    return pxStartPoint;
                }

                iStartPointCount++;
            }
        }

        return NULL;
    }
    // match: 0x0168A910
    const Asura_Vector_3 &GetStartPosition(int iIndex) const
    {

        if (Asura_Network::IsServer())
        {
            const Asura_ServerEntity_StartPoint *pxStartPoint = GetStartPointEntity<Asura_ServerEntity_StartPoint>(iIndex);
            if (pxStartPoint)
            {





                return pxStartPoint->GetPosition();
            }
        }
        else
        {
            const Asura_ClientEntity_StartPoint *pxStartPoint = GetStartPointEntity<Asura_ClientEntity_StartPoint>(iIndex);
            if (pxStartPoint)
            {
                return pxStartPoint->GetPosition();
            }
        }


        if (NumberOfStartPositions)
        {
            ASURA_ASSERT(iIndex>=0 && iIndex<NumberOfStartPositions, "");
            return StartPositions[iIndex].Position;
        }
        else
        {

            static Asura_Vector_3 xDefaultStartPosition;
            xDefaultStartPosition.Zero();
            xDefaultStartPosition.y -= 0.2f;
            return xDefaultStartPosition;
        }
    }
    // match: 0x0168AAE0
    const Asura_Matrix_3x3 &GetStartOrientation(int iIndex) const
    {

        if (Asura_Network::IsServer())
        {
            const Asura_ServerEntity_StartPoint *pxStartPoint = GetStartPointEntity<Asura_ServerEntity_StartPoint>(iIndex);
            if (pxStartPoint)
            {
                return pxStartPoint->GetOrientation();
            }
        }
        else
        {
            const Asura_ClientEntity_StartPoint *pxStartPoint = GetStartPointEntity<Asura_ClientEntity_StartPoint>(iIndex);
            if (pxStartPoint)
            {
                return pxStartPoint->GetOrientation();
            }
        }

        if (NumberOfStartPositions)
        {
            ASURA_ASSERT(iIndex>=0 && iIndex<NumberOfStartPositions, "");
            return StartPositions[iIndex].Orientation;
        }
        else
        {

            static Asura_Matrix_3x3 xDefaultStartOrientation;
            xDefaultStartOrientation.Identity();
            return xDefaultStartOrientation;
        }
    }
    // match: 0x0168ACA0
    int GetNumberOfStartPositions() const
    {
        int iNumEntities = 0;
        if (Asura_Network::IsServer())
        {
            iNumEntities = Asura_ServerEntity_StartPoint::GetList()->GetNumEntries();
        }
        else
        {
            iNumEntities = Asura_ClientEntity_StartPoint::GetList()->GetNumEntries();
        }

        if (iNumEntities > 0)
        {
            return iNumEntities;
        }

        return NumberOfStartPositions;
    }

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
