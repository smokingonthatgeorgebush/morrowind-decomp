// Questions the game asks about a scene graph. Working names.
#ifndef GAME_NODE_QUERIES_H
#define GAME_NODE_QUERIES_H

class NiNode;

// Widens *pfBegin and *pfEnd to take in the key times of every controller
// below pNode, and returns the end. Either pointer can be null.
float GetKeyTimeRange(NiNode* pNode, float* pfBegin, float* pfEnd);   // 0x0046c410
// The first node, pNode included, that a keyframe controller moves; or null.
NiNode* FindKeyframedNode(NiNode* pNode);                             // 0x0046c570
// Whether any geometry below pNode is skinned: 1 or 0.
int HasSkinnedGeometry(NiNode* pNode);                               // 0x0046c640

#endif // GAME_NODE_QUERIES_H
