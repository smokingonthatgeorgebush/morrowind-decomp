// The skin of a shape: the bones that move its vertices. Only what the game
// files need of NetImmerse's NiSkinInstance; working names.
#ifndef GAME_NODE_SKIN_H
#define GAME_NODE_SKIN_H

#include <ni/NiNode.h>

struct SkinData {
    unsigned int GetBoneCount() const { return m_uiBones; }

    char m_pad00[0x40];
    unsigned int m_uiBones;            // +0x40
};

struct SkinInstance {
    SkinData* GetSkinData() const { return m_pSkinData; }
    NiAVObject** GetBones() const { return m_apBones; }
    void SetRootParent(NiAVObject* pRoot) { m_pRootParent = pRoot; }

    char m_pad00[8];
    SkinData* m_pSkinData;             // +0x08
    NiAVObject* m_pRootParent;         // +0x0C: the root of the skeleton
    NiAVObject** m_apBones;            // +0x10
};

struct SkinnedShape {
    SkinInstance* GetSkin() const { return m_pSkin; }

    char m_pad00[0x9C];
    SkinInstance* m_pSkin;             // +0x9C: null if the shape is not skinned
};

#endif // GAME_NODE_SKIN_H
