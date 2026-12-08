#ifndef MW_GAME_NODE_ROTATION_H
#define MW_GAME_NODE_ROTATION_H

#include <game/ni_matrix.h>

// A scene node's local rotation, as far as game code touches it. The slot is
// read through as a pointer and is also the object NiMatrix3::Assign takes.
struct NodeRotationView {
    char m_pad00[0x2C];
    NiMatrix3* m_pLocalRotation;   // +0x2C
};

#endif
