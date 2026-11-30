// Morrowind UI element IDs. Each menu source file registers the names of its
// elements at start-up and keeps the returned id in a file-local variable.
#ifndef GAME_UI_ID_H
#define GAME_UI_ID_H

typedef short UI_ID;
UI_ID UI_RegisterID(const char* pcName);   // 0x0058df10 (MWSE: TES3_ui_registerID)

#define UI_DECLARE_ID(name) static UI_ID s_id##name = UI_RegisterID(#name);
#define UI_DECLARE_ID_STR(var, string) static UI_ID s_id##var = UI_RegisterID(string);

#endif // GAME_UI_ID_H
