#include "Core/Events/Asura_EventConditions.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x0193C298
const unsigned int Asura_EventCondition_BinaryOperator::s_uChunkVersion = 1;
// data: 0x0193C29C
const unsigned int Asura_EventCondition_LogicalAnd::s_uChunkVersion = 1;
// data: 0x0193C2A0
const unsigned int Asura_EventCondition_LogicalOr::s_uChunkVersion = 1;




























// match: 0x00D0BC00
Asura_EventCondition_BinaryOperator::Cache::Cache(const Asura_EventCondition_BinaryOperator::Cache &xOther)
    : Asura_EventCondition::Cache(xOther)
    , m_pxLHS((xOther.m_pxLHS == NULL) ? NULL : xOther.m_pxLHS->Duplicate())
    , m_pxRHS((xOther.m_pxRHS == NULL) ? NULL : xOther.m_pxRHS->Duplicate())
{
}










// match: 0x00D0BFD0
Asura_EventCondition_BinaryOperator::Cache::Cache(const Asura_EventCondition_BinaryOperator &xCondition, const Asura_EventContextCollection &xContexts)
    : Asura_EventCondition::Cache(xCondition, xContexts)
{
    const Asura_EventCondition *pxLHS = xCondition.GetLHS();
    const Asura_EventCondition *pxRHS = xCondition.GetRHS();
    m_pxLHS = (pxLHS == NULL) ? NULL : pxLHS->CreateCache(xContexts);
    m_pxRHS = (pxRHS == NULL) ? NULL : pxRHS->CreateCache(xContexts);
}









// match: 0x00D0C1D0
Asura_EventCondition_BinaryOperator::Cache::~Cache()
{
    const Asura_AbstractClassFactory<Asura_EventCondition::Cache> &xClassFactory = Asura_EventCondition::Cache::GetClassFactory();

    xClassFactory.Destroy(m_pxLHS);
    xClassFactory.Destroy(m_pxRHS);
}










// match: 0x00D0C260
Asura_EventCondition_BinaryOperator::Cache &Asura_EventCondition_BinaryOperator::Cache::operator=(const Asura_EventCondition_BinaryOperator::Cache &xOther)
{
    const Asura_AbstractClassFactory<Asura_EventCondition::Cache> &xClassFactory = Asura_EventCondition::Cache::GetClassFactory();

    xClassFactory.Destroy(m_pxLHS);
    xClassFactory.Destroy(m_pxRHS);

    m_pxLHS = (xOther.m_pxLHS == NULL) ? NULL : xOther.m_pxLHS->Duplicate();
    m_pxRHS = (xOther.m_pxRHS == NULL) ? NULL : xOther.m_pxRHS->Duplicate();
    return *this;
}



























// match: 0x00D0C390
Asura_EventCondition_BinaryOperator::Asura_EventCondition_BinaryOperator(const Asura_EventCondition_BinaryOperator &xOther)
    : Asura_EventCondition(xOther)
    , m_pxLHS((xOther.m_pxLHS == NULL) ? NULL : xOther.m_pxLHS->Duplicate())
    , m_pxRHS((xOther.m_pxRHS == NULL) ? NULL : xOther.m_pxRHS->Duplicate())
{
}






// match: 0x00D0C750
Asura_EventCondition_BinaryOperator::~Asura_EventCondition_BinaryOperator()
{
    const Asura_AbstractClassFactory<Asura_EventCondition> &xClassFactory = Asura_EventCondition::GetClassFactory();

    xClassFactory.Destroy(m_pxLHS);
    xClassFactory.Destroy(m_pxRHS);
}










// match: 0x00D0C7E0
Asura_EventCondition_BinaryOperator &Asura_EventCondition_BinaryOperator::operator=(const Asura_EventCondition_BinaryOperator &xOther)
{
    const Asura_AbstractClassFactory<Asura_EventCondition> &xClassFactory = Asura_EventCondition::GetClassFactory();

    xClassFactory.Destroy(m_pxLHS);
    xClassFactory.Destroy(m_pxRHS);

    m_pxLHS = (xOther.m_pxLHS == NULL) ? NULL : xOther.m_pxLHS->Duplicate();
    m_pxRHS = (xOther.m_pxRHS == NULL) ? NULL : xOther.m_pxRHS->Duplicate();
    return *this;
}











