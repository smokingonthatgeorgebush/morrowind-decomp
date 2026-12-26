// Mobile objects: the simulated side of references (MWSE MobileObject,
// MobileActor, MobileProjectile). Virtual slot names follow MWSE's vtables.
#ifndef GAME_MOBILE_H
#define GAME_MOBILE_H

#include <list>
#include <mw/common.h>
#include <game/ai_behavior.h>
#include <game/attack_state.h>
#include <game/actor.h>
#include <game/actor_animation_controller.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <game/statistic.h>
#include <ni/NiColor.h>
#include <ni/NiPoint3.h>
#include <ni/NiRefObject.h>

class NPC;

class AnimationData;
class Reference;
struct Vector3;
struct AIPackageConfig;
class Dialogue;
class TES3File;
class NiNode;
class NiPointLight;
class LightColor;
class AIPlanner;
class Cell;
class NiCollisionGroup;
class Weapon;
class Birthsign;
class MobileActor;
class MobileProjectile;
class SpellList;

// The light a mobile carries while a light effect is on it.
struct LightData {
    NiPointer<NiPointLight> m_spLight;   // +0x00
    unsigned int m_uiRadius;   // +0x04
    float m_fDimmer;           // +0x08: working name
};

// A direction stored as three shorts, 32767 for 1.
struct PackedNormal {
    PackedNormal() {}
    PackedNormal& operator=(const PackedNormal& kOther);       // 0x00553b60

    void Unpack(NiPoint3& kNormal) const {
        kNormal.x = m_sX * (1.0f / 32767.0f);
        kNormal.y = m_sY * (1.0f / 32767.0f);
        kNormal.z = m_sZ * (1.0f / 32767.0f);
    }

    short m_sX;
    short m_sY;
    short m_sZ;
};

// One collision result (0x40 bytes); a mobile keeps an array of 30.
struct Collision {
    bool m_bValid;                    // +0x00
    float m_fTime;                    // +0x04
    NiPoint3 m_kPoint;                // +0x08
    NiPoint3 m_kObjectPosition;       // +0x14
    NiPoint3 m_kVelocity;             // +0x20
    NiPointer<NiNode> m_spColliderRoot;   // +0x2C
    Reference* m_pColliderRef;        // +0x30
    NiPointer<NiNode> m_spNode34;     // +0x34
    PackedNormal m_kNormal;           // +0x38
    unsigned char m_ucCollisionType;  // +0x3E
    unsigned char m_ucProcessingState;// +0x3F

    Collision();                                               // 0x00405350
    ~Collision();                                              // 0x00405550
    Collision(const Collision& kOther);                        // 0x00405450
    Collision& operator=(const Collision& kOther);             // 0x00554710
    // Working name.
    void SetNormal(const class NiPoint3& kNormal);             // 0x00562d60
};
MW_ASSERT_SIZE(Collision, 0x40);

// Why an actor could not set off along a path. Working names.
enum PathFailure {
    PATH_FAILURE_NONE = 0,
    PATH_FAILURE_NO_TARGET = 1,    // it is dead, dying or can't be seen
    PATH_FAILURE_NO_GRID = 2,      // the cell has no path grid
    PATH_FAILURE_NO_WAY = 3,
    PATH_FAILURE_EMPTY = 4         // a way without a single point
};

// A pursuit as a save game stores it. Working name.
struct SavedPursuit {
    bool m_bHasDestination;          // +0x00
    char m_pad01[3];
    NiPoint3 m_kDestination;         // +0x04
};

// What an actor holds while pursuing another: it walks straight to the places
// where it noticed its quarry, one after the other. Working names.
struct PursuitData {
    PursuitData(MobileActor* pActor, MobileActor* pQuarry, bool bMayUsePathGrid, float fSightRange);   // 0x00576650
    PursuitData(const SavedPursuit* pSaved, MobileActor* pActor);   // 0x005769c0
    ~PursuitData();                  // 0x00576910
    void Save(TES3File* pFile);      // 0x00576a50
    void Update();                   // 0x00576be0
    void WalkToDestination();        // 0x00576de0

    bool HasDestination() const { return m_bHasDestination; }
    bool IsFinished() const { return m_bFinished; }
    bool NeedsPathGrid() const { return m_bNeedsPathGrid; }
    bool HasPathGrid() const { return m_bHasPathGrid; }
    void SetHasDestination(bool bHas) { m_bHasDestination = bHas; }
    void SetFinished(bool bFinished) { m_bFinished = bFinished; }
    void SetNeedsPathGrid(bool bNeeds) { m_bNeedsPathGrid = bNeeds; }
    void SetHasPathGrid(bool bHas) { m_bHasPathGrid = bHas; }

    std::list<NiPoint3> m_kPath;     // +0x00: the points to walk to
    MobileActor* m_pActor;           // +0x0C
    MobileActor* m_pQuarry;          // +0x10
    bool m_bHasDestination;          // +0x14
    bool m_bFinished;                // +0x15: caught up, or nowhere to go
    bool m_bNeedsPathGrid;           // +0x16: can't walk straight there
    bool m_bHasPathGrid;             // +0x17: the cell has one the actor may use
    bool m_bMayUsePathGrid;          // +0x18
    char m_pad19[3];
    NiPoint3 m_kQuarryPosition;      // +0x1C: where the quarry was noticed last
    NiPoint3 m_kDestination;         // +0x28: the point being walked to
    float m_fSightRange;             // +0x34
};
MW_ASSERT_SIZE(PursuitData, 0x38);

struct MobileType {
    int m_iType;   // a four-character code like a record's
};

// The kind of mobile object. Unlike ObjectTypeTag's, its constructor and
// destructor are called. It is a base class: only a base's destructor gets its
// address with a check for null, as ~MobileObject has it. Working names.
struct MobileTypeTag {
    MobileTypeTag();     // 0x004ee8a0
    ~MobileTypeTag();    // 0x006e9a00 (folded with every empty function)

    MobileType m_kObjectType;              // +0x04 of a MobileObject
};

class MobileObject : public MobileTypeTag {
public:
    MobileObject() { Initialize(); }
    MobileObject(Reference* pReference);                       // 0x0055e3e0
    virtual ~MobileObject();                                   // 0x00
    virtual void Save(TES3File* pFile);                        // 0x04
    virtual void Physics8(float fDeltaTime);                   // 0x08
    virtual void PhysicsC();                                   // 0x0C: 0x0055edd0
    virtual void ProcessMovement(float fDeltaTime);            // 0x10: 0x0055ef10
    virtual void GatherCollisions(float fDeltaTime);           // 0x14
    virtual void ResolveCollisions();                          // 0x18
    virtual void UpdateVisuals();                              // 0x1C
    virtual void Simulate();                                   // 0x20
    virtual bool IsActor();                                    // 0x24
    virtual void HandleMovementCollision(bool b);              // 0x28
    virtual void SetUseAirPhysicsFlag();                       // 0x2C
    virtual void ClearUseAirPhysicsFlag();                     // 0x30
    virtual void SetCollisionActive();                         // 0x34
    virtual void ClearCollisionActive();                       // 0x38
    virtual void SetupCollision();                             // 0x3C: 0x0055fa20
    virtual void SetPosition(float* pPosition);                // 0x40
    virtual void SetFacing(float fFacing);                     // 0x44: 0x0055fe70
    virtual NiMatrix3 GetOrientation();                        // 0x48
    virtual void SetReference(BaseObject* pObject);            // 0x4C
    virtual void JumpingFalling(bool b);                       // 0x50
    virtual void SetSlopeSliding(bool b);                      // 0x54
    virtual void SetCrouching(bool b);                         // 0x58
    virtual void SetWalking(bool b);                           // 0x5C
    virtual void SetRunning(bool b);                           // 0x60
    virtual void SetJumping(bool b);                           // 0x64
    virtual void SetLevitating(bool b);                        // 0x68
    virtual void WaterImpact(bool b);                          // 0x6C
    virtual void EnterLeaveSimulation(bool bEnter);            // 0x70
    virtual void SetActorFlag8(bool b);                        // 0x74
    virtual void SetActorFlag40(bool b);                       // 0x78
    virtual bool FindDropPointOnCollider(float f, NiNode* p, float* pf, float* pPoint);   // 0x7C
    virtual void OnActorCollision(int iCollision);             // 0x80 (MWSE: bool; the base version returns nothing)
    virtual bool OnObjectCollision(int iCollision, bool b);    // 0x84
    virtual bool OnTerrainCollision(int iCollision);           // 0x88
    virtual bool OnWaterCollision(int iCollision);             // 0x8C
    virtual bool OnActivatorCollision(int iCollision);         // 0x90
    virtual void CreateSceneLight();                           // 0x94
    // Working names. Of several movement flags the one that counts.
    unsigned int GetPrimaryMovementFlag(unsigned int uiFlags);   // 0x00561e80
    void ClearMovementFlags();                                 // 0x00561a20: actors keep the top five
    class Point3 GetNearestBoxSide(const NiPoint3& kCentre, const NiPoint3& kPoint);   // 0x00561a40
    void SetCell(Cell* pCell);                                 // 0x0055ff20: working name
    void Initialize();                                         // 0x0055e690: working name
    void GetCellCoordinates(int* piX, int* piY);               // 0x00561660: working name
    // The names are those in the functions' own warnings.
    void SetConstantVelocity(const NiPoint3& kVelocity);       // 0x0055e960
    void SetInstantVelocity(const NiPoint3& kVelocity);        // 0x0055eba0
    // Adds to the constant velocity, capped at the terminal fall speed. MWSE name.
    void UpdateConstantVelocity(const NiPoint3& kVelocity);    // 0x0055e7a0 (MWSE)
    // Adds to the instant velocity, as Move and MoveWorld do for an actor.
    void UpdateInstantVelocity(const NiPoint3& kVelocity);     // 0x0055ea90
    void EnterLeaveSimulationByDistance();                     // 0x0055ffc0
    // Finds what the next step hits in the land around; nothing indoors. Working name.
    void CollideWithTerrain(float fDeltaTime);                 // 0x00560150
    // The same for the surface of the water. Working name.
    void CollideWithWater(float fDeltaTime);                   // 0x00560be0
    // What every collision found goes through. Working name.
    void HandleCollision(Collision* pCollision);               // 0x0055f6b0
    // Lights the reference again once it has moved far enough, or for the first
    // time. Working name.
    void UpdateLighting();                                     // 0x005616a0
    NiPoint3* GetReferencePosition();                          // 0x0055fe60: folded getter
    NiPoint3* GetPosition();                                   // 0x00467360: a second copy of GetReferencePosition

