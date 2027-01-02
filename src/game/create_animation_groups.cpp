// CreateAnimationGroups: reads the notes of an animation ("Idle: Loop Start",
// "SoundGen: Left") into animation groups.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <game/anim_group.h>
#include <game/animation_group.h>
#include <game/cell.h>
#include <game/creature.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/keyframe_sequence.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/sound.h>
#include <game/string_buffer.h>
#include <game/util.h>

#define FRAMES_PER_SECOND 15.0f
#define MAX_OPEN_ANIM_GROUPS 5
#define SOUND_GENERATOR_COUNT 8

// The actions of looping groups.
enum { ACTION_START = 0, ACTION_STOP = 1, ACTION_LOOP_START = 2, ACTION_LOOP_STOP = 3 };
// The last action of a creature's attack, after its start and hit.
enum { ACTION_ATTACK_STOP = 2 };

// Working names.
extern int g_aaiAnimationGroupActions[ANIM_GROUP_COUNT][ANIM_ACTION_COUNT];   // 0x0078b300: -1 after the last
extern const char* g_apcSoundGeneratorNames[SOUND_GENERATOR_COUNT];           // 0x007b064c

void DeleteAnimationGroups(AnimationGroup* pGroups) {   // 0x004c3ae0
    while (pGroups) {
        AnimationGroup* pNext = pGroups->m_pNextGroup;
        delete pGroups;
        pGroups = pNext;
    }
}

