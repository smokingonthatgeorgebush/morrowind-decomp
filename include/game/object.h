// The TES3 object hierarchy: BaseObject -> Object -> PhysicalObject (MWSE
// names). Virtual slot names follow MWSE's vtable definitions; slots MWSE
// does not name are VirtualSlotXX (XX = byte offset in the vtable).
#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include <mw/common.h>
#include <ni/NiRefObject.h>

class NiNode;
class NiPoint3;
class TES3File;
class Script;
class Sound;
class Race;
class Class;
class Faction;
class Enchantment;
class NonDynamicData;
class Reference;
class IteratedList;
class ReferenceList;
class Inventory;
struct KeyframeDefinition;
struct BoundingBox;

// Bits of BaseObject::m_uiObjectFlags. Working names.
#define OBJECT_FLAG_BLOCKED 0x10
#define OBJECT_FLAG_HAS_AVOID_NODE 0x4000
#define OBJECT_FLAG_NO_COLLISION 0x8000

// The type tag at +0x04 is read through a one-line getter that the linker
// folded with every other "return the first field" function (0x004ee8b0).
class ObjectTypeTag {
public:
    ObjectTypeTag() { m_iType = 0; }
    int Get();       // 0x004ee8b0
    void Set(int iType);   // 0x004ee8c0
    int m_iType;     // a four-character code, e.g. 'ACTI' = 0x49544341
};