    void SetLightEffectDiffuseCol(float fRed, float fGreen, float fBlue);   // 0x00562350
    void SetLightEffectFalloff(unsigned int uiRadius);         // 0x00562490
    void SetLightEffectDiffuseCol(LightColor kColor);          // 0x00562350: the same seen as taking a colour
    LightColor GetLightEffectDiffuseCol();                     // 0x0051a8a0: black without a light; working name
    // Adds a colour to the light effect's, creating the light when there is none.
    // Working name.
    void SetLightEffectColor(LightColor kColor);                  // 0x005623c0
    void RemoveLight();                                        // 0x00562510
    void ResetCollisionGroup();   // 0x0055ecb0
    void AddCollisionReferences(IteratedList* pReferences);   // 0x0055ed70: working name
    float GetFacing();                                         // 0x0055ff00: the reference's z rotation, 0 without one
    // Moves the reference to a point, refusing (with a warning) a NaN or
    // infinite x.
    void SetFootPoint(const NiPoint3& kPoint);                 // 0x00561960
    IteratedList* GetItemStacks();                                 // 0x00521620
    bool GetFlagWerewolf() { return (m_uiActorFlags >> 10) & 1; }   // 0x0050f6a0 out of line
    bool GetFlagInCombat() { return (m_uiActorFlags >> 16) & 1; }   // 0x0050f710 out of line
    float GetHeight() { return m_fHeight; }                    // 0x0050f590 out of line
    bool GetFlagBit21();                                       // 0x0050f6b0: actor flag 0x200000, no MWSE name
    bool GetFlagSpellReadied() { return (m_uiActorFlags >> 14) & 1; }   // 0x0050f820 out of line
    bool GetFlagWeaponDrawn() { return (m_uiActorFlags >> 13) & 1; }    // 0x0050f830 out of line
    // Sets or clears actor flag 0x80000000 (no MWSE name); BecomeWerewolf clears it.
    void SetFlagBit31(bool bSet);                              // 0x0050f880
    // Movement bits, called: 9 running, 10 sneaking, 11 swimming, 12 jumping,
    // 13 flying.
    bool GetMovementRunning();                                 // 0x0050f5b0
    bool GetMovementSneaking();                                // 0x0050f5a0
    bool GetMovementJumping();                                 // 0x0050f5c0
    bool GetMovementFlying();                                  // 0x0050f5d0
    Reference* GetReference() { return m_pReference; }         // 0x00467350 out of line
    void SetFlagAttacked(bool bSet);                           // 0x0050f670: MOBILE_FLAG_ATTACKED
    bool GetFlagAttacked() { return (m_uiActorFlags >> 17) & 1; }   // 0x0050f660 out of line
    void SetFlagBit28(bool bSet);                              // 0x0050f840: flag 0x10000000
    bool GetFlagBit28() { return (m_uiActorFlags >> 28) & 1; }
    bool GetFlagUnderwater() { return (m_uiActorFlags >> 11) & 1; }
    // A bit of m_uiActorFlags. Working name.
    bool GetActorBit(int iBit) { return (m_uiActorFlags >> iBit) & 1; }
    // A bit of m_usMovementFlags.
    bool GetMovementBit(int iBit) { return (m_usMovementFlags >> iBit) & 1; }
    bool GetPrevMovementBit(int iBit) { return (m_usPrevMovementFlags >> iBit) & 1; }
    bool GetMovementSwimming() { return (m_usMovementFlags >> 11) & 1; }   // 0x0050f5e0 out of line
    // MWSE IsCrittable (0x8000000).
    bool GetFlagCrittable() { return (m_uiActorFlags >> 27) & 1; }
    // Bit 25 (0x2000000) has no MWSE name; with no breath left it means the
    // actor is drowning.
    bool GetFlagBit25() { return (m_uiActorFlags >> 25) & 1; }

    // +0x04: MobileTypeTag
    unsigned short m_usMovementFlags;      // +0x08
    unsigned short m_usPrevMovementFlags;  // +0x0A
    int m_iUnknown0C;                      // +0x0C
    unsigned int m_uiActorFlags;           // +0x10 (MobileActorFlag)
    Reference* m_pReference;               // +0x14
    Collision* m_pCollisions;              // +0x18 (30 entries)
    short m_sCellX;                        // +0x1C
    short m_sCellY;                        // +0x1E
    short m_sCollisionSubCellX;            // +0x20
    short m_sCollisionSubCellY;            // +0x22
    short m_sUnknown24;                    // +0x24
    char m_pad26[2];
    float m_fCollisionDeltaTime;           // +0x28
    float m_fHeight;                       // +0x2C
    float m_afBoundSize[2];                // +0x30
    float m_fSimulationDistance;           // +0x38
    float m_afVelocity[3];                 // +0x3C
    float m_afImpulseVelocity[3];          // +0x48
    float m_afPositionAtLastLightUpdate[3];// +0x54
    NiCollisionGroup* m_pCollisionGroup;   // +0x60
    float m_fThisFrameDistanceMoved;       // +0x64
    float m_afThisFrameDeltaPosition[3];   // +0x68
    float m_fLastCollidePointZ;            // +0x74
    LightData* m_pLightMagicEffectData;    // +0x78
    unsigned char m_ucCountCollisionResults;   // +0x7C
};
MW_ASSERT_OFFSET(MobileObject, m_uiActorFlags, 0x10);
MW_ASSERT_OFFSET(MobileObject, m_pLightMagicEffectData, 0x78);
MW_ASSERT_SIZE(MobileObject, 0x80);

enum MobileActorFlag {
    MOBILE_FLAG_ACTIVE_IN_SIMULATION = 0x4,
    MOBILE_FLAG_AFFECTED_BY_GRAVITY = 0x10,
    MOBILE_FLAG_COLLISION_ACTIVE = 0x20,
    MOBILE_FLAG_USES_UNION_BV = 0x100,
    MOBILE_FLAG_WEREWOLF = 0x400,
    MOBILE_FLAG_UNDERWATER = 0x800,
    MOBILE_FLAG_TALKED_TO = 0x1000,
    MOBILE_FLAG_WEAPON_DRAWN = 0x2000,
    MOBILE_FLAG_SPELL_READIED = 0x4000,
    MOBILE_FLAG_COMMANDED = 0x8000,   // working name: set and cleared by the Command effects
    MOBILE_FLAG_IN_COMBAT = 0x10000,
    MOBILE_FLAG_ATTACKED = 0x20000,
    MOBILE_FLAG_GROUND_COLLISION = 0x200000,
    MOBILE_FLAG_PUSHED_ASIDE = 0x800000,   // working name: Physics8 moves the actor to its free corners
    MOBILE_FLAG_CRITTABLE = 0x8000000,   // unaware of its attacker (MWSE IsCrittable)
    // Whether the actor has noticed the sneaking player (MWSE PCHidden, PCDetected).
    MOBILE_FLAG_PLAYER_HIDDEN = 0x20000000,
    MOBILE_FLAG_PLAYER_DETECTED = 0x40000000
};

// How a mobile moves (MWSE ActorMovement).
// MobileActor::m_cActorType.
enum ActorType {
    ACTOR_TYPE_CREATURE = 0,
    ACTOR_TYPE_NPC = 1,
    ACTOR_TYPE_PLAYER = 2
};

enum MobileMovementFlag {
    MOVEMENT_FORWARD = 0x1,
    MOVEMENT_BACK = 0x2,
    MOVEMENT_LEFT = 0x4,
    MOVEMENT_RIGHT = 0x8,
    MOVEMENT_ANY_DIRECTION = 0xF,
    MOVEMENT_TURN_LEFT = 0x10,
    MOVEMENT_TURN_RIGHT = 0x20,
    MOVEMENT_WALKING = 0x100,
    MOVEMENT_RUNNING = 0x200,
    MOVEMENT_SNEAKING = 0x400,
    MOVEMENT_SWIMMING = 0x800,
    MOVEMENT_JUMPING = 0x1000,
    MOVEMENT_FLYING = 0x2000,
    MOVEMENT_FALLING = 0x4000,
    MOVEMENT_SLIDING = 0x8000
};

// Indices into MobileActor::m_akAttributes (MWSE Attribute).
enum Attribute {
    ATTRIBUTE_STRENGTH = 0,
    ATTRIBUTE_INTELLIGENCE = 1,
    ATTRIBUTE_WILLPOWER = 2,
    ATTRIBUTE_AGILITY = 3,
    ATTRIBUTE_SPEED = 4,
    ATTRIBUTE_ENDURANCE = 5,
    ATTRIBUTE_PERSONALITY = 6,
    ATTRIBUTE_LUCK = 7
};

// Indices into MobileActor::m_aiEffectAttributes.
enum EffectAttribute {
    EFFECT_ATTRIBUTE_ATTACK_BONUS = 0,
    EFFECT_ATTRIBUTE_SANCTUARY = 1,
    EFFECT_ATTRIBUTE_RESIST_MAGICKA = 2,
    EFFECT_ATTRIBUTE_RESIST_FIRE = 3,
    EFFECT_ATTRIBUTE_RESIST_FROST = 4,
    EFFECT_ATTRIBUTE_RESIST_SHOCK = 5,
    EFFECT_ATTRIBUTE_RESIST_COMMON_DISEASE = 6,
    EFFECT_ATTRIBUTE_RESIST_BLIGHT_DISEASE = 7,
    EFFECT_ATTRIBUTE_RESIST_CORPRUS = 8,
    EFFECT_ATTRIBUTE_RESIST_POISON = 9,
    EFFECT_ATTRIBUTE_RESIST_PARALYSIS = 10,
    EFFECT_ATTRIBUTE_CHAMELEON = 11,
    EFFECT_ATTRIBUTE_RESIST_NORMAL_WEAPONS = 12,
    EFFECT_ATTRIBUTE_WATER_BREATHING = 13,
    EFFECT_ATTRIBUTE_WATER_WALKING = 14,
    EFFECT_ATTRIBUTE_SWIFT_SWIM = 15,
    EFFECT_ATTRIBUTE_JUMP = 16,
    EFFECT_ATTRIBUTE_LEVITATE = 17,
    EFFECT_ATTRIBUTE_SHIELD = 18,
    EFFECT_ATTRIBUTE_SOUND = 19,
    EFFECT_ATTRIBUTE_SILENCE = 20,
    EFFECT_ATTRIBUTE_BLIND = 21,
    EFFECT_ATTRIBUTE_PARALYZE = 22,
    EFFECT_ATTRIBUTE_INVISIBILITY = 23
};

