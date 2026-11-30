// TES3::Fader: a full-screen quad faded in and out (MWSE layout).
#ifndef GAME_FADER_H
#define GAME_FADER_H

#include <mw/common.h>
#include <ni/NiNode.h>

class Fader {
public:
    Fader(int iUnknown1, int iUnknown2);          // 0x004091b0
    ~Fader();                                     // 0x00409210
    void Activate();                              // 0x00409890
    void Deactivate();                            // 0x004098d0
    void UpdateMaterialProperty(float fAlpha);    // 0x004098f0
    void FUN_00409ae0(int iUnknown1, int iUnknown2);   // sets up the scene graph
    void FUN_0040a0b0();                          // detaches from the scene

    bool m_bActive;                               // +0x00
    char m_pad01[3];
    float m_fFadeToAlpha;                         // +0x04
    NiPointer<NiNode> m_spNode;                   // +0x08
    NiPointer<NiAVObject> m_spGeometry;           // +0x0C (an NiTriShape)
    char m_pad10[0x1C - 0x10];
    float m_fFadeRate;                            // +0x1C
    float m_fFadeDuration;                        // +0x20
    char m_pad24[4];
    int m_iFadeDirection;                         // +0x28
    float m_fFadeCurrentAlpha;                    // +0x2C
    char m_pad30[0x3C - 0x30];
    void (*m_pfnCallback)();                      // +0x3C
};
MW_ASSERT_OFFSET(Fader, m_spNode, 0x08);
MW_ASSERT_OFFSET(Fader, m_pfnCallback, 0x3C);

#endif // GAME_FADER_H
