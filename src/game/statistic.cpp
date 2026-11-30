#include <mw/common.h>

class Statistic {
public:
    Statistic(float value);
    ~Statistic();
    float GetBase() const;
    virtual float GetCurrent() const;
private:
    float m_base;     // +0x04
    float m_current;  // +0x08
};
MW_ASSERT_SIZE(Statistic, 0xC);

Statistic::Statistic(float value) {
    m_base = value;
    m_current = value;
}
Statistic::~Statistic() {}
float Statistic::GetBase() const { return m_base; }
float Statistic::GetCurrent() const { return m_current < 0.0f ? 0.0f : m_current; }
