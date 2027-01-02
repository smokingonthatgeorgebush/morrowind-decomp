// The Direct3D 8 interfaces, as far as game code calls them. The method names
// are Direct3D's; the numbered ones are not used.
#ifndef GAME_D3D8_VIEW_H
#define GAME_D3D8_VIEW_H

#include <mw/common.h>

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

// What a device can do (D3DCAPS8). The versions hold the major number in the
// second byte and the minor in the first.
struct D3DCapabilities {
    int m_aiUnused00[37];
    unsigned int MaxTextureBlendStages;     // +0x94
    unsigned int MaxSimultaneousTextures;   // +0x98
    int m_aiUnused9C[10];
    unsigned int VertexShaderVersion;       // +0xC4
    int MaxVertexShaderConst;               // +0xC8
    unsigned int PixelShaderVersion;        // +0xCC
    float MaxPixelShaderValue;              // +0xD0
};
MW_ASSERT_SIZE(D3DCapabilities, 0xD4);

// A buffer of vertices on the card.
struct Direct3DVertexBuffer {
    D3D_UNUSED(00) D3D_UNUSED(04)
    virtual unsigned long __stdcall Release();                                                    // 0x08
    D3D_UNUSED(0C) D3D_UNUSED(10) D3D_UNUSED(14) D3D_UNUSED(18) D3D_UNUSED(1C) D3D_UNUSED(20) D3D_UNUSED(24) D3D_UNUSED(28)
    virtual long __stdcall Lock(unsigned int uiOffset, unsigned int uiSize, unsigned char** ppData, unsigned long ulFlags);   // 0x2C
    virtual long __stdcall Unlock();                                                              // 0x30
};

struct Direct3DDevice {
    D3D_UNUSED(00)
    virtual unsigned long __stdcall AddRef();                                                     // 0x04
    virtual unsigned long __stdcall Release();                                                    // 0x08
    D3D_UNUSED(0C) D3D_UNUSED(10) D3D_UNUSED(14) D3D_UNUSED(18)
    virtual long __stdcall GetDeviceCaps(D3DCapabilities* pCaps);                                 // 0x1C
    D3D_UNUSED(20) D3D_UNUSED(24) D3D_UNUSED(28) D3D_UNUSED(2C) D3D_UNUSED(30) D3D_UNUSED(34)
    D3D_UNUSED(38) D3D_UNUSED(3C) D3D_UNUSED(40) D3D_UNUSED(44) D3D_UNUSED(48) D3D_UNUSED(4C) D3D_UNUSED(50)
    D3D_UNUSED(54) D3D_UNUSED(58)
    virtual long __stdcall CreateVertexBuffer(unsigned int uiSize, unsigned long ulUsage, unsigned long ulFormat, int ePool,
                                              Direct3DVertexBuffer** ppBuffer);                   // 0x5C
    D3D_UNUSED(60) D3D_UNUSED(64) D3D_UNUSED(68)
    virtual long __stdcall CreateImageSurface(unsigned int uiWidth, unsigned int uiHeight, int iFormat, Direct3DSurface** ppSurface);   // 0x6C
    virtual long __stdcall CopyRects(Direct3DSurface* pSource, const void* pRects, unsigned int uiRects, Direct3DSurface* pTarget,
                                     const void* pPoints);                                        // 0x70
    D3D_UNUSED(74) D3D_UNUSED(78)
    virtual long __stdcall SetRenderTarget(Direct3DSurface* pTarget, Direct3DSurface* pDepth);    // 0x7C
    virtual long __stdcall GetRenderTarget(Direct3DSurface** ppTarget);                           // 0x80
    virtual long __stdcall GetDepthStencilSurface(Direct3DSurface** ppDepth);                     // 0x84
    D3D_UNUSED(88) D3D_UNUSED(8C)
    virtual long __stdcall Clear(unsigned long ulCount, const void* pRects, unsigned long ulFlags, unsigned long ulColor,
                                 float fDepth, unsigned long ulStencil);                          // 0x90
    D3D_UNUSED(94) D3D_UNUSED(98) D3D_UNUSED(9C) D3D_UNUSED(A0) D3D_UNUSED(A4) D3D_UNUSED(A8) D3D_UNUSED(AC) D3D_UNUSED(B0) D3D_UNUSED(B4) D3D_UNUSED(B8) D3D_UNUSED(BC) D3D_UNUSED(C0) D3D_UNUSED(C4) D3D_UNUSED(C8) D3D_UNUSED(CC) D3D_UNUSED(D0) D3D_UNUSED(D4) D3D_UNUSED(D8) D3D_UNUSED(DC) D3D_UNUSED(E0) D3D_UNUSED(E4) D3D_UNUSED(E8) D3D_UNUSED(EC) D3D_UNUSED(F0) D3D_UNUSED(F4) D3D_UNUSED(F8) D3D_UNUSED(FC) D3D_UNUSED(100) D3D_UNUSED(104) D3D_UNUSED(108) D3D_UNUSED(10C) D3D_UNUSED(110) D3D_UNUSED(114) D3D_UNUSED(118) D3D_UNUSED(11C) D3D_UNUSED(120)
    virtual long __stdcall DrawIndexedPrimitiveUP(int ePrimitiveType, unsigned int uiMinVertex, unsigned int uiVertices,
                                                  unsigned int uiPrimitives, const void* pIndices, int eIndexFormat,
                                                  const void* pVertices, unsigned int uiStride);   // 0x124
    D3D_UNUSED(128) D3D_UNUSED(12C) D3D_UNUSED(130) D3D_UNUSED(134)
    virtual long __stdcall DeleteVertexShader(unsigned long ulShader);                            // 0x138
    virtual long __stdcall SetVertexShaderConstant(unsigned long ulRegister, const void* pData, unsigned long ulCount);   // 0x13C
};

#undef D3D_UNUSED

// NiDX8Renderer, as far as its device.
struct DX8RendererView {
    char m_pad00[0x24];
    Direct3DDevice* m_pDevice;       // +0x24
};

#endif // GAME_D3D8_VIEW_H
