// TES3File: a plugin/master file. Flag accessors.
//
// NOT MATCHING YET: the original tests the flag with byte operations
// (mov eax,[ecx+0x4d8]; shr al,5; and al,1); none of the forms tried so far
// (shift, mask, bool, bitfield; VC6 and SP5) narrows to al like that. A bool
// local gets closest (shr eax,5 instead of shr al,5).
#include <mw/common.h>

class TES3File {
public:
    unsigned char GetFlag20();
    unsigned char GetToLoad();
    void SetToLoad(bool bLoad);
    char m_pad000[0x4D8];
    unsigned int m_uiFlags;   // +0x4D8: bit 2 = to load, bit 5 = unknown
};

unsigned char TES3File::GetFlag20() { return (unsigned char)((m_uiFlags >> 5) & 1); }
unsigned char TES3File::GetToLoad() { return (unsigned char)((m_uiFlags >> 2) & 1); }

void TES3File::SetToLoad(bool bLoad) {
    if (bLoad) m_uiFlags |= 4;
    else m_uiFlags &= ~0xC;
}
