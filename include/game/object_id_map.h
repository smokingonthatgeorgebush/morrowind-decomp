// The map behind ObjectMapContainer: ids compared without case, copied in.
#ifndef GAME_OBJECT_ID_MAP_H
#define GAME_OBJECT_ID_MAP_H

#include <ni/NiTMap.h>

class BaseObject;

class ObjectIdMap : public NiTMapBase<const char*, BaseObject*> {
public:
    virtual ~ObjectIdMap();
    virtual unsigned int KeyToHashIndex(const char* pcKey);                 // 0x00482160
    virtual bool IsKeysEqual(const char* pcKey1, const char* pcKey2);      // 0x004f1b80
    virtual void SetValue(Item* pkItem, const char* pcKey, BaseObject* pObject);   // 0x004821a0
};

#endif // GAME_OBJECT_ID_MAP_H
