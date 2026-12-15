// TES3::BodyPartManager: the body parts an actor shows (MWSE layout).
#ifndef GAME_BODY_PART_MANAGER_H
#define GAME_BODY_PART_MANAGER_H

#include <game/object.h>

class BodyPart;

// A node equipment attaches to. The translation and rotation are kept as
// plain floats so this header does not pull in NiPoint3 (see CONTRIBUTING:
// its static ZERO renumbers _$E initialisers).
struct AttachNode {
    NiPointer<NiNode> m_spNode;    // +0x00
    unsigned int m_uiFlags;        // +0x04
    float m_afTranslation[3];      // +0x08: NiPoint3
    float m_afRotation[9];         // +0x14: NiMatrix3
};
MW_ASSERT_SIZE(AttachNode, 0x38);

// Layers: 0 base, 1 clothing, 2 armour. 27 part indices per layer.
struct ActiveBodyPart {
    BaseObject* m_pItem;           // +0x00
    BodyPart* m_pBodyPart;         // +0x04: -1 while overridden
    NiPointer<NiNode> m_spNode;    // +0x08
    unsigned int m_uiFlags;        // +0x0C
};
MW_ASSERT_SIZE(ActiveBodyPart, 0x10);

class BodyPartManager {
public:
    void RemoveEquippedLayers();                                                  // 0x00472d70
    ActiveBodyPart* GetActiveBodyPartForItem(BaseObject* pItem);                  // 0x00472da0
    // The item whose active body part shows the node in the clothing or armour layer. Working name.
    BaseObject* GetItemForNode(NiNode* pNode);                                    // 0x00472e40
    void RemoveActiveBodyPart(int iLayer, int iIndex, bool bSetOverride, int iOverrideData);   // 0x00472ea0
    NiNode* GetAttachNode(int iIndex);                                            // 0x00473010: working name
    NiNode* GetActiveBodyPartNode(int iLayer, int iIndex);                        // 0x00473060: working name
    NiNode* GetActiveBodyPartBaseNode(int iLayer, int iIndex);                    // 0x00473030
    void SetBodyPartForItem(BaseObject* pItem, int iIndex, BodyPart* pBodyPart, bool bFirstPerson);   // 0x00473cb0
    void SetBodyPartByIdForItem(BaseObject* pItem, int iIndex, const char* pcBodyPartID, bool bFirstPerson);

    AttachNode m_akAttachNodes[25];                 // +0x000
    int m_iUnknown578;                              // +0x578
    ActiveBodyPart m_aakActiveBodyParts[3][27];     // +0x57C
    float m_fAnimationPhase;                        // +0xA8C
    Reference* m_pReference;                        // +0xA90
};
MW_ASSERT_OFFSET(BodyPartManager, m_aakActiveBodyParts, 0x57C);
MW_ASSERT_SIZE(BodyPartManager, 0xA94);

#endif // GAME_BODY_PART_MANAGER_H
