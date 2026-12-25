// The property ids the engine registers a name for: UI_NameProperties
// (ui_property_names.cpp) lists them all. The names are the engine's own, in
// capitals; notes show the few that had to differ. The headings are ours.
// An id is a short, so the ids from 0x8000 up are negative.
#ifndef GAME_UI_PROPERTY_H
#define GAME_UI_PROPERTY_H

enum UI_PropertyID {
    // Errors a property lookup can return.
    UI_PROPERTY_ERR_FAILED = -0x8000,              // 0x8000
    UI_PROPERTY_ERR_SUCCESS = -0x7FFF,             // 0x8001
    UI_PROPERTY_ERR_NULL_POINTER = -0x7FFE,        // 0x8002
    UI_PROPERTY_ERR_DOES_NOT_EXIST = -0x7FFD,      // 0x8003
    UI_PROPERTY_ERR_CANT_LOAD_MODEL = -0x7FFC,     // 0x8004
    UI_PROPERTY_ERR_VALUE_IS_POINTER = -0x7FFB,    // 0x8005
    UI_PROPERTY_ERR_BAD_POINTER_TYPE = -0x7FFA,    // 0x8006
    UI_PROPERTY_ERR_FREE_MEMORY = -0x7FF9,         // 0x8007
    UI_PROPERTY_ERR_INCORRECT_TYPE = -0x7FF8,      // 0x8008

    // Identity, layout and position.
    UI_PROPERTY_ID = -0x7FF7,                      // 0x8009
    UI_PROPERTY_NAME = -0x7FF6,                    // 0x800A
    UI_PROPERTY_BORDER = -0x7FF5,                  // 0x800B
    UI_PROPERTY_BORDER_TOP = -0x7FF4,              // 0x800C
    UI_PROPERTY_BORDER_LEFT = -0x7FF3,             // 0x800D
    UI_PROPERTY_BORDER_BOTTOM = -0x7FF2,           // 0x800E
    UI_PROPERTY_BORDER_RIGHT = -0x7FF1,            // 0x800F
    UI_PROPERTY_PADDING = -0x7FF0,                 // 0x8010
    UI_PROPERTY_PADDING_TOP = -0x7FEF,             // 0x8011
    UI_PROPERTY_PADDING_BOTTOM = -0x7FEE,          // 0x8012
    UI_PROPERTY_PADDING_LEFT = -0x7FED,            // 0x8013
    UI_PROPERTY_PADDING_RIGHT = -0x7FEC,           // 0x8014
    UI_PROPERTY_TYPE = -0x7FEB,                    // 0x8015
    UI_PROPERTY_FONT = -0x7FEA,                    // 0x8016
    UI_PROPERTY_POINTER = -0x7FE9,                 // 0x8017
    UI_PROPERTY_X_LOC = -0x7FE8,                   // 0x8018
    UI_PROPERTY_Y_LOC = -0x7FE7,                   // 0x8019
    UI_PROPERTY_ABS_X = -0x7FE6,                   // 0x801A
    UI_PROPERTY_ABS_Y = -0x7FE5,                   // 0x801B
    UI_PROPERTY_Y_VISIBLE = -0x7FE4,               // 0x801C
    UI_PROPERTY_NODE_MIN_X = -0x7FE1,              // 0x801F
    UI_PROPERTY_NODE_MAX_X = -0x7FE0,              // 0x8020
    UI_PROPERTY_NODE_MIN_Y = -0x7FDF,              // 0x8021
    UI_PROPERTY_NODE_MAX_Y = -0x7FDE,              // 0x8022
    UI_PROPERTY_CLIP_MIN_X = -0x7FDB,              // 0x8025
    UI_PROPERTY_CLIP_MAX_X = -0x7FDA,              // 0x8026
    UI_PROPERTY_CLIP_MIN_Y = -0x7FD9,              // 0x8027
    UI_PROPERTY_CLIP_MAX_Y = -0x7FD8,              // 0x8028
    UI_PROPERTY_MID_X = -0x7FD7,                   // 0x8029
    UI_PROPERTY_MID_Y = -0x7FD6,                   // 0x802A
    UI_PROPERTY_WIDTH = -0x7FD5,                   // 0x802B
    UI_PROPERTY_HEIGHT = -0x7FD4,                  // 0x802C
    UI_PROPERTY_MIN_WIDTH = -0x7FD3,               // 0x802D
    UI_PROPERTY_MIN_HEIGHT = -0x7FD2,              // 0x802E
    UI_PROPERTY_MAX_WIDTH = -0x7FD1,               // 0x802F
    UI_PROPERTY_MAX_HEIGHT = -0x7FD0,              // 0x8030
    UI_PROPERTY_EXTRA_DATA = -0x7FCF,              // 0x8031

