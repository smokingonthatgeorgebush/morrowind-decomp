// TES3::Game: the renderer-side game object.
#include <game/game.h>

void Game::ClearTarget() {
    if (m_pTooltipTarget) {
        m_pTooltipTarget = 0;
        m_pPlayerTarget = 0;
    }
}
