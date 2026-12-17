// Drag, key and slider handlers of the map, audio and preferences menus.
// Function names are working names.
#include <stdio.h>
#include <game/audio_controller.h>
#include <game/debug.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/weather_controller.h>
#include <game/world_controller.h>

struct DeferredCall {
    Element* m_pElement;
    void (*m_pfnHandler)();
    int m_iUnused;                                  // left unset
};
struct CallSink {
    void Push(DeferredCall kCall);                  // 0x0058e560
    void Remove(DeferredCall kCall);                // 0x0058e7d0
};
// The one virtual of a weather this file calls.
struct WeatherSound {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void UpdateSoundVolume();               // 0x0C: working name
};

extern UI_ID g_idMenuAudio;                         // 0x007d265c
extern UI_ID g_idMenuMulti;                         // 0x007d4ab0
extern UI_ID g_idMenuMap_which_map;                 // 0x007d46e4
extern UI_ID g_idMenuMap_world;                     // 0x007d476c
extern UI_ID g_idMenuAudio_EffectsSlider;           // 0x007d2666
extern UI_ID g_idMenuMap;                           // 0x007d45f2
extern UI_ID g_idMenuPrefs;                         // 0x007d522c
extern UI_ID g_idMenuPrefs_DifficultySlider;        // 0x007d51c0
extern UI_ID g_idMenuPrefs_DifficultyValue;         // 0x007d51a0
extern UI_ID g_idPartScrollBar_current;             // 0x007d8078

// The one virtual of a scene node this file calls.
struct SceneNodeHover {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0C();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1C();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2C();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3C();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4C();
    virtual void Slot50();
    virtual bool IsUnderCursor();                   // 0x54: working name
};

void __cdecl UI_MapHoverWorld(Element* pElement, int iProperty, int iData0, int iData1, Element* pSource);   // 0x005ed310: working name
void __cdecl UI_MapHoverLocal(Element* pElement, int iProperty, int iData0, int iData1, Element* pSource);   // 0x005ed850: working name
void TES3_AdjustLoopingSoundsVolume();              // 0x005a1e10
void UI_MapDragStep();                              // 0x005eefe0: working name
void UI_MapDestroyed();                             // 0x005eb760: working name

inline CallSink* GetCallSink() {
    return (CallSink*)g_pWorldController->m_pMenuController->m_pMenuInputController;
}

static inline float GetSliderFraction(Element* pScrollBar) {
    PropertyKey kCurrent;
    kCurrent.m_id = g_idPartScrollBar_current;
    int iPercent = pScrollBar->GetProperty(kCurrent, 1, 0, 0).m_iInteger;
    return iPercent * 0.01f;
}

bool UI_AudioEffectsSlider() {   // 0x005a1d40
    Element* pMenu = UI_FindMenu(g_idMenuAudio);
    if (pMenu) {
        pMenu->TimingUpdate();
        Element* pSlider = pMenu->Get58(g_idMenuAudio_EffectsSlider);
        float fFraction = GetSliderFraction(pSlider);
        g_pWorldController->m_pAudioController->m_ucVolumeEffects = (unsigned char)(fFraction * 250.0f);
        pMenu->PerformLayout(1);
        TES3_AdjustLoopingSoundsVolume();
        if (g_pWorldController) {
            WeatherController* pWeather = g_pWorldController->m_pWeatherController;
            if (pWeather) {
                if (pWeather->m_pCurrentWeather) ((WeatherSound*)pWeather->m_pCurrentWeather)->UpdateSoundVolume();
                if (g_pWorldController->m_pWeatherController->m_pNextWeather)
                    ((WeatherSound*)g_pWorldController->m_pWeatherController->m_pNextWeather)->UpdateSoundVolume();
            }
        }
    }
    return true;
}

bool __cdecl UI_MapStartDrag(int iA, int iB, int iC, int iD, Element* pSource) {   // 0x005eef60
    DeferredCall kCall;
    kCall.m_pElement = pSource;
    kCall.m_pfnHandler = UI_MapDragStep;
    GetCallSink()->Remove(kCall);
    GetCallSink()->Remove(kCall);
    GetCallSink()->Push(kCall);
    return true;
}

void UI_DestroyMapMenu() {   // 0x005e97a0
    Element* pMenu = UI_FindMenu(g_idMenuMap);
    if (pMenu) {
        DebugTrace(pMenu, UI_GetIDName(g_idMenuMap));
        DeferredCall kCall;
        kCall.m_pElement = pMenu;
        kCall.m_pfnHandler = UI_MapDestroyed;
        GetCallSink()->Remove(kCall);
        PropertyValue kNone;
        kNone.m_iInteger = 0xFFFF80B4;
        pMenu->SetProperty((Property)0xFFFF8047, kNone, 0x10);
        delete pMenu;
    }
}

void __cdecl UI_OnMapDestroy(Element* pMenu) {   // 0x005e9830
    DebugTrace(pMenu, UI_GetIDName(g_idMenuMap));
    DeferredCall kCall;
    kCall.m_pElement = pMenu;
    kCall.m_pfnHandler = UI_MapDestroyed;
    GetCallSink()->Remove(kCall);
    PropertyValue kNone;
    kNone.m_iInteger = 0xFFFF80B4;
    pMenu->SetProperty((Property)0xFFFF8047, kNone, 0x10);
}

static inline float GetDifficulty(Element* pScrollBar) {
    PropertyKey kCurrent;
    kCurrent.m_id = g_idPartScrollBar_current;
    int iValue = pScrollBar->GetProperty(kCurrent, 1, 0, 0).m_iInteger;
    return (iValue - 90.0f) * (1.0f / 90.0f);
}

bool UI_DifficultySlider() {   // 0x00602300
    char* pcText = g_kThreadSafeStringBuffer.Get();
    Element* pMenu = UI_FindMenu(g_idMenuPrefs);
    Element* pSlider = pMenu->Get58(g_idMenuPrefs_DifficultySlider);
    Element* pValue = pMenu->Get58(g_idMenuPrefs_DifficultyValue);
    g_pWorldController->m_fDifficulty = GetDifficulty(pSlider);
    sprintf(pcText, "%s (%d)", (const char*)g_pWorldController->GetGameSettingValue(0x370),
        (int)(g_pWorldController->m_fDifficulty * 100.0f));
    pValue->SetText(pcText);
    return true;
}

bool __cdecl UI_MapMouseOver(Element* pElement) {   // 0x005eb650
    PropertyValue kOver;
    kOver.m_iInteger = 0xFFFF80BD;
    pElement->SetProperty((Property)0xFFFF8046, kOver, 0x10);
    if (pElement != UI_FindMenu(g_idMenuMulti) && pElement->m_bVisibleAtLastUpdate
        && pElement->m_pSceneNode && ((SceneNodeHover*)pElement->m_pSceneNode)->IsUnderCursor()) {
        PropertyKey kWhich = *(PropertyKey*)&g_idMenuMap_which_map;
        short sWhich = (short)pElement->GetProperty(kWhich, 0x10, 0, 0).m_eProperty;
        if (sWhich == g_idMenuMap_world) {
            UI_MapHoverWorld(pElement, 0xFFFF8044, 0, 0, pElement);
            pElement->PerformLayout(1);
            pElement->TimingUpdate();
        } else {
            UI_MapHoverLocal(pElement, 0xFFFF8044, 0, 0, pElement);
        }
        pElement->TimingUpdate();
    }
    PropertyValue kOut;
    kOut.m_iInteger = 0xFFFF80BE;
    pElement->SetProperty((Property)0xFFFF8046, kOut, 0x10);
    return true;
}
