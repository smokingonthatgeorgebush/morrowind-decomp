// TES3::Stream: construction and destruction.
#include <game/stream.h>

namespace TES3 {

Stream::Stream() { m_pcBuffer = 0; }

// This translation unit was built without /GX: the destructor has no
// unwind frame and calls the base destructor directly.
Stream::~Stream() { delete[] m_pcBuffer; }

}
