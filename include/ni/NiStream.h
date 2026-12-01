// NiStream: reads and writes .nif streams, and keeps the registry of loader
// functions every streamable class adds at start-up.
#ifndef NI_STREAM_H
#define NI_STREAM_H

#include <mw/common.h>

class NiObject;
typedef NiObject* (*NiCreateFunction)();

class NiStream {
public:
    NiStream();                                                            // 0x006c2b60
    virtual ~NiStream();
    static int RegisterLoader(const char* pcName, NiCreateFunction pfnCreate);   // 0x006c4460

    char m_pad04[0xAC - 4];            // not declared yet
};
MW_ASSERT_SIZE(NiStream, 0xAC);

#endif // NI_STREAM_H
