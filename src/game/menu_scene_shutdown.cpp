// Releasing the two scene nodes a menu window draws into. Function names are
// working names; the class layouts cover only what is used here.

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

class SceneRenderer {
public:
    void FUN_004a1d80(int iA, int iB, int iC);      // 0x004a1d80
};

extern NiAVObjectPtr g_spMenuSceneA;                // 0x007d580c: working name
extern NiAVObjectPtr g_spMenuSceneB;                // 0x007d57f8: working name
extern SceneRenderer* g_pMenuRendererA;             // 0x007d58b8: working name
extern SceneRenderer* g_pMenuRendererB;             // 0x007d58b0: working name

// NOT MATCHING YET (0x0060b5a0): 8 bytes short; the original releases the global node in
// the same lea/dec form as the temporary, ours decrements it in memory.
void ShutdownWindowsFirst() {   // 0x0060b5a0
    if (g_spMenuSceneA.m_pObject && g_spMenuSceneA.m_pObject->m_pParent) g_spMenuSceneA.m_pObject->m_pParent->DetachChild(g_spMenuSceneA.m_pObject);
    if (g_spMenuSceneB.m_pObject && g_spMenuSceneB.m_pObject->m_pParent) g_spMenuSceneB.m_pObject->m_pParent->DetachChild(g_spMenuSceneB.m_pObject);
    g_spMenuSceneA.Clear();
    if (g_pMenuRendererA) g_pMenuRendererA->FUN_004a1d80(0, 0, 0);
}

// NOT MATCHING YET (0x0060b670): 8 bytes short, the same release. Tried local copies,
// a static release and a set method.
void ShutdownWindowsSecond() {   // 0x0060b670
    if (g_spMenuSceneB.m_pObject && g_spMenuSceneB.m_pObject->m_pParent) g_spMenuSceneB.m_pObject->m_pParent->DetachChild(g_spMenuSceneB.m_pObject);
    g_spMenuSceneB.Clear();
    if (g_pMenuRendererB) g_pMenuRendererB->FUN_004a1d80(0, 0, 0);
}
