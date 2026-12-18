// TES3::MouseController, as far as used here.
#ifndef GAME_MOUSE_CONTROLLER_H
#define GAME_MOUSE_CONTROLLER_H

#include <ni/NiNode.h>
#include <ni/NiPoint3.h>

// The cursor's node, as far as its translation.
struct CursorNode {
    char m_pad00[0x30];
    NiPoint3 m_kTranslate;                       // +0x30
};

class MouseController {
public:
    // Picks the cursor shown; -1 hides it. Working name.
    void SetCursor(int iCursor, int iUnknown);   // 0x00408620

    void SetDepth(float fDepth);                 // 0x00408760: working name
    void SetPosition(int iX, int iY);            // 0x00408790: working name
    void Move(int iDeltaX, int iDeltaY);         // 0x00408820: working name

    char m_pad00[0x18];
    float m_fCursorX;                            // +0x18: working name
    float m_fUnknown1C;                          // +0x1C
    float m_fCursorY;                            // +0x20: working name
    float m_fMinX;                               // +0x24
    float m_fUnknown28;                          // +0x28
    float m_fMinY;                               // +0x2C
    float m_fMaxX;                               // +0x30
    float m_fUnknown34;                          // +0x34
    float m_fMaxY;                               // +0x38
    NiNode* m_pCursorNode;                       // +0x3C
};

#endif // GAME_MOUSE_CONTROLLER_H
