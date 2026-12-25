// Race/sex menu: the hair and face "next/previous" buttons cycle an index.
#include <game/iterated_list.h>
#include <game/ui.h>

extern UI_ID g_idMenuRaceSex;                                // 0x007d57c8
extern UI_ID g_idMenuRaceSex_ChangeHairbuttonForward;        // 0x007d577c
extern UI_ID g_idMenuRaceSex_ChangeFacebuttonForward;        // 0x007d581c
extern IteratedList* g_pRaceSexFaceList;                     // 0x007d57b4: of BodyPart
extern unsigned int g_iRaceSexFaceIndex;                     // 0x007d5908
extern IteratedList* g_pRaceSexHairList;                     // 0x007d57e0: of BodyPart
extern unsigned int g_iRaceSexHairIndex;                     // 0x007d58d4

// Put the chosen part on the player and on the menu's preview.
void UI_RaceSexApplyFace();                                  // 0x0060b170
void UI_RaceSexApplyHair();                                  // 0x0060b480

bool UI_RaceSexChangeFace(Element* pSource, int iB, int iC, int iD, Element* pTarget) {
    Element* pMenu = UI_FindMenu(g_idMenuRaceSex);
    if (pMenu && pSource) {
        PropertyKey kKey = *(PropertyKey*)&g_idMenuRaceSex_ChangeFacebuttonForward;
        Element* pBound = (Element*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
        if (pTarget == pBound) {
            if (g_pRaceSexFaceList) { g_iRaceSexFaceIndex++; if (g_iRaceSexFaceIndex >= g_pRaceSexFaceList->m_uiCount) g_iRaceSexFaceIndex = 0; UI_RaceSexApplyFace(); }
        } else {
            if (g_pRaceSexFaceList) { g_iRaceSexFaceIndex--; if ((int)g_iRaceSexFaceIndex < 0) g_iRaceSexFaceIndex = g_pRaceSexFaceList->m_uiCount - 1; UI_RaceSexApplyFace(); }
        }
    }
    return true;
}

bool UI_RaceSexChangeHair(Element* pSource, int iB, int iC, int iD, Element* pTarget) {
    Element* pMenu = UI_FindMenu(g_idMenuRaceSex);
    if (pMenu && pSource) {
        PropertyKey kKey = *(PropertyKey*)&g_idMenuRaceSex_ChangeHairbuttonForward;
        Element* pBound = (Element*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
        if (pTarget == pBound) {
            if (g_pRaceSexHairList) { g_iRaceSexHairIndex++; if (g_iRaceSexHairIndex >= g_pRaceSexHairList->m_uiCount) g_iRaceSexHairIndex = 0; UI_RaceSexApplyHair(); }
        } else {
            if (g_pRaceSexHairList) { g_iRaceSexHairIndex--; if ((int)g_iRaceSexHairIndex < 0) g_iRaceSexHairIndex = g_pRaceSexHairList->m_uiCount - 1; UI_RaceSexApplyHair(); }
        }
    }
    return true;
}
