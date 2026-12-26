// Taking the race menu's preview head and hair out of its scene. Function names
// are working names.
#include <game/body_part.h>
#include <game/node_transform.h>
#include <ni/NiNode.h>

// Working names.
extern NiPointer<NiNode> g_spRaceSexHead;           // 0x007d580c
extern NiPointer<NiNode> g_spRaceSexHair;           // 0x007d57f8
extern BodyPart* g_pRaceSexHeadPart;                // 0x007d58b8
extern BodyPart* g_pRaceSexHairPart;                // 0x007d58b0

// NOT MATCHING YET (0x0060b5a0): as the function below, and the test of the hair
// reads it into edx first.
// The hair hangs from the head.
void UI_RaceSexReleaseHead() {
    if (g_spRaceSexHead) {
        NiNode* pParent = NODE_TRANSFORM(g_spRaceSexHead)->GetParent();
        if (pParent) pParent->DetachChild(g_spRaceSexHead);
    }
    if (g_spRaceSexHair) {
        NiNode* pParent = NODE_TRANSFORM(g_spRaceSexHair)->GetParent();
        if (pParent) pParent->DetachChild(g_spRaceSexHair);
    }
    g_spRaceSexHead = 0;
    if (g_pRaceSexHeadPart) g_pRaceSexHeadPart->ReleaseNode(0, 0, 0);
}

// NOT MATCHING YET (0x0060b670): 8 bytes short. The original counts the global
// node down through a pointer to the count, as NiPointer does here for the result
// of DetachChild only. Tried: 15 ways to release it, inside and after the test.
void UI_RaceSexReleaseHair() {
    if (g_spRaceSexHair) {
        NiNode* pParent = NODE_TRANSFORM(g_spRaceSexHair)->GetParent();
        if (pParent) pParent->DetachChild(g_spRaceSexHair);
        g_spRaceSexHair = 0;
    }
    if (g_pRaceSexHairPart) g_pRaceSexHairPart->ReleaseNode(0, 0, 0);
}
