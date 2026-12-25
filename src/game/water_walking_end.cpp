// Whether Water Walking can end for an actor.
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/ni_pick.h>
#include <game/reference.h>
#include <game/water_controller.h>
#include <game/world_controller.h>

// Not while something above the water would keep the actor from coming up: a
// ray goes up from the surface for the actor's height.
bool CanEndWaterWalking(MobileActor* pMobile) {   // 0x00466a60
    bool bBlocked = false;
    if (pMobile) {
        bBlocked = pMobile->IsUnderwater(-pMobile->m_fHeight);
        if (!bBlocked && pMobile->GetReference()->m_kPosition.z < GetCurrentWaterLevel()) {
            // The ray must not hit the actor. The player has no model to hide
            // in first person.
            NiNode* pNode = 0;
            if (pMobile == g_pWorldController->GetMobilePlayer()) {
                if (g_pWorldController->GetMobilePlayer()->Is3rdPerson()) pNode = g_pWorldController->GetMobilePlayer()->GetReference()->GetSceneNode();
            } else {
                pNode = pMobile->GetReference()->GetSceneNode();
            }
            if (pNode) pNode->SetAppCulled(true);
            NiPick kPick;
            kPick.m_ePickType = NiPick::FIND_ALL;
            kPick.m_eSortType = NiPick::SORT;
            kPick.m_eIntersectType = NiPick::TRIANGLE_INTERSECT;
            kPick.m_bFrontOnly = true;
            kPick.m_bReturnTexture = false;
            kPick.m_bReturnNormal = false;
            kPick.m_bReturnColor = false;
            kPick.m_bReturnSmoothNormal = false;
            kPick.m_bObserveAppCullFlag = true;
            kPick.m_spRoot = g_pDataHandler->m_pWorldObjectRoot;
            NiPoint3 kOrigin;
            kOrigin.x = pMobile->GetReference()->m_kPosition.x;
            kOrigin.y = pMobile->GetReference()->m_kPosition.y;
            kOrigin.z = pMobile->GetReference()->m_kPosition.z;
            kOrigin.z = GetCurrentWaterLevel();
            NiPoint3 kUp(0.0f, 0.0f, 1.0f);
            float fHeight = pMobile->m_fHeight;
            kPick.PickObjects(kOrigin, kUp, false, fHeight);
            if (kPick.m_kResults.m_uiESize > 0) bBlocked = true;
            if (pNode) pNode->SetAppCulled(false);
        }
    }
    return bBlocked;
}
