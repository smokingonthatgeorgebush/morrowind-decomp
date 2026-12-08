// PathGrid::SetObjectModified: the grid's cell changes with it.
#include <game/cell.h>

void PathGrid::SetObjectModified(bool bModified) {
    BaseObject::SetObjectModified(bModified);
    if (bModified && m_pCell) m_pCell->SetObjectModified(true);
}