// A unit vector packed as shorts scaled by 16384. Working names.
struct QuantizedDirection {
    short x, y, z;
};
NiPoint3 UnpackDirection(QuantizedDirection kPacked);   // 0x00532170
extern short g_asZeroDirection[3];   // 0x007de70c: working name

// What an actor is doing (MWSE ActionData), kept twice: now and before combat.
class CrimeEvent;

// A std::list<CrimeEvent> by layout; only the out-of-line members are declared.
class CrimeEventList {
public:
    void push_back(const CrimeEvent& kCrime);   // 0x0050f4b0 (std::list<CrimeEvent>::push_back)

    void* m_pAllocator;   // +0x00
    void* m_pHead;        // +0x04
    unsigned int m_uiSize;   // +0x08
};

struct ActionData {
    ActionData();                                          // 0x0052e7a0
    ActionData& operator=(const ActionData& kOther);   // 0x0052f690 (memberwise)
    void SetAIBehaviorState(signed char cState) { m_cAIBehaviorState = cState; }   // 0x0050f640 out of line
    void SetAnimStateAttack(unsigned char ucState);        // 0x0050f650
    void SetPositionBeforeCombat(const NiPoint3& kPosition) { m_kLastPositionBeforeCombat = kPosition; }
    void SetFacingBeforeCombat(short sFacing) { m_sRescaledFacingBeforeCombat = sFacing; }
    void SetAttackSwing(float fSwing) { m_fAttackSwing = fSwing; }
    void SetSwingTimer(float fTimer) { m_fSwingTimer = fTimer; }
    void SetPhysicalDamage(float fDamage) { m_fPhysicalDamage = fDamage; }
    void SetBlockingState(unsigned char ucState) { m_ucBlockingState = ucState; }
    void SetAnimGroupStunEffect(unsigned char ucGroup) { m_ucAnimGroupStunEffect = ucGroup; }
    void SetPhysicalAttackType(unsigned char ucType) { m_ucPhysicalAttackType = ucType; }
    void SetAnimGroupBlocking(unsigned char ucGroup) { m_ucAnimGroupBlocking = ucGroup; }
    void SetAnimSectionCurrentAction(unsigned char ucSection) { m_ucAnimSectionCurrentAction = ucSection; }
    MobileActor* GetTarget() { return m_pTarget; }         // 0x0050f630 out of line
    short m_sFightAttrCombatChange;          // +0x00
    short m_sDispositionCombatChange;        // +0x02
    float m_fAttackSwing;                    // +0x04
    float m_fSwingTimer;                     // +0x08
    float m_fPhysicalDamage;                 // +0x0C
    signed char m_cAIBehaviorState;          // +0x10
    unsigned char m_ucAnimStateAttack;       // +0x11
    unsigned char m_ucBlockingState;         // +0x12
    unsigned char m_ucAnimGroupStunEffect;   // +0x13
    unsigned char m_ucPhysicalAttackType;    // +0x14
    unsigned char m_ucAnimSectionCurrentAction;   // +0x15
    unsigned char m_ucAnimGroupCurrentAction;     // +0x16
    unsigned char m_ucAnimGroupBlocking;     // +0x17
    short m_asQuantizedHitAngle[3];          // +0x18
    short m_sRescaledFacingBeforeCombat;     // +0x1E
    MobileActor* m_pTarget;                  // +0x20
    MobileActor* m_pHitTarget;               // +0x24
    unsigned short m_usLastBarterHoursPassed;   // +0x28
    char m_pad2A[2];
    BaseObject* m_pStolenFromFactionOrNPC;   // +0x2C
    bool m_bAttackWasBlocked;                // +0x30
    char m_pad31[3];
    MobileProjectile* m_pNockedProjectile;   // +0x34
    short m_sCountAIPackages;                // +0x38
    char m_pad3A[2];
    NiPoint3 m_kHomePosition;                // +0x3C: where it goes back to when it has no other place; working name
    NiPoint3 m_kUnknown48;                   // +0x48
    NiPoint3 m_kLastPositionBeforeCombat;    // +0x54
    NiPoint3 m_kWalkDestination;             // +0x60
    float m_fLastWitnessedCrimeTimestamp;    // +0x6C

    // Working names; the second argument is unused.
    void SetTarget(MobileActor* pActor, int iUnused);      // 0x0052e870
    void SetHitAngle(const NiPoint3& kAngle);              // 0x00532120
    void SetHitTarget(MobileActor* pActor, int iUnused);   // 0x0052e890
};
MW_ASSERT_OFFSET(ActionData, m_ucAnimStateAttack, 0x11);
MW_ASSERT_OFFSET(ActionData, m_pNockedProjectile, 0x34);
MW_ASSERT_SIZE(ActionData, 0x70);

// One magic effect on an actor (MWSE ActiveMagicEffect).
struct ActiveMagicEffect {
    void Reset() {
        m_uiMagicInstanceSerial = 0;
        m_ucMagicInstanceEffectIndex = 0;
        m_sMagicEffectID = -1;
        m_bIsHarmful = false;
        m_bIsIllegalSummon = false;
        m_usDuration = 0;
        m_usUnresistedMagnitude = 0;
        m_cSkillOrAttributeID = -1;
    }

    // Working name: member by member (out of line at 0x00539ce0).
    void CopyFrom(const ActiveMagicEffect& kOther) {
        m_uiMagicInstanceSerial = kOther.m_uiMagicInstanceSerial;
        m_ucMagicInstanceEffectIndex = kOther.m_ucMagicInstanceEffectIndex;
        m_sMagicEffectID = kOther.m_sMagicEffectID;
        m_bIsHarmful = kOther.m_bIsHarmful;
        m_bIsIllegalSummon = kOther.m_bIsIllegalSummon;
        m_usDuration = kOther.m_usDuration;
        m_usUnresistedMagnitude = kOther.m_usUnresistedMagnitude;
        m_cSkillOrAttributeID = kOther.m_cSkillOrAttributeID;
    }

    unsigned int m_uiMagicInstanceSerial;    // +0x00
    unsigned char m_ucMagicInstanceEffectIndex;   // +0x04
    char m_pad05;
    short m_sMagicEffectID;                  // +0x06
    bool m_bIsHarmful;                       // +0x08
    bool m_bIsIllegalSummon;                 // +0x09
    unsigned short m_usDuration;             // +0x0A
    unsigned short m_usUnresistedMagnitude;  // +0x0C
    signed char m_cSkillOrAttributeID;       // +0x0E
    char m_pad0F;
};

// The actor's active effects: a VC6 std::list (MWSE se::Deque) laid out as an
// allocator, a sentinel node and a count.
struct ActiveMagicEffectNode {
    ActiveMagicEffectNode* m_pNext;          // +0x00
    ActiveMagicEffectNode* m_pPrev;          // +0x04
    ActiveMagicEffect m_kData;               // +0x08
};
// Its iterator (std::list's). The out-of-line copies are noted.
class ActiveMagicEffectIterator {
public:
    ActiveMagicEffectIterator() {}                                      // 0x0050f440 out of line
    ActiveMagicEffectIterator(ActiveMagicEffectNode* pNode) : m_pNode(pNode) {}
    bool operator!=(const ActiveMagicEffectIterator& kOther) const {   // 0x0050f490 out of line
        return m_pNode != kOther.m_pNode;
    }
    ActiveMagicEffect& operator*() const { return m_pNode->m_kData; }  // 0x0050f450 out of line
    ActiveMagicEffectIterator operator++(int) {                         // 0x0050f480 out of line
        ActiveMagicEffectIterator kOld = *this;
        m_pNode = m_pNode->m_pNext;
        return kOld;
    }

    ActiveMagicEffectNode* m_pNode;          // +0x00
};
struct ActiveMagicEffectList {
    bool RemoveBySerial(unsigned int uiSerial, unsigned char ucEffectIndex);   // 0x0055c9d0
    // end() when there is none. Working name.
    ActiveMagicEffectIterator FindBySerial(unsigned int uiSerial, unsigned char ucEffectIndex);   // 0x0055ca30
    ActiveMagicEffectIterator begin() { return ActiveMagicEffectIterator(m_pHead->m_pNext); }   // 0x0058d240 out of line
    ActiveMagicEffectIterator end() { return ActiveMagicEffectIterator(m_pHead); }               // 0x0050f430 out of line

    char m_cAllocator;                       // +0x00
    char m_pad01[3];
    ActiveMagicEffectNode* m_pHead;          // +0x04: the sentinel
    unsigned int m_uiCount;                  // +0x08
};

// Which corners around a blocked actor are free. Two together are a side.
// Working names.
enum ActorCorner {
    ACTOR_CORNER_BACK_LEFT = 0x1,
    ACTOR_CORNER_BACK_RIGHT = 0x2,
    ACTOR_CORNER_FRONT_LEFT = 0x4,
    ACTOR_CORNER_FRONT_RIGHT = 0x8,
    ACTOR_CORNERS_ALL = 0xF,
    ACTOR_CORNERS_MARK = 0x10   // added to the bits at times; taken off before they are used
};

