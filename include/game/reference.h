// TES3::Reference: a placed instance of a base object, with its attachments.
#ifndef GAME_REFERENCE_H
#define GAME_REFERENCE_H

#include <ni/NiPoint3.h>
#include <ni/NiRefObject.h>
#include <game/body_part_manager.h>
#include <game/object.h>

class ItemData;
class AnimationData;
class MobileActor;
class MobileObject;
class NiLight;
class ReferenceList;
class ScriptVariables;
struct Vector3;

// Attachment types (MWSE AttachmentType).
enum {
    ATTACHMENT_ANIMATION = 0,
    ATTACHMENT_BODY_PART_MANAGER = 1,
    ATTACHMENT_LIGHT = 2,
    ATTACHMENT_LOCK = 3,
    ATTACHMENT_LEVELED_BASE = 4,
    ATTACHMENT_TRAVEL_DESTINATION = 5,
    ATTACHMENT_VARIABLES = 6,
    ATTACHMENT_TYPE_7 = 7,            // not in MWSE; only removed, it owns no data
    ATTACHMENT_ACTOR_DATA = 8,
    ATTACHMENT_ACTION = 9,
    ATTACHMENT_NEW_ORIENTATION = 10,
    ATTACHMENT_ANIMATION_STATE = 11
};

class Cell;

struct Attachment {
    int m_iType;             // +0x00
    Attachment* m_pNext;     // +0x04
    void* m_pData;           // +0x08 (most attachment types)
};

// The data of a light attachment. Its destructor only releases the light;
// the linker folded it with an NiPointer destructor.
struct LightAttachmentData {
    ~LightAttachmentData();  // 0x0040a880
    NiPointer<NiLight> m_spLight;   // +0x00
    float m_fFlickerPhase;          // +0x04 (MWSE)
};

// Working names: a light's radius, and lighting what is under a node.
float GetLightRadius(NiLight* pLight);              // 0x004d1b80
void AttachLightToNodes(NiLight* pLight, NiNode* pNode, int iRadius, unsigned char ucFlags, int i1, int i2);   // 0x004d2f40
// Removes a dynamic light from the nodes it affects.
void DetachAffectedNodes(NiLight* pLight);

// A variables attachment, as Reference::SetAttachedItemData creates it.
struct VariablesAttachment : public Attachment {
    VariablesAttachment(ItemData* pItemData) {
        m_iType = ATTACHMENT_VARIABLES;
        m_pNext = 0;
        m_pData = pItemData;
    }
};

// A travel destination attachment.
struct TravelDestinationAttachment : public Attachment {
    TravelDestinationAttachment(void* pDestination);   // 0x004e52b0
};

// The actor-data attachment: the mobile object that simulates the reference.
struct ActorDataAttachment : public Attachment {
    ActorDataAttachment(MobileObject* pMobile) {
        m_iType = ATTACHMENT_ACTOR_DATA;
        m_pNext = 0;
        m_pData = pMobile;
    }
};

// A new-orientation attachment: a position and orientation kept for the
// reference.
struct NewOrientationAttachment {
    // Starts from the reference's own position and orientation.
    NewOrientationAttachment(const NiPoint3& kPosition, const NiPoint3& kOrientation) {
        m_iType = ATTACHMENT_NEW_ORIENTATION;
        m_pNext = 0;
        m_kPosition = kPosition;
        m_kOrientation = kOrientation;
    }
    int m_iType;             // +0x00
    Attachment* m_pNext;     // +0x04
    NiPoint3 m_kPosition;    // +0x08
    NiPoint3 m_kOrientation; // +0x14
};

// The lower-body animation group and its timing, kept from an actor's
// animation data (working name).
struct AnimationStateAttachment {
    AnimationStateAttachment() {
        m_iType = ATTACHMENT_ANIMATION_STATE;
        m_pNext = 0;
        m_cAnimGroup = -1;
        m_fTiming = 0.0f;
    }
    AnimationStateAttachment(AnimationData* pData);   // 0x004e4d70
    int m_iType;             // +0x00
    Attachment* m_pNext;     // +0x04
    signed char m_cAnimGroup;// +0x08: -1 without animation data
    float m_fTiming;         // +0x0C
};

// Values of an action attachment's flags (MWSE ActionFlags).
enum ActionFlag {
    ACTION_FLAG_USE_ENABLED = 0x1,            // no script has taken the default action over
    ACTION_FLAG_ON_ACTIVATE = 0x2,            // activated: OnActivate reads as true
    ACTION_FLAG_ON_DEATH = 0x10,
    ACTION_FLAG_ON_KNOCKOUT = 0x20,
    ACTION_FLAG_ON_MURDER = 0x40,
    ACTION_FLAG_DOOR_OPENING = 0x100,
    ACTION_FLAG_DOOR_CLOSING = 0x200,
    ACTION_FLAG_DOOR_JAMMED_OPENING = 0x400,
    ACTION_FLAG_DOOR_JAMMED_CLOSING = 0x800
};

