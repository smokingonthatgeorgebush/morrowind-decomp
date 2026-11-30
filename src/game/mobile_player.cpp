// TES3 MobilePlayer: bounty and vanity camera state.
#include <mw/common.h>

void FUN_006266d0();   // UpdateStatsPane (MWSE)

class Unknown598 {   // object at MobilePlayer +0x598
public:
    int FUN_00532df0(const char* pcName);
    void FUN_0055bd90(int iValue);
    void FUN_0055bbd0(int iDelta);
};

class Unknown244 {
public:
    void FUN_00542530(int iState);   // set the vanity state
    char m_pad00[0xEC];
    int m_iVanityState;   // +0xEC
};

class MobilePlayer {
public:
    int GetBounty();
    void SetBounty(int iValue);
    void ModBounty(int iDelta);
    int GetVanityState();
    void SetVanityState(int iState);

    char m_pad000[0x244];
    Unknown244* m_p244;    // +0x244
    char m_pad248[0x598 - 0x248];
    Unknown598* m_p598;    // +0x598
    char m_pad59C[0x688 - 0x59C];
    int m_iVanityTimer;    // +0x688
};

int MobilePlayer::GetBounty() { return m_p598->FUN_00532df0("bounty"); }

void MobilePlayer::SetBounty(int iValue) {
    m_p598->FUN_0055bd90(iValue);
    FUN_006266d0();
}

void MobilePlayer::ModBounty(int iDelta) {
    m_p598->FUN_0055bbd0(iDelta);
    FUN_006266d0();
}

int MobilePlayer::GetVanityState() {
    if (!m_p244) return 0;
    return m_p244->m_iVanityState;
}

void MobilePlayer::SetVanityState(int iState) {
    if (m_p244) {
        if (!iState) m_iVanityTimer = iState;
        m_p244->FUN_00542530(iState);
    }
}
