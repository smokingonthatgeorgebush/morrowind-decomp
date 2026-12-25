// A smart pointer assigned by a function that stays out of line.
#ifndef GAME_POINTER_ASSIGN_H
#define GAME_POINTER_ASSIGN_H

#include <ni/NiRefObject.h>

// NiPointer's own assignment is inline here, but in places the original calls
// the out-of-line one (0x00471b00). Assign through this type there.
class ObjectPointer {
public:
    ObjectPointer& operator=(NiRefObject* pObject);   // 0x00471b00
    ObjectPointer& operator=(const ObjectPointer& spOther);   // 0x00490bf0

    NiRefObject* m_pObject;
};

template <class T> static inline void AssignPointer(NiPointer<T>& spPointer, NiRefObject* pObject) {
    (ObjectPointer&)spPointer = pObject;
}

#endif // GAME_POINTER_ASSIGN_H
