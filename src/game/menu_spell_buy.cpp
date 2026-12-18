// Buying a spell from the spell service list. Function names are working names.
#include <game/data_handler.h>
#include <game/magic.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuDialog;                        // 0x007d3442
extern UI_ID g_idMenuServiceSpells_Actor;           // 0x007d6194
extern UI_ID g_idMenuServiceSpells_Spell;           // 0x007d61c0
extern UI_ID g_idMenuServiceSpells;                 // 0x007d6208

class UI_Merchant {
public:
    int GetBuyPrice(int iValue, int iUnknown);      // 0x0052aa50: working name
};

class UI_SoundPlayer {
public:
    void Play(BaseObject* pSound, int iA, int iB);  // 0x00411050: working name
};

void __cdecl UI_RemoveSpellFromList(Spell* pSpell); // 0x005e3d10: working name
bool __cdecl UI_DialogKeyHandler(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x00727b50: working name
void __cdecl UI_SetupServiceSpells(MobileActor* pActor);   // 0x00616360: working name

bool __cdecl UI_BuySpell(Element* pElement, int iEvent, int iData0, int iData1, Element* pSource) {   // 0x00616690
    Element* pMenu = UI_FindMenu(g_idMenuServiceSpells);
    if (pMenu) {
        PropertyKey kActor = *(PropertyKey*)&g_idMenuServiceSpells_Actor;
        MobileActor* pActor = (MobileActor*)pMenu->GetProperty(kActor, 8, 0, 0).m_pPointer;
        if (pActor) {
            PropertyKey kSpell = *(PropertyKey*)&g_idMenuServiceSpells_Spell;
            Spell* pSpell = (Spell*)pSource->GetProperty(kSpell, 8, 0, 0).m_pPointer;
            if (pSpell) {
                int iValue = (int)(g_pWorldController->GetFloatGameSetting(0x1D2) * pSpell->m_usMagickaCost);
                unsigned int uiPrice = ((UI_Merchant*)pActor)->GetBuyPrice(iValue, 1);
                if (uiPrice <= (unsigned int)g_pWorldController->GetMobilePlayer()->GetGoldHeld()) {
                    NPC* pNPC = ((NPCInstance*)g_pWorldController->GetMobilePlayer()->m_pNPCInstance)->m_pNPC;
                    pNPC->AddSpell(pSpell);
                    g_pWorldController->GetMobilePlayer()->ModGoldHeld(-(int)uiPrice);
                    BaseObject* pGold = g_pDataHandler->m_pNonDynamicData->ResolveObject("gold_001");
                    ((UI_SoundPlayer*)g_pWorldController)->Play(pGold, 0, 0);
                    pActor->m_iBarterGold += uiPrice;
                    UI_RemoveSpellFromList(pSpell);
                    Element* pList = UI_FindMenu(g_idMenuServiceSpells);
                    if (pList) delete pList;
                    Element* pDialog = UI_FindMenu(g_idMenuDialog);
                    UI_ReenableMenuDialog();
                    if (pDialog) UI_DialogKeyHandler(pDialog, 0, 0, 0, pDialog);
                    UI_SetupServiceSpells(pActor);
                }
            }
        }
    }
    return true;
}
