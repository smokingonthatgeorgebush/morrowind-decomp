// TES3File: reading records and subrecords, masters and load flags.
#include <string.h>
#include <game/tes3_file.h>

unsigned int TES3File::GetNextSubrecord() {
    if (!m_kCurrentChunkHeader.m_uiTag) {
        if (!m_pIOObject->Read(&m_kCurrentChunkHeader, 8)) {
            memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
            return 0;
        }
    }
    return m_kCurrentChunkHeader.m_uiTag;
}

// Reads the next record header if none is current; inlines GetNextSubrecord.
unsigned int TES3File::GetFirstSubrecord() {
    if (!m_kCurrentFormHeader.m_uiTag) {
        if (!m_pIOObject->Read(&m_kCurrentFormHeader, sizeof(m_kCurrentFormHeader))) {
            memset(&m_kCurrentFormHeader, 0, sizeof(m_kCurrentFormHeader));
            return 0;
        }
        memset(&m_kCurrentChunkHeader, 0, sizeof(m_kCurrentChunkHeader));
        GetNextSubrecord();
    }
    return m_kCurrentFormHeader.m_uiTag;
}

// Master 0 is the file itself.
TES3File* TES3File::GetMaster(unsigned int uiIndex) {
    if (uiIndex <= m_pMasterNames->GetCount()) {
        if (uiIndex == 0) return this;
        return m_ppMasters[uiIndex - 1];
    }
    return 0;
}

// NOT MATCHING YET (GetFlag20, GetToLoad): the original tests the flag with
// byte operations (mov eax,[ecx+0x4d8]; shr al,5; and al,1); none of the forms
// tried so far (shift, mask, bool, bitfield; VC6 and SP5) narrows to al like
// that. A bool local gets closest (shr eax,5 instead of shr al,5).
unsigned char TES3File::GetFlag20() { return (unsigned char)((m_uiFlags >> 5) & 1); }
unsigned char TES3File::GetToLoad() { return (unsigned char)((m_uiFlags >> 2) & 1); }

void TES3File::SetToLoad(bool bLoad) {
    if (bLoad) m_uiFlags |= 4;
    else m_uiFlags &= ~0xC;
}
