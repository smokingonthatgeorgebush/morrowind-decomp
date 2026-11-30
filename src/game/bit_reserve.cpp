// Bit reservoir of the MPEG Layer III decoder Morrowind uses for MP3 voice
// files (0x00404310-0x004044cd). The class follows maplay's Bit_Reserve.
#include <mw/common.h>

#define BUFSIZE 4096

class Bit_Reserve {
public:
    Bit_Reserve();
    ~Bit_Reserve();
    unsigned int hgetbits(unsigned int N);
    unsigned int hget1bit();
    void hputbuf(unsigned int val);
    void rewindNbits(unsigned int N);
    void rewindNbytes(unsigned int N);

    unsigned int offset;        // +0x00: write position in buf
    unsigned int totbit;        // +0x04: bits read so far
    unsigned int buf_byte_idx;  // +0x08: read position in buf
    int* buf;                   // +0x0C: BUFSIZE entries, one byte each
    unsigned int buf_bit_idx;   // +0x10: bits left in the current byte
    int* putmask;               // +0x14: putmask[n] = (1 << n) - 1
};
MW_ASSERT_SIZE(Bit_Reserve, 0x18);

Bit_Reserve::Bit_Reserve() {
    unsigned int shift = 1;
    offset = 0;
    totbit = 0;
    buf_byte_idx = 0;
    buf = new int[BUFSIZE];
    buf_bit_idx = 8;
    putmask = new int[32];
    putmask[0] = 0;
    for (int i = 1; i < 32; i++) {
        putmask[i] = putmask[i - 1] + shift;
        shift <<= 1;
    }
}

Bit_Reserve::~Bit_Reserve() {
    delete[] putmask;
    delete[] buf;
}

unsigned int Bit_Reserve::hgetbits(unsigned int N) {
    totbit += N;
    unsigned int val = 0;
    while (N > 0) {
        if (!buf_bit_idx) {
            buf_bit_idx = 8;
            buf_byte_idx++;
        }
        unsigned int j = (N < buf_bit_idx) ? N : buf_bit_idx;
        int k = buf[buf_byte_idx & (BUFSIZE - 1)] & putmask[buf_bit_idx];
        buf_bit_idx -= j;
        k >>= buf_bit_idx;
        N -= j;
        val |= k << N;
    }
    return val;
}

unsigned int Bit_Reserve::hget1bit() {
    totbit++;
    if (!buf_bit_idx) {
        buf_bit_idx = 8;
        buf_byte_idx++;
    }
    unsigned int val = buf[buf_byte_idx & (BUFSIZE - 1)] & putmask[buf_bit_idx];
    buf_bit_idx--;
    val >>= buf_bit_idx;
    return val;
}

void Bit_Reserve::hputbuf(unsigned int val) {
    buf[offset] = val;
    offset = (offset + 1) & (BUFSIZE - 1);
}

void Bit_Reserve::rewindNbits(unsigned int N) {
    totbit -= N;
    buf_bit_idx += N;
    while (buf_bit_idx >= 8) {
        buf_bit_idx -= 8;
        buf_byte_idx--;
    }
}

void Bit_Reserve::rewindNbytes(unsigned int N) {
    totbit -= N << 3;
    buf_byte_idx -= N;
}
