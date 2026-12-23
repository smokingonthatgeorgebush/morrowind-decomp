// The light an actor gives off from what it carries.
#include <game/actor.h>
#include <game/light.h>
#include <game/mobile.h>
#include <ni/NiPointLight.h>

void Inventory::UpdateInternalLight(MobileActor* pMobile) {
    if (pMobile) {
        // A Light spell effect (41) wins over carried lights.
        ActiveMagicEffectNode* pHead = pMobile->m_kActiveMagicEffects.m_pHead;
        for (ActiveMagicEffectNode* pEffect = pHead->m_pNext; pEffect != pHead; pEffect = pEffect->m_pNext) {
            if (pEffect->m_kData.m_sMagicEffectID == 41) return;
        }
        pMobile->RemoveLight();
    }
    for (IteratedList::Node* pNode = m_kItemStacks.GetFirst(); pNode; pNode = m_kItemStacks.GetNext()) {
        ItemStack* pStack = (ItemStack*)pNode->m_pData;
        if (pStack && pStack->m_pObject->m_kObjectType.Get() == 'HGIL') {
            Light* pLight = (Light*)pStack->m_pObject;
            if (!(pLight->m_uiFlags & 2)) {
                pLight->SetupInternalLight(pMobile);
                m_pInternalLight = pLight;
            }
        }
    }
    if (pMobile) {
        LightData* pLightData = pMobile->m_pLightMagicEffectData;
        if (pLightData && pLightData->m_spLight) pLightData->m_spLight->Update(0.0f, true, true);
        pMobile->m_uiActorFlags &= ~0x80;
    }
}
