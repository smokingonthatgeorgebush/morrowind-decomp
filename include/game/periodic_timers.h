// A set of repeating timers advanced by the frame time, one for each interval
// (the AI asks it whether a periodic check is due). Working names throughout.
#ifndef GAME_PERIODIC_TIMERS_H
#define GAME_PERIODIC_TIMERS_H

#include <mw/common.h>
#include <list>

struct PeriodicTimer {
    PeriodicTimer() {
        m_fElapsed = 0.0f;
        m_fInterval = 0.0f;
        m_bSet = false;
    }
    PeriodicTimer(float fInterval) {
        m_fElapsed = 0.0f;
        m_bSet = true;
        m_fInterval = fInterval;
    }
    ~PeriodicTimer() { Reset(); }
    void Reset() {
        if (m_bSet) {
            m_bSet = false;
            m_fElapsed = 0.0f;
            m_fInterval = 0.0f;
        }
    }

    bool m_bSet;          // +0x00
    float m_fElapsed;     // +0x04
    float m_fInterval;    // +0x08
};

class PeriodicTimers {
public:
    PeriodicTimers();                                  // 0x0053a200
    ~PeriodicTimers();                                 // 0x0053a370
    // Advances the timer with kTimer's interval; true once each time it
    // comes round.
    bool Advance(const PeriodicTimer& kTimer);         // 0x0053a460

    std::list<PeriodicTimer> m_kTimers;   // +0x00
    PeriodicTimer m_kFiveSeconds;         // +0x0C
    PeriodicTimer m_kThreeSeconds;        // +0x18
    PeriodicTimer m_kOneSecond;           // +0x24
};
MW_ASSERT_OFFSET(PeriodicTimers, m_kOneSecond, 0x24);

extern PeriodicTimers g_kPeriodicTimers;   // 0x007cfb20: working name

#endif // GAME_PERIODIC_TIMERS_H
