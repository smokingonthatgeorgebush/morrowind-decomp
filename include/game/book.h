// TES3::Book: a book or scroll record (MWSE layout).
#ifndef GAME_BOOK_H
#define GAME_BOOK_H

#include <game/iterated_list.h>
#include <game/object.h>

class Book : public PhysicalObject {
public:
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004a24e0
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x004a2040
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x004a2160
    Book();                            // 0x004a1e90
    virtual ~Book();                   // 0x004a1f70
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a2390
    // Reads the text from the book's source file into g_pcBookTextCache.
    char* LoadBookText();              // 0x004a2a90
    // Raises the book's skill the first time it is read. Working name.
    void TeachSkill(class MobilePlayer* pPlayer);   // 0x004a2700

    IteratedList m_kStolenList;        // +0x30
    char* m_pcName;                    // +0x44
    Script* m_pScript;                 // +0x48: the script's id until resolved
    char* m_pcModel;                   // +0x4C
    char* m_pcIcon;                    // +0x50
    float m_fWeight;                   // +0x54
    long m_lValue;                     // +0x58
    int m_iBookType;                   // +0x5C
    int m_iSkillToRaise;               // +0x60
    int m_iEnchantCapacity;            // +0x64
    Enchantment* m_pEnchantment;       // +0x68: the enchantment's id until resolved
    unsigned int m_uiTextFileOffset;   // +0x6C: of the record holding the text
};
MW_ASSERT_SIZE(Book, 0x70);

// The text of the book last read, kept until another book is built or freed.
extern char* g_pcBookTextCache;        // 0x007ca44c

#endif // GAME_BOOK_H
