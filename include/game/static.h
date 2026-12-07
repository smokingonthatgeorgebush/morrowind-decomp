// TES3::Static: a static object record (MWSE layout).
#ifndef GAME_STATIC_H
#define GAME_STATIC_H

#include <game/object.h>

class Static : public PhysicalObject {
public:
    Static();                // 0x004a72d0
    virtual ~Static();       // 0x004a7350
    virtual void Copy(BaseObject* pFrom, int iUnused);   // 0x24 (override): 0x004a74d0
    virtual bool LoadObjectSpecific(TES3File* pFile);   // 0x04 (override): 0x004a73b0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a7460

    char* m_pcModel;         // +0x30
};
MW_ASSERT_SIZE(Static, 0x34);

class Container;

// The built-in objects the game makes itself, with no source file.
extern Static* g_pDoorMarker;          // 0x007ce20c
extern Static* g_pTravelMarker;        // 0x007ce210
extern Static* g_pNorthMarker;         // 0x007ce214
extern Static* g_pPrisonMarker;        // 0x007ce218
extern Static* g_pTempleMarker;        // 0x007ce21c
extern Static* g_pDivineMarker;        // 0x007ce220
extern Static* g_pVFXDefaultCast;      // 0x007ca98c
extern Static* g_pVFXDefaultBolt;      // 0x007ca990
extern Static* g_pVFXDefaultHit;       // 0x007ca994
extern Static* g_pVFXDefaultArea;      // 0x007ca998
extern Container* g_pLootBag;          // 0x007ca99c

#endif // GAME_STATIC_H
