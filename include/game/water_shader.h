// The parts of the pixel shader water (TES3WaterNVLake): the render window,
// the coupled simulation and its grids. The names are working names.
#ifndef GAME_WATER_SHADER_H
#define GAME_WATER_SHADER_H

#include <stddef.h>
#include <string>
#include <vector>
#include <game/d3d8_view.h>
#include <game/d3dx_math.h>
#include <game/water_controller.h>
#include <ni/NiClasses.h>

void __cdecl LogMessage(const char* pcFormat, ...);      // 0x00657d80: working name
void* __cdecl AllocateAligned(unsigned int uiAlignment, unsigned int uiSize, const char* pcFile, int iLine);   // 0x00694550
void __cdecl FreeCoupler(void* pBlock);                  // 0x006945f0: working name

// A thing with three methods ahead of its deleting destructor.
class WaterResource {
public:
    virtual void Unknown00();
    virtual void Unknown04();
    virtual void Unknown08();
    virtual ~WaterResource();
};

struct WaterRippleSample {
    WaterRippleSample(float fX, float fY, float fSize) : m_fX(fX), m_fY(fY), m_fSize(fSize) {}

    float m_fX;
    float m_fY;
    float m_fSize;
};
MW_ASSERT_SIZE(WaterRippleSample, 0xC);

// One field of the wave simulation, drawn into a texture.
class WaterSimulation {
public:
    // Working names. The size is in cells; strTexture is the file with the first state.
    virtual long Initialize(Direct3DDevice* pDevice, NiRenderState* pRenderState, int iWidth, int iHeight,
                            std::string strTexture);     // slot 0x00: 0x00650800
    virtual void Free();                                 // slot 0x04: 0x00651320
    virtual void Unknown08();
    virtual void Refresh();                              // slot 0x0C
    virtual void Unknown10();
    virtual long LoadShader(const std::string& strPath, const unsigned long* pulDeclaration, unsigned long ulUsage,
                            int eType, unsigned long* pulShader);   // slot 0x14: 0x00650680

    ~WaterSimulation();                                  // 0x0064ffe0
    void operator delete(void* pBlock) { FreeCoupler(pBlock); }

    void Apply();                                        // 0x006521d0
    void QueueRipple(float fX, float fY, float fSize);    // 0x006523a0
    void SetParameter(float fValue);                       // 0x00652180
    void SetSimulationMode(int iMode);                     // 0x00653bd0
    int GetCurrent();                                    // 0x00653490
    void SetPair(int iFirst, int iSecond);               // 0x00652160
    // Working names.
    std::string GetShaderPath(const std::string& strFile);   // 0x00650520
    void LoadTexture(Direct3DTexture** ppTexture, std::string strFile);   // 0x006500c0
    void ReleaseTextures();                              // 0x00650360: the two that were loaded
    void CreateTargets(int iWidth, int iHeight);         // 0x00651510
    void SetTexelOffsets(int iWidth, int iHeight);       // 0x006536e0
    long LoadVertexShader(const char* pcFile, std::vector<unsigned long>& vDeclaration, unsigned long* pulShader);
    void LoadTextures();

