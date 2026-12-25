// The splash controller (MWSE's name for WorldController +0x68): hit effects.
#ifndef GAME_SPLASH_CONTROLLER_H
#define GAME_SPLASH_CONTROLLER_H

#include <game/iterated_list.h>

class MobileActor;
class NiAVObject;

// A splash being shown. Working names here and below.
struct Splash {
    NiAVObject* m_pNode;     // +0x00
    float m_fTime;           // +0x04: how long it has been shown
    float m_fDuration;       // +0x08
};

class SplashController {
public:
    void SpawnBloodSplash(MobileActor* pDefender, MobileActor* pAttacker);   // a hit that drew blood
    void Update(float fDeltaTime);                       // 0x0054bc70
    void Remove(Splash* pSplash);                        // 0x0054bc10
    // The first object at or below pObject with a texturing property, after
    // skipping g_iTexturedObjectsToSkip of them; 0 for none.
    NiAVObject* FindTexturedObject(NiAVObject* pObject);   // 0x0054bcd0

    char m_pad00[0x70];
    IteratedList* m_pSplashes;   // +0x70
};

#endif // GAME_SPLASH_CONTROLLER_H