struct ActionAttachment {
    ActionAttachment() {
        m_iType = ATTACHMENT_ACTION;
        m_pNext = 0;
        m_uiFlags = 1;
        m_pReference = 0;
    }
    int m_iType;             // +0x00
    Attachment* m_pNext;     // +0x04
    unsigned int m_uiFlags;  // +0x08
    Reference* m_pReference; // +0x0C
};

// MWSE's LockAttachmentNode data.
struct LockData {
    int m_iLevel;            // +0x00
    Object* m_pKey;          // +0x04
    Object* m_pTrap;         // +0x08
    int m_iLocked;           // +0x0C
};

struct LeveledBaseAttachment : public Attachment {
    LeveledBaseAttachment(Reference* pReference) {
        m_iType = ATTACHMENT_LEVELED_BASE;
        m_pNext = 0;
        m_pData = pReference;
    }
};

struct BodyPartManagerAttachment : public Attachment {
    BodyPartManagerAttachment(BodyPartManager* pManager) {
        m_iType = ATTACHMENT_BODY_PART_MANAGER;
        m_pNext = 0;
        m_pData = pManager;
    }
};

struct LockAttachment : public Attachment {
    LockAttachment(LockData* pLock) {
        m_iType = ATTACHMENT_LOCK;
        m_pNext = 0;
        m_pData = pLock;
    }
};

// MWSE's TravelDestination.
struct TravelDestination {
    Cell* m_pCell;           // +0x00
    char* m_pcCellName;      // +0x04: until the cell is resolved
    Reference* m_pMarker;    // +0x08
};

// Finds the destination's cell, by name or from the marker's position.
bool ResolveTravelDestination(TravelDestination* pDestination);   // 0x004e7d70: working name

class NiMatrix3;

// Working name.
struct ReferencePlacement {
    PhysicalObject* m_pBaseObject;
    NiPoint3 m_kOrientation;
    NiPoint3 m_kPosition;
};

// Sends an NPC or creature back to its starting cell. Working name.
void ReturnToStartCell(Reference* pReference);   // 0x004ebb00

