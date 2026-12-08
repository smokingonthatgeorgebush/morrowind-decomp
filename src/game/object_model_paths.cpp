// SetModelPath for the records whose model path is a buffer.
#include <string.h>
#include <game/apparatus.h>
#include <game/door.h>
#include <game/ingredient.h>
#include <game/lockpick.h>

void Apparatus::SetModelPath(const char* pcPath) {
    strcpy(m_szModel, pcPath);
}

void Door::SetModelPath(const char* pcPath) {
    strcpy(m_szModel, pcPath);
}

void Ingredient::SetModelPath(const char* pcPath) {
    strcpy(m_szModel, pcPath);
}

// Probes and repair tools share it.
void Lockpick::SetModelPath(const char* pcPath) {
    strcpy(m_szModel, pcPath);
}
