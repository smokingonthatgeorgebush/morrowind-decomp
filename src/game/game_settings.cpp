// TES3::Game: the video settings, kept in the registry.
#include <string.h>
#include <windows.h>
#include <game/game.h>

Game::Game() {
    m_pcRegistryKey = 0;
    m_iScreenWidth = 1024;
    m_iScreenHeight = 768;
    m_iScreenDepth = 32;
    m_uiBackbuffers = 1;
    m_uiMultisamples = 0;
    m_bFullscreen = true;
    m_bStencil = true;
    m_bMipmap = true;
    m_bHardware = true;
    m_bMultipass = false;
    m_bNonMaskableMultisample = false;
    m_uiVertexProcessing = 0;
    m_uiSwapEffect = 1;
    m_uiRefreshRate = 0;
    m_uiAdapter = 0;
    m_uiMipmapSkipLevel = 0;
    m_uiPresentationInterval = 0;
    m_fGamma = g_fDefaultGamma;
    g_iDAT_007de780 = 1;
}

Game::~Game() {
    if (m_pcRegistryKey) delete m_pcRegistryKey;
}

void Game::SetRegistryKey(const char* pcKey) {
    if (m_pcRegistryKey) delete m_pcRegistryKey;
    m_pcRegistryKey = new char[strlen(pcKey) + 1];
    strcpy(m_pcRegistryKey, pcKey);
}

void Game::SetBackbuffers(unsigned int uiCount) {
    if (uiCount < 4) m_uiBackbuffers = uiCount;
}

void Game::SetMultisamples(unsigned int uiCount) {
    if (uiCount < 17 && uiCount != 1) m_uiMultisamples = uiCount;
}

void Game::SetGamma(float fGamma) {
    m_fGamma = fGamma;
    if (fGamma < 0.0f) m_fGamma = 0.0f;
    else if (fGamma > 2.0f) m_fGamma = 2.0f;
}

// A value that cannot be read gets its default and makes the result false.
bool Game::ReadSettings() {
    if (!m_pcRegistryKey) return false;
    bool bOk = true;
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, m_pcRegistryKey, 0, KEY_QUERY_VALUE, &hKey)) return false;
    DWORD dwSize = 4;
    if (RegQueryValueExA(hKey, "Screen Width", 0, 0, (BYTE*)&m_iScreenWidth, &dwSize)) {
        m_iScreenWidth = 1024;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Screen Height", 0, 0, (BYTE*)&m_iScreenHeight, &dwSize)) {
        m_iScreenHeight = 768;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Screen Depth", 0, 0, (BYTE*)&m_iScreenDepth, &dwSize)) {
        m_iScreenDepth = 32;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Backbuffers", 0, 0, (BYTE*)&m_uiBackbuffers, &dwSize)) {
        m_uiBackbuffers = 1;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Multisamples", 0, 0, (BYTE*)&m_uiMultisamples, &dwSize)) {
        m_uiMultisamples = 0;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Mipmap Skip Level", 0, 0, (BYTE*)&m_uiMipmapSkipLevel, &dwSize)) {
        m_uiMipmapSkipLevel = 0;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Vertex Processing", 0, 0, (BYTE*)&m_uiVertexProcessing, &dwSize)) {
        m_uiVertexProcessing = 0;
        bOk = false;
    }
    m_uiVertexProcessing = 0;
    if (RegQueryValueExA(hKey, "Swap Effect", 0, 0, (BYTE*)&m_uiSwapEffect, &dwSize)) {
        m_uiSwapEffect = 1;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Refresh Rate", 0, 0, (BYTE*)&m_uiRefreshRate, &dwSize)) {
        m_uiRefreshRate = 0;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Presentation Interval", 0, 0, (BYTE*)&m_uiPresentationInterval, &dwSize)) {
        m_uiPresentationInterval = 0;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Adapter", 0, 0, (BYTE*)&m_uiAdapter, &dwSize)) {
        m_uiAdapter = 0;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Gamma", 0, 0, (BYTE*)&m_fGamma, &dwSize)) {
        m_fGamma = g_fDefaultGamma;
        bOk = false;
    }
    dwSize = 1;
    if (RegQueryValueExA(hKey, "Fullscreen", 0, 0, (BYTE*)&m_bFullscreen, &dwSize)) {
        m_bFullscreen = true;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Pixelshader", 0, 0, (BYTE*)&m_bPixelshader, &dwSize)) {
        m_bPixelshader = true;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Stencil", 0, 0, (BYTE*)&m_bStencil, &dwSize)) {
        m_bStencil = true;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Mipmap", 0, 0, (BYTE*)&m_bMipmap, &dwSize)) {
        m_bMipmap = true;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Hardware", 0, 0, (BYTE*)&m_bHardware, &dwSize)) {
        m_bHardware = true;
        bOk = false;
    }
    if (RegQueryValueExA(hKey, "Multipass", 0, 0, (BYTE*)&m_bMultipass, &dwSize)) {
        m_bMultipass = false;
        bOk = false;
    }
    if (RegCloseKey(hKey)) return false;
    if (m_fGamma < 0.0f) m_fGamma = 0.0f;
    else if (m_fGamma > 2.0f) m_fGamma = 2.0f;
    return bOk;
}

