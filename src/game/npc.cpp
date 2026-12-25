// TES3::NPC: the base NPC record.
#include <stdlib.h>
#include <string.h>
#include <game/body_part.h>
#include <game/data_handler.h>
#include <game/util.h>
#include <game/faction.h>
#include <game/class.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/race.h>
#include <game/record_script.h>
#include <game/reference.h>
#include <game/spell_list.h>
#include <game/world_controller.h>
#include <game/debug.h>

bool NPC::IsGuard() {
    if (!g_pGuardClass) g_pGuardClass = g_pDataHandler->m_pNonDynamicData->FindClass("guard");
    return GetClass() == g_pGuardClass ? true : false;
}

// Returns the change that took effect: the disposition the player sees stays
// from 0 to 100, and the stored one is moved back by whatever goes beyond.
int NPC::ModDisposition(int iDelta) {   // 0x004d5d20
    if ((CalculateDisposition(false) >= 100 && iDelta > 1) || (CalculateDisposition(false) <= 0 && iDelta < 1)) return 0;
    CalculateDisposition(false);   // the result is not used
    int iRaw = GetDispositionRaw();
    SetDispositionRaw(iRaw + iDelta);
    int iChange;
    if (CalculateDisposition(false) > 100) {
        iRaw = GetDispositionRaw();
        iChange = CalculateDisposition(false) - 100;
        SetDispositionRaw(iRaw - iChange);
        iChange = iDelta - iChange;
    } else if (CalculateDisposition(false) < 0) {
        iRaw = GetDispositionRaw();
        iChange = abs(CalculateDisposition(false));
        SetDispositionRaw(iRaw + iChange);
        iChange += iDelta;
    } else {
        iChange = iDelta;
    }
    return iChange;
}

static inline bool GetWerewolf(MobilePlayer* pPlayer) { return (pPlayer->m_uiActorFlags >> 10) & 1; }
static inline bool IsBeastRace(Race* pRace) { return (pRace->m_uiFlags >> 1) & 1; }

// The player's first-person skeleton (or the werewolf's), the record's own
// model, or the base animation file for the race and sex.
const char* NPC::GetModelPath() {
    if (!_stricmp(PhysicalObject::GetObjectID(), "Player1stPerson")) {
        if (g_pWorldController && g_pWorldController->GetMobilePlayer()
            && GetWerewolf(g_pWorldController->GetMobilePlayer())) return "Wolf\\Skin.1st.nif";
        if (m_uiActorFlags & 1) return "base_anim_female.1st.nif";
        return "base_anim.1st.nif";
    }
    if (m_pcModel && strlen(m_pcModel)) return m_pcModel;
    if (m_pRace && IsBeastRace(m_pRace)) return "base_animKnA.nif";
    NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
    const char* pcPath = pData->GetBaseAnimationFile(IsFemale(), 0);
    return (pcPath && strlen(pcPath)) ? pcPath : "man_size_test.nif";
}

// An unknown race or class falls back to the first one loaded.
// The data pointer is held in a local for each lookup; reading it through
// g_pDataHandler in the call expression orders the loads differently.
void NPC::ResolveLinkedObjects() {
    NonDynamicData* pRaces = g_pDataHandler->m_pNonDynamicData;
    m_pRace = pRaces->FindRace(m_pLinkedObjectIDs->m_pcRaceID);
    if (!m_pRace) m_pRace = (Race*)g_pDataHandler->m_pNonDynamicData->m_pRaces->GetFirst()->m_pData;
    NonDynamicData* pClasses = g_pDataHandler->m_pNonDynamicData;
    m_pClass = pClasses->FindClass(m_pLinkedObjectIDs->m_pcClassID);
    if (!m_pClass) m_pClass = (Class*)g_pDataHandler->m_pNonDynamicData->m_pClasses->GetFirst()->m_pData;
    NonDynamicData* pFactions = g_pDataHandler->m_pNonDynamicData;
    m_pFaction = pFactions->FindFaction(m_pLinkedObjectIDs->m_pcFactionID);
    NonDynamicData* pHeads = g_pDataHandler->m_pNonDynamicData;
    m_pHead = (BodyPart*)pHeads->ResolveObject(m_pLinkedObjectIDs->m_pcHeadID);
    NonDynamicData* pHairs = g_pDataHandler->m_pNonDynamicData;
    m_pHair = (BodyPart*)pHairs->ResolveObject(m_pLinkedObjectIDs->m_pcHairID);
}

