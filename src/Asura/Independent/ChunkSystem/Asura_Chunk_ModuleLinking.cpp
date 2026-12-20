#include "ChunkSystem/Asura_Chunk_ModuleLinking.h"

















































































































// data: 0x01A44E24
int Asura_ModuleIndex_Conversion::m_iNumberOfModules = 0;
// data: 0x01A44E28
int *Asura_ModuleIndex_Conversion::ConversionArray = NULL;
// data: 0x01A44E2C
bool Asura_ModuleIndex_Conversion::ConversionValid = false;

// match: 0x00C41470
void Asura_ModuleIndex_Conversion::ClearArray()
{
    if (ConversionArray != NULL) {

        m_iNumberOfModules = 0;
        delete[] ConversionArray;
        ConversionArray = NULL;
        ConversionValid = false;
    }
}
// match: 0x00C41500
void Asura_ModuleIndex_Conversion::CheckNumberOfModules(int oldNumberOfModules, int currentNumberOfModules)
{




    if (m_iNumberOfModules) {


        ConversionValid = m_iNumberOfModules == oldNumberOfModules;




        ASURA_ASSERT(ConversionValid, "Module index conversion data not valid.");








    } else {


        ConversionValid = oldNumberOfModules == currentNumberOfModules;



        ASURA_ASSERT(ConversionValid, "Unexpected number of modules");


    }
}


// match: 0x00C41640
int Asura_ModuleIndex_Conversion::ConvertIndex(int moduleIndex)
{

    if (!ConversionValid) return -1;


    if (moduleIndex & 0xFFFF0000) return moduleIndex;

    if (m_iNumberOfModules) {

        ASURA_ASSERT(moduleIndex<m_iNumberOfModules, "Module index out of range");
        return ConversionArray[moduleIndex];
    }
    return moduleIndex;

}
