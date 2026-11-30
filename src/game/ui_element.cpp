// UI element: properties (a std::map keyed by property id) and children (a
// std::vector), as Morrowind's UI keeps them.
#include <map>
#include <vector>
#include <mw/common.h>

typedef short Property;
struct PropertyValue {
    int m_iValue;            // +0x00
    unsigned char m_ucType;  // +0x04 (low 7 bits)
};

class Element {
public:
    ~Element();
    void RemoveProperty(Property eProperty);
    short GetPropertyType(Property eProperty);
    void DestroyChildren();
    char m_pad00[0x18];
    std::vector<Element*> m_vChildren;                     // +0x18
    Element* m_pParent;                                    // +0x28
    std::map<Property, PropertyValue> m_mapProperties;     // +0x2C
};

// NOT MATCHING YET (0x00582a70): identical apart from this/esi and the
// map/edi being swapped.
void Element::RemoveProperty(Property eProperty) {
    std::map<Property, PropertyValue>::iterator it = m_mapProperties.find(eProperty);
    if (it != m_mapProperties.end()) m_mapProperties.erase(it);
}

void Element::DestroyChildren() {
    std::vector<Element*>::iterator it = m_vChildren.begin();
    while (it != m_vChildren.end()) {
        Element* pChild = *it;
        m_vChildren.erase(it);
        delete pChild;
    }
}

// NOT MATCHING YET (0x00582ad0): checked after RemoveProperty's register swap
// is understood.
short Element::GetPropertyType(Property eProperty) {
    char cType = 0;
    std::map<Property, PropertyValue>::iterator it = m_mapProperties.find(eProperty);
    if (it != m_mapProperties.end()) return (char)(it->second.m_ucType & 0x7F);
    return cType;
}
