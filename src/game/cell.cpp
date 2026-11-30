// TES3::Cell: grid coordinates (interior cells reuse the memory, so the
// accessors check the interior flag first) and adding references.
#include <game/cell.h>
#include <game/reference.h>

int Cell::GetExteriorGridX() {
    if (m_uiCellFlags & 1) return 0;
    return m_iGridX;
}

void Cell::SetGridX(int iX) {
    if (!(m_uiCellFlags & 1)) m_iGridX = iX;
}

int Cell::GetExteriorGridY() {
    if (m_uiCellFlags & 1) return 0;
    return m_iGridY;
}

void Cell::SetGridY(int iY) {
    if (!(m_uiCellFlags & 1)) m_iGridY = iY;
}

// Actors go to the actor list, everything else to the persistent list.
void Cell::InsertReference(Reference* pReference) {
    if (pReference && pReference->m_pBaseObject) {
        switch (pReference->m_pBaseObject->m_kObjectType.Get()) {
        case 0x41455243:   // CREA
        case 0x43455243:   // CREC
        case 0x4343504E:   // NPCC
        case 0x5F43504E:   // NPC_
            m_kActors.FUN_004f1a40(pReference);
            break;
        default:
            m_kPersistentRefs.FUN_004f1a40(pReference);
            break;
        }
    }
}