    char m_pad04[0x0C - 4];
    int m_iWidth;                                        // +0x0C
    int m_iHeight;                                       // +0x10
    float m_fUnknown14;                                  // +0x14
    float m_fUnknown18;                                  // +0x18
    float m_fUnknown1C;                                  // +0x1C
    D3DXMatrix m_kWorldViewProjection;                   // +0x20
    D3DXMatrix m_kUnknown60;                             // +0x60
    bool m_bUnknownA0;                                   // +0xA0
    bool m_bUnknownA1;                                   // +0xA1
    bool m_bUnknownA2;                                   // +0xA2
    bool m_bUnknownA3;                                   // +0xA3
    bool m_bUnknownA4;                                   // +0xA4
    bool m_bUnknownA5;                                   // +0xA5
    bool m_bUnknownA6;                                   // +0xA6
    bool m_bUnknownA7;                                   // +0xA7
    bool m_bUnknownA8;                                   // +0xA8
    int m_iUnknownAC;                                    // +0xAC
    int m_iUnknownB0;                                    // +0xB0
    char m_padB4[0x1F4 - 0xB4];
    unsigned long m_ulClearFlags;                        // +0x1F4
    int m_iUnknown1F8;                                   // +0x1F8
    int m_iUnknown1FC;                                   // +0x1FC
    std::string m_strTexture;                            // +0x200
    NiRenderState* m_pRenderState;                       // +0x210
    Direct3DDevice* m_pDevice;                           // +0x214
    char m_pad218[0x21C - 0x218];
    Direct3DTexture* m_pDropletTexture;                  // +0x21C
    Direct3DTexture* m_pFirstTexture;                    // +0x220
    unsigned long m_ulVertexShader;                      // +0x224
    unsigned long m_ulCombineShader;                     // +0x228
    unsigned long m_ulStep1Shader;                       // +0x22C
    unsigned long m_ulStep2Shader;                       // +0x230
    unsigned long m_ulBumpMapShader;                     // +0x234
    int m_iUnknown238;                                   // +0x238
    int m_iSimulationMode;                                 // +0x23C
    bool m_bUnknown240;                                  // +0x240
    int m_iUnknown244;                                   // +0x244
    int m_iUnknown248;                                   // +0x248
    float m_fUnknown24C;                                 // +0x24C
    float m_fUnknown250;                                 // +0x250
    float m_fParameter;                                  // +0x254
    float m_fUnknown258;                                 // +0x258
    float m_fUnknown25C;                                 // +0x25C
    float m_fUnknown260;                                 // +0x260
    std::vector<WaterRippleSample> m_kQueuedRipples;      // +0x264
    std::vector<WaterRippleSample> m_kUnknown274;        // +0x274
    Direct3DVertexBuffer* m_pQuad;                       // +0x284
    Direct3DSurface* m_pScreenTarget;                    // +0x288: what was drawn to before
    Direct3DSurface* m_pScreenDepth;                     // +0x28C
    Direct3DTexture* m_apTextures[4];                    // +0x290
    Direct3DSurface* m_apSurfaces[4];                    // +0x2A0
    Direct3DTexture* m_pCurrentTexture;                  // +0x2B0
    int m_iUnknown2B4;                                   // +0x2B4: indices of the four
    int m_iCurrent;                                      // +0x2B8
    int m_iUnknown2BC;                                   // +0x2BC
    int m_iUnknown2C0;                                   // +0x2C0
};
MW_ASSERT_OFFSET(WaterSimulation, m_ulClearFlags, 0x1F4);
MW_ASSERT_OFFSET(WaterSimulation, m_kQueuedRipples, 0x264);
MW_ASSERT_OFFSET(WaterSimulation, m_iUnknown2C0, 0x2C0);

// The object that runs the simulation on the card. Named by the string its
// destructor logs.
class WaterCoupler {
public:
    void operator delete(void* pBlock) { FreeCoupler(pBlock); }
    virtual ~WaterCoupler();                             // 0x0065f7e0: its deleting form
    WaterCoupler();                                      // 0x0065f7a0
    long ReleaseParts();                                 // 0x0065f820: working name
    void ReleaseTextures();                              // 0x006602c0: working name

    Direct3DDevice* m_pDevice;                           // +0x04
    WaterSimulation* m_pHeightSimulation;                // +0x08
    WaterSimulation* m_pNormalSimulation;                // +0x0C
    char m_pad10[0x38 - 0x10];
    WaterResource* m_pUnknown38;                         // +0x38
    unsigned long m_ulVertexShader;                      // +0x3C
    unsigned long m_ulTilingShader;                      // +0x40
    char m_pad44[0xD4 - 0x44];
    WaterResource* m_apTextures[4];                      // +0xD4
    int m_iUnknownE4;                                    // +0xE4
};

