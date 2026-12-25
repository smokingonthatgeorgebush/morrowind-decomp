// TES3::Stream: the game's NiStream, with a buffer of its own.
#ifndef GAME_STREAM_H
#define GAME_STREAM_H

#include <ni/NiStream.h>

namespace TES3 {

class Stream : public NiStream {
public:
    Stream();                          // 0x0051ad20
    virtual ~Stream();                 // 0x0051ad60
    bool Load(const char* pcPath);     // 0x006c41d0: NiStream's, not declared there yet

    char* m_pcBuffer;                  // +0xAC
};

}

#endif // GAME_STREAM_H
