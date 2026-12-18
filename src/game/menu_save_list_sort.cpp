// Sorting the load and save menus' file lists, newest first. Function names are
// working names.
#include <game/tes3_file.h>
#include <game/ui.h>

extern UI_ID g_idMenuLoad;                          // 0x007d4080
extern UI_ID g_idMenuLoad_SaveScroll;               // 0x007d4070
extern UI_ID g_idMenuLoad_file;                     // 0x007d4090
extern UI_ID g_idMenuSave;                          // 0x007d5c20
extern UI_ID g_idMenuSave_SaveScroll;               // 0x007d5c0c
extern UI_ID g_idMenuSave_file;                     // 0x007d5bd2

struct UI_SortWords {
    unsigned short m_ausWord[8];
};
struct SaveListFile {
    bool Reopen(int iMode, bool bWritable);                 // 0x004b4510
    void GetModifiedTime(UI_SortWords* pTime);              // 0x004b5ab0: working name
};

bool __cdecl UI_SortWordsLess(const UI_SortWords& kA, const UI_SortWords& kB);   // 0x005ddd40
Element* __cdecl WidgetScrollPane_GetContentPane(Element* pScrollPane);          // 0x00649ca0

static inline SaveListFile* UI_GetListFile(Element* pRow, PropertyKey kKey) {
    return (SaveListFile*)pRow->GetProperty(kKey, 8, 0, 0).m_pPointer;
}

static inline SaveListFile* UI_GetListFileByID(Element* pRow, const UI_ID& idProperty) {
    PropertyKey kKey;
    kKey.m_id = idProperty;
    return (SaveListFile*)pRow->GetProperty(kKey, 8, 0, 0).m_pPointer;
}

static inline Element* UI_GetElement(Element* pElement, PropertyKey kKey) {
    return (Element*)pElement->GetProperty(kKey, 8, 0, 0).m_pPointer;
}

// NOT MATCHING YET (0x005ddb90, 0x006120f0): the save list is one byte off (the
// operands of one indexed load); the load list also has one frame slot too many.
// Indexing and accessor forms did not change it.
#define SORT_SAVE_LIST(Name, menu, GetPane, GetFile, file) \
void Name() { \
    Element* pMenu = UI_FindMenu(menu); \
    UI_SortWords* pTime = new UI_SortWords; \
    UI_SortWords* pNextTime = new UI_SortWords; \
    if (pMenu) { \
        pMenu->TimingUpdate(); \
        Element* pPane = GetPane; \
        if (pPane) { \
            bool bSorted; \
            do { \
                bSorted = true; \
                int iCount = pPane->m_vChildren.size(); \
                for (int i = 0; i < iCount; i++) { \
                    SaveListFile* pFile = GetFile(pPane->m_vChildren.begin()[i], file); \
                    if (pFile) { \
                        pFile->Reopen(0, false); \
                        pFile->GetModifiedTime(pTime); \
                    for (int j = i + 1; j < iCount; j++) { \
                        Element* pOther = pPane->m_vChildren.begin()[j]; \
                        SaveListFile* pNext = GetFile(pOther, file); \
                        if (pNext) { \
                            pNext->Reopen(0, false); \
                            pNext->GetModifiedTime(pNextTime); \
                            if (UI_SortWordsLess(*pTime, *pNextTime)) { \
                                pOther->MoveTowardsFront(1); \
                                bSorted = false; \
                            } \
                        } \
                    } \
                    } \
                } \
            } while (!bSorted); \
        } \
        delete pTime; \
        delete pNextTime; \
        pMenu->PerformLayout(1); \
    } \
}

SORT_SAVE_LIST(UI_SortLoadList, g_idMenuLoad,
               WidgetScrollPane_GetContentPane(UI_GetElement(pMenu, *(PropertyKey*)&g_idMenuLoad_SaveScroll)),
               UI_GetListFile, *(PropertyKey*)&g_idMenuLoad_file)   // 0x005ddb90
SORT_SAVE_LIST(UI_SortSaveList, g_idMenuSave,
               WidgetScrollPane_GetContentPane(pMenu->FindChild(g_idMenuSave_SaveScroll)),
               UI_GetListFileByID, g_idMenuSave_file)   // 0x006120f0
