// NetImmerse's NiSequence and NiKeyframeManager, which include/ni does not
// declare yet: animations by bone name, and what applies them to a model.
#ifndef GAME_KEYFRAME_SEQUENCE_H
#define GAME_KEYFRAME_SEQUENCE_H

#include <mw/common.h>

class AnimationGroup;
class NiAVObject;
class NiKeyframeController;
class NiNode;

// An NiTArray that grows by itself. Working name.
template <class T> struct SequenceArray {
    void* m_pVTable;                               // +0x00
    T* m_pItems;                                   // +0x04
    unsigned int m_uiMaxSize;                      // +0x08
    unsigned int m_uiSize;                         // +0x0C
    unsigned int m_uiCount;                        // +0x10
    unsigned int m_uiGrowBy;                       // +0x14
};

class KeyframeSequence {
public:
    KeyframeSequence(const char* pcName, unsigned int uiSize, unsigned int uiGrowBy);   // 0x0070f470
    ~KeyframeSequence();                           // 0x0070f720
    // Working name.
    void AddController(const char* pcBone, NiKeyframeController* pController);   // 0x0070fd60

    char* m_pcName;                                // +0x00
    char* m_pcFileName;                            // +0x04
    int m_iFileNumber;                             // +0x08
    SequenceArray<char*> m_kBoneNames;             // +0x0C
    SequenceArray<NiKeyframeController*> m_kControllers;   // +0x24: in the order of the names
    char m_pad3C[0xC0 - 0x3C];
};
MW_ASSERT_OFFSET(KeyframeSequence, m_kControllers, 0x24);
MW_ASSERT_SIZE(KeyframeSequence, 0xC0);

// Working name.
KeyframeSequence* CopySequence(KeyframeSequence* pSequence, int iUnknown);   // 0x0070fbf0

class KeyframeManager {
public:
    KeyframeManager(NiNode* pTarget);              // 0x00710f30
    virtual ~KeyframeManager();

    void AddSequence(KeyframeSequence* pSequence);           // 0x007111a0
    void RemoveAllSequences();                               // 0x00711240
    bool ActivateSequence(KeyframeSequence* pSequence);      // 0x00711360
    bool DeactivateSequence(KeyframeSequence* pSequence);    // 0x00711390
    void DeactivateAll();                                    // 0x007113c0

    char m_pad04[0x28 - 4];
    NiAVObject* m_pTarget;                         // +0x28: NiTimeController's
    char m_pad2C[0x78 - 0x2C];
};
MW_ASSERT_SIZE(KeyframeManager, 0x78);

// The animations of a .kf file (MWSE).
struct KeyframeDefinition {
    ~KeyframeDefinition();                         // 0x004edcd0

    const char* m_pcName;                          // +0x00
    // Lower body, upper body and left arm; only the first, with everything in
    // it, before AnimationData::SplitSequence.
    KeyframeSequence* m_apSequences[3];            // +0x04
    AnimationGroup* m_pAnimationGroups;            // +0x10: linked by m_pNextGroup
    unsigned short m_usGroupCount;                 // +0x14
    unsigned short m_usReferenceCount;             // +0x16
};
MW_ASSERT_SIZE(KeyframeDefinition, 0x18);

#endif // GAME_KEYFRAME_SEQUENCE_H
