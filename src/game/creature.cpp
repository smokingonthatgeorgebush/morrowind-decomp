// TES3::Creature: the base creature record.
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <game/cell.h>
#include <game/creature.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/debug.h>
#include <game/record_script.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/spell_list.h>
#include <game/tes3_file.h>
#include <game/util.h>

Creature::Creature() {
    PhysicalObject::SetID(0);
    m_pcModel = 0;
    m_pcName = 0;
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pScript = 0;
    m_kData.m_iType = 0;
    m_kData.m_iLevel = 1;
    m_kData.m_iHealth = 50;
    m_kData.m_iMagicka = 50;
    m_kData.m_iFatigue = 50;
    m_kData.m_iSoul = 50;
    m_kData.m_aiSkills[0] = 50;
    m_kData.m_aiSkills[1] = 50;
    m_kData.m_aiSkills[2] = 50;
    for (int i = 0; i < 8; i++) m_kData.m_aiAttributes[i] = 50;
    for (int j = 0; j < 3; j++) {
        m_kData.m_aiAttacks[j][0] = 1;
        m_kData.m_aiAttacks[j][1] = 5;
    }
    m_kData.m_iBarterGold = 0;
    m_uiActorFlags |= 0x40;
    m_pSpellList = new SpellList;
    m_pAIConfig = new AIConfig;
    memset(m_pAIConfig, 0, sizeof(AIConfig));
    m_pAIConfig->m_ucFight = 90;
    m_pAIConfig->m_ucFlee = 20;
    m_pAIConfig->m_sHello = 0;
    m_pAIConfig->m_ucAlarm = 0;
    g_pcAnimGroupListName = "Monster aiPacks List";
    m_pAIPackageList = new IteratedList;
    SetSharedStrings(true);
    m_pSoundGen = 0;
    m_kObjectType.m_iType = 'AERC';
}

Creature::~Creature() {
    delete m_pSpellList;
    if (m_pAIConfig->m_pTravelDestinations) {
        if (GetSharedStrings()) {
            FreeTravelDestinations(m_pAIConfig->m_pTravelDestinations, false);
        } else {
            FreeTravelDestinations(m_pAIConfig->m_pTravelDestinations, true);
        }
        delete m_pAIConfig->m_pTravelDestinations;
        m_pAIConfig->m_pTravelDestinations = 0;
    }
    delete m_pAIConfig;
    if (GetCloneShared()) FreeAIPackageList(m_pAIPackageList, GetSharedStrings());
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    if (!GetSharedStrings()) {
        free(m_pScript);
        free(m_pSoundGen);
    }
}

bool Creature::IsFlyingNonBiped() {
    if ((m_uiActorFlags & 0x20) && !(m_uiActorFlags & 1)) return true;
    return false;
}