// What a moving actor does about each thing it hits, by how it is moving (the
// movement flag in the name). Several are the same code, which the linker
// folded. Working names throughout.
class CollisionResolver {
public:
    bool TerrainGround(MobileObject* pMobile, Collision* pCollision);   // 0x0054ec30
    bool TerrainSwimming(MobileObject* pMobile, Collision* pCollision);   // 0x0054f560
    bool Terrain1000(MobileObject* pMobile, Collision* pCollision);   // 0x0054f120
    bool Terrain2000(MobileObject* pMobile, Collision* pCollision);   // 0x0054f560
    bool TerrainFalling(MobileObject* pMobile, Collision* pCollision);   // 0x0054f140
    bool ObjectGround(MobileObject* pMobile, Collision* pCollision, bool b);   // 0x0054f940
    bool ObjectSwimming(MobileObject* pMobile, Collision* pCollision, bool b);   // 0x005509a0
    bool Object1000(MobileObject* pMobile, Collision* pCollision, bool b);   // 0x0054ffc0
    bool Object2000(MobileObject* pMobile, Collision* pCollision, bool b);   // 0x005504c0
    bool ObjectFalling(MobileObject* pMobile, Collision* pCollision, bool b);   // 0x0054ffe0
    bool Object8000(MobileObject* pMobile, Collision* pCollision, bool b);   // 0x0054ffe0
    void ActorGround(MobileObject* pMobile, Collision* pCollision);   // 0x005511d0
    void ActorSwimming(MobileObject* pMobile, Collision* pCollision);   // 0x005516f0
    void Actor1000(MobileObject* pMobile, Collision* pCollision);   // 0x005516f0
    void Actor2000(MobileObject* pMobile, Collision* pCollision);   // 0x005516f0
    void ActorFalling(MobileObject* pMobile, Collision* pCollision);   // 0x00551710
    // An actor against an object: the object's response, then the actor's
    // own. Working names.
    bool ActorHitObjectFalling(MobileObject* pMobile, Collision* pCollision);   // 0x00551150
    bool ActorHitObject2000(MobileObject* pMobile, Collision* pCollision);   // 0x00551180
    bool ActorHitObject1000(MobileObject* pMobile, Collision* pCollision);   // 0x00551150 (folded with ActorHitObjectFalling)
    bool ActorHitObjectGround(MobileObject* pMobile, Collision* pCollision);   // 0x00550df0
    bool ActorHitObjectSwimming(MobileObject* pMobile, Collision* pCollision);   // 0x005511b0: forwards to ActorHitObjectGround
    // Turns a door back that hits the mobile, and passes the velocity of any
    // other object on to it.
    void PropTransferVelocity(MobileObject* pMobile, Collision* pCollision);   // 0x00551af0
    // Whether a point is on the side of the door that its panel faces.
    // pNormal, if given, gets that direction. Working name.
    bool IsInFrontOfDoor(Reference* pDoor, Vector3 kPoint, NiPoint3* pNormal);   // 0x00551df0
};
extern CollisionResolver g_kCollisionResolver;   // 0x007cf5b8: working name

// Whether one point at a height has a line of sight to another.
bool CanSee(const NiPoint3* pFrom, float fFromHeight, const NiPoint3* pTo, float fToHeight);   // 0x0053b200

// How far an actor is with going back to where it was before a fight, a step
// at a time (MobileActor::ReturnFromCombat). Working names.
enum CombatReturnStage {
    COMBAT_RETURN_NONE = 0,
    COMBAT_RETURN_START = 1,   // stop, and see whether an AI package takes over
    COMBAT_RETURN_TURN = 2,    // turn towards the old position
    COMBAT_RETURN_WALK = 3,    // walk there
    COMBAT_RETURN_FACE = 4     // turn the way it was facing
};

// What MobileActor::RateTarget comes up with. Working names.
enum TargetReaction {
    TARGET_REACTION_NONE = 0,
    TARGET_REACTION_GREET = 1,
    TARGET_REACTION_FIGHT = 2,
    TARGET_REACTION_CRIME = 3,   // has a bounty
    TARGET_REACTION_AVOID = 4    // is in a fight nearby
};

class MobileActor : public MobileObject {
public:
    // The attack range: hand-to-hand reach, a melee weapon's reach, or for
    // spells and projectiles a speed. MWSE getAttackReach.
    float GetAttackReach();                                    // 0x005584c0
    MobileActor(Reference* pReference);                        // 0x0051f600
    virtual ~MobileActor();                                    // 0x0051f970
    virtual void Save(TES3File* pFile);                        // 0x04 (override): 0x0051ffc0
    Actor* GetActorBase();                                     // 0x00521610: working name
    void Resurrect(bool bResetState);                          // 0x00529af0: working name
    void StartDialogue();                                      // 0x00529260 (MWSE startDialogue)
    virtual bool OnObjectCollision(int iCollision, bool b);    // 0x84 (override): 0x005233b0
    virtual bool OnTerrainCollision(int iCollision);           // 0x88 (override): 0x00523310
    virtual void OnActorCollision(int iCollision);             // 0x80 (override): 0x005234a0
    virtual bool OnActivatorCollision(int iCollision);         // 0x90 (override): 0x00523590 (MWSE)
    virtual void SetReference(BaseObject* pObject);            // 0x4C (override): 0x005218f0
    virtual void JumpingFalling(bool bFalling);                // 0x50 (override): 0x005295d0
    virtual void WaterImpact(bool bEntering);                  // 0x6C (override): 0x00529880
    virtual void SetPosition(float* pPosition);                // 0x40 (override): 0x00524c40
    virtual void SetActorFlag40(bool bSet);                    // 0x78 (override): 0x00525200
    virtual void Physics8(float fDeltaTime);                   // 0x08 (override): 0x00523700
    virtual void GatherCollisions(float fDeltaTime);           // 0x14 (override): 0x00522ae0
    virtual void EnterLeaveSimulation(bool bEnter);            // 0x70 (override): 0x00524960
    virtual void SetFacing(float fFacing);                     // 0x44 (override): 0x00524c50
    virtual NiMatrix3 GetOrientation();                        // 0x48 (override): 0x00524ca0
    bool IsActiveInline();   // IsActive as inlined by some callers: game/mobile_active.h
    // Working name: playing, or past, the death animation.
    bool IsDyingOrDeadAnim() {
        return m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD || m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DYING;
    }
    // Working names for the next five.
    void SetAnimationController(ActorAnimationController* pController);   // 0x00521670
    int GetWeaponTypeOffset();                                 // 0x00527ac0
    int GetWeaponTypeGroup();                                  // 0x00527b40
    // Adds to the inventory and equips; the player's menu is told.
    EquipmentStack* AddAndEquipItem(BaseObject* pObject, ItemData* pItemData, int iCount);   // 0x0052d070
    // Ends the fights among this actor's friends, and its target's.
    void StopAlliesFighting();                                 // 0x005564f0: working name
    // m_cUnknown224 of the actor's friends that are in play: the first one's
    // (-1 for no friend), and all of them, except where it is 3. Working names.
    int GetFriendsState224();                                  // 0x00556de0
    void SetFriendsState224(int iState);                       // 0x00556e50
    // Working names. Back to the last good position.
    void StepBack();                                           // 0x005231e0
    bool IsInDarkness();                                       // 0x00524d00
    void RecoverFatigue();                                     // 0x005272c0
    void UpdateCorpseFloatingUp();                               // 0x0052e8b0
    bool TurnToFacing(float fFacing);                          // 0x0052f540
    void UpdateForcedCast();                                   // 0x0052f830
    float GetFightBonusForBounty(MobileActor* pTarget);        // 0x00531870
    float GetFightBonusForNearbyFight(MobileActor* pTarget);   // 0x00531d70
    // Working placeholder.
    // Statistic getters where the original calls them out of line.
    Statistic* GetAttribute(int iAttribute);                   // 0x0050f720: &m_akAttributes[i]
    int GetActorType();                                        // 0x0050f700: m_cActorType
    Statistic* GetHealthStatistic();                           // 0x0050f740: &m_kHealth
    Statistic* GetMagickaStatistic();                          // 0x0050f750: &m_kMagicka
    Statistic* GetFatigueStatistic();                          // 0x0050f760: &m_kFatigue
    int GetEffectAttribute(int iEffect);                       // 0x0050f7b0: m_aiEffectAttributes[i]
    void SetEffectAttribute(int iEffect, int iValue);          // 0x0050f7c0
    // The moment a swing lands: rolls the hit and the damage.
    void ResolveSwing();                                       // 0x00556810: working name
    void DamageReadiedWeapon();                                // 0x005583d0: working name
    // Whether the water there is deep enough for the actor to swim in.
    bool CanSwimAt(const NiPoint3* pPoint);                    // 0x005287d0: working name
    // Whether there is a floor to walk on close to a point. Working name.
    bool HasFloorAt(const NiPoint3* pPoint);                   // 0x00528440
    // Runs down the held breath under water and hurts the actor once it is out.
    // Working name.
    void UpdateHeldBreath(float fDeltaTime);                   // 0x005298e0
    bool CanBreathe();                                         // 0x005299f0: working name
    void DriftWhileSwimming();                                 // 0x00528870: working name
    void DriftWhileFlying();                                   // 0x00528c10: working name
    // Working name. Up to 511 units away along each axis, or by the active
    // package.
    void ChooseRandomDestination();                            // 0x00528d30
    bool CanFlyAt(const NiPoint3* pPoint);                     // 0x005289d0: working name
    bool CanWalkAt(const NiPoint3* pPoint);                    // 0x00528630: working name
    const char* GetBaseObjectName();                           // 0x00554700: working name
    void WitnessCrime(class CrimeEvent kEvent);              // 0x00521dc0: working name
    void StopPursuit();                                        // 0x0052fbb0: working name
    void SetReadiedWeapon(EquipmentStack* pStack);             // 0x0052cb70 (MWSE)
    void UseItem(BaseObject* pObject, ItemData* pItemData);    // 0x0052ccb0: working name
    // Working names. Moves a swimming or flying actor up or down; true once it
    // is level with the point, or need not be.
    bool AdjustHeightTo(const NiPoint3* pPoint);               // 0x00526bb0
    bool AdjustHeightToActor(MobileActor* pTarget);            // 0x00526ac0
    // Heads up when it is under water with less than half its breath left; true
    // if it had to. Working name.
    bool SurfaceForAir();                                      // 0x00527410
    void ClearFields();                                        // 0x0051fd20: working name
    void SetList3A0(void* pList);                              // 0x0052d3a0: working name
    // Keeps away from a fight nearby. Working name.
    void StartAvoiding(int iUnused);                           // 0x00531e70
    // Working names. The first is what ActionData's state AI_BEHAVIOR_AVOID
    // does, the second AI_BEHAVIOR_ALARMED.
    void UpdateAvoid();                                        // 0x00531f20
    void UpdateAlarmed();                                      // 0x00531a00
    float GetGreetRating(MobileActor* pTarget);                // 0x00530df0
    void StartPursuit(MobileActor* pTarget, bool bFindPath);   // 0x0052fa00
    // True once it is there, or cannot walk.
    bool WalkTo(NiPoint3* pPoint);                             // 0x00547e30
    void StartPathTo(struct Vector3 kPoint);                   // 0x00530040: plans a path; working name
    void StartPathToActor(MobileActor* pTarget);               // 0x0052fc50: the same to another actor; working name
    void CreateAnimationController();                          // 0x005216b0: working name
    bool FoundUsableFloor();                                   // 0x0052d420
    void ActivateAbilities();                                  // 0x0052c9b0
    void BurnOutLight();                                       // 0x00525100
    Actor* GetActorBaseInline();   // GetActorBase as inlined by some callers: game/mobile_actor_base.h
    void StartCombat(MobileActor* pTarget);                   // 0x00530470 (MWSE: startCombat)
    // Turns towards a point by at most fMaxStep degrees. Working name.
    bool TurnTowards(const NiPoint3* pPoint, float fMaxStep, bool bFromReference);   // 0x005266d0
    // Working names. Moves to a point in a cell, facing the given degrees.
    void Teleport(NiPoint3 kPosition, float fDegrees, Cell* pCell, bool bUnknown);   // 0x0052bfc0
    // Only the player's crimes are answered; a small enough bounty just gets
    // the actor's attention.
    void RespondToCrime(MobileActor* pCriminal, int iBountyLimit, bool bAttack);     // 0x00531980
    // Two actors start to fight: the friends of each attack the other, or are
    // told through their script when the player hit them. Working name.
    void AlertAlliesAgainst(MobileActor* pFirst, MobileActor* pSecond);   // 0x00556320
    void ReleaseNockedProjectile();                            // 0x00528200: working name
    ActorAnimationController* GetAnimationController();        // 0x005264b0: working name
    void StopMoving();                                         // 0x00561a20: working name
    // The one movement kind among the flags. Working name.
    int GetMovementKind(int iFlags);                           // 0x00561e80
    // Takes the state a save game keeps for an actor (the ACDT record).
    // Working name.
    virtual void LoadActorData(const void* pSaved);            // 0x98
    virtual int GetDispositionRaw();                           // 0x9C
    virtual void CalculateNPCWidth();                          // 0xA0
    virtual void CalculateNPCHeight();                         // 0xA4
    virtual void DecideActionAI();                             // 0xA8
    virtual bool Is3rdPerson();                                // 0xAC
    virtual void ChangeWerewolf(bool b);                       // 0xB0
    virtual float CalculateWalkSpeed();                        // 0xB4
    virtual void OnDeath();                                    // 0xB8
    virtual int GetWeaponAttackMin();                          // 0xBC
    virtual int GetWeaponAttackMax();                          // 0xC0
    virtual void CalculateWeaponDamage();                      // 0xC4
    virtual float GetWeaponSwingWeightProduct();               // 0xC8
    virtual AnimationData* GetAnimationAttachment();           // 0xCC
    virtual SkillStatistic* GetSkillStatistic(int iSkill);     // 0xD0
    virtual float GetSkillValue(int iSkill);                   // 0xD4
    virtual bool GetVampire();                                 // 0xD8
    virtual void SetVampire(bool bVampire);                    // 0xDC
    virtual float ApplyArmorRating(float fDamage, float fSwing, bool bDamageEquipment);   // 0xE0
    virtual float CalculateArmorRating(int iUnknown);          // 0xE4
    virtual float GetReadiedWeaponCurrentSkill();              // 0xE8
    virtual unsigned char GetReadiedWeaponAnimationGroup();    // 0xEC
    virtual void OnWeaponEquip();                              // 0xF0
    virtual void OnReleaseProjectile();                        // 0xF4
    virtual void OnNewProjectile();                            // 0xF8
    virtual void ResolveArrowBone();                           // 0xFC
    virtual void SetArrowBone(int iUnknown);                   // 0x100
    virtual bool DropObjectRayTests();                         // 0x104

