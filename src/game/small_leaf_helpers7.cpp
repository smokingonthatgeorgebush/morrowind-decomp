// Transform-like helpers; class and member names are working names.
#include <game/ni_matrix.h>
#include <ni/NiPoint3.h>

struct TransformCopy {
    NiMatrix3 m_kRotate;                        // +0x00
    float m_fTranslateX;                        // +0x24
    float m_fTranslateY;                        // +0x28
    float m_fTranslateZ;                        // +0x2C
    float m_fScale;                             // +0x30
    TransformCopy(const TransformCopy& rOther); // 0x00476870
};

TransformCopy::TransformCopy(const TransformCopy& rOther) : m_kRotate(rOther.m_kRotate) {
    m_fTranslateX = rOther.m_fTranslateX;
    m_fTranslateY = rOther.m_fTranslateY;
    m_fTranslateZ = rOther.m_fTranslateZ;
    m_fScale = rOther.m_fScale;
}