void Game::WriteSettings() {
    if (!m_pcRegistryKey) return;
    HKEY hKey;
    DWORD dwDisposition;
    if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, m_pcRegistryKey, 0, 0, 0, KEY_ALL_ACCESS, 0, &hKey, &dwDisposition)) return;
    RegSetValueExA(hKey, "Screen Width", 0, REG_DWORD, (BYTE*)&m_iScreenWidth, 4);
    RegSetValueExA(hKey, "Screen Height", 0, REG_DWORD, (BYTE*)&m_iScreenHeight, 4);
    RegSetValueExA(hKey, "Screen Depth", 0, REG_DWORD, (BYTE*)&m_iScreenDepth, 4);
    RegSetValueExA(hKey, "Backbuffers", 0, REG_DWORD, (BYTE*)&m_uiBackbuffers, 4);
    RegSetValueExA(hKey, "Multisamples", 0, REG_DWORD, (BYTE*)&m_uiMultisamples, 4);
    RegSetValueExA(hKey, "Fullscreen", 0, REG_BINARY, (BYTE*)&m_bFullscreen, 1);
    RegSetValueExA(hKey, "Pixelshader", 0, REG_BINARY, (BYTE*)&m_bPixelshader, 1);
    RegSetValueExA(hKey, "Stencil", 0, REG_BINARY, (BYTE*)&m_bStencil, 1);
    RegSetValueExA(hKey, "Mipmap", 0, REG_BINARY, (BYTE*)&m_bMipmap, 1);
    RegSetValueExA(hKey, "Mipmap Skip Level", 0, REG_DWORD, (BYTE*)&m_uiMipmapSkipLevel, 4);
    RegSetValueExA(hKey, "Hardware", 0, REG_BINARY, (BYTE*)&m_bHardware, 1);
    RegSetValueExA(hKey, "Multipass", 0, REG_BINARY, (BYTE*)&m_bMultipass, 1);
    RegSetValueExA(hKey, "Vertex Processing", 0, REG_DWORD, (BYTE*)&m_uiVertexProcessing, 4);
    RegSetValueExA(hKey, "Swap Effect", 0, REG_DWORD, (BYTE*)&m_uiSwapEffect, 4);
    RegSetValueExA(hKey, "Refresh Rate", 0, REG_DWORD, (BYTE*)&m_uiRefreshRate, 4);
    RegSetValueExA(hKey, "Presentation Interval", 0, REG_DWORD, (BYTE*)&m_uiPresentationInterval, 4);
    RegSetValueExA(hKey, "Adapter", 0, REG_DWORD, (BYTE*)&m_uiAdapter, 4);
    RegSetValueExA(hKey, "Gamma", 0, REG_DWORD, (BYTE*)&m_fGamma, 4);
    RegCloseKey(hKey);
}

int Game::GetMultisampleType() {
    if (m_bNonMaskableMultisample) return 1;
    switch (m_uiMultisamples) {
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    case 8: return 8;
    case 9: return 9;
    case 10: return 10;
    case 11: return 11;
    case 12: return 12;
    case 13: return 13;
    case 14: return 14;
    case 15: return 15;
    case 16: return 16;
    }
    return 0;
}
