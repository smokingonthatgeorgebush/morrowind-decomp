// TES3::BodyPartManager: the body parts an actor shows (MWSE layout).
#ifndef GAME_BODY_PART_MANAGER_H
#define GAME_BODY_PART_MANAGER_H

#include <game/ni_matrix.h>
#include <game/object.h>

class BodyPart;
class Race;
class Reference;

// The bones body parts attach to, in the order of the skeleton's node names.
enum AttachNodeIndex {
    ATTACH_NODE_HEAD,
    ATTACH_NODE_NECK,
    ATTACH_NODE_CHEST,
    ATTACH_NODE_GROIN,
    ATTACH_NODE_RIGHT_HAND,
    ATTACH_NODE_LEFT_HAND,
    ATTACH_NODE_RIGHT_WRIST,
    ATTACH_NODE_LEFT_WRIST,
    ATTACH_NODE_RIGHT_FOREARM,
    ATTACH_NODE_LEFT_FOREARM,
    ATTACH_NODE_RIGHT_UPPER_ARM,
    ATTACH_NODE_LEFT_UPPER_ARM,
    ATTACH_NODE_RIGHT_FOOT,
    ATTACH_NODE_LEFT_FOOT,
    ATTACH_NODE_RIGHT_ANKLE,
    ATTACH_NODE_LEFT_ANKLE,
    ATTACH_NODE_RIGHT_KNEE,
    ATTACH_NODE_LEFT_KNEE,
    ATTACH_NODE_RIGHT_UPPER_LEG,
    ATTACH_NODE_LEFT_UPPER_LEG,
    ATTACH_NODE_RIGHT_PAULDRON,
    ATTACH_NODE_LEFT_PAULDRON,
    ATTACH_NODE_WEAPON,
    ATTACH_NODE_SHIELD,
    ATTACH_NODE_TAIL,
    ATTACH_NODE_COUNT
};

enum { ATTACH_NODE_FLAG_FOUND = 1 };   // the skeleton has the bone

// One of those bones. The translation and rotation are kept as plain floats so
// this header does not pull in NiPoint3 (see CONTRIBUTING: its static ZERO
// renumbers _$E initialisers).
struct AttachNode {
    void MarkFound() { m_uiFlags |= ATTACH_NODE_FLAG_FOUND; }
    NiNode* GetNode() const { return m_pNode; }
    void SetNode(NiNode* pNode) { m_pNode = pNode; }
    const NiPoint3& GetTranslation() const { return *(const NiPoint3*)m_afTranslation; }
    void SetTranslation(const NiPoint3& kTranslation) { *(NiPoint3*)m_afTranslation = kTranslation; }
    const NiMatrix3& GetRotation() const { return *(const NiMatrix3*)m_afRotation; }
    void SetRotation(const NiMatrix3& kRotation) { *(NiMatrix3*)m_afRotation = kRotation; }

    unsigned int m_uiFlags;        // +0x00: ATTACH_NODE_FLAG_*
    float m_afTranslation[3];      // +0x04: NiPoint3
    float m_afRotation[9];         // +0x10: NiMatrix3
    NiNode* m_pNode;               // +0x34: the bone the part goes under
};
MW_ASSERT_SIZE(AttachNode, 0x38);

// The layers and the parts of the body, as MWSE names them.
enum BodyPartLayer { BODY_LAYER_BASE, BODY_LAYER_CLOTHING, BODY_LAYER_ARMOR, BODY_LAYER_COUNT };
enum BodyPartIndex {
    BODY_PART_HEAD,
    BODY_PART_HAIR,
    BODY_PART_NECK,
    BODY_PART_CHEST,
    BODY_PART_GROIN,
    BODY_PART_SKIRT,
    BODY_PART_RIGHT_HAND,
    BODY_PART_LEFT_HAND,
    BODY_PART_RIGHT_WRIST,
    BODY_PART_LEFT_WRIST,
    BODY_PART_SHIELD,
    BODY_PART_RIGHT_FOREARM,
    BODY_PART_LEFT_FOREARM,
    BODY_PART_RIGHT_UPPER_ARM,
    BODY_PART_LEFT_UPPER_ARM,
    BODY_PART_RIGHT_FOOT,
    BODY_PART_LEFT_FOOT,
    BODY_PART_RIGHT_ANKLE,
    BODY_PART_LEFT_ANKLE,
    BODY_PART_RIGHT_KNEE,
    BODY_PART_LEFT_KNEE,
    BODY_PART_RIGHT_UPPER_LEG,
    BODY_PART_LEFT_UPPER_LEG,
    BODY_PART_RIGHT_PAULDRON,
    BODY_PART_LEFT_PAULDRON,
    BODY_PART_WEAPON,
    BODY_PART_TAIL,
    BODY_PART_COUNT
};

