// The shadow manager (working name; MWSE does not cover it): the shadows
// it keeps and whether they are drawn in real time.
#ifndef GAME_SHADOW_MANAGER_H
#define GAME_SHADOW_MANAGER_H

#include <game/iterated_list.h>
#include <ni/NiNode.h>

// One shadow; only its enabled flag is known.
struct ShadowEntry {
    char m_pad00[0x14];
    bool m_bEnabled;                   // +0x14
};

class ShadowManager {
public:
    // Makes the shadows of a scene node again after its shapes changed. Working name.
    bool UsesRealtimeShadows() const { return m_bUseRealtimeShadows; }
    void UpdateCaster(NiNode* pCaster);      // 0x00434fe0
    // Hides the shapes of a model that only cast a shadow. False if there are
    // none. Working name.
    bool HideShadowShapes(NiNode* pNode);    // 0x004356b0
    NiPointer<NiAVObject> GetWeaponShadow(int iWeaponType);   // 0x00439760
    NiPointer<NiAVObject> GetShieldShadow();                  // 0x00473910
    NiPointer<NiAVObject> GetLightShadow();                   // 0x00473c60
    void FUN_004350a0();                     // 0x004350a0
    void FUN_00435110();                     // 0x00435110
    void SetUseRealtimeShadows(bool bUse);   // 0x004360f0
    // Makes a hidden quad, for darkening what a shadow falls on. Working name.
    NiNode* CreateOverlay();                 // 0x004357a0

    int m_iUnknown00;                  // +0x00
    IteratedList* m_pShadows;          // +0x04: ShadowEntry*
    int m_iUnknown08;                  // +0x08
    bool m_bUseRealtimeShadows;        // +0x0C
    char m_pad0D[0x14 - 0x0D];
    short m_sUnknown14;                // +0x14: set from the shadows slider
    char m_pad16[0x20 - 0x16];
    // Shapes that cast the shadow of a model that has none of its own.
    NiPointer<NiAVObject> m_aspWeaponShadows[14];   // +0x20: by weapon type
    NiPointer<NiAVObject> m_spShieldShadow;         // +0x58
    NiPointer<NiAVObject> m_spLightShadow;          // +0x5C
    char m_pad60[4];
    NiNode* m_pOverlayRoot;            // +0x64: working name
    int m_iUnknown68;                  // +0x68
    bool m_bRefresh;                   // +0x6C: look for casters at the next update; working name
};
MW_ASSERT_OFFSET(ShadowManager, m_bUseRealtimeShadows, 0x0C);
MW_ASSERT_OFFSET(ShadowManager, m_spShieldShadow, 0x58);
MW_ASSERT_OFFSET(ShadowManager, m_pOverlayRoot, 0x64);
MW_ASSERT_OFFSET(ShadowManager, m_bRefresh, 0x6C);

#endif // GAME_SHADOW_MANAGER_H
