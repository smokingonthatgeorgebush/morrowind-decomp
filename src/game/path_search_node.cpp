// Copying a path search node, with everything under it.
#include <game/path_search.h>

PathSearchNode::PathSearchNode() {   // 0x005446f0
    m_iCost = m_iSteps = m_iDistance = 0;
    m_pChildren = new std::list<PathSearchNode>;
    m_kParentPoint.x = -1;
    m_kParentPoint.y = -1;
    m_kParentPoint.z = -1;
    m_kPoint.x = 0;
    m_kPoint.y = 0;
    m_kPoint.z = 0;
}

PathSearchNode::PathSearchNode(const PathSearchNode& kOther) : m_pChildren(new std::list<PathSearchNode>) {
    m_kPoint = kOther.m_kPoint;
    m_kParentPoint = kOther.m_kParentPoint;
    m_iSteps = kOther.m_iSteps;
    m_iDistance = kOther.m_iDistance;
    m_iCost = kOther.m_iCost;
    m_pChildren->assign(kOther.m_pChildren->begin(), kOther.m_pChildren->end());
}

void PathSearchNode::Assign(const PathSearchNode& kOther) {
    m_kPoint = kOther.m_kPoint;
    m_kParentPoint = kOther.m_kParentPoint;
    m_iSteps = kOther.m_iSteps;
    m_iDistance = kOther.m_iDistance;
    m_iCost = kOther.m_iCost;
    m_pChildren->assign(kOther.m_pChildren->begin(), kOther.m_pChildren->end());
}
