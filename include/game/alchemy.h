// TES3::Alchemy: a potion record (MWSE layout).
#ifndef GAME_ALCHEMY_H
#define GAME_ALCHEMY_H

#include <game/iterated_list.h>
#include <game/magic.h>

// What a potion is worth and does: Alchemy from +0x54 on. Working name.
struct AlchemyStats {
    float m_fWeight;                   // +0x00
    unsigned short m_usValue;          // +0x04
    char m_pad06[2];
    Effect m_akEffects[8];             // +0x08
};

class Alchemy : public PhysicalObject {
public:
    virtual bool SaveRecordSpecific(TES3File* pFile);        // 0x08 (override): 0x004abc10
    Alchemy();                         // 0x004aba40
    virtual ~Alchemy();                // 0x004abb70

    IteratedList m_kStolenList;        // +0x30
    char* m_pcName;                    // +0x44
    Script* m_pScript;                 // +0x48
    char* m_pcModel;                   // +0x4C
    char* m_pcIcon;                    // +0x50
    AlchemyStats* GetStats() { return (AlchemyStats*)&m_fWeight; }
    float m_fWeight;                   // +0x54
    unsigned short m_usValue;          // +0x58
    char m_pad5A[2];
    Effect m_akEffects[8];             // +0x5C
    unsigned short m_usFlags;          // +0x11C
    char m_pad11E[2];
};
MW_ASSERT_OFFSET(Alchemy, m_akEffects, 0x5C);
MW_ASSERT_SIZE(Alchemy, 0x120);

#endif // GAME_ALCHEMY_H
