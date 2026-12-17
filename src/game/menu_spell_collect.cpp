// Collecting spells for the magic menu. The function name is a working name.
#include <game/iterated_list.h>
#include <game/magic.h>

extern IteratedList g_kBirthSignColumnD;        // 0x007d4328

void UI_CollectSpells(IteratedList* pList) {    // 0x005dfd00
    if (pList->m_uiCount) {
        int iIndex = 0;
        for (IteratedList::Node* pNode = pList->GetFirst(); pNode; pNode = pList->GetNext()) {
            Spell* pSpell = (Spell*)pNode->m_pData;
            switch (pSpell->m_cCastType) {
            case 1:
                g_kBirthSignColumnD.InsertAtPadded(pSpell, iIndex);
                iIndex++;
                break;
            case 5:
                g_kBirthSignColumnD.InsertAtPadded(pSpell, iIndex);
                break;
            default:
                g_kBirthSignColumnD.InsertAtPadded(pSpell, iIndex);
                break;
            }
        }
    }
}
