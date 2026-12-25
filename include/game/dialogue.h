// TES3::Dialogue and DialogueInfo: dialogue topics and their responses
// (MWSE layouts, as far as the code uses them).
#ifndef GAME_DIALOGUE_H
#define GAME_DIALOGUE_H

#include <game/object.h>
#include <game/iterated_list.h>

class DialogueInfo;
class Object;
class MobileObject;
class MobileActor;
class Actor;
class Cell;
class Class;
class Faction;
class Race;
class Reference;

// MWSE's DialogueType.
enum {
    DIALOGUE_TOPIC = 0,
    DIALOGUE_VOICE = 1,
    DIALOGUE_GREETING = 2,
    DIALOGUE_PERSUASION = 3,
    DIALOGUE_JOURNAL = 4
};

// A dialogue topic, greeting, persuasion response, journal entry or voice
// line set.
class Dialogue : public BaseObject {
public:
    // Its name, or "" if it has none.
    const char* GetTopicName();        // 0x004b3120
    virtual ~Dialogue();                                // 0x004b22d0
    // The rest are working names.
    explicit Dialogue(unsigned char ucType);            // 0x004b2230
    virtual bool LoadObjectSpecific(TES3File* pFile);   // 0x04 (override): 0x004b2460
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004b2380
    void Copy(Dialogue* pFrom);                         // 0x004b2790
    // Places the response after the one it names as previous, or at the end.
    void AddInfo(DialogueInfo* pInfo, bool bAppend);    // 0x004b2840
    void ResetResponses();                              // 0x004b2e00
    bool AddToJournal(int iIndex, MobileActor* pActor); // 0x004b2f80 (MWSE journalAdd)
    void SetJournalIndex(int iIndex);                   // 0x0050f8b0
    int GetJournalIndex() { return m_iJournalIndex; }   // 0x0050e030 out of line
    void LoadInfoIDs();                                 // 0x004b2660
    void FreeLoadLinks(int iUnused);                    // 0x004b2720
    DialogueInfo* FindInfo(const char* pcID);           // 0x004b2920
    IteratedList::Node* FindInfoNode(const char* pcID); // 0x004b2980
    bool HasBeenHeard();                                // 0x004b30f0

    // The first response whose conditions pass.
    DialogueInfo* GetFilteredInfo(Object* pActor, Reference* pReference, bool bUnknown);   // 0x004b29e0

    char* m_pcName;                    // +0x10
    unsigned char m_ucType;            // +0x14: DIALOGUE_*
    IteratedList m_kInfos;             // +0x18: DialogueInfo*
    int m_iJournalIndex;               // +0x2C
};

// The built-in dialogue entries of each type (1 to 3).
struct DialogueEntry {
    Dialogue* m_pDialogue;             // +0x00
    const char* m_pcName;              // +0x04
};

extern int g_aiDialogueEntryCounts[];             // 0x0079331c
extern DialogueEntry* g_apDialogueEntries[];      // 0x00793328

Dialogue* GetDialogue(int iType, int iIndex);     // 0x004b2c00
// The rest are working names.
void ClearDialogueEntries();                      // 0x004b2bd0
void CreateBuiltInDialogues();                    // 0x004b2aa0
void SortDialoguesByNameLength();                 // 0x004b2c90: longest first
void ResetModifiedDialogues();                    // 0x004b2d70
extern const char* g_apcDialogueTypeNames[];      // 0x00793200
void StripHyperlinkMarks(char* pcText);           // 0x004b2c30: removes '@' and '#'
// Fills pTopics with the player's topics that have a response from pActor.
void FreeAllLoadLinks();                          // 0x004b2690: of the modified topics
int CollectTopics(MobileObject* pActor, IteratedList* pTopics);   // 0x004b2f00
extern char* g_pcHyperlinkText;                   // 0x007ca5ac

