// Scroll bar, dialogue and message box event handlers. Function names are
// working names.
#include <stdio.h>
#include <windows.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

#include <game/reference.h>

struct MenuCursor {
    void UI_ShowCursorAndRestoreMenus();            // 0x00596790
};
// What the dialogue menu's target pointer refers to (working layout).
struct DialogueTarget {
    char m_pad00[0x14];
    void* m_pReference;                             // +0x14
};

extern UI_ID g_idPartScrollBar_flow;                // 0x007d7ff0
extern UI_ID g_idPartScrollBar_align;               // 0x007d8008
extern UI_ID g_idPartScrollBar_last_current;        // 0x007d7ffc
extern UI_ID g_idPartScrollBar_changed;             // 0x007d8054
extern UI_ID g_idMenuDialog;                        // 0x007d3442
extern UI_ID g_idMenuDialog_answer_block;           // 0x007d3430
extern UI_ID g_idMenuPersuasion;                    // 0x007d5050
extern UI_ID g_idPartHyperText_actor;               // 0x007d7c78
extern UI_ID g_idMenuMessage;                       // 0x007d492c
extern UI_ID g_idMenuMessage_button_num;            // 0x007d48d4
extern UI_ID g_idMenuMessage_on_result;             // 0x007d4964
extern UI_ID g_idMenuMulti_last_menu;               // 0x007d4a72
extern bool g_bUnknown7D3568;                       // 0x007d3568
extern bool g_bMessageKeepMenuMode;                 // 0x007d49e8
extern DialogueTarget* g_iTargetOwner;              // 0x007d356c
extern int g_g007b88c0;                             // 0x007b88c0

void UI_ClosePersuasionMenu();                      // 0x00600180
void __cdecl UI_SetDialogueActor(void* pActor);     // 0x005ffcf0: working name
void __cdecl TES3_UI_showContentsMenu(void* pActor, void* pReference, void* pOwner, int iMode);   // 0x005b4220

// NOT MATCHING YET (0x00647130): 133 bytes against 138; the original masks the
// event into bl before reading the property. Tried: a local, masking the
// parameter and an inline helper.
// Releasing the mouse (event 2) on a horizontal bar reports the change.
static inline void CheckScrollRelease(Element* pElement, int iType) {
    PropertyKey kFlow = *(PropertyKey*)&g_idPartScrollBar_flow;
    PropertyValue kValue = pElement->GetProperty(kFlow, 0x10, 0, 0);
    if (iType == 2 && (short)kValue.m_eProperty == g_idPartScrollBar_align) {
        PropertyKey kLast = *(PropertyKey*)&g_idPartScrollBar_last_current;
        if ((short)pElement->GetProperty(kLast, 0x10, 0, 0).m_eProperty == (short)0x80BD) {
            PropertyValue kNone;
            kNone.m_iInteger = 0xFFFF80BE;
            pElement->SetProperty((Property)(unsigned short)g_idPartScrollBar_last_current, kNone, 0x10);
            pElement->DispatchInputEvent(g_idPartScrollBar_changed, 0, 0, pElement);
        }
    }
}

bool __cdecl UI_ScrollBarEvent(Element* pElement, int iA, int iB, unsigned char ucEvent) {   // 0x00647130
    CheckScrollRelease(pElement, ucEvent & 0x7F);
    return true;
}

bool UI_DialogueCloseClick() {   // 0x005bef00
    Element* pMenu = UI_FindMenu(g_idMenuDialog);
    if (pMenu) {
        if (pMenu->m_id == g_idMenuDialog) {
            if (pMenu->Get58(g_idMenuDialog_answer_block) && !g_bUnknown7D3568) return true;
            UI_FindMenu(g_idMenuPersuasion);
        }
        if (pMenu->Get58(g_idMenuDialog_answer_block) && g_bUnknown7D3568) return true;
        if (UI_FindMenu(g_idMenuPersuasion)) {
            UI_ClosePersuasionMenu();
            return true;
        }
        PropertyKey kActor;
        kActor.m_id = g_idPartHyperText_actor;
        UI_SetDialogueActor(pMenu->GetProperty(kActor, 8, 0, 0).m_pPointer);
    }
    return true;
}

// NOT MATCHING YET (0x005bf6f0): 3 bytes, the reference is in ecx in the
// original and edx here. Tried locals and member types for the target, a base
// record local before the call, passing the member without a local, and the
// call wrapped in an inline helper taking the reference as an argument.
bool __cdecl UI_DialogueShareClick(Element* pElement) {   // 0x005bf6f0
    Element* pTop = pElement->GetTopLevelParent();
    if (pTop->Get58(g_idMenuDialog_answer_block) && g_bUnknown7D3568) return true;
    if (g_iTargetOwner->m_pReference) {
        void* pActor = UI_FindMenu(g_idMenuDialog);
        if (pActor) {
            PropertyKey kActor;
            kActor.m_id = g_idPartHyperText_actor;
            pActor = ((Element*)pActor)->GetProperty(kActor, 8, 0, 0).m_pPointer;
        }
        void* pReference = g_iTargetOwner->m_pReference;
        TES3_UI_showContentsMenu(((Reference*)pReference)->m_pBaseObject, pReference, pActor, 0);
        Element* pMenu = UI_FindMenu(g_idMenuDialog);
        if (pMenu) {
            bool bPending = pMenu->m_iUpdateReqTimestamp != 0;
            pMenu->TimingUpdate();
            pMenu->SetVisible(false);
            if (!bPending) pMenu->PerformLayout(1);
        }
    }
    return true;
}

bool __cdecl UI_MessageButtonClick(Element* pElement, int iA, int iEvent, int iC, int iD) {   // 0x005f2090
    if (iEvent == 0x20) {
        Element* pMenu = pElement->GetTopLevelParent();
        PropertyKey kButton = *(PropertyKey*)&g_idMenuMessage_button_num;
        g_g007b88c0 = pElement->GetProperty(kButton, 1, 0, 0).m_iInteger;
        PropertyKey kResult = *(PropertyKey*)&g_idMenuMessage_on_result;
        void (__cdecl* pfnResult)(Element*, int, int, int, int) =
            (void (__cdecl*)(Element*, int, int, int, int))pMenu->GetProperty(kResult, 0x20, 0, 0).m_pPointer;
        if (!g_bMessageKeepMenuMode) UI_RequestMenuModeOff(g_idMenuMessage);
        Element* pMessage = UI_FindMenu(g_idMenuMessage);
        if (pMessage) delete pMessage;
        if (pfnResult) pfnResult(pElement, iA, 0x20, iC, iD);
        g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
    }
    return true;
}

// NOT MATCHING YET (0x005f4830): one byte; the original loads the world
// controller through eax before the last call. Tried locals and a bool return.
void __cdecl UI_SaveLastMenu(Element* pElement) {   // 0x005f4830
    char* pcText = g_kThreadSafeStringBuffer.Get();
    PropertyKey kLast;
    kLast.m_id = g_idMenuMulti_last_menu;
    sprintf(pcText, "%i", pElement->GetProperty(kLast, 1, 0, 0).m_iInteger);
    WritePrivateProfileStringA("MenuStates", "LastMenuUpWas", pcText, ".\\Morrowind.ini");
    ((MenuCursor*)g_pWorldController->m_pMenuController)->UI_ShowCursorAndRestoreMenus();
}
