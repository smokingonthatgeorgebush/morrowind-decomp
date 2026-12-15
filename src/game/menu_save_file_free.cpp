// Freeing the save-file records attached to the load and save menu rows.
#include <game/ui.h>
#include <game/tes3_file.h>

extern UI_ID g_idMenuLoad_SaveScroll;           // 0x007d4070
extern UI_ID g_idMenuLoad_file;                 // 0x007d4090
extern UI_ID g_idMenuSave_SaveScroll;           // 0x007d5c0c
extern UI_ID g_idMenuSave_file;                 // 0x007d5bd2

void UI_FreeLoadMenuFiles(Element* pMenu) {
    if (pMenu) {
        Element* pContent = WidgetScrollPane_GetContentPane(pMenu->FindChild(g_idMenuLoad_SaveScroll));
        for (std::vector<Element*>::iterator it = pContent->m_vChildren.begin(); it != pContent->m_vChildren.end(); ++it) {
            Element* pRow = *it;
            PropertyKey kKey = *(PropertyKey*)&g_idMenuLoad_file;
            TES3File* pFile = (TES3File*)pRow->GetProperty(kKey, 8, 0, 0).m_pPointer;
            if (pFile) delete pFile;
        }
    }
}

void UI_FreeSaveMenuFiles(Element* pMenu) {
    if (pMenu) {
        Element* pContent = WidgetScrollPane_GetContentPane(pMenu->FindChild(g_idMenuSave_SaveScroll));
        for (std::vector<Element*>::iterator it = pContent->m_vChildren.begin(); it != pContent->m_vChildren.end(); ++it) {
            Element* pRow = *it;
            PropertyKey kKey;
            kKey.m_id = g_idMenuSave_file;
            TES3File* pFile = (TES3File*)pRow->GetProperty(kKey, 8, 0, 0).m_pPointer;
            if (pFile) delete pFile;
        }
    }
}