class BaseObject {
public:
    BaseObject();                                          // 0x004ee8d0
    virtual ~BaseObject();                                 // 0x004ee910 (slot 0x00)
    virtual bool LoadObjectSpecific(TES3File* pFile);      // 0x04
    virtual bool SaveRecordSpecific(TES3File* pFile);      // 0x08
    virtual bool LoadObject(TES3File* pFile);              // 0x0C
    virtual bool SaveObject(TES3File* pFile);              // 0x10
    virtual void SetObjectModified(bool bModified);        // 0x14
    virtual void SetFlagMovedRef(bool bMoved);             // 0x18
    virtual void VirtualSlot1C();
    virtual const char* GetObjectID();                     // 0x20
    virtual void Copy(BaseObject* pFrom, int iUnused);     // 0x24
    virtual void SetID(const char* pcID);                  // 0x28
    virtual NiNode* GetSceneGraphNode();                   // 0x2C
    virtual bool IsBoundObject();                          // 0x30: working name; can be placed as a reference
    virtual void VirtualSlot34();
    virtual const char* GetName();                         // 0x38
    virtual const char* GetIconPath();                     // 0x3C
    virtual void VirtualSlot40();
    virtual void VirtualSlot44();
    virtual const char* GetModelPath();                    // 0x48
    virtual Script* GetScript();                           // 0x4C
    virtual Sound* GetSound();                             // 0x50
    virtual const char* GetRaceID();                       // 0x54
    virtual const char* GetClassID();                      // 0x58
    virtual const char* GetFactionID();                    // 0x5C
    virtual Race* GetRace();                               // 0x60
    virtual Class* GetClass();                             // 0x64
    virtual Faction* GetFaction();                         // 0x68
    virtual int IsFemale();                                // 0x6C: callers pass all of eax on
    virtual int GetFactionRank();                          // 0x70
    virtual int GetLevel();                                // 0x74
    virtual void VirtualSlot78();
    virtual void SetDispositionRaw(int iDisposition);      // 0x7C
    virtual int ModDisposition(int iDelta);                // 0x80
    virtual int GetReputation();                           // 0x84
    virtual void SetReputation(int iReputation);           // 0x88
    virtual int GetDispositionRaw();                       // 0x8C
    virtual void ModReputation(int iDelta);                // 0x90
    virtual int GetType();                                 // 0x94
    virtual const char* GetTypeName();                     // 0x98
    virtual float GetWeight();                             // 0x9C
    virtual int GetValue();                                // 0xA0
    virtual void SetDurability(int iDurability);           // 0xA4
    virtual int GetDurability();                           // 0xA8
    virtual int GetMagicka();                              // 0xAC
    virtual int GetFatigue();                              // 0xB0
    virtual float GetQuality();                            // 0xB4
    virtual bool IsLeftPartOfPair();                       // 0xB8
    virtual bool IsEssential();                            // 0xBC
    virtual bool IsRespawn();                              // 0xC0
    virtual void VirtualSlotC4();
    virtual int GetUses();                                 // 0xC8
    virtual int GetEnchantCapacity();                      // 0xCC
    virtual Enchantment* GetEnchantment();                 // 0xD0
    virtual Enchantment* SetEnchantment(Enchantment* p);   // 0xD4
    virtual void* GetAIConfig();                           // 0xD8
    virtual void* GetAIConfigsList();                      // 0xDC
    virtual void ResolveInternalIDs(NonDynamicData* pData); // 0xE0
    virtual void VirtualSlotE4();
    virtual bool GetAutoCalc();                            // 0xE8
    virtual void SetAutoCalc(bool bAutoCalc);              // 0xEC
    virtual void VirtualSlotF0();
    // A copy of the model to show for a reference (null when there is none).
    // Working name.
    virtual NiNode* CloneModelForReference(Reference* pReference, bool bOwnGeometry);   // 0xF4: 0x004f1110
    virtual void ReleaseClone(Reference* pReference);     // 0xF8: 0x004f1120 (never reads pReference)
    virtual void SetModelPath(const char* pcPath);         // 0xFC
    virtual void VirtualSlot100();
    virtual void VirtualSlot104();
    virtual bool IsLocationMarker();                       // 0x108
    virtual void SetName(const char* pcName);              // 0x10C
    virtual void ReevaluateEquipment();                    // 0x110
    // Loads the model again and gives its scene pcName as a name. Every class has
    // Object's version and nothing in the game calls it. Working name.
    virtual bool ReloadScene(const char* pcName);          // 0x114
    virtual void VirtualSlot118();
    // Shows another model instead of the present one, or none.
    virtual void ResetVisualNode(NiNode* pNode);           // 0x11C
    virtual float GetScale();                              // 0x120
    virtual void SetScale(float fScale, bool bClamp);      // 0x124
    virtual void VirtualSlot128();
    virtual int VirtualSlot12C();
    virtual bool SaveStolenFlags(TES3File* pFile);         // 0x130
    virtual bool LoadMesh();                               // 0x134
    // How a scene is tested for collisions; pGroup may be null. Working name.
    virtual void ApplyCollisionMode(NiNode* pNode, int iMode, class NiCollisionGroup* pGroup);   // 0x138
    virtual NiNode* CloneNewModelWithBodyParts(Reference* pReference); // 0x13C
    virtual bool ReloadBaseModel(const char* pcPath);      // 0x140
    // ReloadBaseModel(GetModelPath()); folded with Reference::ReloadModelFromBase.
    bool ReloadModel();                                    // 0x004efd50
    virtual IteratedList* GetStolenList();                 // 0x144

