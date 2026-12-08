// SetValue of the two maps that store their values by value. Each is a
// NiTMapBase instantiation; they are declared here as their own classes.
#include <ni/NiTMap.h>

// One magic effect of a source on a reference, as far as copied here.
struct MagicEffectInstance {
    int m_aiData[14];
};

class MagicEffectInstanceMap : public NiTMapBase<unsigned int, MagicEffectInstance> {
public:
    virtual void SetValue(Item* pkItem, unsigned int uiKey, MagicEffectInstance kInstance);   // 0x0051a450
};

// Powers by the time they were last used.
class PowerUseMap : public NiTMapBase<void*, double> {
public:
    virtual void SetValue(Item* pkItem, void* pPower, double dTime);   // 0x0052e2a0
};

void MagicEffectInstanceMap::SetValue(Item* pkItem, unsigned int uiKey, MagicEffectInstance kInstance) {
    pkItem->m_key = uiKey;
    pkItem->m_val = kInstance;
}

void PowerUseMap::SetValue(Item* pkItem, void* pPower, double dTime) {
    pkItem->m_key = pPower;
    pkItem->m_val = dTime;
}
