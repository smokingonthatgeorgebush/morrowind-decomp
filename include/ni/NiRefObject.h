// NetImmerse 4.0 reference counting: NiRefObject and the NiPointer smart
// pointer. Inline behaviour reconstructed from Morrowind.exe:
//   DecRefCount():  m_uiRefCount--; if (m_uiRefCount == 0) delete this;   (virtual dtor in slot 0)
//   NiPointer=(p):  release the old object if it differs, take a reference on the new one
// The linker keeps one out-of-line DecRefCount for the whole game (0x00404630).
#ifndef NI_REFOBJECT_H
#define NI_REFOBJECT_H

class NiRefObject {
public:
    NiRefObject();
    virtual ~NiRefObject();
    void IncRefCount() { m_uiRefCount++; }
    void DecRefCount() {
        // two statements, as in NetImmerse: the same code as "if (--n == 0)",
        // but it uses more of VC6's inlining budget, which decides where the
        // compiler stops inlining it (CameraHelper's destructor shows this)
        m_uiRefCount--;
        if (m_uiRefCount == 0) delete this;
    }
    unsigned int m_uiRefCount;   // +0x04
};

template <class T> class NiPointer {
public:
    NiPointer(T* pObject = (T*)0) {
        m_pObject = pObject;
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject) m_pObject->DecRefCount();
    }
    NiPointer<T>& operator=(T* pObject) {
        if (m_pObject != pObject) {
            if (m_pObject) m_pObject->DecRefCount();
            m_pObject = pObject;
            if (m_pObject) m_pObject->IncRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

#endif // NI_REFOBJECT_H
