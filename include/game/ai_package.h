// TES3::AIPackage: one AI package (MWSE layout, as far as the code uses it).
#ifndef GAME_AI_PACKAGE_H
#define GAME_AI_PACKAGE_H

#include <list>
#include <mw/common.h>
#include <new>
#include <game/path_search.h>
#include <ni/NiPoint3.h>

class Cell;
class Reference;
class PhysicalObject;

// The list's first point: one past its end, as the list goes round.
template <class T>
inline NiPoint3& GetFirstPoint(std::list<T>& rkPoints) {
    std::list<T>::iterator it = rkPoints.end();
    ++it;
    return *it;
}
class MobileActor;

// AIPackage::m_iPackageType: what GetCurrentAIPackage returns in scripts.
enum AIPackageType {
    AI_PACKAGE_NONE = -1,
    AI_PACKAGE_WANDER = 0,
    AI_PACKAGE_TRAVEL = 1,
    AI_PACKAGE_ESCORT = 2,
    AI_PACKAGE_FOLLOW = 3,
    AI_PACKAGE_ACTIVATE = 4
};

// The five kinds derive from this; m_iPackageType is AI_PACKAGE_NONE once destroyed.
class AIPackage {
public:
    int GetPackageType() { return m_iPackageType; }   // 0x0050fb90 out of line
    AIPackage() {
        m_pStartPosition = 0;
        m_usDuration = 0;
        m_iDistance = 0;
        m_iHourOfDay = 0;
        m_pOwningActor = 0;
        m_pTargetActor = 0;
        m_bDone = false;
        m_bFinalized = false;
        m_cUnknown04 = 0;
        m_bReset = true;
        m_iPackageType = AI_PACKAGE_NONE;
    }
    virtual ~AIPackage();                                       // 0x00: 0x00532f10
    virtual void Update() = 0;                                  // 0x04: working name
    // Working names.
    virtual bool WalkToTarget();                                // 0x08: 0x005331b0
    virtual bool IsRunning();                                   // 0x0C: 0x00532f50
    virtual void Finalize();                                    // 0x10: 0x00532fe0

    // Each destructor lets go of what the package holds.
    void Release() {
        if (m_pStartPosition) operator delete(m_pStartPosition);
        m_pStartPosition = 0;
        m_pOwningActor = 0;
        m_pTargetActor = 0;
    }
    bool IsDurationOver();                                      // 0x00532ff0: working name
    void SetStartPosition(NiPoint3* pPosition);                 // 0x00532f70: working name
    // A random point a little way from the start (or the actor), in a random direction.
    void ChooseRandomTarget();                                  // 0x005330a0: working name
    void SetTargetActor(MobileActor* pActor) {
        if (!pActor) m_bDone = true;
        m_pTargetActor = pActor;
    }
    void SetOwningActor(MobileActor* pActor);                   // 0x004f5380
    void SetDone(bool bDone) { m_bDone = bDone; }
    void SetTargetActorAsFriend(MobileActor* pActor);           // 0x00534d70
    void SetTargetActorAsFriendIfActive(MobileActor* pActor);   // 0x00535730

    char m_cUnknown04;                  // +0x04
    bool m_bMoving;                     // +0x05
    char m_pad06[2];
    float m_fStartGameHour;             // +0x08
    MobileActor* m_pTargetActor;        // +0x0C
    int m_iPackageType;                 // +0x10: AIPackageType
    NiPoint3* m_pStartPosition;         // +0x14
    unsigned short m_usDuration;        // +0x18
    char m_pad1A[2];
    int m_iDistance;                    // +0x1C
    unsigned int m_iHourOfDay;          // +0x20
    NiPoint3 m_kTargetPosition;         // +0x24: FLT_MAX x for none
    bool m_bDone;                       // +0x30
    bool m_bStarted;                    // +0x31
    bool m_bReset;                      // +0x32
    bool m_bFinalized;                  // +0x33
    MobileActor* m_pOwningActor;        // +0x34
    Cell* m_pDestinationCell;           // +0x38
};
MW_ASSERT_OFFSET(AIPackage, m_bDone, 0x30);
MW_ASSERT_OFFSET(AIPackage, m_pOwningActor, 0x34);

