// The parts of a sky mesh the weather controller rewrites every frame
// (working names; NetImmerse's own declarations do not cover them yet).
#ifndef GAME_SKY_SHAPE_H
#define GAME_SKY_SHAPE_H

// A vertex colour packed into four bytes.
class SkyVertexColor {
public:
    void SetRed(float fRed);                       // 0x006eced0: working name
    void SetGreen(float fGreen);                   // 0x006ecf20: working name
    void SetBlue(float fBlue);                     // 0x006ecf60: working name
    void SetAlpha(float fAlpha);                   // 0x006ecfa0: working name
    SkyVertexColor() {}
    SkyVertexColor(unsigned int uiColor) { m_uiColor = uiColor; }
    // As parts of 1. The locals keep callers from folding the scale into
    // their own multiplications.
    float GetRed() const { float f = (int)((m_uiColor >> 16) & 0xFF) * (1.0f / 255.0f); return f; }
    float GetGreen() const { float f = (int)((m_uiColor >> 8) & 0xFF) * (1.0f / 255.0f); return f; }
    float GetBlue() const { float f = (int)GetBlueByte() * (1.0f / 255.0f); return f; }
    float GetAlpha() const { float f = (int)(m_uiColor >> 24) * (1.0f / 255.0f); return f; }
    unsigned char GetBlueByte() const { return (unsigned char)m_uiColor; }

    unsigned int m_uiColor;                        // +0x00
};

struct SkyTextureCoords {
    float u;
    float v;
};

struct SkyShapeData {
    char m_pad00[0x8];
    unsigned short m_usVertices;                   // +0x08
    char m_pad0A[0x24 - 0xA];
    SkyVertexColor* m_pColors;                     // +0x24
    SkyTextureCoords* m_pTextureCoords;            // +0x28
    char m_pad2C[0x30 - 0x2C];
    unsigned short m_usRevision;                   // +0x30: never 0

    void MarkAsChanged() {
        ++m_usRevision;
        if (!m_usRevision) m_usRevision = 1;
    }
};

class SkyShape {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();                         // 0x3C: called after the colours change

    char m_pad04[0x98 - 0x4];
    SkyShapeData* m_pData;                         // +0x98
};

#endif // GAME_SKY_SHAPE_H
