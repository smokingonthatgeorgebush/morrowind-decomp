// The script slot of a record: the script's id (owned by the record) until
// ResolveInternalIDs swaps in the Script and sets the shared-strings flag.
// Both helpers are inlined into every record class that has a script.
// Working names.
#ifndef GAME_RECORD_SCRIPT_H
#define GAME_RECORD_SCRIPT_H

#include <stdlib.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/object.h>

inline void ResolveScriptSlot(char*& pcSlot, BaseObject* pRecord) {
    const char* pcID = pcSlot;
    if (pcID) {
        pcSlot = (char*)g_pDataHandler->m_pNonDynamicData->FindScriptByName(pcID);
        if (!pcSlot) ReportWarning("Unable to find script '%s' on object '%s'.", pcID, pRecord->GetObjectID());
        free((void*)pcID);
    }
}

inline void CopyScriptSlot(char*& pcSlot, BaseObject* pTo, BaseObject* pFrom) {
    if (!pTo->GetSharedStrings()) free(pcSlot);
    if (!pFrom->GetSharedStrings()) {
        const char* pcID = (const char*)pFrom->GetScript();
        if (pcID && strlen(pcID)) {
            char* pcCopy = (char*)malloc(strlen(pcID) + 1);
            strcpy(pcCopy, pcID);
            pcSlot = pcCopy;
        } else {
            pcSlot = 0;
        }
    } else {
        pcSlot = (char*)pFrom->GetScript();
    }
}

#endif // GAME_RECORD_SCRIPT_H
