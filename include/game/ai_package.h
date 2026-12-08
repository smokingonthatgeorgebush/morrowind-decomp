// TES3::AIPackage: one AI package (MWSE layout, as far as the code uses it).
#ifndef GAME_AI_PACKAGE_H
#define GAME_AI_PACKAGE_H

#include <list>
#include <mw/common.h>
#include <new>
#include <ni/NiPoint3.h>

class Cell;
class Reference;
class MobileActor;

// The five kinds derive from this; m_iPackageType is -1 once destroyed.
class AIPackage {
public:
    AIPackage() {
        m_bDone = false;
        m_pUnknown14 = 0;
        m_sDuration = 0;
        m_iDistance = 0;
        m_iHourOfDay = 0;
        m_pOwningActor = 0;
        m_pTargetActor = 0;
        m_bFinalized = false;
        m_cUnknown04 = 0;
    }
    virtual ~AIPackage();                                       // 0x00: 0x00532f10
    virtual void VirtualSlot04();                               // 0x04
    // Working names.
    virtual bool WalkToTarget();                                // 0x08: 0x005331b0
    virtual bool IsRunning();                                   // 0x0C: 0x00532f50
    virtual void Finalize();                                    // 0x10: 0x00532fe0

    // Each destructor lets go of what the package holds.
    void Release() {
        if (m_pUnknown14) operator delete(m_pUnknown14);
        m_pUnknown14 = 0;
        m_pOwningActor = 0;
        m_pTargetActor = 0;
    }
    void SetTargetActor(MobileActor* pActor) {
        if (!pActor) m_bDone = true;
        m_pTargetActor = pActor;
    }
    void SetOwningActor(MobileActor* pActor);                   // 0x004f5380
    void SetTargetActorAsFriend(MobileActor* pActor);           // 0x00534d70
    void SetTargetActorAsFriendIfActive(MobileActor* pActor);   // 0x00535730

    char m_cUnknown04;                  // +0x04
    bool m_bMoving;                     // +0x05
    char m_pad06[2];
    float m_fStartGameHour;             // +0x08
    MobileActor* m_pTargetActor;        // +0x0C
    int m_iPackageType;                 // +0x10
    void* m_pUnknown14;                 // +0x14
    short m_sDuration;                  // +0x18
    char m_pad1A[2];
    int m_iDistance;                    // +0x1C
    int m_iHourOfDay;                   // +0x20
    float m_afTargetPosition[3];        // +0x24
    bool m_bDone;                       // +0x30
    bool m_bStarted;                    // +0x31
    bool m_bReset;                      // +0x32
    bool m_bFinalized;                  // +0x33
    MobileActor* m_pOwningActor;        // +0x34
    Cell* m_pDestinationCell;           // +0x38
};
MW_ASSERT_OFFSET(AIPackage, m_bDone, 0x30);
MW_ASSERT_OFFSET(AIPackage, m_pOwningActor, 0x34);

class AIPath;

// A package that follows a path. Only the fields used so far are declared.
// Working name for the shared walking data of the wander package.
class AIPackageWander : public AIPackage {
public:
    virtual ~AIPackageWander();                                 // 0x00533340
    virtual void Finalize();                                    // 0x10: 0x00534080

    char m_pad3C[0x4F - 0x3C];
    bool m_bUnknown4F;                  // +0x4F
    AIPath* m_pPath;                    // +0x50
};

class AIPackageTravel : public AIPackage {
public:
    virtual ~AIPackageTravel();                                 // 0x005342c0
    virtual void Finalize();                                    // 0x10: 0x00534900

    NiPoint3 m_kReturnPoint;            // +0x3C: FLT_MAX x for none
    char m_pad48[0x58 - 0x48];
    AIPath* m_pPath;                    // +0x58
};

class AIPackageEscort : public AIPackage {
public:
    AIPackageEscort();                                          // 0x00534a40
    virtual ~AIPackageEscort();                                 // 0x00534ad0
    virtual void Finalize();                                    // 0x10: 0x00535190

    NiPoint3 m_kReturnPoint;            // +0x3C: FLT_MAX x for none
    char m_pad48[0x4C - 0x48];
    AIPath* m_pPath;                    // +0x4C
};

class AIPackageFollow : public AIPackage {
public:
    virtual ~AIPackageFollow();                                 // 0x00535540
    virtual void Finalize();                                    // 0x10: 0x00535610

    NiPoint3 m_kReturnPoint;            // +0x3C: FLT_MAX x for none
    char m_pad48[0x4C - 0x48];
    std::list<void*> m_kListUnknown4C;  // +0x4C
};

class AIPackageActivate : public AIPackage {
public:
    AIPackageActivate();                                        // 0x005361c0
    virtual ~AIPackageActivate();                               // 0x00536220
    virtual void Finalize();                                    // 0x10: 0x005363f0
    void SetTargetReference(Reference* pReference);             // 0x00536290: working name

    char m_pad3C[0x50 - 0x3C];
    Reference* m_pTargetReference;      // +0x50
};

// The path a package owns. 0x005449f0 destroys it.
class AIPath {
public:
    ~AIPath();                          // 0x005449f0
};

#endif // GAME_AI_PACKAGE_H
