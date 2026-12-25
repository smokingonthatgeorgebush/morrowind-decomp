// Taking the race menu's preview head and hair out of its scene. Function names
// are working names; the class layouts cover only what is used here.

class NiRefObject {
public:
    virtual ~NiRefObject();
    void DecRef() {
        if (--m_iRefCount == 0) delete this;
    }
    int m_iRefCount;                                // +0x04
};

class NiNode;

class NiAVObject : public NiRefObject {
public:
    char m_pad08[0x18 - 0x08];
    NiNode* m_pParent;                              // +0x18
};

class NiAVObjectPtr {
public:
    ~NiAVObjectPtr() {
        if (m_pObject) m_pObject->DecRef();
    }
    void Clear() {
        if (m_pObject) {
            m_pObject->DecRef();
            m_pObject = 0;
        }
    }
    NiAVObject* m_pObject;
};

class NiNode {
public:
#define UNUSED4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
    UNUSED4(A) UNUSED4(B) UNUSED4(C) UNUSED4(D) UNUSED4(E) UNUSED4(F) UNUSED4(G) UNUSED4(H) UNUSED4(I)
    virtual void J0();
    virtual void J1();
    virtual NiAVObjectPtr DetachChild(NiAVObject* pChild);   // slot 0x98
};

struct AttachmentSource {
    void Release(int iHandle, int iFirst, int iSecond);   // 0x004a1d80
};

extern NiAVObjectPtr g_spRaceSexHead;               // 0x007d580c: working name
extern NiAVObjectPtr g_spRaceSexHair;               // 0x007d57f8: working name
extern AttachmentSource* g_pRaceSexHeadPart;        // 0x007d58b8: working name
extern AttachmentSource* g_pRaceSexHairPart;        // 0x007d58b0: working name

// NOT MATCHING YET (0x0060b5a0): 8 bytes short; the original releases the global node in
// the same lea/dec form as the temporary, ours decrements it in memory. The
// real NiPointer gives that form for temporaries only.
void UI_RaceSexReleaseHead() {   // 0x0060b5a0: the hair hangs from the head
    if (g_spRaceSexHead.m_pObject && g_spRaceSexHead.m_pObject->m_pParent) g_spRaceSexHead.m_pObject->m_pParent->DetachChild(g_spRaceSexHead.m_pObject);
    if (g_spRaceSexHair.m_pObject && g_spRaceSexHair.m_pObject->m_pParent) g_spRaceSexHair.m_pObject->m_pParent->DetachChild(g_spRaceSexHair.m_pObject);
    g_spRaceSexHead.Clear();
    if (g_pRaceSexHeadPart) g_pRaceSexHeadPart->Release(0, 0, 0);
}

// NOT MATCHING YET (0x0060b670): 8 bytes short, the same release. Tried local copies,
// a static release and a set method.
void UI_RaceSexReleaseHair() {   // 0x0060b670
    if (g_spRaceSexHair.m_pObject && g_spRaceSexHair.m_pObject->m_pParent) g_spRaceSexHair.m_pObject->m_pParent->DetachChild(g_spRaceSexHair.m_pObject);
    g_spRaceSexHair.Clear();
    if (g_pRaceSexHairPart) g_pRaceSexHairPart->Release(0, 0, 0);
}
