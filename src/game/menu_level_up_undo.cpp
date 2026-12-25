// Taking back one of the three attributes picked on the level up menu.
// Function names are working names.
#include <game/mobile.h>
#include <game/statistic.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern "C" __declspec(dllimport) int sprintf(char* pcBuffer, const char* pcFormat, ...);
extern UI_ID g_idMenuLevelUp_FirstAttributes;       // 0x007d3e28
extern UI_ID g_idMenuLevelUp_SecondAttributes;      // 0x007d3e34
extern UI_ID g_idMenuLevelUp_attributenumber;       // 0x007d3e68
extern UI_ID g_idMenuLevelUp_IconList;              // 0x007d3fb6
extern UI_ID g_idMenuLevelUp_ListNumber;            // 0x007d3ff4
extern int g_iLevelUpPicked;                        // 0x007d4000

class UI_LevelUpIcon {
public:
    void ReturnTo(Element* pList);                  // 0x00583340: working name
};
class UI_Statistic {
public:
    float GetRatio();                               // 0x00401030
};

static inline PropertyValue UI_NullValue() {
    PropertyValue kValue;
    kValue.m_pPointer = 0;
    return kValue;
}

bool __cdecl UI_LevelUpUndoPick(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource) {   // 0x005db100
    Element* pTop = pSource->GetTopLevelParent();
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    if (!pTop) return true;
    {
        pTop->TimingUpdate();
        PropertyKey kNumber = *(PropertyKey*)&g_idMenuLevelUp_attributenumber;
        if (pSource->GetProperty(kNumber, 8, 0, 0).m_pPointer) {
            PropertyKey kFirst = *(PropertyKey*)&g_idMenuLevelUp_FirstAttributes;
            g_iLevelUpPicked--;
            Element* pList = (Element*)pSource->GetProperty(kFirst, 8, 0, 0).m_pPointer;
            PropertyKey kAttribute = *(PropertyKey*)&g_idMenuLevelUp_attributenumber;
            Element* pAttribute = (Element*)pSource->GetProperty(kAttribute, 8, 0, 0).m_pPointer;
            pSource->SetProperty((Property)(unsigned short)g_idMenuLevelUp_FirstAttributes, UI_NullValue(), 1);
            pSource->SetProperty((Property)(unsigned short)g_idMenuLevelUp_attributenumber, UI_NullValue(), 1);
            pSource->SetProperty((Property)(unsigned short)g_idMenuLevelUp_FirstAttributes, UI_NullValue(), 1);
            pSource->SetProperty((Property)(unsigned short)g_idMenuLevelUp_SecondAttributes, UI_NullValue(), 1);
            pSource->SetProperty((Property)(unsigned short)g_idMenuLevelUp_IconList, UI_NullValue(), 1);
            ((UI_LevelUpIcon*)pSource)->ReturnTo(pList);
            PropertyValue kTen;
            kTen.m_iInteger = 0xA;
            pSource->SetProperty(UI_PROPERTY_BORDER, kTen, 1);
            pList->SetProperty((Property)(unsigned short)g_idMenuLevelUp_IconList, UI_NullValue(), 1);
            PropertyKey kList = *(PropertyKey*)&g_idMenuLevelUp_ListNumber;
            int i = pAttribute->GetProperty(kList, 1, 0, 0).m_iInteger;
            int iValue = (int)((UI_Statistic*)&g_pWorldController->GetMobilePlayer()->m_akAttributes[i])->GetRatio();
            sprintf(pcBuffer, "%s %d", g_pWorldController->GetGameSettingValue(GMST_sAttributeStrength + i), iValue);
            pAttribute->SetText(pcBuffer);
            pTop->PerformLayout(1);
        }
    }
    return true;
}
