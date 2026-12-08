// InteriorFogOfWar's destructor, apart from Cell's so that it stays a call.
#include <game/cell.h>

InteriorFogOfWar::~InteriorFogOfWar() {
    delete m_pNext;
}
