// Recolouring a part button for its state: idle, under the pointer or pressed.
// Function names are working names except UI_WidgetButton_UpdateStateColor.
#include <game/audio_controller.h>
#include <game/sound.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idPartButton_active_pressed_alpha;   // 0x007d778c
extern UI_ID g_idPartButton_disabled_green;   // 0x007d778e
extern UI_ID g_idPartButton_disabled_alpha;   // 0x007d77b0
extern UI_ID g_idPartButton_active_red;   // 0x007d77b8
extern UI_ID g_idPartButton_disabled_blue;   // 0x007d77ba
extern UI_ID g_idPartButton_disabled_pressed_alpha;   // 0x007d77be
extern UI_ID g_idPartButton_active_over_blue;   // 0x007d77c0
extern UI_ID g_idPartButton_active_alpha;   // 0x007d77ca
extern UI_ID g_idPartButton_idle_blue;   // 0x007d77e0
extern UI_ID g_idPartButton_over_red;   // 0x007d77e8
extern UI_ID g_idPartButton_over_alpha;   // 0x007d77f4
extern UI_ID g_idPartButton_disabled_pressed_blue;   // 0x007d77f6
extern UI_ID g_idPartButton_disabled_pressed_red;   // 0x007d7818
extern UI_ID g_idPartButton_over_green;   // 0x007d781a
extern UI_ID g_idPartButton_active_over_alpha;   // 0x007d7820
extern UI_ID g_idPartButton_idle_alpha;   // 0x007d7830
extern UI_ID g_idPartButton_active_green;   // 0x007d7832
extern UI_ID g_idPartButton_text_ptr;   // 0x007d7838
extern UI_ID g_idPartButton_disabled_over_blue;   // 0x007d783c
extern UI_ID g_idPartButton_disabled_over_red;   // 0x007d783e
extern UI_ID g_idPartButton_active_pressed_blue;   // 0x007d7840
extern UI_ID g_idPartButton_disabled_pressed_green;   // 0x007d7842
extern UI_ID g_idPartButton_pressed_blue;   // 0x007d784c
extern UI_ID g_idPartButton_over_blue;   // 0x007d786a
extern UI_ID g_idPartButton_active_pressed_red;   // 0x007d786c
extern UI_ID g_idPartButton_disabled_over_green;   // 0x007d7874
extern UI_ID g_idPartButton_idle_red;   // 0x007d787c
extern UI_ID g_idPartButton_disabled_red;   // 0x007d7884
extern UI_ID g_idPartButton_pressed_red;   // 0x007d7898
extern UI_ID g_idPartButton_idle_green;   // 0x007d78ac
extern UI_ID g_idPartButton_disabled_over_alpha;   // 0x007d78ba
extern UI_ID g_idPartButton_active_blue;   // 0x007d78c0
extern UI_ID g_idPartButton_state;   // 0x007d78c2
extern UI_ID g_idPartButton_pressed_green;   // 0x007d78c8
extern UI_ID g_idPartButton_active_pressed_green;   // 0x007d78d4
extern UI_ID g_idPartButton_active_over_green;   // 0x007d78dc
extern UI_ID g_idPartButton_active_over_red;   // 0x007d78de
extern UI_ID g_idPartButton_pressed_alpha;   // 0x007d78e8

static inline void UI_SetFloatValue(Element* pElement, Property eProperty, float fValue) {
    float fCopy = fValue;
    pElement->SetProperty(eProperty, *(PropertyValue*)&fCopy, 2);
}

static inline void UI_CopyColourValue(Element* pFrom, Element* pTo, const PropertyKey& kKey, Property eTo) {
    UI_SetFloatValue(pTo, eTo, pFrom->GetProperty(kKey, 2, 0, 0).m_fFloat);
}