// NOT MATCHING YET (0x0049c3f0): 10 bytes short; all that is left is that the
// original loads the marker again for the orientation and copies that through a
// pointer. Copying it with memcpy or as a Vector3 gives the pointer but not the
// second load; getters, a struct for the pair and constructors give neither.
bool Creature::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    if (m_pSoundGen) pFile->WriteChunkData('MANC', m_pSoundGen->GetObjectID(), lstrlenA(m_pSoundGen->GetObjectID()) + 1);
    if (strlen(GetName())) pFile->WriteChunkData('MANF', GetName(), lstrlenA(GetName()) + 1);
    if (m_pScript) pFile->WriteChunkData('IRCS', m_pScript->GetObjectID(), lstrlenA(m_pScript->GetObjectID()) + 1);
    pFile->WriteChunkData('TDPN', &m_kData, sizeof(m_kData));
    pFile->WriteChunkData('GALF', &m_uiActorFlags, 4);
    pFile->WriteChunkData('XDNI', &m_iCloneCount, 4);
    if (GetScale() != 1.0f) {
        float fScale = GetScale();
        pFile->WriteChunkData('LCSX', &fScale, 4);
    }
    m_kInventory.Save(pFile, 0);
    m_pSpellList->Save(pFile);
    AIDataSubrecord kAI;
    kAI.m_ucAlarm = m_pAIConfig->m_ucAlarm;
    kAI.m_ucFight = m_pAIConfig->m_ucFight;
    kAI.m_ucFlee = m_pAIConfig->m_ucFlee;
    kAI.m_sHello = m_pAIConfig->m_sHello;
    kAI.m_uiMerchantFlags = m_pAIConfig->m_uiMerchantFlags;
    pFile->WriteChunkData('TDIA', &kAI, sizeof(kAI));
    if (m_pAIConfig->m_pTravelDestinations) {
        for (IteratedList::Node* pNode = m_pAIConfig->m_pTravelDestinations->GetFirst(); pNode;
             pNode = m_pAIConfig->m_pTravelDestinations->GetNext()) {
            TravelDestination* pDestination = (TravelDestination*)pNode->m_pData;
            if (pDestination->m_pMarker) {
                NiPoint3 akPlacement[2];
                akPlacement[0] = pDestination->m_pMarker->m_kPosition;
                akPlacement[1] = pDestination->m_pMarker->m_kOrientation;
                pFile->WriteChunkData('TDOD', akPlacement, sizeof(akPlacement));
                if (pDestination->m_pCell && pDestination->m_pCell->IsInterior()) {
                    pFile->WriteChunkData('MAND', pDestination->m_pCell->GetObjectID(),
                        strlen(pDestination->m_pCell->GetObjectID()) + 1);
                }
            }
        }
    }
    SaveAIPackages(m_pAIPackageList, pFile);
    pFile->EndRecord();
    return true;
}

void Creature::ResolveInternalIDs(NonDynamicData* pData) {
    m_pSpellList->ResolveIDs(pData, (int)this);
    ResolvePackages(m_pAIPackageList);
    if (m_pAIConfig->m_pTravelDestinations) {
        for (IteratedList::Node* pNode = m_pAIConfig->m_pTravelDestinations->GetFirst(); pNode;
             pNode = m_pAIConfig->m_pTravelDestinations->GetNext()) {
            TravelDestination* pDestination = (TravelDestination*)pNode->m_pData;
            if (pDestination) {
                if (pDestination->m_pcCellName) {
                    pDestination->m_pCell = pData->GetCellByName(pDestination->m_pcCellName);
                    free(pDestination->m_pcCellName);
                    pDestination->m_pcCellName = 0;
                }
                if (!pDestination->m_pCell) {
                    pDestination->m_pCell = pData->GetCellByGrid(
                        FloatToInt(pDestination->m_pMarker->m_kPosition.x) >> 13,
                        FloatToInt(pDestination->m_pMarker->m_kPosition.y) >> 13);
                }
                if (pDestination->m_pCell) pData->AddReferenceToCell(pDestination->m_pCell, pDestination->m_pMarker);
            }
        }
    }
    ResolveScriptSlot((char*&)m_pScript, this);
    const char* pcSoundGen = (const char*)m_pSoundGen;
    if (pcSoundGen) {
        m_pSoundGen = (Creature*)g_pDataHandler->m_pNonDynamicData->ResolveObject(pcSoundGen);
        if (!m_pSoundGen) ReportWarning("Unable to find sound gen creature '%s' on object '%s'.", pcSoundGen, GetObjectID());
        free((void*)pcSoundGen);
    }
    SetSharedStrings(true);
}

// NOT MATCHING YET (0x0049d190): the original loads the sound generator
// between the flag test and its branch; ours loads it before or after.
Creature* Creature::GetSoundGenCreature() {
    return (GetSharedStrings() && m_pSoundGen) ? m_pSoundGen : this;
}

