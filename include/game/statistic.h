// TES3::Statistic: a base/current value pair used for attributes, skills,
// health, magicka and fatigue. Code 0x00401000-0x004012d5 (statistic.cpp).
#ifndef GAME_STATISTIC_H
#define GAME_STATISTIC_H

#include <mw/common.h>

class Statistic {
public:
    Statistic();                        // 0x0051f960
    Statistic(float value);
    ~Statistic();
    float GetBase() const;
    float GetCurrentDirect() const { return m_current; }   // without the virtual call
    virtual float GetCurrent() const;   // vtable 0x00746464, slot 0
    void ModBaseWithCaps(float delta, bool capLow, bool capHigh);
    void ModCurrentWithCaps(float delta, bool capLow, bool capAtBase, bool capHigh);
    void SetBase(float value);
    void SetCurrentCapped(float value, bool capped);
    void SetBaseAndCurrent(float value);
    void SetCurrentToBase();
    // Raises base and current together; the same code as
    // SkillStatistic::ModSkillCapped.
    void ModBaseAndCurrentCapped(float delta, bool capLow, bool capHigh);   // 0x00401060
    float GetNormalized();
protected:
    float m_base;     // +0x04
    float m_current;  // +0x08
};
MW_ASSERT_SIZE(Statistic, 0xC);

class SkillStatistic : public Statistic {
public:
    SkillStatistic();                                   // 0x0054ca40
    ~SkillStatistic();                                  // 0x00439850
    void ModSkillCapped(float delta, bool capLow, bool capHigh);
    // 0 major, 1 minor, 2 misc. Out of line (0x004eee40, shared by identical
    // getters elsewhere).
    unsigned int GetSkillType();
    unsigned int m_uiSkillType;   // +0x0C
};

#endif // GAME_STATISTIC_H
