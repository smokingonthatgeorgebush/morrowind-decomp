// TES3::MouseController, as far as used here.
#ifndef GAME_MOUSE_CONTROLLER_H
#define GAME_MOUSE_CONTROLLER_H

class MouseController {
public:
    // Picks the cursor shown; -1 hides it. Working name.
    void SetCursor(int iCursor, int iUnknown);   // 0x00408620
};

#endif // GAME_MOUSE_CONTROLLER_H
