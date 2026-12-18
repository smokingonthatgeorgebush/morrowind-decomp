// Bringing the map menu's two panes up to date. Function names are working
// names.
#include <game/ui.h>

extern UI_ID g_idMenuMap;                           // 0x007d45f2
extern UI_ID g_idMenuMap_world;                     // 0x007d476c
extern UI_ID g_idMenuMap_local;                     // 0x007d4640
extern UI_ID g_idMenuMap_map_pane;                  // 0x007d45f0

class NiAVObject {
public:
    virtual void Unknown00();
    virtual void Unknown04();
    virtual void Unknown08();
    virtual void Unknown0C();
    virtual void Unknown10();
    virtual void Unknown14();
    virtual void Unknown18();
    virtual void Unknown1C();
    virtual void Unknown20();
    virtual void Unknown24();
    virtual void Unknown28();
    virtual void Unknown2C();
    virtual void Unknown30();
    virtual void Unknown34();
    virtual void Unknown38();
    virtual void Unknown3C();
    virtual void Unknown40();
    virtual void Unknown44();
    virtual void Unknown48();
    virtual void Unknown4C();
    virtual void Unknown50(bool bUpdate);            // slot 0x50: working name

    void Update(float fTime, int iControllers, int iBounds);   // 0x006eb000
};

// NOT MATCHING YET (0x005e9890): 2 bytes long; the original keeps the menu in ebp and
// compares the outer iterator straight with its saved end. Tried loop forms and orders.
void __cdecl UI_ShowMapPanes() {   // 0x005e9890
    Element* pMenu = UI_FindMenu(g_idMenuMap);
    if (pMenu && pMenu->m_iUpdateReqTimestamp) {
        if (!pMenu->m_bVisibleAtLastUpdate) {
            pMenu->PerformLayout(1);
            return;
        }
        Element* pWorld = pMenu->Get58(g_idMenuMap_world);
        Element* pLocal = pMenu->Get58(g_idMenuMap_local);
        bool bLocalShown = pLocal->m_bVisibleAtLastUpdate;
        bool bWorldShown = pWorld->m_bVisibleAtLastUpdate;
        Element* pPanes = pMenu->Get58(g_idMenuMap_map_pane);
        Element** it = pPanes->m_vChildren.begin();
        Element** itEnd = pPanes->m_vChildren.end();
        while (it != itEnd) {
            Element* pRow = *it++;
            Element** jt = pRow->m_vChildren.begin();
            Element** jtEnd = pRow->m_vChildren.end();
            while (jt != jtEnd) (*jt++)->m_bFlagContentChanged = false;
        }
        pMenu->PerformLayout(1);
        if (!bWorldShown) {
            pWorld->SetVisible(false);
            pWorld->m_pSceneNode->Unknown50(true);
            pWorld->m_pSceneNode->Update(0.0f, 1, 1);
        }
        if (!bLocalShown) {
            pLocal->SetVisible(false);
            pLocal->m_pSceneNode->Unknown50(true);
            pLocal->m_pSceneNode->Update(0.0f, 1, 1);
        }
    }
}
