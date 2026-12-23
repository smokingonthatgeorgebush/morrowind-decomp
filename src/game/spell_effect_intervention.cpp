// The Divine and Almsivi Intervention spell effects: send the player to the
// nearest temple or divine marker.
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/spell_effects.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>

// TES3::cellChange takes its two points by value.
class PointArgument {
public:
    PointArgument(const NiPoint3& kPoint);   // 0x0040a7e0
    float x, y, z;
};
void CellChange(PointArgument kPosition, PointArgument kOrientation, Cell* pCell, int iUnknown);   // 0x0045cef0

// NOT MATCHING YET (0x00463740): same size; only the marker position copy is
// scheduled differently. The original loads x and y, stores x, loads and stores
// z, and stores y after `mov ecx,eax`; we store each member in turn. Tried:
// copy-init (takes the address first), assignment, member-by-member in two
// orders, the three-float constructor, Set, a pointer local, GetPlacement, a
// POD struct copy, and GetCell as an argument instead of a local.
void TeleportToNearestMarker(MagicSourceInstance* pSource, Static* pMarker, int iEffectIndex) {
    Reference* pDestination = g_pDataHandler->FindMarkerNearPlayer(pMarker);
    if (!pDestination) return;
    NiPoint3 kPosition;
    kPosition = pDestination->m_kPosition;
    Cell* pCell = pDestination->GetCell();
    CellChange(kPosition, g_pWorldController->GetMobilePlayer()->GetReference()->GetPlacement()->m_kOrientation, pCell, 0);
    if (g_pVFXSummonEnd) {
        Reference* pPlayer = g_pWorldController->GetMobilePlayer()->m_pReference;
        PlaySpellVFX(pSource, 1.0f, *g_pWorldController->GetMobilePlayer()->GetPosition(), pPlayer, 0, g_pVFXSummonEnd,
                     iEffectIndex, 0);
    }
}
