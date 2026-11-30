// Small methods of Game and MagicEffect.
#include <mw/common.h>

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