bool __cdecl UI_WidgetButton_UpdateStateColor(Element* pElement, int iProperty, int iA, int iB, Element* pSource) {   // 0x00639e60
    Element* pText = pElement->Get58(g_idPartButton_text_ptr);
    PropertyKey kState;
    kState.m_id = g_idPartButton_state;
    int iState = pElement->GetProperty(kState, 1, 0, 0).m_iInteger;
    if (iState == 1) {
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_idle_red;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804D);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_idle_green;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804E);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_idle_blue;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804F);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_idle_alpha;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF8050);
        }
    } else if (iState == 2) {
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_disabled_red;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804D);
        }
        {
            PropertyKey kKey;
            kKey.m_id = g_idPartButton_disabled_green;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804E);
        }
        {
            PropertyKey kKey;
            kKey.m_id = g_idPartButton_disabled_blue;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804F);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_disabled_alpha;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF8050);
        }
    } else if (iState == 4) {
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_active_red;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804D);
        }
        {
            PropertyKey kKey;
            kKey.m_id = g_idPartButton_active_green;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804E);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_active_blue;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804F);
        }
        pText->SetPropertyFloat((Property)0xFFFF8050, pElement->GetPropertyFloat((unsigned short)g_idPartButton_active_alpha, 0));
    }
    pText->UpdateSceneColour();
    pText->UpdateSceneNodeIfShown(false);
    return true;
}

bool __cdecl UI_WidgetButton_UpdateOverColor(Element* pElement, int iProperty, int iA, int iB, Element* pSource) {   // 0x0063a140
    Element* pText = pElement->Get58(g_idPartButton_text_ptr);
    PropertyKey kState;
    kState.m_id = g_idPartButton_state;
    int iState = pElement->GetProperty(kState, 1, 0, 0).m_iInteger;
    if (iState == 1) {
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_over_red;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804D);
        }
        {
            PropertyKey kKey;
            kKey.m_id = g_idPartButton_over_green;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804E);
        }
        {
            PropertyKey kKey;
            kKey.m_id = g_idPartButton_over_blue;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804F);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_over_alpha;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF8050);
        }
    } else if (iState == 2) {
        {
            PropertyKey kKey;
            kKey.m_id = g_idPartButton_disabled_over_red;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804D);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_disabled_over_green;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804E);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_disabled_over_blue;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804F);
        }
        {
            PropertyKey kKey;
            kKey.m_id = g_idPartButton_disabled_over_alpha;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF8050);
        }
    } else if (iState == 4) {
        {
            PropertyKey kKey;
            kKey.m_id = g_idPartButton_active_over_red;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804D);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_active_over_green;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804E);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_active_over_blue;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804F);
        }
        pText->SetPropertyFloat((Property)0xFFFF8050, pElement->GetPropertyFloat((unsigned short)g_idPartButton_active_over_alpha, 0));
    }
    pText->UpdateSceneColour();
    pText->UpdateSceneNodeIfShown(false);
    return true;
}

bool __cdecl UI_WidgetButton_UpdatePressedColor(Element* pElement, int iProperty, int iA, int iB, Element* pSource) {   // 0x0063a430
    Element* pText = pElement->Get58(g_idPartButton_text_ptr);
    PropertyKey kState;
    kState.m_id = g_idPartButton_state;
    int iState = pElement->GetProperty(kState, 1, 0, 0).m_iInteger;
    if (iState == 1) {
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_pressed_red;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804D);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_pressed_green;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804E);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_pressed_blue;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804F);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_pressed_alpha;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF8050);
        }
    } else if (iState == 2) {
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_disabled_pressed_red;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804D);
        }
        {
            PropertyKey kKey;
            kKey.m_id = g_idPartButton_disabled_pressed_green;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804E);
        }
        {
            PropertyKey kKey;
            kKey.m_id = g_idPartButton_disabled_pressed_blue;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804F);
        }
        {
            PropertyKey kKey;
            kKey.m_id = g_idPartButton_disabled_pressed_alpha;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF8050);
        }
    } else if (iState == 4) {
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_active_pressed_red;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804D);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_active_pressed_green;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804E);
        }
        {
            PropertyKey kKey = *(PropertyKey*)&g_idPartButton_active_pressed_blue;
            UI_CopyColourValue(pElement, pText, kKey, (Property)0xFFFF804F);
        }
        pText->SetPropertyFloat((Property)0xFFFF8050, pElement->GetPropertyFloat((unsigned short)g_idPartButton_active_pressed_alpha, 0));
    }
    if (g_pWorldController->m_pSoundMenuClick) {
        g_pWorldController->m_pSoundMenuClick->Play(0, g_pWorldController->m_pAudioController->m_ucVolumeMaster, 1.0f, true);
    }
    pText->UpdateSceneColour();
    pText->UpdateSceneNodeIfShown(false);
    return true;
}
