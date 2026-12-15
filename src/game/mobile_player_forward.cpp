// A helper that passes the mobile player along.
#include <game/mobile.h>
#include <game/world_controller.h>

void FUN_0045d490(void* pOut, MobilePlayer* pPlayer, int iA, int iB, int iC);   // 0x0045d490

void* ForwardWithMobilePlayer(void* pOut, int iA, int iB, int iC) {
    FUN_0045d490(pOut, g_pWorldController->GetMobilePlayer(), iA, iB, iC);
    return pOut;
}
