// The water controller: water surface, ripples and splashes.
#ifndef GAME_WATER_CONTROLLER_H
#define GAME_WATER_CONTROLLER_H

class WaterController {
public:
    void CreateRipple(float fX, float fY, float fUnknown1, float fUnknown2, bool bUnknown);   // 0x0051c1e0
    void SetRipplesShown(int iShow);   // the sky hides it with 0
    // Called after lightning and when the player wakes up, among others. Working name.
    void MarkDirty();   // 0x0051e150
    // Moves the water to the central grid cell. Working name; the linker folded it with 0x0048a540.
    void SetCentralGrid(int iX, int iY);   // 0x0051ba20
    float GetUnderwaterFrequency() { return m_fUnderwaterFrequency; }

    char m_pad00[0x60];
    float m_fUnderwaterFrequency;          // +0x60: what sounds are slowed to under water; working name
    char m_pad64[0xB4 - 0x64];
    // The water plane; only its height is known. Working name.
    struct WaterPlane {
        char m_pad00[0x6C];
        float m_fHeight;                   // +0x6C
    }* m_pPlane;                           // +0xB4
};

float GetCurrentWaterLevel();                      // 0x0051d760: working name; the water level

#endif // GAME_WATER_CONTROLLER_H
