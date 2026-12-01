// TES3::Stream and MagicSourceCombo::GetSourceEffects.
#include <windows.h>
#include <mw/common.h>
#include <stdlib.h>

class NiStream {
public:
    NiStream();
    virtual ~NiStream();
    char m_pad04[0xAC - 4];
};

namespace TES3 {
class Stream : public NiStream {
public:
    Stream();
    virtual ~Stream();
    char* m_pcBuffer;   // +0xAC
};

Stream::Stream() { m_pcBuffer = 0; }
// NOT MATCHING YET (0x0051ad60): ours gets an exception frame that the
// original destructor does not have.
Stream::~Stream() { delete m_pcBuffer; }
}

class MagicSourceCombo {
public:
    void* GetSourceEffects();
    char* m_pSource;              // +0x00
    unsigned char m_ucSourceType; // +0x04: 1 spell, 2 enchantment, 3 alchemy
};

// NOT MATCHING YET (0x00496fa0): the original switches with a dec/je chain on the
// zero-extended type byte, with the default first.
void* MagicSourceCombo::GetSourceEffects() {
    switch (m_ucSourceType) {
    case 1:
    case 2:
        return m_pSource + 0x34;
    case 3:
        return m_pSource + 0x5C;
    default:
        return 0;
    }
}

