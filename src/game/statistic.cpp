// TES3 Statistic: a base/current value pair used for attributes, skills,
// health, magicka and fatigue. 0x00401000-0x004012d5.
#include <windows.h>   // min/max macros
#include <iostream>    // the original file included it: its static init objects follow the code
#include <mw/common.h>

class Statistic {
public:
    Statistic(float value);
    ~Statistic();
    float GetBase() const;
    virtual float GetCurrent() const;
    void ModBaseWithCaps(float delta, bool capLow, bool capHigh);
    void ModCurrentWithCaps(float delta, bool capLow, bool capAtBase, bool capHigh);
    void SetBase(float value);
    void SetCurrentCapped(float value, bool capped);
    void SetBaseAndCurrent(float value);
    void SetCurrentToBase();
    float GetNormalized();
protected:
    float m_base;     // +0x04
    float m_current;  // +0x08
};
MW_ASSERT_SIZE(Statistic, 0xC);

class SkillStatistic : public Statistic {
public:
    void ModSkillCapped(float delta, bool capLow, bool capHigh);
};

Statistic::Statistic(float value) {   // not an initializer list: VC6 then stores the vtable first
    m_base = value;
    m_current = value;
}

Statistic::~Statistic() {}

float Statistic::GetBase() const { return m_base; }

float Statistic::GetCurrent() const { return m_current < 0.0f ? 0.0f : m_current; }

void SkillStatistic::ModSkillCapped(float delta, bool capLow, bool capHigh) {
    bool limit = false;
    if (capHigh) {
        limit = true;
        if (m_base >= 100.0f) limit = true;
        else if (m_current != m_base) limit = false;
    }
    ModBaseWithCaps(delta, capLow, capHigh);
    ModCurrentWithCaps(delta, capLow, limit, limit);
}

void Statistic::ModBaseWithCaps(float delta, bool capLow, bool capHigh) {
    m_base += delta;
    if (m_base < 0.0f && capLow) {
        m_base = 0.0f;
    }
    if (m_base > 100.0f && capHigh) {
        m_base = 100.0f;
    }
}

void Statistic::ModCurrentWithCaps(float delta, bool capLow, bool capAtBase, bool capHigh) {
    float value = delta + m_current;
    if (capLow && value < 0.0f) {
        m_current = min(max(value, m_current), 0.0f);
    } else if (capAtBase && value > m_base) {
        m_current = max(min(value, m_current), m_base);
    } else {
        if (capHigh && value > 100.0f) {
            value = 100.0f;
        }
        m_current = value;
    }
}

void Statistic::SetBase(float value) { m_base = value; }

void Statistic::SetCurrentCapped(float value, bool capped) {
    m_current = value;
    if (capped) {
        if (value < 0.0f) {
            m_current = 0.0f;
        }
        if (m_current > m_base) {
            m_current = m_base;
        }
    }
}

void Statistic::SetBaseAndCurrent(float value) {
    m_base = value;
    m_current = value;
}

void Statistic::SetCurrentToBase() { m_current = m_base; }

float Statistic::GetNormalized() {
    if (m_base == 0.0f) {
        return 1.0f;
    }
    return GetCurrent() / m_base;
}
