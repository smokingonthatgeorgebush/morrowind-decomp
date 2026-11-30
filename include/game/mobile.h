// Mobile objects: the simulated side of references (MWSE MobileObject,
// MobileActor, MobileProjectile). Virtual slot names follow MWSE's vtables.
#ifndef GAME_MOBILE_H
#define GAME_MOBILE_H

#include <mw/common.h>
#include <game/iterated_list.h>
#include <game/statistic.h>

class Reference;
class TES3File;
class NiNode;
class AIPlanner;
class CollisionGroup;
class SkillStatistic;
class Weapon;
struct AnimationData;
struct EquipmentStack;
struct LightData;

// One collision result (0x40 bytes); a mobile keeps an array of 30.
struct Collision {
    bool m_bValid;                    // +0x00
    float m_fTime;                    // +0x04
    float m_afPoint[3];               // +0x08
    float m_afObjectPosition[3];      // +0x14
    float m_afVelocity[3];            // +0x20
    NiNode* m_pColliderRoot;          // +0x2C (an NiPointer)
    Reference* m_pColliderRef;        // +0x30
    NiNode* m_pNode34;                // +0x34 (an NiPointer)
    short m_asQuantizedNormal[3];     // +0x38
    unsigned char m_ucCollisionType;  // +0x3E
    unsigned char m_ucProcessingState;// +0x3F
};
MW_ASSERT_SIZE(Collision, 0x40);

class MobileObject {
public:
    virtual ~MobileObject();                                   // 0x00
    virtual void Save(TES3File* pFile);                        // 0x04
    virtual void Physics8(float fDeltaTime);                   // 0x08
    virtual void PhysicsC();                                   // 0x0C
    virtual void ProcessMovement(float fDeltaTime);            // 0x10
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
    virtual void SetupCollision();                             // 0x3C
    virtual void SetPosition(float* pPosition);                // 0x40
    virtual void SetFacing(float fFacing);                     // 0x44
    virtual void* GetOrientation(void* pMatrix);               // 0x48
    virtual void SetReference();                               // 0x4C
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
    virtual bool OnActorCollision(int iCollision);             // 0x80
    virtual bool OnObjectCollision(int iCollision, bool b);    // 0x84
    virtual bool OnTerrainCollision(int iCollision);           // 0x88
    virtual bool OnWaterCollision(int iCollision);             // 0x8C
    virtual bool OnActivatorCollision(int iCollision);         // 0x90
    virtual void CreateSceneLight();                           // 0x94

    int m_iObjectType;                     // +0x04
    unsigned short m_usMovementFlags;      // +0x08
    unsigned short m_usPrevMovementFlags;  // +0x0A
    int m_iUnknown0C;                      // +0x0C
    unsigned int m_uiActorFlags;           // +0x10: bit 2 active
    Reference* m_pReference;               // +0x14
    Collision* m_pCollisions;              // +0x18 (30 entries)
    short m_sCellX;                        // +0x1C
    short m_sCellY;                        // +0x1E
    short m_sCollisionSubCellX;            // +0x20
    short m_sCollisionSubCellY;            // +0x22
    int m_iUnknown24;                      // +0x24
    float m_fCollisionDeltaTime;           // +0x28
    float m_fHeight;                       // +0x2C
    float m_afBoundSize[2];                // +0x30
    float m_fSimulationDistance;           // +0x38
    float m_afVelocity[3];                 // +0x3C
    float m_afImpulseVelocity[3];          // +0x48
    float m_afPositionAtLastLightUpdate[3];// +0x54
    CollisionGroup* m_pCollisionGroup;     // +0x60
    float m_fThisFrameDistanceMoved;       // +0x64
    float m_afThisFrameDeltaPosition[3];   // +0x68
    float m_fLastCollidePointZ;            // +0x74
    LightData* m_pLightMagicEffectData;    // +0x78
    unsigned char m_ucCountCollisionResults;   // +0x7C
};
MW_ASSERT_OFFSET(MobileObject, m_uiActorFlags, 0x10);
MW_ASSERT_OFFSET(MobileObject, m_pLightMagicEffectData, 0x78);
MW_ASSERT_SIZE(MobileObject, 0x80);

