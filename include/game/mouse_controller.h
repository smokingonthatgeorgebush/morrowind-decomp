// TES3::MouseController, as far as used here.
#ifndef GAME_MOUSE_CONTROLLER_H
#define GAME_MOUSE_CONTROLLER_H

class MouseController {
public:
    // Picks the cursor shown; -1 hides it. Working name.
    void SetCursor(int iCursor, int iUnknown);   // 0x00408620

    char m_pad00[0x18];
    float m_fCursorX;                            // +0x18: working name
    float m_fUnknown1C;                          // +0x1C
    float m_fCursorY;                            // +0x20: working name
};

#endif // GAME_MOUSE_CONTROLLER_H
