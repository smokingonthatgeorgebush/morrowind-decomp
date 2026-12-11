// Copying a path search node, with everything under it.
#include <game/path_search.h>

PathSearchNode::PathSearchNode(const PathSearchNode& kOther) : m_pChildren(new std::list<PathSearchNode>) {
    m_kPoint = kOther.m_kPoint;
    m_kUnknown0C = kOther.m_kUnknown0C;
    m_iUnknown20 = kOther.m_iUnknown20;
    m_iUnknown24 = kOther.m_iUnknown24;
    m_iUnknown1C = kOther.m_iUnknown1C;
    m_pChildren->assign(kOther.m_pChildren->begin(), kOther.m_pChildren->end());
}

void PathSearchNode::Assign(const PathSearchNode& kOther) {
    m_kPoint = kOther.m_kPoint;
    m_kUnknown0C = kOther.m_kUnknown0C;
    m_iUnknown20 = kOther.m_iUnknown20;
    m_iUnknown24 = kOther.m_iUnknown24;
    m_iUnknown1C = kOther.m_iUnknown1C;
    m_pChildren->assign(kOther.m_pChildren->begin(), kOther.m_pChildren->end());
}