// The journal window's text (MWSE JournalHTML).
class JournalHTML {
public:
    void Load(TES3File* pFile);        // 0x00415040: the JOUR record; working name
    void UpdateJournal(DialogueInfo* pInfo, MobileActor* pActor);   // 0x00415150 (MWSE)
};

// The world controller's list of quests (MWSE Quest: a name, its topics at
// +0x14 and the entries reached at +0x28).
class QuestList : public IteratedList {
public:
    QuestList();                                         // 0x00431fc0
    // The quest with this name, or null. Working name.
    BaseObject* FindQuest(const char* pcName);           // 0x00432300
    // Adds pInfo to the reached entries of the quest that holds pDialogue,
    // and updates its started and finished flags. Working name.
    void AddActiveInfo(Dialogue* pDialogue, DialogueInfo* pInfo);   // 0x00432350
};
// What the response being loaded names, before it becomes conditions.
// Working names.
extern Actor* g_pDialogueLoadActor;               // 0x007ca5b0
extern Race* g_pDialogueLoadRace;                 // 0x007ca5b4
extern Class* g_pDialogueLoadClass;               // 0x007ca5b8
extern Faction* g_pDialogueLoadNPCFaction;        // 0x007ca5bc
extern Cell* g_pDialogueLoadCell;                 // 0x007ca5c0
extern Faction* g_pDialogueLoadPCFaction;         // 0x007ca5c4
extern char* g_pcDialogueLoadSoundPath;           // 0x007ca5c8
// The last response's result script text (its BNAM), or null.
extern char* g_pcDialogueResultScript;            // 0x007ca5a8

// Where a response sits in its topic's list while loading.
struct DialogueLoadLinkNode {
    char* m_pcName;                    // +0x00
    char* m_pcPrevious;                // +0x04
    char* m_pcNext;                    // +0x08
};

// What a response's condition tests (MWSE's DialogueInfoFilterType).
enum {
    DIALOGUE_CONDITION_ACTOR = 0,
    DIALOGUE_CONDITION_RACE = 1,
    DIALOGUE_CONDITION_CLASS = 2,
    DIALOGUE_CONDITION_NPC_FACTION = 3,
    DIALOGUE_CONDITION_CELL = 4,
    DIALOGUE_CONDITION_PC_FACTION = 5,
    DIALOGUE_CONDITION_SOUND_PATH = 6,
    DIALOGUE_CONDITION_CONDITIONAL = 7   // to 12
};

// One SCVR condition (MWSE DialogueConditional).
struct DialogueConditional {
    void* m_pValue;                    // +0x00: an object, a variable name or a function
    unsigned char m_ucType;            // +0x04: 0 for none
    char m_cConstantType;              // +0x05
    short m_sLocalVarIndex;            // +0x06
    unsigned char m_ucCompareOperator; // +0x08
    float m_fCompareValue;             // +0x0C
};
MW_ASSERT_SIZE(DialogueConditional, 0x10);
// The conditions (SCVR) of the response being loaded. Working name.
extern DialogueConditional g_akDialogueLoadConditionals[6];   // 0x007ca458

struct DialogueCondition {
    DialogueCondition(int iType, void* pValue) {
        m_iType = iType;
        m_pNext = 0;
        m_pValue = pValue;
    }

    // A conditional is copied; the node owns the copy.
    DialogueCondition(int iType, const DialogueConditional* pConditional) {
        m_iType = iType;
        m_pNext = 0;
        m_pValue = new DialogueConditional;
        *(DialogueConditional*)m_pValue = *pConditional;
    }

    int m_iType;                       // +0x00: DIALOGUE_CONDITION_*
    DialogueCondition* m_pNext;        // +0x04
    void* m_pValue;                    // +0x08
};

