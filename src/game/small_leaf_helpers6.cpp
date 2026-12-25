// Small helpers that forward to named callees, on classes that are not identified yet; class and
// member names are working names.
#include <game/iterated_list.h>
#include <game/load_screen_manager.h>
#include <game/object.h>
#include <game/ni_matrix.h>

struct LoadScreenOwner {
    char m_pad00[0x108];
    LoadScreenManager* m_pLoadScreen;           // +0x108
    void ClearMovie();                          // 0x00419650
};

void LoadScreenOwner::ClearMovie() {
    if (m_pLoadScreen) m_pLoadScreen->ClearMovieState(1);
}

struct ListFlagSetter {
    char m_pad00[8];
    IteratedList* m_pList;                      // +0x08
    void* FindData(void* pData);                // 0x00438f00
};

void* ListFlagSetter::FindData(void* pData) {
    for (IteratedList::Node* p = m_pList->GetFirst(); p; p = m_pList->GetNext()) {
        if (p->m_pData && p->m_pData == pData) return p;
    }
    return 0;
}

struct ListOwner38 {
    char m_pad00[8];
    IteratedList* m_pList;                      // +0x08
    void SetFlag24ForAll(bool bValue);          // 0x00438ed0
};

struct ListEntry24 {
    char m_pad00[0x24];
    bool m_bFlag;                               // +0x24
};

void ListOwner38::SetFlag24ForAll(bool bValue) {
    for (IteratedList::Node* p = m_pList->GetFirst(); p; p = m_pList->GetNext()) {
        ListEntry24* pEntry = (ListEntry24*)p->m_pData;
        if (pEntry) pEntry->m_bFlag = bValue;
    }
}

struct MatrixHolder2C {
    char m_pad00[0x2C];
    NiMatrix3 m_kMatrix;                        // +0x2C
    void SetMatrix(const NiMatrix3& rMatrix);   // 0x0050e020
};

void MatrixHolder2C::SetMatrix(const NiMatrix3& rMatrix) {
    m_kMatrix.Assign(rMatrix);
}