inline Sound* NonDynamicData::FindSound(const char* pcID) {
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

// The start of the next line of a note, or null.
static inline char* GetNextLine(char* pcNote) {
    char* pcLine = strchr(pcNote, '\n');
    while (pcLine && *pcLine && (*pcLine == '\r' || *pcLine == '\n')) pcLine++;
    if (pcLine && *pcLine) return pcLine;
    return 0;
}

static inline void WarnBadNote(char* pcNote, float fTime, const char* pcPath) {
    char* pcEnd = strchr(pcNote, '\r');
    if (pcEnd) *pcEnd = 0;
    ReportWarning("Bad note string \"%s\" frame %d in \"%s\".", pcNote, FloatToInt(fTime * FRAMES_PER_SECOND), pcPath);
    if (pcEnd) *pcEnd = '\r';
}

static inline void AddSound(AnimationGroup* pGroup, float fTime, Sound* pSound, const char* pcVolume, const char* pcPitch) {
    unsigned int uiKey = pGroup->GetSoundGenCount();
    pGroup->SetSoundGenCount(uiKey + 1);
    pGroup->SetSoundFrame(uiKey, FloatToInt(fTime * FRAMES_PER_SECOND));
    pGroup->SetSound(uiKey, pSound);
    if (pcVolume) pGroup->SetSoundVolume(uiKey, (float)atof(pcVolume));
    if (pcPitch) pGroup->SetSoundPitch(uiKey, (float)atof(pcPitch));
}

// The sound that the creature with this model makes, or else the default one.
static inline Sound* GetSoundForModel(NonDynamicData* pData, const char* pcPath, int iType) {
    for (Object* pObject = pData->m_pObjects->GetHead(); pObject; pObject = pObject->GetNextInList()) {
        if (pObject->m_kObjectType.Get() == OBJECT_TYPE_CREATURE && pObject->GetModelPath() && !_stricmp(pObject->GetModelPath(), pcPath)) {
            return pData->GetCreatureSound((Creature*)pObject, iType);
        }
    }
    return pData->GetCreatureSound(0, iType);
}

static inline void CloseGroup(AnimationGroup** apOpen, AnimationGroup* pGroup) {
    for (int i = 0; i < MAX_OPEN_ANIM_GROUPS; i++) {
        if (apOpen[i] == pGroup) apOpen[i] = 0;
    }
}

int CreateAnimationGroups(KeyframeSequence* pSequence, const char* pcPath, AnimationGroup** ppGroups) {   // 0x004c30f0
    bool bOldSuppress = g_bSuppressWarningDialog;
    bool bProblem = false;
    int iCount = 0;
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    int iLastGroup = 0;
    AnimationGroup* pGroup = 0;
    AnimationGroup* pPrevious = 0;
    DeleteAnimationGroups(*ppGroups);
    *ppGroups = 0;
    // The groups that have not ended: a sound is added to all of them.
    AnimationGroup* apOpen[MAX_OPEN_ANIM_GROUPS];
    memset(apOpen, 0, sizeof(apOpen));
    g_bSuppressWarningDialog = true;
    if (pSequence && pSequence->m_pTextKeys) {
        unsigned int uiKeyCount = pSequence->m_pTextKeys->m_uiKeyCount;
        NiTextKey* pKeys = pSequence->m_pTextKeys->m_pKeys;
        for (unsigned int uiKey = 0; uiKey < uiKeyCount; uiKey++) {
            float fTime = pKeys[uiKey].m_fTime;
            char* pcNote = pKeys[uiKey].m_pcText;
            while (pcNote && strlen(pcNote)) {
                if (*pcNote == '\r') pcNote = GetNextLine(pcNote);
                if (_strnicmp(pcNote, "Sound:", strlen("Sound:")) && _strnicmp(pcNote, "SoundGen:", strlen("SoundGen:"))) {
                    int iGroup;
                    bool bFound = false;
                    if (iLastGroup) {
                        sprintf(pcBuffer, "%s:", g_apcAnimationGroupNames[iLastGroup]);
                        if (!_strnicmp(pcNote, pcBuffer, strlen(pcBuffer))) {
                            iGroup = iLastGroup;
                            bFound = true;
                        }
                    }
                    if (!bFound) {
                        for (iGroup = 0; iGroup < ANIM_GROUP_COUNT; iGroup++) {
                            sprintf(pcBuffer, "%s:", g_apcAnimationGroupNames[iGroup]);
                            if (!_strnicmp(pcNote, pcBuffer, strlen(pcBuffer))) {
                                iLastGroup = iGroup;
                                bFound = true;
                                break;
                            }
                        }
                    }
                    if (bFound) {
                        int i;
                        for (i = 0; i < ANIM_ACTION_COUNT; i++) {
                            int iAction = g_aaiAnimationGroupActions[iGroup][i];
                            if (iAction == -1) break;
                            sprintf(pcBuffer, "%s: %s", g_apcAnimationGroupNames[iGroup],
                                    g_aapcAnimationActionNames[iAction][g_aiAnimGroupAttackKind[iGroup]]);
                            if (!_strnicmp(pcNote, pcBuffer, strlen(pcBuffer))) {
                                if (pPrevious && pPrevious->GetGroup() == iGroup) {
                                    pGroup = pPrevious;
                                } else {
                                    pGroup = *ppGroups;
                                    while (pGroup && pGroup->GetGroup() != iGroup) {
                                        pPrevious = pGroup;
                                        pGroup = pGroup->m_pNextGroup;
                                    }
                                }
                                if (!pGroup) {
                                    iCount++;
                                    pGroup = new AnimationGroup(iGroup);
                                    switch (g_aiAnimGroupAttackKind[pGroup->m_ucGroup]) {
                                    case ATTACK_KIND_NONE_ONCE:
                                    case ATTACK_KIND_NONE:
                                    case ATTACK_KIND_CREATURE:
                                        int iOpen;
                                        for (iOpen = 0; iOpen < MAX_OPEN_ANIM_GROUPS; iOpen++) {
                                            if (!apOpen[iOpen]) {
                                                apOpen[iOpen] = pGroup;
                                                break;
                                            }
                                        }
                                        if (iOpen >= MAX_OPEN_ANIM_GROUPS) {
                                            ReportError("Too many shared anim groups. Up the MAX_OPEN_ANIM_GROUPS in TES3HandlerNew.cpp.");
                                        }
                                        break;
                                    }
                                    if (pPrevious) {
                                        while (pPrevious->m_pNextGroup) pPrevious = pPrevious->m_pNextGroup;
                                        pPrevious->Append(pGroup);
                                    } else {
                                        *ppGroups = pGroup;
                                    }
                                }
                                if (fTime > -1.0f) pGroup->SetActionFrame(iAction, FloatToInt(fTime * FRAMES_PER_SECOND));
                                if (g_aiAnimGroupAttackKind[iGroup] == ATTACK_KIND_NONE && iAction == ACTION_START &&
                                    !pGroup->m_piActionFrames[ACTION_LOOP_START]) {
                                    pGroup->SetActionFrame(ACTION_LOOP_START, pGroup->m_piActionFrames[ACTION_START]);
                                } else if (g_aiAnimGroupAttackKind[iGroup] == ATTACK_KIND_NONE && iAction == ACTION_STOP &&
                                           !pGroup->m_piActionFrames[ACTION_LOOP_STOP]) {
                                    pGroup->SetActionFrame(ACTION_LOOP_STOP, pGroup->m_piActionFrames[ACTION_STOP]);
                                }
                                switch (g_aiAnimGroupAttackKind[pGroup->m_ucGroup]) {
                                case ATTACK_KIND_NONE_ONCE:
                                case ATTACK_KIND_NONE:
                                    if (iAction == ACTION_STOP) CloseGroup(apOpen, pGroup);
                                    break;
                                case ATTACK_KIND_CREATURE:
                                    if (iAction == ACTION_ATTACK_STOP) CloseGroup(apOpen, pGroup);
                                    break;
                                }
                                break;
                            }
                        }
                        if (i == ANIM_ACTION_COUNT || g_aaiAnimationGroupActions[iGroup][i] == -1) {
                            WarnBadNote(pcNote, fTime, pcPath);
                            bProblem = true;
                        }
                    }
                    if (iGroup == ANIM_GROUP_COUNT) {
                        WarnBadNote(pcNote, fTime, pcPath);
                        bProblem = true;
                    }
                } else {
                    bool bSoundGen = false;
                    if (!_strnicmp(pcNote, "SoundGen:", strlen("SoundGen:"))) bSoundGen = true;
                    if (pGroup) {
                        char* pcEnd = strchr(pcNote, '\r');
                        if (pcEnd) *pcEnd = 0;
                        strcpy(pcBuffer, bSoundGen ? pcNote + strlen("SoundGen: ") : pcNote + strlen("Sound: "));
                        // "name, volume, pitch"; spaces will do as well.
                        char* pcVolume = 0;
                        char* pcPitch = 0;
                        char* pcSeparator = strchr(pcBuffer, ',');
                        if (pcSeparator) {
                            pcVolume = pcSeparator + 1;
                            *pcSeparator = 0;
                        } else {
                            pcSeparator = strchr(pcBuffer, ' ');
                            if (pcSeparator) {
                                pcVolume = pcSeparator + 1;
                                *pcSeparator = 0;
                            }
                        }
                        if (pcVolume) {
                            while (*pcVolume == ' ' && *pcVolume != '\r') pcVolume++;
                            pcSeparator = strchr(pcVolume, ',');
                            if (pcSeparator) {
                                pcPitch = pcSeparator + 1;
                                *pcSeparator = 0;
                            } else {
                                pcSeparator = strchr(pcVolume, ' ');
                                if (pcSeparator) {
                                    pcPitch = pcSeparator + 1;
                                    *pcSeparator = 0;
                                }
                            }
                        }
                        Sound* pSound = 0;
                        if (bSoundGen) {
                            int iType;
                            for (iType = 0; iType < SOUND_GENERATOR_COUNT; iType++) {
                                if (!_stricmp(g_apcSoundGeneratorNames[iType], pcBuffer)) break;
                            }
                            if (iType < SOUND_GENERATOR_COUNT) {
                                pSound = GetSoundForModel(g_pDataHandler->m_pNonDynamicData, pcPath, iType);
                            }
                        } else {
                            pSound = g_pDataHandler->m_pNonDynamicData->FindSound(pcBuffer);
                        }
                        if (pSound) {
                            AddSound(pGroup, fTime, pSound, pcVolume, pcPitch);
                            for (int i = 0; i < MAX_OPEN_ANIM_GROUPS; i++) {
                                if (apOpen[i] && apOpen[i] != pGroup) AddSound(apOpen[i], fTime, pSound, pcVolume, pcPitch);
                            }
                        } else {
                            ReportWarning("Bad note string \"%s\" frame %d in \"%s\".", pcNote, FloatToInt(fTime * FRAMES_PER_SECOND), pcPath);
                            bProblem = true;
                        }
                        if (pcEnd) *pcEnd = '\r';
                    }
                }
                pcNote = GetNextLine(pcNote);
            }
        }
        for (int iGroup = 0; iGroup < ANIM_GROUP_COUNT; iGroup++) {
            AnimationGroup* pCheck = *ppGroups;
            while (pCheck && pCheck->m_ucGroup != iGroup) pCheck = pCheck->m_pNextGroup;
            if (!pCheck) continue;
            switch (g_aiAnimGroupAttackKind[iGroup]) {
            case ATTACK_KIND_NONE:
                if (pCheck->m_piActionFrames[ACTION_LOOP_STOP] < pCheck->m_piActionFrames[ACTION_LOOP_START]) {
                    ReportWarning("%s: Loop Stop frame is before Loop Start frame in \"%s\".", g_apcAnimationGroupNames[iGroup], pcPath);
                    bProblem = true;
                }
                // no break
            case ATTACK_KIND_NONE_ONCE:
                if (pCheck->m_piActionFrames[ACTION_STOP] < pCheck->m_piActionFrames[ACTION_START]) {
                    ReportWarning("%s: Stop frame is before Start frame in \"%s\".", g_apcAnimationGroupNames[iGroup], pcPath);
                    bProblem = true;
                }
                break;
            }
        }
    }
    g_bSuppressWarningDialog = bOldSuppress;
    if (bProblem) ReportWarning("Animation group note problem. See %s file.\r\n", "Warnings.txt");
    return iCount;
}
