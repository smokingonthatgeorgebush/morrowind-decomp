// TES3::Dialogue and DialogueInfo: dialogue topics and their responses
// (MWSE layouts, as far as the code uses them).
#ifndef GAME_DIALOGUE_H
#define GAME_DIALOGUE_H

#include <game/object.h>

// A dialogue topic, greeting, persuasion response, journal entry or voice
// line set.
class Dialogue : public BaseObject {
public:
    // Its name, or "" if it has none.
    const char* GetTopicName();        // 0x004b3120

    char* m_pcName;                    // +0x10
};

// The built-in dialogue entries of each type (1 to 3).
struct DialogueEntry {
    Dialogue* m_pDialogue;             // +0x00
    int m_iUnknown04;                  // +0x04
};

extern int g_aiDialogueEntryCounts[];             // 0x0079331c
extern DialogueEntry* g_apDialogueEntries[];      // 0x00793328

Dialogue* GetDialogue(int iType, int iIndex);     // 0x004b2c00

// Where a response sits in its topic's list while loading.
struct DialogueLoadLinkNode {
    char* m_pcName;                    // +0x00
    char* m_pcPrevious;                // +0x04
    char* m_pcNext;                    // +0x08
};

class DialogueInfo : public BaseObject {
public:
    void UnloadId();                   // 0x004af3a0

    DialogueLoadLinkNode* m_pLoadLinkNode;   // +0x10
    int m_iType;                       // +0x14
    int m_iDispositionOrJournalIndex;  // +0x18
    signed char m_cNPCRank;            // +0x1C
    signed char m_cNPCSex;             // +0x1D
    signed char m_cPCRank;             // +0x1E
    char m_pad1F;
    void* m_pConditions;               // +0x20
    long m_lFileOffset;                // +0x24
    void* m_pFirstHeardFrom;           // +0x28: Actor
};
MW_ASSERT_OFFSET(DialogueInfo, m_pLoadLinkNode, 0x10);
MW_ASSERT_OFFSET(DialogueInfo, m_pFirstHeardFrom, 0x28);

// Nonzero when topic pA sorts after pB by name (iUnknown is passed as 0).
// __stdcall: it pops its own arguments.
int __stdcall Dialogue_SortsAfter(Dialogue* pA, Dialogue* pB, int iUnknown);   // 0x004ae5c0

#endif // GAME_DIALOGUE_H
