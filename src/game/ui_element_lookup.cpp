// Looking up a property of a UI element: its own, or one it inherits.
#include <limits.h>
#include <game/debug.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>

static inline PropertyValue ValueOf(int iValue) {
    PropertyValue kValue;
    kValue.m_iInteger = iValue;
    return kValue;
}

// The value of a property: the member that holds it, or the entry in the map, or
// what the parents have if it is inherited.
PropertyValue Element::GetProperty(Property eProperty, unsigned char ucType, Element* pSource, bool bInherit) {   // 0x00581440
    if (!this) return ValueOf(UI_PROPERTY_NULL);
    if (m_cTag == 'x') return ValueOf(UI_PROPERTY_NULL);
    if (m_cTag != 'X') ReportError("Menu Error: Memory pointer corrupted.");
    PropertyValue kValue;
    kValue.m_iInteger = 0;
    ucType &= 0x7F;
    Element* pOwner = pSource;
    if (pSource == this) bInherit = true;
    else if (!pSource) pOwner = this;
    if (GetMemberProperty(eProperty, ucType, pSource, &kValue)) {
        if (kValue.m_eProperty != UI_PROPERTY_INHERIT) return kValue;
        Element* p = m_pParent;
        while (p && kValue.m_eProperty == UI_PROPERTY_INHERIT) {
            p->GetMemberProperty(eProperty, ucType, p, &kValue);
            p = p->m_pParent;
        }
        if (p) return kValue;
    }
    if (pOwner->m_mapProperties.size() != 0) {
        std::map<Property, PropertyEntry>::iterator it = pOwner->m_mapProperties.find(eProperty);
        if (it == pOwner->m_mapProperties.end()) {
            // One side of the border or the padding: ask for all sides.
            Property eAllSides = eProperty;
            switch (eProperty) {
            case UI_PROPERTY_BORDER_TOP:
            case UI_PROPERTY_BORDER_LEFT:
            case UI_PROPERTY_BORDER_BOTTOM:
            case UI_PROPERTY_BORDER_RIGHT:
                eAllSides = UI_PROPERTY_BORDER;
                break;
            case UI_PROPERTY_PADDING_TOP:
            case UI_PROPERTY_PADDING_BOTTOM:
            case UI_PROPERTY_PADDING_LEFT:
            case UI_PROPERTY_PADDING_RIGHT:
                eAllSides = UI_PROPERTY_PADDING;
                break;
            }
            if (eAllSides != eProperty) return GetProperty(eAllSides, ucType, pSource, false);
            if (bInherit) {
                if (m_pParent) return m_pParent->GetProperty(eProperty, ucType, m_pParent, bInherit);
                return kValue;
            }
            return kValue;
        }
        PropertyEntry kEntry = it->second;
        PropertyValue kFound = kEntry.m_kValue;
        kValue.m_iInteger = 0;
        unsigned char ucFound = kEntry.m_ucType & 0x7F;
        if (ucType == ucFound) {
            kValue = kFound;
        } else if (kFound.m_eProperty == UI_PROPERTY_INHERIT && ucFound == 0x10 && m_pParent) {
            kValue = m_pParent->GetProperty(eProperty, ucType, m_pParent, bInherit);
        }
        return kValue;
    }
    return ValueOf(0);
}

// Properties the engine registers no name for (working names).
enum {
    UI_PROPERTY_CACHED_OFFSET_X = -0x7FE3,         // 0x801D
    UI_PROPERTY_CACHED_OFFSET_Y = -0x7FE2,         // 0x801E
    UI_PROPERTY_CACHED_NODE_OFFSET_X = -0x7FDD,    // 0x8023
    UI_PROPERTY_CACHED_NODE_OFFSET_Y = -0x7FDC     // 0x8024
};

typedef bool (__cdecl *ElementGetHandler)(Element* pElement, Property eProperty, int iValue, unsigned char ucType);

static inline void SetFloat(PropertyValue* pValue, float fValue) { pValue->m_fFloat = fValue; }

