// TES3::AIPackage: making the package's target a friend of its actor.
#include <game/ai_package.h>
#include <game/mobile_active.h>

void AIPackage::SetTargetActorAsFriend(MobileActor* pActor) {
    SetTargetActor(pActor);
    if (pActor) pActor->AddFriendlyActor(m_pOwningActor);
    else m_bDone = true;
}

void AIPackage::SetTargetActorAsFriendIfActive(MobileActor* pActor) {
    SetTargetActor(pActor);
    if (pActor && pActor->IsActiveInline()) pActor->AddFriendlyActor(m_pOwningActor);
    else m_bDone = true;
}
