// The repeating timers.
#include <game/periodic_timers.h>
#include <game/world_controller.h>

// NOT MATCHING YET (0x0053a200): the original calls insert (0x0053a580) for the
// third push_back; ours inlines it. The rest is the same.
// One more inline call in the constructor gives the original code, for example a
// setter for the first timer only; no natural form found. Tried setters for all
// three, helpers for the assignments or the pushes, insert and clear.
PeriodicTimers::PeriodicTimers() {
    m_kFiveSeconds = PeriodicTimer(5.0f);
    m_kThreeSeconds = PeriodicTimer(3.0f);
    m_kOneSecond = PeriodicTimer(1.0f);
    m_kTimers.push_back(m_kFiveSeconds);
    m_kTimers.push_back(m_kThreeSeconds);
    m_kTimers.push_back(m_kOneSecond);
}

PeriodicTimers::~PeriodicTimers() {
    if (m_kTimers.size()) {
        for (std::list<PeriodicTimer>::iterator it = m_kTimers.begin(); it != m_kTimers.end(); ++it) (*it).Reset();
    }
    m_kTimers.clear();
}

// NOT MATCHING YET (0x0053a460): the original keeps a separate "return false"
// after the found block (92 bytes against 90). Tried: several loop shapes, the
// frame time in a local, and a second `return false` inside the found block.
// (Maintenance round) also tried an inline tick helper and an else branch.
// Retried with a goto out of the search to a found block (90 bytes at best).
bool PeriodicTimers::Advance(const PeriodicTimer& kTimer) {
    PeriodicTimer* pTimer = 0;
    if (m_kTimers.size()) {
        for (std::list<PeriodicTimer>::iterator it = m_kTimers.begin(); it != m_kTimers.end(); ++it) {
            if ((*it).m_fInterval == kTimer.m_fInterval) {
                pTimer = &*it;
                break;
            }
        }
    }
    if (pTimer) {
        pTimer->m_fElapsed += g_pWorldController->m_fDeltaTime;
        if (pTimer->m_fElapsed >= pTimer->m_fInterval) {
            pTimer->m_fElapsed = 0.0f;
            return true;
        }
    }
    return false;
}
