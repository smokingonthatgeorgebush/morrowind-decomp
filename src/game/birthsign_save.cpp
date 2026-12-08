// Birthsign::SaveObject writes only the record itself.
#include <game/birthsign.h>

bool Birthsign::SaveObject(TES3File* pFile) {
    return SaveRecordSpecific(pFile);
}
