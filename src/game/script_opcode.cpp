// Script::executeScriptOpCode (0x00505770): runs one MWScript function
// (opcodes 0x1000-0x11BC) for the script being executed. The operands were
// decoded beforehand into the parameter arrays below.
#include <float.h>
#include <stdio.h>
#include <string.h>
#include <game/script.h>
#include <game/reference.h>
#include <game/mobile.h>
#include <game/global_variable.h>
#include <game/world_controller.h>
#include <game/string_buffer.h>
#include <game/debug.h>
#include <game/data_handler.h>
#include <game/audio_controller.h>
#include <game/cell.h>
#include <game/sound.h>
#include <math.h>
#include <game/vector3.h>
#include <game/mobile_active.h>
#include <ni/NiPoint3.h>
#include <game/ni_matrix.h>
#include <game/mob_manager.h>
#include <game/animation_data.h>
#include <game/iterated_list.h>
#include <game/statistic.h>
#include <game/util.h>
#include <game/npc.h>
#include <game/faction.h>
#include <game/actor.h>
#include <game/armor.h>
#include <game/weapon.h>
#include <game/item_data.h>
#include <game/shadow_manager.h>
#include <game/ui.h>
#include <game/dialogue.h>
#include <game/inventory_data.h>
#include <game/crime_event.h>
#include <game/leveled_list.h>
#include <game/ai_config.h>
#include <game/ai_planner.h>
#include <game/ai_package.h>
#include <stdlib.h>
#include <game/kill_counter.h>
#include <game/race.h>
#include <game/birthsign.h>
#include <game/spell_list.h>
#include <game/magic.h>
#include <game/region.h>
#include <game/weather_controller.h>
#include <game/fader.h>
#include <game/game.h>
#include <game/audio_controller.h>
#include <game/actor_animation_controller.h>
#include <game/magic_instance.h>

class Actor;
class MobileObject;
class ItemData;

// The game's text font; working layout.
class Font {
public:
    // Replaces %PCName-style macros in the text, writing the result to
    // g_pcSubstitutedText.
    void SubstituteTextMacros(Actor* pActor, char* pcText);   // 0x0040be50
};

// Each decoded operand's type ('s', 'l', 'f' for a local, 'S', 'L', 'F'
// for a global) and its value: the local's index, or the GlobalVariable.
// volatile: the original reads every type byte separately (no combined loads).
extern volatile char g_acScriptParamTypes[10];   // 0x007ceb90: working name
extern int g_aiScriptParamValues[10];        // 0x007ce9a4: working name
// The button labels of a MessageBox with buttons; DAT_007cebc8 is set
// when there are any.
extern const char* g_apcScriptMessageButtons[10];   // 0x007ce9f0: working name
extern int DAT_007cebc8;                     // 0x007cebc8
extern char DAT_007cebdc;                    // 0x007cebdc: running from the console
extern char* g_pcSubstitutedText;            // 0x007c6568: working name
extern WorldController* g_pWorldController;  // 0x007c67dc
extern DataHandler* g_pDataHandler;          // 0x007c67e0
// The first dword of DAT_007ce6f8 when the operand is an object: the
// Sound, Reference or record named in the script.
extern void* g_pScriptParamObject;           // 0x007ce6f8: working name
// The parameter buffer read as a typed object reference: the type at +5 and
// the (unaligned) object at +7.
extern char DAT_007ce6fd;                    // 0x007ce6fd
extern Weapon* DAT_007ce6ff;                 // 0x007ce6ff
// The position and orientation operands of Position, PositionCell,
// PlaceItem and their kin.
extern NiPoint3 g_kScriptParamPosition;      // 0x007cea48: working name
extern NiPoint3 g_kScriptParamOrientation;   // 0x007ceb08: working name
extern int DAT_007cebb8;                     // 0x007cebb8: grid x operand
extern int DAT_007cebbc;                     // 0x007cebbc: grid y operand
// The animation group operand of PlayGroup and LoopGroup, their start flag
// and the loop count.
extern unsigned char DAT_007a91c0;           // 0x007a91c0
extern int DAT_007cebe0;                     // 0x007cebe0
extern int DAT_007cebd8;                     // 0x007cebd8
extern Reference* DAT_007cebf0;              // 0x007cebf0
extern void* DAT_007cec18;                   // 0x007cec18: the item data being run

void __cdecl UI_ShowQuestionBox(const char* pcText, const char* pcFirst, ...);   // 0x005f1aa0
// The scene node of the running reference, as the script functions use
// it (NiAVObject layout).
class ScriptNode {
public:
    NiPoint3* GetLocalTranslate() { return &m_kTranslate; }   // 0x004195e0 out of line
    void SetLocalTranslate(const NiPoint3& kTranslate);    // 0x0050e000
    NiMatrix3* GetLocalRotation() { return m_pRotation; }  // 0x0050e030 out of line
    void SetLocalRotation(const NiMatrix3& kRotation);     // 0x0050e020
    const NiPoint3* GetVelocity();                         // 0x0050e100: NiPoint3::ZERO when it has none
    void SetVelocity(const NiPoint3& kVelocity);           // 0x0050e040
    void Update(float fTime, bool bUpdateControllers, bool bUpdateBounds);   // 0x006eb000

    char m_pad00[0x2C];
    NiMatrix3* m_pRotation;            // +0x2C
    NiPoint3 m_kTranslate;             // +0x30
};


// The rotation Move and Rotate work on.
extern NiMatrix3 g_kScriptRotation;          // 0x007ce970: working name
// The speed or angle operand of Move, Rotate and their kin.
extern float DAT_007cebac;                   // 0x007cebac
extern char DAT_007cebdd;                    // 0x007cebdd

// IsPlainWorldReference (0x004f7210; that out-of-line copy is matched from
// src/game/object_type_checks.cpp). Inline: Move expands it, and the budget
// is spent by then, so its getters and the later commands' uses are calls.
inline bool IsPlainWorldReference(Reference* pReference) {
    if (pReference && !pReference->GetBlocked()) {
        switch (pReference->GetBaseObject()->m_kObjectType.Get()) {
        case 0x524F4F44:   // 'DOOR'
        case 0x43544E43:   // 'CNTC'
        case 0x49544341:   // 'ACTI'
        case 0x54415453:   // 'STAT'
            return true;
        }
    }
    return false;
}

bool CanSee(const NiPoint3* pFrom, float fFromHeight, const NiPoint3* pTo, float fToHeight);   // 0x0053b200
// A spell's magic source; its constructor (out of line) sets the spell type.
struct SpellSourceCombo : MagicSourceCombo {
    SpellSourceCombo(Spell* pSpell);                       // 0x00496fc0
};
void ReportScriptError(Script* pScript, const char* pcFormat, ...);   // 0x004fd9c0
void UI_UpdatePowersList(Spell* pSpell);   // 0x005e3d00: forwards to UI_UpdateSpellsList
void UI_UpdateSpellsList(Spell* pSpell);   // 0x005e3d10
void UI_SetStatLevelText(float fValue);      // 0x00626540
void UI_RemoveSpellFromGUIList(Spell* pSpell);   // 0x005e3bd0 (MWSE removeSpellFromGUIList)
void UpdateActiveMagicEffectIcons();       // 0x005e2480
// The position the Place* functions drop an object at, beside a reference
// or the player. Working names.
// A point with no constructor: the placement locals below are filled in by
// the callee with nothing run on them first.
struct PlacePosition { float x, y, z; };
PlacePosition* GetPlacePosition(PlacePosition* pResult, Reference* pReference, PhysicalObject* pObject, float fDistance, int iDirection);   // 0x0045d960
PlacePosition* GetPlacePositionNearPlayer(PlacePosition* pResult, PhysicalObject* pObject, float fDistance, int iDirection);   // 0x0045d460
void CellChange(Vector3 kPosition, Vector3 kOrientation, Cell* pCell, int iUnknown);   // 0x0045cef0
// The same for the named interior cell; working name.
void CellChangeToName(Vector3 kPosition, Vector3 kOrientation, const char* pcCell);   // 0x0045c970
// CenterOnCell and CenterOnExterior; working name.
void CenterOnCell(const char* pcCell, Cell* pCell);   // 0x0045d2d0
// MWSE TES3::game::relocateReference.
void RelocateReference(Reference* pReference, Cell* pCell, NiPoint3* pPosition, float fRotation);   // 0x0050edd0
// sqrt as a function of its own; working name.
inline float SquareRoot(float f) { return (float)sqrt(f); }   // 0x0050dff0 out of line
// Working name: moves the actors in the water by a change of water level.
void AdjustActorsForWaterLevel(float fDelta);   // 0x0050f0a0
void UpdateHealthFillBar(float fCurrent, float fBase);    // 0x0050fbb0
void UpdateMagickaFillBar(float fCurrent, float fBase);   // 0x0050fbd0
void UpdateFatigueFillBar(float fCurrent, float fBase);   // 0x0050fbf0
MobileActor* UI_GetServiceActor();   // 0x005bfea0
extern UI_ID g_idMenuDialog;                       // 0x007d3442
extern UI_ID g_idMenuDialog_start_disposition;     // 0x007d3486
int UI_GetMessageBoxButton();       // 0x005f2160
void ResetUnknown7B88C0();          // 0x005f2170
void PlayMusicFile(const char* pcPath);   // 0x0045c930

static inline NiPoint3 operator*(float f, const NiPoint3& kPt) {
    return NiPoint3(f * kPt.x, f * kPt.y, f * kPt.z);
}

// Scales a vector in place.
static inline void ScaleInPlace(NiPoint3& kPt, float f) {
    kPt.x *= f;
    kPt.y *= f;
    kPt.z *= f;
}


// The reference a sound command plays on: the script's own reference, or
// the one a global script is targeted at. Working name.
static inline Reference* GetSoundReference(ScriptNode* pSceneNode) {
    if (pSceneNode) return DAT_007cebec;
    if (DAT_007cec18) return DAT_007cebf0;
    return 0;
}

// MobileActor::IsActive as this function inlines it: the active bit is
// read twice (the compiler keeps it in a register), the reference's
// disabled flag (0x800) in between. Working names.
static inline bool IsMobileActive(MobileActor* pMobile) {
    if (pMobile->GetActorBit(2) && pMobile->m_pReference && pMobile->m_pReference->GetDisabled()) return false;
    return pMobile->GetActorBit(2);
}

// AudioController::GetEffectsVolume (0x0050e410; that out-of-line copy is
// matched from src/game/audio_volume_getters.cpp). Inline here: the sound
// commands expand it, PlayBink calls it.
inline int AudioController::GetEffectsVolume(unsigned char ucRaw) {
    return ucRaw == 1 ? m_ucVolumeEffects : m_ucVolumeEffects * m_ucVolumeMaster / 250;
}


// The type character of the current command's i-th parameter.
static inline int GetParamType(int i) { return g_acScriptParamTypes[i]; }

// The running reference's local variables by index.
static inline short GetLocalShort(int iIndex) { return g_pScriptLocalVariables->m_psShortValues[iIndex]; }
static inline long GetLocalLong(int iIndex) { return g_pScriptLocalVariables->m_plLongValues[iIndex]; }
static inline float GetLocalFloat(int iIndex) { return g_pScriptLocalVariables->m_pfFloatValues[iIndex]; }

static inline float GetFloatParam(int i) {
    switch (GetParamType(i)) {
    case 's':
        return GetLocalShort(g_aiScriptParamValues[i]);
    case 'l':
        return (float)GetLocalLong(g_aiScriptParamValues[i]);
    case 'f':
        return GetLocalFloat(g_aiScriptParamValues[i]);
    case 'S':
    case 'L':
    case 'F':
        return ((GlobalVariable*)g_aiScriptParamValues[i])->GetFloatValue();
    }
    return 0.0f;
}

