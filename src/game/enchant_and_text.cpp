// The enchantment glow and two Element setters that pass a string by value.
#include <string>
#include <game/data_handler.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/ui.h>

// Views of the parts used here; the names are working names.
struct EffectListNode {
    void* m_pEffect;
    EffectListNode* m_pNext;                    // +0x04
};
struct EffectNode {
    void AttachEffect(void* pEffect);           // 0x006c91e0
    char m_pad00[0xA8];
    EffectListNode m_kEffects;                  // +0xA8
};
void __cdecl SetNodeEffectColor(EffectNode* pNode, const unsigned long* puiColor);   // 0x0047bf50

class EnchantGlow {
public:
    void Apply(EffectNode* pNode, Enchantment* pEnchantment);   // 0x00410b00
    char m_pad00[0x36C];
    void* m_pEnchantEffect;                     // +0x36C
};

static inline unsigned long PackColor(int a, int r, int g, int b) {
    return (((((a << 8) | (r & 0xff)) << 8) | (g & 0xff)) << 8) | (b & 0xff);
}

// NOT MATCHING YET (0x00410b00): 6 bytes short; the original masks the red
// component before putting the alpha above it.
void EnchantGlow::Apply(EffectNode* pNode, Enchantment* pEnchantment) {
    int iEffectID = pEnchantment->m_akEffects[0].m_sEffectID;
    EffectListNode* p = &pNode->m_kEffects;
    if (!p) return;
    for (; p; p = p->m_pNext) {
        if (p->m_pEffect == m_pEnchantEffect) break;
    }
    if (!p) {
        pNode->AttachEffect(m_pEnchantEffect);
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
