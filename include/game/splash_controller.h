// The splash controller (MWSE's name for WorldController +0x68): hit effects.
#ifndef GAME_SPLASH_CONTROLLER_H
#define GAME_SPLASH_CONTROLLER_H

class MobileActor;

class SplashController {
public:
    void FUN_0054b8b0(MobileActor* pDefender, MobileActor* pAttacker);   // a hit that drew blood
};

#endif // GAME_SPLASH_CONTROLLER_H