class Reference : public Object {
public:
    Reference();                                    // 0x004e4510
    virtual ~Reference();                           // 0x004e45c0
    // A modified reference also marks its cell modified.
    virtual void SetObjectModified(bool bModified); // 0x14 (override): 0x004e5a40
    virtual void ResetVisualNode(NiNode* pNode);    // 0x11C (override): 0x004e8810
    // Also drops the actor's body parts and shield first. Working name.
    virtual void ReleaseClone(Reference* pReference);         // 0xF8 (override): 0x004e8ab0
    // Takes down the offhand model: clears the torch (and its sound) and the
    // readied shield, removes the shield body part and the light attachment.
    void UpdateShield();                            // 0x004e9390: working name
    // Clears away a corpse or an emptied reference, for good with bDelete;
    // bForce does so even when its cell is not loaded. Working names.
    bool Dispose(bool bIsDead, bool bForce, bool bDelete);   // 0x004ebcf0
    // Opens, reads, loots, talks to or picks up what the reference is; bUse is
    // false when a book being read is taken. Working name.
    void Activate(Reference* pActivator, bool bUse);      // 0x004e9610
    Cell* GetCell();                                // 0x004eb670: working name
    PhysicalObject* GetBaseObject() { return m_pBaseObject; }   // 0x0050f580 out of line
    unsigned int GetSourceID() { return m_uiSourceID; }
    unsigned int GetTargetID() { return m_uiTargetID; }
    bool ReloadModelFromBase();                     // 0x004efd50: working name
    void SetPlacement(ReferencePlacement* pPlacement);   // 0x004e75b0: working name
    void Delete();                                  // 0x004e95a0: working name
    bool IsKeyReference();                          // 0x004eb620: working name; a MISC base object that is a key
    void SetLeveledBaseReference(Reference* pReference, bool bUnknown);   // 0x004e7f30: working name
    // Rebuilds the equipped item's scene graph. Working name.
    // Puts up the offhand model: the readied shield, else the carried light
    // (and then the reference's dynamic lighting). Working name.
    void UpdateEquippedModel();                     // 0x004e9170
    void RemoveAttachment(Attachment* pAttachment); // 0x004e4c10
    void DeleteDynamicLightAttachment();            // 0x004e50f0
    void RemoveAnimationStateAttachment();          // 0x004e4f50
    Reference* GetActionReference();                // 0x004e5650
    Reference* GetLeveledBaseReference();           // 0x004e7ee0: actors placed by a leveled list
    void DetachDynamicLightFromAffectedNodes();     // 0x004eba00
    // New animation data from the record's own keyframes or the shared ones, and the
    // state that UpdateAnimationStateAttachment kept. Working name.
    void SetupAnimation();                          // 0x004e6220
    // An NPC's rotation scaled by its race's weight and height (divided by
    // them with bInverse); the player's first-person reference is left as is.
    NiMatrix3 GetAdjustedRotation(const NiMatrix3& kRotation, bool bInverse);   // 0x004e86b0: working name
    NiMatrix3* GetRotationMatrix(NiMatrix3* pResult, int iUnknown);  // 0x004e8450: working name; returns pResult
    // The same function seen as returning by value (the result is the hidden
    // first argument): the rotation from the orientation angles (or from a
    // new-orientation attachment, applied in reverse order with bReverse),
    // scaled like GetAdjustedRotation for NPCs.
    NiMatrix3 GetRotationMatrix(bool bReverse);                        // 0x004e8450
    // Attachment setters (working names).
    AnimationStateAttachment* AddAnimationStateAttachment();                                   // 0x004e4d00
    // Copies the lower-body animation group and timing into the animation
    // state attachment, for activators and for busy actors. Working name.
    void UpdateAnimationStateAttachment();          // 0x004e4da0
    Attachment* SetAttachedBodyPartManager(BodyPartManager* pManager);    // 0x004e4fb0
    void AttachBodyPartManager(BodyPartManager* pManager);                // 0x004e50e0: the same, without a result
    Attachment* SetAttachedLockData(LockData* pLock);                     // 0x004e5190
    Attachment* SetLeveledBaseReference(Reference* pReference);           // 0x004e5240
    void ClearAttachedItemData();                                         // 0x004e7870: does not delete it
    LockData* GetOrAddLockData();                                         // 0x004e7df0: not on actors
    bool CanRespawn();                                                    // 0x004e7e80
    // Prepares the inventory, then runs the item data's script. Working name.
    void RunItemScript();                                                 // 0x004e7170
    Attachment* GetAttachment(int iType);           // 0x004e4bc0 (also inlined)
    bool CanUseLockTool(BaseObject* pTool, ItemData* pItemData);   // 0x004eb0d0: working name
    void UseLockTool(MobileActor* pUser, BaseObject* pTool, ItemData* pData);   // 0x004eb160: working name
    void AppendAttachment(Attachment* pAttachment); // 0x004e4be0 (also inlined)
    // The data of the first attachment of a type (MWSE AttachmentType).
    AnimationData* GetAttachedAnimationData();      // 0x004e4ce0
    bool UpdateBipedParts();                        // 0x004e8b50 (MWSE updateBipedParts)
    NiNode* GetSceneNode() { return m_spSceneNode; }   // 0x0050fb90 out of line
    AnimationStateAttachment* GetAttachedAnimationStateAttachment();   // 0x004e4d50: working name
    void* GetAttachedBodyPartManager();             // 0x004e50c0
    LightAttachmentData* GetAttachedLightData();    // 0x004e5170
    void* GetAttachedLockData();                    // 0x004e5220
    void* GetAttachedTravelDestination();           // 0x004e5340
    // The action attachment, added (flags 1, no reference) if missing.
    ActionAttachment* GetOrAddActionAttachment();   // 0x004e5480