// match: 0x00D0C910
bool Asura_EventCondition_BinaryOperator::CanCreateCache(const Asura_EventContextCollection &xContexts) const
{
    if (m_pxLHS != NULL && !m_pxLHS->CanCreateCache(xContexts)) {
        return false;
    } else if (m_pxRHS != NULL && !m_pxRHS->CanCreateCache(xContexts)) {
        return false;
    } else {
        return true;
    }
}

















// match: 0x00D0C9E0
bool Asura_EventCondition_BinaryOperator::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    switch (uVersion) {
    case 1:
        {
            const Asura_AbstractClassFactory<Asura_EventCondition> &xClassFactory = Asura_EventCondition::GetClassFactory();

            xClassFactory.Destroy(m_pxLHS);
            xClassFactory.Destroy(m_pxRHS);

            if (xClassFactory.Create(xStream, m_pxLHS, true)) {
                return xClassFactory.Create(xStream, m_pxRHS, true);
            } else {
                return false;
            }
        }
    default:
        {










        ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_EventAction_SubActionCollection\" (found %d, current %d).", uVersion, s_uChunkVersion);
        return false;
        }
    }
}









// match: 0x00D0CB90
bool Asura_EventCondition_BinaryOperator::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const Asura_AbstractClassFactory<Asura_EventCondition> &xClassFactory = Asura_EventCondition::GetClassFactory();

    xStream << s_uChunkVersion;

    if (xClassFactory.WriteToChunkStream(xStream, m_pxLHS)) {
        return xClassFactory.WriteToChunkStream(xStream, m_pxRHS);
    } else {
        return false;
    }
}




















// data: 0x01B9A7D0
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventCondition_LogicalAnd::Cache> g_xAsura_AbstractClassFactory_Registration294;







// match: 0x00D0CC30
bool Asura_EventCondition_LogicalAnd::Cache::IsConditionMet(const Asura_EventContextCollection &xContexts) const
{
    const bool bLHSMet = (m_pxLHS == NULL) ? true : m_pxLHS->IsConditionMet(xContexts);
    if (bLHSMet) {
        const bool bRHSMet = (m_pxRHS == NULL) ? true : m_pxRHS->IsConditionMet(xContexts);
        return bRHSMet;
    } else {
        return false;
    }
}















// data: 0x01B9A7D4
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventCondition_LogicalAnd> g_xAsura_AbstractClassFactory_Registration332;













// match: 0x00D0CD30
bool Asura_EventCondition_LogicalAnd::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    switch (uVersion) {
    case 1:
        {
            return Asura_EventCondition_BinaryOperator::ReadFromChunkStream(xStream);
        }
    default:
        {





        ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_EventAction_SubActionCollection\" (found %d, current %d).", uVersion, s_uChunkVersion);
        return false;
        }
    }
}








// match: 0x00D0CE70
bool Asura_EventCondition_LogicalAnd::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    return Asura_EventCondition_BinaryOperator::WriteToChunkStream(xStream);
}


















// data: 0x01B9A7D8
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventCondition_LogicalOr::Cache> g_xAsura_AbstractClassFactory_Registration397;







// match: 0x00D0CEE0
bool Asura_EventCondition_LogicalOr::Cache::IsConditionMet(const Asura_EventContextCollection &xContexts) const
{
    const bool bLHSMet = (m_pxLHS == NULL) ? true : m_pxLHS->IsConditionMet(xContexts);
    if (bLHSMet) {
        return true;
    } else {
        const bool bRHSMet = (m_pxRHS == NULL) ? true : m_pxRHS->IsConditionMet(xContexts);
        return bRHSMet;
    }
}













// data: 0x01B9A7DC
static Asura_AbstractClassFactory_CreationFunctor<Asura_EventCondition_LogicalOr> g_xAsura_AbstractClassFactory_Registration435;














// match: 0x00D0CFE0
bool Asura_EventCondition_LogicalOr::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    switch (uVersion) {
    case 1:
        {
            return Asura_EventCondition_BinaryOperator::ReadFromChunkStream(xStream);
        }
    default:
        {





        ASURA_ASSERTF(false, "Unexpected chunk version found when reading \"Asura_EventAction_SubActionCollection\" (found %d, current %d).", uVersion, s_uChunkVersion);
        return false;
        }
    }
}








// match: 0x00D0D120
bool Asura_EventCondition_LogicalOr::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    return Asura_EventCondition_BinaryOperator::WriteToChunkStream(xStream);
}
