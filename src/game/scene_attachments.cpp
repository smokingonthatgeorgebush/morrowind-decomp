// Attaching scene graph objects to, and detaching them from, their parents.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/light.h>
#include <game/mobile.h>
#include <game/node_transform.h>
#include <game/reference.h>
#include <game/splash_controller.h>
#include <game/water_controller.h>
#include <ni/NiNode.h>
#include <ni/NiPointLight.h>

void SplashController::Remove(Splash* pSplash) {
    if (NODE_TRANSFORM(pSplash->m_pNode)->GetParent()) NODE_TRANSFORM(pSplash->m_pNode)->GetParent()->DetachChild(pSplash->m_pNode);
    m_pSplashes->RemoveData(pSplash);
    delete pSplash;
}

void WaterController::AttachTo(NiNode* pParent) {   // 0x0051bb10
    pParent->AttachChild(m_spWaterNode, true);
}

void DataHandler::UpdateLightOfMobile(MobileObject* pMobile) {   // 0x00485bc0
    LightData* pLight = pMobile->m_pLightMagicEffectData;
    if (pLight) {
        DetachAffectedNodes(pLight->m_spLight);
        if (m_pCurrentInteriorCell) {
            AttachLightToCell(pLight->m_spLight, m_pCurrentInteriorCell, pLight->m_uiRadius, 1, 1);
            return;
        }
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                ExteriorCellData* pData = m_apExteriorCellData[i * 3 + j];
                if (pData && pData->m_iLoadingState == 1 && pData->m_pCell) {
                    AttachLightToCell(pLight->m_spLight, pData->m_pCell, pLight->m_uiRadius, 1, 1);
                }
            }
        }
    }
}
