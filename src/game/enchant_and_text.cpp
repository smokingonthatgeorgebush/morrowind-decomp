// The enchantment glow and two Element setters that pass a string by value.
#include <string>
#include <game/data_handler.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/node_effects.h>
#include <game/ui.h>
#include <game/world_controller.h>

static inline unsigned long PackColor(int a, int r, int g, int b) {
    return (((((a << 8) | (r & 0xff)) << 8) | (g & 0xff)) << 8) | (b & 0xff);
}

// NOT MATCHING YET (0x00410b00): 6 bytes short; the original masks the red
// component before putting the alpha above it.
void WorldController::AddEnchantmentGlow(NiNode* pNode, Enchantment* pEnchantment) {
    int iEffectID = pEnchantment->m_akEffects[0].m_sEffectID;
    DynamicEffectLink* p = &((NodeEffects*)pNode)->m_kEffects;
    if (!p) return;
    for (; p; p = p->m_pNext) {
        if (p->m_pEffect == m_pKeptLight) break;
    }
    if (!p) {
        ((NodeEffects*)pNode)->AttachEffect(m_pKeptLight);
        MagicEffect* pEffect = g_pDataHandler->m_pNonDynamicData->GetMagicEffect(iEffectID);
        unsigned long uiColor = PackColor(-1, pEffect->m_iLightingRed, pEffect->m_iLightingGreen, pEffect->m_iLightingBlue);
        SetNodeEffectColor(pNode, &uiColor);
    }
}

// The setters that take the string by value; inlined construction.
struct ElementStringSink {
    void SetTextValue(std::string strText);     // 0x00580d20
    void SetIconValue(std::string strPath);     // 0x0058af10
};

void Element::SetText(const char* pcText) {
    ((ElementStringSink*)this)->SetTextValue(pcText);
}

void Element::SetIcon(const char* pcPath) {
    ((ElementStringSink*)this)->SetIconValue(pcPath);
}
