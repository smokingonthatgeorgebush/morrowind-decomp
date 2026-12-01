// TES3::Stream: construction and destruction.
#include <game/stream.h>

namespace TES3 {

Stream::Stream() { m_pcBuffer = 0; }

// NOT MATCHING YET (0x0051ad60): ours gets an exception frame that the
// original destructor does not have.
Stream::~Stream() { delete m_pcBuffer; }

}
