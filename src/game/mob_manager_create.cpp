// TES3::MobManager: making the mobile for an actor.
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/object_type.h>

MobileObject* MobManager::CreateMobile(Reference* pReference, bool bUseReference) {
    if (!pReference) return 0;
    Object* pBase = pReference->m_pBaseObject;
    MobileObject* pExisting = pReference->GetAttachedMobileObject();
    if (pExisting) return pExisting;
    MobileObject* pMobile = 0;
    switch (pBase->m_kObjectType.Get()) {
    case OBJECT_TYPE_NPC:
        if (bUseReference) pMobile = new MobileNPC(pReference);
        else pMobile = new MobileNPC(0);
        break;
    case OBJECT_TYPE_CREATURE:
        if (bUseReference) pMobile = new MobileCreature(pReference);
        else pMobile = new MobileCreature(0);
        break;
    }
    return pMobile;
}
