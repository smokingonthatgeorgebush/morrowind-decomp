// A doubly linked list of pointers that allocates its nodes in blocks and
// recycles them. MobManager uses it. Working names.
#ifndef GAME_POOLED_LIST_H
#define GAME_POOLED_LIST_H

class PooledList {
public:
    struct Node {
        void* m_pData;     // +0x00
        Node* m_pNext;     // +0x04: also links the free nodes
        Node* m_pPrev;     // +0x08
    };

    struct Block {
        Block(unsigned int uiCount) : m_pNext(0) {
            m_pNodes = new Node[uiCount];
            for (unsigned int ui = 0; ui < uiCount - 1; ui++) m_pNodes[ui].m_pNext = &m_pNodes[ui + 1];
            m_pNodes[uiCount - 1].m_pNext = 0;
        }
        ~Block() { delete m_pNodes; }

        Block* m_pNext;    // +0x00
        Node* m_pNodes;    // +0x04
    };

    void FreeBlocks();                                  // 0x005717f0
    void* Remove(Node*& pNode);                         // 0x00571830: leaves pNode at the next one
    Node* Find(void* pData, Node* pStart);              // 0x00571910
    void* RemoveHead();                                 // 0x00571b70
    void* RemoveTail();                                 // 0x00571bb0
    void NewNode(Node*& pNode);                         // 0x00571bf0

    // Find and Remove as inlined by some callers, which still call RemoveHead
    // and RemoveTail.
    static void* GetNextData(Node*& p) {
        if (!p) return 0;
        void* pData = p->m_pData;
        p = p->m_pNext;
        return pData;
    }

    Node* FindInline(void* pData) {
        Node* p = m_pHead;
        while (p) {
            Node* pNode = p;
            if (pData == GetNextData(p)) return pNode;
        }
        return 0;
    }

    void RemoveInline(Node* pNode) {
        if (pNode == m_pHead) RemoveHead();
        else if (pNode == m_pTail) RemoveTail();
        else {
            Node* pPrev = pNode->m_pPrev;
            Node* pNext = pNode->m_pNext;
            if (pPrev) pPrev->m_pNext = pNext;
            if (pNext) pNext->m_pPrev = pPrev;
            FreeNode(pNode);
        }
    }

    void* FreeNode(Node* pNode) {
        void* pData = pNode->m_pData;
        pNode->m_pData = 0;
        pNode->m_pNext = m_pFree;
        m_pFree = pNode;
        m_iCount--;
        return pData;
    }

    int m_iCount;              // +0x00
    Node* m_pHead;             // +0x04
    Node* m_pTail;             // +0x08
    Node* m_pFree;             // +0x0C
    Block* m_pBlocks;          // +0x10
    unsigned int m_uiBlockSize;   // +0x14
};

#endif // GAME_POOLED_LIST_H