class DialogueInfo : public BaseObject {
public:
    DialogueInfo();                    // 0x004ae7a0
    // Takes over a newer copy of the response. Working name.
    void Merge(DialogueInfo* pFrom, bool bArg2);   // 0x004aff10
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004af3f0
    bool LoadId();                     // 0x004b1a10
    long GetFileOffset() { return m_lFileOffset; }
    // Set when a result script follows the text in the file. Working name.
    bool HasResultScript() { return (m_uiObjectFlags >> 13) & 1; }
    // Records the first actor to give this response. Working name.
    void SetFirstHeardFrom(Actor* pActor);   // 0x004b2170
    // Credits the speaker and runs the response's result script. MWSE name.
    void RunScript(Reference* pReference);   // 0x004b1e40
    // Reads the response text (and result script) back from its file, with
    // the known topics marked as hyperlinks. MWSE name.
    char* GetText();                         // 0x004b1b80 (MWSE getText)
    // Marks each mention of pcTopic in g_pcHyperlinkText. Working name.
    void MarkTopicHyperlinks(const char* pcTopic);   // 0x004b1fc0
    // Wraps characters iStart to iEnd of g_pcHyperlinkText in '@' and '#'.
    // The response itself is not used.
    void MarkHyperlink(int iStart, int iEnd);        // 0x004b20e0
    void UnloadId();                   // 0x004af3a0
    // Condition list accessors: working names.
    DialogueCondition* FindCondition(int iType);               // 0x004aea00
    void RemoveCondition(DialogueCondition* pCondition);       // 0x004aeb60
    // Frees every condition. The name is from the original's warning.
    void RemoveAllConditionData();                             // 0x004aea20
    // Copies the conditions into the g_*DialogueLoad* globals. The name is
    // from the original's warning.
    void ConditionInfoToMemberVars();                          // 0x004aebb0
    // The reverse: sets or removes each condition from the globals. The
    // name is from the original's warning.
    void MemberVarsToConditionInfo();                          // 0x004aed30
    void AppendCondition(DialogueCondition* pCondition);       // inlined only
    DialogueCondition* SetActorCondition(Actor* pActor);                      // 0x004aef60
    DialogueCondition* SetRaceCondition(Race* pRace);                        // 0x004aefd0
    DialogueCondition* SetClassCondition(Class* pClass);                      // 0x004af040
    DialogueCondition* SetNPCFactionCondition(Faction* pFaction);               // 0x004af0b0
    DialogueCondition* SetCellCondition(Cell* pCell);                        // 0x004af120
    DialogueCondition* SetPCFactionCondition(Faction* pFaction);                // 0x004af190
    DialogueCondition* SetSoundPathCondition(char* pcPath);                  // 0x004af200
    char* GetSoundPathCondition();                             // 0x004af270
    DialogueCondition* SetConditional(const DialogueConditional* pConditional, int iIndex);   // 0x004af290
    bool Filter(Object* pActor, Reference* pReference, bool bUnknown, Dialogue* pDialogue);   // 0x004b0190

    DialogueLoadLinkNode* m_pLoadLinkNode;   // +0x10
    unsigned char m_ucType;            // +0x14: DIALOGUE_*
    int m_iDispositionOrJournalIndex;  // +0x18
    signed char m_cNPCRank;            // +0x1C
    signed char m_cNPCSex;             // +0x1D
    signed char m_cPCRank;             // +0x1E
    char m_pad1F;
    DialogueCondition* m_pConditions;  // +0x20
    long m_lFileOffset;                // +0x24
    Actor* m_pFirstHeardFrom;          // +0x28
};
MW_ASSERT_OFFSET(DialogueInfo, m_pLoadLinkNode, 0x10);
MW_ASSERT_OFFSET(DialogueInfo, m_pFirstHeardFrom, 0x28);

// For each character, the one an accented initial sorts with, less one.
// Working name.
extern unsigned char g_aucTopicSortChars[256];    // 0x007933f8
// Nonzero when topic pA sorts after pB by name (iUnknown is passed as 0).
// __stdcall: it pops its own arguments.
int __stdcall Dialogue_SortsAfter(Dialogue* pA, Dialogue* pB, int iUnknown);   // 0x004ae5c0

#endif // GAME_DIALOGUE_H