    bool IsActive();                                           // 0x0050f5f0
    // Starts casting at pTarget (if given), first saving the position,
    // facing and action state to return to unless already in a combat
    // action.
    void ForceSpellCast(MobileActor* pTarget);                 // 0x0052f790
    Cell* GetCell();                                           // 0x00521630
    float GetBootsWeight();                                    // 0x00526f30
    float CalculateRunSpeed();                                 // 0x00527050
    float CalculateSwimRunSpeed();                             // 0x00527130: working name
    void UpdateSettling();                                     // 0x005239c0: working name
    // Another actor died or is going away: forget about it.
    void NotifyActorDeadOrDestroyed(MobileActor* pActor);      // 0x0051feb0
    void ApplyEquippedConstantEffectEnchantments();            // 0x0052cf40
    // The signed angle in degrees from a facing to a point.
    float GetViewToPointWithFacing(float fFacing, NiPoint3* pPoint);   // 0x005264c0
    void TurnToPoint(NiPoint3* pPoint);                        // 0x005265a0: working name
    void TurnToFace(NiPoint3* pPoint);                         // 0x00526db0: working name
    void ClearUnknown1B8();                                       // drops what +0x1B8 refers to
    float CalculateSwimSpeed();                                // 0x005270b0
    float CalculateFlySpeed();                                 // 0x005271f0
    // Magicka, encumbrance and fatigue from the attributes; pChanged limits
    // the work to what depends on that statistic (0: everything).
    void CalcDerivedStats(Statistic* pChanged);                // 0x00527bc0
    // Whether the actor stands in water deeper than its swim height (plus
    // fDepth). Working name.
    bool IsUnderwater(float fDepth);                           // 0x005293b0
    bool IsNotKnockedDownOrOut();                              // 0x00527580
    int GetGoldHeld();                                         // 0x0052b450
    bool IsKnockedDown();                                      // 0x005275d0
    bool IsKnockedOut();                                       // 0x005275f0
    float GetFatigueTerm();                                    // 0x00527610
    // Whether this actor catches pThief taking an item worth iValue. MWSE
    // name; true means the theft is noticed.
    bool Pickpocket(int iValue, MobileActor* pThief);          // 0x0052afd0
    void ModFatigue(float fDelta, bool bCapped);             // changes the fatigue
    // A hand-to-hand hit: plays the hit sound, takes the fatigue (scaled by
    // the swing) and maybe a hit voice and stagger; returns the fatigue taken.
    float ApplyFatigueDamage(float fDamage, float fSwing, bool bAlwaysPlayHitVoice);   // 0x005581b0 (MWSE)
    void ApplyJumpFatigueCost();                               // 0x00527a60
    void UnreadyWeapon();                                      // 0x00528000
    bool IsWeaponAnimNotCreatureAttack();                      // 0x00528050
    void SteerAlong(NiPoint3 kNormal);                         // 0x00548af0: working name
    float GetFacingOffsetByDegrees(float fValue);                          // 0x00528f40: working name
    bool GetBasePositionIsUnderwater();                        // 0x00529540
    void SetCurrentMagicFromSourceCombo(MagicSourceCombo kSource);   // 0x0052b220
    // The same function, for callers that push the pair as two constants.
    void SetCurrentMagicFromSourceCombo(void* pSource, int iType);   // 0x0052b220
    void SetCurrentMagicFromSpell(Spell* pSpell);              // 0x0052b390
    void SetCurrentMagicFromObject(BaseObject* pSource);       // inline
    Collision GetLastCollision();                              // 0x005370f0: a copy of m_kCollision1D4; working name
    void SetCurrentMagicFromEquipmentStack(EquipmentStack* pStack);   // 0x0052b2a0
    IteratedList* GetCombatSpellList();                        // 0x0052b3c0
    SpellList* GetSpellList();                                 // 0x0052b3d0
    void ApplyShieldWear(float fDamage);                       // 0x00558690
    // Puts up the shield or light that goes with what is readied.
    void UpdateOffhand();                                      // 0x0052d5b0
    void ModGoldHeld(int iAmount);                             // 0x0052b480
    // Joins a side: the new friend and this actor's friends take each other
    // as friends and stop targeting one another.
    void AddFriendlyActor(MobileActor* pFriend);               // 0x00521b70
    // Drops out of combat. Working name.
    void ResetCombatState();                                   // 0x00531c30
    // Saves what the actor was doing and greets the target. Working name.
    void StartGreeting(int iUnused);                           // 0x0052f930
    // Drops the path. After a failure an actor out of combat goes back to where
    // it was, otherwise it returns to its target. Working name.
    void StopFleeing(int iFailure);                            // 0x00530390: a PathFailure
    bool PlayVoiceover(int iVoiceover);                        // 0x00528f80
    // Picks a target among the actors around it. Name from its lock label.
    void ScanForTargets();                                     // 0x00558bc0
    // What the actor feels like doing about another one (TargetReaction); it
    // becomes the target if that is more pressing than what was found before.
    int RateTarget(MobileActor* pActor);                       // 0x00530750: working name
    // Working names. Takes a light out in the dark and puts it away again.
    void UpdateCarriedLight();                                 // 0x00524e40
    // Goes back to where it was before a fight and to what it was doing.
    void ReturnFromCombat();                                   // 0x0052f010
    // Turns towards a point once that is more than fMaxAngle degrees off, by up
    // to 15 degrees a call; true when there is nothing to turn.
    bool KeepFacing(NiPoint3* pPoint, float fMaxAngle);  // 0x005268f0
    // Hands the AI package to the actor (the callers pass 0 to clear it).
    void SetAIPackage(AIPackageConfig* pConfig);               // 0x0052d360
    // Takes the damage (scaled by the difficulty for the player and for the
    // player's attacks), plays the hit or drowning sound and handles death.
    // True when this kills the actor.
    bool ApplyHealthDamage(float fDamage, bool bIsPlayerAttack, bool bScaleWithDifficulty, bool bDoNotChangeHealth);   // 0x00557cf0
    void HitStunTestAndReportCrime(float fDamage, bool bWasKillingBlow);   // 0x00557840
    // A melee or projectile hit of pAttacker (may be 0) on pDefender. A
    // member that ignores this.
    void ApplyPhysicalHit(MobileActor* pAttacker, MobileActor* pDefender, float fDamage, float fSwing, MobileProjectile* pProjectile, bool bAlwaysPlayHitVoice);   // 0x005568f0
    float GetActionWeightFight(MobileActor* pTarget);          // 0x00530a20
    // Takes a placed item into the inventory, reporting the theft of an owned
    // one; hands the number of items back. Working name.
    void PickUpItem(Reference* pReference, int* piCount);      // 0x0052c010
    bool IsValidCombatTarget(MobileActor* pTarget, bool bMustDetect);  // 0x005588f0: working name
    void RetireMagic();                                        // 0x0052c990
    // Picks a target and an action and carries it out, a step every frame.
    void UpdateCombat();                                       // 0x00559120: working name
    bool StopCombat(bool bForce);                              // 0x00558720
    IteratedList* GetTargetActorList();                        // 0x00521b60: folded getter
    IteratedList* GetFriendlyActorList();                      // 0x00521b50: folded getter
    // Working names. A friendly actor puts up with the player's first few hits.
    bool CountsHitAsHostile(MobileActor* pAttacker);           // 0x00556ed0
    // Nothing happens to the dying, or to the player in god mode.
    void TakeDamage(float fDamage, bool bIsPlayerAttack);      // 0x005577f0
    // Targets the first listed actor that will do. True if there is one.
    bool PickNewTarget();                                      // 0x00558b40
    // Working names. True with a thrown weapon, or ammunition that fits.
    bool HasUsableAmmo();                                      // 0x00528070
    // Puts the readied ammunition on the readied weapon. Working name.
    void LoadReadiedAmmo();                                    // 0x005280f0
    void ResetFriendlyActors();                                // 0x00521c80: leaves only itself
    void RestoreStatistics();                                  // 0x0052b970: unless dying or dead
    // Working names for those below.
    void* GetBaseAIPackageConfig();                            // 0x0052d310
    bool IsCorpseExpired(float fHour);                         // 0x0052d280
    bool IsGuard();                                            // 0x0052d770
    void CalculateWidth();                                     // 0x0055a4b0
    void CalculateHeight();                                    // 0x0055a4e0
    void ModFight(int iDelta);                                 // 0x0054dcb0
    int GetFight() { return m_iFight; }                        // 0x0050f770 out of line
    Reference* GetCollidingReference();                        // 0x0050f6c0: m_pCollidingReference
    Reference* GetMoreCollidingReference(int iIndex);          // 0x0050f6d0: m_apMoreCollidingReferences[iIndex]
    ActiveMagicEffectList* GetActiveMagicEffects();            // 0x0050f870: &m_kActiveMagicEffects
    int GetFlee() { return m_iFlee; }                          // 0x0050f780 out of line
    int GetHello() { return m_iHello; }                        // 0x0050f790 out of line
    int GetAlarm() { return m_iAlarm; }                        // 0x0050f7a0 out of line
    void SetFight(int iFight);                                 // 0x0050f7e0
    void SetFlee(int iFlee);                                   // 0x0050f7f0
    void SetHello(int iHello);                                 // 0x0050f800
    void SetAlarm(int iAlarm);                                 // 0x0050f810
    // MWSE dropItem and wearItem.
    void DropItem(BaseObject* pItem, ItemData* pItemData, int iCount, bool bMatchExact);   // 0x0052c460
    void WearItem(BaseObject* pItem, ItemData* pItemData, bool bAddItem, bool bUpdateGUI);   // 0x0052c770
    void ModFlee(int iDelta);                                  // 0x0054dce0
    // Does what the actor is up to, while it can act. Working names.
    void UpdateBehavior();                                     // 0x00521ce0
    void PerformBehavior();                                    // 0x0052eaa0: by m_cAIBehaviorState
    void ProcessCrimes();                                      // 0x00522040 (MWSE)
    // A dead or paralysed actor sinks; a dead one is then dropped from the
    // simulation. Working name.
    void UpdateCorpseFalling();                              // 0x0052e9c0
    void UpdateCrimeGoldGlobals();                                       // 0x0052d7a0
    void EndCombatWithPlayer();                                       // 0x00531b60
    void ProcessCommittedCrimes();                             // 0x00521eb0: working name
    void SetCorpseHourstamp(float fHour);                      // 0x0052d2f0: working name
    // Working names. The first three follow the base actor's movement flags.
    bool IsBipedCreature();                                    // 0x005217e0
    bool IsPureSwimmer();                                      // 0x00521800
    bool IsPureFlyer();                                        // 0x00521850
    bool IsPureWalker();                                       // 0x005218a0
    void ResetBarterGold();                                    // 0x00521af0
    void ModEffectAttribute(int iAttribute, int iAmount, bool bClampToZero);   // 0x00521b20
    void SetTorchSlot(EquipmentStack* pStack);                 // 0x00528f60: also forgets the last light position
    bool TestFlag374(int iBit);                                // 0x00529220
    void ClearFlag374(int iBit);                               // 0x00529240
    void RemoveInvisibility();                                 // 0x0052d200
    void RemoveWaterWalking();                                 // 0x0052d230
    void SetActorFlags(unsigned int uiFlags, bool bSet);       // 0x0052e140
    void ResetScanTimer();                                     // 0x0052ea80
    void ApplyRunFatigueCost();                                // 0x00527800
    void ApplySwimFatigueCost();                               // 0x00527870: working name
    void ApplyAttackFatigueCost();                             // 0x00527960
    void ApplyBlockFatigueCost(float fWeaponWeight);           // 0x005279e0
    void RemoveEquippedConstantEffectEnchs();                  // 0x0052d010
    bool IsAffectedBySpell(Spell* pSpell);                     // 0x0052d0e0
    bool IsAffectedByEnchantment(Enchantment* pEnchantment);   // 0x0052d140
    bool IsAffectedByAlchemy(Alchemy* pAlchemy);               // 0x0052d1a0
    bool IsDiseased();                                         // 0x0054db80
    float GetWeaponSpeed();                                    // 0x00556580
    bool IsAttackingOrCasting();                               // 0x005567d0