    // Bit 3 of the flags: the object's strings belong to someone else.
    bool GetSharedStrings() { return (m_uiObjectFlags >> 3) & 1; }
    bool GetDeleted() { return (m_uiObjectFlags >> 5) & 1; }
    bool GetModified() { return (m_uiObjectFlags >> 1) & 1; }
    bool GetFromMaster() { return m_uiObjectFlags & 1; }
    bool GetBlocked() { return (m_uiObjectFlags >> 4) & 1; }
    bool GetNoCollision() { return (m_uiObjectFlags >> 15) & 1; }
    bool GetMovedReference() { return (m_uiObjectFlags >> 6) & 1; }
    bool GetPersistent() { return (m_uiObjectFlags >> 10) & 1; }
    // True for actor and container instances, and for base ones without actor
    // flag 8. Working name.
    bool IsActorInstance();                         // 0x004f0ff0
    void SetSharedStrings(bool bShared);            // 0x004eed40
    void SetBlocked(bool bBlocked);                        // 0x004eec20
    void SetNoCollision(bool bNoCollision);                // 0x004eec40: working name
    void SetFlag01(bool bSet);                             // 0x004eec00: working name
    void SetDeleted(bool bDeleted);                        // 0x004eec70
    void SetFlag100(bool bSet);                            // 0x004eed60
    void SetEmptyInventory(bool bSet);
    void SetFlag200(bool bSet);                            // 0x004eed90
    void SetFlag400(bool bSet);                            // 0x004eed10: working name
    void SetFlag40(bool bSet);                             // 0x004eedc0
    void SetFlag80(bool bSet);                             // 0x004eede0
    void SetDisabled(bool bDisabled);                      // 0x004eee10: flag 0x800
    bool GetDisabled() { return (m_uiObjectFlags >> 11) & 1; }   // 0x0050e3b0 out of line: flag 0x800
    bool GetEmptyInventoryFlag() const;                    // 0x0050e3a0: flag 0x2000 (MWSE EmptyInventory)

    IteratedList* GetItemStacks();                  // the inventory's stacks (actors and containers)
    TES3File* GetSourceMod();                       // 0x004eee40
    // True for editor-only objects: marker statics and doors, activators using
    // the editor marker model, and lights without a model. Working name.
    bool IsEditorMarker();                          // 0x004f1030
    bool WriteFileHeader(TES3File* pFile);          // 0x004eee60

    ObjectTypeTag m_kObjectType;     // +0x04
    unsigned int m_uiObjectFlags;    // +0x08: bit 1 modified, bit 3 shared strings, bit 5 deleted
    void SetSourceMod(TES3File* pFile); // 0x004eee50
    TES3File* m_pSourceMod;          // +0x0C
};
MW_ASSERT_OFFSET(BaseObject, m_kObjectType, 0x04);
MW_ASSERT_OFFSET(BaseObject, m_pSourceMod, 0x0C);

class Object : public BaseObject {
public:
    Object();                                       // 0x004f0be0
    virtual ~Object();                              // 0x004f0ca0
    ReferenceList* GetOwningCollection();           // 0x004f0fb0
    bool IsProjectile();                            // weapons only
    bool IsMagicBoltObject();                       // 0x004f2840: working name
    virtual bool LoadMesh();                        // 0x004f1380 (slot 0x134)
    // Only for the kinds of object that block the way; not lights that can be carried.
    virtual void ApplyCollisionMode(NiNode* pNode, int iMode, class NiCollisionGroup* pGroup);   // 0x004f17f0 (slot 0x138)
    virtual bool ReloadScene(const char* pcName);   // 0x004f1850 (slot 0x114)
    virtual void ResetVisualNode(NiNode* pNode);    // 0x004f1230 (slot 0x11C)
    void SetOwningCollection(ReferenceList* pList); // 0x004f0fc0
    // m_pReferenceToThis, or 0 for instances and actors that are cloned.
    // Working name.
    void* GetUniqueReference();                     // 0x004f10d0
    // Sets up what the object's model collides as and, given one, adds that to a
    // collision group. Working name.
    void AddToCollisionGroup(class NiCollisionGroup* pGroup);   // 0x004f1670
    // Reads the notes for the game in the model ("MRK", "NC", "RCN") and finds
    // its collision root. True for an editor marker, which is never collided
    // with. Working name.
    bool ReadModelNotes(NiNode* pNode);             // 0x004f14d0
    Reference* GetReferenceToThis();                // 0x0050e590: m_pReferenceToThis
    Object* GetNextInList();                        // 0x006b6890 (folded): m_pNextInCollection

