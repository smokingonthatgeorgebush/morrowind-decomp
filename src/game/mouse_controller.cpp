// MouseController: making and loading the mouse cursors.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <game/debug.h>
#include <game/empty_node.h>
#include <game/mouse_controller.h>
#include <game/node_properties.h>
#include <game/render_properties.h>
#include <game/stream.h>
#include <game/string_buffer.h>

extern char g_szEmptyString[];       // 0x007c6180
extern char g_szTextures[];          // 0x00775a58
extern bool g_bUnknown7DE7F8;        // 0x007de7f8: off while a cursor loads
extern char g_acStreamError[];       // 0x007ddd58: working name

void SetTexturePath(const char* pcPath);   // 0x006c4b30: working name

// Where NiStream keeps what it loaded; NiStream.h does not declare it yet.
struct LoadedObjects {
    char m_pad00[0x64];
    NiNode** m_ppObjects;            // +0x64
};

// The cursors are drawn over everything else.
MouseController::MouseController() {   // 0x004080e0
    m_iCursor = -1;
    m_spCursorRoot = new EmptyNode;
    ZBufferProperty* pZBuffer = new ZBufferProperty;
    pZBuffer->SetTesting(false);
    pZBuffer->SetWriting(true);
    NODE_PROPERTIES(m_spCursorRoot)->AttachProperty(pZBuffer);
    memset(m_aiUnknown44, 0, sizeof(m_aiUnknown44));
    m_spCursorChildRoot = new EmptyNode;
    NODE_PROPERTIES(m_spCursorRoot)->SetName("cursorRoot");
    NODE_PROPERTIES(m_spCursorChildRoot)->SetName("cursorChildRoot");
    m_spCursorRoot->AttachChild(m_spCursorChildRoot, true);
    memset(m_aspCursors, 0, sizeof(m_aspCursors));
    *(NiPoint3*)&m_fCursorX = NiPoint3::ZERO;
}

void MouseController::LoadCursors() {   // 0x00408350
    char* pcPath = g_kThreadSafeStringBuffer.Get();
    char* pcName = g_kThreadSafeStringBuffer.GetSecondary();
    for (int i = 0; i < 5; i++) {
        sprintf(pcName, "Cursor %d", i);
        GetPrivateProfileStringA("Cursors", pcName, g_szEmptyString, pcName, 0x200, ".\\Morrowind.ini");
        sprintf(pcPath, "%s\\%s.nif", "Meshes", pcName);
        LoadCursorModel(i, pcPath);
    }
}

// A cursor's edges are cut out, not blended. It stays hidden for now.
void MouseController::LoadCursorModel(int iCursor, const char* pcPath) {   // 0x004083d0
    TES3::Stream kStream;
    bool bOld = g_bUnknown7DE7F8;
    g_bUnknown7DE7F8 = false;
    SetTexturePath(g_szTextures);
    if (!kStream.Load(pcPath)) ReportError("Failed to load cursor: %s.\r\n\"%s\"", pcPath, g_acStreamError);
    g_bUnknown7DE7F8 = bOld;
    m_aspCursors[iCursor] = ((LoadedObjects*)&kStream)->m_ppObjects[0];
    if (m_aspCursors[iCursor]) {
        NiPointer<AlphaProperty> spAlpha = (AlphaProperty*)(NiProperty*)m_aspCursors[iCursor]->GetProperty(PROPERTY_ALPHA);
        if (!spAlpha) {
            spAlpha = new AlphaProperty;
            NODE_PROPERTIES(m_aspCursors[iCursor])->AttachProperty(spAlpha);
        }
        spAlpha->SetBlending(false);
        spAlpha->SetTesting(true);
        spAlpha->SetTestMode(AlphaProperty::TEST_GREATER);
        spAlpha->m_ucTestReference = 250;
        spAlpha = 0;
        m_aspCursors[iCursor]->UpdateProperties();
        m_spCursorRoot->AttachChild(m_aspCursors[iCursor], true);
        m_aspCursors[iCursor]->SetAppCulled(true);
    }
}
