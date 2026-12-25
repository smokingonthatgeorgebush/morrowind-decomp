// Attaching render properties to, and detaching them from, a scene object.
// NiAVObject.h does not declare this part yet. Working names.
#ifndef GAME_NODE_PROPERTIES_H
#define GAME_NODE_PROPERTIES_H

#include <ni/NiAVObject.h>

// NiProperty::PropertyType stops at MATERIAL; these are the full numbers.
enum {
    PROPERTY_ALPHA = 0,
    PROPERTY_MATERIAL = 2,
    PROPERTY_TEXTURING = 4,
    PROPERTY_VERTEX_COLOR = 5
};

// A list of properties: the first entry is part of the list itself.
struct PropertyList {
    void Add(NiPointer<NiProperty> spProperty);      // 0x00405840
    void Remove(NiPointer<NiProperty> spProperty);   // 0x00413910
    void RemoveAll();                                // 0x004534c0
    // Changes this entry's property; null changes nothing.
    void Set(NiPointer<NiProperty> spProperty);      // 0x00430ef0

    NiPointer<NiProperty> m_spProperty;              // +0x00
    PropertyList* m_pNext;                           // +0x04
};

// Cast a scene object to this. The cast is written out at each use: made by an
// inline function, it adds an exception frame to the caller.
struct NodeProperties {
    NiPointer<NiProperty> Detach(int iType);         // 0x006eae20: returns the property
    void SetName(const char* pcName);                // 0x006ea1a0
    void AttachProperty(NiProperty* pProperty) { m_kProperties.Add(pProperty); }   // 0x00411dd0 out of line
    void DetachProperty(NiProperty* pProperty) { m_kProperties.Remove(pProperty); }   // 0x00430610 out of line
    char m_pad00[0x88];
    PropertyList m_kProperties;                      // +0x88
};

#define NODE_PROPERTIES(pNode) ((NodeProperties*)(NiAVObject*)(pNode))

#endif // GAME_NODE_PROPERTIES_H
