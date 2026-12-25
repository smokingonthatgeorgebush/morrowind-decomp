// MobileActor::SetReference: taking over a reference and what its record says.
#include <float.h>
#include <game/actor.h>
#include <game/debug.h>
#include <game/mobile.h>
#include <game/mobile_actor_base.h>
#include <game/npc.h>
#include <game/reference.h>

extern NiPoint3 g_akPlayerPositions[30];           // 0x007cf3f0
extern unsigned int g_uiPlayerPositionCount;       // 0x007cf638

static inline Actor* GetActorOf(MobileActor* pMobile) { return (Actor*)pMobile->m_pReference->m_pBaseObject; }

void MobileActor::SetReference(BaseObject* pObject) {   // 0x005218f0
    Reference* pReference = (Reference*)pObject;
    MobileObject::SetReference(pObject);
    // Creatures that can only fly start out flying, those that can only swim
    // in the water.
    if (GetActorOf(this)->CanFly() && !GetActorOf(this)->CanWalk() && !GetActorOf(this)->CanSwim()) SetLevitating(true);
    if (GetActorOf(this)->CanSwim() && !GetActorOf(this)->CanWalk() && !GetActorOf(this)->CanFly()) WaterImpact(true);
    if (_isnan(pReference->m_kPosition.x)) ReportWarning("setobjectref qnan %s", m_pReference->m_pBaseObject->GetObjectID());
    m_kLastGoodPosition = m_pReference->m_kPosition;
    m_kActionData.m_kHomePosition = m_pReference->m_kPosition;
    m_kActionBeforeCombat.m_kHomePosition = m_pReference->m_kPosition;
    if (m_pReference && m_pReference->m_pBaseObject && GetActorBase()->GetInventory()) {
        GetActorBase()->GetInventory()->UpdateInternalLight(this);
    }
    if (!GetActorBit(26)) {
        if (m_cActorType == 2) {
            g_akPlayerPositions[0] = m_pReference->m_kPosition;
            g_uiPlayerPositionCount = 0;
        }
        AIConfig* pConfig = (AIConfig*)pReference->m_pBaseObject->GetAIConfig();
        if (pConfig) {
            m_iFight = pConfig->m_ucFight;
            m_iFlee = pConfig->m_ucFlee;
            m_iAlarm = pConfig->m_ucAlarm;
            m_iHello = (unsigned short)pConfig->m_sHello;
        }
        m_iBarterGold = GetActorBaseInline()->GetBaseBarterGold();
    }
}
