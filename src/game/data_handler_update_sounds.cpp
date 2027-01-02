// DataHandler: the sounds that play on references follow them, every frame.
#include <math.h>
#include <game/animation_data.h>
#include <game/audio_controller.h>
#include <game/critical_section.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/mobile.h>
#include <game/node_transform.h>
#include <game/node_velocity.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/sound.h>
#include <game/vector3.h>
#include <game/world_controller.h>

// Farther away than this, looping sounds stop.
#define MAX_SOUND_DISTANCE 2048.0f
// Actors speak from just below the top of their head.
#define MOUTH_HEIGHT 0.95f
// The mouth of someone who is silent.
#define LIPSYNC_SILENT -1.0f

// The path of a sound that comes from a record instead of a file. Working name.
extern char g_szNoSoundPath[];   // 0x007c9cc4: always empty

static inline float GetDistance(const NiPoint3& kFrom, const NiPoint3& kTo) {
    Vector3 kDifference;
    kDifference.Set(kFrom.x - kTo.x, kFrom.y - kTo.y, kFrom.z - kTo.z);
    return (float)kDifference.GetLength();
}

// Each sound follows its reference and stops when it is over or the reference is gone.
// Looping sounds stop in the distance, those of lights until the player returns, and
// the mouths of speakers move with their voices.
void DataHandler::UpdateSounds() {   // 0x0048b000
    m_pCriticalSectionAudioEvents->Enter("TES::UpdateSounds");

    NiPoint3 kListener;
    if (g_pWorldController && g_pWorldController->GetMobilePlayer())
        kListener = NODE_TRANSFORM(g_pWorldController->GetMobilePlayer()->GetReference()->GetSceneNode())->m_kLocalPosition;
    else
        kListener = NiPoint3::ZERO;
    if (g_pWorldController->m_pAudioController->IsDirectSoundAvailable() && g_pWorldController && g_pWorldController->GetMobilePlayer()) {
        if (g_pWorldController->m_kWorldCamera.m_spCameraRoot) {
            NiPointer<NiNode> spCamera = (NiNode*)g_pWorldController->m_kWorldCamera.m_spCameraRoot;
            g_pWorldController->m_pAudioController->SetListenerPosition(kListener);
            g_pWorldController->m_pAudioController->SetListenerVelocity(GetNodeVelocity(g_pWorldController->GetMobilePlayer()->GetReference()->GetSceneNode()));
            g_pWorldController->m_pAudioController->SetListenerOrientation(NODE_TRANSFORM(spCamera)->GetLocalRotation());
        }
    }

    // The sounds of records.
    IteratedList::Node* pListNode;
    SoundEvent* pEvent;
    AnimationData* pAnimation;
    NiNode* pNode;
    for (pListNode = m_pSoundEvents->GetFirst(); pListNode; pListNode = m_pSoundEvents->GetNext()) {
        pEvent = (SoundEvent*)pListNode->m_pData;
        pAnimation = 0;
        pNode = 0;
        if (pEvent->m_pReference) {
            if (pEvent->m_pReference->m_kObjectType.Get() != OBJECT_TYPE_REFERENCE) {
                ReportWarning("Invalid REFR pointer found in TES 'sounds' list!");
                m_pSoundEvents->RemoveData(pEvent);
                continue;
            }
            pNode = pEvent->m_pReference->GetSceneNode();
            pAnimation = pEvent->m_pReference->GetAttachedAnimationData();
        }
        SoundBuffer* pBuffer = pEvent->m_pSound->m_pSoundBuffer;
        if (pEvent->m_pReference && pEvent->m_pSound->IsLooping() &&
            GetDistance(kListener, pEvent->m_pReference->m_kPosition) >= MAX_SOUND_DISTANCE) {
            if (pEvent->m_pReference->GetBaseObject()->m_kObjectType.Get() == OBJECT_TYPE_LIGHT) {
                pEvent->m_pSound->Stop();
                m_pLightSoundEvents->AddTail(pEvent);
                m_pSoundEvents->RemoveData(pEvent);
                continue;
            } else if (pEvent->m_pSound->IsLooping() && pEvent->m_pReference->GetBaseObject()->m_kObjectType.Get() != OBJECT_TYPE_NPC) {
                pEvent->m_pSound->Stop();
            }
        }
        if (pEvent->m_pReference && pEvent->m_pReference->GetBaseObject()->m_kObjectType.Get() == OBJECT_TYPE_LIGHT) {
            m_pLightSoundEvents->AddTail(pEvent);
            m_pSoundEvents->RemoveData(pEvent);
            continue;
        }
        if (pBuffer && pEvent->m_pReference) {
            if (pNode) {
                if (g_pWorldController->GetMobilePlayer() && pEvent->m_pReference == g_pWorldController->GetMobilePlayer()->GetReference()) {
                    g_pWorldController->m_pAudioController->SetSoundBufferPosition(pBuffer,
                        NODE_TRANSFORM(g_pWorldController->GetMobilePlayer()->GetReference()->GetSceneNode())->GetLocalPosition());
                } else if (pEvent->m_pReference->m_kObjectType.Get() == OBJECT_TYPE_NPC) {
                    NiPoint3 kMouth;
                    kMouth.x = NODE_TRANSFORM(pEvent->m_pReference->GetSceneNode())->m_kLocalPosition.x;
                    kMouth.y = NODE_TRANSFORM(pEvent->m_pReference->GetSceneNode())->m_kLocalPosition.y;
                    kMouth.z = NODE_TRANSFORM(pEvent->m_pReference->GetSceneNode())->m_kLocalPosition.z +
                               pEvent->m_pReference->GetAttachedMobileObject()->GetHeight() * MOUTH_HEIGHT;
                    g_pWorldController->m_pAudioController->SetSoundBufferPosition(pEvent->m_pSound->m_pSoundBuffer, kMouth);
                } else {
                    g_pWorldController->m_pAudioController->SetSoundBufferPosition(pBuffer, NODE_TRANSFORM(pNode)->GetLocalPosition());
                    if (pEvent->m_pSound->m_ucMinDistance == 0xFF && pEvent->m_pSound->m_ucMaxDistance == 0xFF) {
                        pBuffer->m_lVolumeOffset = 0;
                        pEvent->m_pSound->m_pSoundBuffer->m_lVolumeOffset = 0;
                        g_pWorldController->m_pAudioController->SetSoundBufferVolume(pEvent->m_pSound->m_pSoundBuffer,
                            g_pWorldController->m_pAudioController->m_ucVolumeMaster);
                    }
                }
                g_pWorldController->m_pAudioController->SetSoundBufferVelocity(pBuffer, GetNodeVelocity(pNode));
            }
            if ((pBuffer->m_uiFlags40 & 1) && pAnimation) {
                if (pAnimation->m_pHeadGeometry) {
                    float fLevel = g_pWorldController->m_pAudioController->GetSoundBufferAmplitude(pBuffer);
                    pAnimation->SetLipsyncLevel(fLevel);
                } else {
                    pAnimation->SetLipsyncLevel(1.0f);
                }
            }
        }
        if (pEvent && !pNode) {
            SoundBuffer* pOwnBuffer = pEvent->m_pSound->m_pSoundBuffer;
            if (pOwnBuffer) {
                g_pWorldController->m_pAudioController->SetSoundBufferPosition(pOwnBuffer,
                    g_pWorldController->GetMobilePlayer()->GetReference()->m_kPosition);
                g_pWorldController->m_pAudioController->SetSoundBufferVelocity(pOwnBuffer, NiPoint3::ZERO);
            }
        }
        if (!pEvent->m_pSound->IsPlaying() || (pEvent->m_pReference && !pNode)) {
            if (pAnimation) pAnimation->SetLipsyncLevel(LIPSYNC_SILENT);
            m_pSoundEvents->RemoveData(pEvent);
            pEvent->m_pSound->Release(0);
            delete pEvent;
        }
    }

    // Sounds with a buffer of their own, such as voices.
    for (pListNode = m_pTempSoundEvents->GetFirst(); pListNode; pListNode = m_pTempSoundEvents->GetNext()) {
        pEvent = (SoundEvent*)pListNode->m_pData;
        pAnimation = 0;
        pNode = 0;
        if (pEvent->m_pReference) {
            if (pEvent->m_pReference->m_kObjectType.Get() != OBJECT_TYPE_REFERENCE) {
                ReportWarning("Invalid REFR pointer found in TES 'tmpSounds' list!");
                m_pTempSoundEvents->RemoveData(pEvent);
                continue;
            }
            pNode = pEvent->m_pReference->GetSceneNode();
            pAnimation = pEvent->m_pReference->GetAttachedAnimationData();
        }
        if (pEvent->m_pReference) {
            if (pNode) {
                if (g_pWorldController->GetMobilePlayer() && pEvent->m_pSoundBuffer &&
                    pEvent->m_pReference == g_pWorldController->GetMobilePlayer()->GetReference()) {
                    g_pWorldController->m_pAudioController->SetSoundBufferPosition(pEvent->m_pSoundBuffer,
                        NODE_TRANSFORM(g_pWorldController->GetMobilePlayer()->GetReference()->GetSceneNode())->GetLocalPosition());
                } else if (pEvent->m_pReference->m_kObjectType.Get() == OBJECT_TYPE_NPC) {
                    NiPoint3 kMouth;
                    kMouth.x = NODE_TRANSFORM(pEvent->m_pReference->GetSceneNode())->m_kLocalPosition.x;
                    kMouth.y = NODE_TRANSFORM(pEvent->m_pReference->GetSceneNode())->m_kLocalPosition.y;
                    kMouth.z = NODE_TRANSFORM(pEvent->m_pReference->GetSceneNode())->m_kLocalPosition.z +
                               pEvent->m_pReference->GetAttachedMobileObject()->GetHeight() * MOUTH_HEIGHT;
                    // Bug in the original: the position goes to the record's buffer, not to this sound's own.
                    g_pWorldController->m_pAudioController->SetSoundBufferPosition(pEvent->m_pSound->m_pSoundBuffer, kMouth);
                } else {
                    g_pWorldController->m_pAudioController->SetSoundBufferPosition(pEvent->m_pSoundBuffer, NODE_TRANSFORM(pNode)->GetLocalPosition());
                }
                g_pWorldController->m_pAudioController->SetSoundBufferVelocity(pEvent->m_pSoundBuffer, GetNodeVelocity(pNode));
            }
            if ((pEvent->m_pSoundBuffer->m_uiFlags40 & 1) && pAnimation) {
                if (pAnimation->m_pHeadGeometry) {
                    float fLevel = g_pWorldController->m_pAudioController->GetSoundBufferAmplitude(pEvent->m_pSoundBuffer);
                    pAnimation->SetLipsyncLevel(fLevel);
                } else {
                    pAnimation->SetLipsyncLevel(1.0f);
                }
            }
        }
        if (pEvent && !pNode && pEvent->m_pSoundBuffer) {
            g_pWorldController->m_pAudioController->SetSoundBufferPosition(pEvent->m_pSoundBuffer,
                g_pWorldController->GetMobilePlayer()->GetReference()->m_kPosition);
            g_pWorldController->m_pAudioController->SetSoundBufferVelocity(pEvent->m_pSoundBuffer, NiPoint3::ZERO);
        }
        if (g_pWorldController && g_pWorldController->GetMobilePlayer())
            kListener = NODE_TRANSFORM(g_pWorldController->GetMobilePlayer()->GetReference()->GetSceneNode())->GetLocalPosition();
        else
            kListener = NiPoint3::ZERO;
        if (pEvent->m_pReference && (g_pWorldController->m_pAudioController->GetSoundBufferStatus(pEvent->m_pSoundBuffer) & DSBSTATUS_LOOPING) &&
            GetDistance(kListener, pEvent->m_pReference->m_kPosition) >= MAX_SOUND_DISTANCE) {
            if (pEvent->m_pReference->GetBaseObject()->m_kObjectType.Get() == OBJECT_TYPE_LIGHT) {
                g_pWorldController->m_pAudioController->StopSoundBuffer(pEvent->m_pSoundBuffer);
                m_pLightSoundEvents->AddTail(pEvent);
                m_pTempSoundEvents->RemoveData(pEvent);
                continue;
            } else if (pEvent->m_pReference->GetBaseObject()->m_kObjectType.Get() != OBJECT_TYPE_NPC) {
                g_pWorldController->m_pAudioController->StopSoundBuffer(pEvent->m_pSoundBuffer);
            }
        }
        if (pEvent->m_pReference && pEvent->m_pReference->GetBaseObject()->m_kObjectType.Get() == OBJECT_TYPE_LIGHT) {
            m_pLightSoundEvents->AddTail(pEvent);
            m_pTempSoundEvents->RemoveData(pEvent);
            continue;
        }
        if (!(g_pWorldController->m_pAudioController->GetSoundBufferStatus(pEvent->m_pSoundBuffer) & DSBSTATUS_PLAYING) ||
            (pEvent->m_pReference && !pNode)) {
            if (pAnimation) pAnimation->SetLipsyncLevel(LIPSYNC_SILENT);
            m_pTempSoundEvents->RemoveData(pEvent);
            g_pWorldController->m_pAudioController->ReleaseSoundBuffer(pEvent->m_pSoundBuffer);
            delete pEvent;
        }
    }

    if (g_pWorldController && g_pWorldController->GetMobilePlayer())
        kListener = g_pWorldController->GetMobilePlayer()->GetReference()->m_kPosition;
    else
        kListener = NiPoint3::ZERO;
    // The sounds of lights, which stop when the player is far away and start again nearby.
    for (pListNode = m_pLightSoundEvents->GetFirst(); pListNode; pListNode = m_pLightSoundEvents->GetNext()) {
        pEvent = (SoundEvent*)pListNode->m_pData;
        if (!pEvent->m_pReference) continue;
        if (pEvent->m_pReference->m_kObjectType.Get() != OBJECT_TYPE_REFERENCE) {
            ReportWarning("Invalid REFR pointer found in TES 'lightSounds' list!");
            m_pLightSoundEvents->RemoveData(pEvent);
            continue;
        }
        if (GetDistance(kListener, pEvent->m_pReference->m_kPosition) <= MAX_SOUND_DISTANCE) {
            if (!pEvent->m_pSoundBuffer && !pEvent->m_pSound) {
                Sound* pSound = pEvent->m_pReference->GetBaseObject()->GetSound();
                if (!pSound) {
                    ReportWarning("Invalid pointer found in TES 'lightSounds' list!");
                    m_pLightSoundEvents->RemoveData(pEvent);
                    continue;
                }
                SoundBuffer* pBuffer = pSound->m_pSoundBuffer;
                if (pBuffer && pBuffer->m_pBuffer) {
                    AddTemporarySound(g_szNoSoundPath, pEvent->m_pReference, DSBPLAY_LOOPING, pSound->m_ucVolume, 1.0f, false, pSound);
                    m_pLightSoundEvents->RemoveData(pEvent);
                }
                continue;
            }
            if (pEvent->m_pSoundBuffer && !(g_pWorldController->m_pAudioController->GetSoundBufferStatus(pEvent->m_pSoundBuffer) & DSBSTATUS_PLAYING)) {
                g_pWorldController->m_pAudioController->PlaySoundBuffer(pEvent->m_pSoundBuffer, DSBPLAY_LOOPING);
            } else if (!pEvent->m_pSoundBuffer && pEvent->m_pSound && !pEvent->m_pSound->IsPlaying()) {
                if (pEvent->m_pSound->m_pSoundBuffer) pEvent->m_pSound->Play(DSBPLAY_LOOPING, 0xFD, 1.0f, true);
                else pEvent->m_pSound->LoadBuffer(true);
            }
        } else {
            if (!pEvent->m_pSoundBuffer && !pEvent->m_pSound) continue;
            if (pEvent->m_pSoundBuffer && (g_pWorldController->m_pAudioController->GetSoundBufferStatus(pEvent->m_pSoundBuffer) & DSBSTATUS_PLAYING)) {
                g_pWorldController->m_pAudioController->StopSoundBuffer(pEvent->m_pSoundBuffer);
            } else if (!pEvent->m_pSoundBuffer && pEvent->m_pSound && pEvent->m_pSound->IsPlaying()) {
                g_pWorldController->m_pAudioController->StopSoundBuffer(pEvent->m_pSound->m_pSoundBuffer);
            }
        }
        pNode = pEvent->m_pReference ? pEvent->m_pReference->GetSceneNode() : 0;
        if (!pNode) {
            if (pEvent->m_pSoundBuffer && (g_pWorldController->m_pAudioController->GetSoundBufferStatus(pEvent->m_pSoundBuffer) & DSBSTATUS_PLAYING)) {
                g_pWorldController->m_pAudioController->StopSoundBuffer(pEvent->m_pSoundBuffer);
            } else if (!pEvent->m_pSoundBuffer && pEvent->m_pSound && pEvent->m_pSound->IsPlaying()) {
                pEvent->m_pSound->Stop();
            }
        } else if (pEvent->m_pReference->m_kObjectType.Get() == OBJECT_TYPE_NPC) {
            NiPoint3 kMouth;
            kMouth.x = NODE_TRANSFORM(pNode)->m_kLocalPosition.x;
            kMouth.y = NODE_TRANSFORM(pNode)->m_kLocalPosition.y;
            kMouth.z = NODE_TRANSFORM(pNode)->m_kLocalPosition.z + pEvent->m_pReference->GetAttachedMobileObject()->GetHeight() * MOUTH_HEIGHT;
            g_pWorldController->m_pAudioController->SetSoundBufferPosition(pEvent->m_pSound->m_pSoundBuffer, kMouth);
        } else if (pEvent->m_pSoundBuffer) {
            g_pWorldController->m_pAudioController->SetSoundBufferPosition(pEvent->m_pSoundBuffer, NODE_TRANSFORM(pNode)->GetLocalPosition());
        } else if (pEvent->m_pSound) {
            g_pWorldController->m_pAudioController->SetSoundBufferPosition(pEvent->m_pSound->m_pSoundBuffer, NODE_TRANSFORM(pNode)->GetLocalPosition());
        }
    }
    m_pCriticalSectionAudioEvents->Leave();
}
