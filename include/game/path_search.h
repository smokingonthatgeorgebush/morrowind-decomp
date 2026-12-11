// The path search's grid points and the tree of nodes it explores. Working
// names; the lists are VC6's std::list.
#ifndef GAME_PATH_SEARCH_H
#define GAME_PATH_SEARCH_H

#include <list>
#include <mw/common.h>

class NiPoint3;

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
    PathSearchNode() : m_pChildren(0) {}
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

// The search over the path grid around a cell. Working names; the lists and
// the origin are what its methods use.
class PathSearch {
public:
    void ToGridPoint(float fX, float fY, float fZ, PathGridPoint* pPoint);   // 0x00544e80
    void ToWorld(NiPoint3* pResult, const PathGridPoint* pPoint);            // 0x00544eb0
    void EraseLists();                                                       // 0x00544f10
    void AddNodeIfMissing(const PathSearchNode* pNode);                      // 0x00545080: working name

    std::list<PathGridPoint> m_kPoints;          // +0x00
    std::list<PathSearchNode> m_kNodesA;         // +0x0C
    std::list<PathSearchNode> m_kNodesB;         // +0x18
    std::list<PathSearchNode> m_kNodesC;         // +0x24
    char m_pad30[0xBC - 0x30];
    int m_iOriginX;                              // +0xBC
    int m_iOriginY;                              // +0xC0
    int m_iExtentX;                              // +0xC4
    int m_iExtentY;                              // +0xC8
    int m_iUnknownCC;                            // +0xCC
    unsigned char m_ucInterior;                  // +0xD0
};
MW_ASSERT_OFFSET(PathSearch, m_ucInterior, 0xD0);

// The node in the list at the same point as pNode, else a copy of pNode. Working name.
PathSearchNode __stdcall FindNodeAtPoint(std::list<PathSearchNode>* pList, const PathSearchNode* pNode);   // 0x00545010

// Whether pPoint is in the list. Working name.
bool __stdcall ListContainsPoint(std::list<PathGridPoint>* pList, const PathGridPoint* pPoint);   // 0x00544fd0

#endif // GAME_PATH_SEARCH_H