// The values from the level to the barter gold, assigned as one block.
struct NPCStatBlock {
    int m_ai[13];
};

void NPC::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == '_CPN') {
        NPC* p = (NPC*)pFrom;
        if (_stricmp(GetObjectID(), pFrom->GetObjectID())) PhysicalObject::SetID(pFrom->GetObjectID());
        ReleaseModelAnimation();
        const char* pcModel = pFrom->GetModelPath();
        NonDynamicData* pData;
        if (_stricmp(pcModel, "man_size_test.nif")
            && (pData = g_pDataHandler->m_pNonDynamicData, pcModel != pData->GetBaseAnimationFile(pFrom->IsFemale(), 0))) {
            SetModelPath(pcModel);
        } else {
            SetModelPath(0);
        }
        SetName(pFrom->GetName());
        CopyScriptSlot((char*&)m_pScript, this, pFrom);
        if (!pFrom->GetSharedStrings()) {
            if (GetSharedStrings()) {
                m_pLinkedObjectIDs = new NPCLinkedObjectIDs;
                m_pLinkedObjectIDs->m_pcRaceID = (char*)calloc(5, 32);
                m_pLinkedObjectIDs->m_pcClassID = m_pLinkedObjectIDs->m_pcRaceID + 32;
                m_pLinkedObjectIDs->m_pcFactionID = m_pLinkedObjectIDs->m_pcRaceID + 64;
                m_pLinkedObjectIDs->m_pcHeadID = m_pLinkedObjectIDs->m_pcRaceID + 96;
                m_pLinkedObjectIDs->m_pcHairID = m_pLinkedObjectIDs->m_pcRaceID + 128;
            }
            strcpy((char*)m_pLinkedObjectIDs->m_pcRaceID, pFrom->GetRaceID());
            strcpy((char*)m_pLinkedObjectIDs->m_pcClassID, pFrom->GetClassID());
            strcpy((char*)m_pLinkedObjectIDs->m_pcFactionID, pFrom->GetFactionID());
            const char* pcHead = p->m_pLinkedObjectIDs ? p->m_pLinkedObjectIDs->m_pcHeadID : 0;
            if (!pcHead) pcHead = p->m_pHead ? p->m_pHead->GetObjectID() : "";
            strcpy((char*)m_pLinkedObjectIDs->m_pcHeadID, pcHead);
            const char* pcHair = p->m_pLinkedObjectIDs ? p->m_pLinkedObjectIDs->m_pcHairID : 0;
            if (!pcHair) pcHair = p->m_pHair ? p->m_pHair->GetObjectID() : "";
            strcpy((char*)m_pLinkedObjectIDs->m_pcHairID, pcHair);
        }
        *(NPCStatBlock*)&m_sLevel = *(NPCStatBlock*)&p->m_sLevel;
        m_uiActorFlags = p->m_uiActorFlags;
        m_pRace = pFrom->GetRace();
        m_pClass = pFrom->GetClass();
        m_pFaction = pFrom->GetFaction();
        m_pHead = p->m_pHead;
        m_pHair = p->m_pHair;
        m_kInventory.CopyFrom(&p->m_kInventory);
        m_kSpellList.CopyFrom(&p->m_kSpellList);
        CopyAIConfig(this, (AIConfig*)GetAIConfig(), (AIConfig*)pFrom->GetAIConfig());
        IteratedList* pList = (IteratedList*)pFrom->GetAIConfigsList();
        if (!(char)iUnused) {
            FreeAIPackageList((IteratedList*)m_pAIPackageList, GetSharedStrings());
            m_pAIPackageList = CloneAIPackageList(pList, pFrom->GetSharedStrings());
        } else {
            delete (IteratedList*)m_pAIPackageList;
            m_pAIPackageList = pList;
        }
        SetSharedStrings(pFrom->GetSharedStrings());
        SetFlag400((pFrom->m_uiObjectFlags >> 10) & 1);
    }
}

