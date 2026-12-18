// Loading the chosen save game and writing over one. Function names are
// working names.
#include <string.h>
#include <game/data_handler.h>
#include <game/game.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern "C" __declspec(dllimport) int sprintf(char* pcBuffer, const char* pcFormat, ...);
extern UI_ID g_idMenuLoad;                          // 0x007d4080
extern UI_ID g_idMenuLoad_SaveScroll;               // 0x007d4070
extern UI_ID g_idMenuLoad_savegame;                 // 0x007d4188
extern UI_ID g_idMenuLoad_file;                     // 0x007d4090
extern UI_ID g_idMenuSave_file;                     // 0x007d5bd2
extern UI_ID g_idMenuSave_SaveScroll;               // 0x007d5c0c
extern UI_ID g_idMenuSave;                          // 0x007d5c20
extern UI_ID g_idMenuSave_savegame;                 // 0x007d5d94
extern bool g_bUnknown7D5DD4;                       // 0x007d5dd4
extern char g_acUnknown7D5C44[];                    // 0x007d5c44

struct SaveFileEntry {
    bool Close();                                   // 0x004b47c0
    ~SaveFileEntry();                               // 0x004b4140
    char m_acHeader[0xC];
    char m_szFileName[260];                         // +0x0C
};

struct SaveGameData {
    bool SaveGame(const char* pcFileName, const char* pcName);   // 0x004c4250: working name
    bool LoadGame(const char* pcFileName);              // 0x004c4800: working name
};

int __cdecl UI_GetMessageBoxButton();               // 0x005f2160
Element* WidgetScrollPane_GetContentPane(Element* pScrollPane);   // 0x00649ca0
void __cdecl UI_ShowQuestionBox(const char* pcText, const char* pcFirst, ...);   // 0x005f1aa0
void UI_CloseOptionsMenu();                         // 0x005fcaf0
void UI_HideOptionsMenu();                          // 0x005feb10
bool UI_RequestMenuModeOff(UI_ID idMenu);           // 0x00595270

bool UI_LoadChosenSave() {   // 0x005dd4f0
    if (!UI_GetMessageBoxButton()) {
        Element* pMenu = UI_FindMenu(g_idMenuLoad);
        if (pMenu) {
            PropertyKey kSave = *(PropertyKey*)&g_idMenuLoad_savegame;
            Element* pSave = (Element*)pMenu->GetProperty(kSave, 8, 0, 0).m_pPointer;
            if (pSave) {
                PropertyKey kFile = *(PropertyKey*)&g_idMenuLoad_file;
                SaveFileEntry* pFile = (SaveFileEntry*)pSave->GetProperty(kFile, 8, 0, 0).m_pPointer;
                Element* pLoad = UI_FindMenu(g_idMenuLoad);
                pLoad->TimingUpdate();
                pLoad->HideWithEvent(true);
                pLoad->PerformLayout(1);
                UI_HideOptionsMenu();
                g_pGame->RenderNextFrame(0);
                if (((SaveGameData*)g_pDataHandler->m_pNonDynamicData)->LoadGame(pFile->m_szFileName)) {
                    Element* pList = UI_FindMenu(g_idMenuLoad);
                    if (pList) {
                        Element* pPane = WidgetScrollPane_GetContentPane(pList->FindChild(g_idMenuLoad_SaveScroll));
                        for (std::vector<Element*>::iterator it = pPane->m_vChildren.begin();
                             it != pPane->m_vChildren.end(); ++it) {
                            Element* pRow = *it;
                            PropertyKey kKey = *(PropertyKey*)&g_idMenuLoad_file;
                            SaveFileEntry* pEntry = (SaveFileEntry*)pRow->GetProperty(kKey, 8, 0, 0).m_pPointer;
                            if (pEntry) delete pEntry;
                        }
                        pList->RemoveProperty((Property)0xFFFF8047);
                        delete pList;
                    }
                    UI_CloseOptionsMenu();
                    UI_RequestMenuModeOff(g_idMenuLoad);
                    g_pWorldController->m_bFlagUnknownD7 = true;
                } else {
                    UI_HideOptionsMenu();
                    Element* pBack = UI_FindMenu(g_idMenuLoad);
                    pBack->TimingUpdate();
                    pBack->ShowWithEvent(true);
                    pBack->PerformLayout(1);
                }
            }
        }
    }
    return true;
}

// NOT MATCHING YET (0x00611a60): same size; the original stores the save name
// after loading the file property id, ours before.
bool UI_OverwriteChosenSave() {   // 0x00611a60
    Element* pMenu = UI_FindMenu(g_idMenuSave);
    if (!UI_GetMessageBoxButton()) {
        if (!pMenu) return true;
        PropertyKey kSave = *(PropertyKey*)&g_idMenuSave_savegame;
        Element* pSave = (Element*)pMenu->GetProperty(kSave, 8, 0, 0).m_pPointer;
        const char* pcName = pSave->GetText();
        PropertyKey kFile;
        kFile.m_id = g_idMenuSave_file;
        SaveFileEntry* pFile = (SaveFileEntry*)pSave->GetProperty(kFile, 8, 0, 0).m_pPointer;
        char* pcPath = g_kThreadSafeStringBuffer.Get();
        strcpy(pcPath, pFile->m_szFileName);
        if (pFile) {
            pFile->Close();
            delete pFile;
        }
        PropertyValue kNone;
        kNone.m_iInteger = 0;
        pSave->SetProperty((Property)(unsigned short)g_idMenuSave_file, kNone, 1);
        pSave->RemoveProperty((Property)(unsigned short)g_idMenuSave_file);
        g_pGame->RenderNextFrame(1);
        SaveGameData* pData = (SaveGameData*)g_pDataHandler->m_pNonDynamicData;
        if (!pData->SaveGame(pcPath, pcName)) {
            char* pcMessage = g_kThreadSafeStringBuffer.Get();
            sprintf(pcMessage, g_acUnknown7D5C44);
            UI_ShowQuestionBox(pcMessage, (const char*)g_pWorldController->GetGameSettingValue(0x1A), 0);
        } else {
            Element* pList = UI_FindMenu(g_idMenuSave);
            if (pList) {
                Element* pPane = WidgetScrollPane_GetContentPane(pList->FindChild(g_idMenuSave_SaveScroll));
                for (std::vector<Element*>::iterator it = pPane->m_vChildren.begin(); it != pPane->m_vChildren.end();
                     ++it) {
                    Element* pRow = *it;
                    PropertyKey kKey;
                    kKey.m_id = g_idMenuSave_file;
                    SaveFileEntry* pEntry = (SaveFileEntry*)pRow->GetProperty(kKey, 8, 0, 0).m_pPointer;
                    if (pEntry) delete pEntry;
                }
                pList->RemoveProperty((Property)0xFFFF8047);
                delete pList;
            }
            UI_CloseOptionsMenu();
            return true;
        }
    }
    g_bUnknown7D5DD4 = false;
    return true;
}
