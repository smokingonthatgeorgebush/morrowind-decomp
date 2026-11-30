// Small methods of Game, MenuInputController, MagicEffect and the UI timer.
#include <mw/common.h>
#include <time.h>

class Game {
public:
    void ClearTarget();
    char m_pad00[0xE8];
    void* m_pTargetNode;   // +0xE8
    void* m_pTarget;       // +0xEC
};

void Game::ClearTarget() {
    if (m_pTarget != NULL) {
        m_pTarget = NULL;
        m_pTargetNode = NULL;
    }
}

class InputController {
public:
    void FUN_00406920();   // flush buffered keyboard input
};
class WorldControllerInput {
public:
    char m_pad00[0x4C];
    InputController* m_pInputController;   // +0x4C
};
extern WorldControllerInput* g_pWorldController;

class MenuInputController {
public:
    void FlushBufferedTextEvents();
    char m_pad00[0x5C];
    int m_iBufferedText;   // +0x5C
};

void MenuInputController::FlushBufferedTextEvents() {
    g_pWorldController->m_pInputController->FUN_00406920();
    m_iBufferedText = 0;
}

extern const char* DAT_0079259c[];   // default sounds per magic school, 4 per school

class MagicEffect {
public:
    const char* GetCastSoundID();
    const char* GetBoltSoundID();
    const char* GetHitSoundID();
    const char* GetAreaSoundID();
    char m_pad00[0x5C];
    char m_szCastSound[0x7C - 0x5C];   // +0x5C
    char m_szBoltSound[0x9C - 0x7C];   // +0x7C
    char m_szHitSound[0xBC - 0x9C];    // +0x9C
    char m_szAreaSound[0xEC - 0xBC];   // +0xBC
    int m_iSchool;                     // +0xEC
};

const char* MagicEffect::GetCastSoundID() {
    if (m_szCastSound[0]) return m_szCastSound;
    return DAT_0079259c[m_iSchool * 4];
}

const char* MagicEffect::GetBoltSoundID() {
    if (m_szBoltSound[0]) return m_szBoltSound;
    return DAT_0079259c[m_iSchool * 4 + 1];
}

const char* MagicEffect::GetHitSoundID() {
    if (m_szHitSound[0]) return m_szHitSound;
    return DAT_0079259c[m_iSchool * 4 + 2];
}

const char* MagicEffect::GetAreaSoundID() {
    if (m_szAreaSound[0]) return m_szAreaSound;
    return DAT_0079259c[m_iSchool * 4 + 3];
}

class UITimer {
public:
    void TimingUpdate();
    char m_pad00[0x70];
    clock_t m_tLastUpdate;   // +0x70
};

void UITimer::TimingUpdate() { m_tLastUpdate = clock(); }
