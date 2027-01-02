// Setting up one field of the wave simulation of the pixel shader water: the
// shaders, the textures, the quad that covers a target and its matrices.
#include <game/debug.h>
#include <game/util.h>
#include <game/water_shader.h>

// From winerror.h, d3d8types.h and d3d8.h.
#define E_FAIL ((long)0x80004005)
#define FAILED(lResult) ((lResult) < 0)
#define D3DVSD_STREAM(iStream) (0x20000000 | (iStream))
#define D3DVSD_REG(iRegister, iType) (0x40000000 | ((iType) << 16) | (iRegister))
#define D3DVSD_END() 0xFFFFFFFF
enum {
    D3DVSDT_FLOAT2 = 1,
    D3DVSDT_FLOAT3 = 2,
    D3DCLEAR_TARGET = 1,
    D3DCLEAR_ZBUFFER = 2,
    D3DCLEAR_STENCIL = 4,
    D3DUSAGE_WRITEONLY = 8,
    D3DUSAGE_DYNAMIC = 0x200
};
enum { VERTEX_SHADER, PIXEL_SHADER };

// One corner of the quad.
struct QuadVertex {
    D3DXVector3 m_kPosition;
    D3DXVector2 m_kTexture;
};

inline long WaterSimulation::LoadVertexShader(const char* pcFile, std::vector<unsigned long>& vDeclaration,
                                              unsigned long* pulShader) {
    *pulShader = 0;
    return LoadShader(GetShaderPath(pcFile), vDeclaration.begin(), 0, VERTEX_SHADER, pulShader);
}

inline void WaterSimulation::LoadTextures() {
    ReleaseTextures();
    LoadTexture(&m_pFirstTexture, m_strTexture.c_str());
    LoadTexture(&m_pDropletTexture, "Droplet1.bmp");
}