    // Drops the actor's thrown weapon and resets its arrow bone (the player's
    // first-person reference too); with bUpdateOffhand also the offhand.
    void DetachWeaponNodes(bool bUpdateOffhand);      // 0x004e9080: working name
    // Shows the readied weapon again (the player's first-person reference
    // too), then resolves the arrow bone and the offhand.
    void AttachWeaponNodes();                         // 0x004e8f50: working name
    Attachment* SetMobileActorAttachment(MobileObject* pMobile);   // 0x004e5670: sets the actor data attachment (working name)
    MobileObject* SetMobile(MobileObject* pMobile);    // 0x004e5770 (MWSE name)
    void AnimIdleUpdate();                          // 0x004e6e20
    Reference* GetNextInList();                     // 0x006b6890 (folded): m_pNextInCollection
    MobileObject* GetAttachedMobileObject();        // 0x004e5750: the actor data attachment's mobile
    unsigned int GetActionFlags();                  // 0x004e54f0: 1 without an action attachment
    void SetActionFlags(unsigned int uiFlags);      // 0x004e5560
    NiPoint3* GetPositionFromAttachment();          // 0x004e58d0: 0 without a new-orientation attachment
    NiPoint3* GetBoundingBoxMin(NiPoint3* pResult); // 0x004e87d0: working name
    NiPoint3* GetBoundingBoxMax(NiPoint3* pResult); // 0x004e87f0: working name
    NewOrientationAttachment* GetOrAddNewOrientationAttachment();   // 0x004e5850
    NiPoint3* GetOrCreateOrientationFromAttachment();   // 0x004e5970 (MWSE name)
    // Copies of the new-orientation attachment's values, adding it if missing.
    NiPoint3& GetAttachedOrientation(NiPoint3& kOut);   // 0x004e58f0
    NiPoint3& GetAttachedPosition(NiPoint3& kOut);      // 0x004e5930
    // Set the new-orientation attachment's values (adding it if missing);
    // they return the value set.
    NiPoint3* SetAttachedOrientation(NiPoint3* pResult, NiPoint3 kOrientation);   // 0x004e59a0
    NiPoint3* SetAttachedPosition(NiPoint3* pResult, NiPoint3 kPosition); // 0x004e59f0
    // The same four seen as returning by value (the result is the hidden
    // first argument), for callers whose result is a temporary.
    NiPoint3 GetAttachedOrientation();                  // 0x004e58f0
    NiPoint3 GetAttachedPosition();                     // 0x004e5930
    NiPoint3 SetAttachedOrientation(Vector3 kOrientation);         // 0x004e59a0
    NiPoint3 SetAttachedPosition(Vector3 kPosition);               // 0x004e59f0
    const char* GetBaseObjectID();                  // 0x004e5a70: "" without a base object
    ScriptVariables* GetScriptVariables();   // 0x004e7020
    void EnsureScriptDataIsInstanced();      // 0x004e7050
    void* GetItemDataScript();               // 0x004e6ff0: 0 without item data
    ItemData* GetAttachedItemData();         // 0x004e5460: the variables attachment's data
    Attachment* SetAttachedItemData(ItemData* pItemData);   // 0x004e5360
    ItemData* GetOrAddAttachedItemData();                   // 0x004e7640: working name
    void ReplaceAttachedItemData(ItemData* pItemData);      // 0x004e7890: working name
    void DeleteAttachedTravelDestination();                 // 0x004e7ab0: working name
    // A new travel destination: a door marker placed at kPosition facing
    // kOrientation, named after this reference's base object.
    TravelDestination* SetTravelDestination(const NiPoint3& kPosition, const NiPoint3& kOrientation);   // 0x004e7b80 (MWSE setTravelDestination)
    // Inline in the original (no out-of-line copy).
    Attachment* SetAttachedTravelDestination(TravelDestination* pDestination);
    // Each deletes the attachment and its data. Working names.
    void RemoveAnimationDataAttachment();                   // 0x004e4c60
    void RemoveBodyPartManagerAttachment();                 // 0x004e5040
    void RemoveTravelDestinationAttachment();               // 0x004e52d0: leaves the marker
    // Removes every attachment, freeing what each one owns.
    void RemoveAllAttachments();                            // 0x004e4a10 (MWSE removeAllAttachments)
    // Inline in the original (no out-of-line copies): each removes one
    // attachment type and frees what it owns.
    void RemoveNewOrientationAttachment();
    void RemoveActorDataAttachment();
    void RemoveActionAttachment();
    void RemoveType7Attachment();
    void RemoveVariablesAttachment();
    void RemoveLeveledBaseAttachment();
    void RemoveLockAttachment();
    void RemoveLightAttachment();                           // 0x004eba30 (also inlined)
    void SetAttachedDynamicLight(NiLight* pLight);          // 0x004eb690: working name
    void AttachDynamicLightToCell(Cell* pCell);             // 0x004eb7b0: working name
    virtual void ApplyCollisionMode(NiNode* pNode, int iMode, class NiCollisionGroup* pGroup);   // 0x138 (override): 0x004e8390
    void ClearActionFlag(unsigned int uiFlag);
    void SetActionFlag(unsigned int uiFlag);
    bool TestActionFlag(unsigned int uiFlag);
    void SetActionReference(Reference* pReference);
    // The record, orientation and position, read as one block.
    ReferencePlacement* GetPlacement() { return (ReferencePlacement*)&m_pBaseObject; }   // 0x0045e5c0 out of line

    PhysicalObject* m_pBaseObject;   // +0x28
    NiPoint3 m_kOrientation;         // +0x2C
    NiPoint3 m_kPosition;            // +0x38
    Attachment* m_pAttachments;      // +0x44
    unsigned int m_uiSourceID;       // +0x48
    unsigned int m_uiTargetID;       // +0x4C
};
MW_ASSERT_OFFSET(Reference, m_pBaseObject, 0x28);
MW_ASSERT_OFFSET(Reference, m_kPosition, 0x38);
MW_ASSERT_OFFSET(Reference, m_pAttachments, 0x44);

#endif // GAME_REFERENCE_H
