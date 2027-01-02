// The end of character creation: the player is rebuilt from the choices made and
// the game starts.
#include <game/actor.h>
#include <game/magic_instance.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/ui.h>
#include <game/vector3.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuBirthSign;    // 0x007d2908

void UI_CloseStatMenu();                                                             // 0x00626280
void UI_CloseMagicMenu();                                                            // 0x005e13a0
void CellChangeToName(Vector3 kPosition, Vector3 kOrientation, const char* pcCell);  // 0x0045c970

bool __cdecl UI_FinishBirthSignMenu(int iA, int iB, int iC, int iD, int iE) {   // 0x005a9150
    if (!iA) return true;
    g_pWorldController->m_pMagicInstanceController->RetireMagicCastedByActor(g_pWorldController->GetMobilePlayer()->m_pReference);
    g_pWorldController->m_pMagicInstanceController->ProcessInstances(0.0f);
    ((NPCInstance*)g_pWorldController->GetMobilePlayer()->m_pNPCInstance)->m_pNPC->m_sLevel = 1;
    ((NPCInstance*)g_pWorldController->GetMobilePlayer()->m_pNPCInstance)->m_pNPC->AutoCalculate();
    g_pWorldController->GetMobilePlayer()->InitializeFromInstance();
    g_pWorldController->GetMobilePlayer()->ActivateAbilities();
    g_pWorldController->m_pMagicInstanceController->ProcessInstances(0.0f);
    g_pWorldController->m_pMagicInstanceController->ProcessInstances(0.0f);
    g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = 0;
    UI_CloseStatMenu();
    UI_CloseMagicMenu();
    Element* pMenu = UI_FindMenu(g_idMenuBirthSign);
    if (pMenu) delete pMenu;
    if (!g_pWorldController->m_pMenuController->m_pMenuInputController->m_bChargenBirthsignDone) {
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_bChargenBirthsignDone = true;
    }
    UI_RequestMenuModeOff(g_idMenuBirthSign);
    if (g_pWorldController->m_abFlagUnknownE4[2]) {
        Vector3 kPosition(-10198.942f, -71534.18f, 232.0f);
        Vector3 kOrientation = NiPoint3::ZERO;
        kOrientation.z = 0.7853982f;
        CellChangeToName(kPosition, kOrientation, "Seyda Neen -2, -9");
    }
    return true;
}
