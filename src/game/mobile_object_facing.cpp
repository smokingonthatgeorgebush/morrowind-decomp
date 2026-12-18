// TES3::MobileObject: turning to a heading.
#include <game/mobile.h>
#include <game/ni_matrix.h>
#include <game/reference.h>

// The reference's node, as far as its rotation.
struct RotatedNode {
    char m_pad00[0x2C];
    NiMatrix3 m_kRotation;                      // +0x2C
};

void MobileObject::SetFacing(float fFacing) {   // 0x0055fe70
    float fWrapped = fFacing;
    if (fFacing > 6.2831855f) {
        do {
            fWrapped -= 6.2831855f;
        } while (fWrapped > 6.2831855f);
    }
    while (fWrapped < 0.0f) {
        fWrapped += 6.2831855f;
    }
    m_pReference->m_kOrientation.z = fWrapped;
    NiMatrix3 kRotation;
    m_pReference->GetRotationMatrix(&kRotation, 0);
    if (m_pReference->m_spSceneNode) {
        ((RotatedNode*)(NiNode*)m_pReference->m_spSceneNode)->m_kRotation.Assign(kRotation);
    }
}
