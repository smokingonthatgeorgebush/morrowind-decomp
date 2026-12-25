// The path search's grid points and the tree of nodes it explores. Working
// names; the lists are VC6's std::list.
#ifndef GAME_PATH_SEARCH_H
#define GAME_PATH_SEARCH_H

#include <list>
#include <mw/common.h>
#include <ni/NiPoint3.h>

class Cell;
class MobileActor;
class PathGrid;

struct PathGridPoint {
    int x;
    int y;
    int z;

    PathGridPoint& operator=(const PathGridPoint& kOther) {   // 0x00546d60
        x = kOther.x;
        y = kOther.y;
        z = kOther.z;
        return *this;
    }
    int operator==(const PathGridPoint& kOther) const {       // 0x00546d80
        return x == kOther.x && y == kOther.y && z == kOther.z;
    }
    // The same two as out-of-line functions. Working names.
    void Set(const PathGridPoint& kOther);                    // 0x00546d60
    int IsSame(const PathGridPoint& kOther) const;            // 0x00546d80
    bool operator<(const PathGridPoint& kOther) const;
    bool operator!=(const PathGridPoint& kOther) const;
    bool operator>(const PathGridPoint& kOther) const;
};

class PathSearchNode {
public:
    PathSearchNode();                                         // 0x005446f0
    PathSearchNode(const PathSearchNode& kOther);             // 0x00544780
    void Assign(const PathSearchNode& kOther);                // 0x00546db0: working name
    ~PathSearchNode() {                                       // 0x00544870
        m_pChildren->clear();
        delete m_pChildren;
        m_pChildren = 0;
    }
    // Equal when they are at the same point; ordered by the key at +0x1C.
    bool operator==(const PathSearchNode& kOther) const { return m_kPoint == kOther.m_kPoint; }
    bool operator!=(const PathSearchNode& kOther) const { return !(*this == kOther); }
    bool operator<(const PathSearchNode& kOther) const { return m_iUnknown1C < kOther.m_iUnknown1C; }
    bool operator>(const PathSearchNode& kOther) const { return kOther.m_iUnknown1C < m_iUnknown1C; }

    PathGridPoint m_kPoint;                      // +0x00
    PathGridPoint m_kUnknown0C;                  // +0x0C
    std::list<PathSearchNode>* m_pChildren;      // +0x18
    int m_iUnknown1C;                            // +0x1C
    int m_iUnknown20;                            // +0x20
    int m_iUnknown24;                            // +0x24
    int m_iUnknown28;                            // +0x28
};

// The way an actor is going: a search over a cell's path grid, and the points it
// found. Working names; MWSE has none.
class AIPath {
public:
    AIPath() {}
    ~AIPath();                                                               // 0x005449f0
    void SetActor(MobileActor* pActor) { m_pActor = pActor; }
    void SetTarget(MobileActor* pTarget) { m_pTarget = pTarget; }
    void AddPoint(const NiPoint3& kPoint) { m_kPoints.push_back(kPoint); }
    // Forgets any path and gets ready to search the grid of a cell.
    void Start(PathGrid* pGrid, Cell* pCell);                                // 0x00544920
    void SetBounds(Cell* pCell);                                             // 0x00544c70
    // Fills m_kPoints; whether there is a way.
    bool FindPath(int iFromX, int iFromY, int iFromZ, int iToX, int iToY, int iToZ);   // 0x00545100
    void ToGridPoint(float fX, float fY, float fZ, PathGridPoint* pPoint);   // 0x00544e80
    void ToWorld(NiPoint3* pResult, const PathGridPoint* pPoint);            // 0x00544eb0
    void EraseLists();                                                       // 0x00544f10
    void AddNodeIfMissing(const PathSearchNode* pNode);                      // 0x00545080

    std::list<NiPoint3> m_kPoints;               // +0x00: still to walk to
    std::list<PathSearchNode> m_kNodesA;         // +0x0C
    std::list<PathSearchNode> m_kNodesB;         // +0x18
    std::list<PathSearchNode> m_kNodesC;         // +0x24
    PathSearchNode m_kUnknown30;                 // +0x30
    PathSearchNode m_kUnknown5C;                 // +0x5C
    PathSearchNode m_kUnknown88;                 // +0x88
    MobileActor* m_pActor;                       // +0xB4: the one walking
    MobileActor* m_pTarget;                      // +0xB8: whom to walk to; 0 for a place
    int m_iOriginX;                              // +0xBC
    int m_iOriginY;                              // +0xC0
    int m_iExtentX;                              // +0xC4
    int m_iExtentY;                              // +0xC8
    PathGrid* m_pPathGrid;                       // +0xCC
    unsigned char m_ucInterior;                  // +0xD0
    char m_padD1[3];
    int m_iUnknownD4;                            // +0xD4
    int m_iUnknownD8;                            // +0xD8
    char m_padDC[0xF1 - 0xDC];
    bool m_bUnknownF1;                           // +0xF1
    bool m_bUnknownF2;                           // +0xF2
};
MW_ASSERT_OFFSET(AIPath, m_pActor, 0xB4);
MW_ASSERT_OFFSET(AIPath, m_ucInterior, 0xD0);
MW_ASSERT_SIZE(AIPath, 0xF4);

// The node in the list at the same point as pNode, else a copy of pNode. Working name.
PathSearchNode __stdcall FindNodeAtPoint(std::list<PathSearchNode>* pList, const PathSearchNode* pNode);   // 0x00545010

// Whether pPoint is in the list. Working name.
bool __stdcall ListContainsPoint(std::list<PathGridPoint>* pList, const PathGridPoint* pPoint);   // 0x00544fd0

#endif // GAME_PATH_SEARCH_H
