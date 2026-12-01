// The loaded-mesh cache's entries.
#include <game/data_handler.h>

MeshHolder::~MeshHolder() {
    m_spMesh = 0;
    delete m_pBuffer;
}