// Reads a property that is a member of the element; false if it is not one. A
// handler can answer for the ids after LAST_QUIET_PROPERTY.
bool Element::GetMemberProperty(Property eProperty, unsigned char ucType, Element*, PropertyValue* pValue) {   // 0x005816c0
    bool bFound = false;
    ucType &= 0x7F;
    if (eProperty > LAST_QUIET_PROPERTY) {
        ElementGetHandler pfnHandler = (ElementGetHandler)GetProperty(UI_PROPERTY_PRE_PROCESS_GET, 0x40, 0, 0).m_pPointer;
        if (pfnHandler) return pfnHandler(this, eProperty, pValue->m_iInteger, ucType);
    }

    if (ucType == 1) {
        switch (eProperty) {
        case UI_PROPERTY_CACHED_OFFSET_X:
            pValue->m_iInteger = m_iCachedOffsetX;
            break;
        case UI_PROPERTY_CACHED_OFFSET_Y:
            pValue->m_iInteger = m_iCachedOffsetY;
            break;
        case UI_PROPERTY_NODE_MIN_X:
            pValue->m_iInteger = m_iNodeMinX;
            break;
        case UI_PROPERTY_NODE_MAX_X:
            pValue->m_iInteger = m_iNodeMaxX;
            break;
        case UI_PROPERTY_NODE_MIN_Y:
            pValue->m_iInteger = m_iNodeMinY;
            break;
        case UI_PROPERTY_NODE_MAX_Y:
            pValue->m_iInteger = m_iNodeMaxY;
            break;
        case UI_PROPERTY_CACHED_NODE_OFFSET_X:
            pValue->m_iInteger = m_iNodeOffsetX;
            break;
        case UI_PROPERTY_CACHED_NODE_OFFSET_Y:
            pValue->m_iInteger = m_iNodeOffsetY;
            break;
        // The members for the sides have MWSE's names, which are not the engine's.
        case UI_PROPERTY_BORDER:
            pValue->m_iInteger = m_iBorderAllSides;
            break;
        case UI_PROPERTY_BORDER_LEFT:
            pValue->m_iInteger = m_iBorderRight > 0 ? m_iBorderRight : m_iBorderAllSides;
            break;
        case UI_PROPERTY_BORDER_RIGHT:
            pValue->m_iInteger = m_iBorderLeft > 0 ? m_iBorderLeft : m_iBorderAllSides;
            break;
        case UI_PROPERTY_BORDER_BOTTOM:
            pValue->m_iInteger = m_iBorderBottom > 0 ? m_iBorderBottom : m_iBorderAllSides;
            break;
        case UI_PROPERTY_BORDER_TOP:
            pValue->m_iInteger = m_iBorderTop > 0 ? m_iBorderTop : m_iBorderAllSides;
            break;
        case UI_PROPERTY_PADDING:
            pValue->m_iInteger = m_iPaddingAllSides;
            break;
        case UI_PROPERTY_PADDING_BOTTOM:
            pValue->m_iInteger = PaddingLeft(this);
            break;
        case UI_PROPERTY_PADDING_RIGHT:
            pValue->m_iInteger = PaddingRight(this);
            break;
        case UI_PROPERTY_PADDING_LEFT:
            pValue->m_iInteger = PaddingBottom(this);
            break;
        case UI_PROPERTY_PADDING_TOP:
            pValue->m_iInteger = PaddingTop(this);
            break;
        case UI_PROPERTY_X_LOC:
            pValue->m_iInteger = m_iPositionX;
            break;
        case UI_PROPERTY_Y_LOC:
            pValue->m_iInteger = m_iPositionY;
            break;
        case UI_PROPERTY_ABS_X:
            pValue->m_iInteger = m_iAbsoluteX;
            break;
        case UI_PROPERTY_ABS_Y:
            pValue->m_iInteger = m_iAbsoluteY;
            break;
        case UI_PROPERTY_WIDTH:
            pValue->m_iInteger = GetResolvedWidth();
            break;
        case UI_PROPERTY_HEIGHT:
            pValue->m_iInteger = GetResolvedHeight();
            break;
        case UI_PROPERTY_CHILD_OFFSET_X:
            pValue->m_iInteger = m_iChildOffsetX;
            if (pValue->m_iInteger == INT_MAX) pValue->m_eProperty = UI_PROPERTY_INHERIT;
            break;
        case UI_PROPERTY_CHILD_OFFSET_Y:
            pValue->m_iInteger = m_iChildOffsetY;
            if (pValue->m_iInteger == INT_MAX) pValue->m_eProperty = UI_PROPERTY_INHERIT;
            break;
        case UI_PROPERTY_MIN_WIDTH:
            pValue->m_iInteger = GetMinWidth();
            break;
        case UI_PROPERTY_MIN_HEIGHT:
            pValue->m_iInteger = GetMinHeight();
            break;
        case UI_PROPERTY_MAX_WIDTH:
            pValue->m_iInteger = GetMaxWidth();
            break;
        case UI_PROPERTY_MAX_HEIGHT:
            pValue->m_iInteger = GetMaxHeight();
            break;
        case UI_PROPERTY_CLIP_MIN_X:
            pValue->m_iInteger = m_iClipMinX;
            break;
        case UI_PROPERTY_CLIP_MAX_X:
            pValue->m_iInteger = m_iClipMaxX;
            break;
        case UI_PROPERTY_CLIP_MIN_Y:
            pValue->m_iInteger = m_iClipMinY;
            break;
        case UI_PROPERTY_CLIP_MAX_Y:
            pValue->m_iInteger = m_iClipMaxY;
            break;
        case UI_PROPERTY_NODE_OFFSET_X:
            pValue->m_iInteger = GetNodePlace(this).m_iOffsetX;
            break;
        case UI_PROPERTY_NODE_OFFSET_Y:
            pValue->m_iInteger = GetNodePlace(this).m_iOffsetY;
            break;
        case UI_PROPERTY_FONT:
            pValue->m_iInteger = (int)m_pUnknown15C;
            break;
        case UI_PROPERTY_TYPE:
            pValue->m_iInteger = m_iContentType;
            break;
        default:
            goto notFound;
        }
        bFound = true;
    } else if (ucType & UI_PROPERTY_TYPE_PROPERTY) {
        switch (eProperty) {
        case UI_PROPERTY_Y_VISIBLE:
            pValue->m_eProperty = m_bVisibleAtLastUpdate ? UI_PROPERTY_TRUE : UI_PROPERTY_FALSE;
            break;
        case UI_PROPERTY_SCALE:
            pValue->m_eProperty = GetNodePlace(this).m_eScale;
            break;
        default:
            goto notFound;
        }
        bFound = true;
    } else if (ucType & 2) {
        switch (eProperty) {
        case UI_PROPERTY_IMAGE_SCALE_X:
            SetFloat(pValue, m_fImageScaleX);
            break;
        case UI_PROPERTY_IMAGE_SCALE_Y:
            SetFloat(pValue, m_fImageScaleY);
            break;
        case UI_PROPERTY_RED:
            SetFloat(pValue, m_fRed);
            break;
        case UI_PROPERTY_GREEN:
            SetFloat(pValue, m_fGreen);
            break;
        case UI_PROPERTY_BLUE:
            SetFloat(pValue, m_fBlue);
            break;
        case UI_PROPERTY_ALPHA:
            SetFloat(pValue, m_fAlpha);
            break;
        default:
            goto notFound;
        }
        bFound = true;
    }
notFound:
    return bFound;
}
