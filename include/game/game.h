// TES3::Game: the renderer-side game object.
#ifndef GAME_GAME_H
#define GAME_GAME_H

#include <mw/common.h>

class Game {
public:
    void RenderNextFrame(int iRenderType);   // 0x0041be90
};

extern Game* g_pGame;   // 0x007c6cdc (MWSE: TES3_GAME_IMAGE)

#endif // GAME_GAME_H
