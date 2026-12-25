// TES3::MouseController, as far as used here.
#ifndef GAME_MOUSE_CONTROLLER_H
#define GAME_MOUSE_CONTROLLER_H

#include <mw/common.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>

// The cursor's node, as far as its translation.
struct CursorNode {
    char m_pad00[0x30];
    NiPoint3 m_kTranslate;                       // +0x30
};

class MouseController {
public:
    MouseController();                           // 0x004080e0
    // The five cursors named in the [Cursors] section of Morrowind.ini. Working names.
    void LoadCursors();                          // 0x00408350
    void LoadCursorModel(int iCursor, const char* pcPath);   // 0x004083d0
    // Picks the cursor shown; -1 hides it. Working name.
    void SetCursor(int iCursor, int iUnknown);   // 0x00408620

    void SetDepth(float fDepth);                 // 0x00408760: working name
    void SetPosition(int iX, int iY);            // 0x00408790: working name
    void Move(int iDeltaX, int iDeltaY);         // 0x00408820: working name

    NiPointer<NiNode> m_aspCursors[5];           // +0x00
    int m_iCursor;                               // +0x14: the one shown; working name
    float m_fCursorX;                            // +0x18: working name
    float m_fUnknown1C;                          // +0x1C
    float m_fCursorY;                            // +0x20: working name
    float m_fMinX;                               // +0x24
    float m_fUnknown28;                          // +0x28
    float m_fMinY;                               // +0x2C
    float m_fMaxX;                               // +0x30
    float m_fUnknown34;                          // +0x34
    float m_fMaxY;                               // +0x38
    NiPointer<NiNode> m_spCursorRoot;            // +0x3C
    NiPointer<NiNode> m_spCursorChildRoot;       // +0x40
    int m_aiUnknown44[3];                        // +0x44
};
MW_ASSERT_OFFSET(MouseController, m_spCursorRoot, 0x3C);

#endif // GAME_MOUSE_CONTROLLER_H
