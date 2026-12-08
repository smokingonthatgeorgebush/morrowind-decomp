// A cell's object root, as far as drawing it. Working names.
#ifndef GAME_CELL_SCENE_NODE_H
#define GAME_CELL_SCENE_NODE_H

class NiCamera;

class CellSceneNode {
public:
    void Display(void* pTarget, NiCamera* pCamera);   // 0x006ee690
};

#endif // GAME_CELL_SCENE_NODE_H
