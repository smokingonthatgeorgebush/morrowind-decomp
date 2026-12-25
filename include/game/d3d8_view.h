// The Direct3D 8 interfaces, as far as game code calls them. The method names
// are Direct3D's; the numbered ones are not used.
#ifndef GAME_D3D8_VIEW_H
#define GAME_D3D8_VIEW_H

#define D3D_UNUSED(n) virtual long __stdcall Unused##n();

struct D3DLockedRect {
    int Pitch;                       // +0x00: bytes from one row to the next
    unsigned char* pBits;            // +0x04
};

struct Direct3DSurface {
    D3D_UNUSED(00) D3D_UNUSED(04)
    virtual unsigned long __stdcall Release();                                                    // 0x08
    D3D_UNUSED(0C) D3D_UNUSED(10) D3D_UNUSED(14) D3D_UNUSED(18) D3D_UNUSED(1C) D3D_UNUSED(20)
    virtual long __stdcall LockRect(D3DLockedRect* pLocked, const void* pRect, unsigned int uiFlags);   // 0x24
    virtual long __stdcall UnlockRect();                                                          // 0x28
};

struct D3DSurfaceDescription {
    int Format;                      // +0x00: the rest is not used
    int m_aiUnused04[7];
};

struct Direct3DTexture {
    D3D_UNUSED(00) D3D_UNUSED(04) D3D_UNUSED(08) D3D_UNUSED(0C) D3D_UNUSED(10) D3D_UNUSED(14) D3D_UNUSED(18)
    D3D_UNUSED(1C) D3D_UNUSED(20) D3D_UNUSED(24) D3D_UNUSED(28) D3D_UNUSED(2C) D3D_UNUSED(30) D3D_UNUSED(34)
    virtual long __stdcall GetLevelDesc(unsigned int uiLevel, D3DSurfaceDescription* pDescription);   // 0x38
    virtual long __stdcall GetSurfaceLevel(unsigned int uiLevel, Direct3DSurface** ppSurface);     // 0x3C
};

struct Direct3DDevice {
    D3D_UNUSED(00) D3D_UNUSED(04) D3D_UNUSED(08) D3D_UNUSED(0C) D3D_UNUSED(10) D3D_UNUSED(14) D3D_UNUSED(18)
    D3D_UNUSED(1C) D3D_UNUSED(20) D3D_UNUSED(24) D3D_UNUSED(28) D3D_UNUSED(2C) D3D_UNUSED(30) D3D_UNUSED(34)
    D3D_UNUSED(38) D3D_UNUSED(3C) D3D_UNUSED(40) D3D_UNUSED(44) D3D_UNUSED(48) D3D_UNUSED(4C) D3D_UNUSED(50)
    D3D_UNUSED(54) D3D_UNUSED(58) D3D_UNUSED(5C) D3D_UNUSED(60) D3D_UNUSED(64) D3D_UNUSED(68)
    virtual long __stdcall CreateImageSurface(unsigned int uiWidth, unsigned int uiHeight, int iFormat, Direct3DSurface** ppSurface);   // 0x6C
    virtual long __stdcall CopyRects(Direct3DSurface* pSource, const void* pRects, unsigned int uiRects, Direct3DSurface* pTarget,
                                     const void* pPoints);                                        // 0x70
};

#undef D3D_UNUSED

// NiDX8Renderer, as far as its device.
struct DX8RendererView {
    char m_pad00[0x24];
    Direct3DDevice* m_pDevice;       // +0x24
};

#endif // GAME_D3D8_VIEW_H
