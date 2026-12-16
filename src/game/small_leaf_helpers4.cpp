// Small getters that return a counted reference by value, on classes that are not identified
// yet; names are working names.
#include <ni/NiRefObject.h>

struct HolderA {
    char m_pad00[0x3C];
    NiPointer<NiRefObject> m_spObject;          // +0x3C
    NiPointer<NiRefObject> GetObject();         // 0x004090E0
};

NiPointer<NiRefObject> HolderA::GetObject() {
    return NiPointer<NiRefObject>(m_spObject.m_pObject);
}

struct HolderB {
    char m_pad00[0x8];
    NiPointer<NiRefObject> m_spObject;          // +0x08
    NiPointer<NiRefObject> GetObject();         // 0x00412820
};

NiPointer<NiRefObject> HolderB::GetObject() {
    return NiPointer<NiRefObject>(m_spObject.m_pObject);
}

struct HolderC {
    char m_pad00[0x2C];
    NiPointer<NiRefObject> m_spObject;          // +0x2C
    NiPointer<NiRefObject> GetObject();         // 0x0042EB10
};

NiPointer<NiRefObject> HolderC::GetObject() {
    return NiPointer<NiRefObject>(m_spObject.m_pObject);
}

struct HolderD {
    char m_pad00[0xC];
    NiPointer<NiRefObject> m_spObject;          // +0x0C
    NiPointer<NiRefObject> GetObject();         // 0x00439790
};

NiPointer<NiRefObject> HolderD::GetObject() {
    return NiPointer<NiRefObject>(m_spObject.m_pObject);
}

struct HolderE {
    char m_pad00[0x58];
    NiPointer<NiRefObject> m_spObject;          // +0x58
    NiPointer<NiRefObject> GetObject();         // 0x00473910
};

NiPointer<NiRefObject> HolderE::GetObject() {
    return NiPointer<NiRefObject>(m_spObject.m_pObject);
}

struct HolderF {
    char m_pad00[0x5C];
    NiPointer<NiRefObject> m_spObject;          // +0x5C
    NiPointer<NiRefObject> GetObject();         // 0x00473C60
};

NiPointer<NiRefObject> HolderF::GetObject() {
    return NiPointer<NiRefObject>(m_spObject.m_pObject);
}

struct HolderG {
    char m_pad00[0x30];
    NiPointer<NiRefObject> m_spObject;          // +0x30
    NiPointer<NiRefObject> GetObject();         // 0x004C97A0
};

NiPointer<NiRefObject> HolderG::GetObject() {
    return NiPointer<NiRefObject>(m_spObject.m_pObject);
}

struct HolderH {
    NiPointer<NiRefObject> m_spObject;          // +0x00
    NiPointer<NiRefObject> GetObject();         // 0x00430F70
};

NiPointer<NiRefObject> HolderH::GetObject() {
    return NiPointer<NiRefObject>(m_spObject.m_pObject);
}

struct HolderI {
    char m_pad00[0x20];
    NiPointer<NiRefObject> m_aspObjects[1];     // +0x20
    NiPointer<NiRefObject> GetObject(int iIndex);   // 0x00439760
};

NiPointer<NiRefObject> HolderI::GetObject(int iIndex) {
    return NiPointer<NiRefObject>(m_aspObjects[iIndex].m_pObject);
}

struct HolderJ {
    NiPointer<NiRefObject> m_aspObjects[1];     // +0x00
    NiPointer<NiRefObject> GetObject(int iIndex);   // 0x004773d0
};

NiPointer<NiRefObject> HolderJ::GetObject(int iIndex) {
    return NiPointer<NiRefObject>(m_aspObjects[iIndex].m_pObject);
}

struct HolderK {
    NiPointer<NiRefObject> m_aspObjects[5];     // +0x00
    int m_iCurrent;                             // +0x14
    NiPointer<NiRefObject> GetCurrent();        // 0x00593640
};

NiPointer<NiRefObject> HolderK::GetCurrent() {
    return NiPointer<NiRefObject>(m_aspObjects[m_iCurrent].m_pObject);
}
