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
    void SetTargetActorAsFriend(MobileActor* pActor);           // 0x00534d70
    void SetTargetActorAsFriendIfActive(MobileActor* pActor);   // 0x00535730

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

#endif // GAME_AI_PACKAGE_H
