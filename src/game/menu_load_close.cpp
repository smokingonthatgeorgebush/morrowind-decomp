// Closes the load menu: frees the save-file headers kept on the list rows.
#include <game/ui.h>
#include <game/tes3_file.h>

extern UI_ID g_idMenuLoad;                      // 0x007d4080
extern UI_ID g_idMenuLoad_SaveScroll;           // 0x007d4070
extern UI_ID g_idMenuLoad_file;                 // 0x007d4090

void UI_CloseLoadMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuLoad);
    if (pMenu) {
        Element* pList = WidgetScrollPane_GetContentPane(pMenu->FindChild(g_idMenuLoad_SaveScroll));
        for (std::vector<Element*>::iterator it = pList->m_vChildren.begin(); it != pList->m_vChildren.end(); ++it) {
            PropertyKey kFile = *(PropertyKey*)&g_idMenuLoad_file;
            TES3File* pFile = (TES3File*)(*it)->GetProperty(kFile, 8, 0, 0).m_pPointer;
            if (pFile) delete pFile;
        }
        pMenu->RemoveProperty(UI_PROPERTY_DESTROY);
        delete pMenu;
    }
}
