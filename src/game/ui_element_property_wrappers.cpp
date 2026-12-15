// Small Element wrappers around GetProperty and SetProperty.
#include <game/ui.h>

short Element::GetPropertyShort(int iProperty, int iUnknown) {
    return (short)GetProperty(iProperty, 0x10, iUnknown, 0).m_eProperty;
}

float Element::GetPropertyFloat(int iProperty, int iUnknown) {
    return GetProperty(iProperty, 2, iUnknown, 0).m_fFloat;
}

void Element::SetPropertyProperty(Property eProperty, Property eValue) {
    PropertyValue kValue;
    kValue.m_eProperty = eValue;
    SetProperty(eProperty, kValue, 0x10);
}

void Element::SetPropertyFloat(Property eProperty, float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    SetProperty(eProperty, kValue, 2);
}
