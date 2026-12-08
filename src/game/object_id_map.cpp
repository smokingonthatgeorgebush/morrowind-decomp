// ObjectIdMap's virtuals.
#include <string.h>
#include <game/object_id_map.h>

unsigned int ObjectIdMap::KeyToHashIndex(const char* pcKey) {
    unsigned int uiHash = 0;
    while (*pcKey) {
        char c = *pcKey++;
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        uiHash = (uiHash << 5) + uiHash + c;
    }
    return uiHash % m_uiHashSize;
}

bool ObjectIdMap::IsKeysEqual(const char* pcKey1, const char* pcKey2) {
    return !_stricmp(pcKey1, pcKey2);
}

void ObjectIdMap::SetValue(Item* pkItem, const char* pcKey, BaseObject* pObject) {
    pkItem->m_key = new char[strlen(pcKey) + 1];
    strcpy((char*)pkItem->m_key, pcKey);
    pkItem->m_val = pObject;
}
