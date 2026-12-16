// Race/sex menu: the hair and face "next/previous" buttons cycle an index.
// NOT MATCHING YET (0x0060ba40, 0x0060bad0): both come out one byte long (141 vs 140).
// The original loads the fifth parameter into edx before "cmp edx,[eax]" and, in the
// decrement path, keeps the count in eax; tried local vs global list pointer, ++/--
// vs +=1, int vs unsigned index, and three operand orders for the comparison.
#include <game/ui.h>

struct CycleList { unsigned int m_uiUnknown0; unsigned int m_uiCount; };

extern UI_ID g_idMenuRaceSex;                                // 0x007d57c8
extern UI_ID g_idMenuRaceSex_ChangeHairbuttonForward;        // 0x007d577c
extern UI_ID g_idMenuRaceSex_ChangeFacebuttonForward;        // 0x007d581c
extern CycleList* g_pRaceSexHairList;                        // 0x007d57b4
extern unsigned int g_iRaceSexHairIndex;                     // 0x007d5908
extern CycleList* g_pRaceSexFaceList;                        // 0x007d57e0
extern unsigned int g_iRaceSexFaceIndex;                     // 0x007d58d4

void FUN_0060b170();   // 0x0060b170
void FUN_0060b480();   // 0x0060b480

bool UI_RaceSexChangeFace(Element* pSource, int iB, int iC, int iD, Element* pTarget) {
    Element* pMenu = UI_FindMenu(g_idMenuRaceSex);
    if (pMenu && pSource) {
        PropertyKey kKey = *(PropertyKey*)&g_idMenuRaceSex_ChangeFacebuttonForward;
        PropertyValue kValue = pMenu->GetProperty(kKey, 8, 0, 0);
        if (pTarget == (Element*)kValue.m_pPointer) {
            if (g_pRaceSexHairList) { g_iRaceSexHairIndex++; if (g_iRaceSexHairIndex >= g_pRaceSexHairList->m_uiCount) g_iRaceSexHairIndex = 0; FUN_0060b170(); }
        } else {
            if (g_pRaceSexHairList) { g_iRaceSexHairIndex--; if ((int)g_iRaceSexHairIndex < 0) g_iRaceSexHairIndex = g_pRaceSexHairList->m_uiCount - 1; FUN_0060b170(); }
        }
    }
    return true;
}

bool UI_RaceSexChangeHair(Element* pSource, int iB, int iC, int iD, Element* pTarget) {
    Element* pMenu = UI_FindMenu(g_idMenuRaceSex);
    if (pMenu && pSource) {
        PropertyKey kKey = *(PropertyKey*)&g_idMenuRaceSex_ChangeHairbuttonForward;
        PropertyValue kValue = pMenu->GetProperty(kKey, 8, 0, 0);
        if (pTarget == (Element*)kValue.m_pPointer) {
            if (g_pRaceSexFaceList) { g_iRaceSexFaceIndex++; if (g_iRaceSexFaceIndex >= g_pRaceSexFaceList->m_uiCount) g_iRaceSexFaceIndex = 0; FUN_0060b480(); }
        } else {
            if (g_pRaceSexFaceList) { g_iRaceSexFaceIndex--; if ((int)g_iRaceSexFaceIndex < 0) g_iRaceSexFaceIndex = g_pRaceSexFaceList->m_uiCount - 1; FUN_0060b480(); }
        }
    }
    return true;
}