    // Events, state and behaviour.
    UI_PROPERTY_IDLE = -0x7FCE,                    // 0x8032
    UI_PROPERTY_OVER = -0x7FCD,                    // 0x8033
    UI_PROPERTY_PRESSED = -0x7FCC,                 // 0x8034
    UI_PROPERTY_CLICK = -0x7FCB,                   // 0x8035
    UI_PROPERTY_SCROLL_UP = -0x7FCA,               // 0x8036
    UI_PROPERTY_SCROLL_DOWN = -0x7FC9,             // 0x8037
    UI_PROPERTY_DOUBLE_CLICK = -0x7FC8,            // 0x8038
    UI_PROPERTY_STILL_IDLE = -0x7FC7,              // 0x8039
    UI_PROPERTY_STILL_OVER = -0x7FC6,              // 0x803A
    UI_PROPERTY_STILL_PRESSED_OUTSIDE = -0x7FC5,   // 0x803B
    UI_PROPERTY_STILL_PRESSED = -0x7FC4,           // 0x803C
    UI_PROPERTY_RELEASE = -0x7FC3,                 // 0x803D
    UI_PROPERTY_KEY = -0x7FC2,                     // 0x803E
    UI_PROPERTY_ENTER = -0x7FC1,                   // 0x803F
    UI_PROPERTY_LEAVE_MENU_MODE = -0x7FC0,         // 0x8040
    UI_PROPERTY_ENTER_MENU_MODE = -0x7FBF,         // 0x8041
    UI_PROPERTY_FOCUS = -0x7FBE,                   // 0x8042
    UI_PROPERTY_UNFOCUS = -0x7FBD,                 // 0x8043
    UI_PROPERTY_UPDATE = -0x7FBC,                  // 0x8044
    UI_PROPERTY_PRE_UPDATE = -0x7FBB,              // 0x8045
    UI_PROPERTY_UPDATE_DISABLE = -0x7FBA,          // 0x8046
    UI_PROPERTY_DESTROY = -0x7FB9,                 // 0x8047
    UI_PROPERTY_FOCUSABLE = -0x7FB8,               // 0x8048
    UI_PROPERTY_HYPERTEXT = -0x7FB7,               // 0x8049
    UI_PROPERTY_OVERRIDE = -0x7FB6,                // 0x804A
    UI_PROPERTY_DRAGABLE = -0x7FB5,                // 0x804B
    UI_PROPERTY_RESIZABLE = -0x7FB4,               // 0x804C

