// NiScreenPolygon: a flat picture drawn over what a camera shows, and the
// camera's side of it. include/ni does not declare these yet.
#ifndef GAME_SCREEN_POLYGON_H
#define GAME_SCREEN_POLYGON_H

#include <game/property_state.h>
#include <game/util.h>
#include <ni/NiCamera.h>
#include <ni/NiPoint3.h>

// Texture coordinates.
struct TexturePoint {
    float m_fU;
    float m_fV;
};

// A colour in four bytes, given as parts of 1 (NiPackedColor).
struct PackedColor {
    PackedColor(float fRed = 0.0f, float fGreen = 0.0f, float fBlue = 0.0f, float fAlpha = 0.0f) {   // 0x00405760 out of line
        m_uiColor = (((((FloatToInt(fAlpha * 255.0f) << 8) | FloatToInt(fRed * 255.0f)) << 8) |
                      FloatToInt(fGreen * 255.0f)) << 8) | FloatToInt(fBlue * 255.0f);
    }

    unsigned int m_uiColor;
};

class ScreenPolygon : public NiRefObject {
public:
    // Copies the arrays. Positions are parts of the screen.
    ScreenPolygon(unsigned short usVertices, const NiPoint3* pVertices, const TexturePoint* pTexture,
                  const PackedColor* pColors);             // 0x006cb320

    PropertyState* GetPropertyState() { return m_spPropertyState; }
    void SetProperty(NiProperty* pProperty) { GetPropertyState()->SetProperty(pProperty); }

    NiPointer<PropertyState> m_spPropertyState;            // +0x08
    unsigned short m_usVertices;                           // +0x0C
    NiPoint3* m_pVertices;                                 // +0x10
    TexturePoint* m_pTexture;                              // +0x14
    PackedColor* m_pColors;                                // +0x18
};
MW_ASSERT_SIZE(ScreenPolygon, 0x1C);

// NiTArray's smart pointers, with the array's own assignment.
struct ScreenPolygonPointer : public NiPointer<ScreenPolygon> {
    ScreenPolygonPointer(ScreenPolygon* pPolygon = 0) : NiPointer<ScreenPolygon>(pPolygon) {}
    ScreenPolygonPointer& operator=(const ScreenPolygonPointer& spOther);   // 0x00490bf0 (folded)
    bool operator==(const ScreenPolygonPointer& spOther) const { return m_pObject == spOther.m_pObject; }
};

struct ScreenPolygonArray {
    int SetAtGrow(unsigned int uiIndex, const ScreenPolygonPointer& spPolygon);   // 0x00459e00 (folded)
    // In the first free slot.
    void AddFirstEmpty(ScreenPolygon* pPolygon) {
        ScreenPolygonPointer spPolygon(pPolygon);
        if (spPolygon == ScreenPolygonPointer(0)) return;
        for (unsigned int i = 0; i < m_uiSize; i++) {
            if (m_pspPolygons[i] == ScreenPolygonPointer(0)) {
                m_pspPolygons[i] = spPolygon;
                m_uiCount++;
                return;
            }
        }
        SetAtGrow(m_uiSize, spPolygon);
    }

    void* m_pVTable;                                       // +0x00
    ScreenPolygonPointer* m_pspPolygons;                   // +0x04
    unsigned int m_uiMaxSize;                              // +0x08
    unsigned int m_uiSize;                                 // +0x0C
    unsigned int m_uiCount;                                // +0x10
};

// Cast an NiCamera to this.
class DrawingCamera {
public:
    enum { CLEAR_ALL = 7 };                                // back buffer, z-buffer and stencil

    void Clear(int iMode);                                 // 0x006cc780
    void Click(bool bUnknown);                             // 0x006cc7b0: draws the scene (NiCamera::Click)
    void RemoveScreenPolygon(ScreenPolygon* pPolygon);     // 0x006cdbe0

    char m_pad000[0x12C];
    ScreenPolygonArray m_kScreenPolygons;                  // +0x12C
};

#endif // GAME_SCREEN_POLYGON_H