// A package that follows a path. Only the fields used so far are declared.
// Working name for the shared walking data of the wander package.
class AIPackageWander : public AIPackage {
public:
    virtual ~AIPackageWander();                                 // 0x00533340
    AIPackageWander();                                          // 0x00533270
    virtual void Update();                                      // 0x04: 0x005340f0
    virtual void Finalize();                                    // 0x10: 0x00534080
    void SetIdleChance(unsigned char ucIdle, signed char cChance);   // 0x00533bb0: working name
    // Working names for the next three.
    void ChooseDestination();                                   // 0x00533f10
    void ChooseIdle();                                          // 0x00533be0
    void ChooseWanderTarget();                                  // 0x00533d00

    NiPoint3 m_kStayPoint;              // +0x3C: FLT_MAX x for none
    char m_pad48[0x4C - 0x48];
    short m_sUnknown4C;                 // +0x4C
    bool m_bIdling;                     // +0x4E: playing an idle; working name
    bool m_bUnknown4F;                  // +0x4F
    AIPath* m_pPath;                    // +0x50
    int m_iUnknown54;                   // +0x54
    struct Idle {
        unsigned char m_ucIdle;         // 1 to 8
        int m_iChance;
    } m_aIdles[8];                      // +0x58
};

class AIPackageTravel : public AIPackage {
public:
    AIPackageTravel(float x, float y, float z);                 // 0x005341e0
    virtual ~AIPackageTravel();                                 // 0x005342c0
    virtual void Update();                                      // 0x04: 0x005349b0
    virtual bool WalkToTarget();                                // 0x08: 0x00534740
    virtual void Finalize();                                    // 0x10: 0x00534900

    NiPoint3 m_kStayPoint;              // +0x3C: the destination
    char m_pad48[0x4C - 0x48];
    NiPoint3 m_kUnknown4C;              // +0x4C
    AIPath* m_pPath;                    // +0x58
};

class AIPackageEscort : public AIPackage {
public:
    AIPackageEscort();                                          // 0x00534a40
    virtual ~AIPackageEscort();                                 // 0x00534ad0
    virtual void Update();                                      // 0x04: 0x00535330
    virtual bool WalkToTarget();                                // 0x08: 0x00534b40
    void ChooseDestination();                                   // 0x00535250: working name
    void SetTargetFromObject(PhysicalObject* pObject);         // 0x00534d40: working name
    virtual void Finalize();                                    // 0x10: 0x00535190

    NiPoint3 m_kStayPoint;            // +0x3C: FLT_MAX x for none
    char m_pad48[0x4C - 0x48];
    AIPath* m_pPath;                    // +0x4C
};

class AIPackageFollow : public AIPackage {
public:
    AIPackageFollow();                                          // 0x00535420
    virtual ~AIPackageFollow();                                 // 0x00535540
    virtual void Update();                                      // 0x04: 0x00536030
    void ChooseDestination();                                   // 0x00535a20: working name
    void SetTargetFromObjectIfActive(PhysicalObject* pObject); // 0x005356e0: working name
    void SetStayPoint(const NiPoint3* pPoint);                  // 0x00535790: working name
    void SetDestinationCell(Cell* pCell);                       // 0x005357e0: working name
    virtual bool IsRunning();                                   // 0x0C: 0x005357f0
    virtual void Finalize();                                    // 0x10: 0x00535610

    NiPoint3 m_kStayPoint;            // +0x3C: FLT_MAX x for none
    char m_pad48[0x4C - 0x48];
    std::list<WorldPoint> m_kPoints;    // +0x4C
    NiPoint3 m_kLastTargetPosition;     // +0x58: the last point added; working name
    float m_fDistance;                  // +0x64: how closely to follow; working name
};
MW_ASSERT_SIZE(AIPackageFollow, 0x68);

class AIPackageActivate : public AIPackage {
public:
    AIPackageActivate();                                        // 0x005361c0
    virtual ~AIPackageActivate();                               // 0x00536220
    virtual void Update();                                      // 0x04: 0x00536480
    virtual bool IsRunning();                                   // 0x0C: 0x005362b0
    virtual void Finalize();                                    // 0x10: 0x005363f0
    void SetTargetReference(Reference* pReference);             // 0x00536290: working name

    char m_pad3C[0x50 - 0x3C];
    Reference* m_pTargetReference;      // +0x50
};

#endif // GAME_AI_PACKAGE_H