// The inline budget runs out in Move: the helpers inlined up to there are
// called out of line after it.
// iWeather is set at the top although only ModRegion uses it: the compiler
// numbers variables by their first use, and in an indexed address the one
// with the lower number becomes the index, so this gives ModRegion's
// [buffer+iWeather] instead of [i+buffer].
float Script::executeScriptOpCode(unsigned int uiOpCode, char cCharParam, BaseObject* pObjectParam) {
    float fResult = 0.0f;
    int iWeather = 0;
    MobileActor* pMobile = 0;
    ScriptNode* pSceneNode = 0;
    MobileNPC* pMobileNPC = 0;
    ItemData* pItemData = 0;
    AIConfig* pAIConfig = 0;
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    char* pcSecondaryBuffer = g_kThreadSafeStringBuffer.GetSecondary();
    int i;
    if (DAT_007cebec) {
        pSceneNode = (ScriptNode*)DAT_007cebec->GetSceneNode();
        pItemData = DAT_007cebec->GetAttachedItemData();
    }
    if (DAT_007cebf4) {
        switch (DAT_007cebf4->m_kObjectType.Get()) {
        case 0x5F43504E:   // NPC_
            pMobile = (MobileActor*)DAT_007cebec->GetAttachedMobileObject();
            pMobileNPC = (MobileNPC*)pMobile;
            break;
        case 0x41455243:   // CREA
            pMobile = (MobileActor*)DAT_007cebec->GetAttachedMobileObject();
            break;
        }
    }
    int iFunction = uiOpCode - 0x1000;
    switch (iFunction + 0x1000) {
    case 0x1000: {   // MessageBox
        sprintf(pcBuffer, DAT_007ce6f8, GetFloatParam(0), GetFloatParam(1), GetFloatParam(2),
                GetFloatParam(3), GetFloatParam(4), GetFloatParam(5), GetFloatParam(6),
                GetFloatParam(7), GetFloatParam(8), GetFloatParam(9));
        MobileNPC* pPlayer = (MobileNPC*)g_pWorldController->GetMobilePlayer();
        ((Font*)g_pWorldController->m_apFonts[0])->SubstituteTextMacros(pPlayer->GetNPCInstance(), pcBuffer);
        if (!DAT_007cebc8) {
            if (DAT_007cebdc) {
                ConsolePrintf(g_pWorldController, g_pcSubstitutedText);
            } else {
                UI_ShowMessageBox(g_pcSubstitutedText, 0, true);
            }
        } else {
            UI_ShowQuestionBox(g_pcSubstitutedText, g_apcScriptMessageButtons[0],
                g_apcScriptMessageButtons[1], g_apcScriptMessageButtons[2],
                g_apcScriptMessageButtons[3], g_apcScriptMessageButtons[4],
                g_apcScriptMessageButtons[5], g_apcScriptMessageButtons[6],
                g_apcScriptMessageButtons[7], g_apcScriptMessageButtons[8],
                g_apcScriptMessageButtons[9], 0);
        }
        break;
    }
    case 0x101E: {   // 0x00505d78
        // GetButtonPressed
        fResult = (float)UI_GetMessageBoxButton();
        if (fResult != -1.0f) {
            ResetUnknown7B88C0();
        }
        break;
    }
    case 0x1001: {   // 0x00505da4
        // GetDistance
        if (!DAT_007cebec) break;
        Reference* pTarget = (Reference*)pObjectParam;
        fResult = 3.4028235e38f;
        if (!pTarget) pTarget = (Reference*)g_pScriptParamObject;
        Cell* pTargetCell = pTarget == g_pDataHandler->GetNonDynamicData()->m_pPlayerSaveGame ? g_pDataHandler->GetCurrentCell() : pTarget->GetCell();
        Cell* pCell = DAT_007cebec == g_pDataHandler->GetNonDynamicData()->m_pPlayerSaveGame ? g_pDataHandler->GetCurrentCell() : DAT_007cebec->GetCell();
        if (pTargetCell && pCell) {
            if ((pTargetCell->IsInterior() || pCell->IsInterior()) && pTargetCell != pCell) goto printDistance;
        } else if (!pTarget) {
            goto printDistance;
        }
        {
            float fDX = pTarget->GetPlacement()->m_kPosition.x - DAT_007cebec->GetPlacement()->m_kPosition.x;
            float fDY = pTarget->GetPlacement()->m_kPosition.y - DAT_007cebec->GetPlacement()->m_kPosition.y;
            float fDZ = pTarget->GetPlacement()->m_kPosition.z - DAT_007cebec->GetPlacement()->m_kPosition.z;
            float fDistance = fDX * fDX;
            fDistance += fDY * fDY + fDZ * fDZ;
            fResult = SquareRoot(fDistance);
        }
    printDistance:
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x001].m_pcName, fResult);
        }
        break;
    }
    case 0x1188: {   // 0x00505e82
        // GetSoundPlaying
        Reference* pTarget = GetSoundReference(pSceneNode);
        if (pTarget) {
            Sound* pSound = (Sound*)pObjectParam;
            if (pSound || (pSound = (Sound*)g_pScriptParamObject) != 0) {
                fResult = !g_pDataHandler->GetSoundPlaying(pSound, pTarget) ? 0.0f : 1.0f;
            }
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x188].m_pcName, fResult);
        }
        break;
    }
    case 0x1002: {   // 0x00505f00
        // PlaySound
        Sound* pSound = (Sound*)g_pScriptParamObject;
        if (!pSound) break;
        pSound->Play(0, g_pWorldController->m_pAudioController->GetEffectsVolume(0), 1.0f, true);
        break;
    }
    case 0x112C: {   // 0x00505f23
        // PlaySound3D
        Reference* pTarget = GetSoundReference(pSceneNode);
        if (!pTarget) break;
        Sound* pSound = (Sound*)g_pScriptParamObject;
        if (!pSound) break;
        g_pDataHandler->AddSound(pSound, pTarget, 0, g_pWorldController->m_pAudioController->GetEffectsVolume(0), 1.0f, false, 0);
        break;
    }
    case 0x1151: {   // 0x00505f6b
        // StopSound
        Sound* pSound = (Sound*)g_pScriptParamObject;
        if (!pSound) break;
        g_pDataHandler->RemoveSound(pSound, DAT_007cebec);
        break;
    }
    case 0x112E: {   // 0x00505f8a
        // PlayLoopSound3D
        Reference* pTarget = GetSoundReference(pSceneNode);
        if (!pTarget) break;
        Sound* pSound = (Sound*)g_pScriptParamObject;
        NiPoint3* pPlayerPosition = &g_pWorldController->GetMobilePlayer()->GetReference()->GetPlacement()->m_kPosition;
        Vector3 kDelta;
        kDelta.Set(pPlayerPosition->x - pTarget->GetPlacement()->m_kPosition.x,
                   pPlayerPosition->y - pTarget->GetPlacement()->m_kPosition.y,
                   pPlayerPosition->z - pTarget->GetPlacement()->m_kPosition.z);
        if (pSound) {
            float fDistance = kDelta.Length();
            if (fDistance < 2048.0f) {
                g_pDataHandler->AddSound(pSound, pTarget, 1, g_pWorldController->m_pAudioController->GetEffectsVolume(0), 1.0f, false, 0);
            }
        }
        break;
    }
    case 0x112B: {   // 0x0050605c
        // PlaySoundVP
        Sound* pSound = (Sound*)g_pScriptParamObject;
        if (!pSound) break;
        pSound->Play(0, g_pWorldController->m_pAudioController->GetEffectsVolume(0), DAT_007cea4c, true);
        break;
    }
    case 0x112D: {   // 0x005060af
        // PlaySound3DVP
        Reference* pTarget = GetSoundReference(pSceneNode);
        if (!pTarget) break;
        Sound* pSound = (Sound*)g_pScriptParamObject;
        if (!pSound) break;
        g_pDataHandler->AddSound(pSound, pTarget, 0, g_pWorldController->m_pAudioController->GetEffectsVolume(0), DAT_007cea4c, false, 0);
        break;
    }
    case 0x112F: {   // 0x0050612d
        // PlayLoopSound3DVP
        Reference* pTarget = GetSoundReference(pSceneNode);
        if (!pTarget) break;
        Sound* pSound = (Sound*)g_pScriptParamObject;
        NiPoint3* pPlayerPosition = &g_pWorldController->GetMobilePlayer()->GetReference()->GetPlacement()->m_kPosition;
        Vector3 kDelta;
        kDelta.Set(pPlayerPosition->x - pTarget->GetPlacement()->m_kPosition.x,
                   pPlayerPosition->y - pTarget->GetPlacement()->m_kPosition.y,
                   pPlayerPosition->z - pTarget->GetPlacement()->m_kPosition.z);
        if (pSound) {
            float fDistance = kDelta.Length();
            if (fDistance < 2048.0f) {
                g_pDataHandler->AddSound(pSound, pTarget, 1,
                    (int)((unsigned char)g_pWorldController->m_pAudioController->GetEffectsVolume(0) * DAT_007cea48), DAT_007cea4c, false, 0);
            }
        }
        break;
    }
    case 0x1003: {   // 0x0050621a
        // StreamMusic
        PlayMusicFile(DAT_007ce6f8);
        break;
    }
    case 0x1162: {   // 0x0050622c
        // Face
        if (!DAT_007cebec || !pMobile) break;
        if (!IsMobileActive(pMobile)) break;
        pMobile->m_kActionData.SetAIBehaviorState(-1);
        if (!pMobile->GetActorBit(9)) {
            pMobile->SetInstantVelocity(NiPoint3::ZERO);
        }
        pMobile->StopMoving();
        pMobile->m_kActionData.m_kWalkDestination = g_kScriptParamPosition;
        pMobile->m_kActionData.SetAIBehaviorState(11);
        break;
    }
    case 0x1004: {   // 0x005062b8
        // Position
        if (!DAT_007cebec) break;
        if (pMobile && pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            CellChange(g_kScriptParamPosition, g_kScriptParamOrientation, 0, 1);
            break;
        }
        Cell* pCell = DAT_007cebec->GetCell();
        if (!pCell || (!pCell->IsInterior() &&
                       ((int)g_kScriptParamPosition.x >> 13 != pCell->GetExteriorGridX() ||
                        (int)g_kScriptParamPosition.y >> 13 != pCell->GetExteriorGridY()))) {
            NonDynamicData* pNonDynamicData = g_pDataHandler->GetNonDynamicData();
            pCell = pNonDynamicData->GetCellByGrid((int)g_kScriptParamPosition.x >> 13, (int)g_kScriptParamPosition.y >> 13);
        }
        if (!pCell) break;
        RelocateReference(DAT_007cebec, pCell, &g_kScriptParamPosition, g_kScriptParamOrientation.z);
        break;
    }
    case 0x1005: {   // 0x005063b3
        // PositionCell
        if (!DAT_007cebec) break;
        if (pMobile && pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            CellChangeToName(g_kScriptParamPosition, g_kScriptParamOrientation, DAT_007ce6f8);
            break;
        }
        Cell* pCell = DAT_007cebec->GetCell();
        if (!pCell || _stricmp(pCell->GetObjectID(), DAT_007ce6f8)) {
            pCell = g_pDataHandler->GetNonDynamicData()->GetCellByName(DAT_007ce6f8);
        }
        if (!pCell) break;
        if (!pCell->IsInterior() &&
            ((int)g_kScriptParamPosition.x >> 13 != pCell->GetExteriorGridX() ||
             (int)g_kScriptParamPosition.y >> 13 != pCell->GetExteriorGridY())) {
            NonDynamicData* pNonDynamicData = g_pDataHandler->GetNonDynamicData();
            pCell = pNonDynamicData->GetCellByGrid((int)g_kScriptParamPosition.x >> 13, (int)g_kScriptParamPosition.y >> 13);
        }
        if (!pCell) break;
        RelocateReference(DAT_007cebec, pCell, &g_kScriptParamPosition, g_kScriptParamOrientation.z);
        break;
    }
    case 0x10D6: {   // 0x005064e5
        // CenterOnCell
        CenterOnCell(DAT_007ce6f8, 0);
        break;
    }
    case 0x112A: {   // 0x005064f9
        // CenterOnExterior
        NonDynamicData* pNonDynamicData = g_pDataHandler->GetNonDynamicData();
        CenterOnCell(DAT_007ce6f8, pNonDynamicData->GetCellByGrid(DAT_007cebb8, DAT_007cebbc));
        break;
    }
    case 0x1006: {   // 0x00506526
        // Move
        if (!pSceneNode) break;
        NiPoint3 kVelocity(0.0f, 0.0f, 0.0f);
        g_kScriptRotation = *pSceneNode->GetLocalRotation();
        g_kScriptParamPosition = *pSceneNode->GetLocalTranslate();
        switch (cCharParam) {
        case 'X': {
            kVelocity.x = g_kScriptRotation.GetEntry(0, 0);
            kVelocity.y = g_kScriptRotation.GetEntry(1, 0);
            kVelocity.z = g_kScriptRotation.GetEntry(2, 0);
            ScaleInPlace(kVelocity, DAT_007cebac);
            NiPoint3 kDelta = g_pWorldController->GetDeltaTime() * kVelocity;
            g_kScriptParamPosition.x = kDelta.x + g_kScriptParamPosition.x;
            g_kScriptParamPosition.y = kDelta.y + g_kScriptParamPosition.y;
            g_kScriptParamPosition.z = kDelta.z + g_kScriptParamPosition.z;
            break;
        }
        case 'Y': {
            kVelocity.x = g_kScriptRotation.GetEntry(0, 1);
            kVelocity.y = g_kScriptRotation.GetEntry(1, 1);
            kVelocity.z = g_kScriptRotation.GetEntry(2, 1);
            ScaleInPlace(kVelocity, DAT_007cebac);
            NiPoint3 kDelta = g_pWorldController->GetDeltaTime() * kVelocity;
            g_kScriptParamPosition.x = kDelta.x + g_kScriptParamPosition.x;
            g_kScriptParamPosition.y = kDelta.y + g_kScriptParamPosition.y;
            g_kScriptParamPosition.z = kDelta.z + g_kScriptParamPosition.z;
            break;
        }
        case 'Z': {
            kVelocity.x = g_kScriptRotation.GetEntry(0, 2);
            kVelocity.y = g_kScriptRotation.GetEntry(1, 2);
            kVelocity.z = g_kScriptRotation.GetEntry(2, 2);
            ScaleInPlace(kVelocity, DAT_007cebac);
            NiPoint3 kDelta = g_pWorldController->GetDeltaTime() * kVelocity;
            g_kScriptParamPosition.x = kDelta.x + g_kScriptParamPosition.x;
            g_kScriptParamPosition.y = kDelta.y + g_kScriptParamPosition.y;
            g_kScriptParamPosition.z = kDelta.z + g_kScriptParamPosition.z;
            break;
        }
        }
        if (pMobile) {
            pMobile->SetVelocity(&kVelocity);
            break;
        }
        if (IsPlainWorldReference(DAT_007cebec)) {
            pSceneNode->SetVelocity(*pSceneNode->GetVelocity() + kVelocity);
            g_pWorldController->m_pMobManager->AddMovedReference(DAT_007cebec, (unsigned char)DAT_007cebdd);
        } else {
            pSceneNode->SetLocalTranslate(g_kScriptParamPosition);
            if (!DAT_007cebec || !DAT_007cebec->GetAttachedAnimationData()) {
                pSceneNode->Update(0.0f, false, true);
            }
        }
        break;
    }
    case 0x1008: {   // 0x005067da
        // MoveWorld
        if (!pSceneNode) break;
        Vector3 kVelocity = NiPoint3::ZERO;
        g_kScriptParamPosition = *pSceneNode->GetLocalTranslate();
        switch (cCharParam) {
        case 'X':
            kVelocity.x = DAT_007cebac;
            g_kScriptParamPosition.x += g_pWorldController->GetDeltaTime() * kVelocity.x;
            break;
        case 'Y':
            kVelocity.y = DAT_007cebac;
            g_kScriptParamPosition.y += g_pWorldController->GetDeltaTime() * kVelocity.y;
            break;
        case 'Z':
            kVelocity.z = DAT_007cebac;
            g_kScriptParamPosition.z += g_pWorldController->GetDeltaTime() + kVelocity.z;   // sic: + for z
            break;
        }
        if (DAT_007cebec && IsPlainWorldReference(DAT_007cebec)) {
            pSceneNode->SetVelocity(*pSceneNode->GetVelocity() + (const NiPoint3&)kVelocity);
            g_pWorldController->m_pMobManager->AddMovedReference(DAT_007cebec, (unsigned char)DAT_007cebdd);
        } else {
            pSceneNode->SetLocalTranslate(g_kScriptParamPosition);
            if (!DAT_007cebec || !DAT_007cebec->GetAttachedAnimationData()) {
                pSceneNode->Update(0.0f, false, true);
            }
        }
        break;
    }
    case 0x1007: {   // 0x005068e6
        // Rotate
        if (!pSceneNode) break;
        NiPoint3* pAngles = DAT_007cebec->GetOrCreateOrientationFromAttachment();
        switch (cCharParam) {
        case 'X':
            pAngles->x += g_pWorldController->GetDeltaTime() * DAT_007cebac * 0.017453292f;
            while (pAngles->x >= 6.2831855f) pAngles->x -= 6.2831855f;
            while (pAngles->x < 0.0f) pAngles->x += 6.2831855f;
            break;
        case 'Y':
            pAngles->y += g_pWorldController->GetDeltaTime() * DAT_007cebac * 0.017453292f;
            while (pAngles->y >= 6.2831855f) pAngles->y -= 6.2831855f;
            while (pAngles->y < 0.0f) pAngles->y += 6.2831855f;
            break;
        case 'Z':
            pAngles->z += g_pWorldController->GetDeltaTime() * DAT_007cebac * 0.017453292f;
            while (pAngles->z >= 6.2831855f) pAngles->z -= 6.2831855f;
            while (pAngles->z < 0.0f) pAngles->z += 6.2831855f;
            break;
        }
        pSceneNode->SetLocalRotation(DAT_007cebec->GetRotationMatrix(1));
        if (!DAT_007cebec || !DAT_007cebec->GetAttachedAnimationData()) {
            pSceneNode->Update(0.0f, false, true);
        }
        if (DAT_007cebec && IsPlainWorldReference(DAT_007cebec)) {
            g_pWorldController->m_pMobManager->AddMovedReference(DAT_007cebec, (unsigned char)DAT_007cebdd);
        }
        break;
    }
    case 0x1009: {   // 0x00506ac4
        // RotateWorld
        if (!pSceneNode) break;
        NiMatrix3 kTurn;
        g_kScriptRotation = *pSceneNode->GetLocalRotation();
        switch (cCharParam) {
        case 'X':
            kTurn.MakeXRotation(g_pWorldController->GetDeltaTime() * DAT_007cebac * 0.017453292f);
            break;
        case 'Y':
            kTurn.MakeYRotation(g_pWorldController->GetDeltaTime() * DAT_007cebac * 0.017453292f);
            break;
        case 'Z':
            kTurn.MakeZRotation(g_pWorldController->GetDeltaTime() * DAT_007cebac * 0.017453292f);
            break;
        }
        g_kScriptRotation = kTurn * g_kScriptRotation;
        pSceneNode->SetLocalRotation(g_kScriptRotation);
        if (!DAT_007cebec || !DAT_007cebec->GetAttachedAnimationData()) {
            pSceneNode->Update(0.0f, false, true);
        }
        if (DAT_007cebec && IsPlainWorldReference(DAT_007cebec)) {
            g_pWorldController->m_pMobManager->AddMovedReference(DAT_007cebec, (unsigned char)DAT_007cebdd);
        }
        break;
    }
    case 0x11AC: {   // 0x00506bf3
        // GetSquareRoot
        float fValue = *(float*)&pObjectParam;
        if (fValue >= 0.0f) {
            fResult = SquareRoot(fValue);
        } else {
            fResult = -1.0f;
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x1AC].m_pcName, fResult);
        }
        break;
    }
    case 0x100A: {   // 0x00506c3e
        // GetPos
        if (!pSceneNode) break;
        g_kScriptParamPosition = *pSceneNode->GetLocalTranslate();
        switch (cCharParam) {
        case 'X': fResult = g_kScriptParamPosition.x; break;
        case 'Y': fResult = g_kScriptParamPosition.y; break;
        case 'Z': fResult = g_kScriptParamPosition.z; break;
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x00A].m_pcName, fResult);
        }
        break;
    }
    case 0x100B: {   // 0x00506cbe
        // SetPos
        if (!pSceneNode) break;
        g_kScriptParamPosition = *pSceneNode->GetLocalTranslate();
        switch (cCharParam) {
        case 'X': g_kScriptParamPosition.x = DAT_007cebac; break;
        case 'Y': g_kScriptParamPosition.y = DAT_007cebac; break;
        case 'Z': g_kScriptParamPosition.z = DAT_007cebac; break;
        }
        pSceneNode->SetLocalTranslate(g_kScriptParamPosition);
        if (!DAT_007cebec || !DAT_007cebec->GetAttachedAnimationData()) {
            pSceneNode->Update(0.0f, false, true);
        }
        if (DAT_007cebec) {
            DAT_007cebec->GetPlacement()->m_kPosition = g_kScriptParamPosition;
        }
        break;
    }
    case 0x100E: {   // 0x00506d60
        // GetStartingPos
        if (DAT_007cebec) {
            switch (cCharParam) {
            case 'X': fResult = DAT_007cebec->GetPlacement()->m_kPosition.x; break;
            case 'Y': fResult = DAT_007cebec->GetPlacement()->m_kPosition.y; break;
            case 'Z': fResult = DAT_007cebec->GetPlacement()->m_kPosition.z; break;
            }
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x00E].m_pcName, fResult);
        }
        break;
    }
    case 0x100C: {   // 0x00506dd2
        // GetAngle
        switch (cCharParam) {
        case 'X':
            fResult = DAT_007cebec->GetAttachedOrientation().x * 57.295776f;
            break;
        case 'Y':
            fResult = DAT_007cebec->GetAttachedOrientation().y * 57.295776f;
            break;
        case 'Z':
            fResult = DAT_007cebec->GetAttachedOrientation().z * 57.295776f;
            break;
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x00C].m_pcName, fResult);
        }
        break;
    }
    case 0x100D: {   // 0x00506e55
        // SetAngle
        switch (cCharParam) {
        case 'X':
            DAT_007cebec->GetOrCreateOrientationFromAttachment()->x = DAT_007cebac * 0.017453292f;
            break;
        case 'Y':
            DAT_007cebec->GetOrCreateOrientationFromAttachment()->y = DAT_007cebac * 0.017453292f;
            break;
        case 'Z':
            DAT_007cebec->GetOrCreateOrientationFromAttachment()->z = DAT_007cebac * 0.017453292f;
            break;
        }
        if (!pSceneNode) break;
        pSceneNode->SetLocalRotation(DAT_007cebec->GetRotationMatrix(1));
        if (!DAT_007cebec || !DAT_007cebec->GetAttachedAnimationData()) {
            pSceneNode->Update(0.0f, false, true);
        }
        break;
    }
    case 0x100F: {   // 0x00506ee5
        // GetStartingAngle
        switch (cCharParam) {
        case 'X': fResult = DAT_007cebec->GetPlacement()->m_kOrientation.x * 57.295776f; break;
        case 'Y': fResult = DAT_007cebec->GetPlacement()->m_kOrientation.y * 57.295776f; break;
        case 'Z': fResult = DAT_007cebec->GetPlacement()->m_kOrientation.z * 57.295776f; break;
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x00F].m_pcName, fResult);
        }
        break;
    }
    case 0x1010: {   // 0x00506f3b
        // SetAtStart
        if (!pSceneNode) break;
        NiMatrix3 kTurn;
        g_kScriptRotation = g_kIdentityMatrix;
        DAT_007cebec->SetAttachedPosition(DAT_007cebec->GetPlacement()->m_kPosition);
        DAT_007cebec->SetAttachedOrientation(DAT_007cebec->GetPlacement()->m_kOrientation);
        kTurn.MakeXRotation(DAT_007cebec->GetAttachedOrientation().x);
        g_kScriptRotation = kTurn * g_kScriptRotation;
        kTurn.MakeYRotation(DAT_007cebec->GetAttachedOrientation().y);
        g_kScriptRotation = kTurn * g_kScriptRotation;
        kTurn.MakeZRotation(DAT_007cebec->GetAttachedOrientation().z);
        g_kScriptRotation = kTurn * g_kScriptRotation;
        pSceneNode->SetLocalTranslate(DAT_007cebec->GetAttachedPosition());
        pSceneNode->SetLocalRotation(g_kScriptRotation);
        if (!DAT_007cebec || !DAT_007cebec->GetAttachedAnimationData()) {
            pSceneNode->Update(0.0f, false, true);
        }
        break;
    }
    case 0x1011: {   // 0x005070cd
        // GetCurrentTime
        fResult = g_pWorldController->m_pGvarGameHour->GetFloatValue();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x011].m_pcName, fResult);
        }
        break;
    }
    case 0x1012: {   // 0x00507103
        // GetSecondsPassed
        fResult = g_pWorldController->GetDeltaTime();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x012].m_pcName, fResult);
        }
        break;
    }
    case 0x1166: {   // 0x00507148
        // Fall
        if (!DAT_007cebec || !pMobile) break;
        pMobile->JumpingFalling(true);
        break;
    }
    case 0x1014: {   // 0x00507166
        // PlayGroup
        if (!DAT_007cebec || !DAT_007cebec->GetAttachedAnimationData()) break;
        if (pMobile) {
            if (!DAT_007a91c0) {
                pMobile->SetFlagBit28(false);
            } else {
                pMobile->SetFlagBit28(true);
            }
        }
        DAT_007cebec->GetAttachedAnimationData()->PlayAnimationGroupForIndex(DAT_007a91c0, 0, DAT_007cebe0, -1);
        if (!DAT_007cebdd) DAT_007cebec->SetObjectModified(true);
        break;
    }
    case 0x1015: {   // 0x005071bf
        // LoopGroup
        if (!DAT_007cebec || !DAT_007cebec->GetAttachedAnimationData()) break;
        if (pMobile) {
            if (!DAT_007a91c0) {
                pMobile->SetFlagBit28(false);
            } else {
                pMobile->SetFlagBit28(true);
            }
        }
        DAT_007cebec->GetAttachedAnimationData()->PlayAnimationGroupForIndex(DAT_007a91c0, 0, DAT_007cebe0, DAT_007cebd8);
        if (!DAT_007cebdd) DAT_007cebec->SetObjectModified(true);
        break;
    }
    case 0x1016: {   // 0x00507237
        // SkipAnim
        if (!DAT_007cebec || !DAT_007cebec->GetAttachedAnimationData()) break;
        DAT_007cebec->GetAttachedAnimationData()->AddFlags(0xFFFF);
        break;
    }
    case 0x1017: {   // 0x00507268
        // Activate
        if (!DAT_007cebec) break;
        DAT_007cebec->SetActionFlag(1);
        DAT_007cebec->SetActionFlag(2);
        DAT_007cebec->Activate(DAT_007cebec->GetActionReference(), 1);
        DAT_007cebec->ClearActionFlag(2);
        break;
    }
    case 0x1018: {   // 0x005072af
        // OnActivate
        if (!DAT_007cebec) break;
        fResult = DAT_007cebec->TestActionFlag(2);
        DAT_007cebec->ClearActionFlag(1);
        DAT_007cebec->ClearActionFlag(2);
        break;
    }
    case 0x1019: {   // 0x005072ee
        // StartCombat
        DAT_007cec04 = g_pScriptParamObject;
        if (!DAT_007cec04) break;
        if (((Reference*)DAT_007cec04)->m_kObjectType.Get() != 0x52464552 /* REFR */) break;
        if (((Reference*)DAT_007cec04)->GetPlacement()->m_pBaseObject->m_kObjectType.Get() != 0x5F43504E /* NPC_ */ &&
            ((Reference*)DAT_007cec04)->GetPlacement()->m_pBaseObject->m_kObjectType.Get() != 0x41455243 /* CREA */) {
            break;
        }
        if (!pMobile) break;
        MobileActor* pTarget = (MobileActor*)((Reference*)DAT_007cec04)->GetAttachedMobileObject();
        if (!pTarget) break;
        if (pMobile->GetFlagInCombat() && pMobile->GetTargetActorList()->Contains(pTarget)) break;
        pMobile->FUN_00556e50(true);
        int iState = pTarget->FUN_00556de0();
        if (iState == -1 || iState == 0) {
            pTarget->FUN_00556e50(false);
            pTarget->SetFlagAttacked(true);
        }
        pMobile->StartCombat(pTarget);
        break;
    }
    case 0x101A: {   // 0x005073c6
        // StopCombat
        if (!pMobile || !pMobile->GetFlagInCombat()) break;
        pMobile->StopAlliesFighting();
        break;
    }
    case 0x101B: {   // 0x005073e9
        // StartScript
        g_pWorldController->AddGlobalScript((Script*)g_pScriptParamObject, DAT_007cebec);
        break;
    }
    case 0x101C: {   // 0x00507401
        // StopScript
        g_pWorldController->RemoveGlobalScript((Script*)g_pScriptParamObject);
        break;
    }
    case 0x101D: {   // 0x00507418
        // ScriptRunning
        Script* pScript = (Script*)pObjectParam;
        if (!pScript) {
            if (DAT_007ce6f8[5] != 'M') break;
            pScript = *(Script**)&DAT_007ce6f8[7];
            if (!pScript) break;
        }
        fResult = g_pWorldController->IsGlobalScriptRunning(pScript);
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.0f", g_akScriptFunctions[0x01D].m_pcName, fResult);
        }
        break;
    }
    case 0x101F: {   // 0x0050748c
        // CellChanged
        fResult = g_pDataHandler->GetCellChanged();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.0f", g_akScriptFunctions[0x01F].m_pcName, fResult);
        }
        break;
    }
    case 0x1020: {   // 0x005074de
        // MenuMode
        fResult = g_pWorldController->GetMenuMode();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.0f", g_akScriptFunctions[0x020].m_pcName, fResult);
        }
        break;
    }
    case 0x1021: {   // 0x00507531
        // Random
        fResult = (float)(TES3_Rand(0) % (int)pObjectParam);
        break;
    }
    case 0x1022: {   // 0x00507550
        // AddTopic
        Dialogue* pTopic = (Dialogue*)g_pScriptParamObject;
        g_pWorldController->GetMobilePlayer()->AddTopic(pTopic);
        break;
    }
    case 0x11B0: {   // 0x0050756d
        // GetPCVisionBonus
        fResult = g_pWorldController->GetMobilePlayer()->GetNightEye();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x1B0].m_pcName, fResult);
        }
        break;
    }
    case 0x1023: case 0x1026: case 0x1029: case 0x102C: case 0x102F: case 0x1032: case 0x1035: case 0x1038: {   // 0x005075a4
        // GetStrength ... GetLuck
        if (!pMobile) break;
        fResult = pMobile->GetAttribute(((int)uiOpCode - 0x1023) / 3)->GetCurrent();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[iFunction].m_pcName, fResult);
        }
        break;
    }
    case 0x103B: case 0x103E: case 0x1041: case 0x1044: case 0x1047: case 0x104A: case 0x104D: case 0x1050: case 0x1053: case 0x1056: case 0x1059: case 0x105C: case 0x105F: case 0x1062: case 0x1065: case 0x1068: case 0x106B: case 0x106E: case 0x1071: case 0x1074: case 0x1077: case 0x107A: case 0x107D: case 0x1080: case 0x1083: case 0x1086: case 0x1089: {   // 0x00507614
        // GetBlock ... GetHandToHand
        if (!pMobile) break;
        fResult = pMobile->GetSkillStatistic(((int)uiOpCode - 0x103B) / 3)->GetCurrent();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[iFunction].m_pcName, fResult);
        }
        break;
    }
    case 0x108C: {   // 0x00507640
        // GetHealth
        if (pMobile) {
            fResult = pMobile->GetHealthStatistic()->GetCurrent();
        } else if (DAT_007cebec) {
            fResult = (float)DAT_007cebec->GetPlacement()->m_pBaseObject->GetDurability();
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x08C].m_pcName, fResult);
        }
        break;
    }
    case 0x1154: {   // 0x00507695
        // GetHealthGetRatio
        if (!pMobile) break;
        fResult = pMobile->GetHealthStatistic()->GetNormalized();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x154].m_pcName, fResult);
        }
        break;
    }
    case 0x108F: {   // 0x005076e5
        // GetMagicka
        if (!pMobile) break;
        fResult = pMobile->GetMagickaStatistic()->GetCurrent();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x08F].m_pcName, fResult);
        }
        break;
    }
    case 0x1092: {   // 0x0050771f
        // GetFatigue
        if (!pMobile) break;
        fResult = pMobile->GetFatigueStatistic()->GetCurrent();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x092].m_pcName, fResult);
        }
        break;
    }
    case 0x1095: {   // 0x00507759
        // GetReputation
        if (!DAT_007cebf4) break;
        if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
        fResult = (float)DAT_007cebf4->GetReputation();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x095].m_pcName, fResult);
        }
        break;
    }
    case 0x1098: {   // 0x005077af
        // GetDisposition
        if (!DAT_007cebf4) break;
        if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
        if (pMobile) {
            fResult = (float)((MobileNPC*)pMobile)->GetDisposition();
        } else {
            fResult = (float)((NPC*)DAT_007cebf4)->CalculateDisposition(true);
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x098].m_pcName, fResult);
        }
        break;
    }
    case 0x109B: {   // 0x0050781c
        // GetPCCrimeLevel
        fResult = (float)g_pWorldController->GetMobilePlayer()->GetBounty();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x09B].m_pcName, fResult);
        }
        break;
    }
    case 0x118A: {   // 0x00507870
        // GetPCSneaking
        if (!g_pWorldController->GetMobilePlayer()) break;
        fResult = g_pWorldController->GetMobilePlayer()->GetMovementSneaking() ? 1.0f : 0.0f;
        break;
    }
    case 0x118B: {   // 0x0050789c
        // GetPCRunning
        if (!g_pWorldController->GetMobilePlayer()) break;
        fResult = g_pWorldController->GetMobilePlayer()->GetMovementRunning() ? 1.0f : 0.0f;
        break;
    }
    case 0x118C: {   // 0x005078c8
        // GetPCJumping
        if (!g_pWorldController->GetMobilePlayer()) break;
        fResult = g_pWorldController->GetMobilePlayer()->GetMovementJumping() ? 1.0f : 0.0f;
        break;
    }
    case 0x118D: {   // 0x005078f4
        // GetScale
        if (!DAT_007cebec) break;
        fResult = DAT_007cebec->GetScale();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x18D].m_pcName, fResult);
        }
        break;
    }
    case 0x118E: {   // 0x00507929
        // SetScale
        if (!DAT_007cebec) break;
        float fScale = DAT_007cebac;
        DAT_007cebec->SetScale(fScale, false);
        if (!DAT_007cebdd) DAT_007cebec->SetObjectModified(true);
        break;
    }
    case 0x118F: {   // 0x0050794a
        // ModScale
        if (!DAT_007cebec) break;
        double dScale = DAT_007cebec->GetScale() + DAT_007cebac;
        DAT_007cebec->SetScale((float)dScale, false);
        if (!DAT_007cebdd) DAT_007cebec->SetObjectModified(true);
        break;
    }
    case 0x1190: {   // 0x00507979
        // GetWaterLevel
        fResult = g_pDataHandler->GetCurrentCell()->GetWaterLevel();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x190].m_pcName, fResult);
        }
        break;
    }
    case 0x1191: {   // 0x005079b0
        // SetWaterLevel
        Cell* pCell = g_pDataHandler->GetCurrentCell();
        float fOldLevel = pCell->GetWaterLevel();
        float fNewLevel = DAT_007cebac;
        pCell->SetWaterLevel(fNewLevel);
        g_pDataHandler->UpdateWater();
        AdjustActorsForWaterLevel(fNewLevel - fOldLevel);
        break;
    }
    case 0x1192: {   // 0x00507a00
        // ModWaterLevel
        Cell* pCell = g_pDataHandler->GetCurrentCell();
        pCell->SetWaterLevel(pCell->GetWaterLevel() + DAT_007cebac);
        g_pDataHandler->UpdateWater();
        AdjustActorsForWaterLevel(DAT_007cebac);
        break;
    }
    case 0x1193: {   // 0x00507a44
        // EnableLevitation
        g_pWorldController->m_bFlagLevitationDisabled = false;
        if (DAT_007cebdc) ConsolePrintf(g_pWorldController, "Levitate : Enabled");
        break;
    }
    case 0x1194: {   // 0x00507a76
        // DisableLevitation
        g_pWorldController->m_pMagicInstanceController->RemoveSpellsByEffect(
            g_pWorldController->GetMobilePlayer()->GetReference(), 10, 100);
        if (g_pWorldController->GetMobilePlayer()->GetEffectAttribute(0x11)) {
            g_pWorldController->GetMobilePlayer()->SetEffectAttribute(0x11, 0);
            g_pWorldController->GetMobilePlayer()->SetLevitating(false);
            if (!g_pWorldController->GetMobilePlayer()->GetMovementFlying() &&
                !g_pWorldController->GetMobilePlayer()->GetMovementSwimming()) {
                g_pWorldController->GetMobilePlayer()->JumpingFalling(true);
            }
        }
        g_pWorldController->m_bFlagLevitationDisabled = true;
        if (DAT_007cebdc) ConsolePrintf(g_pWorldController, "Levitate : Disabled");
        break;
    }
    case 0x1197: {   // 0x00507b4f
        // GetWeaponType
        fResult = -1.0f;
        if (pMobile) {
            EquipmentStack* pStack = pMobile->GetActorBase()->GetEquippedWeapon();
            if (pStack) {
                fResult = (float)((Weapon*)pStack->m_pObject)->GetWeaponData()->m_cWeaponType;
            }
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x197].m_pcName, fResult);
        }
        break;
    }
    case 0x1198: {   // 0x00507ba5
        // GetArmorType
        fResult = -1.0f;
        if (pMobile) {
            int iSlot = (int)pObjectParam;
            if (iSlot >= 0 && (float)iSlot < 11.0f) {
                Actor* pActor = pMobile->GetActorBase();
                EquipmentStack* pStack = pActor->GetEquippedArmorBySlot(iSlot);
                if (pStack) {
                    fResult = (float)((Armor*)pStack->m_pObject)->GetWeightClass();
                }
            }
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x198].m_pcName, fResult);
        }
        break;
    }
    case 0x1199: {   // 0x00507c24
        // HasItemEquipped
        if (pMobile) {
            Actor* pActor = pMobile->GetActorBase();
            BaseObject* pItem = pObjectParam;
            if (pItem || (pItem = (BaseObject*)g_pScriptParamObject) != 0) {
                if (pActor->GetEquippedItem(pItem)) fResult = 1.0f;
            }
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x199].m_pcName, fResult);
        }
        break;
    }
    case 0x10A2: case 0x10A5: case 0x10A8: case 0x10AB: case 0x10AE: case 0x10B1: case 0x10B4: case 0x10B7: case 0x10BA: case 0x10BD: case 0x10C0: case 0x10C3: case 0x10C6: {   // 0x00507c76
        // GetAttackBonus ... GetBlindness
        if (!pMobile) break;
        fResult = (float)pMobile->GetEffectAttribute(((int)uiOpCode - 0x10A2) / 3);
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[iFunction].m_pcName, fResult);
        }
        break;
    }
    case 0x1167: case 0x116A: case 0x116D: case 0x1170: case 0x1173: case 0x1176: case 0x1179: case 0x117C: case 0x117F: case 0x1182: case 0x1185: {   // 0x00507cd3
        // GetWaterBreathing ... GetSuperJump
        if (!pMobile) break;
        fResult = (float)pMobile->GetEffectAttribute(((int)uiOpCode - 0x1167) / 3 + 13);
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[iFunction].m_pcName, fResult);
        }
        break;
    }
    case 0x1024: case 0x1027: case 0x102A: case 0x102D: case 0x1030: case 0x1033: case 0x1036: case 0x1039: {   // 0x00507d06
        // SetStrength ... SetLuck
        if (!pMobile) break;
        int iAttribute = ((int)uiOpCode - 0x1024) / 3;
        pMobile->GetAttribute(iAttribute)->SetBaseAndCurrent(DAT_007cebac);
        pMobile->CalcDerivedStats(pMobile->GetAttribute(iAttribute));
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            UI_UpdateEncumbrance();
            UI_UpdatePlayerAttribute(pMobile->GetAttribute(iAttribute)->GetCurrent(), iAttribute);
        }
        break;
    }
    case 0x103C: case 0x103F: case 0x1042: case 0x1045: case 0x1048: case 0x104B: case 0x104E: case 0x1051: case 0x1054: case 0x1057: case 0x105A: case 0x105D: case 0x1060: case 0x1063: case 0x1066: case 0x1069: case 0x106C: case 0x106F: case 0x1072: case 0x1075: case 0x1078: case 0x107B: case 0x107E: case 0x1081: case 0x1084: case 0x1087: case 0x108A: {   // 0x00507d85
        // SetBlock ... SetHandToHand
        if (!pMobile) break;
        pMobile->GetSkillStatistic(((int)uiOpCode - 0x103C) / 3)->SetBaseAndCurrent(DAT_007cebac);
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) UI_UpdateStatsPane();
        break;
    }
    case 0x108D: {   // 0x00507dc1
        // SetHealth
        if (DAT_007cec0c != 1 && DAT_007cebec) {
            if (!DAT_007cebec->GetAttachedItemData() || DAT_007cebec->GetAttachedItemData()->m_pScript != this) {
                int iOldHealth = DAT_007cebec->GetPlacement()->m_pBaseObject->GetDurability();
                DAT_007cebec->GetPlacement()->m_pBaseObject->SetDurability((int)DAT_007cebac);
                if (iOldHealth != DAT_007cebec->GetPlacement()->m_pBaseObject->GetDurability()) {
                    DAT_007cebec->GetPlacement()->m_pBaseObject->SetObjectModified(true);
                    if (DAT_007cebec->GetPlacement()->m_pBaseObject->IsActorInstance()) {
                        ((Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject)->GetBaseActor()->SetObjectModified(true);
                    }
                }
            }
        }
        if (!pMobile) break;
        pMobile->GetHealthStatistic()->SetBaseAndCurrent(DAT_007cebac);
        if (pMobile->GetHealthStatistic()->GetCurrent() <= 1.0f && !pMobile->IsDyingOrDeadAnim()) {
            if (pMobile->IsActive()) pMobile->GetAnimationController()->OnActorDeath();
            pMobile->RetireMagic();
            ((ShadowManager*)g_pWorldController->m_pShadowManager)->FUN_004350a0();
            ((ShadowManager*)g_pWorldController->m_pShadowManager)->FUN_00435110();
            pMobile->Simulate();
            pMobile->m_kActionData.SetAnimStateAttack(0x12);
            pMobile->GetHealthStatistic()->SetCurrentCapped(0.0f, true);
            pMobile->FUN_0052d360(0);
            if (pMobile->IsActive()) pMobile->PlayVoiceover(4);
        }
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            UpdateHealthFillBar(pMobile->GetHealthStatistic()->GetCurrent(), pMobile->GetHealthStatistic()->GetBase());
        }
        break;
    }
    case 0x1090: {   // 0x00507fb0
        // SetMagicka
        if (!pMobile) break;
        pMobile->GetMagickaStatistic()->SetBaseAndCurrent(DAT_007cebac);
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            UpdateMagickaFillBar(pMobile->GetMagickaStatistic()->GetCurrent(), pMobile->GetMagickaStatistic()->GetBase());
        }
        break;
    }
    case 0x1093: {   // 0x00508012
        // SetFatigue
        if (!pMobile) break;
        pMobile->GetFatigueStatistic()->SetBaseAndCurrent(DAT_007cebac);
        if (pMobile->GetFatigueStatistic()->GetCurrent() <= 0.0f) {
            pMobile->m_kActionData.SetAnimStateAttack(0x0F);
            pMobile->GetReference()->SetActionFlag(0x20);
        }
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            UpdateFatigueFillBar(pMobile->GetFatigueStatistic()->GetCurrent(), pMobile->GetFatigueStatistic()->GetBase());
        }
        break;
    }
    case 0x1096: {   // 0x00508051
        // SetReputation
        if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
        DAT_007cebf4->SetReputation((int)DAT_007cebac);
        if (!DAT_007cebdd) DAT_007cebf4->SetObjectModified(true);
        if (pMobileNPC && pMobileNPC->GetActorType() == 2) UI_UpdateStatsPane();
        break;
    }
    case 0x1099: {   // 0x005080ad
        // SetDisposition
        if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
        DAT_007cebf4->SetDispositionRaw((int)DAT_007cebac);
        if (!DAT_007cebdd) DAT_007cebf4->SetObjectModified(true);
        Element* pMenu = UI_FindMenu(g_idMenuDialog);
        if (pMenu && pMobileNPC && UI_GetServiceActor() == pMobile) {
            pMenu->SetPropertyInt(g_idMenuDialog_start_disposition, pMobileNPC->GetDispositionRaw());
            UI_UpdateDialogDisposition();
        }
        break;
    }
    case 0x109C: {   // 0x005080ee
        // SetPCCrimeLevel
        g_pWorldController->GetMobilePlayer()->SetBounty((int)DAT_007cebac);
        break;
    }
    case 0x10A3: case 0x10A6: case 0x10A9: case 0x10AC: case 0x10AF: case 0x10B2: case 0x10B5: case 0x10B8: case 0x10BB: case 0x10BE: case 0x10C1: case 0x10C4: case 0x10C7: {   // 0x00508111
        // SetAttackBonus ... SetBlindness
        if (!pMobile) break;
        pMobile->SetEffectAttribute(((int)uiOpCode - 0x10A3) / 3, (int)DAT_007cebac);
        break;
    }
    case 0x1168: case 0x116B: case 0x116E: case 0x1171: case 0x1174: case 0x1177: case 0x117A: case 0x117D: case 0x1180: case 0x1183: case 0x1186: {   // 0x00508149
        // SetWaterBreathing ... SetSuperJump
        if (!pMobile) break;
        pMobile->SetEffectAttribute(((int)uiOpCode - 0x1168) / 3 + 13, (int)DAT_007cebac);
        break;
    }
    case 0x11B1: {   // 0x00508183
        // SetPCVisionBonus
        g_pWorldController->GetMobilePlayer()->SetNightEye(DAT_007cebac);
        break;
    }
    case 0x11B2: {   // 0x0050818c
        // ModPCVisionBonus
        float fNightEye = g_pWorldController->GetMobilePlayer()->GetNightEye() + DAT_007cebac;
        g_pWorldController->GetMobilePlayer()->SetNightEye(fNightEye);
        break;
    }
    case 0x1025: case 0x1028: case 0x102B: case 0x102E: case 0x1031: case 0x1034: case 0x1037: case 0x103A: {   // 0x005081c4
        // ModStrength ... ModLuck
        if (!pMobile) break;
        ((SkillStatistic*)pMobile->GetAttribute(((int)uiOpCode - 0x1025) / 3))->ModSkillCapped(DAT_007cebac, true, true);
        int iAttribute = ((int)uiOpCode - 0x1024) / 3;
        pMobile->CalcDerivedStats(pMobile->GetAttribute(iAttribute));
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            UI_UpdateEncumbrance();
            UI_UpdatePlayerAttribute(pMobile->GetAttribute(iAttribute)->GetCurrent(), iAttribute);
        }
        break;
    }
    case 0x103D: case 0x1040: case 0x1043: case 0x1046: case 0x1049: case 0x104C: case 0x104F: case 0x1052: case 0x1055: case 0x1058: case 0x105B: case 0x105E: case 0x1061: case 0x1064: case 0x1067: case 0x106A: case 0x106D: case 0x1070: case 0x1073: case 0x1076: case 0x1079: case 0x107C: case 0x107F: case 0x1082: case 0x1085: case 0x1088: case 0x108B: {   // 0x00508218
        // ModBlock ... ModHandToHand
        if (!pMobile) break;
        pMobile->GetSkillStatistic(((int)uiOpCode - 0x103D) / 3)->ModSkillCapped(DAT_007cebac, true, true);
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) UI_UpdateStatsPane();
        break;
    }
    case 0x108E: {   // 0x00508258
        // ModHealth
        if (!pMobile) break;
        ((SkillStatistic*)pMobile->GetHealthStatistic())->ModSkillCapped(DAT_007cebac, true, false);
        if (pMobile->GetHealthStatistic()->GetCurrent() <= 1.0f) {
            if (pMobile->IsActive()) pMobile->GetAnimationController()->OnActorDeath();
            ActionData* pAction = &pMobile->m_kActionData;
            pAction->SetAnimStateAttack(0x12);
            pAction->SetAIBehaviorState(0x0F);
            pMobile->GetHealthStatistic()->SetCurrentCapped(0.0f, true);
            pMobile->FUN_0052d360(0);
            if (pMobile->IsActive()) pMobile->PlayVoiceover(4);
        }
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            UpdateHealthFillBar(pMobile->GetHealthStatistic()->GetCurrent(), pMobile->GetHealthStatistic()->GetBase());
        }
        break;
    }
    case 0x1091: {   // 0x00508338
        // ModMagicka
        if (!pMobile) break;
        ((SkillStatistic*)pMobile->GetMagickaStatistic())->ModSkillCapped(DAT_007cebac, true, false);
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            UpdateMagickaFillBar(pMobile->GetMagickaStatistic()->GetCurrent(), pMobile->GetMagickaStatistic()->GetBase());
        }
        break;
    }
    case 0x1094: {   // 0x0050835e
        // ModFatigue
        if (!pMobile) break;
        ((SkillStatistic*)pMobile->GetFatigueStatistic())->ModSkillCapped(DAT_007cebac, false, false);
        if (pMobile->GetFatigueStatistic()->GetCurrent() <= 0.0f) {
            pMobile->m_kActionData.SetAnimStateAttack(0x0F);
            pMobile->GetReference()->SetActionFlag(0x20);
        }
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            UpdateFatigueFillBar(pMobile->GetFatigueStatistic()->GetCurrent(), pMobile->GetFatigueStatistic()->GetBase());
        }
        break;
    }
    case 0x1132: {   // 0x00508383
        // ModCurrentHealth
        if (!pMobile) break;
        pMobile->GetHealthStatistic()->ModCurrentWithCaps(DAT_007cebac, true, true, false);
        if (pMobile->GetHealthStatistic()->GetCurrent() <= 1.0f) {
            if (pMobile->IsActive()) pMobile->GetAnimationController()->OnActorDeath();
            ActionData* pAction = &pMobile->m_kActionData;
            pAction->SetAnimStateAttack(0x12);
            pAction->SetAIBehaviorState(0x0F);
            pMobile->GetHealthStatistic()->SetCurrentCapped(0.0f, true);
            pMobile->FUN_0052d360(0);
            if (pMobile->IsActive()) pMobile->PlayVoiceover(4);
        }
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            UpdateHealthFillBar(pMobile->GetHealthStatistic()->GetCurrent(), pMobile->GetHealthStatistic()->GetBase());
        }
        break;
    }
    case 0x1133: {   // 0x00508465
        // ModCurrentMagicka
        if (!pMobile) break;
        pMobile->GetMagickaStatistic()->ModCurrentWithCaps(DAT_007cebac, true, true, false);
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            UpdateMagickaFillBar(pMobile->GetMagickaStatistic()->GetCurrent(), pMobile->GetMagickaStatistic()->GetBase());
        }
        break;
    }
    case 0x1134: {   // 0x005084cd
        // ModCurrentFatigue
        if (!pMobile) break;
        pMobile->GetFatigueStatistic()->ModCurrentWithCaps(DAT_007cebac, false, true, false);
        if (pMobile->GetFatigueStatistic()->GetCurrent() <= 0.0f) {
            pMobile->m_kActionData.SetAnimStateAttack(0x0F);
            pMobile->GetReference()->SetActionFlag(0x20);
        }
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            UpdateFatigueFillBar(pMobile->GetFatigueStatistic()->GetCurrent(), pMobile->GetFatigueStatistic()->GetBase());
        }
        break;
    }
    case 0x1097: {   // 0x0050856b
        // ModReputation
        if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
        DAT_007cebf4->ModReputation((int)DAT_007cebac);
        if (!DAT_007cebdd) DAT_007cebf4->SetObjectModified(true);
        if (pMobileNPC && pMobileNPC->GetActorType() == 2) UI_UpdateStatsPane();
        break;
    }
    case 0x109A: {   // 0x005085d2
        // ModDisposition
        if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
        if (pMobileNPC) {
            pMobileNPC->ModInstanceDisposition((int)DAT_007cebac);
        } else {
            DAT_007cebf4->ModDisposition((int)DAT_007cebac);
        }
        if (!DAT_007cebdd) DAT_007cebf4->SetObjectModified(true);
        Element* pMenu = UI_FindMenu(g_idMenuDialog);
        if (pMenu && pMobileNPC && UI_GetServiceActor() == pMobile) {
            pMenu->SetPropertyInt(g_idMenuDialog_start_disposition, pMobileNPC->GetDispositionRaw());
            UI_UpdateDialogDisposition();
        }
        break;
    }
    case 0x109D: {   // 0x00508688
        // ModPCCrimeLevel
        g_pWorldController->GetMobilePlayer()->ModBounty((int)DAT_007cebac);
        break;
    }
    case 0x109E: {   // 0x005086ab
        // SameFaction
        if (!DAT_007cebf4) break;
        if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
        if (DAT_007cebf4->GetFaction()) {
            fResult = DAT_007cebf4->GetFaction()->GetPlayerJoined();
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x09E].m_pcName, fResult);
        }
        break;
    }
    case 0x109F: {   // 0x0050871a
        // PCExpelled
        Faction* pFaction;
        if (pObjectParam) {
            pFaction = (Faction*)pObjectParam;
        } else if (DAT_007cebb8) {
            pFaction = (Faction*)g_pScriptParamObject;
        } else {
            if (!DAT_007cebf4) break;
            if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
            pFaction = DAT_007cebf4->GetFaction();
        }
        if (!pFaction) break;
        fResult = pFaction->GetPlayerExpelled();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x09F].m_pcName, fResult);
        }
        break;
    }
    case 0x10A4: case 0x10A7: case 0x10AA: case 0x10AD: case 0x10B0: case 0x10B3: case 0x10B6: case 0x10B9: case 0x10BC: case 0x10BF: case 0x10C2: case 0x10C5: case 0x10C8: {   // 0x0050879e
        // ModAttackBonus ... ModBlindness
        if (!pMobile) break;
        pMobile->ModEffectAttribute(((int)uiOpCode - 0x10A4) / 3, (int)DAT_007cebac, false);
        break;
    }
    case 0x1169: case 0x116C: case 0x116F: case 0x1172: case 0x1175: case 0x1178: case 0x117B: case 0x117E: case 0x1181: case 0x1184: case 0x1187: {   // 0x005087d8
        // ModWaterBreathing ... ModSuperJump
        if (!pMobile) break;
        pMobile->ModEffectAttribute(((int)uiOpCode - 0x1169) / 3 + 13, (int)DAT_007cebac, false);
        break;
    }
    case 0x10C9: {   // 0x00508814
        // Choice
        UI_SelectDialogueMenuTopic((const char*)&g_pScriptParamObject);
        break;
    }
    case 0x10CA: {   // 0x00508826
        // Goodbye
        sprintf(pcBuffer, "%s, 1", (const char*)g_pWorldController->GetGameSettingValue(0x43));
        UI_SelectDialogueMenuTopic(pcBuffer);
        break;
    }
    case 0x10CB: {   // 0x00508852
        // ClearInfoActor
        if (DAT_007cebfc) DAT_007cebfc->SetFirstHeardFrom(0);
        break;
    }
    case 0x10CC: {   // 0x0050886c
        // Journal
        Dialogue* pDialogue = (Dialogue*)g_pScriptParamObject;
        bool bAdded;
        if (pMobile) {
            bAdded = pDialogue->AddToJournal(DAT_007cebb4, pMobile);
        } else {
            bAdded = pDialogue->AddToJournal(DAT_007cebb4, g_pWorldController->GetMobilePlayer());
        }
        if (bAdded && !UI_FindMenu(g_idMenuDialog)) {
            UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(0x1E0), 0, true);
        }
        break;
    }
    case 0x11AA: {   // 0x005088dc
        // SetJournalIndex
        ((Dialogue*)g_pScriptParamObject)->SetJournalIndex(DAT_007cebb4);
        break;
    }
    case 0x10CD: {   // 0x005088f3
        // GetJournalIndex
        Dialogue* pDialogue = (Dialogue*)pObjectParam;
        if (!pDialogue) pDialogue = (Dialogue*)g_pScriptParamObject;
        fResult = (float)pDialogue->GetJournalIndex();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0CD].m_pcName, fResult);
        }
        break;
    }
    case 0x10CE: {   // 0x00508932
        // RaiseRank
        if (!DAT_007cebf4) break;
        if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
        if (((NPCInstance*)DAT_007cebf4)->GetStats()->m_ucFactionRank >= 9) break;
        if (!DAT_007cebdd) DAT_007cebf4->SetObjectModified(true);
        ((NPCInstance*)DAT_007cebf4)->GetStats()->m_ucFactionRank++;
        break;
    }
    case 0x10CF: {   // 0x00508992
        // LowerRank
        if (!DAT_007cebf4) break;
        if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
        if (!((NPCInstance*)DAT_007cebf4)->GetStats()->m_ucFactionRank) break;
        if (!DAT_007cebdd) DAT_007cebf4->SetObjectModified(true);
        ((NPCInstance*)DAT_007cebf4)->GetStats()->m_ucFactionRank--;
        break;
    }
    case 0x10D0: {   // 0x005089f3
        // PCRaiseRank
        Faction* pFaction;
        if (pObjectParam) {
            pFaction = (Faction*)pObjectParam;
        } else if (DAT_007cebb8) {
            pFaction = (Faction*)g_pScriptParamObject;
        } else {
            if (!DAT_007cebf4) break;
            if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
            pFaction = DAT_007cebf4->GetFaction();
        }
        if (!pFaction) break;
        pFaction->PromotePlayer();
        UI_UpdateStatsPane();
        break;
    }
    case 0x10D1: {   // 0x00508a4e
        // PCLowerRank
        Faction* pFaction;
        if (pObjectParam) {
            pFaction = (Faction*)pObjectParam;
        } else if (DAT_007cebb8) {
            pFaction = (Faction*)g_pScriptParamObject;
        } else {
            if (!DAT_007cebf4) break;
            if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
            pFaction = DAT_007cebf4->GetFaction();
        }
        if (!pFaction) break;
        pFaction->DemotePlayer();
        break;
    }
    case 0x10D2: {   // 0x00508aa4
        // PCExpell
        Faction* pFaction;
        if (pObjectParam) {
            pFaction = (Faction*)pObjectParam;
        } else if (DAT_007cebb8) {
            pFaction = (Faction*)g_pScriptParamObject;
        } else {
            if (!DAT_007cebf4) break;
            if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
            pFaction = DAT_007cebf4->GetFaction();
        }
        if (!pFaction) break;
        pFaction->SetPlayerExpelled(true);
        break;
    }
    case 0x10D3: {   // 0x00508afc
        // PCClearExpelled
        Faction* pFaction;
        if (pObjectParam) {
            pFaction = (Faction*)pObjectParam;
        } else if (DAT_007cebb8) {
            pFaction = (Faction*)g_pScriptParamObject;
        } else {
            if (!DAT_007cebf4) break;
            if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
            pFaction = DAT_007cebf4->GetFaction();
        }
        if (!pFaction) break;
        pFaction->SetPlayerExpelled(false);
        break;
    }
    case 0x10D4: {   // 0x00508b54
        // AddItem
        BaseObject* pItem = (BaseObject*)g_pScriptParamObject;
        if (!DAT_007cebec) break;
        int iType = DAT_007cebec->GetPlacement()->m_pBaseObject->m_kObjectType.Get();
        if (iType != 0x41455243 /* CREA */ && iType != 0x544E4F43 /* CONT */ && iType != 0x5F43504E /* NPC_ */) break;
        ((Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject)->AddItem(pItem, DAT_007cebb4, 0);
        if (DAT_007cebec == g_pWorldController->GetMobilePlayer()->GetReference()) {
            g_pWorldController->m_pInventoryData->ClearIcons(2);
            g_pWorldController->m_pInventoryData->AddInventoryItems(
                g_pWorldController->GetMobilePlayer()->GetNPCInstance()->GetInventory(), 2);
            UI_UpdateInventoryTiles();
            UI_UpdateEncumbrance();
            if (!UI_FindMenu(g_idMenuDialog)) break;
            if (DAT_007cebb4 > 1) {
                sprintf(pcBuffer, (const char*)g_pWorldController->GetGameSettingValue(0x23A), DAT_007cebb4, pItem->GetName());
            } else {
                sprintf(pcBuffer, (const char*)g_pWorldController->GetGameSettingValue(0x239), pItem->GetName());
            }
            UI_ShowMessageBox(pcBuffer, 0, true);
        } else if (DAT_007cebec->GetPlacement()->m_pBaseObject->m_kObjectType.Get() == 0x5F43504E /* NPC_ */) {
            iType = pItem->m_kObjectType.Get();
            if (iType == 0x4F4D5241 /* ARMO */ || iType == 0x544F4C43 /* CLOT */) {
                DAT_007cebec->GetPlacement()->m_pBaseObject->ReevaluateEquipment();
                DAT_007cebec->UpdateBipedParts();
            }
        }
        break;
    }
    case 0x10D5: {   // 0x00508d06
        // RemoveItem
        if (!DAT_007cebec) break;
        BaseObject* pItem = (BaseObject*)g_pScriptParamObject;
        Actor* pActor = (Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject;
        EquipmentStack* pEquipped = pActor->GetEquippedItem(pItem);
        for (i = 0; i < DAT_007cebb4; i++) pActor->RemoveOneItem(pItem);
        int iType = DAT_007cebec->GetPlacement()->m_pBaseObject->m_kObjectType.Get();
        if (iType != 0x41455243 /* CREA */ && iType != 0x5F43504E /* NPC_ */) break;
        if (pEquipped && pMobile) {
            pMobile->GetReference()->UpdateBipedParts();
            if (pMobile->GetReference()->GetAttachedAnimationData()) {
                pMobile->GetReference()->GetAttachedAnimationData()->UpdateTextKeys(0);
            }
        }
        if (pActor != g_pWorldController->GetMobilePlayer()->GetNPCInstance()) break;
        if (pEquipped) {
            g_pWorldController->GetMobilePlayer()->GetFirstPersonReference()->UpdateBipedParts();
            if (g_pWorldController->GetMobilePlayer()->GetFirstPersonReference()->GetAttachedAnimationData()) {
                g_pWorldController->GetMobilePlayer()->GetFirstPersonReference()->GetAttachedAnimationData()->UpdateTextKeys(0);
            }
        }
        if (UI_FindMenu(g_idMenuDialog)) {
            if (DAT_007cebb4 > 1) {
                sprintf(pcBuffer, (const char*)g_pWorldController->GetGameSettingValue(0x23C), DAT_007cebb4, pItem->GetName());
            } else {
                sprintf(pcBuffer, (const char*)g_pWorldController->GetGameSettingValue(0x23B), pItem->GetName());
            }
            UI_ShowMessageBox(pcBuffer, 0, true);
        }
        UI_ShowItemRemovedMessage(pItem, 0, DAT_007cebb4);
        if (pItem->GetEnchantment()) UI_UpdateContainerContents(0);
        UI_UpdateEncumbrance();
        break;
    }
    case 0x10D7: {   // 0x00508edc
        // GetPCFacRep
        Faction* pFaction;
        if (DAT_007cebb8) {
            pFaction = (Faction*)g_pScriptParamObject;
        } else {
            if (!pMobileNPC) break;
            pFaction = pMobileNPC->GetReference()->GetPlacement()->m_pBaseObject->GetFaction();
        }
        if (!pFaction) break;
        fResult = (float)pFaction->GetPlayerReputation();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0D7].m_pcName, fResult);
        }
        break;
    }
    case 0x10D8: {   // 0x00508f47
        // SetPCFacRep
        Faction* pFaction;
        if (DAT_007cebb8) {
            pFaction = (Faction*)g_pScriptParamObject;
        } else {
            if (!pMobileNPC) break;
            pFaction = pMobileNPC->GetReference()->GetPlacement()->m_pBaseObject->GetFaction();
        }
        if (!pFaction) break;
        pFaction->SetPlayerReputation((int)DAT_007cebac);
        break;
    }
    case 0x10D9: {   // 0x00508f99
        // ModPCFacRep
        Faction* pFaction;
        if (DAT_007cebb8) {
            pFaction = (Faction*)g_pScriptParamObject;
        } else {
            if (!pMobileNPC) break;
            pFaction = pMobileNPC->GetReference()->GetPlacement()->m_pBaseObject->GetFaction();
        }
        if (!pFaction) break;
        pFaction->ModPlayerReputation((int)DAT_007cebac);
        break;
    }
    case 0x10DA: {   // 0x00508feb
        // Enable
        g_pScriptLocalVariables->m_bDisabled = 0;
        if (DAT_007cebec) {
            if (!DAT_007cebdd) DAT_007cebec->SetObjectModified(true);
            DAT_007cebec->SetDisabled(false);
        }
        if (!pSceneNode) break;
        if (!((NiAVObject*)pSceneNode)->GetAppCulled()) break;
        ((NiAVObject*)pSceneNode)->SetAppCulled(false);
        switch (DAT_007cebec->GetPlacement()->m_pBaseObject->m_kObjectType.Get()) {
        case 0x4847494C:   // LIGH
            if (DAT_007cebec) {
                g_pDataHandler->UpdateLightingForReference(DAT_007cebec);
                g_pDataHandler->SetDynamicLightingForReference(DAT_007cebec);
            }
            g_pDataHandler->UpdateCollisionGroupsForActiveCells(true);
            break;
        case 0x41455243:   // CREA
        case 0x5F43504E:   // NPC_
            g_pWorldController->m_pMobManager->AddMob(DAT_007cebec);
            DAT_007cebec->GetAttachedMobileObject()->EnterLeaveSimulationByDistance();
            break;
        default:
            g_pDataHandler->UpdateCollisionGroupsForActiveCells(true);
            break;
        }
        break;
    }
    case 0x10DB: {   // 0x005090db
        // Disable
        g_pScriptLocalVariables->m_bDisabled = 1;
        if (DAT_007cebec) {
            if (!DAT_007cebdd) DAT_007cebec->SetObjectModified(true);
            if (pMobile) pMobile->EnterLeaveSimulation(false);
            DAT_007cebec->SetDisabled(true);
            DAT_007cebec->DetachDynamicLightFromAffectedNodes();
            if (DAT_007cebec->GetPlacement()->m_pBaseObject->GetSound()) {
                g_pDataHandler->RemoveSound(DAT_007cebec->GetPlacement()->m_pBaseObject->GetSound(), DAT_007cebec);
            }
        }
        if (!pSceneNode) break;
        if (((NiAVObject*)pSceneNode)->GetAppCulled()) break;
        ((NiAVObject*)pSceneNode)->SetAppCulled(true);
        if (pMobile) {
            g_pWorldController->m_pMobManager->RemoveMob(DAT_007cebec);
        } else {
            g_pDataHandler->UpdateCollisionGroupsForActiveCells(true);
        }
        break;
    }
    case 0x10DC: {   // 0x005091a9
        // GetDisabled
        if (DAT_007cebec) {
            fResult = (float)DAT_007cebec->GetDisabled();
        } else {
            fResult = (float)g_pScriptLocalVariables->m_bDisabled;
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0DC].m_pcName, fResult);
        }
        break;
    }
    case 0x10DD: {   // 0x00509204
        // EnablePlayerControls
        g_pWorldController->GetMobilePlayer()->SetControlsDisabled(false);
        break;
    }
    case 0x10DE: {   // 0x00509208
        // DisablePlayerControls
        g_pWorldController->GetMobilePlayer()->SetControlsDisabled(true);
        break;
    }
    case 0x10DF: {   // 0x00509221
        // GetPlayerControlsDisabled
        fResult = (float)g_pWorldController->GetMobilePlayer()->GetControlsDisabled();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0DF].m_pcName, fResult);
        }
        break;
    }
    case 0x113F: {   // 0x00509265
        // EnablePlayerJumping
        g_pWorldController->GetMobilePlayer()->SetJumpingDisabled(false);
        break;
    }
    case 0x1140: {   // 0x00509269
        // DisablePlayerJumping
        g_pWorldController->GetMobilePlayer()->SetJumpingDisabled(true);
        break;
    }
    case 0x1141: {   // 0x00509282
        // GetPlayerJumpingDisabled
        fResult = (float)g_pWorldController->GetMobilePlayer()->GetJumpingDisabled();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x141].m_pcName, fResult);
        }
        break;
    }
    case 0x1142: {   // 0x005092db
        // EnablePlayerLooking
        g_pWorldController->GetMobilePlayer()->SetMouseLookDisabled(false);
        break;
    }
    case 0x1143: {   // 0x005092f4
        // DisablePlayerLooking
        g_pWorldController->GetMobilePlayer()->SetMouseLookDisabled(true);
        g_pWorldController->GetMobilePlayer()->SetFacing(0.0f);
        g_pWorldController->GetMobilePlayer()->GetAnimationController()->SetUnknown70(g_kIdentityMatrix);
        g_pWorldController->GetMobilePlayer()->GetAnimationController()->VirtualSlot0C();
        break;
    }
    case 0x1144: {   // 0x00509366
        // GetPlayerLookingDisabled
        fResult = (float)g_pWorldController->GetMobilePlayer()->GetMouseLookDisabled();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x144].m_pcName, fResult);
        }
        break;
    }
    case 0x114B: {   // 0x005093aa
        // EnableVanityMode
        g_pWorldController->GetMobilePlayer()->SetVanityDisabled(false);
        break;
    }
    case 0x114C: {   // 0x005093ae
        // DisableVanityMode
        g_pWorldController->GetMobilePlayer()->SetVanityDisabled(true);
        break;
    }
    case 0x114D: {   // 0x005093c7
        // GetVanityModeDisabled
        fResult = (float)g_pWorldController->GetMobilePlayer()->GetVanityDisabled();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x14D].m_pcName, fResult);
        }
        break;
    }
    case 0x1159: {   // 0x00509420
        // EnablePlayerFighting
        g_pWorldController->GetMobilePlayer()->SetAttackDisabled(false);
        break;
    }
    case 0x115A: {   // 0x00509424
        // DisablePlayerFighting
        g_pWorldController->GetMobilePlayer()->SetAttackDisabled(true);
        break;
    }
    case 0x115B: {   // 0x0050943d
        // GetPlayerFightingDisabled
        fResult = (float)g_pWorldController->GetMobilePlayer()->GetAttackDisabled();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x15B].m_pcName, fResult);
        }
        break;
    }
    case 0x115C: {   // 0x00509482
        // EnablePlayerMagic
        g_pWorldController->GetMobilePlayer()->SetMagicDisabled(false);
        break;
    }
    case 0x115D: {   // 0x00509486
        // DisablePlayerMagic
        g_pWorldController->GetMobilePlayer()->SetMagicDisabled(true);
        break;
    }
    case 0x115E: {   // 0x0050949f
        // GetPlayerMagicDisabled
        fResult = (float)g_pWorldController->GetMobilePlayer()->GetMagicDisabled();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x15E].m_pcName, fResult);
        }
        break;
    }
    case 0x10E0: {   // 0x005094e3
        // GetPCSleep
        fResult = (float)g_pWorldController->GetMobilePlayer()->GetSleeping();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0E0].m_pcName, fResult);
        }
        break;
    }
    case 0x10E1: {   // 0x0050953c
        // WakeUpPC
        if (g_pWorldController->GetMobilePlayer()->GetSleeping() || g_pWorldController->GetMobilePlayer()->GetWaiting()) {
            g_pWorldController->GetMobilePlayer()->WakeUp();
        }
        break;
    }
    case 0x10E5: {   // 0x00509583
        // ShowRestMenu
        if (!g_pWorldController->m_pMobManager->GetProcessManager()->CheckIfCanRest()) {
            UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(0x1FC), 0, true);
            break;
        }
        if (g_pWorldController->GetMobilePlayer()->GetBasePositionIsUnderwater()) {
            UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(0x1FB), 0, true);
            break;
        }
        if (pItemData && pItemData->m_pOwner) {
            NPCInstance* pPlayerBase = (NPCInstance*)g_pWorldController->GetMobilePlayer()->GetActorBase();
            if (((BaseObject*)pItemData->m_pOwner)->m_kObjectType.Get() == 0x5F43504E /* NPC_ */
                && (BaseObject*)pItemData->m_pOwner != (BaseObject*)pPlayerBase->GetBaseNPC()) {
                if (pItemData->m_pRequirement
                    && ((GlobalVariable*)pItemData->m_pRequirement)->GetFloatValue() != 0.0f) {
                    goto showRestMenu;
                }
            } else {
                if (((BaseObject*)pItemData->m_pOwner)->m_kObjectType.Get() != 0x54434146 /* FACT */) goto showRestMenu;
                Faction* pFaction = (Faction*)pItemData->m_pOwner;
                if (pFaction && pFaction->GetPlayerJoined()
                    && (int)pItemData->m_pRequirement <= ((Faction*)pItemData->m_pOwner)->GetEffectivePlayerRank()) {
                    goto showRestMenu;
                }
            }
            MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
            CrimeEvent kCrime;
            kCrime.m_pCriminal = (MobileActor*)pPlayer;
            kCrime.m_fTimestamp = (float)timeGetTime();
            kCrime.m_iType = 6;
            *(NiPoint3*)kCrime.m_afPosition = *pPlayer->GetReferencePosition();
            kCrime.m_strBountyKey = "trespass";
            kCrime.m_pVictim = (MobileActor*)pPlayer;
            if (((BaseObject*)pItemData->m_pOwner)->m_kObjectType.Get() == 0x54434146 /* FACT */) {
                kCrime.m_pVictimFaction = (Faction*)pItemData->m_pOwner;
            } else if (pItemData->m_pOwner) {
                kCrime.m_pVictimFaction = ((BaseObject*)pItemData->m_pOwner)->GetFaction();
            }
            if (g_pWorldController->m_pMobManager->GetProcessManager()->DetectPresence(kCrime.m_pCriminal, true)) {
                g_pWorldController->m_pMobManager->GetProcessManager()->CheckAlarmRadius(kCrime.m_pVictim, kCrime.m_pWitnesses);
                if (kCrime.m_pWitnesses->GetCount()) {
                    pPlayer->m_kCommittedCrimes.push_back(kCrime);
                }
                UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(0x23D), 0, true);
            } else {
                UI_ShowRestMenu(true);
            }
            break;
        }
    showRestMenu:
        UI_ShowRestMenu(true);
        break;
    }
    case 0x11BA: {   // 0x005097ea
        // PlaceAtMe
        if (!DAT_007cebec) break;
        for (i = 0; i < DAT_007cebb4; i++) {
            bool bPlaced = false;
            Reference* pReference = new Reference();
            Cell* pCell = g_pDataHandler->GetCurrentCell();
            PhysicalObject* pObject = (PhysicalObject*)g_pScriptParamObject;
            Vector3 kOrientation(DAT_007cebec->GetPlacement()->m_kOrientation);
            pReference->GetPlacement()->m_pBaseObject = pObject;
            pReference->GetSceneGraphNode();
            pObject = pReference->GetPlacement()->m_pBaseObject;
            PlacePosition kPosition;
            GetPlacePosition(&kPosition, DAT_007cebec, pObject, g_kScriptParamPosition.x, (short)g_kScriptParamPosition.y);
            g_pDataHandler->GetNonDynamicData()->PlaceReference(pObject, (NiPoint3*)&kPosition, (NiPoint3*)&kOrientation, bPlaced, pReference, pCell);
            pReference->FUN_004e7050();
            pCell->InsertReference(pReference);
            int iType = pReference->GetPlacement()->m_pBaseObject->m_kObjectType.Get();
            if (iType == 0x41455243 /* CREA */ || iType == 0x5F43504E /* NPC_ */) {
                g_pWorldController->m_pMobManager->AddMob(pReference);
                MobileObject* pMobileObject = pReference->GetAttachedMobileObject();
                if (pMobileObject && pMobileObject->IsActor()) pMobileObject->EnterLeaveSimulation(true);
            }
        }
        break;
    }
    case 0x10E6: {   // 0x0050994e
        // PlaceAtPC
        for (i = 0; i < DAT_007cebb4; i++) {
            bool bPlaced = false;
            Reference* pReference = new Reference();
            Cell* pCell = g_pDataHandler->GetCurrentCell();
            PhysicalObject* pObject = (PhysicalObject*)g_pScriptParamObject;
            Vector3 kOrientation(g_pWorldController->GetMobilePlayer()->GetReference()->GetPlacement()->m_kOrientation);
            pReference->GetPlacement()->m_pBaseObject = pObject;
            pReference->GetSceneGraphNode();
            pObject = pReference->GetPlacement()->m_pBaseObject;
            PlacePosition kPosition;
            GetPlacePositionNearPlayer(&kPosition, pObject, g_kScriptParamPosition.x, (short)g_kScriptParamPosition.y);
            g_pDataHandler->GetNonDynamicData()->PlaceReference(pObject, (NiPoint3*)&kPosition, (NiPoint3*)&kOrientation, bPlaced, pReference, pCell);
            pReference->FUN_004e7050();
            pCell->InsertReference(pReference);
            int iType = pReference->GetPlacement()->m_pBaseObject->m_kObjectType.Get();
            if (iType == 0x41455243 /* CREA */ || iType == 0x5F43504E /* NPC_ */) {
                g_pWorldController->m_pMobManager->AddMob(pReference);
                MobileObject* pMobileObject = pReference->GetAttachedMobileObject();
                if (pMobileObject && pMobileObject->IsActor()) pMobileObject->EnterLeaveSimulation(true);
            }
        }
        break;
    }
    case 0x1195: {   // 0x00509ab0
        // PlaceItem
        Cell* pCell = g_pDataHandler->GetCurrentCell();
        PhysicalObject* pObject = (PhysicalObject*)g_pScriptParamObject;
        if (!pObject) break;
        Reference* pReference = new Reference();
        NiPoint3 kUnused;
        float fAngle = DAT_007cebac * 0.017453292f;
        while (fAngle > 6.2831855f) fAngle -= 6.2831855f;
        while (fAngle < 0.0f) fAngle += 6.2831855f;
        pReference->GetPlacement()->m_kOrientation = NiPoint3(0.0f, 0.0f, fAngle);
        pReference->GetPlacement()->m_kPosition = g_kScriptParamPosition;
        pReference->GetPlacement()->m_pBaseObject = pObject;
        if (!pCell || (!pCell->IsInterior()
                       && ((int)g_kScriptParamPosition.x >> 13 != pCell->GetExteriorGridX()
                           || (int)g_kScriptParamPosition.y >> 13 != pCell->GetExteriorGridY()))) {
            pCell = g_pDataHandler->GetNonDynamicData()->GetCellByGrid((int)g_kScriptParamPosition.x >> 13,
                                                                        (int)g_kScriptParamPosition.y >> 13);
        }
        RelocateReference(pReference, pCell, &g_kScriptParamPosition, DAT_007cebac);
        pReference->FUN_004e7050();
        if (pReference->GetSceneNode()) {
            pReference->GetSceneNode()->Update(0.0f, false, true);
            pReference->GetSceneNode()->UpdateProperties();
            pReference->GetSceneNode()->UpdateEffects();
        }
        break;
    }
    case 0x1196: {   // 0x00509c0c
        // PlaceItemCell
        Cell* pCell = *(Cell**)pcSecondaryBuffer;
        PhysicalObject* pObject = (PhysicalObject*)g_pScriptParamObject;
        if (!pObject) break;
        Reference* pReference = new Reference();
        NiPoint3 kUnused;
        float fAngle = DAT_007cebac * 0.017453292f;
        while (fAngle > 6.2831855f) fAngle -= 6.2831855f;
        while (fAngle < 0.0f) fAngle += 6.2831855f;
        pReference->GetPlacement()->m_kOrientation = NiPoint3(0.0f, 0.0f, fAngle);
        pReference->GetPlacement()->m_kPosition = g_kScriptParamPosition;
        pReference->GetPlacement()->m_pBaseObject = pObject;
        if (!pCell || (!pCell->IsInterior()
                       && ((int)g_kScriptParamPosition.x >> 13 != pCell->GetExteriorGridX()
                           || (int)g_kScriptParamPosition.y >> 13 != pCell->GetExteriorGridY()))) {
            pCell = g_pDataHandler->GetNonDynamicData()->GetCellByGrid((int)g_kScriptParamPosition.x >> 13,
                                                                        (int)g_kScriptParamPosition.y >> 13);
        }
        RelocateReference(pReference, pCell, &g_kScriptParamPosition, DAT_007cebac);
        pReference->FUN_004e7050();
        if (pReference->GetSceneNode()) {
            pReference->GetSceneNode()->Update(0.0f, false, true);
            pReference->GetSceneNode()->UpdateProperties();
            pReference->GetSceneNode()->UpdateEffects();
        }
        break;
    }
    case 0x11A6: {   // 0x00509ddf
        // AddToLevCreature
        BaseObject* pCreature = *(BaseObject**)pcSecondaryBuffer;
        LeveledCreature* pList = (LeveledCreature*)g_pScriptParamObject;
        unsigned short usLevel = (unsigned short)(int)g_kScriptParamPosition.x;
        if (!pList) break;
        if (pList->InsertEntry(pCreature, usLevel)) pList->SetObjectModified(true);
        break;
    }
    case 0x11A7: {   // 0x00509e1d
        // RemoveFromLevCreature
        BaseObject* pCreature = *(BaseObject**)pcSecondaryBuffer;
        LeveledCreature* pList = (LeveledCreature*)g_pScriptParamObject;
        unsigned short usLevel = (unsigned short)(int)g_kScriptParamPosition.x;
        if (!pList) break;
        if (pList->RemoveEntry(pCreature, usLevel)) pList->SetObjectModified(true);
        break;
    }
    case 0x11A8: {   // 0x00509e5b
        // AddToLevItem
        BaseObject* pItem = *(BaseObject**)pcSecondaryBuffer;
        LeveledItem* pList = (LeveledItem*)g_pScriptParamObject;
        unsigned short usLevel = (unsigned short)(int)g_kScriptParamPosition.x;
        if (!pList) break;
        if (pList->InsertEntry(pItem, usLevel)) pList->SetObjectModified(true);
        break;
    }
    case 0x11A9: {   // 0x00509e99
        // RemoveFromLevItem
        BaseObject* pItem = *(BaseObject**)pcSecondaryBuffer;
        LeveledItem* pList = (LeveledItem*)g_pScriptParamObject;
        unsigned short usLevel = (unsigned short)(int)g_kScriptParamPosition.x;
        if (!pList) break;
        if (pList->RemoveEntry(pItem, usLevel)) pList->SetObjectModified(true);
        break;
    }
    case 0x10E7: {   // 0x00509ed7
        // Resurrect
        if (!pMobile || !DAT_007cebec) break;
        if (DAT_007cebec->GetDisabled()) break;
        pMobile->Resurrect(false);
        pMobile->EnterLeaveSimulationByDistance();
        break;
    }
    case 0x10E8: {   // 0x00509f09
        // ForceGreeting
        if (!pMobile) break;
        int iIndex;
        if (g_pWorldController->GetMobilePlayer()->GetFlagWerewolf()) {
            if (!GetLocalVarIndexAndType("AllowWerewolfForceGreeting", &iIndex)) break;
        }
        unsigned int uiSavedSize = m_kHeader.m_uiDataSize;
        int iSavedCounter = DAT_007cebb0;
        pMobile->StartDialogue();
        m_kHeader.m_uiDataSize = uiSavedSize;
        DAT_007cebb0 = iSavedCounter;
        break;
    }
    case 0x10E9: {   // 0x00509f70
        // GoToJail
        int iDays = g_pWorldController->GetMobilePlayer()->GetBounty() / g_pWorldController->GetGameSettingValue(0x474);
        g_pWorldController->GetMobilePlayer()->ServeJailTime(iDays);
        break;
    }
    case 0x10EA: {   // 0x00509fb3
        // HasSoulGem
        if (pMobile) {
            if (pObjectParam) {
                fResult = (float)((Actor*)pMobile->GetReference()->GetPlacement()->m_pBaseObject)->GetInventory()->CountItemDataByCondition((int)pObjectParam);
            } else {
                fResult = (float)((Actor*)pMobile->GetReference()->GetPlacement()->m_pBaseObject)->GetInventory()->CountItemDataByCondition((int)g_pScriptParamObject);
            }
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0EA].m_pcName, fResult);
        }
        break;
    }
    case 0x10EC: {   // 0x0050a035
        // RemoveSoulGem
        if (pMobile) {
            ((Actor*)pMobile->GetReference()->GetPlacement()->m_pBaseObject)->GetInventory()->RemoveItemByCondition(pMobile, (int)g_pScriptParamObject);
        }
        if (pMobile != (MobileActor*)g_pWorldController->GetMobilePlayer()) break;
        g_pWorldController->m_pInventoryData->ClearIcons(2);
        g_pWorldController->m_pInventoryData->AddInventoryItems(
            g_pWorldController->GetMobilePlayer()->GetNPCInstance()->GetInventory(), 2);
        UI_UpdateInventoryTiles();
        break;
    }
    case 0x10ED: {   // 0x0050a0b9
        // DropSoulGem
        if (!pMobile) break;
        ItemStack* pStack = ((Actor*)pMobile->GetReference()->GetPlacement()->m_pBaseObject)->GetInventory()->FindStackByCondition((int)g_pScriptParamObject);
        if (!pStack) break;
        ((Actor*)pMobile->GetReference()->GetPlacement()->m_pBaseObject)->GetInventory()->RemoveItemByCondition(pMobile, (int)g_pScriptParamObject);
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
            g_pWorldController->m_pInventoryData->ClearIcons(2);
            g_pWorldController->m_pInventoryData->AddInventoryItems(
                g_pWorldController->GetMobilePlayer()->GetNPCInstance()->GetInventory(), 2);
            UI_UpdateInventoryTiles();
        }
        bool bPlaced = false;
        Reference* pReference = new Reference();
        Cell* pCell = g_pDataHandler->GetCurrentInteriorCell();
        Vector3 kPosition(*g_pWorldController->GetMobilePlayer()->GetReferencePosition());
        Vector3 kOrientation(g_pWorldController->GetMobilePlayer()->GetReference()->GetPlacement()->m_kOrientation);
        g_pDataHandler->GetNonDynamicData()->PlaceReference((PhysicalObject*)pStack->m_pObject, (NiPoint3*)&kPosition, (NiPoint3*)&kOrientation, bPlaced, pReference, pCell);
        pReference->GetOrAddAttachedItemData();
        pReference->GetAttachedItemData()->m_iSoul = (int)g_pScriptParamObject;
        pCell->InsertReference(pReference);
        break;
    }
    case 0x10EB: {   // 0x0050a239
        // AddSoulGem
        if (!pMobile) break;
        ((Actor*)pMobile->GetReference()->GetPlacement()->m_pBaseObject)->GetInventory()->AddItemWithCondition(pMobile, (int)g_pScriptParamObject, *(BaseObject**)pcSecondaryBuffer);
        if (pMobile != (MobileActor*)g_pWorldController->GetMobilePlayer()) break;
        g_pWorldController->m_pInventoryData->ClearIcons(2);
        g_pWorldController->m_pInventoryData->AddInventoryItems(
            g_pWorldController->GetMobilePlayer()->GetNPCInstance()->GetInventory(), 2);
        UI_UpdateInventoryTiles();
        break;
    }
    case 0x10EE: {   // 0x0050a2c8
        // EnableTeleporting
        g_pWorldController->m_bFlagTeleportingDisabled = false;
        break;
    }
    case 0x10EF: {   // 0x0050a2da
        // DisableTeleporting
        g_pWorldController->m_bFlagTeleportingDisabled = true;
        break;
    }
    case 0x10F0: {   // 0x0050a2ec
        // OnDeath
        fResult = (float)DAT_007cebec->TestActionFlag(0x10);
        DAT_007cebec->ClearActionFlag(0x10);
        break;
    }
    case 0x10F1: {   // 0x0050a316
        // OnKnockout
        fResult = (float)DAT_007cebec->TestActionFlag(0x20);
        DAT_007cebec->ClearActionFlag(0x20);
        break;
    }
    case 0x10F2: {   // 0x0050a340
        // OnMurder
        fResult = (float)DAT_007cebec->TestActionFlag(0x40);
        DAT_007cebec->ClearActionFlag(0x40);
        break;
    }
    case 0x10F3: {   // 0x0050a36a
        // AIActivate
        BaseObject* pTarget = (BaseObject*)g_pScriptParamObject;
        if (!pTarget) break;
        AIActivateConfig* pConfig = new AIActivateConfig;
        pConfig->m_iType = 5;
        pConfig->m_pTarget = pTarget;
        pConfig->m_ucReset = DAT_007ceba8 != 0;
        Actor* pActor = (Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject;
        int iType = pActor->m_kObjectType.Get();
        if (iType != 0x41455243 /* CREA */ && iType != 0x5F43504E /* NPC_ */) break;
        pActor->VirtualSlot17C((int)pConfig, DAT_007cebec);   // slot 0x17C: sets the AI package
        break;
    }
    case 0x10F4: {   // 0x0050a3d8
        // AIEscort
        Reference* pTargetReference = (Reference*)g_pScriptParamObject;
        if (!pTargetReference) break;
        AIFollowConfig* pConfig = new AIFollowConfig();
        PhysicalObject* pTarget = pTargetReference->GetPlacement()->m_pBaseObject;
        if (g_kScriptParamPosition.x == 0.0f && g_kScriptParamPosition.y == 0.0f && g_kScriptParamPosition.z == 0.0f) {
            g_kScriptParamPosition.x = FLT_MAX;
            g_kScriptParamPosition.y = FLT_MAX;
        }
        pConfig->m_iType = 3;
        pConfig->m_kDestination = g_kScriptParamPosition;
        pConfig->m_ucDuration = (unsigned char)DAT_007cebb4;
        pConfig->m_pCell = 0;
        pConfig->m_ucReset = DAT_007ceba8 != 0;
        if (pTarget->IsActorInstance()) {
            pConfig->m_pTarget = ((Actor*)pTarget)->GetBaseActor();
        } else {
            pConfig->m_pTarget = pTarget;
        }
        Actor* pActor = (Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject;
        int iType = pActor->m_kObjectType.Get();
        if (iType != 0x41455243 /* CREA */ && iType != 0x5F43504E /* NPC_ */) break;
        pActor->VirtualSlot17C((int)pConfig, DAT_007cebec);
        break;
    }
    case 0x10F5: {   // 0x0050a4fc
        // AIEscortCell
        Reference* pTargetReference = (Reference*)g_pScriptParamObject;
        Cell* pCell = *(Cell**)pcSecondaryBuffer;
        if (!pTargetReference || !pCell) break;
        AIFollowConfig* pConfig = new AIFollowConfig();
        PhysicalObject* pTarget = pTargetReference->GetPlacement()->m_pBaseObject;
        if (g_kScriptParamPosition.x == 0.0f && g_kScriptParamPosition.y == 0.0f && g_kScriptParamPosition.z == 0.0f) {
            g_kScriptParamPosition.x = FLT_MAX;
            g_kScriptParamPosition.y = FLT_MAX;
        }
        pConfig->m_iType = 3;
        pConfig->m_kDestination = g_kScriptParamPosition;
        pConfig->m_ucDuration = (unsigned char)DAT_007cebb4;
        pConfig->m_pCell = pCell;
        pConfig->m_ucReset = DAT_007ceba8 != 0;
        if (pTarget->IsActorInstance()) {
            pConfig->m_pTarget = ((Actor*)pTarget)->GetBaseActor();
        } else {
            pConfig->m_pTarget = pTarget;
        }
        Actor* pActor = (Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject;
        int iType = pActor->m_kObjectType.Get();
        if (iType != 0x41455243 /* CREA */ && iType != 0x5F43504E /* NPC_ */) break;
        pActor->VirtualSlot17C((int)pConfig, DAT_007cebec);
        break;
    }
    case 0x10F6: {   // 0x0050a62b
        // AIFollow
        Reference* pTargetReference = (Reference*)g_pScriptParamObject;
        if (!pTargetReference) break;
        AIFollowConfig* pConfig = new AIFollowConfig();
        PhysicalObject* pTarget = pTargetReference->GetPlacement()->m_pBaseObject;
        if (g_kScriptParamPosition.x == 0.0f && g_kScriptParamPosition.y == 0.0f && g_kScriptParamPosition.z == 0.0f) {
            g_kScriptParamPosition.x = FLT_MAX;
            g_kScriptParamPosition.y = FLT_MAX;
        }
        pConfig->m_iType = 4;
        pConfig->m_kDestination = g_kScriptParamPosition;
        pConfig->m_ucDuration = (unsigned char)DAT_007cebb4;
        pConfig->m_pCell = 0;
        pConfig->m_ucReset = DAT_007ceba8 != 0;
        if (pTarget->IsActorInstance()) {
            pConfig->m_pTarget = ((Actor*)pTarget)->GetBaseActor();
        } else {
            pConfig->m_pTarget = pTarget;
        }
        Actor* pActor = (Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject;
        int iType = pActor->m_kObjectType.Get();
        if (iType != 0x41455243 /* CREA */ && iType != 0x5F43504E /* NPC_ */) break;
        pActor->VirtualSlot17C((int)pConfig, DAT_007cebec);
        if (pMobile && pMobile->GetAnimationController()) pMobile->GetAnimationController()->StopTurning();
        break;
    }
    case 0x10F7: {   // 0x0050a750
        // AIFollowCell
        Reference* pTargetReference = (Reference*)g_pScriptParamObject;
        Cell* pCell = *(Cell**)pcSecondaryBuffer;
        if (!pTargetReference || !pCell) break;
        AIFollowConfig* pConfig = new AIFollowConfig();
        PhysicalObject* pTarget = pTargetReference->GetPlacement()->m_pBaseObject;
        if (g_kScriptParamPosition.x == 0.0f && g_kScriptParamPosition.y == 0.0f && g_kScriptParamPosition.z == 0.0f) {
            g_kScriptParamPosition.x = FLT_MAX;
            g_kScriptParamPosition.y = FLT_MAX;
        }
        pConfig->m_iType = 4;
        pConfig->m_kDestination = g_kScriptParamPosition;
        pConfig->m_ucDuration = (unsigned char)DAT_007cebb4;
        pConfig->m_pCell = pCell;
        pConfig->m_ucReset = DAT_007ceba8 != 0;
        if (pTarget->IsActorInstance()) {
            pConfig->m_pTarget = ((Actor*)pTarget)->GetBaseActor();
        } else {
            pConfig->m_pTarget = pTarget;
        }
        Actor* pActor = (Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject;
        int iType = pActor->m_kObjectType.Get();
        if (iType != 0x41455243 /* CREA */ && iType != 0x5F43504E /* NPC_ */) break;
        pActor->VirtualSlot17C((int)pConfig, DAT_007cebec);
        if (pMobile && pMobile->GetAnimationController()) pMobile->GetAnimationController()->StopTurning();
        break;
    }
    case 0x10F8: {   // 0x0050a8aa
        // AITravel
        AITravelConfig* pConfig = new AITravelConfig();
        pConfig->m_iType = 1;
        pConfig->m_kDestination = g_kScriptParamPosition;
        pConfig->m_ucReset = DAT_007ceba8 != 0;
        Actor* pActor = (Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject;
        int iType = pActor->m_kObjectType.Get();
        if (iType != 0x41455243 /* CREA */ && iType != 0x5F43504E /* NPC_ */) break;
        pActor->VirtualSlot17C((int)pConfig, DAT_007cebec);
        break;
    }
    case 0x10F9: {   // 0x0050a93d
        // AIWander
        AIWanderConfig* pConfig = new AIWanderConfig;
        pConfig->m_iType = 2;
        pConfig->m_sDistance = (short)g_kScriptParamPosition.x;
        pConfig->m_ucDuration = (unsigned char)g_kScriptParamPosition.y;
        pConfig->m_ucTimeOfDay = (unsigned char)g_kScriptParamPosition.z;
        pConfig->m_ucReset = DAT_007ceba8 != 0;
        memset(pConfig->m_aucIdles, 0, sizeof(pConfig->m_aucIdles));
        for (i = 0; i < DAT_007cebc8; i++) {
            pConfig->m_aucIdles[i] = (unsigned char)(int)g_apcScriptMessageButtons[i];
        }
        Actor* pActor = (Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject;
        int iType = pActor->m_kObjectType.Get();
        if (iType != 0x41455243 /* CREA */ && iType != 0x5F43504E /* NPC_ */) break;
        pActor->VirtualSlot17C((int)pConfig, DAT_007cebec);
        break;
    }
    case 0x10FA: {   // 0x0050a9f6
        // GetCurrentAIPackage
        if (pMobile) {
            AIPlanner* pPlanner = pMobile->m_pAIPlanner;
            AIPackage* pPackage;
            if (pPlanner && (pPackage = pPlanner->GetActivePackage()) != 0) {
                fResult = (float)pPackage->GetPackageType();
            } else {
                fResult = -1.0f;
            }
        } else if (DAT_007cebec) {
            Actor* pActor = (Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject;
            int iType = pActor->m_kObjectType.Get();
            AIPackageConfig* pConfig;
            if ((iType == 0x41455243 /* CREA */ || iType == 0x5F43504E /* NPC_ */)
                && (pConfig = (AIPackageConfig*)pActor->GetAIPackageConfig()) != 0) {
                fResult = (float)pConfig->m_iType;
            } else {
                fResult = -1.0f;
            }
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0FA].m_pcName, fResult);
        }
        break;
    }
    case 0x10FB: {   // 0x0050aa84
        // GetAIPackageDone
        if (pMobile && pMobile->m_pAIPlanner) {
            if (pMobile->m_pAIPlanner->GetActivePackage()) {
                fResult = (float)pMobile->m_pAIPlanner->IsActivePackageDone();
            } else {
                fResult = 0.0f;
            }
        } else if (DAT_007cebec) {
            Actor* pActor = (Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject;
            int iType = pActor->m_kObjectType.Get();
            if ((iType == 0x41455243 /* CREA */ || iType == 0x5F43504E /* NPC_ */) && !pActor->GetAIPackageConfig()) {
                fResult = 1.0f;
            }
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0FB].m_pcName, fResult);
        }
        break;
    }
    case 0x10FC: {   // 0x0050ab1d
        // GetLineOfSight
        if (!pMobile) break;
        Reference* pTarget = (Reference*)pObjectParam;
        if (!pTarget) {
            pTarget = (Reference*)g_pScriptParamObject;
            if (!pTarget) break;
        }
        MobileObject* pTargetMobile = pTarget->GetAttachedMobileObject();
        if (!pTargetMobile) break;
        fResult = (float)CanSee(pMobile->GetReferencePosition(), pMobile->GetHeight(),
                                pTargetMobile->GetReferencePosition(), pTargetMobile->GetHeight());
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0FC].m_pcName, fResult);
        }
        break;
    }
    case 0x10FD: {   // 0x0050abbe
        // GetItemCount
        if (!DAT_007cebec) break;
        int iType = DAT_007cebec->GetPlacement()->m_pBaseObject->m_kObjectType.Get();
        if (iType != 0x41455243 /* CREA */ && iType != 0x544E4F43 /* CONT */ && iType != 0x5F43504E /* NPC_ */) break;
        if (!DAT_007cebec->GetEmptyInventoryFlag()) {
            ItemStack* pStack;
            if (pObjectParam) {
                pStack = ((Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject)->GetInventory()->FindItemStack(pObjectParam);
            } else {
                pStack = ((Actor*)DAT_007cebec->GetPlacement()->m_pBaseObject)->GetInventory()->FindItemStack((BaseObject*)g_pScriptParamObject);
            }
            if (pStack) fResult = (float)abs(pStack->m_iCount);
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0FD].m_pcName, fResult);
        }
        break;
    }
    case 0x10FE: {   // 0x0050ac74
        // GetDeadCount
        if (pObjectParam) {
            fResult = (float)(unsigned int)g_pWorldController->m_pPlayerKills->GetKillCount((Actor*)pObjectParam);
        } else {
            fResult = (float)(unsigned int)g_pWorldController->m_pPlayerKills->GetKillCount((Actor*)g_pScriptParamObject);
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0FE].m_pcName, fResult);
        }
        break;
    }
    case 0x10FF: {   // 0x0050ace6
        // GetFight
        if (pMobile) {
            fResult = (float)pMobile->GetFight();
        } else if (DAT_007cebec->GetAIConfig()) {
            fResult = (float)((AIConfig*)DAT_007cebec->GetAIConfig())->m_ucFight;
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0FF].m_pcName, fResult);
        }
        break;
    }
    case 0x1100: {   // 0x0050ad5c
        // SetFight
        if (pMobile) pMobile->SetFight((int)DAT_007cebac);
        if (!DAT_007cebec) break;
        AIConfig* pConfig = (AIConfig*)DAT_007cebec->GetAIConfig();
        if (!pConfig) break;
        pConfig->m_ucFight = (unsigned char)(int)DAT_007cebac;
        if (DAT_007cebdd) break;
        PhysicalObject* pBase = DAT_007cebec->GetPlacement()->m_pBaseObject;
        if (pBase->IsActorInstance()) pBase = ((Actor*)pBase)->GetBaseActor();
        pBase->SetObjectModified(true);
        break;
    }
    case 0x1101: {   // 0x0050adcf
        // ModFight
        if (DAT_007cebec) pAIConfig = (AIConfig*)DAT_007cebec->GetAIConfig();
        if (pMobile) {
            pMobile->SetFight(pMobile->GetFight() + (int)DAT_007cebac);
            if (!pAIConfig) break;
            pAIConfig->m_ucFight = pMobile->GetFight();
            if (DAT_007cebdd) break;
            PhysicalObject* pBase = DAT_007cebec->GetPlacement()->m_pBaseObject;
            if (pBase->IsActorInstance()) pBase = ((Actor*)pBase)->GetBaseActor();
            pBase->SetObjectModified(true);
        } else {
            if (!pAIConfig) break;
            pAIConfig->m_ucFight += (int)DAT_007cebac;
            if (DAT_007cebdd) break;
            PhysicalObject* pBase = DAT_007cebec->GetPlacement()->m_pBaseObject;
            if (pBase->IsActorInstance()) pBase = ((Actor*)pBase)->GetBaseActor();
            pBase->SetObjectModified(true);
        }
        break;
    }
    case 0x1102: {   // 0x0050ae65
        // GetFlee
        if (pMobile) {
            fResult = (float)pMobile->GetFlee();
        } else if (DAT_007cebec->GetAIConfig()) {
            fResult = (float)((AIConfig*)DAT_007cebec->GetAIConfig())->m_ucFlee;
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x102].m_pcName, fResult);
        }
        break;
    }
    case 0x1103: {   // 0x0050aedb
        // SetFlee
        if (pMobile) pMobile->SetFlee((int)DAT_007cebac);
        if (!DAT_007cebec) break;
        AIConfig* pConfig = (AIConfig*)DAT_007cebec->GetAIConfig();
        if (!pConfig) break;
        pConfig->m_ucFlee = (unsigned char)(int)DAT_007cebac;
        if (DAT_007cebdd) break;
        PhysicalObject* pBase = DAT_007cebec->GetPlacement()->m_pBaseObject;
        if (pBase->IsActorInstance()) pBase = ((Actor*)pBase)->GetBaseActor();
        pBase->SetObjectModified(true);
        break;
    }
    case 0x1104: {   // 0x0050af25
        // ModFlee
        if (DAT_007cebec) pAIConfig = (AIConfig*)DAT_007cebec->GetAIConfig();
        if (pMobile) {
            pMobile->SetFlee(pMobile->GetFlee() + (int)DAT_007cebac);
            if (!pAIConfig) break;
            pAIConfig->m_ucFlee = pMobile->GetFlee();
        } else {
            if (!pAIConfig) break;
            pAIConfig->m_ucFlee += (int)DAT_007cebac;
        }
        if (DAT_007cebdd) break;
        PhysicalObject* pBase = DAT_007cebec->GetPlacement()->m_pBaseObject;
        if (pBase->IsActorInstance()) pBase = ((Actor*)pBase)->GetBaseActor();
        pBase->SetObjectModified(true);
        break;
    }
    case 0x1105: {   // 0x0050af95
        // GetAlarm
        if (pMobile) {
            fResult = (float)pMobile->GetAlarm();
        } else if (DAT_007cebec && DAT_007cebec->GetAIConfig()) {
            fResult = (float)((AIConfig*)DAT_007cebec->GetAIConfig())->m_ucAlarm;
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x105].m_pcName, fResult);
        }
        break;
    }
    case 0x1106: {   // 0x0050b00f
        // SetAlarm
        if (pMobile) pMobile->SetAlarm((int)DAT_007cebac);
        if (!DAT_007cebec) break;
        AIConfig* pConfig = (AIConfig*)DAT_007cebec->GetAIConfig();
        if (!pConfig) break;
        pConfig->m_ucAlarm = (unsigned char)(int)DAT_007cebac;
        if (DAT_007cebdd) break;
        PhysicalObject* pBase = DAT_007cebec->GetPlacement()->m_pBaseObject;
        if (pBase->IsActorInstance()) pBase = ((Actor*)pBase)->GetBaseActor();
        pBase->SetObjectModified(true);
        break;
    }
    case 0x1107: {   // 0x0050b059
        // ModAlarm
        if (DAT_007cebec) pAIConfig = (AIConfig*)DAT_007cebec->GetAIConfig();
        if (pMobile) {
            pMobile->SetAlarm(pMobile->GetAlarm() + (int)DAT_007cebac);
            if (!pAIConfig) break;
            pAIConfig->m_ucAlarm = pMobile->GetAlarm();
        } else {
            if (!pAIConfig) break;
            pAIConfig->m_ucAlarm += (int)DAT_007cebac;
        }
        if (DAT_007cebdd) break;
        PhysicalObject* pBase = DAT_007cebec->GetPlacement()->m_pBaseObject;
        if (pBase->IsActorInstance()) pBase = ((Actor*)pBase)->GetBaseActor();
        pBase->SetObjectModified(true);
        break;
    }
    case 0x1108: {   // 0x0050b0c9
        // GetHello
        if (pMobile) {
            fResult = (float)pMobile->GetHello();
        } else if (DAT_007cebec && DAT_007cebec->GetAIConfig()) {
            fResult = (float)(unsigned short)((AIConfig*)DAT_007cebec->GetAIConfig())->m_sHello;
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x108].m_pcName, fResult);
        }
        break;
    }
    case 0x1109: {   // 0x0050b143
        // SetHello
        if (pMobile) pMobile->SetHello((int)DAT_007cebac);
        if (!DAT_007cebec) break;
        AIConfig* pConfig = (AIConfig*)DAT_007cebec->GetAIConfig();
        if (!pConfig) break;
        pConfig->m_sHello = (short)(int)DAT_007cebac;
        if (DAT_007cebdd) break;
        PhysicalObject* pBase = DAT_007cebec->GetPlacement()->m_pBaseObject;
        if (pBase->IsActorInstance()) pBase = ((Actor*)pBase)->GetBaseActor();
        pBase->SetObjectModified(true);
        break;
    }
    case 0x110A: {   // 0x0050b1c7
        // ModHello
        if (DAT_007cebec) pAIConfig = (AIConfig*)DAT_007cebec->GetAIConfig();
        if (pMobile) {
            pMobile->SetHello(pMobile->GetHello() + (int)DAT_007cebac);
            if (!pAIConfig) break;
            pAIConfig->m_sHello = pMobile->GetHello();
            if (DAT_007cebdd) break;
            PhysicalObject* pBase = DAT_007cebec->GetPlacement()->m_pBaseObject;
            if (pBase->IsActorInstance()) pBase = ((Actor*)pBase)->GetBaseActor();
            pBase->SetObjectModified(true);
        } else {
            if (!pAIConfig) break;
            pAIConfig->m_sHello += (int)DAT_007cebac;
            if (DAT_007cebdd) break;
            PhysicalObject* pBase = DAT_007cebec->GetPlacement()->m_pBaseObject;
            if (pBase->IsActorInstance()) pBase = ((Actor*)pBase)->GetBaseActor();
            pBase->SetObjectModified(true);
        }
        break;
    }
    case 0x110B: {   // 0x0050b271
        // GetInterior
        fResult = (float)g_pDataHandler->GetCurrentCell()->IsInterior();
        break;
    }
    case 0x110C: {   // 0x0050b299
        // GetPCRank
        Faction* pFaction = (Faction*)pObjectParam;
        if (!pFaction) {
            if (DAT_007cebb8) {
                pFaction = (Faction*)g_pScriptParamObject;
            } else {
                if (!pMobileNPC) break;
                pFaction = pMobileNPC->GetReference()->GetPlacement()->m_pBaseObject->GetFaction();
            }
            if (!pFaction) break;
        }
        fResult = (float)pFaction->GetEffectivePlayerRank();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x10C].m_pcName, fResult);
        }
        break;
    }
    case 0x113B: {   // 0x0050b30b
        // PCJoinFaction
        Faction* pFaction;
        if (DAT_007cebb8) {
            pFaction = (Faction*)g_pScriptParamObject;
        } else {
            if (!pMobileNPC) break;
            pFaction = pMobileNPC->GetReference()->GetPlacement()->m_pBaseObject->GetFaction();
        }
        if (!pFaction) break;
        pFaction->SetPlayerJoined();
        UI_UpdateStatsPane();
        break;
    }
    case 0x110D: {   // 0x0050b353
        // Drop
        if (!pMobile) break;
        pMobile->DropItem((BaseObject*)g_pScriptParamObject, 0, DAT_007cebb4, true);
        break;
    }
    case 0x110E: {   // 0x0050b378
        // Equip
        if (!pMobile) break;
        BaseObject* pItem = (BaseObject*)g_pScriptParamObject;
        ItemData* pItemData = pMobile->GetActorBase()->GetInventory()->GetItemData(pItem, 0);
        pMobile->WearItem(pItem, pItemData, true, false);
        break;
    }
    case 0x110F: {   // 0x0050b3b0
        // RepairedOnMe
        if (!g_pScriptLocalVariables->m_pHitWeapons) {
            if (m_kVarValues.m_pHitWeapons) g_pScriptLocalVariables->CopyHitFlags(&m_kVarValues);
            break;
        }
        Weapon* pWeapon = (Weapon*)pObjectParam;
        if (!pWeapon) {
            if (DAT_007ce6fd != 'O') break;
            pWeapon = DAT_007ce6ff;
            if (!pWeapon) break;
        }
        WeaponHitFlags* pFlags = g_pScriptLocalVariables->FindHitFlags(pWeapon);
        if (!pFlags || pFlags->m_pWeapon != pWeapon || !(pFlags->m_ucFlags & 2)) break;
        pFlags->m_ucFlags &= ~2;
        fResult = 1.0f;
        break;
    }
    case 0x1110: {   // 0x0050b433
        // SetFactionReaction
        Faction* pFaction = (Faction*)g_pScriptParamObject;
        pFaction->SetReaction(*(Faction**)pcSecondaryBuffer, DAT_007cebb4);
        if (!DAT_007cebdd) pFaction->SetObjectModified(true);
        break;
    }
    case 0x1111: {   // 0x0050b469
        // ModFactionReaction
        Faction* pFaction = (Faction*)g_pScriptParamObject;
        pFaction->ModReaction(*(Faction**)pcSecondaryBuffer, DAT_007cebb4);
        if (!DAT_007cebdd) pFaction->SetObjectModified(true);
        break;
    }
    case 0x1153: {   // 0x0050b49e
        // GetFactionReaction
        Faction* pFaction = (Faction*)g_pScriptParamObject;
        fResult = (float)pFaction->GetReaction(*(Faction**)pcSecondaryBuffer);
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x153].m_pcName, fResult);
        }
        break;
    }
    case 0x1112: {   // 0x0050b4de
        // GetPCCell
        BaseObject* pCellParam = pObjectParam;
        if (!pCellParam) pCellParam = (BaseObject*)g_pScriptParamObject;
        Cell* pCurrent = g_pDataHandler->GetCurrentCell();
        if (!_strnicmp(pCurrent->GetObjectID(), pCellParam->GetObjectID(), strlen(pCellParam->GetObjectID()))) {
            fResult = 1.0f;
        }
        if (!DAT_007cebdc) break;
        ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x112].m_pcName, fResult);
        Cell* pCell = g_pDataHandler->GetCurrentCell();
        if (pCell->IsInterior()) {
            ConsolePrintf(g_pWorldController, "Current Cell Info: %s (Interior)", pCell->GetObjectID());
        } else {
            ConsolePrintf(g_pWorldController, "Current Cell Info: %s (%d, %d)", pCell->GetObjectID(),
                          pCell->GetExteriorGridX(), pCell->GetExteriorGridY());
        }
        break;
    }
    case 0x1113: {   // 0x0050b5cc
        // GetStandingPC
        if (!DAT_007cebec) break;
        if (DAT_007cebec == g_pWorldController->GetMobilePlayer()->GetCollidingReference()) fResult = 1.0f;
        break;
    }
    case 0x1114: {   // 0x0050b5ff
        // GetStandingActor
        if (!DAT_007cebec) break;
        if (g_pWorldController->GetMobilePlayer()
            && DAT_007cebec == g_pWorldController->GetMobilePlayer()->GetCollidingReference()) {
            fResult = 1.0f;
            break;
        }
        IteratedList* pPlanners = g_pWorldController->m_pMobManager->GetProcessManager()->GetAIPlanners();
        for (IteratedList::Node* pNode = pPlanners->GetFirst(); pNode != pPlanners->GetEnd(); pNode = pPlanners->GetNext()) {
            MobileActor* pActor = ((AIPlanner*)pNode->GetData())->GetMobileActor();
            if (pActor && DAT_007cebec == pActor->GetCollidingReference()) {
                fResult = 1.0f;
                break;
            }
        }
        break;
    }
    case 0x1135: {   // 0x0050b6aa
        // HurtStandingActor
        if (!DAT_007cebec) break;
        if (g_pWorldController->GetMenuMode()) break;
        if (g_pWorldController->GetMobilePlayer() && g_pWorldController->GetMobilePlayer()->GetFlagBit21()
            && DAT_007cebec == g_pWorldController->GetMobilePlayer()->GetCollidingReference()) {
            g_pWorldController->GetMobilePlayer()->ApplyHealthDamage(g_pWorldController->GetDeltaTime() * DAT_007cebac, false, false, false);
        }
        IteratedList* pPlanners = g_pWorldController->m_pMobManager->GetProcessManager()->GetAIPlanners();
        for (IteratedList::Node* pNode = pPlanners->GetFirst(); pNode != pPlanners->GetEnd(); pNode = pPlanners->GetNext()) {
            MobileActor* pActor = ((AIPlanner*)pNode->GetData())->GetMobileActor();
            if (pActor && pActor->GetFlagBit21() && DAT_007cebec == pActor->GetCollidingReference()) {
                pActor->ApplyHealthDamage(g_pWorldController->GetDeltaTime() * DAT_007cebac, false, false, false);
            }
        }
        break;
    }
    case 0x1115: {   // 0x0050b7c9
        // HitOnMe
        if (g_pScriptLocalVariables->m_pHitWeapons) {
            Weapon* pWeapon = (Weapon*)pObjectParam;
            if (!pWeapon) {
                if (DAT_007ce6fd != 'O') break;
                pWeapon = DAT_007ce6ff;
                if (!pWeapon) break;
            }
            WeaponHitFlags* pFlags = g_pScriptLocalVariables->FindHitFlags(pWeapon);
            if (!pFlags || pFlags->m_pWeapon != pWeapon || !(pFlags->m_ucFlags & 0x10)) break;
            pFlags->m_ucFlags &= ~0x10;
            fResult = 1.0f;
            break;
        }
        if (m_kVarValues.m_pHitWeapons) g_pScriptLocalVariables->CopyHitFlags(&m_kVarValues);
        break;
    }
    case 0x1116: {   // 0x0050b82d
        // HitAttemptOnMe
        if (!g_pScriptLocalVariables->m_pHitWeapons) {
            if (m_kVarValues.m_pHitWeapons) g_pScriptLocalVariables->CopyHitFlags(&m_kVarValues);
            break;
        }
        Weapon* pWeapon = (Weapon*)pObjectParam;
        if (!pWeapon) {
            if (DAT_007ce6fd != 'O') break;
            pWeapon = DAT_007ce6ff;
            if (!pWeapon) break;
        }
        WeaponHitFlags* pFlags = g_pScriptLocalVariables->FindHitFlags(pWeapon);
        if (!pFlags || pFlags->m_pWeapon != pWeapon || !(pFlags->m_ucFlags & 0x20)) break;
        pFlags->m_ucFlags &= ~0x20;
        fResult = 1.0f;
        break;
    }
    case 0x1117: {   // 0x0050b8b0
        // EnableStatsMenu
        g_pWorldController->m_pMenuController->SetStatsMenuEnabled(true);
        break;
    }
    case 0x1118: {   // 0x0050b8c7
        // EnableInventoryMenu
        g_pWorldController->m_pMenuController->SetInventoryMenuEnabled(true);
        break;
    }
    case 0x1119: {   // 0x0050b8df
        // EnableMapMenu
        g_pWorldController->m_pMenuController->SetMapMenuEnabled(true);
        break;
    }
    case 0x111A: {   // 0x0050b8f7
        // EnableMagicMenu
        g_pWorldController->m_pMenuController->SetMagicMenuEnabled(true);
        break;
    }
    case 0x1126: {   // 0x0050b90e
        // EnableNameMenu
        UI_OpenNameMenu();
        break;
    }
    case 0x1127: {   // 0x0050b918
        // EnableRaceMenu
        UI_RefreshRaceSexMenu();
        break;
    }
    case 0x1128: {   // 0x0050b922
        // EnableClassMenu
        UI_ShowClassChoiceMenu();
        break;
    }
    case 0x1129: {   // 0x0050b92c
        // EnableBirthMenu
        UI_OpenBirthSignMenu();
        break;
    }
    case 0x1158: {   // 0x0050b936
        // EnableLevelupMenu
        UI_RefreshLevelUpMenu();
        break;
    }
    case 0x1160: {   // 0x0050b940
        // EnableStatReviewMenu
        UI_ShowStatReviewMenu();
        break;
    }
    case 0x111B: {   // 0x0050b94a
        // Say
        if (g_pWorldController->GetShowSubtitles()) UI_ShowMessageBox(pcSecondaryBuffer, 0, true);
        g_pDataHandler->AddTemporarySound((const char*)&g_pScriptParamObject, DAT_007cebec, 0,
                                          g_pWorldController->m_pAudioController->GetVoiceVolume(0), 1.0f, true, 0);
        break;
    }
    case 0x111C: {   // 0x0050b9a1
        // SayDone
        if (!DAT_007cebec) break;
        if (DAT_007cebec->GetAttachedAnimationData()) {
            if (DAT_007cebec->GetAttachedAnimationData()->GetLipsyncLevel() == -1.0f) {
                fResult = 1.0f;
            } else {
                fResult = 0.0f;
            }
        } else if (DAT_007cebec) {
            ReportScriptError(this, "SayDone needs to have animation on \"%s\"", DAT_007cebec->GetObjectID());
        }
        break;
    }
    case 0x111D: {   // 0x0050ba10
        // AddSpell
        if (!pMobile) break;
        Spell* pSpell = (Spell*)pObjectParam;
        if (!pSpell) {
            pSpell = (Spell*)g_pScriptParamObject;
            if (!pSpell) break;
        }
        if (pSpell->m_kObjectType.Get() != 0x4C455053 /* SPEL */) break;
        if (pMobile->GetCombatSpellList() && pMobile->GetCombatSpellList()->Contains(pSpell)) break;
        if (pMobile->GetActorBase() && pMobile->GetActorBase()->GetRace()
            && pMobile->GetActorBase()->GetRace()->GetAbilitiesList()
            && pMobile->GetActorBase()->GetRace()->GetAbilitiesList()->Contains(pSpell)) {
            break;
        }
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer() && g_pWorldController->GetMobilePlayer()
            && g_pWorldController->GetMobilePlayer()->GetBirthsign()
            && g_pWorldController->GetMobilePlayer()->GetBirthsign()->GetSpellsList()
            && g_pWorldController->GetMobilePlayer()->GetBirthsign()->GetSpellsList()->Contains(pSpell)) {
            break;
        }
        pMobile->GetSpellList()->AddByObject(pSpell);
        Actor* pBase = pMobile->GetActorBase();
        if (!DAT_007cebdd) {
            if (pBase->IsActorInstance()) {
                pBase->GetBaseActor()->SetObjectModified(true);
            } else {
                pBase->SetObjectModified(true);
            }
        }
        switch (pSpell->GetCastTypeRef()) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (pMobile->IsActive()) {
                SpellSourceCombo kSource(pSpell);
                unsigned int uiSerial = g_pWorldController->m_pMagicInstanceController->ActivateSpell(pMobile->GetReference(), 0, &kSource);
                if (uiSerial) {
                    MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(uiSerial);
                    if (pInstance) {
                        pInstance->m_bBypassResistances = true;
                    }
                }
            }
            break;
        case 5:
            if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer() && UI_FindMenu(g_idMenuMagic)) {
                UI_UpdatePowersList(pSpell);
            }
            break;
        default:
            if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer() && UI_FindMenu(g_idMenuMagic)) {
                UI_UpdateSpellsList(pSpell);
            }
            break;
        }
        fResult = 1.0f;
        break;
    }
    case 0x111E: {   // 0x0050bc73
        // RemoveSpell
        if (!pMobile) break;
        Spell* pSpell;
        if (pObjectParam) {
            pSpell = (Spell*)pObjectParam;
        } else {
            pSpell = (Spell*)g_pScriptParamObject;
        }
        if (pSpell->m_kObjectType.Get() != 0x4C455053 /* SPEL */) break;
        ActiveMagicEffectIterator it;
        it = pMobile->GetActiveMagicEffects()->begin();
        while (it != pMobile->GetActiveMagicEffects()->end()) {
            MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial((*it).m_uiMagicInstanceSerial);
            it++;
            if (pInstance && pInstance->GetSourceCombo()->GetSourceType() == 1
                && pInstance->GetSourceCombo()->m_pSpell == pSpell) {
                pInstance->RetireEffectsOnReference(pMobile->GetReference());
                it = pMobile->GetActiveMagicEffects()->begin();
            }
        }
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer() && UI_FindMenu(g_idMenuMagic)) {
            UI_RemoveSpellFromGUIList(pSpell);
            UpdateActiveMagicEffectIcons();
        }
        pMobile->GetSpellList()->RemoveByObject(pSpell);
        Actor* pBase = pMobile->GetActorBase();
        if (!DAT_007cebdd) {
            if (pBase->IsActorInstance()) {
                pBase->GetBaseActor()->SetObjectModified(true);
            } else {
                pBase->SetObjectModified(true);
            }
        }
        break;
    }
    case 0x111F: {   // 0x0050be04
        // GetSpell
        if (!pMobile) break;
        Spell* pSpell = (Spell*)pObjectParam;
        if (!pSpell) pSpell = (Spell*)g_pScriptParamObject;
        if (pSpell->m_kObjectType.Get() != 0x4C455053 /* SPEL */) break;
        fResult = (float)pMobile->GetSpellList()->ContainsObject(pSpell);
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x11F].m_pcName, fResult);
        }
        break;
    }
    case 0x1120: {   // 0x0050be6e
        // RemoveSpellEffects
        if (!pMobile) break;
        Spell* pSpell = (Spell*)pObjectParam;
        if (!pSpell) pSpell = (Spell*)g_pScriptParamObject;
        if (pSpell->m_kObjectType.Get() != 0x4C455053 /* SPEL */) break;
        ActiveMagicEffectIterator it;
        for (it = pMobile->GetActiveMagicEffects()->begin(); it != pMobile->GetActiveMagicEffects()->end(); it++) {
            MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial((*it).m_uiMagicInstanceSerial);
            if (pInstance && pInstance->GetSourceCombo()->GetSourceType() == 1
                && pInstance->GetSourceCombo()->m_pSpell == pSpell) {
                pInstance->Retire();
                pInstance->GetStateBlock()->m_iState = 6;
            }
        }
        break;
    }
    case 0x1121: {   // 0x0050bf72
        // GetSpellEffects
        if (!pMobile) break;
        Spell* pSpell = (Spell*)pObjectParam;
        if (!pSpell) pSpell = (Spell*)g_pScriptParamObject;
        if (pSpell->m_kObjectType.Get() != 0x4C455053 /* SPEL */) break;
        ActiveMagicEffectIterator it;
        for (it = pMobile->GetActiveMagicEffects()->begin(); it != pMobile->GetActiveMagicEffects()->end(); it++) {
            MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial((*it).m_uiMagicInstanceSerial);
            if (pInstance && pInstance->GetSourceCombo()->GetSourceType() == 1
                && pInstance->GetSourceCombo()->m_pSpell == pSpell) {
                fResult = 1.0f;
            }
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x121].m_pcName, fResult);
        }
        break;
    }
    case 0x1138: {   // 0x0050c092
        // GetEffect
        if (!pMobile) break;
        ActiveMagicEffectIterator it;
        for (it = pMobile->GetActiveMagicEffects()->begin(); it != pMobile->GetActiveMagicEffects()->end(); it++) {
            if ((*it).m_sMagicEffectID == (int)pObjectParam) {
                fResult = 1.0f;
                break;
            }
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x138].m_pcName, fResult);
        }
        break;
    }
    case 0x1122: {   // 0x0050c154
        // RemoveEffects
        if (!pMobile) break;
        g_pWorldController->m_pMagicInstanceController->RemoveSpellsByEffect(pMobile->GetReference(), (int)pObjectParam, 100);
        break;
    }
    case 0x11AD: {   // 0x0050c17d
        // ExplodeSpell
        if (!DAT_007cebec) break;
        Spell* pSpell = (Spell*)g_pScriptParamObject;
        if (!pSpell) break;
        if (pSpell->m_kObjectType.Get() != 0x4C455053 /* SPEL */) break;
        if (pMobile) {
            if (!pMobile->IsActive()) break;
            pMobile->SetCurrentMagicFromSourceCombo(pSpell, 1);
            pMobile->ForceSpellCast(pMobile);
        } else {
            SpellSourceCombo kSource(pSpell);
            MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(
                g_pWorldController->m_pMagicInstanceController->ActivateSpell(DAT_007cebec, 0, &kSource));
            pInstance->m_fOverrideCastChance = 100.0f;
            pInstance->m_pTarget = DAT_007cebec;
        }
        break;
    }
    case 0x1123: {   // 0x0050c219
        // Cast
        if (!DAT_007cebec) break;
        Spell* pSpell = (Spell*)g_pScriptParamObject;
        PhysicalObject* pTargetObject = *(PhysicalObject**)pcSecondaryBuffer;
        if (pSpell->m_kObjectType.Get() != 0x4C455053 /* SPEL */) break;
        if (pTargetObject->m_kObjectType.Get() != 0x5F43504E /* NPC_ */
            && pTargetObject->m_kObjectType.Get() != 0x41455243 /* CREA */) {
            break;
        }
        Reference* pTarget;
        if (pTargetObject == g_pWorldController->GetMobilePlayer()->GetNPCInstance()->GetBaseActor()) {
            pTarget = g_pWorldController->GetMobilePlayer()->GetReference();
        } else if (pTargetObject->IsActorInstance()) {
            pTarget = pTargetObject->GetReferenceToThis();
        } else {
            pTarget = g_pDataHandler->GetNonDynamicData()->FindReferenceInWorld(pTargetObject);
        }
        if (!pTarget || !DAT_007cebec) break;
        if (pMobile) {
            if (!pMobile->IsActive()) break;
            pMobile->SetCurrentMagicFromSourceCombo(pSpell, 1);
            pMobile->ForceSpellCast((MobileActor*)pTarget->GetAttachedMobileObject());
        } else {
            SpellSourceCombo kSource(pSpell);
            MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(
                g_pWorldController->m_pMagicInstanceController->ActivateSpell(DAT_007cebec, 0, &kSource));
            pInstance->m_fOverrideCastChance = 100.0f;
            pInstance->m_pTarget = pTarget;
        }
        break;
    }
    case 0x1124: {   // 0x0050c354
        // ChangeWeather
        Region* pRegion = (Region*)g_pScriptParamObject;
        if (DAT_007cebb4 < 0 || DAT_007cebb4 >= 10) break;
        pRegion->ChangeWeather(DAT_007cebb4);
        if (!DAT_007cebdd) pRegion->SetObjectModified(true);
        break;
    }
    case 0x1125: {   // 0x0050c393
        // ModRegion
        Region* pRegion = (Region*)g_pScriptParamObject;
        unsigned char* pucChances = (unsigned char*)pcBuffer;
        for (iWeather = 0; iWeather < 10; iWeather++) pRegion->SetWeatherChance(iWeather, pucChances[iWeather]);
        pRegion->RandomizeWeather();
        if (!DAT_007cebdd) pRegion->SetObjectModified(true);
        break;
    }
    case 0x10A0: {   // 0x0050c3d5
        // GetWindSpeed
        fResult = g_pWorldController->m_pWeatherController->GetWindSpeed();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0A0].m_pcName, fResult);
        }
        break;
    }
    case 0x10A1: {   // 0x0050c408
        // GetCurrentWeather
        fResult = (float)g_pWorldController->m_pWeatherController->GetCurrentWeatherIndex();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x0A1].m_pcName, fResult);
        }
        break;
    }
    case 0x1130: {   // 0x0050c443
        // FadeOut
        DebugTrace("SCRIPT %s calls FadeOut over %f seconds", GetObjectID(), (double)DAT_007cebac);
        g_pWorldController->GetTransitionFader()->FadeOut(DAT_007cebac, 0);
        break;
    }
    case 0x1131: {   // 0x0050c486
        // FadeIn
        DebugTrace("SCRIPT %s calls FadeIn over %f seconds", GetObjectID(), (double)DAT_007cebac);
        g_pWorldController->GetTransitionFader()->FadeIn(DAT_007cebac, 0);
        break;
    }
    case 0x1145: {   // 0x0050c4c8
        // FadeTo
        DebugTrace("SCRIPT %s calls FadeTo %d over %f seconds", GetObjectID(), DAT_007cebb8, (double)DAT_007cebac);
        g_pWorldController->GetTransitionFader()->StartFade(DAT_007cebb8 * 0.01f, DAT_007cebac, 0);
        break;
    }
    case 0x11AB: {   // 0x0050c521
        // SetDelete
        if (!DAT_007cebec) break;
        if (!DAT_007cebb4) {
            DAT_007cebec->SetDeleted(false);
        } else {
            DAT_007cebec->SetDeleted(true);
        }
        DAT_007cebec->SetObjectModified(true);
        break;
    }
    case 0x1136: {   // 0x0050c54f
        // Lock
        if (DAT_007cebec->GetPositionFromAttachment()) {
            ReferencePlacement* pPlacement = DAT_007cebec->GetPlacement();
            DAT_007cebec->GetOrCreateOrientationFromAttachment()->z = pPlacement->m_kOrientation.z;
        }
        DAT_007cebec->ClearActionFlag(0x100);
        DAT_007cebec->ClearActionFlag(0x400);
        DAT_007cebec->ClearActionFlag(0x200);
        DAT_007cebec->ClearActionFlag(0x800);
        if (pSceneNode) {
            pSceneNode->SetLocalRotation(DAT_007cebec->GetRotationMatrix(0));
            pSceneNode->Update(0.0f, false, true);
        }
        LockData* pLock = DAT_007cebec->GetOrAddLockData();
        pLock->m_iLevel = DAT_007cebb4;
        pLock->m_iLocked |= 1;
        if (!DAT_007cebdd) DAT_007cebec->SetObjectModified(true);
        break;
    }
    case 0x1137: {   // 0x0050c61a
        // Unlock
        if (!DAT_007cebec) break;
        LockData* pLock = (LockData*)DAT_007cebec->GetAttachedLockData();
        if (!pLock) break;
        pLock->m_iLocked &= ~1;
        if (!DAT_007cebdd) DAT_007cebec->SetObjectModified(true);
        break;
    }
    case 0x1139: {   // 0x0050c638
        // GetRace
        if (!DAT_007cebf4) break;
        if (DAT_007cebf4->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
        Race* pRace = (Race*)pObjectParam;
        if (!pRace) pRace = (Race*)g_pScriptParamObject;
        if (pRace == DAT_007cebf4->GetRace()) fResult = 1.0f;
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x139].m_pcName, fResult);
        }
        break;
    }
    case 0x113A: {   // 0x0050c698
        // XBox
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.0f", g_akScriptFunctions[0x13A].m_pcName, 0.0);
        }
        break;
    }
    case 0x113C: {   // 0x0050c6c8
        // PCForce3rdPerson
        PlayerAnimationController* pController = (PlayerAnimationController*)g_pWorldController->GetMobilePlayer()->GetAnimationController();
        if (pController->GetIs3rdPerson()) break;
        pController->SetSwitchPOVMode(1);
        break;
    }
    case 0x113D: {   // 0x0050c6f9
        // PCForce1stPerson
        PlayerAnimationController* pController = (PlayerAnimationController*)g_pWorldController->GetMobilePlayer()->GetAnimationController();
        if (!pController->GetIs3rdPerson()) break;
        pController->SetSwitchPOVMode(1);
        break;
    }
    case 0x113E: {   // 0x0050c72a
        // PCGet3rdPerson
        fResult = (float)g_pWorldController->GetMobilePlayer()->Is3rdPerson();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.0f", g_akScriptFunctions[0x13E].m_pcName, fResult);
        }
        break;
    }
    case 0x1146: {   // 0x0050c786
        // GetMasserPhase
        fResult = (float)g_pWorldController->m_pWeatherController->GetMoonPhaseStep(0);
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.0f", g_akScriptFunctions[0x146].m_pcName, fResult);
        }
        break;
    }
    case 0x1147: {   // 0x0050c7d8
        // GetSecundaPhase
        fResult = (float)g_pWorldController->m_pWeatherController->GetMoonPhaseStep(1);
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.0f", g_akScriptFunctions[0x147].m_pcName, fResult);
        }
        break;
    }
    case 0x1148: {   // 0x0050c82a
        // GetAttacked
        if (pMobile) fResult = (float)pMobile->GetFlagAttacked();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.0f", g_akScriptFunctions[0x148].m_pcName, fResult);
        }
        break;
    }
    case 0x1149: {   // 0x0050c87c
        // GetCommonDisease
        if (pMobile) {
            IteratedList* pSpells = pMobile->GetCombatSpellList();
            for (IteratedList::Node* pNode = pSpells->GetFirst(); pNode != pSpells->GetEnd(); pNode = pSpells->GetNext()) {
                if (((Spell*)pNode->GetData())->GetCastTypeRef() == 3) {
                    fResult = 1.0f;
                    break;
                }
            }
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.0f", g_akScriptFunctions[0x149].m_pcName, fResult);
        }
        break;
    }
    case 0x114A: {   // 0x0050c905
        // GetBlightDisease
        if (pMobile) {
            IteratedList* pSpells = pMobile->GetCombatSpellList();
            for (IteratedList::Node* pNode = pSpells->GetFirst(); pNode != pSpells->GetEnd(); pNode = pSpells->GetNext()) {
                if (((Spell*)pNode->GetData())->GetCastTypeRef() == 2) {
                    fResult = 1.0f;
                    break;
                }
            }
        }
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.0f", g_akScriptFunctions[0x14A].m_pcName, fResult);
        }
        break;
    }
    case 0x10E2: {   // 0x0050c98d
        // EnablePlayerViewSwitch
        g_pWorldController->GetMobilePlayer()->SetViewSwitchDisabled(false);
        break;
    }
    case 0x10E3: {   // 0x0050c991
        // DisablePlayerViewSwitch
        g_pWorldController->GetMobilePlayer()->SetViewSwitchDisabled(true);
        break;
    }
    case 0x10E4: {   // 0x0050c9aa
        // GetPlayerViewSwitch
        fResult = (float)g_pWorldController->GetMobilePlayer()->GetViewSwitchDisabled();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.0f", g_akScriptFunctions[0x0E4].m_pcName, fResult);
        }
        break;
    }
    case 0x114E: {   // 0x0050ca03
        // GetDetected
        Reference* pReference = (Reference*)pObjectParam;
        if (pReference || (pReference = (Reference*)g_pScriptParamObject) != 0) {
            pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
        }
        if (!pMobile) break;
        if (g_pWorldController->m_pMobManager->GetProcessManager()->DetectPresence(pMobile, true)) fResult = 1.0f;
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.0f", g_akScriptFunctions[0x14E].m_pcName, fResult);
        }
        break;
    }
    case 0x114F: {   // 0x0050ca7d
        // PayFine
        g_pWorldController->GetMobilePlayer()->PayFine();
        break;
    }
    case 0x1189: {   // 0x0050ca94
        // PayFineThief
        g_pWorldController->GetMobilePlayer()->PayFineThief();
        break;
    }
    case 0x1150: {   // 0x0050caab
        // GetTarget
        if (!pMobile) break;
        Reference* pReference = (Reference*)pObjectParam;
        if (!pReference) {
            pReference = (Reference*)g_pScriptParamObject;
            if (!pReference) break;
        }
        MobileObject* pTargetMobile = pReference->GetAttachedMobileObject();
        if (!pTargetMobile) break;
        if ((MobileObject*)pMobile->m_kActionData.GetTarget() == pTargetMobile) fResult = 1.0f;
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x150].m_pcName, fResult);
        }
        break;
    }
    case 0x1152: {   // 0x0050cb10
        // ShowMap
        g_pDataHandler->GetNonDynamicData()->ShowLocationOnMap((const char*)&g_pScriptParamObject);
        break;
    }
    case 0x1155: {   // 0x0050cb2c
        // PlayBink
        if (!g_pGame || !g_pGame->GetLoadScreenManager()) break;
        unsigned char ucEffectsVolume = g_pWorldController->m_pAudioController->GetEffectsVolume(0);
        unsigned char ucVoiceVolume = g_pWorldController->m_pAudioController->GetVoiceVolume(0);
        unsigned char ucFootstepsVolume = g_pWorldController->m_pAudioController->GetFootstepsVolume(0);
        float fMusicVolume = g_pWorldController->m_pAudioController->GetMusicVolume();
        g_pWorldController->m_pAudioController->SetEffectsVolume(0);
        g_pWorldController->m_pAudioController->SetVoiceVolume(0);
        g_pWorldController->m_pAudioController->SetFootstepsVolume(0);
        g_pWorldController->m_pAudioController->SetMusicVolume(0);
        g_pGame->GetLoadScreenManager()->ClearMovieState(1);
        g_pGame->GetLoadScreenManager()->SetMovieUnknown(0);
        bool bUnknown = DAT_007ceba8 != 0;
        g_pGame->GetLoadScreenManager()->Open((const char*)&g_pScriptParamObject, bUnknown, 0, 0, 0, 0, 1);
        while (g_pGame->GetLoadScreenManager()->IsMoviePlaying()) {
            g_pGame->GetLoadScreenManager()->Render(1, 1, 1);
        }
        g_pWorldController->m_pAudioController->SetEffectsVolume(ucEffectsVolume);
        g_pWorldController->m_pAudioController->SetVoiceVolume(ucVoiceVolume);
        g_pWorldController->m_pAudioController->SetFootstepsVolume(ucFootstepsVolume);
        g_pWorldController->m_pAudioController->SetMusicVolume(fMusicVolume);
        break;
    }
    case 0x1157: {   // 0x0050ccc3
        // GetLevel
        fResult = (float)DAT_007cebec->GetPlacement()->m_pBaseObject->GetLevel();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x157].m_pcName, fResult);
        }
        break;
    }
    case 0x1156: {   // 0x0050ccfe
        // SetLevel
        if (!DAT_007cebec) break;
        if (DAT_007cebec->GetPlacement()->m_pBaseObject->m_kObjectType.Get() != 0x5F43504E /* NPC_ */) break;
        if (DAT_007cebec->GetPlacement()->m_pBaseObject->IsActorInstance()) {
            ((NPCInstance*)DAT_007cebec->GetPlacement()->m_pBaseObject)->GetStats()->m_sLevel = (short)DAT_007cebb4;
        } else {
            ((NPC*)DAT_007cebec->GetPlacement()->m_pBaseObject)->GetStats()->m_sLevel = (short)DAT_007cebb4;
        }
        DAT_007cebec->GetPlacement()->m_pBaseObject->SetObjectModified(true);
        if (pMobileNPC && pMobileNPC->GetActorType() == 2) {
            UI_SetStatLevelText((float)DAT_007cebb4);
        }
        break;
    }
    case 0x115F: {   // 0x0050cdaf
        // DontSaveObject
        DAT_007cebdd = 1;
        break;
    }
    case 0x1161: {   // 0x0050cdbb
        // GetLocked
        if (!DAT_007cebec) break;
        LockData* pLock = (LockData*)DAT_007cebec->GetAttachedLockData();
        if (pLock && (pLock->m_iLocked & 1)) fResult = 1.0f;
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x161].m_pcName, fResult);
        }
        break;
    }
    case 0x1163: {   // 0x0050cdfb
        // ForceSneak
        if (!pMobileNPC) break;
        pMobileNPC->SetFlagForceSneak(true);
        break;
    }
    case 0x1164: {   // 0x0050ce11
        // ClearForceSneak
        if (!pMobileNPC) break;
        pMobileNPC->SetFlagForceSneak(false);
        break;
    }
    case 0x1165: {   // 0x0050ce27
        // GetForceSneak
        if (pMobileNPC) fResult = (float)pMobileNPC->GetFlagForceSneak();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x165].m_pcName, fResult);
        }
        break;
    }
    case 0x119A: {   // 0x0050ce79
        // ForceRun
        if (!pMobileNPC) break;
        pMobileNPC->SetFlagForceRun(true);
        break;
    }
    case 0x119B: {   // 0x0050ce8f
        // ClearForceRun
        if (!pMobileNPC) break;
        pMobileNPC->SetFlagForceRun(false);
        break;
    }
    case 0x119C: {   // 0x0050cea5
        // GetForceRun
        if (pMobileNPC) fResult = (float)pMobileNPC->GetFlagForceRun();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x19C].m_pcName, fResult);
        }
        break;
    }
    case 0x119D: {   // 0x0050cee3
        // ForceJump
        if (!pMobileNPC) break;
        pMobileNPC->SetFlagForceJump(true);
        break;
    }
    case 0x119E: {   // 0x0050cef9
        // ClearForceJump
        if (!pMobileNPC) break;
        pMobileNPC->SetFlagForceJump(false);
        break;
    }
    case 0x119F: {   // 0x0050cf0f
        // GetForceJump
        if (pMobileNPC) fResult = (float)pMobileNPC->GetFlagForceJump();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x19F].m_pcName, fResult);
        }
        break;
    }
    case 0x11A0: {   // 0x0050cf4c
        // ForceMoveJump
        if (!pMobileNPC) break;
        pMobileNPC->SetFlagForceMoveJump(true);
        break;
    }
    case 0x11A1: {   // 0x0050cf62
        // ClearForceMoveJump
        if (!pMobileNPC) break;
        pMobileNPC->SetFlagForceMoveJump(false);
        break;
    }
    case 0x11A2: {   // 0x0050cf78
        // GetForceMoveJump
        if (pMobileNPC) fResult = (float)pMobileNPC->GetFlagForceMoveJump();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x1A2].m_pcName, fResult);
        }
        break;
    }
    case 0x11A3: {   // 0x0050cfca
        // GetCollidingPC
        if (!DAT_007cebec) break;
        if (!g_pWorldController->GetMobilePlayer()) break;
        if (g_pWorldController->GetMobilePlayer()->GetMoreCollidingReference(0) == DAT_007cebec) fResult = 1.0f;
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x1A3].m_pcName, fResult);
        }
        break;
    }
    case 0x11A4: {   // 0x0050d02b
        // GetCollidingActor
        if (!DAT_007cebec) break;
        IteratedList* pPlanners = g_pWorldController->m_pMobManager->GetProcessManager()->GetAIPlanners();
        IteratedList::Node* pNode = pPlanners->GetFirst();
        if (pNode != pPlanners->GetEnd()) {
            for (;;) {
                MobileActor* pActor = ((AIPlanner*)pNode->GetData())->GetMobileActor();
                for (i = 0; i < 2; i++) {
                    if (pActor && DAT_007cebec == pActor->GetMoreCollidingReference(i)) {
                        fResult = 1.0f;
                        goto GetCollidingActorPrint;
                    }
                }
                pNode = pPlanners->GetNext();
                if (pNode == pPlanners->GetEnd()) break;
            }
        }
GetCollidingActorPrint:
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x1A4].m_pcName, fResult);
        }
        break;
    }
    case 0x11A5: {   // 0x0050d0c9
        // HurtCollidingActor
        if (!DAT_007cebec) break;
        if (g_pWorldController->GetMenuMode()) break;
        int i;
        for (i = 0; i < 2; i++) {
            if (g_pWorldController->GetMobilePlayer() && DAT_007cebec == g_pWorldController->GetMobilePlayer()->GetMoreCollidingReference(i)) {
                g_pWorldController->GetMobilePlayer()->ApplyHealthDamage(g_pWorldController->GetDeltaTime() * DAT_007cebac, false, false, false);
            }
        }
        IteratedList* pPlanners = g_pWorldController->m_pMobManager->GetProcessManager()->GetAIPlanners();
        for (IteratedList::Node* pNode = pPlanners->GetFirst(); pNode != pPlanners->GetEnd(); pNode = pPlanners->GetNext()) {
            MobileActor* pActor = ((AIPlanner*)pNode->GetData())->GetMobileActor();
            for (i = 0; i < 2; i++) {
                if (pActor && DAT_007cebec == pActor->GetMoreCollidingReference(i)) {
                    pActor->ApplyHealthDamage(g_pWorldController->GetDeltaTime() * DAT_007cebac, false, false, false);
                }
            }
        }
        break;
    }
    case 0x11AE: {   // 0x0050d1d8
        // GetWeaponDrawn
        if (!pMobile) break;
        if (pMobile->GetFlagWeaponDrawn()) {
            fResult = 1.0f;
        } else {
            fResult = 0.0f;
        }
        break;
    }
    case 0x11AF: {   // 0x0050d1ee
        // GetSpellReadied
        if (!pMobile) break;
        if (pMobile->GetFlagSpellReadied()) {
            fResult = 1.0f;
        } else {
            fResult = 0.0f;
        }
        break;
    }
    case 0x11B3: {   // 0x0050d212
        // BecomeWerewolf
        if (!pMobile) break;
        if (pMobile->GetFlagWerewolf()) break;
        if (pMobile->IsDyingOrDeadAnim()) break;
        pMobile->ChangeWerewolf(true);
        pMobile->SetFlagBit31(false);
        if (pMobile != (MobileActor*)g_pWorldController->GetMobilePlayer()) break;
        if (g_pWorldController->GetMobilePlayer()->Is3rdPerson()) {
            g_pWorldController->m_kWorldCamera.GetCameraData()->SetFOV(75.0f);
            g_pWorldController->m_kShadowCamera.GetCameraData()->SetFOV(75.0f);
            g_pWorldController->GetSunglareFader()->Activate();
            g_pWorldController->GetWerewolfFader()->Deactivate();
        } else {
            g_pWorldController->m_kShadowCamera.GetCameraData()->SetFOV((float)g_pWorldController->m_uiWerewolfFOV);
            g_pWorldController->m_kWorldCamera.GetCameraData()->SetFOV((float)g_pWorldController->m_uiWerewolfFOV);
            g_pWorldController->GetWerewolfFader()->UpdateMaterialProperty(1.0f);
            g_pWorldController->GetSunglareFader()->Deactivate();
            g_pWorldController->GetWerewolfFader()->Activate();
        }
        break;
    }
    case 0x11B4: {   // 0x0050d376
        // UndoWerewolf
        if (!pMobile) break;
        if (!pMobile->GetFlagWerewolf()) break;
        if (pMobile->IsDyingOrDeadAnim()) break;
        pMobile->ChangeWerewolf(false);
        pMobile->SetFlagBit31(true);
        if (pMobile != (MobileActor*)g_pWorldController->GetMobilePlayer()) break;
        g_pWorldController->m_kWorldCamera.GetCameraData()->SetFOV(75.0f);
        g_pWorldController->m_kShadowCamera.GetCameraData()->SetFOV(75.0f);
        g_pWorldController->GetSunglareFader()->Activate();
        g_pWorldController->GetWerewolfFader()->Deactivate();
        break;
    }
    case 0x11B5: {   // 0x0050d3c9
        // IsWerewolf
        if (pMobile) fResult = (float)pMobile->GetFlagWerewolf();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x1B5].m_pcName, fResult);
        }
        break;
    }
    case 0x11B6: {   // 0x0050d41b
        // GetWerewolfKills
        fResult = (float)g_pWorldController->m_pPlayerKills->GetWerewolfKills();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x1B6].m_pcName, fResult);
        }
        break;
    }
    case 0x11B7: {   // 0x0050d473
        // TurnMoonRed
        g_pWorldController->m_pWeatherController->GetMoonSecunda()->TurnRed();
        break;
    }
    case 0x11B8: {   // 0x0050d48d
        // TurnMoonWhite
        g_pWorldController->m_pWeatherController->GetMoonSecunda()->TurnWhite();
        break;
    }
    case 0x11B9: {   // 0x0050d4a7
        // SetWerewolfAcrobatics
        if (!pMobile) break;
        pMobile->GetSkillStatistic(20)->SetCurrentCapped(g_pWorldController->GetFloatGameSetting(0x4E2), false);
        if (pMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) UI_UpdateStatsPane();
        break;
    }
    case 0x11BB: {   // 0x0050d4f5
        // GetPCInJail
        fResult = (float)g_pWorldController->GetMobilePlayer()->GetInJail();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x1BB].m_pcName, fResult);
        }
        break;
    }
    case 0x11BC: {   // 0x0050d54f
        // GetPCTraveling
        fResult = (float)g_pWorldController->GetMobilePlayer()->GetTraveling();
        if (DAT_007cebdc) {
            ConsolePrintf(g_pWorldController, "%s >> %0.2f", g_akScriptFunctions[0x1BC].m_pcName, fResult);
        }
        break;
    }
    default:
        if (iFunction < 0) {
            ReportWarning("Script %s\r\nTrying to RunFunction less than index 0\r\n", m_kHeader.m_szName);
        } else if (iFunction >= 0x1BD) {
            ReportWarning("Script %s\r\nTrying to RunFunction index greater than function count\r\n"
                          "The script will not run anymore.", m_kHeader.m_szName);
        } else {
            ReportWarning("Script %s\r\nNeed to add RunFunction code for \"%s\"\r\n"
                          "The script will not run anymore.", m_kHeader.m_szName,
                          g_akScriptFunctions[iFunction].m_pcName);
        }
        m_kHeader.m_uiDataSize = 0;
        break;
    }
    return fResult;
}
