// The enchantment and body part slots of a record, which hold ids until
// ResolveInternalIDs replaces them with the objects. Inlined into each class
// that has them. Working names.
#ifndef GAME_RECORD_LINKS_H
#define GAME_RECORD_LINKS_H

#include <stdlib.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/magic.h>
#include <game/string_buffer.h>
#include <game/wearable_part.h>

// The caller has already checked that there is an id.
inline void ResolveEnchantmentSlot(Enchantment*& pSlot, NonDynamicData* pData, const char* pcMissingFormat) {
    char* pcID = g_kThreadSafeStringBuffer.Get();
    strcpy(pcID, (const char*)pSlot);
    free(pSlot);
    pSlot = (Enchantment*)pData->ResolveObject(pcID);
    if (pSlot) {
        pSlot->VirtualSlot128();
    } else {
        ReportWarning(pcMissingFormat, pcID);
        pSlot = 0;
    }
}

// Drops an enchantment whose cast type does not suit the object.
inline void CheckEnchantmentSlot(Enchantment*& pSlot, PhysicalObject* pObject) {
    if (pSlot && !pSlot->CanEnchant(pObject)) {
        ReportWarning("Enchanting '%s' has invalid cast type for object '%s'.", pSlot->GetObjectID(), pObject->PhysicalObject::GetObjectID());
        pSlot = 0;
    }
}

inline void ResolvePartSlot(BodyPart*& pSlot, NonDynamicData* pData) {
    char* pcID = (char*)pSlot;
    if (pcID) {
        pSlot = (BodyPart*)pData->ResolveObject(pcID);
        free(pcID);
    }
}

inline void ResolveWearableParts(WearablePart* pParts, NonDynamicData* pData) {
    for (int i = 0; i < 7; i++) {
        if (pParts[i].m_cPart != -1) {
            ResolvePartSlot(pParts[i].m_pMale, pData);
            ResolvePartSlot(pParts[i].m_pFemale, pData);
        }
    }
}

// A copy's enchantment slot: an owned id until resolved, then shared.
inline void CopyEnchantmentSlot(Enchantment*& pSlot, BaseObject* pTo, BaseObject* pFrom) {
    if (!pTo->GetSharedStrings()) {
        if (pSlot) {
            free(pSlot);
            pSlot = 0;
        }
        if (pFrom->GetEnchantment()) {
            char* pcBuffer = g_kThreadSafeStringBuffer.Get();
            strcpy(pcBuffer, (const char*)pFrom->GetEnchantment());
            pSlot = (Enchantment*)malloc(strlen(pcBuffer) + 1);
            strcpy((char*)pSlot, pcBuffer);
        }
    } else {
        pSlot = pFrom->GetEnchantment();
    }
}

// The wearable records' Copy (armor and clothing).
inline void FreeWearableParts(WearablePart* pParts) {
    for (int i = 0; i < 7; i++) {
        if (pParts[i].m_pMale) free(pParts[i].m_pMale);
        pParts[i].m_pMale = 0;
        if (pParts[i].m_pFemale) free(pParts[i].m_pFemale);
        pParts[i].m_pFemale = 0;
    }
}

inline void DuplicatePartSlot(BodyPart*& pSlot, const char* pcID) {
    if (pcID) {
        char* pcCopy = (char*)malloc(strlen(pcID) + 1);
        strcpy(pcCopy, pcID);
        pSlot = (BodyPart*)pcCopy;
    } else {
        pSlot = 0;
    }
}

#endif // GAME_RECORD_LINKS_H
