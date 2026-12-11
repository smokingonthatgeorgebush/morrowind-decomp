// The path search's grid points and the tree of nodes it explores. Working
// names; the lists are VC6's std::list.
#ifndef GAME_PATH_SEARCH_H
#define GAME_PATH_SEARCH_H

#include <list>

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
    ~PathSearchNode() {                                       // 0x00544870
        m_pChildren->clear();
        delete m_pChildren;
        m_pChildren = 0;
    }
    bool operator==(const PathSearchNode& kOther) const;
    bool operator<(const PathSearchNode& kOther) const;
    bool operator!=(const PathSearchNode& kOther) const;
    bool operator>(const PathSearchNode& kOther) const;

    PathGridPoint m_kPoint;                      // +0x00
    PathGridPoint m_kUnknown0C;                  // +0x0C
    std::list<PathSearchNode>* m_pChildren;      // +0x18
    int m_iUnknown1C;                            // +0x1C
    int m_iUnknown20;                            // +0x20
    int m_iUnknown24;                            // +0x24
    int m_iUnknown28;                            // +0x28
};

// Whether pPoint is in the list. Working name.
bool __stdcall ListContainsPoint(std::list<PathGridPoint>* pList, const PathGridPoint* pPoint);   // 0x00544fd0

#endif // GAME_PATH_SEARCH_H
