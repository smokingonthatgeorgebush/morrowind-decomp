// TES3::AIPackage: one AI package (MWSE layout, as far as the code uses it).
#ifndef GAME_AI_PACKAGE_H
#define GAME_AI_PACKAGE_H

#include <mw/common.h>

class Cell;
class MobileActor;

class AIPackage {
public:
    void SetTargetActor(MobileActor* pActor) {
        if (!pActor) m_bDone = true;
        m_pTargetActor = pActor;
    }
    void FUN_004f5380(int iUnknown);                            // 0x004f5380
    void SetTargetActorAsFriend(MobileActor* pActor);           // 0x00534d70
    void SetTargetActorAsFriendIfActive(MobileActor* pActor);   // 0x00535730
    // Virtuals of the walking packages, declared here as plain methods since the
    // vtable pointer is still a field. Working names.
    bool WalkToTarget();                // 0x005331b0 (vtable 0x00)
    bool IsRunning();                   // 0x00532f50 (vtable 0x04)

    void* m_pVTable;                    // +0x00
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

// The vtable of a package, for calls through it while AIPackage still keeps
// the pointer as a field. Working names.
class AIPackageInterface {
public:
    virtual ~AIPackageInterface();
    virtual void VirtualSlot04();
    virtual void VirtualSlot08();
    virtual void VirtualSlot0C();
    virtual void VirtualSlot10();       // called before a package is removed
};

class AIPath;

// A package that follows a path. Only the fields used so far are declared.
// Working name.
class AIPathPackage : public AIPackage {
public:
    void Finalize();                    // 0x00534080 (vtable 0x1C): working name

    char m_pad3C[0x4F - 0x3C];
    bool m_bUnknown4F;                  // +0x4F
    AIPath* m_pPath;                    // +0x50
};

// The path a package owns. 0x005449f0 destroys it.
class AIPath {
public:
    ~AIPath();                          // 0x005449f0
};

#endif // GAME_AI_PACKAGE_H
