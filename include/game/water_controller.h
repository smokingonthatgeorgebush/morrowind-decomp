// The water controller: water surface, ripples and splashes.
#ifndef GAME_WATER_CONTROLLER_H
#define GAME_WATER_CONTROLLER_H

class WaterController {
public:
    void CreateRipple(float fX, float fY, float fUnknown1, float fUnknown2, bool bUnknown);   // 0x0051c1e0
    void SetRipplesShown(int iShow);   // the sky hides it with 0
    void OnPlayerWakeUp();   // called when the player wakes up
    // Moves the water to the central grid cell. Working name; the linker folded it with 0x0048a540.
    void SetCentralGrid(int iX, int iY);   // 0x0051ba20
};

float GetCurrentWaterLevel();                      // 0x0051d760: working name; the water level

#endif // GAME_WATER_CONTROLLER_H
