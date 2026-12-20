#include "Asura_DLC_Asset_TypeInfo.h"














// data: 0x01BCF620
Asura_Collection_LinkedList<Asura_DLC_Asset_TypeInfo> Asura_DLC_Asset_TypeInfo::s_xDLCAssetTypeInfoList;







// match: 0x010CBDD0
Asura_DLC_Asset_TypeInfo::Asura_DLC_Asset_TypeInfo(const Asura_String &xBlueprintPath, const Asura_Callback_Base<void> &xCleanupFunc)
    : m_xBlueprintPath(xBlueprintPath)
{
    m_xCleanupCallback.SetCallback(&xCleanupFunc);






    s_xDLCAssetTypeInfoList.PushFront(*this);
}
