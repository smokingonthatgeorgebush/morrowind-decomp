// TES3::Static: a static object record (MWSE layout).
#ifndef GAME_STATIC_H
#define GAME_STATIC_H

#include <game/object.h>

class Static : public PhysicalObject {
public:
    Static();                // 0x004a72d0
    virtual ~Static();       // 0x004a7350

    char* m_pcModel;         // +0x30
};
MW_ASSERT_SIZE(Static, 0x34);

#endif // GAME_STATIC_H
