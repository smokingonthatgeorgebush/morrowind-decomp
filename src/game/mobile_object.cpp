// TES3::MobileObject: the inventory accessor, the default collision responses
// and the light a mobile carries while a light effect is on it.
#include <float.h>
#include <game/debug.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>
#include <ni/NiPointLight.h>

Inventory* MobileObject::GetInventory() {
    if (!m_pReference) return 0;
    return m_pReference->m_pBaseObject->FUN_004957e0();
}

// The default collision responses stop the reference's scene node.
void MobileObject::OnActorCollision(int) { m_pReference->m_spSceneNode->SetVelocity(NiPoint3::ZERO); }

bool MobileObject::OnObjectCollision(int, bool) {
    m_pReference->m_spSceneNode->SetVelocity(NiPoint3::ZERO);
    return true;
}

bool MobileObject::OnTerrainCollision(int) {
    m_pReference->m_spSceneNode->SetVelocity(NiPoint3::ZERO);
    return true;
}

float MobileObject::GetFacing() {
    if (!m_pReference) return 0.0f;
    return m_pReference->m_kOrientation.z;
}

void MobileObject::SetFootPoint(const NiPoint3& kPoint) {
    if (_isnan(kPoint.x)) {
        bool bSuppress = g_bSuppressWarningDialog;
        g_bSuppressWarningDialog = true;
        ReportWarning("SetFootPoint qnan %s.", m_pReference->GetObjectID());
        g_bSuppressWarningDialog = bSuppress;
        return;
    }
    if (!_finite(kPoint.x)) {
        bool bSuppress = g_bSuppressWarningDialog;
        g_bSuppressWarningDialog = true;
        ReportWarning("SetFootPoint  finite %s.", m_pReference->GetObjectID());
        g_bSuppressWarningDialog = bSuppress;
        return;
    }
    m_pReference->m_kPosition = kPoint;
}

// Takes the magic light out of the scene and deletes it.
void MobileObject::RemoveLight() {
    if (m_pLightMagicEffectData) {
        FUN_004d3360(m_pLightMagicEffectData->m_spLight);
        if (m_pReference) {
            NiNode* pNode = m_pReference->m_spSceneNode;
            if (pNode) pNode->DetachChild(m_pLightMagicEffectData->m_spLight);
        }
        m_pLightMagicEffectData->m_spLight = 0;
        delete m_pLightMagicEffectData;
        m_pLightMagicEffectData = 0;
    }
}

bool MobileObject::OnActivatorCollision(int iCollision) { return OnObjectCollision(iCollision, false); }

// NOT MATCHING YET (0x00562350): the original sums the colour from the blue
// argument first and increments the revision in memory.
void MobileObject::SetLightEffectDiffuseCol(float fRed, float fGreen, float fBlue) {
    if (fBlue + fGreen + fRed == 0.0f) {
        RemoveLight();
        return;
    }
    CreateSceneLight();
    if (m_pLightMagicEffectData && m_pLightMagicEffectData->m_spLight) {
        NiPointLight* pLight = m_pLightMagicEffectData->m_spLight;
        pLight->m_kDiffuse.r = fRed;
        pLight->m_kDiffuse.g = fGreen;
        pLight->m_kDiffuse.b = fBlue;
        pLight->m_uiRevisionID++;
    }
}

void MobileObject::SetLightEffectFalloff(unsigned int uiRadius) {
    CreateSceneLight();
    if (m_pLightMagicEffectData) {
        m_pLightMagicEffectData->m_uiRadius = uiRadius;
        if (uiRadius) {
            NiPointLight* pLight = m_pLightMagicEffectData->m_spLight;
            pLight->m_fLinearAttenuation = 1.0f / uiRadius * 3.0f;
            pLight->m_uiRevisionID++;
        } else {
            NiPointLight* pLight = m_pLightMagicEffectData->m_spLight;
            pLight->m_fLinearAttenuation = 0.1f;
            pLight->m_uiRevisionID++;
        }
    }
}
