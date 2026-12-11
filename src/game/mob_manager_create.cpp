// TES3::MobManager: making the mobile for an actor.
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>

MobileObject* MobManager::CreateMobile(Reference* pReference, bool bUseReference) {
    if (!pReference) return 0;
    Object* pBase = pReference->m_pBaseObject;
    MobileObject* pExisting = pReference->GetAttachedMobileObject();
    if (pExisting) return pExisting;
    MobileObject* pMobile = 0;
    switch (pBase->m_kObjectType.Get()) {
    case 0x5F43504E:   // NPC_
        if (bUseReference) pMobile = new MobileNPC(pReference);
        else pMobile = new MobileNPC(0);
        break;
    case 0x41455243:   // CREA
        if (bUseReference) pMobile = new MobileCreature(pReference);
        else pMobile = new MobileCreature(0);
        break;
    }
    return pMobile;
}
