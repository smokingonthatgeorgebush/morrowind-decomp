// The menu input controller: keyboard repeat.
#include <game/input_controller.h>
#include <game/ui.h>
#include <game/world_controller.h>

void MenuInputController::FlushBufferedTextEvents() {
    g_pWorldController->m_pInputController->FlushKeyboardInput();
    m_iRepeatKeyCode = 0;
}