void NPC::ResolveInternalIDs(NonDynamicData* pData) {
    if (GetSharedStrings()) return;
    m_kSpellList.ResolveIDs(pData, (int)this);
    ResolveLinkedObjects();
    // A player record with its own stats keeps them and its AI untouched.
    if (!((m_sHealth || m_sMagicka || m_sFatigue) && !_stricmp("Player", PhysicalObject::GetObjectID()))) {
        ResolvePackages((IteratedList*)m_pAIPackageList);
        if (((AIConfig*)GetAIConfig())->m_pTravelDestinations) {
            for (IteratedList::Node* pNode = ((AIConfig*)GetAIConfig())->m_pTravelDestinations->GetFirst();
                 GetAIConfig(), pNode;
                 pNode = ((AIConfig*)GetAIConfig())->m_pTravelDestinations->GetNext()) {
                TravelDestination* pDestination = (TravelDestination*)pNode->m_pData;
                if (!ResolveTravelDestination(pDestination)) {
                    operator delete(pDestination);
                    ((AIConfig*)GetAIConfig())->m_pTravelDestinations->RemoveNode(pNode);
                }
            }
        }
        if (GetAutoCalc()) AutoCalculate();
    }
    if (m_pLinkedObjectIDs) {
        free((void*)m_pLinkedObjectIDs->m_pcRaceID);
        m_pLinkedObjectIDs->m_pcRaceID = 0;
        m_pLinkedObjectIDs->m_pcClassID = 0;
        m_pLinkedObjectIDs->m_pcFactionID = 0;
        m_pLinkedObjectIDs->m_pcHeadID = 0;
        m_pLinkedObjectIDs->m_pcHairID = 0;
        delete m_pLinkedObjectIDs;
        m_pLinkedObjectIDs = 0;
    }
    ResolveScriptSlot((char*&)m_pScript, this);
    // Hand-built NPCs lose the spells their race already grants.
    if (!GetAutoCalc()) {
        IteratedList::Node* pNode = m_kSpellList.m_kList.GetFirst();
        while (pNode) {
            IteratedList::Node* pCurrent = pNode;
            Spell* pSpell = (Spell*)pNode->m_pData;
            pNode = pNode->m_pNext;
            if (pSpell && m_pRace && m_pRace->m_pAbilities->ContainsObject(pSpell)) m_kSpellList.m_kList.RemoveNode(pCurrent);
        }
    }
    SetSharedStrings(true);
}

const char* NPC::GetHeadID() {
    const char* pcID = m_pLinkedObjectIDs ? m_pLinkedObjectIDs->m_pcHeadID : 0;
    if (pcID) return pcID;
    if (m_pHead) return m_pHead->GetObjectID();
    return "";
}

const char* NPC::GetHairID() {
    const char* pcID = m_pLinkedObjectIDs ? m_pLinkedObjectIDs->m_pcHairID : 0;
    if (pcID) return pcID;
    if (m_pHair) return m_pHair->GetObjectID();
    return "";
}

const char* NPC::GetRaceID() {
    const char* pcID = m_pLinkedObjectIDs ? m_pLinkedObjectIDs->m_pcRaceID : 0;
    if (pcID) return pcID;
    if (m_pRace) return m_pRace->m_szID;
    return "";
}

const char* NPC::GetClassID() {
    const char* pcID = m_pLinkedObjectIDs ? m_pLinkedObjectIDs->m_pcClassID : 0;
    if (pcID) return pcID;
    if (m_pClass) return m_pClass->m_szID;
    return "";
}

const char* NPC::GetFactionID() {
    const char* pcID = m_pLinkedObjectIDs ? m_pLinkedObjectIDs->m_pcFactionID : 0;
    if (pcID) return pcID;
    if (m_pFaction) return m_pFaction->m_acObjectID;
    return "";
}

void NPC::FreeAIPackages() {
    FreeAIPackageList((IteratedList*)m_pAIPackageList, GetSharedStrings());
    m_pAIPackageList = 0;
}

void NPC::AddSpell(Spell* pSpell) {
    if (m_kSpellList.AddByObject(pSpell)) SetObjectModified(true);
}

// A new race drops the record's own model.
void NPC::SetRaceID(const char* pcID) {
    if (m_pLinkedObjectIDs && m_pLinkedObjectIDs->m_pcRaceID) {
        strcpy((char*)m_pLinkedObjectIDs->m_pcRaceID, pcID);
        ResolveLinkedObjects();
    } else {
        NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
        m_pRace = pData->FindRace(pcID);
    }
    if (m_pRace) SetModelPath("");
}

