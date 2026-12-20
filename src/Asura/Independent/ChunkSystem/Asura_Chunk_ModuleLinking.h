#pragma once

class Asura_ModuleIndex_Conversion {
public:
    static void ClearArray();
    static void CheckNumberOfModules(int oldNumberOfModules, int currentNumberOfModules);
    static int ConvertIndex(int moduleIndex);
private:
    static int m_iNumberOfModules;
    static int *ConversionArray;
    static bool ConversionValid;
};
