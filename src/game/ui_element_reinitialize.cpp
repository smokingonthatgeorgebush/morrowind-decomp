#include <game/ui_property_tree.h>
#include <limits.h>
#include <game/ui_element_layout.h>
#include <game/small_routines.h>

extern bool g_bUnknown7B2CB4;

struct ElementPairVector : public std::vector<Pair> {
    void DestroyRange(Pair* pFirst, Pair* pLast);

    void Clear() {
        Pair* pFirst = _First;
        Pair* pNewEnd = CopyPairs(_Last, _Last, pFirst);
        DestroyRange(pNewEnd, _Last);
        _Last = pNewEnd;
    }
};

namespace {

static inline void ResetNodeBounds(Element& kElement) {
    int* piLimits = &kElement.m_iNodeMinX;
    kElement.m_iNodeMinX = INT_MIN;
    piLimits[1] = INT_MAX;
    kElement.m_iNodeMinY = INT_MIN;
    piLimits[3] = INT_MAX;
    kElement.m_iNodeOffsetX = 0;
    kElement.m_iNodeOffsetY = 0;
}

} // namespace

void Element::Reinitialize() {
    m_cTag = 'X';
    m_pLastChild = 0;
    m_pParent = 0;
    m_mapProperties.clear();
    *reinterpret_cast<std::string*>(m_aName) = g_acEmptyText;
    // The id and its adjacent padding reset together.
    *reinterpret_cast<int*>(&m_id) = 0;
    m_pParent = 0;

    m_vChildren.clear();
    reinterpret_cast<std::vector<Triple>*>(m_pad040)->clear();
    reinterpret_cast<ElementPairVector*>(m_pad040 + 0x10)->Clear();
    reinterpret_cast<ElementPairVector*>(m_pad040 + 0x20)->Clear();

    m_iUpdateReqTimestamp = 0;
    m_bFlagExtendImageToBounds = true;
    m_bVisible = true;
    m_bVisibleAtLastUpdate = true;
    m_bFlagColourChanged = false;
    m_bFlagPosChanged = false;
    m_bFlagSizeChanged = false;
    m_bFlagVisibilityChanged = true;
    m_bFlagClippingChanged = false;
    m_bFlagContentChanged = true;
    m_pad07D[0] = 0;
    m_pad07D[1] = 0;
    m_bFlagConsumeMouseEvents = true;
    m_bHitTestNodeBox = false;
    m_pad081[0] = g_bUnknown7B2CB4;
    m_pad081[1] = 0;
    m_bUnknown083 = false;
    m_pad084[0] = 1;
    *reinterpret_cast<NiPointer<NiAVObject>*>(&m_pSceneNode) = 0;
    m_pExtraData = 0;
    *reinterpret_cast<NiPointer<NiRefObject>*>(m_pad090) = 0;
    m_iCachedOffsetX = 0;
    m_iCachedOffsetY = 0;

    ResetNodeBounds(*this);
    m_iBorderAllSides = 0;
    m_iBorderLeft = -1;
    m_iBorderRight = -1;
    m_iBorderBottom = -1;
    m_iBorderTop = -1;
    m_iPaddingAllSides = 0;
    m_iPaddingLeft = -1;
    m_iPaddingRight = -1;
    m_iWidth = INT_MAX;
    m_iHeight = INT_MAX;
    m_iChildOffsetX = INT_MAX;
    m_iChildOffsetY = INT_MAX;
    m_iMaxWidth = INT_MAX;
    m_iMaxHeight = INT_MAX;
    int* piPaddingBottom = &m_iPaddingBottom;
    *piPaddingBottom = -1;
    m_iPaddingTop = -1;
    float* pfWidthProportional = &m_fWidthProportional;
    *pfWidthProportional = -1.0f;
    m_fHeightProportional = -1.0f;
    m_fAbsolutePositionAlignX = -1.0f;
    m_fAbsolutePositionAlignY = -1.0f;
    int* piPositionX = &m_iPositionX;
    *piPositionX = 0;
    m_iMinWidth = INT_MIN;
    int& iMinHeight = m_iMinHeight;
    iMinHeight = INT_MIN;
    m_iPositionY = 0;
    int* piClipMaxX = &m_iClipMaxX;
    *piClipMaxX = 100;
    m_iClipMaxY = 100;
    // Keep the absolute-X store before VC6 starts the text scan.
    static_cast<volatile int&>(m_iAbsoluteX) = 0;
    m_iAbsoluteY = 0;
    m_iInheritedWidth = 0;
    m_iInheritedHeight = 0;
    m_bFlagAutoWidth = false;
    m_bFlagAutoHeight = false;
    m_iClipMinX = 0;
    m_iClipMinY = 0;

    reinterpret_cast<ElementNodePlace*>(m_pad138)->m_eScale = UI_PROPERTY_FALSE;
    reinterpret_cast<ElementNodePlace*>(m_pad138)->m_iOffsetX = 0;
    reinterpret_cast<ElementNodePlace*>(m_pad138)->m_iOffsetY = 0;
    m_fImageScaleX = 0.0f;
    m_fImageScaleY = 0.0f;
    m_fRed = 0.0f;
    m_fGreen = 0.0f;
    m_fBlue = 0.0f;
    m_fAlpha = 1.0f;
    m_pUnknown15C = 0;
    m_iContentType = UI_PROPERTY_LAYOUT;
    m_strRawText = g_acEmptyText;
    m_strFilename = g_acEmptyText;
}
