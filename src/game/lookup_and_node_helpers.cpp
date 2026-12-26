// Two small helpers. Class and member names are working names.

extern "C" {
__declspec(dllimport) int __stdcall lstrlenA(const char* pcString);
__declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int uiCodePage, unsigned long uiFlags,
    const char* pcSource, int iSourceLength, unsigned short* pwDest, int iDestLength);
}

struct TypedObject {
    int GetType();                              // 0x006b6e20
};

// LoadScreenManager::IsMoviePlaying (load_screen_manager.h), out of line.
class TypedOwner {
public:
    int IsTypeTwoOrThree();                     // 0x0050fc90
    void* m_pField00;
    TypedObject* m_pObject;                     // +0x04
};

int TypedOwner::IsTypeTwoOrThree() {
    if (m_pObject && (m_pObject->GetType() == 2 || m_pObject->GetType() == 3)) return 1;
    return 0;
}

void AppendWideString(unsigned short** ppwOut, const char* pcSource) {   // 0x004f7070
    int iLength = lstrlenA(pcSource);
    unsigned short* pwOut = *ppwOut;
    if (iLength) iLength = MultiByteToWideChar(0, 0, pcSource, iLength, pwOut, iLength);
    pwOut[iLength] = 0;
    *ppwOut += iLength + 1;
}
