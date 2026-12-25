// Landscape::GetHeightRange.
#include <float.h>
#include <game/cell.h>
#include <ni/NiPoint3.h>

// Between the vertices of one of the 16 squares; FLT_MAX, -FLT_MAX for another
// number.
static inline HeightRange GetSquareHeightRange(Landscape* pLand, int iSquare) {
    HeightRange kRange;
    kRange.m_fMin = FLT_MAX;
    kRange.m_fMax = -FLT_MAX;
    if (iSquare <= 15) {
        for (int i = 0; i < 17 * 17; i++) {
            NiPoint3 kVertex;
            pLand->GetVertex(iSquare, i, &kVertex);
            if (kVertex.z < kRange.m_fMin) kRange.m_fMin = kVertex.z;
            if (kVertex.z > kRange.m_fMax) kRange.m_fMax = kVertex.z;
        }
    }
    return kRange;
}

// Worked out the first time it is asked for.
HeightRange Landscape::GetHeightRange() {   // 0x004cd220
    if (m_kHeightRange.m_fMin == FLT_MAX || m_kHeightRange.m_fMax == -FLT_MAX) {
        for (int i = 0; i < 16; i++) {
            HeightRange kSquare = GetSquareHeightRange(this, i);
            if (kSquare.m_fMin < m_kHeightRange.m_fMin) m_kHeightRange.m_fMin = kSquare.m_fMin;
            if (kSquare.m_fMax > m_kHeightRange.m_fMax) m_kHeightRange.m_fMax = kSquare.m_fMax;
        }
    }
    return m_kHeightRange;
}
