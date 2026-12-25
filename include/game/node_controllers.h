// The controllers that animate a scene object (NetImmerse's NiTimeController;
// its own header does not declare it yet).
#ifndef GAME_NODE_CONTROLLERS_H
#define GAME_NODE_CONTROLLERS_H

#include <ni/NiClasses.h>

class NodeController {
public:
    virtual ~NodeController();
    virtual const NiRTTI* GetRTTI() const;

    float GetBeginKeyTime() const { return m_fBeginKeyTime; }
    float GetEndKeyTime() const { return m_fEndKeyTime; }

    char m_pad04[0x10 - 4];
    float m_fPhase;                    // +0x10
    float m_fBeginKeyTime;             // +0x14
    float m_fEndKeyTime;               // +0x18
    char m_pad1C[0x2C - 0x1C];
    NodeController* m_pNext;           // +0x2C
};
MW_ASSERT_OFFSET(NodeController, m_pNext, 0x2C);

// Cast a scene object to this to get its first controller
// (NiObjectNET::GetControllers).
struct ControlledObject {
    NodeController* GetControllers();  // 0x006ea440
};

#endif // GAME_NODE_CONTROLLERS_H
