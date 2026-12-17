// The cached Direct3D 8 device state setters and a few neighbouring device
// helpers. Only the device methods used here are named; the class and member
// names are working names.

struct D3DDevice;
struct D3DDeviceVtbl {
    void* m_apSlots00[15];
    long (__stdcall* Present)(D3DDevice*, const void*, const void*, void*, const void*);   // 0x3C
    void* m_apSlots40[18];
    long (__stdcall* BeginScene)(D3DDevice*);                                              // 0x88
    long (__stdcall* EndScene)(D3DDevice*);                                                // 0x8C
    long (__stdcall* Clear)(D3DDevice*, unsigned long, const void*, unsigned long,
                            unsigned long, float, unsigned long);                          // 0x90
    void* m_apSlots94[13];
    long (__stdcall* SetRenderState)(D3DDevice*, int, unsigned long);                      // 0xC8
    void* m_apSlotsCC[10];
    long (__stdcall* SetTexture)(D3DDevice*, int, void*);                                  // 0xF4
    void* m_apSlotsF8[1];
    long (__stdcall* SetTextureStageState)(D3DDevice*, int, int, unsigned long);           // 0xFC
    void* m_apSlots100[24];
    long (__stdcall* SetPixelShader)(D3DDevice*, unsigned long);                           // 0x160
};
struct D3DDevice { D3DDeviceVtbl* m_pVtbl; };

struct CachedState {
    unsigned long m_uiCurrent;
    unsigned long m_uiPrevious;
};

class RenderStateCache {
public:
    void SetRenderState(int eState, unsigned long uiValue, bool bSave);                    // 0x0065ed60
    void SetPixelShader(unsigned long uiShader, bool bSave);                               // 0x0065eda0
    void SetTextureStageState(int iStage, int eType, unsigned long uiValue, bool bSave);   // 0x0065ede0
    void RestoreTextureStageState(int iStage, int eType);                                  // 0x0065ee30
    void SetTexture(int iStage, void* pTexture);                                           // 0x0065ee80

    void* m_pVtbl;                              // +0x00
    int m_iField04;
    D3DDevice* m_pDevice;                       // +0x08
    char m_pad0C[0x1EC];
    CachedState m_akRenderStates[256];          // +0x1F8
    CachedState m_kPixelShader;                 // +0x9F8
    char m_padA00[8];
    CachedState m_akStageStates[8][32];         // +0xA08
    void* m_apTextures[8];                      // +0x1208
};

// NOT MATCHING YET (0x0065ed60): the new value and the cached one are loaded in the
// opposite order. Tried a local copy, a reference, a pointer, both operand
// orders and an early return.
void RenderStateCache::SetRenderState(int eState, unsigned long uiValue, bool bSave) {
    if (uiValue != m_akRenderStates[eState].m_uiCurrent) {
        if (bSave) m_akRenderStates[eState].m_uiPrevious = m_akRenderStates[eState].m_uiCurrent;
        m_akRenderStates[eState].m_uiCurrent = uiValue;
        m_pDevice->m_pVtbl->SetRenderState(m_pDevice, eState, uiValue);
    }
}

// NOT MATCHING YET (0x0065eda0): the new value and the cached one are loaded in the
// opposite order. Tried a local copy, a reference, a pointer, both operand
// orders and an early return.
void RenderStateCache::SetPixelShader(unsigned long uiShader, bool bSave) {
    if (uiShader != m_kPixelShader.m_uiCurrent) {
        if (bSave) m_kPixelShader.m_uiPrevious = m_kPixelShader.m_uiCurrent;
        m_kPixelShader.m_uiCurrent = uiShader;
        m_pDevice->m_pVtbl->SetPixelShader(m_pDevice, uiShader);
    }
}

// NOT MATCHING YET (0x0065ede0): the new value and the cached one are loaded in the
// opposite order. Tried a local copy, a reference, a pointer, both operand
// orders and an early return.
void RenderStateCache::SetTextureStageState(int iStage, int eType, unsigned long uiValue, bool bSave) {
    if (uiValue != m_akStageStates[iStage][eType].m_uiCurrent) {
        if (bSave) m_akStageStates[iStage][eType].m_uiPrevious = m_akStageStates[iStage][eType].m_uiCurrent;
        m_akStageStates[iStage][eType].m_uiCurrent = uiValue;
        m_pDevice->m_pVtbl->SetTextureStageState(m_pDevice, iStage, eType, uiValue);
    }
}

void RenderStateCache::RestoreTextureStageState(int iStage, int eType) {
    unsigned long uiPrevious = m_akStageStates[iStage][eType].m_uiPrevious;
    if (uiPrevious != 0x7FFFFFFF && m_akStageStates[iStage][eType].m_uiCurrent != uiPrevious) {
        m_akStageStates[iStage][eType].m_uiCurrent = uiPrevious;
        m_pDevice->m_pVtbl->SetTextureStageState(m_pDevice, iStage, eType, uiPrevious);
    }
}

void RenderStateCache::SetTexture(int iStage, void* pTexture) {
    if (m_apTextures[iStage] != pTexture) {
        m_apTextures[iStage] = pTexture;
        m_pDevice->m_pVtbl->SetTexture(m_pDevice, iStage, pTexture);
    }
}

void ClearDepthAndBeginScene(D3DDevice* pDevice) {   // 0x0064f550
    if (pDevice) {
        pDevice->m_pVtbl->Clear(pDevice, 0, 0, 1, 0, 1.0f, 0);
        pDevice->m_pVtbl->BeginScene(pDevice);
    }
}

void EndSceneAndPresent(D3DDevice* pDevice) {        // 0x0064f580
    if (pDevice) {
        pDevice->m_pVtbl->EndScene(pDevice);
        pDevice->m_pVtbl->Present(pDevice, 0, 0, 0, 0);
    }
}
