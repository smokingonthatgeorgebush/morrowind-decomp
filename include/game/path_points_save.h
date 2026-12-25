// The points of a path as a save game stores them.
#ifndef GAME_PATH_POINTS_SAVE_H
#define GAME_PATH_POINTS_SAVE_H

#include <list>
#include <ni/NiPoint3.h>

class TES3File;

// Writes how many points there are (PWPC), then the points (PWPS). Working name.
void SavePathPoints(TES3File* pFile, std::list<NiPoint3>* pPoints);   // 0x00576aa0

#endif // GAME_PATH_POINTS_SAVE_H
