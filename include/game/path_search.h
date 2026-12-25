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

// A point in the world. NetImmerse's own NiPoint3 has a copy constructor that
// ni/NiPoint3.h does not declare; it shows in how a point is returned, and in
// a std::list's insert, which calls _Construct rather than inlining it.
struct WorldPoint : public NiPoint3 {
    WorldPoint() {}
    WorldPoint(const WorldPoint& kOther) { x = kOther.x; y = kOther.y; z = kOther.z; }
    WorldPoint& operator=(const NiPoint3& kOther) {
        x = kOther.x;
        y = kOther.y;
        z = kOther.z;
        return *this;
    }
    WorldPoint& operator=(const WorldPoint& kOther) {
        x = kOther.x;
        y = kOther.y;
        z = kOther.z;
        return *this;
    }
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
    // Equal when they are at the same point; ordered by cost.
    bool operator==(const PathSearchNode& kOther) const { return m_kPoint == kOther.m_kPoint; }
    bool operator!=(const PathSearchNode& kOther) const { return !(*this == kOther); }
    bool operator<(const PathSearchNode& kOther) const { return m_iCost < kOther.m_iCost; }
    bool operator>(const PathSearchNode& kOther) const { return kOther.m_iCost < m_iCost; }

    PathGridPoint m_kPoint;                      // +0x00
    PathGridPoint m_kParentPoint;                // +0x0C: where the way to it comes from
    std::list<PathSearchNode>* m_pChildren;      // +0x18
    int m_iCost;                                 // +0x1C: m_iSteps + m_iDistance
    int m_iSteps;                                // +0x20: from the start
    int m_iDistance;                             // +0x24: to the goal, along the axes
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
    void SetHasNextPoint(bool bHas) { m_bHasNextPoint = bHas; }
    void AddPoint(const WorldPoint& kPoint) { m_kPoints.push_back(kPoint); }
    // Forgets any path and gets ready to search the grid of a cell.
    void Start(PathGrid* pGrid, Cell* pCell);                                // 0x00544920
    void SetBounds(Cell* pCell);                                             // 0x00544c70
    // Fills m_kPoints; whether there is a way.
    bool FindPath(int iFromX, int iFromY, int iFromZ, int iToX, int iToY, int iToZ);   // 0x00545100
    void ToGridPoint(float fX, float fY, float fZ, PathGridPoint* pPoint);   // 0x00544e80
    WorldPoint ToWorld(const PathGridPoint* pPoint);                         // 0x00544eb0
    // Fills m_kPoints from the goal back to the start.
    void BuildPoints(PathSearchNode* pGoal);                                 // 0x00545830
    // Adds pNode and the nodes the way to it came through to pNodes.
    std::list<PathSearchNode>* TraceNodes(std::list<PathSearchNode>* pNodes, PathSearchNode* pNode);   // 0x00545a00
    // Keeps the actor walking from point to point until the path is finished.
    void Follow();                                                           // 0x00546370
    // Moves the actor on towards pPoint, the next point of the path.
    void WalkToNextPoint(NiPoint3* pPoint);                                  // 0x005464e0
    void EraseLists();                                                       // 0x00544f10
    void AddNodeIfMissing(const PathSearchNode* pNode);                      // 0x00545080

    std::list<WorldPoint> m_kPoints;             // +0x00: still to walk to
    std::list<PathSearchNode> m_kOpenNodes;      // +0x0C: found but not looked at yet, the best first
    std::list<PathSearchNode> m_kClosedNodes;    // +0x18: looked at
    std::list<PathSearchNode> m_kNextNodes;      // +0x24: the neighbours of the one being looked at
    PathSearchNode m_kCurrentNode;               // +0x30
    PathSearchNode m_kGoalNode;                  // +0x5C
    PathSearchNode m_kStartNode;                 // +0x88
    MobileActor* m_pActor;                       // +0xB4: the one walking
    MobileActor* m_pTarget;                      // +0xB8: whom to walk to; 0 for a place
    int m_iOriginX;                              // +0xBC
    int m_iOriginY;                              // +0xC0
    int m_iExtentX;                              // +0xC4
    int m_iExtentY;                              // +0xC8
    PathGrid* m_pPathGrid;                       // +0xCC
    bool m_bInterior;                            // +0xD0
    // Added to grid points that are negative in their cell.
    int m_iOffsetX;                              // +0xD4
    int m_iOffsetY;                              // +0xD8
    char m_padDC[0xE4 - 0xDC];
    NiPoint3 m_kNextPoint;                       // +0xE4: where the actor is walking to now
    bool m_bHasNextPoint;                        // +0xF0
    bool m_bFinished;                            // +0xF1
    bool m_bStarted;                             // +0xF2
};
MW_ASSERT_OFFSET(AIPath, m_pActor, 0xB4);
MW_ASSERT_OFFSET(AIPath, m_bInterior, 0xD0);
MW_ASSERT_OFFSET(AIPath, m_kNextPoint, 0xE4);
MW_ASSERT_SIZE(AIPath, 0xF4);

// The node in the list at the same point as pNode, else a copy of pNode. Working name.
PathSearchNode __stdcall FindNodeAtPoint(std::list<PathSearchNode>* pList, const PathSearchNode* pNode);   // 0x00545010

// Whether pPoint is in the list. Working name.
bool __stdcall ListContainsPoint(std::list<PathGridPoint>* pList, const PathGridPoint* pPoint);   // 0x00544fd0

#endif // GAME_PATH_SEARCH_H
