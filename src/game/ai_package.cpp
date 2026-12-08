// TES3::AIPackage: making the package's target a friend of its actor.
#include <game/ai_package.h>
#include <game/mobile.h>

void AIPackage::SetTargetActorAsFriend(MobileActor* pActor) {
    SetTargetActor(pActor);
    if (pActor) pActor->AddFriendlyActor(m_pOwningActor);
    else m_bDone = true;
}

// NOT MATCHING YET (0x00535730): the original inlines IsActive (sharing one
// register holding 1 between the flag tests and the done flag); mobile.h
// declares it out of line.
void AIPackage::SetTargetActorAsFriendIfActive(MobileActor* pActor) {
    SetTargetActor(pActor);
    if (pActor && pActor->IsActive()) pActor->AddFriendlyActor(m_pOwningActor);
    else m_bDone = true;
}
