// Answering a class generation question. Function names are working names.
#include <stdio.h>
#include <game/class.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/reference.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

struct QuizSettings {
    const char* GetSettingText(int iID);            // 0x0040f930
};

extern UI_ID g_idMenuQuestionAnswer;                // 0x007d5570
extern UI_ID g_idMenuQuestionAnswer_question;       // 0x007d5504
extern int g_iCombatAnswers;                        // 0x007d5580
extern int g_iMagicAnswers;                         // 0x007d53d8
extern int g_iStealthAnswers;                       // 0x007d53b8
extern int g_iClassQuestion;                        // 0x007d5574
extern char g_acLevelUpClassIconPath[];             // 0x007d53f8

void __cdecl UI_AskClassQuestion(int iQuestion);    // 0x006049c0: working name
void __cdecl UI_CloseAndForget(Element* pMenu);     // 0x00595870: working name
const char* __cdecl UI_PickGeneratedClass();        // 0x00605390: working name
void __cdecl UI_ShowClassImage(char* pcPath);       // 0x005b1530: working name

bool UI_AnswerClassQuestion(Element* pElement) {   // 0x00605240
    Element* pMenu = UI_FindMenu(g_idMenuQuestionAnswer);
    PropertyKey kQuestion = *(PropertyKey*)&g_idMenuQuestionAnswer_question;
    switch (pElement->GetProperty(kQuestion, 1, 0, 0).m_iInteger) {
    case 1:
        g_iCombatAnswers++;
        break;
    case 2:
        g_iMagicAnswers++;
        break;
    case 3:
        g_iStealthAnswers++;
        break;
    }
    g_pDataHandler->RemoveSound(0, g_pWorldController->GetMobilePlayer()->m_pReference);
    if (g_iClassQuestion < 10) {
        UI_AskClassQuestion(++g_iClassQuestion);
        UI_CloseAndForget(pMenu);
        return true;
    }
    const char* pcID = UI_PickGeneratedClass();
    if (pcID) {
        Class* pClass = g_pDataHandler->m_pNonDynamicData->FindClass(pcID);
        if (!pClass) {
            ReportWarning("Unable to locate Class '%s'.", pcID);
            return true;
        }
        NPC* pNPC = ((NPCInstance*)g_pWorldController->GetMobilePlayer()->m_pNPCInstance)->m_pNPC;
        pNPC->SetClassID(pcID);
        char* pcBuffer = g_kThreadSafeStringBuffer.GetForThread();
        sprintf(pcBuffer, "%s %s", ((QuizSettings*)g_pWorldController)->GetSettingText(0x268), pClass->GetObjectID());
        Element* pQuestion = UI_FindMenu(g_idMenuQuestionAnswer);
        if (pQuestion) {
            delete pQuestion;
        }
        UI_ShowClassImage(g_acLevelUpClassIconPath);
    }
    return true;
}
