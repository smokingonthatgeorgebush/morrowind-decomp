// The UI palette: the colour each palette property stands for.
#include <game/ui.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>

extern const NiPoint3 g_kPaletteBlack;   // 0x007de804
extern const NiPoint3 g_kPaletteWhite;   // 0x007de818

// A font colour as 0-1 components. VC6 inlines this in the first 36 font
// colour cases of UI_GetPaletteColour and calls it (0x00581320) in the last
// 13, once the function's inlining budget runs out. The masked locals here and
// the FontColor reference in each case size it so the switch to calls falls
// on the same case as in the original.
class PaletteColor : public NiPoint3 {
public:
    PaletteColor(unsigned int uiR, unsigned int uiG, unsigned int uiB) {
        unsigned int uiR8 = uiR & 0xFF;
        unsigned int uiG8 = uiG & 0xFF;
        unsigned int uiB8 = uiB & 0xFF;
        x = uiR8 * (1.0f / 255.0f);
        y = uiG8 * (1.0f / 255.0f);
        z = uiB8 * (1.0f / 255.0f);
    }
};

NiPoint3& UI_GetPaletteColour(NiPoint3& kOut, UI_ID idProperty) {
    MenuController* pMenuController = g_pWorldController->m_pMenuController;
    switch (idProperty) {
    case UI_PROPERTY_BLACK_COLOR:
        return kOut = g_kPaletteBlack;
    case UI_PROPERTY_WHITE_COLOR:
        return kOut = g_kPaletteWhite;
    case UI_PROPERTY_NORMAL_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_NORMAL];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_NORMAL_OVER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_NORMAL_OVER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_NORMAL_PRESSED_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_NORMAL_PRESSED];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_ACTIVE_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_ACTIVE];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_ACTIVE_OVER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_ACTIVE_OVER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_ACTIVE_PRESSED_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_ACTIVE_PRESSED];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_DISABLED_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_DISABLED];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_DISABLED_OVER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_DISABLED_OVER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_DISABLED_PRESSED_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_DISABLED_PRESSED];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_LINK_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_LINK];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_LINK_OVER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_LINK_OVER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_LINK_PRESSED_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_LINK_PRESSED];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_JOURNAL_LINK_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_JOURNAL];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_JOURNAL_LINK_OVER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_JOURNAL_OVER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_JOURNAL_LINK_PRESSED_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_JOURNAL_PRESSED];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_JOURNAL_TOPIC_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_JOURNAL_TOPIC];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_JOURNAL_TOPIC_OVER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_JOURNAL_TOPIC_OVER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_JOURNAL_TOPIC_PRESSED_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_JOURNAL_TOPIC_PRESSED];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_JOURNAL_FINISHED_QUEST_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_JOURNAL_FINISHED_QUEST_TOPIC];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_JOURNAL_FINISHED_QUEST_OVER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_JOURNAL_FINISHED_QUEST_TOPIC_OVER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_JOURNAL_FINISHED_QUEST_PRESSED_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_JOURNAL_FINISHED_QUEST_TOPIC_PRESSED];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_ANSWER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_ANSWER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_ANSWER_OVER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_ANSWER_OVER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_ANSWER_PRESSED_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_ANSWER_PRESSED];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_HEADER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_HEADER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_NOTIFY_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_NOTIFY];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_BIG_NORMAL_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_BIG_NORMAL];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_BIG_NORMAL_OVER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_BIG_NORMAL_OVER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_BIG_NORMAL_PRESSED_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_BIG_NORMAL_PRESSED];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_BIG_LINK_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_BIG_LINK];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_BIG_LINK_OVER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_BIG_LINK_OVER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_BIG_LINK_PRESSED_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_BIG_LINK_PRESSED];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_BIG_ANSWER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_BIG_ANSWER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_BIG_ANSWER_OVER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_BIG_ANSWER_OVER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_BIG_ANSWER_PRESSED_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_BIG_ANSWER_PRESSED];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_BIG_HEADER_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_BIG_HEADER];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_BIG_NOTIFY_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_BIG_NOTIFY];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_BACKGROUND_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_BACKGROUND];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_FOCUS_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_FOCUS];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_HEALTH_NPC_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_NPC_HEALTH];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_HEALTH_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_HEALTH];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_MAGIC_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_MAGIC];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_FATIGUE_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_FATIGUE];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_MISC_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_MISC];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_WEAPON_FILL_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_WEAPON_FILL];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_MAGIC_FILL_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_MAGIC_FILL];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_POSITIVE_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_POSITIVE];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_NEGATIVE_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_NEGATIVE];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    case UI_PROPERTY_COUNT_COLOR:
        {
            FontColor& kColor = pMenuController->m_akFontColors[FONT_COLOR_COUNT];
            return kOut = PaletteColor(kColor.m_iR, kColor.m_iG, kColor.m_iB);
        }
    default:
        return kOut = NiPoint3(0.5f, 0.5f, 0.5f);
    }
}
