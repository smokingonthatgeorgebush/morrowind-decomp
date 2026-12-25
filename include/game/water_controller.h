// The water controller: water surface, ripples and splashes.
#ifndef GAME_WATER_CONTROLLER_H
#define GAME_WATER_CONTROLLER_H

#include <game/render_properties.h>
#include <ni/NiNode.h>

class WaterController {
public:
    void CreateRipple(float fX, float fY, float fUnknown1, float fUnknown2, bool bUnknown);   // 0x0051c1e0
    void SetRipplesShown(int iShow);   // the sky hides it with 0
    // Called after lightning and when the player wakes up, among others. Working name.
    void MarkDirty();   // 0x0051e150
    // Moves the water to the central grid cell. Working name; the linker folded it with 0x0048a540.
    void SetCentralGrid(int iX, int iY);   // 0x0051ba20
    float GetUnderwaterFrequency() { return m_fUnderwaterFrequency; }

    // Working names.
    void CreateRippleNode(NiNode* pParent);   // 0x0051d2f0
    void CreateWaterNode();                   // 0x0051d790

    int m_iUnknown00;                      // +0x00
    bool m_bUnknown04;                     // +0x04: there are no ripple and splash nodes when set
    char m_pad05[0x14 - 5];
    NiPointer<AlphaProperty> m_spWaterAlpha;   // +0x14
    char m_pad18[0x60 - 0x18];
    float m_fUnderwaterFrequency;          // +0x60: what sounds are slowed to under water; working name
    char m_pad64[0xB0 - 0x64];
    NiPointer<NiNode> m_spRippleNode;      // +0xB0
    NiPointer<NiNode> m_spWaterNode;       // +0xB4: at the height of the water
};

float GetCurrentWaterLevel();                      // 0x0051d760: working name; the water level

#endif // GAME_WATER_CONTROLLER_H
