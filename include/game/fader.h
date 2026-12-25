// TES3::Fader: a full-screen quad faded in and out (MWSE layout).
#ifndef GAME_FADER_H
#define GAME_FADER_H

#include <mw/common.h>
#include <ni/NiNode.h>

typedef void (*FaderCallback)();

// A queued fade (MWSE Fader::Node).
struct FaderNode {
    float m_fDuration;                            // +0x00
    float m_fTarget;                              // +0x04
    FaderCallback m_pfnCallback;                  // +0x08
    FaderNode* m_pNext;                           // +0x0C
};

class Fader {
public:
    Fader(int iUnknown1, int iUnknown2);          // 0x004091b0
    ~Fader();                                     // 0x00409210
    void Activate();                              // 0x00409890
    void Deactivate();                            // 0x004098d0
    void UpdateForFrame();                        // 0x00409590
    void FinishFade();                            // 0x004097c0: working name; ends the running fade at once
    void StartNextFade();                         // 0x0040a1d0: working name
    void FadeTo(float fTarget, float fDuration, FaderCallback pfnCallback);   // 0x004096b0
    void AddToQueue(float fTarget, float fDuration, FaderCallback pfnCallback);   // 0x0040a180
    // FadeTo with a target of 0. Working name.
    void FadeIn(float fDuration, FaderCallback pfnCallback);   // 0x004092b0
    // FadeTo with a target of 1. Working name.
    void FadeOut(float fDuration, FaderCallback pfnCallback);  // 0x004092d0
    // Calls FadeTo. Working name.
    void StartFade(float fTarget, float fDuration, FaderCallback pfnCallback);   // 0x00409290
    void FadeOut(float fDuration);                // 0x004092f0: working name
    void UpdateMaterialProperty(float fAlpha);    // 0x004098f0: sets m_fCurrentAlpha
    // Moves the alpha by fDelta, at once when fDuration is 0. Working name.
    void ModAlpha(float fDelta, float fDuration);   // 0x004099c0
    void SetUpSceneGraph(int iUnknown1, int iUnknown2);   // sets up the scene graph
    // Gives the quad its colour. Working name for bAdditive.
    void SetColor(struct Vector3 kColor, bool bAdditive);   // 0x0040a230 (MWSE setColor)
    void Destroy();                               // 0x0040a0b0: detaches from the scene, frees the queue

    bool m_bActive;                               // +0x00
    char m_pad01[3];
    // MWSE names +0x04 fadeToAlpha and +0x2C fadeCurrentAlpha; the code has it
    // the other way round (UpdateMaterialProperty writes +0x04).
    float m_fCurrentAlpha;                        // +0x04
    NiPointer<NiNode> m_spNode;                   // +0x08
    NiPointer<NiAVObject> m_spGeometry;           // +0x0C (an NiTriShape)
    int m_iUnused10;                              // +0x10: FadeTo zeroes it; nothing reads it
    char m_pad14[0x1C - 0x14];
    float m_fFadeRate;                            // +0x1C
    float m_fFadeDuration;                        // +0x20
    int m_iUnused24;                              // +0x24: FadeTo zeroes it; nothing reads it
    int m_iFadeDirection;                         // +0x28
    float m_fTargetAlpha;                         // +0x2C
    FaderNode* m_pQueueTail;                      // +0x30
    FaderNode* m_pQueueHead;                      // +0x34
    bool m_bUseQueue;                             // +0x38
    char m_pad39[3];
    FaderCallback m_pfnCallback;                  // +0x3C
};
MW_ASSERT_OFFSET(Fader, m_spNode, 0x08);
MW_ASSERT_OFFSET(Fader, m_pfnCallback, 0x3C);

#endif // GAME_FADER_H
