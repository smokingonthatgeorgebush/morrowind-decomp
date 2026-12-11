// TES3::MobilePlayer: jail, recall and the spell effects that change what the
// player sees.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/ui.h>
#include <ni/NiPoint3.h>

// TES3::cellChange takes its two points by value.
class PointArgument {
public:
    PointArgument(const NiPoint3& kPoint);   // 0x0040a7e0
    float x, y, z;
};
void CellChange(PointArgument kPosition, PointArgument kOrientation, Cell* pCell, int iUnknown);   // 0x0045cef0

void MobilePlayer::UpdateHealthState() {
    bool bDead = (m_uiActorFlags >> 15) & 1;
    if (bDead) {
        FUN_00521ce0();
    } else if (m_kActionData.m_cAIBehaviorState == 15) {
        UpdateHelplessSinking();
    }
}

void MobilePlayer::ServeJailTime(int iDays) {
    g_pDataHandler->FUN_0048f900();
    if (!iDays) iDays = 1;
    UpdateCrimeGoldGlobals();
    m_bUnknown5C0 = true;
    m_pBounty->SetBountyValue(0);
    UI_UpdateStatsPane();
    m_iRestHoursRemaining = iDays * 24;
    EndCombatWithPlayer();
}

bool MobilePlayer::RecallToMarkLocation() {
    if (!m_pMarkLocation) return false;
    NiPoint3 kOrientation = NiPoint3::ZERO;
    kOrientation.z = m_pMarkLocation->m_fFacing;
    CellChange(m_pMarkLocation->m_kPosition, kOrientation, m_pMarkLocation->m_pCell, 0);
    return true;
}

void MobilePlayer::SetNightEye(float fNightEye) {
    m_fNightEye = fNightEye >= 0.0f ? fNightEye : 0.0f;
    if (m_fNightEye > 1.0f) m_fNightEye = 1.0f;
    if (g_pDataHandler->GetCurrentCell()->IsInterior()) {
        g_pDataHandler->UpdateInteriorLighting(g_pDataHandler->GetCurrentCell());
    }
}

void MobilePlayer::SetDetectionDistance(int iType, int iDistance) {
    switch (iType) {
    case 0x48434E45:   // ENCH
        m_iDetectEnchantmentDistance = iDistance > 0 ? iDistance : 0;
        break;
    case 0x4B434F4C:   // LOCK
        m_iDetectKeyDistance = iDistance > 0 ? iDistance : 0;
        break;
    case 0x41455243:   // CREA
    case 0x5F43504E:   // NPC_
        m_iDetectAnimalDistance = iDistance > 0 ? iDistance : 0;
        break;
    }
}

// Combat ends for the player only: the others forget the player as a target.
void MobilePlayer::StopPlayerCombat() {
    bool bDead = (m_uiActorFlags >> 15) & 1;
    if (bDead) {
        StopCombat(false);
        return;
    }
    bool bInCombat = (m_uiActorFlags >> 16) & 1;
    m_cUnknown224 = -1;
    if (bInCombat) {
        m_kActionData.SetTarget(0, 0);
        if (GetTargetActorList()->m_uiCount) {
            IteratedList::Node* pCursor = GetTargetActorList()->m_pCursor;
            for (IteratedList::Node* p = GetTargetActorList()->GetFirst(); p; p = GetTargetActorList()->GetNext()) {
                MobileActor* pTarget = (MobileActor*)p->m_pData;
                if (pTarget && pTarget->GetTargetActorList()->Contains(this)) {
                    pTarget->GetTargetActorList()->RemoveData(this);
                }
            }
            GetTargetActorList()->m_pCursor = pCursor;
            GetTargetActorList()->RemoveAll();
        }
        m_uiActorFlags &= ~0x10000;
    }
}
