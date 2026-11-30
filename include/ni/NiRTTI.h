// NetImmerse 4.0 run-time type information.
#ifndef NI_RTTI_H
#define NI_RTTI_H

class NiRTTI {
public:
    NiRTTI(const char* pcName, const NiRTTI* pkBaseRTTI);
    ~NiRTTI();
};

// NetImmerse's own macros: one m_RTTI object per class.
#define NiImplementRootRTTI(classname) \
    const NiRTTI classname::m_RTTI(#classname, 0);
#define NiImplementRTTI(classname, baseclassname) \
    const NiRTTI classname::m_RTTI(#classname, &baseclassname::m_RTTI);

#endif // NI_RTTI_H
