// TES3::NonDynamicData: the loaded game data, and looking records up in it.
#include <string.h>
#include <game/birthsign.h>
#include <game/cell.h>
#include <game/class.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/dialogue.h>
#include <game/faction.h>
#include <game/global_variable.h>
#include <game/misc_item.h>
#include <game/race.h>
#include <game/reference.h>
#include <game/region.h>
#include <game/script.h>
#include <game/sound.h>
#include <game/static.h>
#include <game/stl_list.h>
#include <game/tes3_file.h>

void NonDynamicData::DeleteObject(Object* pObject) {
    if (pObject) {
        m_pAllObjectsById->Remove(pObject->GetObjectID());
        m_pObjects->Remove((Reference*)pObject);
        pObject->SetOwningCollection(0);
    }
}

BaseObject* NonDynamicData::ResolveObject(const char* pcID) {
    return m_pAllObjectsById->Find(pcID);
}

Skill* NonDynamicData::GetSkill(int iSkill) {
    if (iSkill < 0 || iSkill >= SKILL_COUNT) return 0;
    return &m_akSkills[iSkill];
}

MagicEffect* NonDynamicData::GetMagicEffect(int iEffectID) {
    if (iEffectID < 0 || iEffectID >= 143) return 0;
    return &m_akMagicEffects[iEffectID];
}

// NOT MATCHING YET (0x004b9180): this and the id are in swapped registers
// (ebx/edi).
// Looks through every cell twice: first passing over deleted references.
Reference* NonDynamicData::ResolveReferenceBySourceID(unsigned int uiSourceID) {
    StlList::Node* p;
    for (p = m_pCells->GetHead(); p; p = m_pCells->GetNextNode(p)) {
        Reference* pReference = ((Cell*)p->m_pData)->GetReferenceBySourceID(uiSourceID, true);
        if (pReference) return pReference;
    }
    for (p = m_pCells->GetHead(); p; p = m_pCells->GetNextNode(p)) {
        Reference* pReference = ((Cell*)p->m_pData)->GetReferenceBySourceID(uiSourceID, false);
        if (pReference) return pReference;
    }
    return 0;
}

Race* NonDynamicData::FindRace(const char* pcID) {
    for (IteratedList::Node* p = m_pRaces->GetFirst(); p; p = m_pRaces->GetNext()) {
        Race* pRace = (Race*)p->m_pData;
        if (!_stricmp(pRace->m_szID, pcID)) return pRace;
    }
    return 0;
}

Region* NonDynamicData::GetRegionById(const char* pcID) {
    for (IteratedList::Node* p = m_pRegions->GetFirst(); p; p = m_pRegions->GetNext()) {
        Region* pRegion = (Region*)p->m_pData;
        if (!_stricmp(pRegion->GetObjectID(), pcID)) return pRegion;
    }
    return 0;
}

Birthsign* NonDynamicData::FindBirthsign(const char* pcID) {
    for (IteratedList::Node* p = m_pBirthsigns->GetFirst(); p; p = m_pBirthsigns->GetNext()) {
        Birthsign* pBirthsign = (Birthsign*)p->m_pData;
        if (!_stricmp(pBirthsign->GetObjectID(), pcID)) return pBirthsign;
    }
    return 0;
}

Class* NonDynamicData::FindClass(const char* pcID) {
    for (IteratedList::Node* p = m_pClasses->GetFirst(); p; p = m_pClasses->GetNext()) {
        Class* pClass = (Class*)p->m_pData;
        if (!_stricmp(pClass->m_szID, pcID)) return pClass;
    }
    return 0;
}

Script* NonDynamicData::FindScriptByName(const char* pcID) {
    for (IteratedList::Node* p = m_pScripts->GetFirst(); p; p = m_pScripts->GetNext()) {
        Script* pScript = (Script*)p->m_pData;
        if (!_stricmp(pScript->GetObjectID(), pcID)) return pScript;
    }
    return 0;
}

Faction* NonDynamicData::FindFaction(const char* pcID) {
    for (IteratedList::Node* p = m_pFactions->GetFirst(); p; p = m_pFactions->GetNext()) {
        Faction* pFaction = (Faction*)p->m_pData;
        if (!_stricmp(pFaction->m_acObjectID, pcID)) return pFaction;
    }
    return 0;
}

// The sound list is shared with the sound thread.
Sound* NonDynamicData::FindSound(const char* pcID) {
    m_kSoundsCriticalSection.Enter("GetSound");
    for (IteratedList::Node* p = m_pSounds->GetFirst(); p; p = m_pSounds->GetNext()) {
        Sound* pSound = (Sound*)p->m_pData;
        if (!_stricmp(pSound->m_szID, pcID)) {
            m_kSoundsCriticalSection.Leave();
            return pSound;
        }
    }
    m_kSoundsCriticalSection.Leave();
    return 0;
}

