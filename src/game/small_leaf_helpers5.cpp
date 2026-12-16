// Counted-reference smart pointer wrappers on classes that are not identified yet; names are
// working names.
#include <ni/NiRefObject.h>

struct PointerBoxA {
    NiPointer<NiRefObject> m_spObject;          // +0x00
    PointerBoxA(NiRefObject* pObject);          // 0x0040a840
};

PointerBoxA::PointerBoxA(NiRefObject* pObject) : m_spObject(pObject) {}

struct PointerBoxB {
    NiPointer<NiRefObject> m_spObject;          // +0x00
    PointerBoxB(const PointerBoxB& rOther);     // 0x0049bc80
};

PointerBoxB::PointerBoxB(const PointerBoxB& rOther) : m_spObject(rOther.m_spObject.m_pObject) {}

struct PointerBoxC {
    NiPointer<NiRefObject> m_spObject;          // +0x00
    NiPointer<NiRefObject>& Set(NiRefObject* pObject);   // 0x00471b00
};

NiPointer<NiRefObject>& PointerBoxC::Set(NiRefObject* pObject) {
    return m_spObject = pObject;
}

// Resets of global state, working names.
extern int g_iUnknown7CEAB0;
extern int g_iUnknown7B88C0;
extern int g_iUnknown7D8D98;
extern int g_iUnknown7D8D9C;

void ResetUnknown7CEAB0() {                     // 0x004f7200
    g_iUnknown7CEAB0 = -1;
}

void ResetUnknown7B88C0() {                     // 0x005f2170
    g_iUnknown7B88C0 = -1;
}

void __stdcall SetUnknown7D8D98(int iFirst, int iSecond) {   // 0x00660c20
    g_iUnknown7D8D98 = iFirst;
    g_iUnknown7D8D9C = iSecond;
}

struct PointerBoxD {
    NiPointer<NiRefObject> m_spObject;          // +0x00
    NiPointer<NiRefObject>& Assign(const PointerBoxD& rOther);   // 0x00490bf0
};

NiPointer<NiRefObject>& PointerBoxD::Assign(const PointerBoxD& rOther) {
    if (m_spObject.m_pObject != rOther.m_spObject.m_pObject) {
        if (m_spObject.m_pObject) m_spObject.m_pObject->DecRefCount();
        m_spObject.m_pObject = rOther.m_spObject.m_pObject;
        if (m_spObject.m_pObject) m_spObject.m_pObject->IncRefCount();
    }
    return m_spObject;
}
