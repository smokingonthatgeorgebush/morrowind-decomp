// A scene node made by the game: NiNode.h declares neither its constructor nor
// its size yet. Working name.
#ifndef GAME_EMPTY_NODE_H
#define GAME_EMPTY_NODE_H

#include <mw/common.h>
#include <ni/NiNode.h>

class EmptyNode : public NiNode {
public:
    EmptyNode();                          // 0x006c81e0

    char m_pad90[0xB0 - 0x90];
};
MW_ASSERT_SIZE(EmptyNode, 0xB0);

#endif // GAME_EMPTY_NODE_H
