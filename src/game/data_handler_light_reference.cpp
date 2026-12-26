// One reference lit by another. Kept apart from the cell lighting that calls it.
#include <game/data_handler.h>
#include <game/light.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <ni/NiPointLight.h>

void DataHandler::LightReferenceFrom(Reference* pTarget, Reference* pSource) {
    if (pSource->GetDeleted() || pSource->GetDisabled()) return;
    if (pSource->GetAttachedLightData() && !pSource->GetDeleted()) {
        Light* pLight = (Light*)pSource->m_pBaseObject;
        int iFlags = pLight->m_uiObjectFlags | 1;
        AttachLightToReference(pSource->GetAttachedLightData()->m_spLight, pTarget, pLight->m_iRadius, iFlags, 1);
        return;
    }
    if (pSource->GetAttachedMobileObject() && !pSource->GetDeleted()
        && pSource->GetAttachedMobileObject()->m_pLightMagicEffectData) {
        LightData* pData = pSource->GetAttachedMobileObject()->m_pLightMagicEffectData;
        AttachLightToReference(pSource->GetAttachedMobileObject()->m_pLightMagicEffectData->m_spLight, pTarget,
                               pData->m_uiRadius, 1, 0);
    }
}