static inline void DuplicateID(char*& pcSlot, const char* pcID) {
    if (pcID && strlen(pcID)) {
        char* pcCopy = (char*)malloc(strlen(pcID) + 1);
        strcpy(pcCopy, pcID);
        pcSlot = pcCopy;
    } else {
        pcSlot = 0;
    }
}

// NOT MATCHING YET (0x0049d1b0): only the two inlined GetSoundGenCreature
// loads are placed differently (see 0x0049d190).
void Creature::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'AERC') {
        Creature* p = (Creature*)pFrom;
        PhysicalObject::SetID(pFrom->GetObjectID());
        SetName(pFrom->GetName());
        if (!GetSharedStrings()) {
            free(m_pScript);
            free(m_pSoundGen);
        }
        if (!pFrom->GetSharedStrings()) {
            DuplicateID((char*&)m_pScript, (const char*)pFrom->GetScript());
            DuplicateID((char*&)m_pSoundGen, (const char*)p->GetSoundGenCreature());
        } else {
            m_pScript = pFrom->GetScript();
            m_pSoundGen = p->GetSoundGenCreature();
        }
        ReleaseModelAnimation();
        SetModelPath(pFrom->GetModelPath());
        m_kData = p->m_kData;
        m_uiActorFlags = p->m_uiActorFlags;
        m_kInventory.CopyFrom(&p->m_kInventory);
        m_pSpellList->CopyFrom(p->m_pSpellList);
        CopyAIConfig(this, m_pAIConfig, (AIConfig*)pFrom->GetAIConfig());
        IteratedList* pList = (IteratedList*)pFrom->GetAIConfigsList();
        if (!(char)iUnused) {
            FreeAIPackageList(m_pAIPackageList, GetSharedStrings());
            m_pAIPackageList = CloneAIPackageList(pList, pFrom->GetSharedStrings());
        } else {
            delete m_pAIPackageList;
            m_pAIPackageList = pList;
        }
        SetScale(pFrom->GetScale(), true);
        SetSharedStrings(pFrom->GetSharedStrings());
        SetFlag400((pFrom->m_uiObjectFlags >> 10) & 1);
    }
}

CreatureInstance::CreatureInstance() {
    m_pAIData = 0;
    m_pCreature = 0;
    m_kObjectType.m_iType = 'AERC';
    m_sp74 = 0;
    m_sp7C = 0;
    m_sp84 = 0;
    m_iUnknown70 = 0;
    m_iUnknown78 = 0;
    m_iUnknown80 = 0;
}

CreatureInstance::CreatureInstance(Creature* pCreature, Reference* pReference) {
    m_pAIData = 0;
    m_pCreature = pCreature;
    m_kObjectType.m_iType = 'AERC';
    m_sp74 = 0;
    m_sp7C = 0;
    m_sp84 = 0;
    m_iUnknown70 = 0;
    m_iUnknown78 = 0;
    m_iUnknown80 = 0;
    CopyFromBaseActor(m_pCreature, 0);
    m_pReferenceToThis = pReference;
    if (pReference) {
        m_kInventory.ResolveLeveledLists((MobileActor*)pReference->GetAttachedMobileObject());
    } else {
        m_kInventory.ResolveLeveledLists(0);
    }
    ReevaluateEquipment();
}

CreatureInstance::~CreatureInstance() {
    m_sp7C = 0;
    m_sp84 = 0;
    SetAIData(0, 0);
}

void CreatureInstance::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'AERC' || pFrom->m_kObjectType.Get() == 'CERC') {
        CreatureInstance* p = (CreatureInstance*)pFrom;
        if (!p->GetCloneShared()) {
            ReportWarning("Copying ClonedCreature %s. Save game may contain invalid data.", PhysicalObject::GetObjectID());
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

NiNode* CreatureInstance::CloneNewModelWithBodyParts(Reference* pReference) {
    NiNode* pNode = PhysicalObject::CloneModelForReference(pReference, 0);
    DetachBoundingBox(pNode, false);
    return pNode;
}
