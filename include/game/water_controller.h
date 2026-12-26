// The water controller: water surface, ripples and splashes.
#ifndef GAME_WATER_CONTROLLER_H
#define GAME_WATER_CONTROLLER_H

#include <game/render_properties.h>
#include <ni/NiNode.h>

// The water drawn with a pixel shader. Working name.
class WaterShader {
public:
    ~WaterShader();   // 0x0065bdf0
};

class WaterController {
public:
    ~WaterController();   // 0x0051b880
    void CreateRipple(float fX, float fY, float fUnknown1, float fUnknown2, bool bUnknown);   // 0x0051c1e0
    void SetRipplesShown(int iShow);   // the sky hides it with 0
    // Called after lightning and when the player wakes up, among others. Working name.
    void MarkDirty();   // 0x0051e150
    // Moves the water to the central grid cell. Working name; the linker folded it with 0x0048a540.
    void SetCentralGrid(int iX, int iY);   // 0x0051ba20
    float GetUnderwaterFrequency() { return m_fUnderwaterFrequency; }

    // Working names.
    void AttachTo(NiNode* pParent);           // 0x0051bb10: the water's node
    void CreateRippleNode(NiNode* pParent);   // 0x0051d2f0
    void CreateWaterNode();                   // 0x0051d790

    // The names below follow MWSE.
    struct Ripple {
        ~Ripple() {}                           // 0x0051c4e0
        NiPointer<NiAVObject> m_spShape;       // +0x00
        NiPointer<NiRefObject> m_spAlphaController;   // +0x04: an NiTimeController
        bool m_bActive;                        // +0x08
    };
    void DeleteSurfaceTiles();                 // 0x0051e170: working name

    WaterShader* m_pShader;                    // +0x00
    bool m_bUsePixelShader;                    // +0x04: there are no ripple and splash nodes when set
    bool m_bWaterShown;                        // +0x05
    char* m_pcRippleTexturePath;               // +0x08
    NiPointer<NiRefObject> m_spFlipController;     // +0x0C: an NiFlipController
    NiPointer<TexturingProperty> m_spTexturing;    // +0x10
    NiPointer<AlphaProperty> m_spWaterAlpha;   // +0x14
    unsigned int m_uiSurfaceFrameCount;        // +0x18
    unsigned int m_uiRippleFrameCount;         // +0x1C
    char m_pad20[0x54 - 0x20];
    Ripple* m_pRipples;                        // +0x54: an array
    char m_pad58[0x60 - 0x58];
    float m_fUnderwaterFrequency;              // +0x60: what sounds are slowed to under water
    char m_pad64[0xB0 - 0x64];
    NiPointer<NiNode> m_spRippleNode;          // +0xB0
    NiPointer<NiNode> m_spWaterNode;           // +0xB4: at the height of the water
    NiPointer<NiAVObject>* m_pSurfaceTiles;    // +0xB8: m_uiSurfaceTileCount squared
    char* m_pcSurfaceTexturePath;              // +0xBC
    unsigned int m_uiSurfaceTileCount;         // +0xC0: along one side
    unsigned int m_uiTileTextureDivisor;       // +0xC4
};

float GetCurrentWaterLevel();                      // 0x0051d760: working name; the water level

#endif // GAME_WATER_CONTROLLER_H
