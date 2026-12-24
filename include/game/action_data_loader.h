#ifndef GAME_ACTION_DATA_LOADER_H
#define GAME_ACTION_DATA_LOADER_H

struct ActionData;
class TES3File;

// Reads the action data of an actor from a save game. Working names.
class ActionDataLoader {
public:
    // The layout of files before version 1.3.
    virtual bool Read(TES3File* pFile, ActionData* pData);   // vtable 0x0074a12c
    // Also renumbers the animation groups of an old file.
    bool Load(TES3File* pFile, ActionData* pData);           // 0x00431210
};

#endif // GAME_ACTION_DATA_LOADER_H
