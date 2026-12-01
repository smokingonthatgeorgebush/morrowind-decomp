// TES3::BodyPartManager: the body parts an actor shows.
#ifndef GAME_BODY_PART_MANAGER_H
#define GAME_BODY_PART_MANAGER_H

#include <mw/common.h>

class BaseObject;
class BodyPart;

class BodyPartManager {
public:
    void RemoveActiveBodyPart(int iLayer, int iIndex, bool bSetOverride, int iOverrideData);   // 0x00472ea0
    void SetBodyPartForItem(BaseObject* pItem, int iIndex, BodyPart* pBodyPart, bool bFirstPerson);   // 0x00473cb0
    void SetBodyPartByIdForItem(BaseObject* pItem, int iIndex, const char* pcBodyPartID, bool bFirstPerson);
};

#endif // GAME_BODY_PART_MANAGER_H
