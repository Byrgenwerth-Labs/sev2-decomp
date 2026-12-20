#pragma once

#include "Core/Asura_Callback.h"
#include "Collections/Asura_Collection_LinkedList.h"

class Asura_DLC_Asset_TypeInfo {
public:
    Asura_DLC_Asset_TypeInfo(const Asura_String &xBlueprintPath, const Asura_Callback_Base<void> &xCleanupFunc);
    const Asura_String &GetBlueprintPath() const;
    const Asura_Callback_Wrapper<void> &GetCleanupFunc() const;
    static const Asura_Collection_LinkedList<Asura_DLC_Asset_TypeInfo> &GetAssetTypeList();

private:
    Asura_String m_xBlueprintPath;
    Asura_Callback_Wrapper<void> m_xCleanupCallback;
    static Asura_Collection_LinkedList<Asura_DLC_Asset_TypeInfo> s_xDLCAssetTypeInfoList;
};



























// match: 0x01033850
inline const Asura_Callback_Wrapper<void> &Asura_DLC_Asset_TypeInfo::GetCleanupFunc() const
{
    return m_xCleanupCallback;
}













// match: 0x01033890
inline const Asura_Collection_LinkedList<Asura_DLC_Asset_TypeInfo> &Asura_DLC_Asset_TypeInfo::GetAssetTypeList()
{
    return s_xDLCAssetTypeInfoList;
}
