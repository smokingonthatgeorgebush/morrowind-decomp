// The timers that hide the HUD's weapon and map name notices. Function names
// are working names.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuMulti_map_notify;              // 0x007d4abc
extern UI_ID g_idMenuMulti_weapon_magic_timer;      // 0x007d4abe
extern UI_ID g_idMenuMulti_map_timer;               // 0x007d4ae6
extern UI_ID g_idMenuMulti_weapon_magic_notify;     // 0x007d4aea

struct DeferredCall {
    Element* m_pElement;
    bool (__cdecl* m_pfnHandler)(Element*);
    Element* m_pArgument;
};
struct CallSink {
    void Remove(DeferredCall kCall);                // 0x0058e7d0
};

static inline void UI_SetFloat(Element* pElement, const UI_ID& id, float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    pElement->SetProperty((Property)(unsigned short)id, kValue, 2);
}

// NOT MATCHING YET (0x005f55f0, 0x005f56d0): the original has a 0x10-byte frame
// and reloads the argument; ours keeps it in edi. Constructing the deferred
// call as a temporary, a local or in a helper did not change it.
#define NOTICE_TIMER(Name, timer, notify) \
bool __cdecl Name(Element* pElement) { \
    Element* pTop = pElement->GetTopLevelParent(); \
    PropertyKey kTimer; \
    kTimer.m_id = timer; \
    float fLeft = pTop->GetProperty(kTimer, 2, 0, 0).m_fFloat - g_pWorldController->m_fDeltaTime; \
    UI_SetFloat(pTop, timer, fLeft); \
    if (fLeft < 0.0f) { \
        DeferredCall kCall; \
        kCall.m_pElement = pTop; \
        kCall.m_pfnHandler = Name; \
        kCall.m_pArgument = pElement; \
        ((CallSink*)g_pWorldController->m_pMenuController->m_pMenuInputController)->Remove(kCall); \
        UI_SetFloat(pTop, timer, 0.0f); \
        Element* pNotice = pTop->FindChild(notify); \
        pTop->TimingUpdate(); \
        pNotice->SetFlag57F2(0); \
    } \
    return true; \
}

NOTICE_TIMER(UI_WeaponNoticeTimer, g_idMenuMulti_weapon_magic_timer, g_idMenuMulti_weapon_magic_notify)   // 0x005f55f0
NOTICE_TIMER(UI_MapNoticeTimer, g_idMenuMulti_map_timer, g_idMenuMulti_map_notify)   // 0x005f56d0