long WaterSimulation::Initialize(Direct3DDevice* pDevice, NiRenderState* pRenderState, int iWidth, int iHeight,
                                 std::string strTexture) {   // 0x00650800
    Free();
    LogMessage("CA_Water3::Initialize(..)\n");
    if (!pDevice) {
        LogMessage("must supply a d3d device pointer!\n");
        return E_FAIL;
    }
    m_pDevice = pDevice;
    m_pDevice->AddRef();
    if (!pRenderState) {
        LogMessage("must supply an NI render state manager!\n");
        return E_FAIL;
    }
    m_pRenderState = pRenderState;
    m_strTexture = strTexture;
    m_kQueuedRipples.clear();
    m_kUnknown274.clear();
    m_bUnknownA4 = true;
    m_bUnknownA0 = true;
    m_bUnknownA1 = false;
    m_bUnknownA2 = true;
    m_bUnknownA8 = true;
    m_bUnknownA7 = true;
    m_bUnknownA5 = true;
    m_bUnknown240 = false;
    m_bUnknownA6 = true;
    m_iUnknown238 = 2;
    m_iUnknown248 = 0;
    m_fUnknown258 = 0.3f;
    m_iUnknown244 = 20;
    m_iUnknown1F8 = 0;
    m_iUnknown1FC = 0;
    m_fUnknown18 = 0.25f;
    m_fUnknown1C = 0.35f;
    m_iUnknownAC = 0;
    m_iUnknownB0 = 0;

    long lResult;
    std::vector<unsigned long> vDeclaration;
    vDeclaration.push_back(D3DVSD_STREAM(0));
    vDeclaration.push_back(D3DVSD_REG(0, D3DVSDT_FLOAT3));
    vDeclaration.push_back(D3DVSD_REG(1, D3DVSDT_FLOAT2));
    vDeclaration.push_back(D3DVSD_END());
    lResult = LoadVertexShader("TexCoord_4_Offset_A.vso", vDeclaration, &m_ulVertexShader);
    if (FAILED(lResult)) return lResult;
    lResult = LoadShader(GetShaderPath("EqualWeightCombine_PostMult_AR.pso"), 0, 0, PIXEL_SHADER, &m_ulCombineShader);
    if (FAILED(lResult)) {
        ReportWarning("Unable to load pixelshader file: EqualWeightCombine_PostMult_AR.pso");
        return lResult;
    }
    lResult = LoadShader(GetShaderPath("WaterAnimCalc_Step1.pso"), 0, 0, PIXEL_SHADER, &m_ulStep1Shader);
    if (FAILED(lResult)) {
        ReportWarning("Unable to load pixelshader file: WaterAnimCalc_Step1.pso");
        return lResult;
    }
    lResult = LoadShader(GetShaderPath("WaterAnimCalc_Step2.pso"), 0, 0, PIXEL_SHADER, &m_ulStep2Shader);
    if (FAILED(lResult)) {
        ReportWarning("Unable to load pixelshader file: WaterAnimCalc_Step2.pso");
        return lResult;
    }
    lResult = LoadShader(GetShaderPath("Create_FauxEMBMMap_SrcAlpha_Scale.pso"), 0, 0, PIXEL_SHADER, &m_ulBumpMapShader);
    if (FAILED(lResult)) {
        ReportWarning("Unable to load pixelshader file: Create_FauxEMBMMap_SrcAlpha_Scale.pso");
        return lResult;
    }

    m_pDevice->GetRenderTarget(&m_pScreenTarget);
    m_pDevice->GetDepthStencilSurface(&m_pScreenDepth);
    m_ulClearFlags = D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL;
    unsigned long ulClearColor = 0xFFAAAAAA;
    float fDepth = 1.0f;
    unsigned long ulStencil = 0;
    lResult = m_pDevice->Clear(0, 0, m_ulClearFlags, ulClearColor, fDepth, ulStencil);
    if (FAILED(lResult)) {
        m_ulClearFlags = D3DCLEAR_ZBUFFER;
        m_pDevice->Clear(0, 0, m_ulClearFlags, ulClearColor, fDepth, ulStencil);
    }
    unsigned long ulRegister = 30;
    unsigned long ulCount = 1;
    float afConstants[4] = { 0.0f, 0.5f, 1.0f, 2.0f };
    m_pDevice->SetVertexShaderConstant(ulRegister, afConstants, ulCount);

    LoadTextures();
    CreateTargets(iWidth, iHeight);

    int iVertices = 4;
    unsigned int uiSize = iVertices * sizeof(QuadVertex);
    unsigned long ulUsage = D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC;
    unsigned long ulFormat = 0;
    int ePool = 0;
    lResult = m_pDevice->CreateVertexBuffer(uiSize, ulUsage, ulFormat, ePool, &m_pQuad);
    if (FAILED(lResult)) return lResult;
    QuadVertex* pVertex;
    if (m_pQuad) {
        lResult = m_pQuad->Lock(0, uiSize, (unsigned char**)&pVertex, 0);
        if (FAILED(lResult)) {
            LogMessage("Couldn't lock buffer!");
            return lResult;
        }
        for (int i = 0; i < iVertices; i++) {
            pVertex->m_kPosition = D3DXVector3((i == 0 || i == 3) ? -1.0f : 1.0f, (i < 2) ? -1.0f : 1.0f, 0.0f);
            pVertex->m_kTexture = D3DXVector2((i == 0 || i == 3) ? 0.0f : 1.0f, (i < 2) ? 1.0f : 0.0f);
            pVertex++;
        }
        m_pQuad->Unlock();
    }

    m_iWidth = iWidth;
    m_iHeight = iHeight;
    SetTexelOffsets(iWidth, iHeight);
    m_iCurrent = 0;
    m_pCurrentTexture = m_apTextures[m_iCurrent];
    m_iUnknown2C0 = 1;
    m_iUnknown2B4 = 2;
    m_iUnknown2BC = 3;
    unsigned long ulGray = 0x80808080;
    Direct3DSurface* pNextTarget = m_apSurfaces[m_iUnknown2B4];
    m_pDevice->SetRenderTarget(pNextTarget, 0);
    lResult = m_pDevice->Clear(0, 0, D3DCLEAR_TARGET, ulGray, fDepth, ulStencil);
    Direct3DSurface* pCurrentTarget = m_apSurfaces[m_iCurrent];
    m_pDevice->SetRenderTarget(pCurrentTarget, 0);
    lResult = m_pDevice->Clear(0, 0, D3DCLEAR_TARGET, ulGray, fDepth, ulStencil);
    m_pDevice->SetRenderTarget(m_pScreenTarget, m_pScreenDepth);

    D3DXVector3 kEye(0.0f, 0.0f, -5.0f);
    D3DXVector3 kAt(0.0f, 0.0f, 0.0f);
    D3DXVector3 kUp(0.0f, 1.0f, 0.0f);
    float fWidth = 4.0f;
    float fHeight = 4.0f;
    float fNear = 0.2f;
    float fFar = 20.0f;
    float fScaleX = 2.0f;
    float fScaleY = 2.0f;
    float fScaleZ = 1.0f;
    D3DXMatrix kView;
    D3DXMatrix kProjection;
    D3DXMatrix kViewProjection;
    D3DXMatrix kWorld;
    D3DXMatrixLookAtLH(&kView, &kEye, &kAt, &kUp);
    D3DXMatrixOrthoLH(&kProjection, fWidth, fHeight, fNear, fFar);
    D3DXMatrixMultiply(&kViewProjection, &kView, &kProjection);
    D3DXMatrixScaling(&kWorld, fScaleX, fScaleY, fScaleZ);
    D3DXMatrixMultiply(&m_kWorldViewProjection, &kWorld, &kViewProjection);
    D3DXMatrixTranspose(&m_kWorldViewProjection, &m_kWorldViewProjection);
    m_kUnknown60 = m_kWorldViewProjection;
    return lResult;
}