// The same object as the renderer's water sees it.
class WaterCouplerInit {
public:
    WaterCouplerInit();   // 0x0065f7a0
    static void* operator new(size_t uiSize, const char* pcFile, int iLine) {
        return AllocateAligned(16, uiSize, pcFile, iLine);
    }
    static void operator delete(void* pBlock, const char*, int) {
        FreeCoupler(pBlock);
    }

    virtual void Initialize(Direct3DDevice* pDevice, NiRenderState* pRenderState, WaterCouplerGrid* pGrid);
    virtual void Unknown04();
    virtual void Step();                                 // one step of the simulation

    void Rebuild();                                      // 0x0065fe40

    char m_pad04[0x20 - 4];
    float m_fTileStepX;                                  // +0x20
    float m_fTileStepY;                                  // +0x24
    char m_pad28[0xE8 - 0x28];
};
MW_ASSERT_SIZE(WaterCouplerInit, 0xE8);

// A grid of the water surface, drawn from memory.
struct WaterGridMesh {
    void Draw(Direct3DDevice* pDevice);                  // 0x0065a090

    char m_pad00[8];
    const void* m_pVertices;                             // +0x08
    unsigned short m_usVertexCount;                      // +0x0C
    const void* m_pIndices;                              // +0x10
    unsigned short m_usIndexCount;                       // +0x14
    int m_ePrimitiveType;                                // +0x18
};

// The textures a simulation holds.
class WaterSimulationTextures {
public:
    NiPointer<NiRefObject> Get(int iIndex);              // 0x00650520
};

// A texture that is filled from a simulation.
class WaterSimulationPass {
public:
    NiPointer<NiRefObject> GetTexture(int iIndex);       // 0x00660900
    long Update();                                       // 0x00660930
    void Prepare();                                      // 0x00660ae0
    void SetSource(int iSource);                         // 0x00660c60

    char m_pad00[8];
    WaterSimulation* m_pSource;                          // +0x08
    WaterSimulation* m_pTarget;                          // +0x0C
    char m_pad10[0x84 - 0x10];
    int m_iFirst;                                        // +0x84
    int m_iSecond;                                       // +0x88
};

// What the render window is handed to draw.
class WaterGeometryState {
public:
    void SetEnabled(int iEnabled);                       // 0x00414cf0
};
struct WaterGeometryView {
    char m_pad00[0x18];
    WaterGeometryState* m_pState;                        // +0x18
};

class WaterInputState {
public:
    void Apply(int iArg);                                // 0x006ac9c0
};

class WaterShaderRenderWindow : public NiRefObject {
public:
    WaterShaderRenderWindow(NiRenderer* pRenderer, WaterController* pWater);   // 0x00654420

    // The three arguments that are used keep their places; the rest are not.
    long Prepare(int, int, int, int, int, int, int iArg7, int);                                   // 0x006544f0
    long Render(int iArg1, int iArg2, int, int, int, int, int iArg7, int);                        // 0x00654540
    long RenderGeometry(WaterGeometryView* pGeometry, int iArg2, int, int, int, int, int, int);   // 0x006545a0

    char m_pad08[0x2C18 - 0x08];
    WaterController* m_pWater;                           // +0x2C18
    WaterInputState* m_pInputState;                      // +0x2C1C
    Direct3DDevice* m_pDevice;                           // +0x2C20
};
MW_ASSERT_SIZE(WaterShaderRenderWindow, 0x2C24);

// The mesh the water is drawn with, as far as asking it for a count.
struct WaterMeshCounter {
    virtual void Unknown00();
    virtual void Unknown04();
    virtual void Unknown08();
    virtual void Unknown0C();
    virtual void Unknown10();
    virtual void Unknown14();
    virtual int GetCount();                              // slot 0x18
};
struct WaterMeshData {
    char m_pad00[0x20];
    WaterMeshCounter* m_pCounter;                        // +0x20
};
struct WaterMeshRef {
    int GetCount();                                      // 0x006567a0

    WaterMeshData* m_pData;                              // +0x00
};

#endif // GAME_WATER_SHADER_H