void NPC::SetClassID(const char* pcID) {
    if (m_pLinkedObjectIDs && m_pLinkedObjectIDs->m_pcClassID) {
        strcpy((char*)m_pLinkedObjectIDs->m_pcClassID, pcID);
        ResolveLinkedObjects();
    } else {
        NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
        m_pClass = pData->FindClass(pcID);
    }
}

void NPC::SetHeadID(const char* pcID) {
    if (m_pLinkedObjectIDs && m_pLinkedObjectIDs->m_pcHeadID) strcpy((char*)m_pLinkedObjectIDs->m_pcHeadID, pcID);
    m_pHead = (BodyPart*)g_pDataHandler->m_pNonDynamicData->ResolveObject(pcID);
}

void NPC::SetHairID(const char* pcID) {
    if (m_pLinkedObjectIDs && m_pLinkedObjectIDs->m_pcHairID) strcpy((char*)m_pLinkedObjectIDs->m_pcHairID, pcID);
    m_pHair = (BodyPart*)g_pDataHandler->m_pNonDynamicData->ResolveObject(pcID);
}

void NPC::ModReputation(int iDelta) {
    m_ucInitialReputation += iDelta;
}

void NPCInstance::SetDispositionRaw(int iDisposition) {
    m_sDisposition = ClampInt(iDisposition, -32768, 32767);
}

void NPCInstance::SetReputation(int iReputation) {
    m_ucReputation = ClampInt(iReputation, 0, 255);
}

void NPCInstance::ModReputation(int iDelta) {
    m_ucReputation = ClampInt(m_ucReputation + iDelta, 0, 255);
}

void NPCInstance::SetDurability(int iDurability) {
    m_pNPC->SetDurability(iDurability);
}

void NPCInstance::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == '_CPN' || pFrom->m_kObjectType.Get() == 'CCPN') {
        NPCInstance* p = (NPCInstance*)pFrom;
        if (!p->GetCloneShared()) {
            ReportWarning("Copying ClonedNPC %s. Save game may contain invalid data.", PhysicalObject::GetObjectID());
            m_kInventory.CopyFrom(&p->m_kInventory);
            m_iCloneCount = p->m_iCloneCount;
            m_uiActorFlags = p->m_uiActorFlags;
            PhysicalObject::SetID(pFrom->GetObjectID());
            m_pReferenceToThis = p->m_pReferenceToThis;
            UnequipAllItems(0);
            IteratedList::Node* pNode = p->m_kEquipment.GetFirst();
            if (pNode) {
                do {
                    EquipmentStack* pStack = (EquipmentStack*)pNode->m_pData;
                    if (pStack) {
                        EquipmentStack* pCopy = new EquipmentStack;
                        pCopy->m_pItemData = pStack->m_pItemData;
                        pCopy->m_pObject = pStack->m_pObject;
                        m_kEquipment.AddTail(pCopy);
                    }
                } while ((pNode = p->m_kEquipment.GetNext()) != 0);
            }
            SetSharedStrings(pFrom->GetSharedStrings());
            SetDeleted(pFrom->GetDeleted());
        }
    }
}

// Non-virtual twins of SetDispositionRaw and SetReputation.
void NPCInstance::SetDispositionClamped(int iDisposition) {
    m_sDisposition = ClampInt(iDisposition, -32768, 32767);
}

void NPCInstance::SetReputationClamped(int iReputation) {
    m_ucReputation = ClampInt(iReputation, 0, 255);
}

NPCInstance::NPCInstance() {
    m_pAIData = 0;
    m_pNPC = 0;
    m_sDisposition = 50;
    m_ucReputation = 50;
    m_kObjectType.m_iType = '_CPN';
}

NPCInstance::NPCInstance(NPC* pNPC, Reference* pReference) {
    m_pAIData = 0;
    m_pNPC = pNPC;
    m_kObjectType.m_iType = '_CPN';
    SetDispositionClamped((unsigned char)pNPC->m_cBaseDisposition);
    SetReputationClamped(pNPC->m_ucInitialReputation);
    CopyFromBaseActor(m_pNPC, 0);
    if (pReference) {
        m_kInventory.ResolveLeveledLists((MobileActor*)pReference->GetAttachedMobileObject());
    } else {
        m_kInventory.ResolveLeveledLists(0);
    }
    m_pReferenceToThis = pReference;
    ReevaluateEquipment();
}

NPCInstance::~NPCInstance() {
    SetAIData(0, 0);
}
