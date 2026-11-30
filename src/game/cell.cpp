// TES3 Cell: grid coordinates of exterior cells (interior cells reuse the
// memory, so the accessors check the interior flag first).
#include <mw/common.h>

class Cell {
public:
    int GetExteriorGridX();
    void SetGridX(int iX);
    int GetExteriorGridY();
    void SetGridY(int iY);

    char m_pad00[0x18];
    unsigned int m_uiCellFlags;   // +0x18: bit 0 = interior
    char m_pad1C[0x24 - 0x1C];
    int m_iGridX;                 // +0x24 (exterior cells only)
    int m_iGridY;                 // +0x28
};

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