    IteratedList m_kListTargetActors;      // +0x80
    IteratedList m_kListFriendlyActors;    // +0x94
    float m_fScanTimer;                    // +0xA8
    float m_fScanInterval;                 // +0xAC
    float m_fGreetTimer;                   // +0xB0
    NiPoint3 m_kTurnTarget;                // +0xB4: the point StartCombat turns towards
    char m_cReturnStage;                   // +0xC0: CombatReturnStage; working name
    char m_padC1[0xC4 - 0xC1];
    float m_fUnknownC4;                    // +0xC4: nothing is attacked while above zero
    AIPlanner* m_pAIPlanner;               // +0xC8
    ActionData m_kActionData;              // +0xCC
    ActionData m_kActionBeforeCombat;      // +0x13C
    CrimeEventList m_kCommittedCrimes;     // +0x1AC: a std::list of CrimeEvent
    PursuitData* m_pPursuit;               // +0x1B8
    class AIPath* m_pPath;                 // +0x1BC: working name
    class CombatSession* m_pCombatSession; // +0x1C0
    ActiveMagicEffectList m_kActiveMagicEffects;   // +0x1C4
    int m_iUnknown1D0;                     // +0x1D0
    Collision m_kCollision1D4;             // +0x1D4
    char m_aPowers[0x10];                  // +0x214: hash map of power -> time last used
    char m_cUnknown224;                    // +0x224
    signed char m_cPrevAIBehaviourState;   // +0x225
    char m_cUnknown226;                    // +0x226
    signed char m_cNextActionWeight;       // +0x227
    signed char m_cActorType;              // +0x228: 0 creature, 1 NPC, 2 player
    unsigned char m_ucFreeCorners;         // +0x229: ACTOR_CORNER_* bits; working name
    char m_pad22A[2];
    float m_fLastGroundZ;                  // +0x22C
    int m_iUnknown230;                     // +0x230
    Reference* m_pCollidingReference;      // +0x234
    Reference* m_apMoreCollidingReferences[2];   // +0x238
    int m_iUnknown240;                     // +0x240
    union {
        ActorAnimationController* m_pActorAnimationController;
        PlayerAnimationController* m_pPlayerAnimationController;
    };                                     // +0x244
    CrimeEventList m_kWitnessedCrimes;     // +0x248
    Statistic m_akAttributes[8];           // +0x254
    Statistic m_kHealth;                   // +0x2B4
    Statistic m_kMagicka;                  // +0x2C0
    Statistic m_kEncumbrance;              // +0x2CC
    Statistic m_kFatigue;                  // +0x2D8
    Statistic m_kMagickaMultiplier;        // +0x2E4
    int m_aiEffectAttributes[24];          // +0x2F0
    int m_iFight;                          // +0x350
    int m_iFlee;                           // +0x354
    int m_iHello;                          // +0x358
    int m_iAlarm;                          // +0x35C
    int m_iBarterGold;                     // +0x360
    unsigned short m_usWidthRescaled;      // +0x364
    unsigned short m_usHeightRescaled;     // +0x366
    short m_sReadiedAmmoCount;             // +0x368
    short m_sCorpseHourstamp;              // +0x36A
    short m_sGreetDuration;                // +0x36C
    signed char m_cFriendlyFireHitCount;   // +0x36E
    char m_pad36F;
    float m_fHoldBreathTime;               // +0x370
    unsigned int m_uiFlags374;             // +0x374: bits tested by number; working name
    MagicSourceCombo m_kCurrentSpell;      // +0x378
    EquipmentStack m_kCurrentEnchantedItem;   // +0x380
    EquipmentStack* m_pReadiedWeapon;      // +0x388
    EquipmentStack* m_pReadiedAmmo;        // +0x38C
    EquipmentStack* m_pReadiedShield;      // +0x390
    EquipmentStack* m_pTorchSlot;          // +0x394
    char m_pad398[0x39C - 0x398];          // not declared by MWSE either
    NiNode* m_pArrowBone;                  // +0x39C: where readied ammunition hangs, found by ResolveArrowBone
    void* m_pList3A0;                      // +0x3A0: an owned std::list
    NiPoint3 m_kLastGoodPosition;          // +0x3A4: working name
};
MW_ASSERT_OFFSET(MobileActor, m_kListTargetActors, 0x80);
MW_ASSERT_OFFSET(MobileActor, m_pAIPlanner, 0xC8);
MW_ASSERT_OFFSET(MobileActor, m_cActorType, 0x228);
MW_ASSERT_OFFSET(MobileActor, m_akAttributes, 0x254);
MW_ASSERT_OFFSET(MobileActor, m_kEncumbrance, 0x2CC);
MW_ASSERT_OFFSET(MobileActor, m_kFatigue, 0x2D8);
MW_ASSERT_OFFSET(MobileActor, m_iFight, 0x350);
MW_ASSERT_OFFSET(MobileActor, m_kActionData, 0xCC);
MW_ASSERT_OFFSET(MobileActor, m_kActiveMagicEffects, 0x1C4);
MW_ASSERT_OFFSET(MobileActor, m_kCurrentSpell, 0x378);
MW_ASSERT_OFFSET(MobileActor, m_pReadiedShield, 0x390);
MW_ASSERT_SIZE(MobileActor, 0x3B0);