    // Colour, alignment, flow and text.
    UI_PROPERTY_RED = -0x7FB3,                     // 0x804D
    UI_PROPERTY_GREEN = -0x7FB2,                   // 0x804E
    UI_PROPERTY_BLUE = -0x7FB1,                    // 0x804F
    UI_PROPERTY_ALPHA = -0x7FB0,                   // 0x8050
    UI_PROPERTY_USE_GLOBAL_ALPHA = -0x7FAF,        // 0x8051
    UI_PROPERTY_FLOAT = -0x7FAE,                   // 0x8052
    UI_PROPERTY_BREAK = -0x7FAD,                   // 0x8053
    UI_PROPERTY_ALIGN_X = -0x7FAC,                 // 0x8054
    UI_PROPERTY_ALIGN_Y = -0x7FAB,                 // 0x8055
    UI_PROPERTY_CHILDREN_EXPAND = -0x7FAA,         // 0x8056
    UI_PROPERTY_FAMILY = -0x7FA9,                  // 0x8057
    UI_PROPERTY_IS_PART = -0x7FA8,                 // 0x8058
    UI_PROPERTY_FLOW = -0x7FA7,                    // 0x8059
    UI_PROPERTY_REMAINING_X = -0x7FA6,             // 0x805A
    UI_PROPERTY_REMAINING_Y = -0x7FA5,             // 0x805B
    UI_PROPERTY_PRE_PROCESS_SET = -0x7FA4,         // 0x805C
    UI_PROPERTY_POST_PROCESS_SET = -0x7FA3,        // 0x805D
    UI_PROPERTY_PRE_PROCESS_GET = -0x7FA2,         // 0x805E
    UI_PROPERTY_CHILD_OFFSET_X = -0x7FA1,          // 0x805F
    UI_PROPERTY_CHILD_OFFSET_Y = -0x7FA0,          // 0x8060
    UI_PROPERTY_WRAP_TEXT = -0x7F9F,               // 0x8061
    UI_PROPERTY_HELP_MENU = -0x7F9E,               // 0x8062
    UI_PROPERTY_HELP = -0x7F9D,                    // 0x8063
    UI_PROPERTY_SCALE = -0x7F9C,                   // 0x8064
    UI_PROPERTY_JUSTIFY = -0x7F9B,                 // 0x8065
    UI_PROPERTY_USE_PARAGRAPH_HEIGHT = -0x7F9A,    // 0x8066
    UI_PROPERTY_SHUNT_CHILDREN = -0x7F99,          // 0x8067
    UI_PROPERTY_TEXT_INHERIT = -0x7F98,            // 0x8068
    UI_PROPERTY_FILENAME_INHERIT = -0x7F97,        // 0x8069
    UI_PROPERTY_NODE_OFFSET_X = -0x7F96,           // 0x806A
    UI_PROPERTY_NODE_OFFSET_Y = -0x7F95,           // 0x806B
    UI_PROPERTY_DISABLED = -0x7F94,                // 0x806C
    UI_PROPERTY_CHILD_SAME_WIDTH = -0x7F93,        // 0x806D
    UI_PROPERTY_CHILD_SAME_HEIGHT = -0x7F92,       // 0x806E
    UI_PROPERTY_IMAGE_SCALE_X = -0x7F91,           // 0x806F
    UI_PROPERTY_IMAGE_SCALE_Y = -0x7F90,           // 0x8070
    UI_PROPERTY_DONT_CLOSE_CHILDREN = -0x7F8F,     // 0x8071

    // Menus that can be saved and moved.
    UI_PROPERTY_SAVABLE_MENU = -0x7F8E,            // 0x8072
    UI_PROPERTY_MENU_IS_DOCKED = -0x7F8D,          // 0x8073
    UI_PROPERTY_MENU_IS_HOME = -0x7F8C,            // 0x8074
    UI_PROPERTY_MENU_IS_VISIBLE = -0x7F8B,         // 0x8075
    UI_PROPERTY_MOVE_HOME = -0x7F8A,               // 0x8076
    UI_PROPERTY_MOVE_ABROAD = -0x7F89,             // 0x8077
    UI_PROPERTY_MOVED_X = -0x7F88,                 // 0x8078
    UI_PROPERTY_MOVED_Y = -0x7F87,                 // 0x8079
    UI_PROPERTY_MOVED_WIDTH = -0x7F86,             // 0x807A
    UI_PROPERTY_MOVED_HEIGHT = -0x7F85,            // 0x807B
    UI_PROPERTY_HOME_X = -0x7F84,                  // 0x807C
    UI_PROPERTY_HOME_Y = -0x7F83,                  // 0x807D
    UI_PROPERTY_HOME_WIDTH = -0x7F82,              // 0x807E
    UI_PROPERTY_HOME_HEIGHT = -0x7F81,             // 0x807F