class MobileActor : public MobileObject {
public:
    virtual void InitializeStats();                            // 0x98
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
    virtual void GetVampire();                                 // 0xD8
    virtual void SetVampire();                                 // 0xDC
    virtual float ApplyArmorRating(float f);                   // 0xE0
    virtual float CalculateArmorRating();                      // 0xE4
    virtual float GetReadiedWeaponCurrentSkill();              // 0xE8
    virtual unsigned char GetReadiedWeaponAnimationGroup();    // 0xEC
    virtual void OnWeaponEquip();                              // 0xF0
    virtual void OnReleaseProjectile();                        // 0xF4
    virtual void OnNewProjectile();                            // 0xF8
    virtual void ResolveArrowBone();                           // 0xFC
    virtual void SetArrowBone();                               // 0x100
    virtual bool DropObjectRayTests();                         // 0x104

    float GetFatigueTerm();

    IteratedList m_kListTargetActors;      // +0x80
    IteratedList m_kListFriendlyActors;    // +0x94
    float m_fScanTimer;                    // +0xA8
    float m_fScanInterval;                 // +0xAC
    float m_fGreetTimer;                   // +0xB0
    char m_padB4[0xC8 - 0xB4];
    AIPlanner* m_pAIPlanner;               // +0xC8
    char m_aActionData[0x70];              // +0xCC (MWSE ActionData)
    char m_aActionBeforeCombat[0x70];      // +0x13C
    char m_pad1AC[0x228 - 0x1AC];
    signed char m_cActorType;              // +0x228: 0 creature, 1 NPC, 2 player
    char m_pad229[0x254 - 0x229];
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
    char m_pad374[4];
    char m_aCurrentSpell[8];               // +0x378 (MagicSourceCombo)
    char m_aCurrentEnchantedItem[8];       // +0x380 (EquipmentStack)
    EquipmentStack* m_pReadiedWeapon;      // +0x388
    EquipmentStack* m_pReadiedAmmo;        // +0x38C
    EquipmentStack* m_pReadiedShield;      // +0x390
    EquipmentStack* m_pTorchSlot;          // +0x394
};
MW_ASSERT_OFFSET(MobileActor, m_kListTargetActors, 0x80);
MW_ASSERT_OFFSET(MobileActor, m_pAIPlanner, 0xC8);
MW_ASSERT_OFFSET(MobileActor, m_cActorType, 0x228);
MW_ASSERT_OFFSET(MobileActor, m_akAttributes, 0x254);
MW_ASSERT_OFFSET(MobileActor, m_kEncumbrance, 0x2CC);
MW_ASSERT_OFFSET(MobileActor, m_kFatigue, 0x2D8);
MW_ASSERT_OFFSET(MobileActor, m_iFight, 0x350);
MW_ASSERT_OFFSET(MobileActor, m_aCurrentSpell, 0x378);
MW_ASSERT_OFFSET(MobileActor, m_pReadiedShield, 0x390);

class MobileProjectile : public MobileObject {
public:
    virtual void InitStats();                                  // 0x98
    virtual void InitPhysics();                                // 0x9C
    virtual void SerializeExtraData();                         // 0xA0

    MobileActor* m_pFiringActor;           // +0x80
    Weapon* m_pFiringWeapon;               // +0x84
    unsigned char m_ucFlagExpire;          // +0x88
    unsigned char m_ucPatchFlagExplode;    // +0x89
    char m_pad8A[2];
    float m_fAttackSwing;                  // +0x8C
    float m_fInitialSpeed;                 // +0x90
    char m_pad94[4];
    float m_afVelocity[3];                 // +0x98
    float m_fDamage;                       // +0xA4
    float m_fAnimTime;                     // +0xA8
};
MW_ASSERT_OFFSET(MobileProjectile, m_ucFlagExpire, 0x88);
MW_ASSERT_OFFSET(MobileProjectile, m_fAnimTime, 0xA8);

#endif // GAME_MOBILE_H
