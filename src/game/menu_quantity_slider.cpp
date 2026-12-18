// Moving the quantity menu's slider. Function names are working names.
#include <game/string_buffer.h>
#include <game/ui.h>

extern "C" __declspec(dllimport) int sprintf(char* pcBuffer, const char* pcFormat, ...);
extern UI_ID g_idMenuQuantity_amount;               // 0x007d52c8
extern UI_ID g_idMenuQuantity_iamount;              // 0x007d52ec
extern UI_ID g_idMenuQuantity_scrollbar;            // 0x007d52ee
extern UI_ID g_idMenuQuantity_type;                 // 0x007d533c
extern UI_ID g_idPartScrollBar_current;             // 0x007d8078

bool __cdecl UI_QuantitySliderChange(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource) {   // 0x00603b00
    Element* pTop = pElement->GetTopLevelParent();
    Element* pAmount = pTop->FindChild(g_idMenuQuantity_amount);
    Element* pScrollbar = pTop->FindChild(g_idMenuQuantity_scrollbar);
    PropertyKey kCurrent;
    kCurrent.m_id = g_idPartScrollBar_current;
    int iValue = pScrollbar->GetProperty(kCurrent, 1, 0, 0).m_iInteger + 1;
    pTop->TimingUpdate();
    PropertyKey kType = *(PropertyKey*)&g_idMenuQuantity_type;
    if (pTop->GetProperty(kType, 1, 0, 0).m_iInteger) {
        if (pScrollbar->GetPropertyType((Property)(unsigned short)g_idPartScrollBar_current) == 2) {
            PropertyKey kFloat;
            kFloat.m_id = g_idPartScrollBar_current;
            iValue = (int)(pScrollbar->GetProperty(kFloat, 2, 0, 0).m_fFloat + 1.0f);
        }
        PropertyKey kAmount = *(PropertyKey*)&g_idMenuQuantity_iamount;
        int iAmount = pTop->GetProperty(kAmount, 1, 0, 0).m_iInteger;
        int iOffset = 50 - iValue;
        if (iAmount < 0) iAmount += iOffset;
        else iAmount -= iOffset;
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBuffer, "%i", iAmount);
        pAmount->SetText(pcBuffer);
    } else {
        if (pScrollbar->GetPropertyType((Property)(unsigned short)g_idPartScrollBar_current) == 2) {
            PropertyKey kFloat;
            kFloat.m_id = g_idPartScrollBar_current;
            iValue = (int)(pScrollbar->GetProperty(kFloat, 2, 0, 0).m_fFloat + 1.0f);
        }
        pTop->SetProperty((Property)(unsigned short)g_idMenuQuantity_iamount, iValue, 1);
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBuffer, "%i", iValue);
        pAmount->SetText(pcBuffer);
    }
    pTop->PerformLayout(1);
    return true;
}