    // Left over from the Xbox version.
    UI_PROPERTY_XBOX_BUTTON_A = -0x7F80,           // 0x8080
    UI_PROPERTY_XBOX_BUTTON_B = -0x7F7F,           // 0x8081
    UI_PROPERTY_XBOX_BUTTON_X = -0x7F7E,           // 0x8082
    UI_PROPERTY_XBOX_BUTTON_Y = -0x7F7D,           // 0x8083
    UI_PROPERTY_XBOX_BUTTON_LEFT = -0x7F7C,        // 0x8084
    UI_PROPERTY_XBOX_BUTTON_RIGHT = -0x7F7B,       // 0x8085
    UI_PROPERTY_XBOX_BUTTON_BLACK = -0x7F7A,       // 0x8086
    UI_PROPERTY_XBOX_BUTTON_WHITE = -0x7F79,       // 0x8087
    UI_PROPERTY_XBOX_BUTTON_BACK = -0x7F78,        // 0x8088
    UI_PROPERTY_XBOX_BUTTON_START = -0x7F77,       // 0x8089
    UI_PROPERTY_XBOX_BUTTON_A_RELEASE = -0x7F76,   // 0x808A
    UI_PROPERTY_XBOX_BUTTON_B_RELEASE = -0x7F75,   // 0x808B
    UI_PROPERTY_XBOX_BUTTON_X_RELEASE = -0x7F74,   // 0x808C
    UI_PROPERTY_XBOX_BUTTON_Y_RELEASE = -0x7F73,   // 0x808D
    UI_PROPERTY_XBOX_BUTTON_LEFT_RELEASE = -0x7F72, // 0x808E
    UI_PROPERTY_XBOX_BUTTON_RIGHT_RELEASE = -0x7F71, // 0x808F
    UI_PROPERTY_XBOX_BUTTON_BLACK_RELEASE = -0x7F70, // 0x8090
    UI_PROPERTY_XBOX_BUTTON_WHITE_RELEASE = -0x7F6F, // 0x8091
    UI_PROPERTY_XBOX_BUTTON_BACK_RELEASE = -0x7F6E, // 0x8092
    UI_PROPERTY_XBOX_BUTTON_START_RELEASE = -0x7F6D, // 0x8093
    UI_PROPERTY_XBOX_LEFT_STICK_X = -0x7F6C,       // 0x8094
    UI_PROPERTY_XBOX_LEFT_STICK_Y = -0x7F6B,       // 0x8095
    UI_PROPERTY_XBOX_RIGHT_STICK_X = -0x7F6A,      // 0x8096
    UI_PROPERTY_XBOX_RIGHT_STICK_Y = -0x7F69,      // 0x8097
    UI_PROPERTY_XBOX_FOCUS_CHANGE = -0x7F68,       // 0x8098
    UI_PROPERTY_XBOX_DEFAULT_FOCUS = -0x7F67,      // 0x8099
    UI_PROPERTY_XBOX_FILTER_FOCUS = -0x7F66,       // 0x809A
    UI_PROPERTY_XBOX_MENU_FOCUS = -0x7F65,         // 0x809B
    UI_PROPERTY_XBOX_MENU_FOCUS_X = -0x7F64,       // 0x809C
    UI_PROPERTY_XBOX_MENU_FOCUS_Y = -0x7F63,       // 0x809D
    UI_PROPERTY_XBOX_TEXT_A = -0x7F62,             // 0x809E
    UI_PROPERTY_XBOX_TEXT_B = -0x7F61,             // 0x809F
    UI_PROPERTY_XBOX_TEXT_X = -0x7F60,             // 0x80A0
    UI_PROPERTY_XBOX_TEXT_Y = -0x7F5F,             // 0x80A1
    UI_PROPERTY_XBOX_TEXT_LEFT = -0x7F5E,          // 0x80A2
    UI_PROPERTY_XBOX_TEXT_RIGHT = -0x7F5D,         // 0x80A3
    UI_PROPERTY_XBOX_TEXT_BLACK = -0x7F5C,         // 0x80A4
    UI_PROPERTY_XBOX_TEXT_WHITE = -0x7F5B,         // 0x80A5
    UI_PROPERTY_XBOX_TEXT_BACK = -0x7F5A,          // 0x80A6
    UI_PROPERTY_XBOX_TEXT_START = -0x7F59,         // 0x80A7
    UI_PROPERTY_XBOX_NO_FOCUS_FRAME = -0x7F58,     // 0x80A8
    UI_PROPERTY_XBOX_PAGE_UP = -0x7F57,            // 0x80A9
    UI_PROPERTY_XBOX_PAGE_DOWN = -0x7F56,          // 0x80AA
    UI_PROPERTY_XBOX_PAGE_LEFT = -0x7F55,          // 0x80AB
    UI_PROPERTY_XBOX_PAGE_RIGHT = -0x7F54,         // 0x80AC

    // Focus, cursor and visibility events.
    UI_PROPERTY_LEAVE_FRONT = -0x7F53,             // 0x80AD
    UI_PROPERTY_BECOME_FRONT = -0x7F52,            // 0x80AE
    UI_PROPERTY_CURSOR_SCALE = -0x7F50,            // 0x80B0
    UI_PROPERTY_HIDE = -0x7F4F,                    // 0x80B1
    UI_PROPERTY_SHOW = -0x7F4E,                    // 0x80B2
    UI_PROPERTY_REPEAT_KEYS = -0x7F4D,             // 0x80B3

