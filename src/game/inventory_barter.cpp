// What a merchant will trade.
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/reference.h>

static inline unsigned int GetServices(MobileActor* pMerchant) {
    return ((AIConfig*)pMerchant->m_pReference->m_pBaseObject->GetAIConfig())->m_uiMerchantFlags;
}

bool InventoryData::IsTradedKind(int iTileType, int iObjectType) {
    bool bResult = true;
    if (iTileType == 8) {
        MobileActor* pMerchant = GetBarterActor();
        if (pMerchant) {
            switch (iObjectType) {
            case 'BORP':
                if (!(GetServices(pMerchant) & 0x40)) bResult = false;
                break;
            case 'APPA':
                if (!(GetServices(pMerchant) & 0x100)) bResult = false;
                break;
            case 'APER':
                if (!(GetServices(pMerchant) & 0x200)) bResult = false;
                break;
            case 'CSIM':
                if (!(GetServices(pMerchant) & 0x400)) bResult = false;
                break;
            case 'HGIL':
                if (!(GetServices(pMerchant) & 0x80)) bResult = false;
                break;
            case 'HCLA':
                if (!(GetServices(pMerchant) & 0x2000)) bResult = false;
                break;
            case 'KCOL':
                if (!(GetServices(pMerchant) & 0x20)) bResult = false;
                break;
            case 'OMRA':
                if (!(GetServices(pMerchant) & 0x2)) bResult = false;
                break;
            case 'KOOB':
                if (!(GetServices(pMerchant) & 0x8)) bResult = false;
                break;
            case 'PAEW':
            case 'OMMA':
                if (!(GetServices(pMerchant) & 0x1)) bResult = false;
                break;
            case 'TOLC':
                if (!(GetServices(pMerchant) & 0x4)) bResult = false;
                break;
            case 'RGNI':
                if (!(GetServices(pMerchant) & 0x10)) bResult = false;
                break;
            default:
                bResult = false;
                break;
            }
        }
    }
    return bResult;
}