    NiPointer<NiNode> m_spSceneNode;                // +0x10
    ReferenceList* m_pOwningCollection;             // +0x14
    union {
        void* m_pReferenceToThis;                   // +0x18: of an actor or container instance
        int m_iReferenceCount;                      // +0x18: other objects count the references that show them
    };
    Object* m_pPreviousInCollection;                // +0x1C
    Object* m_pNextInCollection;                    // +0x20
    NiPointer<NiNode> m_spSceneCollisionRoot;       // +0x24
};
MW_ASSERT_OFFSET(Object, m_spSceneNode, 0x10);
MW_ASSERT_OFFSET(Object, m_spSceneCollisionRoot, 0x24);
MW_ASSERT_SIZE(Object, 0x28);

class PhysicalObject : public Object {
public:
    PhysicalObject();                               // 0x004eee80
    virtual ~PhysicalObject();                      // 0x004eef50
    virtual const char* GetObjectID();              // 0x20: 0x004ef8c0 ("" without an id; folded_virtuals.cpp)
    virtual void SetID(const char* pcID);           // 0x28: 0x004ef880
    // The model itself for the first reference and a clone for the others. With
    // bOwnGeometry it is a copy that shares no vertices.
    virtual NiNode* CloneModelForReference(Reference* pReference, bool bOwnGeometry);   // 0x004ef8d0 (slot 0xF4)
    virtual bool ReloadBaseModel(const char* pcPath);   // 0x004efd70 (slot 0x140)
    // Measures the model again, unless the box is set and not empty. Working name.
    void UpdateBoundingBox();                       // 0x004eefc0
    NiPoint3* GetBoundingBoxMin(NiPoint3* pResult); // 0x004ef7b0: working name
    NiPoint3* GetBoundingBoxMax(NiPoint3* pResult); // 0x004ef7f0: working name
    // The same two functions, for use in expressions.
    NiPoint3 GetBoundingBoxMin();
    NiPoint3 GetBoundingBoxMax();
    bool GetStolenFlag(BaseObject* pOwner);
    void AddStolenFlag(BaseObject* pOwner);
    void RemoveStolenFlag(BaseObject* pOwner);
    // The mobile simulating this object (the player's for the player ids).
    class MobileObject* GetMobile();                // 0x00494e70

    BoundingBox* m_pBoundingBox;                    // +0x28: null for an object without a model
    char* m_pcObjectID;                             // +0x2C
};
MW_ASSERT_OFFSET(PhysicalObject, m_pBoundingBox, 0x28);
MW_ASSERT_SIZE(PhysicalObject, 0x30);

// The base of the objects that can carry an animation controller: actors,
// activators and leveled creatures. MWSE folds it into those classes; the
// original has its own constructor (0x004f0070, which inlines
// PhysicalObject's) and destructor. Working name: there is no RTTI.
class SceneObject : public PhysicalObject {
public:
    SceneObject();                                  // 0x004f0070
    void ReleaseModelAnimation();                            // drops the loaded model's animation
    virtual ~SceneObject();                         // 0x004f0140
    virtual void ResetVisualNode(NiNode* pNode);    // 0x004f0a90 (slot 0x11C)
    virtual bool LoadMesh();                        // 0x004f0400 (slot 0x134)
    virtual bool ReloadBaseModel(const char* pcPath);   // 0x004f0600 (slot 0x140)
    // Loads the animations that come with the model. Working name.
    virtual bool LoadKeyframes();                   // 0x148: 0x004f0790

    KeyframeDefinition* m_pKeyframes;               // +0x30: the .kf file loaded with the model
};
MW_ASSERT_OFFSET(SceneObject, m_pKeyframes, 0x30);
MW_ASSERT_SIZE(SceneObject, 0x34);

// The record tags with a display name each. Working names.
extern int g_aiObjectTypeTags[24];                  // 0x007925fc
extern const char* g_apcObjectTypeNames[];          // 0x0079253c

void DetachBoundingBox(NiNode* pNode, bool bAllShapes);   // 0x00472b70: working name (body_part_nodes.h)
bool IsGold(PhysicalObject* pObject);               // a gold pile, or a reference to one


#endif // GAME_OBJECT_H