    // Values: null, element types, sizes, booleans, alignments.
    UI_PROPERTY_NULL = -0x7F4C,                    // 0x80B4
    UI_PROPERTY_MODEL = -0x7F4B,                   // 0x80B5
    UI_PROPERTY_TEXT = -0x7F4A,                    // 0x80B6
    UI_PROPERTY_RECT = -0x7F49,                    // 0x80B7
    UI_PROPERTY_IMAGE = -0x7F48,                   // 0x80B8
    UI_PROPERTY_LAYOUT = -0x7F47,                  // 0x80B9
    UI_PROPERTY_MAX = -0x7F46,                     // 0x80BA
    UI_PROPERTY_MIN = -0x7F45,                     // 0x80BB
    UI_PROPERTY_AUTO = -0x7F44,                    // 0x80BC
    UI_PROPERTY_TRUE = -0x7F43,                    // 0x80BD
    UI_PROPERTY_FALSE = -0x7F42,                   // 0x80BE
    UI_PROPERTY_PARTIAL = -0x7F41,                 // 0x80BF
    UI_PROPERTY_ABSOLUTE = -0x7F40,                // 0x80C0
    UI_PROPERTY_LEFT = -0x7F3F,                    // 0x80C1
    UI_PROPERTY_CENTER = -0x7F3E,                  // 0x80C2
    UI_PROPERTY_RIGHT = -0x7F3D,                   // 0x80C3
    UI_PROPERTY_VISIBILITY_SHOW = -0x7F3C,         // 0x80C4: registered as "show", like 0x80B2
    UI_PROPERTY_VISIBILITY_HIDE = -0x7F3B,         // 0x80C5: registered as "hide", like 0x80B1
    UI_PROPERTY_REMOVE = -0x7F3A,                  // 0x80C6
    UI_PROPERTY_NIF_MODEL = -0x7F38,               // 0x80C8
    UI_PROPERTY_TEXT_MODEL = -0x7F37,              // 0x80C9
    UI_PROPERTY_RECT_MODEL = -0x7F36,              // 0x80CA
    UI_PROPERTY_LEFT_TO_RIGHT = -0x7F35,           // 0x80CB
    UI_PROPERTY_TOP_TO_BOTTOM = -0x7F34,           // 0x80CC
    UI_PROPERTY_INHERIT = -0x7F33,                 // 0x80CD
    UI_PROPERTY_USE_FAMILY = -0x7F32,              // 0x80CE