GlobalVariable* NonDynamicData::FindGlobalVariable(const char* pcID) {
    for (IteratedList::Node* p = m_pGlobals->GetFirst(); p; p = m_pGlobals->GetNext()) {
        GlobalVariable* pGlobal = (GlobalVariable*)p->m_pData;
        if (!_stricmp(pGlobal->GetObjectID(), pcID)) return pGlobal;
    }
    return 0;
}

Dialogue* NonDynamicData::FindDialogue(const char* pcID) {
    return (Dialogue*)m_pAllDialoguesById->Find(pcID);
}

void NonDynamicData::AddDialogue(Dialogue* pDialogue) {
    if (pDialogue && !m_pAllDialoguesById->Find(pDialogue->GetTopicName())) {
        m_pAllDialoguesById->Add(pDialogue->GetTopicName(), pDialogue);
        m_pDialogues->AddTail(pDialogue);
    }
}

Cell* NonDynamicData::GetCellByIndex(unsigned int uiIndex) {
    if (m_pCells->GetCount() < uiIndex) {
        ReportWarning("DataHandler: internal error");
        return 0;
    }
    StlList::Node* p = m_pCells->GetHead();
    for (unsigned int i = 0; i < uiIndex; i++) p = m_pCells->GetNextNode(p);
    if (!p) return 0;
    return (Cell*)p->m_pData;
}

void NonDynamicData::ShowLocationOnMap(const char* pcName) {
    unsigned int uiCount = m_pCells->GetCount();
    for (unsigned int i = 0; i < uiCount; i++) {
        Cell* pCell = GetCellByIndex(i);
        if (!pCell->IsInterior() && !_strnicmp(pCell->GetNameOrEmpty(), pcName, strlen(pcName))) {
            DrawCellMapMarker(pCell, 0);
        }
    }
}

Cell* NonDynamicData::GetCellByName(const char* pcName) {
    for (StlList::Node* p = m_pCells->GetHead(); p; p = m_pCells->GetNextNode(p)) {
        Cell* pCell = (Cell*)p->m_pData;
        if (!_stricmp(pCell->GetObjectID(), pcName)) return pCell;
    }
    return 0;
}

Cell* NonDynamicData::GetCellByGrid(int iX, int iY) {
    StlList::Node* p;
    for (p = m_pCells->GetHead(); p; p = m_pCells->GetNextNode(p)) {
        Cell* pCell = (Cell*)p->m_pData;
        if (!pCell->IsInterior() && pCell->GetExteriorGridX() == iX && pCell->GetExteriorGridY() == iY) break;
    }
    if (p && p->m_pData) return (Cell*)p->m_pData;
    return 0;
}

void NonDynamicData::DeleteAllCellMapImages() {
    for (StlList::Node* p = m_pCells->GetHead(); p; p = m_pCells->GetNextNode(p)) ((Cell*)p->m_pData)->DeleteMapImage(0);
}

TES3File* NonDynamicData::GetGameFile(const char* pcName) {
    StlList::Node* p = m_pGameFiles->GetHead();
    if (pcName) {
        for (; p; p = m_pGameFiles->GetNextNode(p)) {
            TES3File* pFile = (TES3File*)p->m_pData;
            if (!_stricmp(pcName, pFile->m_szFileName)) return pFile;
        }
    }
    return 0;
}

// iSex 0 is the male base animation, 1 the female one; iFirstPerson 1 picks
// the ".1st" file.
const char* NonDynamicData::GetBaseAnimationFile(int iSex, int iFirstPerson) {
    switch (iSex) {
    case 0:
        return iFirstPerson == 1 ? "base_anim.1st.nif" : "base_anim.nif";
    case 1:
        if (iFirstPerson == 1) return "base_anim_female.1st.nif";
        return "base_anim_female.nif";
    }
    return 0;
}

bool __stdcall IsSourcelessObject(BaseObject* pObject) {
    if (pObject == g_pDoorMarker) return true;
    if (pObject == g_pPrisonMarker) return true;
    if (pObject == g_pTempleMarker) return true;
    if (pObject == g_pDivineMarker) return true;
    if (pObject == g_pNorthMarker) return true;
    if (pObject == g_pTravelMarker) return true;
    if (pObject == g_pVFXDefaultCast) return true;
    if (pObject == g_pVFXDefaultBolt) return true;
    if (pObject == g_pVFXDefaultHit) return true;
    if (pObject == g_pVFXDefaultArea) return true;
    if (pObject == (BaseObject*)g_pLootBag) return true;
    int i;
    for (i = 0; i < 5; i++) {
        if (pObject == g_akGoldData[i].m_pObject) return true;
    }
    for (i = 0; i < 6; i++) {
        if (pObject == g_akSoulGemData[i].m_pObject) return true;
    }
    return false;
}
