// A compiled script holds the names of the objects it uses. Before it first runs, each name is replaced
// by a pointer to the object, in the same bytes.
#include <ctype.h>
#include <string.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/global_variable.h>
#include <game/mobile.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/script_opcodes.h>
#include <game/string_buffer.h>
#include <game/world_controller.h>

extern char g_acScriptParamText[0x200];      // 0x007ce6f8: the text operand
extern int g_iScriptParamTextLength;         // 0x007cebb8
extern int g_iScriptParamSecondLength;       // 0x007cebbc

void ReportScriptError(Script* pScript, const char* pcFormat, ...);   // 0x004fd9c0

// Writes a pointer over the name at an offset in the machine code.
static inline void StorePointer(Script* pScript, int iOffset, int iLength, void* p) {
    memset(pScript->m_pucMachineCode + iOffset, '@', iLength);
    *(void**)(pScript->m_pucMachineCode + iOffset) = p;
}

// The reference that the text operand names.
static inline Reference* FindNamedReference() {
    if (!_stricmp(g_acScriptParamText, "Player")) return g_pWorldController->GetMobilePlayer()->m_pReference;
    return g_pDataHandler->GetNonDynamicData()->FindFirstInstanceOfObjectId(g_acScriptParamText);
}

void Script::ResolveReferences() {   // 0x004fdb00
    char* pcSecondary = g_kThreadSafeStringBuffer.GetSecondary();
    if (GetSharedStrings()) return;
    g_iScriptProgramCounter = 0;
    // iOffset goes from the opcode to the name: 2 bytes of opcode and 1 of length.
    while (g_iScriptProgramCounter < (int)m_kHeader.m_uiDataSize) {
        int iOffset = g_iScriptProgramCounter;
        FetchInstruction(true);
        g_iScriptWhileDepth = 0;
        g_iScriptIfDepth = 0;
        switch (g_iScriptOpCode) {
        case SCRIPT_OP_SET:
            switch (g_cScriptOperandType) {   // what is set
            case 'f':
            case 'l':
            case 's':
                ReplaceGlobalsInData(g_iScriptProgramCounter - iOffset);
                break;
            case 'r': {
                g_iScriptProgramCounter = iOffset;
                iOffset += 2;
                g_pScriptVariableReference = FindNamedReference();
                if (g_pScriptVariableReference) {
                    m_pucMachineCode[iOffset] = 'R';
                    iOffset += 2;
                    memset(m_pucMachineCode + iOffset, '@', g_iScriptParamTextLength);
                    *(Reference**)(m_pucMachineCode + iOffset) = g_pScriptVariableReference;
                } else {
                    ReportScriptError(this, "Unable to find referenced object \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
                }
                break;
            }
            case 'm': {
                // The name of the script is the first operand, that of its variable the second.
                int iLength = g_iScriptParamTextLength;
                g_iScriptParamTextLength = g_iScriptParamSecondLength;
                ReplaceGlobalsInData(0);
                g_iScriptProgramCounter = iOffset;
                g_iScriptParamTextLength = iLength;
                iOffset += 2;
                g_pScriptVariableScript = g_pDataHandler->GetNonDynamicData()->FindScriptByName(g_acScriptParamText);
                if (g_pScriptVariableScript) {
                    m_pucMachineCode[iOffset] = 'M';
                    iOffset += 2;
                    memset(m_pucMachineCode + iOffset, '@', g_iScriptParamTextLength);
                    *(Script**)(m_pucMachineCode + iOffset) = g_pScriptVariableScript;
                } else {
                    ReportScriptError(this, "Unable to find global script \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
                }
                break;
            }
            case 'G': {
                int iLength = g_iScriptParamTextLength;
                g_iScriptParamTextLength = g_iScriptParamSecondLength;
                ReplaceGlobalsInData(0);
                g_iScriptProgramCounter = iOffset;
                g_iScriptParamTextLength = iLength;
                iOffset += 2;
                GlobalVariable* p = g_pDataHandler->GetNonDynamicData()->FindGlobalVariable(g_acScriptParamText);
                if (p) {
                    m_pucMachineCode[iOffset] = (char)toupper(p->m_cValueType);
                    iOffset += 2;
                    StorePointer(this, iOffset, g_iScriptParamTextLength, p);
                } else {
                    ReportScriptError(this, "Unable to find global variable \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
                }
                break;
            }
            case 'T': {
                ReplaceGlobalsInData(0);
                g_iScriptProgramCounter = iOffset;
                iOffset += 2;
                Faction* p = g_pDataHandler->GetNonDynamicData()->FindFaction(g_acScriptParamText);
                if (p)
                    StorePointer(this, iOffset, g_iScriptParamTextLength, p);
                else
                    ReportScriptError(this, "Unable to find faction id \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
                break;
            }
            case 'A': {
                ReplaceGlobalsInData(0);
                g_iScriptProgramCounter = iOffset;
                iOffset += 2;
                Race* p = g_pDataHandler->GetNonDynamicData()->FindRace(g_acScriptParamText);
                if (p)
                    StorePointer(this, iOffset, g_iScriptParamTextLength, p);
                else
                    ReportScriptError(this, "Unable to find race id \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
                break;
            }
            case 'B': {
                ReplaceGlobalsInData(0);
                g_iScriptProgramCounter = iOffset;
                iOffset += 2;
                Sound* p = g_pDataHandler->GetNonDynamicData()->FindSound(g_acScriptParamText);
                if (p)
                    StorePointer(this, iOffset, g_iScriptParamTextLength, p);
                else
                    ReportScriptError(this, "Unable to find sound id \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
                break;
            }
            case 'D': {
                ReplaceGlobalsInData(0);
                g_iScriptProgramCounter = iOffset;
                iOffset += 2;
                Dialogue* p = g_pDataHandler->GetNonDynamicData()->FindDialogue(g_acScriptParamText);
                if (p)
                    StorePointer(this, iOffset, g_iScriptParamTextLength, p);
                else
                    ReportScriptError(this, "Unable to find dialogue id \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
                break;
            }
            }
            break;
        case SCRIPT_OP_IF:
        case SCRIPT_OP_ELSE_IF:
        case SCRIPT_OP_WHILE: {
            int iNext = g_iScriptProgramCounter;
            g_iScriptProgramCounter = iOffset;
            ReplaceGlobalsInData(0);
            g_iScriptProgramCounter = iNext;
            break;
        }
        case SCRIPT_OP_START_SCRIPT:
        case SCRIPT_OP_STOP_SCRIPT:
        case SCRIPT_OP_SCRIPT_RUNNING: {
            iOffset += 3;
            Script* p = g_pDataHandler->GetNonDynamicData()->FindScriptByName(g_acScriptParamText);
            StorePointer(this, iOffset, g_iScriptParamTextLength, p);
            break;
        }
        case SCRIPT_OP_SET_PC_FAC_REP:
        case SCRIPT_OP_MOD_PC_FAC_REP:
            iOffset += 4;   // the amount comes before the faction
            goto ResolveFaction;
        case SCRIPT_OP_AI_ESCORT_CELL:
        case SCRIPT_OP_AI_FOLLOW_CELL: {
            iOffset += 3;
            Reference* p = FindNamedReference();
            if (p) {
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
                iOffset += g_iScriptParamTextLength + 1;
                Cell* pSecond = g_pDataHandler->GetNonDynamicData()->GetCellByName(pcSecondary);
                if (pSecond)
                    StorePointer(this, iOffset, g_iScriptParamSecondLength, pSecond);
                else
                    ReportScriptError(this, "Expression Error Unable to find cell \"%s\" in script %s.", pcSecondary, m_kHeader.m_szName);
            } else {
                ReportScriptError(this, "Expression Error Unable to find reference \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            }
            break;
        }
        case SCRIPT_OP_PLAY_SOUND:
        case SCRIPT_OP_PLAY_SOUND_VP:
        case SCRIPT_OP_PLAY_SOUND_3D:
        case SCRIPT_OP_PLAY_SOUND_3D_VP:
        case SCRIPT_OP_PLAY_LOOP_SOUND_3D:
        case SCRIPT_OP_PLAY_LOOP_SOUND_3D_VP:
        case SCRIPT_OP_STOP_SOUND:
        case SCRIPT_OP_GET_SOUND_PLAYING: {
            iOffset += 3;
            Sound* p = g_pDataHandler->GetNonDynamicData()->FindSound(g_acScriptParamText);
            StorePointer(this, iOffset, g_iScriptParamTextLength, p);
            break;
        }
        case SCRIPT_OP_GET_DISTANCE:
        case SCRIPT_OP_START_COMBAT:
        case SCRIPT_OP_AI_ACTIVATE:
        case SCRIPT_OP_AI_ESCORT:
        case SCRIPT_OP_AI_FOLLOW:
        case SCRIPT_OP_GET_LINE_OF_SIGHT:
        case SCRIPT_OP_GET_DETECTED:
        case SCRIPT_OP_GET_TARGET: {
            iOffset += 3;
            Reference* p = FindNamedReference();
            StorePointer(this, iOffset, g_iScriptParamTextLength, p);
            break;
        }
        case SCRIPT_OP_REPAIRED_ON_ME:
        case SCRIPT_OP_HIT_ON_ME:
        case SCRIPT_OP_HIT_ATTEMPT_ON_ME: {
            iOffset += 3;
            BaseObject* p = g_pDataHandler->GetNonDynamicData()->ResolveObject(g_acScriptParamText);
            if (p) {
                switch (g_iScriptOpCode) {
                case SCRIPT_OP_HIT_ATTEMPT_ON_ME:
                    if (p->m_kObjectType.Get() == OBJECT_TYPE_WEAPON || p->m_kObjectType.Get() == OBJECT_TYPE_AMMO) m_kVarValues.SetWeaponHit08((Weapon*)p);
                    break;
                case SCRIPT_OP_HIT_ON_ME:
                    if (p->m_kObjectType.Get() == OBJECT_TYPE_WEAPON || p->m_kObjectType.Get() == OBJECT_TYPE_AMMO) m_kVarValues.SetWeaponHit04((Weapon*)p);
                    break;
                case SCRIPT_OP_REPAIRED_ON_ME:
                    if (p->m_kObjectType.Get() == OBJECT_TYPE_REPAIR_TOOL) m_kVarValues.SetWeaponHit01((Weapon*)p);
                    break;
                }
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
            } else {
                ReportScriptError(this, "Expression Error Unable to find object \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            }
            break;
        }
        case SCRIPT_OP_ADD_TOPIC:
        case SCRIPT_OP_JOURNAL:
        case SCRIPT_OP_GET_JOURNAL_INDEX:
        case SCRIPT_OP_SET_JOURNAL_INDEX: {
            iOffset += 3;
            Dialogue* p = g_pDataHandler->GetNonDynamicData()->FindDialogue(g_acScriptParamText);
            if (p)
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
            else
                ReportScriptError(this, "Expression Error Unable to find dialogue topic/journal \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            break;
        }
        case SCRIPT_OP_ADD_ITEM:
        case SCRIPT_OP_REMOVE_ITEM:
        case SCRIPT_OP_PLACE_AT_PC:
        case SCRIPT_OP_HAS_SOUL_GEM:
        case SCRIPT_OP_REMOVE_SOUL_GEM:
        case SCRIPT_OP_DROP_SOUL_GEM:
        case SCRIPT_OP_GET_ITEM_COUNT:
        case SCRIPT_OP_GET_DEAD_COUNT:
        case SCRIPT_OP_DROP:
        case SCRIPT_OP_EQUIP:
        case SCRIPT_OP_PLACE_ITEM:
        case SCRIPT_OP_HAS_ITEM_EQUIPPED:
        case SCRIPT_OP_EXPLODE_SPELL:
        case SCRIPT_OP_PLACE_AT_ME: {
            iOffset += 3;
            BaseObject* p = g_pDataHandler->GetNonDynamicData()->ResolveObject(g_acScriptParamText);
            if (p)
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
            else
                ReportScriptError(this, "Expression Error Unable to find object \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            break;
        }
        case SCRIPT_OP_PLACE_ITEM_CELL: {
            iOffset += 3;
            BaseObject* p = g_pDataHandler->GetNonDynamicData()->ResolveObject(g_acScriptParamText);
            if (p) {
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
                iOffset += g_iScriptParamTextLength + 1;
                Cell* pSecond = g_pDataHandler->GetNonDynamicData()->GetCellByName(pcSecondary);
                if (pSecond)
                    StorePointer(this, iOffset, g_iScriptParamSecondLength, pSecond);
                else
                    ReportScriptError(this, "Expression Error Unable to find cell \"%s\" in script %s.", pcSecondary, m_kHeader.m_szName);
            } else {
                ReportScriptError(this, "Expression Error Unable to find object \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            }
            break;
        }
        case SCRIPT_OP_ADD_TO_LEV_CREATURE:
        case SCRIPT_OP_REMOVE_FROM_LEV_CREATURE: {
            iOffset += 3;
            BaseObject* p = g_pDataHandler->GetNonDynamicData()->ResolveObject(g_acScriptParamText);
            if (p && p->m_kObjectType.Get() == OBJECT_TYPE_LEVELED_CREATURE) {
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
                iOffset += g_iScriptParamTextLength + 1;
                BaseObject* pSecond = g_pDataHandler->GetNonDynamicData()->ResolveObject(pcSecondary);
                if (pSecond && (pSecond->m_kObjectType.Get() == OBJECT_TYPE_NPC || pSecond->m_kObjectType.Get() == OBJECT_TYPE_CREATURE || pSecond->m_kObjectType.Get() == OBJECT_TYPE_LEVELED_CREATURE))
                    StorePointer(this, iOffset, g_iScriptParamSecondLength, pSecond);
                else
                    ReportScriptError(this, "Expression Error Unable to find NPC, Creature, or LeveledCreature \"%s\" in script %s.", pcSecondary, m_kHeader.m_szName);
            } else {
                ReportScriptError(this, "Expression Error Unable to find LeveledCreature \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            }
            break;
        }
        case SCRIPT_OP_ADD_TO_LEV_ITEM:
        case SCRIPT_OP_REMOVE_FROM_LEV_ITEM: {
            iOffset += 3;
            BaseObject* p = g_pDataHandler->GetNonDynamicData()->ResolveObject(g_acScriptParamText);
            if (p && p->m_kObjectType.Get() == OBJECT_TYPE_LEVELED_ITEM) {
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
                iOffset += g_iScriptParamTextLength + 1;
                BaseObject* pSecond = g_pDataHandler->GetNonDynamicData()->ResolveObject(pcSecondary);
                switch (pSecond->m_kObjectType.Get()) {
                case OBJECT_TYPE_ACTIVATOR:
                case OBJECT_TYPE_BODY_PART:
                case OBJECT_TYPE_CONTAINER:
                case OBJECT_TYPE_CREATURE:
                case OBJECT_TYPE_DOOR:
                case OBJECT_TYPE_ENCHANTMENT:
                case OBJECT_TYPE_LEVELED_CREATURE:
                case OBJECT_TYPE_NPC:
                case OBJECT_TYPE_SPELL:
                case OBJECT_TYPE_STATIC:
                    ReportScriptError(this, "Expression Error Unable to find valid object \"%s\" in script %s.", pcSecondary, m_kHeader.m_szName);
                    break;
                default:
                    StorePointer(this, iOffset, g_iScriptParamSecondLength, pSecond);
                    break;
                }
            } else {
                ReportScriptError(this, "Expression Error Unable to find LeveledItem \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            }
            break;
        }
        case SCRIPT_OP_ADD_SOUL_GEM:
        case SCRIPT_OP_CAST: {
            iOffset += 3;
            BaseObject* p = g_pDataHandler->GetNonDynamicData()->ResolveObject(g_acScriptParamText);
            if (p) {
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
                iOffset += g_iScriptParamTextLength + 1;
                BaseObject* pSecond = g_pDataHandler->GetNonDynamicData()->ResolveObject(pcSecondary);
                if (pSecond)
                    StorePointer(this, iOffset, g_iScriptParamSecondLength, pSecond);
                else
                    ReportScriptError(this, "Expression Error Unable to find object \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            } else {
                ReportScriptError(this, "Expression Error Unable to find object \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            }
            break;
        }
        case SCRIPT_OP_PC_EXPELLED:
        case SCRIPT_OP_PC_RAISE_RANK:
        case SCRIPT_OP_PC_LOWER_RANK:
        case SCRIPT_OP_PC_EXPELL:
        case SCRIPT_OP_PC_CLEAR_EXPELLED:
        case SCRIPT_OP_GET_PC_FAC_REP:
        case SCRIPT_OP_GET_PC_RANK:
        case SCRIPT_OP_PC_JOIN_FACTION: {
        ResolveFaction:
            if (g_iScriptParamTextLength) {
                iOffset += 3;
                Faction* p = g_pDataHandler->GetNonDynamicData()->FindFaction(g_acScriptParamText);
                if (p)
                    StorePointer(this, iOffset, g_iScriptParamTextLength, p);
                else
                    ReportScriptError(this, "Expression Error Unable to find faction \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            }
            break;
        }
        case SCRIPT_OP_SET_FACTION_REACTION:
        case SCRIPT_OP_MOD_FACTION_REACTION:
        case SCRIPT_OP_GET_FACTION_REACTION: {
            iOffset += 3;
            Faction* p = g_pDataHandler->GetNonDynamicData()->FindFaction(g_acScriptParamText);
            if (p) {
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
                iOffset += g_iScriptParamTextLength + 1;
                Faction* pSecond = g_pDataHandler->GetNonDynamicData()->FindFaction(pcSecondary);
                if (pSecond)
                    StorePointer(this, iOffset, g_iScriptParamSecondLength, pSecond);
                else
                    ReportScriptError(this, "Expression Error Unable to find faction \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            } else {
                ReportScriptError(this, "Expression Error Unable to find faction \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            }
            break;
        }
        case SCRIPT_OP_GET_PC_CELL: {
            iOffset += 3;
            Cell* p = g_pDataHandler->GetNonDynamicData()->GetCellByName(g_acScriptParamText);
            if (p)
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
            else
                ReportScriptError(this, "Expression Error Unable to find cell \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            break;
        }
        case SCRIPT_OP_ADD_SPELL:
        case SCRIPT_OP_REMOVE_SPELL:
        case SCRIPT_OP_GET_SPELL:
        case SCRIPT_OP_REMOVE_SPELL_EFFECTS:
        case SCRIPT_OP_GET_SPELL_EFFECTS: {
            iOffset += 3;
            BaseObject* p = g_pDataHandler->GetNonDynamicData()->ResolveObject(g_acScriptParamText);
            if (p)
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
            else
                ReportScriptError(this, "Expression Error Unable to find spell \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            break;
        }
        case SCRIPT_OP_CHANGE_WEATHER:
        case SCRIPT_OP_MOD_REGION: {
            iOffset += 3;
            Region* p = g_pDataHandler->GetNonDynamicData()->GetRegionById(g_acScriptParamText);
            if (p)
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
            else
                ReportScriptError(this, "Expression Error Unable to find region \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            break;
        }
        case SCRIPT_OP_GET_RACE: {
            iOffset += 3;
            Race* p = g_pDataHandler->GetNonDynamicData()->FindRace(g_acScriptParamText);
            if (p)
                StorePointer(this, iOffset, g_iScriptParamTextLength, p);
            else
                ReportScriptError(this, "Expression Error Unable to find race \"%s\" in script %s.", g_acScriptParamText, m_kHeader.m_szName);
            break;
        }
        }
    }
    SetSharedStrings(true);
}
