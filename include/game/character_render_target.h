// The picture of the player in the inventory menu (WorldController +0x1A8). It
// is also drawn with a different alpha for every body part, so that the pixel
// under the mouse tells which part it is. Working names.
#ifndef GAME_CHARACTER_RENDER_TARGET_H
#define GAME_CHARACTER_RENDER_TARGET_H

#include <game/iterated_list.h>
#include <game/render_properties.h>
#include <mw/common.h>

class CharacterRenderTarget {
public:
    void InitPicking();                              // 0x0042ff50

    char m_pad00[0x40];
    int m_iWidth;                                    // +0x40
    int m_iHeight;                                   // +0x44
    char m_pad48[0x6C - 0x48];
    bool m_bPickingReady;                            // +0x6C
    char* m_pcPickPixels;                            // +0x70
    IteratedList* m_pSavedMaterials;                 // +0x74: what the parts have otherwise
    IteratedList* m_pSavedAlphas;                    // +0x78
    NiPointer<AlphaProperty> m_spPickAlpha;          // +0x7C
    NiPointer<VertexColorProperty> m_spPickVertexColor;   // +0x80
};
MW_ASSERT_SIZE(CharacterRenderTarget, 0x84);

#endif // GAME_CHARACTER_RENDER_TARGET_H