class MobileCreature : public MobileActor {
public:
    MobileCreature(Reference* pReference);                     // 0x0055a2e0
    virtual ~MobileCreature();                                 // 0x0055a390
    virtual void Save(TES3File* pFile);                        // 0x04 (override): 0x0055a3f0
    virtual void SetReference(BaseObject* pObject);            // 0x4C (override): 0x0055a510
    // Between fMin- and fMaxWalkSpeedCreature by Speed; 0 when overburdened.
    virtual float CalculateWalkSpeed();                        // 0x0055aaf0

    virtual int GetWeaponAttackMin();                          // 0xBC (override): 0x0055a8c0
    virtual int GetWeaponAttackMax();                          // 0xC0 (override): 0x0055a950
    virtual void CalculateWeaponDamage();                      // 0xC4 (override): 0x0055a9e0
    virtual float GetSkillValue(int iSkill);                   // 0xD4 (override): 0x0055a880
    virtual float ApplyArmorRating(float fDamage, float fSwing, bool bDamageEquipment);   // 0xE0 (override): 0x00558660
    virtual float GetReadiedWeaponCurrentSkill();              // 0xE8 (override): 0x0055a8b0
    virtual unsigned char GetReadiedWeaponAnimationGroup();    // 0xEC (override): 0x0055aa70
    virtual void OnReleaseProjectile();                        // 0xF4 (override): 0x005590e0
    // Takes each skill group's current and base value. Working name.
    virtual void SetSkillValues(const int* piValues);          // 0x108: 0x0055a460

    Actor* m_pCreatureInstance;            // +0x3B0: a creature instance
    Statistic m_akSkillGroups[3];          // +0x3B4: combat, magic, stealth
};

class MobileNPC : public MobileActor {
public:
    MobileNPC(Reference* pReference);                          // 0x0054c930
    Actor* GetNPCInstance() { return m_pNPCInstance; }         // 0x0050f950 out of line
    virtual ~MobileNPC();                                      // 0x0054ca50
    virtual void Save(TES3File* pFile);                        // 0x04 (override): 0x0054cb40
    // The weapon's range, or the fists' from the hand-to-hand skill.
    virtual int GetWeaponAttackMin();                          // 0xBC (override): 0x0054d160
    virtual int GetWeaponAttackMax();                          // 0xC0 (override): 0x0054d250
    int ModInstanceDisposition(int iDelta);                    // 0x0054dc90: working name
    int GetInstanceReputation();                               // 0x0054dc50: working name
    void SetInstanceDisposition(int iDisposition);             // 0x0054dc20: working name
    virtual float CalculateWalkSpeed();                        // 0xB4 (override): 0x00526f70
    // Takes each skill's current and base value.
    virtual void SetSkillValues(const int* piValues);          // 0x108: 0x0054cbc0
    virtual int GetDisposition();                              // 0x10C: working name
    SkillStatistic m_akSkills[27];         // +0x3B0
    Actor* m_pNPCInstance;                 // +0x560: an NPC instance
    virtual void SetReference(BaseObject* pObject);            // 0x4C (override): 0x0054caf0
    virtual int GetDispositionRaw();                           // 0x9C (override): 0x0054dbf0
    virtual void CalculateNPCWidth();                          // 0xA0 (override): 0x0054cc10
    virtual void CalculateNPCHeight();                         // 0xA4 (override): 0x0054cc70
    virtual float GetWeaponSwingWeightProduct();               // 0xC8 (override): 0x0054d0d0
    virtual SkillStatistic* GetSkillStatistic(int iSkill);     // 0xD0 (override): 0x0054d110
    virtual float GetSkillValue(int iSkill);                   // 0xD4 (override): 0x0054d130
    virtual float GetReadiedWeaponCurrentSkill();              // 0xE8 (override): 0x0054d380
    virtual unsigned char GetReadiedWeaponAnimationGroup();    // 0xEC (override): 0x0054d330
    void InitializeFromInstance();                             // 0x0054ccc0: working name
    void SetFlagForceSneak(bool bSet);                         // 0x0050f960
    bool GetFlagForceSneak();                                  // 0x0050f970
    void SetFlagForceRun(bool bSet);                           // 0x0050f980
    bool GetFlagForceRun();                                    // 0x0050f990
    void SetFlagForceJump(bool bSet);                          // 0x0050f9a0
    bool GetFlagForceJump();                                   // 0x0050f9b0
    void SetFlagForceMoveJump(bool bSet);                      // 0x0050f9c0
    bool GetFlagForceMoveJump();                               // 0x0050f9d0
    char m_cUnknown564;                    // +0x564
    bool m_bFlagForceSneak;                // +0x565
    bool m_bFlagForceRun;                  // +0x566
    bool m_bFlagForceJump;                 // +0x567
    bool m_bFlagForceMoveJump;             // +0x568
    char m_pad569[3];
};
MW_ASSERT_OFFSET(MobileNPC, m_pNPCInstance, 0x560);
MW_ASSERT_SIZE(MobileNPC, 0x56C);

class PlayerBounty;

// Where Recall takes the player. Working names.
struct MarkLocation {
    NiPoint3 m_kPosition;   // +0x00
    float m_fFacing;        // +0x0C
    Cell* m_pCell;          // +0x10
};

class MobilePlayer : public MobileNPC {
public:
    void LoadPlayerData(TES3File* pFile);                      // 0x00567040: the PCDT record; working name
    float GetHoldBreathTime() const { return m_fHoldBreathTime; }   // inline
    Reference* GetFirstPersonReference();                      // 0x0050f9e0: m_pFirstPersonReference
    Birthsign* GetBirthsign();                                 // 0x0050f9f0: m_pBirthsign
    virtual ~MobilePlayer();                                   // 0x005662f0 (MWSE)
    // Readies the weapon and lowers the spell. Working name.
    void SetWeaponReady();                                     // 0x0056a100
    virtual void SetPosition(float* pPosition);                // 0x40 (override): 0x00568700: the camera moves too
    virtual void OnDeath();                                    // 0xB8 (override): 0x0056a120 (MWSE)
    virtual void OnWeaponEquip();                              // 0xF0 (override): 0x0056a280
    virtual void ResolveArrowBone();                           // 0xFC (override): 0x0056a360
    // Worse with a price on the player's head or a weapon in hand.
    virtual int GetDisposition();                              // 0x10C (override): 0x00568850
    // The attack that does the most damage with the readied weapon (1 slash,
    // 2 chop, 3 thrust); a random one with bare hands. Working name.
    int GetBestAttackType();                                   // 0x0056b630
    // Working names for the next four.
    AnimationData* GetActiveAnimationData();                   // 0x00568740
    void ReleaseThrownWeapon();                                // 0x0056a320
    void SpendLevelUpProgress();                               // 0x0056bdd0
    MobilePlayer();                                            // 0x00565b80
    void Initialize(class Object* pBase);                      // 0x00565f70
    bool IsKnownWerewolf();                                    // 0x0056dd20
    void SetKnownWerewolf(unsigned char ucValue);              // 0x0056dd40
    virtual bool Is3rdPerson();                                // 0xAC (override): 0x00567940
    void SetTelekinesis(int iDistance);                        // 0x0056b810
    int GetTelekinesis();                                      // 0x0056b820
    void SetNightEye(float fNightEye);                         // 0x0056b830: working name
    void UpdateCrosshairTarget();                              // 0x00568910: working name
    // Working names. What the next and previous spell keys do.
    void ReadyNextMagic();                                     // 0x0056c4e0
    void ReadyPreviousMagic();                                 // 0x0056c690
    void SetupCameras();                                       // 0x00566500 (MWSE)
    void UpdateFirstPersonBody();                              // 0x005684e0: working name
    float GetNightEye();                                       // 0x0056b8a0: working name
    void SetMarkLocation();                                    // 0x0056b710: working name
    bool RecallToMarkLocation();                               // 0x0056b770: working name
    // Working names. A key for 'LOCK', an enchantment for 'ENCH', and actors.
    void SetDetectionDistance(int iType, int iDistance);       // 0x0056b8b0
    void ServeJailTime(int iDays);                             // 0x0056b5d0
    void UpdateHealthState();                                  // 0x005679c0
    void StopPlayerCombat();                                   // 0x00568780: working name
    // The player's magic light follows whichever body is shown.
    void RemoveSceneLight();                                   // 0x0056ba20: working name
    void ReattachSceneLight(bool bKeepAttached);               // 0x0056bb40: working name
    void SetVanityState(int iState);                           // 0x00567960
    int GetVanityState();                                      // 0x00567990
    int GetBounty();                                           // 0x005688b0
    void SetBounty(int iValue);                                // 0x005688d0
    void ModBounty(int iDelta);                                // 0x005688f0
    // The progress needed to raise a skill: one more than its base, scaled by
    // the major/minor/misc bonus and, in the class's specialization, by
    // fSpecialSkillBonus.
    float GetSkillProgressRequirement(int iSkill);             // 0x0056a520
    // Adds a topic to the known topics, keeping them sorted; a known topic
    // is left alone.
    void AddTopic(Dialogue* pTopic);                           // 0x0056a470
    void ExerciseSkill(int iSkill, float fProgress);           // 0x0056a5d0
    void WakeUp();                                             // 0x0056bbb0
    // Out-of-line flag accessors (0x0050fa00-0x0050fb10).
    bool GetSleeping();                                        // 0x0050fa00
    bool GetWaiting();                                         // 0x0050fa10
    bool GetControlsDisabled();                                // 0x0050fa40
    void SetControlsDisabled(bool bDisabled);                  // 0x0050fa50
    bool GetJumpingDisabled();                                 // 0x0050fa60
    void SetJumpingDisabled(bool bDisabled);                   // 0x0050fa70
    bool GetMouseLookDisabled();                               // 0x0050fa80
    void SetMouseLookDisabled(bool bDisabled);                 // 0x0050fa90
    bool GetVanityDisabled();                                  // 0x0050fac0
    void SetVanityDisabled(bool bDisabled);                    // 0x0050fad0
    bool GetAttackDisabled();                                  // 0x0050fae0
    void SetAttackDisabled(bool bDisabled);                    // 0x0050faf0
    bool GetMagicDisabled();                                   // 0x0050fb00
    void SetMagicDisabled(bool bDisabled);                     // 0x0050fb10
    bool GetViewSwitchDisabled();                              // 0x0050faa0
    bool GetInJail();                                          // 0x0050fa20: m_bInJail
    bool GetTraveling();                                       // 0x0050fa30: m_bTraveling
    void SetViewSwitchDisabled(bool bDisabled);                // 0x0050fab0
    // The PayFine and PayFineThief script functions. Working names.
    void PayFine();                                            // 0x0056ae70
    void PayFineThief();                                       // 0x0056b3a0
    void ProgressSkillLevelIfRequirementsMet(int iSkill);      // 0x0056bbe0