// In place of a body part: something worn over it hides it.
#define BODY_PART_HIDDEN ((BodyPart*)-1)

struct ActiveBodyPart {
    BaseObject* m_pItem;           // +0x00
    BodyPart* m_pBodyPart;         // +0x04: BODY_PART_HIDDEN while covered; an item with a model of its own is here too
    NiNode* m_pNode;               // +0x08
    int m_iSkinned;                // +0x0C: the model is skinned (BodyPart::ReleaseNode)
};
MW_ASSERT_SIZE(ActiveBodyPart, 0x10);

enum BodySide { BODY_SIDE_NONE = -1, BODY_SIDE_RIGHT, BODY_SIDE_LEFT };

// The attach node of each BODY_PART_*, and the BODY_SIDE_* of each attach node.
extern const int g_aiBodyPartAttachNodes[BODY_PART_COUNT];   // 0x00789664
extern const int g_aiAttachNodeSides[ATTACH_NODE_COUNT];     // 0x007896d0
extern const char* const g_apcAttachNodeNames[];             // 0x007894a0: "Head", "Neck", ...
extern const char* const g_apcBodyPartNames[BODY_PART_COUNT];   // 0x007895f8: "Head", "Hair", ...

class BodyPartManager {
public:
    NiNode* GetRootNode() const { return m_pRootNode; }
    BodyPartManager(NiNode* pSkeleton, Reference* pReference);                    // 0x00472580
    ~BodyPartManager();                                                           // 0x00472b40
    void RemoveEquippedLayers();                                                  // 0x00472d70
    ActiveBodyPart* GetActiveBodyPartForItem(BaseObject* pItem);                  // 0x00472da0
    // The item whose active body part shows the node in the clothing or armour layer. Working name.
    BaseObject* GetItemForNode(NiNode* pNode);                                    // 0x00472e40
    void RemoveActiveBodyPart(int iLayer, int iIndex, bool bSetOverride, int iOverrideData);   // 0x00472ea0
    NiNode* GetAttachNode(int iIndex);                                            // 0x00473010: working name
    NiNode* GetActiveBodyPartNode(int iLayer, int iIndex);                        // 0x00473060: working name
    NiNode* GetActiveBodyPartBaseNode(int iLayer, int iIndex);                    // 0x00473030
    // Replaces the base layer by the body of a race. Working name.
    void SetRaceBodyParts(Race* pRace, int iFemale, bool bFirstPerson);           // 0x00473080
    void RemoveThrownWeapon();                                                    // 0x00473100: working name
    // Working names for the next three. Each replaces what is in the hand; the
    // weapon can also be a lockpick or a probe.
    void ShowWeapon(BaseObject* pItem);                                           // 0x00473170
    void ShowShield(BaseObject* pShield, BodyPart* pBodyPart);                    // 0x00473650
    void ShowLight(BaseObject* pLight);                                           // 0x00473970
    // Only notes the light, for UpdateForReference to show. Working name.
    void SetCarriedLight(BaseObject* pLight);                                     // 0x00473930
    // reference.cpp still calls them by these names.
    void FUN_00473170(BaseObject* pWeapon);
    void FUN_00473650(BaseObject* pShield, BodyPart* pPart);
    void FUN_00473970(BaseObject* pLight);
    // Makes the models of what the layers hold; the outermost layer shows.
    void UpdateForReference(Reference* pReference);                               // 0x00473ea0
    // Where the weapon's own animation is: how far a bow is drawn. Working name.
    void SetWeaponPhase(float fPhase);                                            // 0x004734e0
    // pBodyPart 0 or BODY_PART_HIDDEN hides the part under the item instead.
    void SetBodyPartForItem(BaseObject* pItem, int iIndex, BodyPart* pBodyPart, bool bFirstPerson);   // 0x00473cb0
    void SetBodyPartByIdForItem(BaseObject* pItem, int iIndex, const char* pcBodyPartID, bool bFirstPerson);

    NiNode* m_pRootNode;                            // +0x000: "Bip01"
    AttachNode m_akAttachNodes[ATTACH_NODE_COUNT];  // +0x004
    ActiveBodyPart m_aakActiveBodyParts[BODY_LAYER_COUNT][BODY_PART_COUNT];   // +0x57C
    float m_fAnimationPhase;                        // +0xA8C
    Reference* m_pReference;                        // +0xA90
};
MW_ASSERT_OFFSET(BodyPartManager, m_aakActiveBodyParts, 0x57C);
MW_ASSERT_SIZE(BodyPartManager, 0xA94);

#endif // GAME_BODY_PART_MANAGER_H
