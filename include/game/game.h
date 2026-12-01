// TES3::Game: the renderer-side game object.
#ifndef GAME_GAME_H
#define GAME_GAME_H

#include <mw/common.h>

class Reference;

class Game {
public:
    void RenderNextFrame(int iRenderType);   // 0x0041be90
    void ClearTarget();                      // 0x0041cd00

    void* m_pVTable;                         // +0x00: Game has a vtable of its own (MWSE Game_vTable)
    char m_pad004[0xE4 - 4];                 // MWSE Game; not declared yet
    void* m_pPlayerTargetPick;               // +0xE4: NiPick
    Reference* m_pPlayerTarget;              // +0xE8
    Reference* m_pTooltipTarget;             // +0xEC
};
MW_ASSERT_OFFSET(Game, m_pPlayerTarget, 0xE8);

extern Game* g_pGame;   // 0x007c6cdc (MWSE: TES3_GAME_IMAGE)

#endif // GAME_GAME_H