    // Palette colours.
    UI_PROPERTY_BLACK_COLOR = -0x7F31,             // 0x80CF
    UI_PROPERTY_WHITE_COLOR = -0x7F30,             // 0x80D0
    UI_PROPERTY_NORMAL_COLOR = -0x7F2F,            // 0x80D1
    UI_PROPERTY_NORMAL_OVER_COLOR = -0x7F2E,       // 0x80D2
    UI_PROPERTY_NORMAL_PRESSED_COLOR = -0x7F2D,    // 0x80D3
    UI_PROPERTY_ACTIVE_COLOR = -0x7F2C,            // 0x80D4
    UI_PROPERTY_ACTIVE_OVER_COLOR = -0x7F2B,       // 0x80D5
    UI_PROPERTY_ACTIVE_PRESSED_COLOR = -0x7F2A,    // 0x80D6
    UI_PROPERTY_DISABLED_COLOR = -0x7F29,          // 0x80D7
    UI_PROPERTY_DISABLED_OVER_COLOR = -0x7F28,     // 0x80D8
    UI_PROPERTY_DISABLED_PRESSED_COLOR = -0x7F27,  // 0x80D9
    UI_PROPERTY_LINK_COLOR = -0x7F26,              // 0x80DA
    UI_PROPERTY_LINK_OVER_COLOR = -0x7F25,         // 0x80DB
    UI_PROPERTY_LINK_PRESSED_COLOR = -0x7F24,      // 0x80DC
    UI_PROPERTY_JOURNAL_LINK_COLOR = -0x7F23,      // 0x80DD
    UI_PROPERTY_JOURNAL_LINK_OVER_COLOR = -0x7F22, // 0x80DE
    UI_PROPERTY_JOURNAL_LINK_PRESSED_COLOR = -0x7F21, // 0x80DF
    UI_PROPERTY_JOURNAL_TOPIC_COLOR = -0x7F20,     // 0x80E0
    UI_PROPERTY_JOURNAL_TOPIC_OVER_COLOR = -0x7F1F, // 0x80E1
    UI_PROPERTY_JOURNAL_TOPIC_PRESSED_COLOR = -0x7F1E, // 0x80E2
    UI_PROPERTY_JOURNAL_FINISHED_QUEST_COLOR = -0x7F1D, // 0x80E3
    UI_PROPERTY_JOURNAL_FINISHED_QUEST_OVER_COLOR = -0x7F1C, // 0x80E4
    UI_PROPERTY_JOURNAL_FINISHED_QUEST_PRESSED_COLOR = -0x7F1B, // 0x80E5
    UI_PROPERTY_ANSWER_COLOR = -0x7F1A,            // 0x80E6
    UI_PROPERTY_ANSWER_OVER_COLOR = -0x7F19,       // 0x80E7
    UI_PROPERTY_ANSWER_PRESSED_COLOR = -0x7F18,    // 0x80E8
    UI_PROPERTY_HEADER_COLOR = -0x7F17,            // 0x80E9
    UI_PROPERTY_NOTIFY_COLOR = -0x7F16,            // 0x80EA
    UI_PROPERTY_BIG_NORMAL_COLOR = -0x7F15,        // 0x80EB
    UI_PROPERTY_BIG_NORMAL_OVER_COLOR = -0x7F14,   // 0x80EC
    UI_PROPERTY_BIG_NORMAL_PRESSED_COLOR = -0x7F13, // 0x80ED
    UI_PROPERTY_BIG_LINK_COLOR = -0x7F12,          // 0x80EE
    UI_PROPERTY_BIG_LINK_OVER_COLOR = -0x7F11,     // 0x80EF
    UI_PROPERTY_BIG_LINK_PRESSED_COLOR = -0x7F10,  // 0x80F0
    UI_PROPERTY_BIG_ANSWER_COLOR = -0x7F0F,        // 0x80F1
    UI_PROPERTY_BIG_ANSWER_OVER_COLOR = -0x7F0E,   // 0x80F2
    UI_PROPERTY_BIG_ANSWER_PRESSED_COLOR = -0x7F0D, // 0x80F3
    UI_PROPERTY_BIG_HEADER_COLOR = -0x7F0C,        // 0x80F4
    UI_PROPERTY_BIG_NOTIFY_COLOR = -0x7F0B,        // 0x80F5
    UI_PROPERTY_BACKGROUND_COLOR = -0x7F0A,        // 0x80F6
    UI_PROPERTY_FOCUS_COLOR = -0x7F09,             // 0x80F7
    UI_PROPERTY_HEALTH_NPC_COLOR = -0x7F08,        // 0x80F8
    UI_PROPERTY_HEALTH_COLOR = -0x7F07,            // 0x80F9
    UI_PROPERTY_MAGIC_COLOR = -0x7F06,             // 0x80FA
    UI_PROPERTY_FATIGUE_COLOR = -0x7F05,           // 0x80FB
    UI_PROPERTY_MISC_COLOR = -0x7F04,              // 0x80FC
    UI_PROPERTY_WEAPON_FILL_COLOR = -0x7F03,       // 0x80FD
    UI_PROPERTY_MAGIC_FILL_COLOR = -0x7F02,        // 0x80FE
    UI_PROPERTY_POSITIVE_COLOR = -0x7F01,          // 0x80FF
    UI_PROPERTY_NEGATIVE_COLOR = -0x7F00,          // 0x8100
    UI_PROPERTY_COUNT_COLOR = -0x7EFF,             // 0x8101

    // Elements on the help layer.
    UI_ID_HELP_MENU = -0x7EFB,                     // 0x8105: "HelpMenu"
    UI_ID_CURSOR_ICON = -0x7EFA,                   // 0x8106: "CursorIcon"
    UI_ID_FOCUS_ICON = -0x7EF9                     // 0x8107: "FocusIcon"
};

#endif // GAME_UI_PROPERTY_H