    int m_aiLevelupPerAttributeCount[8];   // +0x56C
    int m_aiLevelupPerSpecialization[3];   // +0x58C
    PlayerBounty* m_pBounty;               // +0x598
    void* m_apLastUsedApparatus[4];        // +0x59C: mortar, alembic, calcinator, retort
    void* m_pClawMultiplier;               // +0x5AC: a GlobalVariable
    bool m_bControlsDisabled;              // +0x5B0
    bool m_bJumpingDisabled;               // +0x5B1
    bool m_bMouseLookDisabled;             // +0x5B2
    bool m_bViewSwitchDisabled;            // +0x5B3
    bool m_bVanityDisabled;                // +0x5B4
    bool m_bAttackDisabled;                // +0x5B5
    bool m_bMagicDisabled;                 // +0x5B6
    bool m_bAlwaysRun;                     // +0x5B7
    bool m_bAutoRun;                       // +0x5B8
    bool m_bSleeping;                      // +0x5B9
    char m_cUnknown5BA;                    // +0x5BA: resting related
    bool m_bWaiting;                       // +0x5BB
    char m_cUnknown5BC;                    // +0x5BC
    bool m_bWeaponReady;                   // +0x5BD
    bool m_bCastReady;                     // +0x5BE
    char m_pad5BF;                         // +0x5BF
    bool m_bInJail;                        // +0x5C0: set by ServeJailTime; read by GetPCInJail
    bool m_bTraveling;                     // +0x5C1: read by GetPCTraveling
    char m_pad5C2[0x5C8 - 0x5C2];
    float m_fNightEye;                     // +0x5C8: 0 to 1
    int m_iDetectKeyDistance;              // +0x5CC
    int m_iDetectEnchantmentDistance;      // +0x5D0
    int m_iDetectAnimalDistance;           // +0x5D4
    char m_pad5D8[0x5E4 - 0x5D8];
    float m_fArmFollowTimer;               // +0x5E4: seconds, from 2; working name
    int m_iLevelUpProgress;                // +0x5E8
    int m_iRestHoursRemaining;             // +0x5EC
    int m_iLastUsedAmmoCount;              // +0x5F0
    float m_afSkillProgress[27];           // +0x5F4
    Reference* m_pFirstPersonReference;    // +0x660
    NPC* m_pFirstPerson;                   // +0x664: the first-person NPC
    bool m_bBountySuspended;               // +0x668
    char m_acUnknown669[3];                // +0x669
    void* m_pUnknown66C;                   // +0x66C
    void* m_pBirthsign;                    // +0x670
    IteratedList* m_pDialogueList;         // +0x674
    MarkLocation* m_pMarkLocation;         // +0x678
    float m_afLastPositionOfFogOfWarUpdate[3];   // +0x67C
    int m_iInactivityTime;                 // +0x688: reset when vanity mode ends (MWSE: a float at 0x684)
    float* m_pfHumanStatsBackup;           // +0x68C
    void* m_pKnownWerewolf;                // +0x690: a GlobalVariable
};
MW_ASSERT_OFFSET(MobilePlayer, m_bSleeping, 0x5B9);
MW_ASSERT_OFFSET(MobilePlayer, m_iRestHoursRemaining, 0x5EC);
MW_ASSERT_OFFSET(MobilePlayer, m_afSkillProgress, 0x5F4);
MW_ASSERT_OFFSET(MobilePlayer, m_iInactivityTime, 0x688);

class MobileProjectile : public MobileObject {
public:
    MobileProjectile(const MobileProjectile& kOther);          // 0x00572420
    MobileProjectile(Reference* pReference, MobileActor* pFiringActor);   // 0x00572340
    virtual ~MobileProjectile();                               // 0x00 (override): 0x00572600
    virtual void GatherCollisions(float fDeltaTime);           // 0x14 (override): 0x005735e0
    virtual void UpdateVisuals();                              // 0x1C (override): 0x005731c0
    virtual void SetupCollision();                             // 0x3C (override): 0x00572670
    virtual void CreateSceneLight();                           // 0x94 (override): 0x00573fd0
    virtual void InitStats(float fSwing, float fDamage);       // 0x98
    virtual void InitPhysics(float fSwing, float fDamage);     // 0x9C: 0x005733e0
    virtual void SerializeExtraData(char* pcRecord);           // 0xA0
    virtual void OnActorCollision(int iCollision);             // 0x80 (override): 0x00573860
    virtual bool OnObjectCollision(int iCollision, bool b);    // 0x84 (overrides)
    virtual bool OnTerrainCollision(int iCollision);           // 0x88 (overrides)
    virtual bool OnWaterCollision(int iCollision);             // 0x8C (overrides)

    void CastAreaEnchantment(Collision* pCollision);           // 0x00573670: working name

    MobileActor* m_pFiringActor;           // +0x80
    Weapon* m_pFiringWeapon;               // +0x84
    unsigned char m_ucFlagExpire;          // +0x88
    unsigned char m_ucPatchFlagExplode;    // +0x89
    char m_pad8A[2];
    float m_fAttackSwing;                  // +0x8C
    float m_fInitialSpeed;                 // +0x90
    float m_fUnknown94;                    // +0x94
    float m_afVelocity[3];                 // +0x98
    float m_fDamage;                       // +0xA4
    float m_fAnimTime;                     // +0xA8

    void SaveProjectile(void* pRecord);    // 0x00573e80: working name
};
MW_ASSERT_OFFSET(MobileProjectile, m_ucFlagExpire, 0x88);
MW_ASSERT_OFFSET(MobileProjectile, m_fAnimTime, 0xA8);

// A projectile as a save game stores it. Working name and members. The two spell
// fields are only filled in for a MobileSpellProjectile.
struct ProjectileSaveData {
    float m_fAttackSwing;                  // +0x00
    float m_fInitialSpeed;                 // +0x04
    float m_fUnknown08;                    // +0x08
    float m_fDamage;                       // +0x0C
    float m_fAnimTime;                     // +0x10
    unsigned int m_uiSpellInstanceSerial;  // +0x14
    float m_fRotationSpeed;                // +0x18
    NiPoint3 m_kVelocity;                  // +0x1C
    NiPoint3 m_kPosition;                  // +0x28
    NiMatrix3 m_kRotation;                 // +0x34
    char m_szFiringActorID[32];            // +0x58
    char m_szObjectID[32];                 // +0x78
    char m_szFiringWeaponID[32];           // +0x98
};
MW_ASSERT_SIZE(ProjectileSaveData, 0xB8);

// A spell's projectile; it hands its hits to the cast's MagicSourceInstance.
class MobileSpellProjectile : public MobileProjectile {
public:
    virtual void UpdateVisuals();                              // 0x1C (override): 0x00574ba0
    virtual void OnActorCollision(int iCollision);             // 0x80 (override): 0x00574c20
    virtual void InitPhysics(float fSwing, float fDamage);     // 0x9C (override): 0x00574180
    virtual bool OnObjectCollision(int iCollision, bool b);    // 0x84 (overrides): 0x00574eb0
    virtual bool OnTerrainCollision(int iCollision);           // 0x88 (overrides): 0x00574e40
    virtual bool OnWaterCollision(int iCollision);             // 0x8C (overrides): 0x00574da0
    virtual void SetMagicInstanceSerial(unsigned int uiSerial);   // 0xA4
    virtual void SetRotationSpeed(float fSpeed);               // 0xA8
    virtual void LaunchProjectile();                           // 0xAC

    // Fills a save record. 0x00574150 (vtable 0xA0): working name.
    void SaveSpellProjectile(char* pcRecord);

    unsigned int m_uiSpellInstanceSerial;  // +0xAC
    float m_fRotationSpeed;                // +0xB0
};
MW_ASSERT_OFFSET(MobileSpellProjectile, m_uiSpellInstanceSerial, 0xAC);

#endif // GAME_MOBILE_H
